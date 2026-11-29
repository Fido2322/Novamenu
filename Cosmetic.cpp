#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/HardStreak.hpp>
#include <Geode/modify/UILayer.hpp>
#include "Hacks.hpp"

using namespace geode::prelude;

// No Particles (jen uvnitr levelu, menu zustanou beze zmeny)
class $modify(NovaParticleSystemQuad, CCParticleSystemQuad) {
    void draw() {
        if (nova::on("no-particles") && PlayLayer::get()) return;
        CCParticleSystemQuad::draw();
    }
};

// No Glow - glow se pridava pri vytvareni objektu, proto az po znovunacteni levelu
class $modify(NovaGameObject, GameObject) {
    void addGlow(std::string frame) {
        if (nova::on("no-glow")) return;
        GameObject::addGlow(frame);
    }
};

// Solid Wave Trail - normalni blending misto aditivniho
class $modify(NovaHardStreak, HardStreak) {
    void updateStroke(float dt) {
        HardStreak::updateStroke(dt);
        if (nova::on("solid-wave-trail")) {
            this->setBlendFunc({GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA});
        }
    }
};

// Hide Pause Button
class $modify(NovaUILayer, UILayer) {
    bool init(GJBaseGameLayer* layer) {
        if (!UILayer::init(layer)) return false;
        if (nova::on("hide-pause-button") && m_pauseBtn) m_pauseBtn->setVisible(false);
        return true;
    }
};
