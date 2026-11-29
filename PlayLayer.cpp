#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "core/Hacks.hpp"
#include "SafeMode.hpp"

using namespace geode::prelude;

class $modify(NovaPlayLayer, PlayLayer) {
    struct Fields {
        bool hitboxesForced = false;
        bool playerHidden = false;
    };

    // Noclip + Safe Mode
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        // anticheat spike musi projit, jinak hra beh oznaci jako podezrely
        if (nova::on("noclip") && object != m_anticheatSpike) return;
        nova::SafeModeGuard guard(this);
        PlayLayer::destroyPlayer(player, object);
    }

    // Safe Mode
    void levelComplete() {
        nova::SafeModeGuard guard(this);
        PlayLayer::levelComplete();
    }

    // Instant Complete
    void resetLevel() {
        PlayLayer::resetLevel();
        if (!nova::on("instant-complete")) return;
        Ref<PlayLayer> self = this;
        queueInMainThread([self] {
            if (PlayLayer::get() != self.data()) return;
            if (self->m_levelEndAnimationStarted || self->m_hasCompletedLevel) return;
            self->levelComplete();
        });
    }

    // Show Hitboxes + Hide Player
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        auto f = m_fields.self();

        if (nova::on("show-hitboxes")) {
            f->hitboxesForced = true;
            this->updateDebugDraw();
        }
        else if (f->hitboxesForced) {
            f->hitboxesForced = false;
            if (!m_isDebugDrawEnabled && m_debugDrawNode) {
                m_debugDrawNode->clear();
                m_debugDrawNode->setVisible(false);
            }
        }

        bool hide = nova::on("hide-player");
        if (hide || f->playerHidden) {
            if (m_player1) m_player1->setVisible(!hide);
            if (m_player2 && m_gameState.m_isDualMode) m_player2->setVisible(!hide);
            f->playerHidden = hide;
        }
    }
};
