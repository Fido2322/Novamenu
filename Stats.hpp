#pragma once
#include <chrono>
#include <deque>

namespace nova {

// Sdilene statistiky pro Status labely (plni je hooky PlayLayer/PlayerObject/GJBaseGameLayer)
struct Stats {
    int frames = 0;          // snimky od posledniho restartu
    int deadFrames = 0;      // snimky, kdy by hrac bez noclipu umrel
    int noclipDeaths = 0;
    bool deadThisFrame = false;
    bool wasDead = false;
    int jumps = 0;
    std::deque<double> clicks; // casy kliknuti (pro CPS)
    float runStart = 0.f;
    float bestFrom = 0.f;
    float bestTo = 0.f;
    double sessionStart = 0.0;

    void resetAttempt() {
        frames = deadFrames = noclipDeaths = jumps = 0;
        deadThisFrame = wasDead = false;
    }
    void recordRun(float end) {
        if (end - runStart > bestTo - bestFrom) {
            bestFrom = runStart;
            bestTo = end;
        }
    }
};

// StartPos Switcher (implementace v PlayLayer.cpp), dir = -1 / +1
void switchStartPos(int dir);

inline Stats& stats() {
    static Stats s;
    return s;
}

inline double nowSeconds() {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}

} // namespace nova
