#include "../src/CameraRise.h"
#include "../src/Step.h"
#include <cassert>
#include <iostream>
using namespace step;
int main() {
    for (int ms : {150, 300})
        for (int fps : {30, 60, 120, 240}) {
            CameraRise camera;
            assert(camera.sample(0, 10, 10, true, ms) == 10);
            float prev = 10;
            for (int frame = 1; frame <= fps; frame++) {
                double t = double(frame) / fps;
                auto   v = camera.sample(t, 11, 11, true, ms);
                assert(v >= prev && v <= 11);
                if (frame == 1) assert(v < 10.6f);
                if (t >= ms / 1000.0 + .01) assert(v > 10.95f);
                prev = v;
            }
            assert(prev == 11);
            assert(camera.sample(1.01, 12, 12, false, ms) == 12);
            assert(camera.sample(1.02, 11, 11, true, ms) == 11);
            assert(camera.sample(1.03, 12, 12, true, 0) == 12);
            assert(camera.sample(1.04, 40, 40, true, ms) == 40);
        }
    Settings           old;
    std::istringstream prior("FAS1 0\n\"\" 0 25 -1 25 0\n");
    assert(old.read(prior) && old.cameraMs == 300 && old.defaults.mode == Off);
    old.cameraMs = 230;
    std::stringstream migrated;
    old.write(migrated);
    Settings loaded;
    assert(loaded.read(migrated) && loaded.cameraMs == 230);
    std::cout << "PASS camera easing at 30/60/120/240 fps, jump and fall reset, vanilla setting, config migration\n";
    Settings s;
    auto&    p = s.defaults;
    assert(s.cameraMs == 300);
    assert(p.mode == Step && !p.full);
    assert(p.height(.5625f, false, false, false, false) == 1.25f);
    assert(p.height(.5625f, true, true, true, true) == .5625f);
    p.walk   = 20;
    p.sneak  = 5;
    p.sprint = 40;
    for (int mask = 0; mask < 16; mask++) {
        bool  sneak = mask & 1, run = mask & 2, held = mask & 4, forward = mask & 8;
        float expected = sneak ? .25f : run || (held && forward) ? 2.f : 1.f;
        assert(p.height(.6f, sneak, run, held, forward) == expected);
    }
    assert(p.slider(.519) == 25 && p.slider(1) == 50 && p.slider(0) == 0);
    p.full = true;
    assert(p.slider(.519) == 103 && p.slider(1) == 200 && p.slider(0) == 0);
    s.toggleWorld("alpha");
    s.current("alpha").mode = Off;
    s.current("beta").mode  = AutoJump;
    assert(s.current("alpha").mode == Off && s.defaults.mode == AutoJump);
    for (auto id : {"alpha", "beta"}) assert(s.current(id).height(.5625f, false, true, true, true) == .5625f);
    s.language = 3;
    std::stringstream file;
    s.write(file);
    Settings copy;
    assert(copy.read(file) && copy.language == 3 && copy.current("alpha").mode == Off);
    copy.toggleWorld("alpha");
    assert(copy.current("alpha").mode == AutoJump);
    for (auto text :
         {"", "FAS1 0", "FAS1 9\n\"\" 1 25 -1 25 0", "FAS1 0\n\"\" 1 999 -1 25 0", "FAS1 0\n\"\" 4 0 0 0 0"}) {
        std::istringstream bad(text);
        assert(!copy.read(bad));
        assert(copy.defaults.mode == AutoJump);
    }
    Override<float> h;
    float           value = h.apply(.6f, 1.25f);
    assert(h.restore(value) == .6f);
    value = h.apply(.6f, 1.25f);
    assert(h.restore(.75f) == .75f);
    Override<bool> jump;
    assert(!jump.apply(true, false) && jump.restore(false));
    std::cout << "PASS defaults, 16 input combinations, modes, both ranges, profiles, persistence, invalid input and "
                 "restoration\n";
}
