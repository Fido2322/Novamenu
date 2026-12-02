#pragma once
#include <Geode/Geode.hpp>

// Frame Extrapolation - jen vizualni posun hrace a kamery mezi fyzikalnimi kroky.
// Fyzika a kolize pracuji porad se skutecnou polohou.
namespace nova::extra {

void restore(GJBaseGameLayer* layer);    // zacatek snimku: vratit skutecne polohy
void beginFrame(GJBaseGameLayer* layer, float dt); // zapamatovat polohu kamery pred fyzikou
void playerStep(PlayerObject* player, cocos2d::CCPoint before, float beforeRot); // volano po kazdem fyzikalnim kroku
void apply(GJBaseGameLayer* layer);      // konec snimku: posunout hrace a kameru dopredu

} // namespace nova::extra
