#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include "Hacks.hpp"
#include "Stats.hpp"
#include "Extrapolation.hpp"
#include "Hitboxes.hpp"
#include "Macro.hpp"

using namespace geode::prelude;

class $modify(NovaBaseGameLayer, GJBaseGameLayer) {
    bool isPlayLayer() {
        return static_cast<GJBaseGameLayer*>(PlayLayer::get()) == this;
    }

    // Frame Extrapolation: pred fyzikou vratit skutecne polohy, po ni posunout vykresleni
    void update(float dt) {
        bool pl = this->isPlayLayer();
        if (pl) {
            nova::extra::restore(this);
            nova::extra::beginFrame(this, dt);
            // Click Between Steps - vstup se zpracuje mezi kroky fyziky, ne az na konci snimku
            if (nova::on("click-between-steps")) m_clickBetweenSteps = true;
            // Replay - poslat nahrane vstupy pro aktualni krok
            nova::macro::playFrame(this);
        }
        GJBaseGameLayer::update(dt);
        if (pl) nova::extra::apply(this);
    }

    // Show Hitboxes: v PlayLayer docasne zapne debug draw i mimo practice
    void updateDebugDraw() {
        if (!nova::wantHitboxes(this) || !this->isPlayLayer()) {
            return GJBaseGameLayer::updateDebugDraw();
        }
        bool old = m_isDebugDrawEnabled;
        m_isDebugDrawEnabled = true;
        GJBaseGameLayer::updateDebugDraw();
        m_isDebugDrawEnabled = old;
        if (m_debugDrawNode) m_debugDrawNode->setVisible(true);
    }

    // No Pulse - objekty nepulzuji do hudby: vizualizer dostane "ticho"
    void updateAudioVisualizer() {
        auto engine = FMODAudioEngine::get();
        if (!nova::on("no-pulse") || !engine || !this->isPlayLayer()) {
            return GJBaseGameLayer::updateAudioVisualizer();
        }
        float p1 = engine->m_pulse1, p2 = engine->m_pulse2, p3 = engine->m_pulse3;
        engine->m_pulse1 = engine->m_pulse2 = engine->m_pulse3 = 0.f;
        GJBaseGameLayer::updateAudioVisualizer();
        engine->m_pulse1 = p1;
        engine->m_pulse2 = p2;
        engine->m_pulse3 = p3;
    }

    // No Shake
    void shakeCamera(float duration, float strength, float interval) {
        if (nova::on("no-shake")) return;
        // No End Shake - otresy pri dokonceni levelu
        if (nova::on("no-end-shake") && this->isPlayLayer() && m_levelEndAnimationStarted) return;
        GJBaseGameLayer::shakeCamera(duration, strength, interval);
    }

    // No Camera Zoom (zoom triggery se ignoruji)
    void updateZoom(float zoom, float duration, int easing, float rate, int uniqueID, int controlID) {
        if (nova::on("no-camera-zoom") && this->isPlayLayer()) return;
        GJBaseGameLayer::updateZoom(zoom, duration, easing, rate, uniqueID, controlID);
    }

    // No Mirror
    void toggleFlipped(bool flip, bool noEffects) {
        if (nova::on("no-mirror") && this->isPlayLayer()) return;
        GJBaseGameLayer::toggleFlipped(flip, noEffects);
    }

    // CPS pocitadlo
    void handleButton(bool down, int button, bool isPlayer1) {
        bool pl = this->isPlayLayer();
        if (pl) nova::macro::record(this, button, down, isPlayer1);
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
        if (down && pl) {
            nova::stats().clicks.push_back(nova::nowSeconds());
        }
    }
};
