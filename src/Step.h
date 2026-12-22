#pragma once
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>

namespace step {
enum Mode { Off, Step, AutoJump };
struct Profile {
    int mode = Step;
    // Twentieths of a block. The special sneak value follows the player's base height.
    int  walk = 25, sneak = -1, sprint = 25;
    bool full = false;


    int limit() const { return full ? 200 : 50; }
    int slider(double fraction) const { return int(std::floor(std::clamp(fraction, 0., 1.) * (limit() / 20.) * 20.)); }
    float height(float base, bool crouch, bool running, bool sprintHeld, bool forward) const {
        if (mode != Step) return base;
        int n = crouch ? sneak : (running || (sprintHeld && forward)) ? sprint : walk;
        return n < 0 ? base : n / 20.f;
    }
    bool valid() const {
        return mode >= 0 && mode <= 2 && walk >= 0 && walk <= 200 && sneak >= -1 && sneak <= 200 && sprint >= 0
            && sprint <= 200;
    }
};

struct Settings {
    int                            cameraMs = 300;
    Profile                        defaults;
    std::map<std::string, Profile> worlds;
    int                            language = 0;
    Profile&                       current(std::string const& id) {
        auto it = worlds.find(id);
        return it == worlds.end() ? defaults : it->second;
    }
    void toggleWorld(std::string const& id) {
        if (!id.empty() && !worlds.erase(id)) worlds.emplace(id, defaults);
    }
    void write(std::ostream& out) const {
        out << "FAS2 " << language << ' ' << cameraMs << '\n';
        auto row = [&](std::string const& id, Profile const& p) {
            out << std::quoted(id) << ' ' << p.mode << ' ' << p.walk << ' ' << p.sneak << ' ' << p.sprint << ' '
                << p.full << '\n';
        };
        row("", defaults);
        for (auto const& [id, p] : worlds) row(id, p);
    }
    bool read(std::istream& in) {
        Settings    next;
        std::string tag, id;
        if (!(in >> tag >> next.language) || (tag != "FAS1" && tag != "FAS2") || next.language < 0 || next.language > 3)
            return false;
        if (tag == "FAS2" && (!(in >> next.cameraMs) || next.cameraMs < 0 || next.cameraMs > 300)) return false;
        bool first = true;
        while ((in >> std::ws).peek() != EOF) {
            Profile p;
            if (!(in >> std::quoted(id) >> p.mode >> p.walk >> p.sneak >> p.sprint >> p.full) || !p.valid()
                || id.empty() != first || id.size() > 1024)
                return false;
            if (first) next.defaults = p;
            else if (!next.worlds.emplace(id, p).second) return false;
            first = false;
        }
        if (first || in.bad()) return false;
        *this = std::move(next);
        return true;
    }
};

// Preserve a change made by a different mod while assistance was active.
template <class T>
struct Override {
    T    base{}, last{};
    bool owned = false;
    T    observe(T value) {
        if (!owned || value != last) {
            base  = value;
            owned = false;
        }
        return base;
    }
    T apply(T value, T desired) {
        observe(value);
        owned       = desired != base;
        return last = desired;
    }
    T restore(T value) {
        observe(value);
        owned = false;
        return base;
    }
};
} // namespace step
