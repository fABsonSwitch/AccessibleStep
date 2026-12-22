#pragma once
#include <algorithm>
#include <cmath>

namespace step {
// Render only. Follow a grounded rise over several frames, leaving falls,
// jumps, stance changes and discontinuous camera cuts to the game.
struct CameraRise {
    double last = -1, until = -1;
    float  body = 0, view = 0;
    bool   grounded = false;
    float  sample(double now, float y, float raw, bool onGround, int durationMs) {
        double dt   = now - last;
        float  rise = y - body;
        if (!durationMs || !onGround || !grounded || dt < 0 || dt > .15 || rise < -.01f || rise > 1.26f
            || std::abs(raw - view) > 1.65f) {
            until = -1;
        } else if (rise >= .45f) {
            until = now + durationMs * .0015;
        }
        if (durationMs > 0 && now < until && raw > view) {
            // 95 percent of the distance within the requested interval.
            auto decay = float(std::exp(-3000.0 * dt / durationMs));
            view       = raw - std::min(.85f, (raw - view) * decay);
        } else view = raw;
        last     = now;
        body     = y;
        grounded = onGround;
        return view;
    }
};
} // namespace step
