#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "Hacks.hpp"

using namespace geode::prelude;

// Copy Hack - kazdy level jde zkopirovat
class $modify(NovaLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (nova::on("copy-hack") && level) level->m_password = 1;
        return LevelInfoLayer::init(level, challenge);
    }
};

// Verify Hack - level se tvari jako overeny (upload bez verifikace)
class $modify(NovaEditLevelLayer, EditLevelLayer) {
    bool init(GJGameLevel* level) {
        if (nova::on("verify-hack") && level) {
            level->m_isVerified = 1;
            level->m_isVerifiedRaw = true;
        }
        return EditLevelLayer::init(level);
    }
};

// Free Scroll - editor bez omezeni posunu kamery
class $modify(NovaEditorUI, EditorUI) {
    void constrainGameLayerPosition(float x, float y) {
        if (nova::on("free-scroll")) return;
        EditorUI::constrainGameLayerPosition(x, y);
    }
};
