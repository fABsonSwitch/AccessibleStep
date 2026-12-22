// ModMenuBE copies text and holds callbacks on its render thread.
struct Labels {
    const char *mode, *choices, *tip, *local, *copy, *range, *warning, *walk, *sneak, *sprint, *base, *reset, *language,
        *units, *heights;
};
constexpr Labels words[] = {
    {"Step assistance",
     "Off\0Step\0Auto Jump\0",        "Step up smoothly, jump automatically or turn both off.",
     "Only in this world",   "Copy your defaults for this world. Switch off to discard its changes.",
     "Full range",        "Allow up to 10 blocks. High steps can cause position corrections on servers.",
     "Walking",   "Sneaking",
     "Sprinting", "Use vanilla height when sneaking",
     "Reset heights",      "Language",
     "Blocks, in increments of 0.05. Walking and sprinting start at 1.25.", "Step height"      },
    {"Assistenza",
     "No\0Passo\0Salto automatico\0", "Sali senza saltare, salta automaticamente o disattiva entrambe le opzioni.",
     "Solo in questo mondo", "Copia le impostazioni globali. Disattiva per eliminare le modifiche locali.",
     "Intervallo esteso", "Fino a 10 blocchi. I server potrebbero correggere la posizione.",
     "Camminata", "Movimento furtivo",
     "Scatto",    "Altezza originale in modalità furtiva",
     "Ripristina altezze", "Lingua",
     "Incrementi di 0,05 blocchi. Camminata e scatto partono da 1,25.",     "Altezza del passo"},
    {"Помощь при подъёме",
     "Выкл.\0Шаг\0Автопрыжок\0",      "Подниматься без прыжка, прыгать автоматически или отключить помощь.",
     "Только в этом мире",   "Скопировать общие настройки. При отключении местные изменения удалятся.",
     "Полный диапазон",   "До 10 блоков. Сервер может вернуть игрока на прежнее место.",
     "Ходьба",    "Красться",
     "Бег",       "Обычная высота при подкрадывании",
     "Сбросить высоту",    "Язык",
     "Шаг настройки — 0,05 блока. По умолчанию для ходьбы и бега — 1,25.",  "Высота шага"      },
    {"跨步辅助",
     "关闭\0跨步\0自动跳跃\0",        "平稳跨上方块、自动跳跃或关闭辅助。",
     "仅在此世界生效",       "复制全局设置。关闭后将删除此世界的自定义设置。",
     "完整范围",          "最高可达 10 格。高度过大时，服务器可能会回退玩家位置。",
     "行走",      "潜行",
     "疾跑",      "潜行时使用原版高度",
     "重置高度",           "语言",
     "每次调整 0.05 格。行走和疾跑默认为 1.25 格。",                        "跨步高度"         }
};

