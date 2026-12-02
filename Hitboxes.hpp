#pragma once
#include <Geode/Geode.hpp>
#include "Hacks.hpp"

namespace nova {

// Show Hitboxes nebo Show Hitboxes on Death (jen kdyz je hrac mrtvy)
inline bool wantHitboxes(GJBaseGameLayer* layer) {
    if (nova::on("show-hitboxes")) return true;
    return nova::on("hitboxes-on-death") && layer && layer->m_player1 && layer->m_player1->m_isDead;
}

} // namespace nova
