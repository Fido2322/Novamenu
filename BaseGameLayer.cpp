#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include "core/Hacks.hpp"

using namespace geode::prelude;

class $modify(NovaBaseGameLayer, GJBaseGameLayer) {
    // Show Hitboxes: v PlayLayer docasne zapne debug draw i mimo practice
    void updateDebugDraw() {
        bool force = nova::on("show-hitboxes")
            && static_cast<GJBaseGameLayer*>(PlayLayer::get()) == this;
        if (!force) return GJBaseGameLayer::updateDebugDraw();

        bool old = m_isDebugDrawEnabled;
        m_isDebugDrawEnabled = true;
        GJBaseGameLayer::updateDebugDraw();
        m_isDebugDrawEnabled = old;
        if (m_debugDrawNode) m_debugDrawNode->setVisible(true);
    }

    // No Shake
    void shakeCamera(float duration, float strength, float interval) {
        if (nova::on("no-shake")) return;
        GJBaseGameLayer::shakeCamera(duration, strength, interval);
    }
};
