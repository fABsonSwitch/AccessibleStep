#include "CameraRise.h"
#include "ModMenuApi.h"
#include "Step.h"
#include "ll/api/Versions.h"
#include "ll/api/event/EventBus.h"
#include "ll/api/event/client/ClientExitLevelEvent.h"
#include "ll/api/event/world/ClientLevelTickEvent.h"
#include "ll/api/event/world/ServerLevelTickEvent.h"
#include "ll/api/memory/Hook.h"
#include "ll/api/mod/NativeMod.h"
#include "ll/api/mod/RegisterHelper.h"
#include "ll/api/service/Bedrock.h"
#include "ll/api/service/TargetedBedrock.h"
#include "mc/client/player/LocalPlayer.h"
#include "mc/entity/components/MaxAutoStepComponent.h"
#include "mc/entity/components/MoveInputComponent.h"
#include "mc/entity/systems/VanillaOffsetSystem.h"
#include "mc/legacy/ActorRuntimeID.h"
#include <Windows.h>
#include <atomic>
#include <chrono>
#include <fstream>
#include <mutex>

namespace step {
using namespace ll::event;
constexpr char                   name[] = "fABs Accessible Step";
static std::atomic<Actor const*> cameraPlayer{};
static std::atomic<int>          durationMs{};
static std::atomic<uint64_t>     cameraEpoch{};

LL_STATIC_HOOK(
    StepView,
    ll::memory::HookPriority::Normal,
    &VanillaOffsetSystem::getCameraPosition,
    Vec3,
    Actor const& actor,
    float        alpha
) {
    Vec3 pos = origin(actor, alpha);
    if (&actor != cameraPlayer.load()) return pos;
    thread_local CameraRise rise;
    thread_local uint64_t   epoch      = 0;
    auto                    generation = cameraEpoch.load();
    if (epoch != generation) {
        rise  = {};
        epoch = generation;
    }
    auto now = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    pos.y    = rise.sample(now, actor.getPosition().y, pos.y, actor.isOnGround(), durationMs.load());
    return pos;
}

struct Client {
    void setCamera(Actor const* actor) {
        durationMs.store(prefs.cameraMs);
        if (cameraPlayer.exchange(actor) != actor) ++cameraEpoch;
    }
    ll::mod::NativeMod& mod = *ll::mod::NativeMod::current();
    static Client&      self() {
        static Client c;
        return c;
    }
    auto&                        getSelf() const { return mod; }
    ListenerPtr                  tick, exit, serverTick;
    std::optional<ActorUniqueID> host;
    std::optional<float>         requested;
    Override<float>              authoritative;
    std::optional<ActorUniqueID> serverOwner;
    Settings                     prefs;
    std::mutex                   guard;
    std::filesystem::path        file;
    std::string                  world;
    std::optional<uint64_t>      player;
    Override<float>              height;
    Override<bool>               jump;
    bool                         warned = false;
    ModMenuApi const*            menu   = nullptr;
    Profile&                     profile() { return prefs.current(world); }

