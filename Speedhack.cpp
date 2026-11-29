#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include "Hacks.hpp"

using namespace geode::prelude;

namespace {

float g_lastPitch = 1.f;

void applyPitch(float pitch) {
    if (pitch == g_lastPitch) return;
    auto engine = FMODAudioEngine::get();
    if (!engine || !engine->m_globalChannel) return;
    engine->m_globalChannel->setPitch(pitch);
    g_lastPitch = pitch;
}

float g_lastFps = 0.f;

// FPS Bypass - nastavi interval vykreslovani (0 = puvodni 60 FPS)
void applyFps() {
    float want = nova::on("fps-bypass") ? nova::value("fps-value", 240.f) : 0.f;
    if (want == g_lastFps) return;
    g_lastFps = want;
    CCDirector::get()->setAnimationInterval(want > 0.f ? 1.0 / want : 1.0 / 60.0);
}

} // namespace

class $modify(NovaScheduler, CCScheduler) {
    void update(float dt) {
        float speed = nova::on("speedhack") ? nova::value("speedhack-value", 1.f) : 1.f;
        applyPitch(nova::on("speedhack-audio") ? speed : 1.f);
        applyFps();
        CCScheduler::update(dt * speed);
    }
};
