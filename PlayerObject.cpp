#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include "core/Hacks.hpp"

using namespace geode::prelude;

class $modify(NovaPlayerObject, PlayerObject) {
    // Freeze Player + Jump Hack
    void update(float dt) {
        bool inLevel = PlayLayer::get() != nullptr;
        if (inLevel && nova::on("freeze-player")) return;

        PlayerObject::update(dt);

        // hrac je porad "na zemi", takze muze skocit i ve vzduchu
        if (inLevel && nova::on("jump-hack")) m_isOnGround = true;
    }

    // No Death Effect
    void playDeathEffect() {
        if (nova::on("no-death-effect")) return;
        PlayerObject::playDeathEffect();
    }

    // No Respawn Flash
    void playSpawnEffect() {
        if (nova::on("no-respawn-flash")) return;
        PlayerObject::playSpawnEffect();
    }
};
