#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include "gui/Gui.hpp"

using namespace geode::prelude;

class $modify(NovaKeyboardDispatcher, CCKeyboardDispatcher) {
    // nase obsluha bezi pred ImGui i pred hrou (kvuli nastavovani klaves)
    static void onModify(auto& self) {
        (void)self.setHookPriorityPre("cocos2d::CCKeyboardDispatcher::dispatchKeyboardMSG", Priority::First);
    }

    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double time) {
        if (down && !repeat && nova::gui::handleKey(static_cast<int>(key))) {
            return true;
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat, time);
    }
};
