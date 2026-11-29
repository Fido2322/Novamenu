#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "Hacks.hpp"

using namespace geode::prelude;

namespace {
// true = dalsi volani uz bylo potvrzene, pustit ho rovnou do hry
bool g_confirmed = false;
}

// Potvrzovaci dialog pred akci v pause menu. Po "Ano" se zavola puvodni funkce
// pres hook znovu, ten diky g_confirmed preskoci dialog.
#define NOVA_CONFIRM(FN, HACK, TEXT)                                                   \
    void FN(CCObject* sender) {                                                        \
        if (!nova::on(HACK) || g_confirmed) {                                          \
            PauseLayer::FN(sender);                                                    \
            return;                                                                    \
        }                                                                              \
        Ref<PauseLayer> self = this;                                                   \
        createQuickPopup("Nova Menu", TEXT, "Ne", "Ano", [self, sender](FLAlertLayer*, bool yes) { \
            if (!yes) return;                                                          \
            g_confirmed = true;                                                        \
            self->PauseLayer::FN(sender);                                              \
            g_confirmed = false;                                                       \
        });                                                                            \
    }

class $modify(NovaPauseLayer, PauseLayer) {
    // Hide Pause Menu
    void customSetup() {
        PauseLayer::customSetup();
        if (nova::on("hide-pause-menu")) this->setVisible(false);
    }

    NOVA_CONFIRM(onQuit, "confirm-exit", "Opravdu odejit z levelu?")
    NOVA_CONFIRM(onRestart, "confirm-reset", "Opravdu restartovat?")
    NOVA_CONFIRM(onRestartFull, "confirm-full-reset", "Opravdu restartovat od zacatku?")
    NOVA_CONFIRM(onPracticeMode, "confirm-practice", "Prepnout do Practice modu?")
    NOVA_CONFIRM(onNormalMode, "confirm-normal", "Prepnout do Normal modu?")
};
