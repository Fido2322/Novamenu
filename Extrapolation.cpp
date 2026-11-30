#include "Extrapolation.hpp"
#include "Hacks.hpp"
#include <algorithm>

using namespace geode::prelude;

namespace nova::extra {

namespace {

// Delka fyzikalniho kroku - GD 2.2 pocita fyziku 240x za sekundu (vychozi TPS)
constexpr double STEP = 1.0 / 240.0;
// Vetsi posun za krok = teleport/portal, ten neextrapolujeme
constexpr float MAX_PLAYER_STEP = 60.f;
constexpr float MAX_CAMERA_STEP = 200.f;

struct PlayerTrack {
    CCPoint prev;
    CCPoint cur;
    CCPoint real;
    bool valid = false;
    bool shifted = false;
};

struct State {
    GJBaseGameLayer* layer = nullptr;
    PlayerTrack p1;
    PlayerTrack p2;
    CCPoint cameraStart;
    CCPoint cameraReal;
    bool cameraShifted = false;
    int steps = 0;
};

State g;

bool active(GJBaseGameLayer* layer) {
    return nova::on("frame-extrapolation") && layer
        && static_cast<GJBaseGameLayer*>(PlayLayer::get()) == layer;
}

void shiftPlayer(PlayerObject* p, PlayerTrack& t, float frac) {
    t.shifted = false;
    if (!p || !t.valid || p->m_isDead) return;
    CCPoint d = t.cur - t.prev;
    if (d.getLength() > MAX_PLAYER_STEP) return;
    t.real = p->getPosition();
    // CCSprite::setPosition = jen vykresleni, PlayerObject si fyzikalni polohu drzi zvlast
    p->CCSprite::setPosition(t.real + d * frac);
    t.shifted = true;
}

} // namespace

void restore(GJBaseGameLayer* layer) {
    if (g.layer != layer) return;
    if (g.p1.shifted && layer->m_player1) layer->m_player1->CCSprite::setPosition(g.p1.real);
    if (g.p2.shifted && layer->m_player2) layer->m_player2->CCSprite::setPosition(g.p2.real);
    if (g.cameraShifted && layer->m_objectLayer) layer->m_objectLayer->setPosition(g.cameraReal);
    g.p1.shifted = g.p2.shifted = g.cameraShifted = false;
}

void beginFrame(GJBaseGameLayer* layer) {
    if (g.layer != layer) {
        g = State{};
        g.layer = layer;
    }
    g.steps = 0;
    g.p1.valid = g.p2.valid = false;
    if (layer->m_objectLayer) g.cameraStart = layer->m_objectLayer->getPosition();
}

void playerStep(PlayerObject* player, CCPoint before) {
    auto layer = g.layer;
    if (!layer || !active(layer)) return;
    PlayerTrack* t = nullptr;
    if (player == layer->m_player1) {
        t = &g.p1;
        g.steps++;
    }
    else if (player == layer->m_player2) {
        t = &g.p2;
    }
    if (!t) return;
    t->prev = before;
    t->cur = player->getPosition();
    t->valid = true;
}

void apply(GJBaseGameLayer* layer) {
    if (!active(layer) || g.layer != layer || g.steps == 0) return;
    if (auto pl = PlayLayer::get(); pl && pl->m_isPaused) return;

    // zlomek kroku, ktery uz uplynul, ale fyzika ho jeste nespocitala
    float frac = static_cast<float>(std::clamp(layer->m_extraDelta / STEP, 0.0, 1.0));
    if (frac <= 0.f) return;

    shiftPlayer(layer->m_player1, g.p1, frac);
    if (layer->m_gameState.m_isDualMode) shiftPlayer(layer->m_player2, g.p2, frac);

    if (layer->m_objectLayer) {
        CCPoint now = layer->m_objectLayer->getPosition();
        CCPoint perStep = (now - g.cameraStart) / static_cast<float>(g.steps);
        if (perStep.getLength() <= MAX_CAMERA_STEP) {
            g.cameraReal = now;
            layer->m_objectLayer->setPosition(now + perStep * frac);
            g.cameraShifted = true;
        }
    }
}

} // namespace nova::extra
