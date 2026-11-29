#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include "core/Hacks.hpp"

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

} // namespace

class $modify(NovaScheduler, CCScheduler) {
    void update(float dt) {
        float speed = nova::on("speedhack") ? nova::value("speedhack-value", 1.f) : 1.f;
        applyPitch(nova::on("speedhack-audio") ? speed : 1.f);
        CCScheduler::update(dt * speed);
    }
};