void Client::bindMenu() {
    auto lib = GetModuleHandleW(L"ModMenuBE.dll");
    if (!lib) return;
    auto get = reinterpret_cast<ModMenu_GetApiFn>(GetProcAddress(lib, "ModMenu_GetApi"));
    if (!get || !(menu = get(1)) || !menu->beginScreen(name, name)) return;
    auto& t = words[prefs.language];
    menu->addEnum(
        name,
        "mode",
        t.mode,
        t.tip,
        t.choices,
        [](void*) -> int64_t {
            auto&           c = self();
            std::lock_guard lock(c.guard);
            return c.profile().mode;
        },
        [](void*, int64_t value) {
            if (value < 0 || value > 2) return;
            auto&           c = self();
            std::lock_guard lock(c.guard);
            c.profile().mode = int(value);
            c.save();
        },
        nullptr
    );
    if (!world.empty())
        menu->addBool(
            name,
            "local",
            t.local,
            t.copy,
            [](void*) -> int {
                auto&           c = self();
                std::lock_guard lock(c.guard);
                return c.prefs.worlds.contains(c.world);
            },
            [](void*, int v) {
                auto&           c = self();
                std::lock_guard lock(c.guard);
                if (bool(v) != c.prefs.worlds.contains(c.world)) c.prefs.toggleWorld(c.world);
                c.save();
                c.bindMenu();
            },
            nullptr
        );
    static constexpr char const* camera[] =
        {"Camera smoothing (ms)", "Fluidità della visuale (ms)", "Сглаживание камеры (мс)", "镜头平滑（毫秒）"};
    static constexpr char const* hint[] = {
        "Higher values soften the rise. Set to 0 for the original camera.",
        "Prova 300 per una salita graduale. Zero mantiene la visuale originale.",
        "300 смягчает подъём. Ноль возвращает обычную камеру.",
        "建议设为 300，设为 0 恢复原版镜头。"
    };
    menu->addInt(
        name,
        "camera",
        camera[prefs.language],
        hint[prefs.language],
        0,
        300,
        [](void*) -> int64_t {
            auto&           c = self();
            std::lock_guard lock(c.guard);
            return c.prefs.cameraMs;
        },
        [](void*, int64_t n) {
            auto&           c = self();
            std::lock_guard lock(c.guard);
            c.prefs.cameraMs = int(std::clamp<int64_t>(n, 0, 300));
            c.save();
        },
        nullptr
    );
    menu->addHeader(name, t.heights);
    menu->addBool(
        name,
        "range",
        t.range,
        t.warning,
        [](void*) -> int {
            auto&           c = self();
            std::lock_guard lock(c.guard);
            return c.profile().full;
        },
        [](void*, int v) {
            auto&           c = self();
            std::lock_guard lock(c.guard);
            c.profile().full = bool(v);
            c.save();
            c.bindMenu();
        },
        nullptr
    );
    static int Profile::* fields[] = {&Profile::walk, &Profile::sneak, &Profile::sprint};
    const char*           ids[]    = {"walk", "sneak", "sprint"};
    const char*           titles[] = {t.walk, t.sneak, t.sprint};
    for (int k = 0; k < 3; k++) {
        if (k == 1) {
            menu->addBool(
                name,
                "vanilla",
                t.base,
                nullptr,
                [](void*) -> int {
                    auto&           c = self();
                    std::lock_guard lock(c.guard);
                    return c.profile().sneak < 0;
                },
                [](void*, int v) {
                    auto&           c = self();
                    std::lock_guard lock(c.guard);
                    c.profile().sneak = v ? -1 : 12;
                    c.save();
                    c.bindMenu();
                },
                nullptr
            );
            if (profile().sneak < 0) continue;
        }
        menu->addFloat(
            name,
            ids[k],
            titles[k],
            t.units,
            0,
            profile().limit() / 20.,
            0.0,
            "%.2f",
            [](void* u) {
                auto&           c = self();
                std::lock_guard lock(c.guard);
                return (c.profile().*(*static_cast<int Profile::**>(u))) / 20.;
            },
            [](void* u, double v) {
                if (!std::isfinite(v)) return;
                auto&           c = self();
                std::lock_guard lock(c.guard);
                auto&           p     = c.profile();
                int&            value = p.*(*static_cast<int Profile::**>(u));
                int             n     = p.slider((v + 1e-7) / (p.limit() / 20.));
                if (n != value) {
                    value = n;
                    c.save();
                }
            },
            &fields[k]
        );
    }
    menu->addButton(
        name,
        "reset",
        t.reset,
        t.units,
        [](void*) {
            auto&           c = self();
            std::lock_guard lock(c.guard);
            auto&           p    = c.profile();
            int             mode = p.mode;
            p                    = {};
            p.mode               = mode;
            c.save();
            c.bindMenu();
        },
        nullptr
    );
    menu->addEnum(
        name,
        "language",
        t.language,
        nullptr,
        "English\0Italiano\0Русский\0简体中文\0",
        [](void*) -> int64_t {
            auto&           c = self();
            std::lock_guard lock(c.guard);
            return c.prefs.language;
        },
        [](void*, int64_t v) {
            if (v < 0 || v > 3) return;
            auto&           c = self();
            std::lock_guard lock(c.guard);
            c.prefs.language = int(v);
            c.save();
            c.bindMenu();
        },
        nullptr
    );
}
