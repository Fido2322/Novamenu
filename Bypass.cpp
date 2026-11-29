#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/CCTextInputNode.hpp>
#include "Hacks.hpp"

using namespace geode::prelude;

// Unlock Icons
class $modify(NovaGameManager, GameManager) {
    bool isIconUnlocked(int id, IconType type) {
        if (nova::on("unlock-icons")) return true;
        return GameManager::isIconUnlocked(id, type);
    }

    bool isColorUnlocked(int id, UnlockType type) {
        if (nova::on("unlock-icons")) return true;
        return GameManager::isColorUnlocked(id, type);
    }
};

// Unlock Shop Items
class $modify(NovaGameStatsManager, GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int id) {
        if (nova::on("unlock-items")) return true;
        return GameStatsManager::isItemUnlocked(type, id);
    }
};

// Text Length + Character Filter
class $modify(NovaTextInputNode, CCTextInputNode) {
    void updateLabel(std::string text) {
        if (nova::on("text-length")) m_maxLabelLength = 9999;
        if (nova::on("char-filter")) {
            static std::string const all = [] {
                std::string s;
                for (char c = 32; c < 127; ++c) s += c;
                return s;
            }();
            m_allowedChars = all;
        }
        CCTextInputNode::updateLabel(text);
    }
};
