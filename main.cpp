#include <Geode/Geode.hpp>
#include "Hacks.hpp"
#include "Gui.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    nova::registerHacks();
    nova::gui::init();
    log::info("Nova Menu nacten");
}
