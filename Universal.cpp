#include <Geode/Geode.hpp>
#include <Geode/modify/CCTransitionFade.hpp>
#include "Hacks.hpp"

using namespace geode::prelude;

// No Transition - okamzite prepinani obrazovek
class $modify(NovaTransitionFade, CCTransitionFade) {
    static CCTransitionFade* create(float duration, CCScene* scene) {
        return CCTransitionFade::create(nova::on("no-transition") ? 0.f : duration, scene);
    }
};