    bool load() {
        auto version = ll::getLoaderVersion();
        if (!ll::isClient() || version.major != 26 || version.minor != 60 || version.patch != 14) {
            mod.getLogger().error("Requires LeviLamina 26.60.14 for Bedrock 1.26.60.05 on Windows.");
            return false;
        }
        file = mod.getConfigDir() / "stride.cfg";
        std::error_code ec;
        std::filesystem::create_directories(file.parent_path(), ec);
        std::ifstream in(file);
        if (in && !prefs.read(in)) {
            mod.getLogger().warn("Invalid stride.cfg. Using defaults.");
            in.close();
            std::filesystem::copy_file(file, file.string() + ".invalid", ec);
        }
        return true;
    }
    void save() {
        auto tmp  = file;
        tmp      += L".tmp";
        std::ofstream out(tmp);
        prefs.write(out);
        out.close();
        if (!out || !MoveFileExW(tmp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            mod.getLogger().warn("Could not save step settings.");
    }
    void bindMenu();
    void release(LocalPlayer* p) {
        setCamera(nullptr);
        if (p && player && p->getRuntimeID().rawID == *player) {
            auto& ctx = p->getEntityContext();
            if (auto s = ctx.tryGetComponent<MaxAutoStepComponent>()) s->mValue = height.restore(s->mValue);
            if (auto i = ctx.tryGetComponent<MoveInputComponent>()) {
                auto&         flags = i->mFlagValues.get();
                constexpr int bit   = int(MoveInputComponent::Flag::AutoJumpEnabled);
                flags.set(bit, jump.restore(flags.test(bit)));
            }
        }
        host.reset();
        requested.reset();
        player.reset();
        height = {};
        jump   = {};
        world.clear();
        warned = false;
    }
    void update(ClientLevelTickEvent& event) {
        auto client = ll::service::getClientInstance();
        if (!client) return;
        auto* p = client->getLocalPlayer();
        if (!p || &p->getLevel() != &event.level()) return;
        std::lock_guard lock(guard);
        auto            id = p->getRuntimeID().rawID;
        if (!player || id != *player) {
            release(nullptr);
            player     = id;
            host       = p->getOrCreateUniqueID();
            auto level = event.level().getLevelId();
            if (!level.empty()) world = (ll::service::getServerInstance() ? "world:" : "server:") + level;
            bindMenu();
        }
        auto& ctx   = p->getEntityContext();
        auto  s     = ctx.tryGetComponent<MaxAutoStepComponent>();
        auto  input = ctx.tryGetComponent<MoveInputComponent>();
        if (!s || !input) {
            setCamera(nullptr);
            if (!warned) mod.getLogger().warn("Waiting for movement components.");
            warned = true;
            return;
        }
        auto&         flags          = input->mFlagValues.get();
        auto&         raw            = input->mRawInputState->mFlagValues.get();
        auto&         keys           = input->mInputState->mFlagValues.get();
        auto          held           = [&](MoveInputState::Flag f) { return raw.test(int(f)) || keys.test(int(f)); };
        constexpr int bit            = int(MoveInputComponent::Flag::AutoJumpEnabled);
        auto&         cfg            = profile();
        auto          base           = height.observe(s->mValue);
        bool          sneak          = p->isSneaking() || flags.test(int(MoveInputComponent::Flag::Sneaking))
                                    || held(MoveInputState::Flag::SneakDown);
        bool          forward        = held(MoveInputState::Flag::Up) || input->mMove->y > 0;
        bool          movingNormally = !p->isSwimming() && !p->isGliding() && !p->getVehicle() && !p->isFlying();
        requested.reset();
        if (cfg.mode == Step && movingNormally) {
            float target = cfg.height(base, sneak, p->isSprinting(), held(MoveInputState::Flag::SprintDown), forward);
            s->mValue    = height.apply(s->mValue, target);
            requested    = target;
        } else s->mValue = height.restore(s->mValue);
        setCamera(requested && !sneak && prefs.cameraMs ? p : nullptr);
        flags.set(bit, jump.apply(flags.test(bit), cfg.mode == AutoJump));
#ifdef STEP_PROBE
        static int n = 0;
        ++n;
        {
            auto          pos = p->getPosition();
            std::ofstream trace(mod.getModDir() / "motion.csv", std::ios::app);
            trace << n << ',' << cfg.mode << ',' << base << ',' << float(s->mValue) << ',' << flags.test(bit) << ','
                  << pos.x << ',' << pos.y << ',' << pos.z << ',' << p->isOnGround() << '\n';
        }
#endif
    }
    // Both simulations run in single-player. Access each entity only on its own thread.
    void syncHost(Level& level) {
        std::lock_guard lock(guard);
        if (serverOwner && serverOwner != host) {
            if (auto* old = level.getPlayer(*serverOwner)) {
                if (auto h = old->getEntityContext().tryGetComponent<MaxAutoStepComponent>())
                    h->mValue = authoritative.restore(h->mValue);
            }
            authoritative = {};
            serverOwner.reset();
        }
        if (!host || !player) return;
        auto* p = level.getPlayer(*host);
        if (!p || p->getRuntimeID().rawID != *player) return;
        auto h = p->getEntityContext().tryGetComponent<MaxAutoStepComponent>();
        if (!h) return;
        serverOwner = host;
        h->mValue   = requested ? authoritative.apply(h->mValue, *requested) : authoritative.restore(h->mValue);
#ifdef STEP_PROBE
        static int    n   = 0;
        auto          pos = p->getPosition();
        std::ofstream trace(mod.getModDir() / "host.csv", std::ios::app);
        trace << ++n << "," << authoritative.base << "," << float(h->mValue) << "," << pos.x << "," << pos.y << ","
              << pos.z << "," << p->isOnGround() << std::endl;
#endif
    }
    bool enable() {
        StepView::hook();
        auto& bus = EventBus::getInstance();
        serverTick =
            bus.emplaceListener<ServerLevelTickEvent>([this](ServerLevelTickEvent& ev) { syncHost(ev.level()); });
        tick = bus.emplaceListener<ClientLevelTickEvent>([this](ClientLevelTickEvent& ev) { update(ev); });
        exit = bus.emplaceListener<ClientExitLevelEvent>([this](ClientExitLevelEvent&) {
            std::lock_guard lock(guard);
            // The player can already be gone when onLevelExit fires.
            release(nullptr);
            serverOwner.reset();
            authoritative = {};
            bindMenu();
        });
        bindMenu();
        mod.getLogger().info("fABs Accessible Step ready. ModMenuBE settings: {}", menu != nullptr);
        return true;
    }
    bool disable() {
        StepView::unhook();
        auto& bus = EventBus::getInstance();
        bus.removeListener<ServerLevelTickEvent>(serverTick);
        bus.removeListener<ClientLevelTickEvent>(tick);
        bus.removeListener<ClientExitLevelEvent>(exit);
        std::lock_guard lock(guard);
        if (menu && GetModuleHandleW(L"ModMenuBE.dll")) menu->unregister(name);
        menu        = nullptr;
        auto client = ll::service::getClientInstance();
        release(player && client ? client->getLocalPlayer() : nullptr);
        return true;
    }
};
#include "Menu.inl"
} // namespace step
LL_REGISTER_MOD(step::Client, step::Client::self());
