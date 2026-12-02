#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <ctime>
#include "Hacks.hpp"
#include "SafeMode.hpp"
#include "Stats.hpp"
#include "Hitboxes.hpp"
#include "Macro.hpp"

using namespace geode::prelude;

namespace {

// true = volani delayedResetLevel prislo z naseho Respawn Time, ne z hry
bool g_ownRespawn = false;

std::string clockString() {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    return fmt::format("{:02}:{:02}:{:02}", tm.tm_hour, tm.tm_min, tm.tm_sec);
}

} // namespace

class $modify(NovaPlayLayer, PlayLayer) {
    struct Fields {
        bool hitboxesForced = false;
        bool playerHidden = false;
        CCLabelBMFont* status = nullptr;
        CCLabelBMFont* cheatDot = nullptr;
        int clickTimer = 0;
        bool clickDown = false;
        float fps = 60.f;
        std::vector<Ref<StartPosObject>> startPos;
        int startPosIndex = -1; // -1 = zacatek levelu
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        auto& s = nova::stats();
        if (s.sessionStart == 0.0) s.sessionStart = nova::nowSeconds();

        // Force Platformer
        if (nova::on("force-platformer")) {
            m_isPlatformer = true;
            if (m_player1) m_player1->togglePlatformerMode(true);
            if (m_player2) m_player2->togglePlatformerMode(true);
        }

        // Player on Top
        if (nova::on("player-on-top")) {
            for (auto p : {m_player1, m_player2}) {
                if (p && p->getParent()) p->getParent()->reorderChild(p, 99999);
            }
        }

        // StartPos Switcher - vychozi je start pos, ktery vybrala hra
        for (size_t i = 0; i < m_fields->startPos.size(); ++i) {
            if (m_fields->startPos[i].data() == m_startPosObject) m_fields->startPosIndex = static_cast<int>(i);
        }

        // Status labely
        auto win = CCDirector::get()->getWinSize();
        auto f = m_fields.self();
        f->status = CCLabelBMFont::create("", "bigFont.fnt");
        f->status->setAnchorPoint({0.f, 1.f});
        f->status->setPosition({5.f, win.height - 5.f});
        f->status->setID("status"_spr);
        this->addChild(f->status, 1000);

        f->cheatDot = CCLabelBMFont::create(".", "bigFont.fnt");
        f->cheatDot->setAnchorPoint({1.f, 0.f});
        f->cheatDot->setPosition({win.width - 4.f, 0.f});
        f->cheatDot->setID("cheat-indicator"_spr);
        this->addChild(f->cheatDot, 1000);
        return true;
    }

    // StartPos Switcher - sber start posu pri nacitani levelu
    void addObject(GameObject* object) {
        // Show Layout - dekorace se skryji (projevi se pri nacteni levelu)
        if (object && nova::on("show-layout")
            && (object->m_objectType == GameObjectType::Decoration || object->m_isDecoration)) {
            object->m_isHide = true;
        }
        PlayLayer::addObject(object);
        if (object && object->m_objectID == 31) {
            m_fields->startPos.push_back(static_cast<StartPosObject*>(object));
        }
    }

    void switchStartPos(int dir) {
        auto f = m_fields.self();
        int count = static_cast<int>(f->startPos.size());
        if (count == 0) return;
        f->startPosIndex += dir;
        if (f->startPosIndex >= count) f->startPosIndex = -1;
        if (f->startPosIndex < -1) f->startPosIndex = count - 1;
        m_startPosObject = f->startPosIndex < 0 ? nullptr : f->startPos[f->startPosIndex].data();
        if (m_isPracticeMode) this->resetLevelFromStart();
        else this->resetLevel();
    }

    // Noclip (+ Noclip Limits) + Safe Mode + Best Run + Respawn Time
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        // anticheat spike musi projit, jinak hra beh oznaci jako podezrely
        if (nova::on("noclip") && object != m_anticheatSpike) {
            auto& s = nova::stats();
            bool limitHit = false;
            if (nova::on("noclip-limit")) {
                float acc = s.frames ? 100.f * (s.frames - s.deadFrames) / s.frames : 100.f;
                limitHit = acc < nova::value("noclip-limit-acc", 90.f);
            }
            if (!limitHit) {
                s.deadThisFrame = true;
                return;
            }
        }
        bool wasDead = player && player->m_isDead;
        if (object != m_anticheatSpike && player && !wasDead) {
            nova::stats().recordRun(this->getCurrentPercent());
        }
        {
            nova::SafeModeGuard guard(this);
            PlayLayer::destroyPlayer(player, object);
        }

