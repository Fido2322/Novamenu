#include "Extrapolation.hpp"
#include "Hacks.hpp"
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace nova::extra {

namespace {

// Delka fyzikalniho kroku - GD 2.2 pocita fyziku 240x za sekundu
constexpr float STEP = 1.f / 240.f;
// Vetsi posun za krok = teleport/portal, ten nevyhlazujeme
constexpr float MAX_PLAYER_STEP = 60.f;
constexpr float MAX_CAMERA_STEP = 200.f;

struct PlayerTrack {
    CCPoint prev, cur, real;
    float prevRot = 0.f, curRot = 0.f, realRot = 0.f;
    bool valid = false;
    bool shifted = false;
};

struct State {
    GJBaseGameLayer* layer = nullptr;
    PlayerTrack p1, p2;
    CCPoint cameraStart, cameraReal;
    bool cameraShifted = false;
    int steps = 0;
    float acc = 0.f; // cas, ktery fyzika jeste nespocitala (vlastni vypocet)
};

State g;

bool active(GJBaseGameLayer* layer) {
    // kdyz bezi fyzikalni extrapolace z CBF Extrapolate portu, vlastni linearni se vypne
    return nova::on("frame-extrapolation") && !nova::on("physics-extrapolation") && layer
        && static_cast<GJBaseGameLayer*>(PlayLayer::get()) == layer;
}

float angleDiff(float from, float to) {
    float d = std::fmod(to - from, 360.f);
    if (d > 180.f) d -= 360.f;
    if (d < -180.f) d += 360.f;
    return d;
}

// interpolace: mezi predposlednim a poslednim krokem (bez predbihani, zpozdeni 1 krok)
// extrapolace: za posledni krok podle rychlosti (bez zpozdeni, muze predbehnout)
void shiftPlayer(PlayerObject* p, PlayerTrack& t, float frac, bool interp) {
    t.shifted = false;
    if (!p || !t.valid || p->m_isDead) return;
    CCPoint d = t.cur - t.prev;
    if (d.getLength() > MAX_PLAYER_STEP) return;
    float dr = angleDiff(t.prevRot, t.curRot);

    t.real = p->getPosition();
    t.realRot = p->getRotation();
    if (interp) {
        p->CCSprite::setPosition(t.real - d * (1.f - frac));
        p->CCSprite::setRotation(t.realRot - dr * (1.f - frac));
    }
    else {
        p->CCSprite::setPosition(t.real + d * frac);
        p->CCSprite::setRotation(t.realRot + dr * frac);
    }
    t.shifted = true;
}

} // namespace

void restore(GJBaseGameLayer* layer) {
    if (g.layer != layer) return;
    auto back = [](PlayerObject* p, PlayerTrack& t) {
        if (t.shifted && p) {
            p->CCSprite::setPosition(t.real);
            p->CCSprite::setRotation(t.realRot);
        }
        t.shifted = false;
    };
    back(layer->m_player1, g.p1);
    back(layer->m_player2, g.p2);
    if (g.cameraShifted && layer->m_objectLayer) layer->m_objectLayer->setPosition(g.cameraReal);
    g.cameraShifted = false;
}

void beginFrame(GJBaseGameLayer* layer, float dt) {
    if (g.layer != layer) {
        g = State{};
        g.layer = layer;
    }
    g.steps = 0;
    g.p1.valid = g.p2.valid = false;
    g.acc += dt;
    if (layer->m_objectLayer) g.cameraStart = layer->m_objectLayer->getPosition();
}

void playerStep(PlayerObject* player, CCPoint before, float beforeRot) {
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
    t->prevRot = beforeRot;
    t->curRot = player->getRotation();
    t->valid = true;
}

void apply(GJBaseGameLayer* layer) {
    if (!active(layer) || g.layer != layer) return;

    // odecist cas spotrebovany fyzikou; zbytek / delka kroku = jak daleko jsme v dalsim kroku
    g.acc = std::clamp(g.acc - g.steps * STEP, 0.f, STEP);
    if (g.steps == 0) return;
    if (auto pl = PlayLayer::get(); pl && pl->m_isPaused) return;

    float frac = std::clamp(g.acc / STEP, 0.f, 1.f);
    bool interp = nova::on("frame-interpolation-mode");

    shiftPlayer(layer->m_player1, g.p1, frac, interp);
    if (layer->m_gameState.m_isDualMode) shiftPlayer(layer->m_player2, g.p2, frac, interp);

    if (layer->m_objectLayer) {
        CCPoint now = layer->m_objectLayer->getPosition();
        CCPoint perStep = (now - g.cameraStart) / static_cast<float>(g.steps);
        if (perStep.getLength() <= MAX_CAMERA_STEP) {
            g.cameraReal = now;
            layer->m_objectLayer->setPosition(interp ? now - perStep * (1.f - frac) : now + perStep * frac);
            g.cameraShifted = true;
        }
    }
}

} // namespace nova::extra
