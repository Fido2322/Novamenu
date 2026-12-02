#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include "Hacks.hpp"
#include "Stats.hpp"
#include "Extrapolation.hpp"

using namespace geode::prelude;

class $modify(NovaPlayerObject, PlayerObject) {
    void update(float dt) {
        bool inLevel = PlayLayer::get() != nullptr;

        // Freeze Player
        if (inLevel && nova::on("freeze-player")) return;

        CCPoint before = this->getPosition();
        float beforeRot = this->getRotation();
        PlayerObject::update(dt);
        if (!inLevel) return;
        nova::extra::playerStep(this, before, beforeRot);

        // Jump Hack - hrac je porad "na zemi", takze muze skocit i ve vzduchu
        if (nova::on("jump-hack")) m_isOnGround = true;

        // Trail
        if (m_regularTrail) {
            if (nova::on("no-trail")) m_regularTrail->setVisible(false);
            else if (nova::on("trail-always-on")) m_regularTrail->setVisible(true);
        }
        if (m_waveTrail && nova::on("no-wave-trail")) m_waveTrail->setVisible(false);
        if (m_dashFireSprite && nova::on("no-dash-fire")) m_dashFireSprite->setVisible(false);
        if (m_robotFire && nova::on("no-robot-fire")) m_robotFire->setVisible(false);
    }

    // Jumps pocitadlo
    void incrementJumps() {
        PlayerObject::incrementJumps();
        if (PlayLayer::get()) nova::stats().jumps++;
    }

    // No Ghost Trail
    void toggleGhostEffect(GhostType type) {
        if (nova::on("no-ghost-trail")) type = GhostType::Disabled;
        PlayerObject::toggleGhostEffect(type);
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

    // No Circle Effect
    void spawnCircle() {
        if (nova::on("no-circle-effect")) return;
        PlayerObject::spawnCircle();
    }

    void spawnDualCircle() {
        if (nova::on("no-circle-effect")) return;
        PlayerObject::spawnDualCircle();
    }

    // No Spider Dash
    void playSpiderDashEffect(CCPoint from, CCPoint to) {
        if (nova::on("no-spider-dash")) return;
        PlayerObject::playSpiderDashEffect(from, to);
    }

    // No Portal Circle
    void spawnPortalCircle(ccColor3B color, float startRadius) {
        if (nova::on("no-portal-circle")) return;
        PlayerObject::spawnPortalCircle(color, startRadius);
    }
};