        // Respawn Time - vlastni zpozdeni respawnu
        if (nova::on("respawn-time") && object != m_anticheatSpike && player == m_player1
            && !wasDead && player->m_isDead) {
            Ref<PlayLayer> self = this;
            this->runAction(CCSequence::create(
                CCDelayTime::create(nova::value("respawn-time-value", 0.5f)),
                CallFuncExt::create([self] {
                    if (PlayLayer::get() != self.data() || !self->m_player1 || !self->m_player1->m_isDead) return;
                    g_ownRespawn = true;
                    self->delayedResetLevel();
                    g_ownRespawn = false;
                }),
                nullptr
            ));
        }
    }

    // Respawn Time - puvodni respawn hry se pri zapnutem hacku preskoci
    void delayedResetLevel() {
        if (nova::on("respawn-time") && !g_ownRespawn) return;
        PlayLayer::delayedResetLevel();
    }

    // Safe Mode
    void levelComplete() {
        nova::stats().recordRun(100.f);
        nova::SafeModeGuard guard(this);
        PlayLayer::levelComplete();
    }

    // No New Best Popup
    void showNewBest(bool newReward, int orbs, int diamonds, bool demonKey, bool noRetry, bool noTitle) {
        if (nova::on("no-new-best")) return;
        PlayLayer::showNewBest(newReward, orbs, diamonds, demonKey, noRetry, noTitle);
    }

    // No Circle Effect
    void spawnCircle() {
        if (nova::on("no-circle-effect")) return;
        PlayLayer::spawnCircle();
    }

    // Instant Complete + reset statistik
    void resetLevel() {
        PlayLayer::resetLevel();
        nova::macro::onReset(this);
        auto& s = nova::stats();
        s.resetAttempt();
        s.runStart = this->getCurrentPercent();

        if (!nova::on("instant-complete")) return;
        Ref<PlayLayer> self = this;
        queueInMainThread([self] {
            if (PlayLayer::get() != self.data()) return;
            if (self->m_levelEndAnimationStarted || self->m_hasCompletedLevel) return;
            self->levelComplete();
        });
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        auto f = m_fields.self();
        auto& s = nova::stats();

        // Noclip statistiky
        s.frames++;
        if (s.deadThisFrame) {
            s.deadFrames++;
            if (!s.wasDead) s.noclipDeaths++;
        }
        s.wasDead = s.deadThisFrame;
        s.deadThisFrame = false;

        // Show Hitboxes
        if (nova::wantHitboxes(this)) {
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

        // Hide Player
        bool hide = nova::on("hide-player");
        if (hide || f->playerHidden) {
            if (m_player1) m_player1->setVisible(!hide);
            if (m_player2 && m_gameState.m_isDualMode) m_player2->setVisible(!hide);
            f->playerHidden = hide;
        }

        // Auto Clicker
        if (nova::on("auto-clicker") && !m_isPaused) {
            int interval = std::max(1, static_cast<int>(nova::value("auto-clicker-interval", 5.f)));
            if (++f->clickTimer >= interval) {
                f->clickTimer = 0;
                f->clickDown = !f->clickDown;
                this->handleButton(f->clickDown, 1, true);
            }
        }
        else if (f->clickDown) {
            f->clickDown = false;
            this->handleButton(false, 1, true);
        }

        this->updateStatus();
    }

    void updateStatus() {
        auto f = m_fields.self();
        if (!f->status) return;
        auto& s = nova::stats();

        float realDt = CCDirector::get()->getDeltaTime();
        if (realDt > 0.f) f->fps = f->fps * 0.9f + (1.f / realDt) * 0.1f;

        double now = nova::nowSeconds();
        while (!s.clicks.empty() && now - s.clicks.front() > 1.0) s.clicks.pop_front();

        bool hidden = nova::on("hide-status");
        float scale = nova::value("status-scale", 0.4f);
        auto opacity = static_cast<GLubyte>(nova::value("status-opacity", 0.8f) * 255.f);

        std::string text;
        auto line = [&](std::string const& l) { text += l; text += '\n'; };

        if (nova::on("status-testmode") && m_isTestMode) line("Testmode");
        if (nova::on("status-fps")) line(fmt::format("FPS: {}", static_cast<int>(f->fps + 0.5f)));
        if (nova::on("status-cps")) line(fmt::format("CPS: {}", s.clicks.size()));
        if (nova::on("status-noclip-acc")) {
            float acc = s.frames ? 100.f * (s.frames - s.deadFrames) / s.frames : 100.f;
            line(fmt::format("Accuracy: {:.2f}%", acc));
        }
        if (nova::on("status-noclip-deaths")) line(fmt::format("Deaths: {}", s.noclipDeaths));
        if (nova::on("status-attempts")) line(fmt::format("Attempt {}", m_attempts));
        if (nova::on("status-jumps")) line(fmt::format("Jumps: {}", s.jumps));
        if (nova::on("status-percent")) line(fmt::format("{:.2f}%", this->getCurrentPercent()));
        if (nova::on("status-level-time")) line(fmt::format("Time: {:.2f}s", m_gameState.m_levelTime));
        if (nova::on("status-session")) {
            int sec = static_cast<int>(now - s.sessionStart);
            line(fmt::format("Session: {}:{:02}:{:02}", sec / 3600, (sec / 60) % 60, sec % 60));
        }
        if (nova::on("status-clock")) line(clockString());
        if (nova::on("status-frames")) line(fmt::format("Frame: {}", s.frames));
        if (nova::on("startpos-switcher") && !f->startPos.empty()) {
            line(fmt::format("StartPos {}/{}", f->startPosIndex + 1, f->startPos.size()));
        }
        if (nova::on("status-best-run")) line(fmt::format("Best Run: {:.0f}-{:.0f}%", s.bestFrom, s.bestTo));
        if (m_player1) {
            if (nova::on("status-position")) {
                auto p = m_player1->getPosition();
                line(fmt::format("X: {:.1f} Y: {:.1f}", p.x, p.y));
            }
            if (nova::on("status-velocity")) line(fmt::format("Y Vel: {:.2f}", m_player1->m_yVelocity));
            if (nova::on("status-dead")) line(fmt::format("Dead: {}", m_player1->m_isDead ? "yes" : "no"));
        }

        f->status->setString(text.c_str());
        f->status->setScale(scale);
        f->status->setOpacity(opacity);
        f->status->setVisible(!hidden && !text.empty());

        bool cheats = nova::Hacks::get().safeModeActive();
        f->cheatDot->setColor(cheats ? ccColor3B{255, 60, 60} : ccColor3B{60, 255, 60});
        f->cheatDot->setVisible(!hidden && nova::on("status-cheat-indicator"));
    }
};

namespace nova {

void switchStartPos(int dir) {
    if (auto pl = PlayLayer::get()) {
        static_cast<NovaPlayLayer*>(pl)->switchStartPos(dir);
    }
}

} // namespace nova
