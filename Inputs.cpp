#include "Inputs.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace nova::inputs {

std::vector<Bind>& binds() {
    static std::vector<Bind> list = {
        {"p1-jump", "P1 Jump", 1, false},
        {"p1-left", "P1 Left", 2, false},
        {"p1-right", "P1 Right", 3, false},
        {"p2-jump", "P2 Jump", 1, true},
        {"p2-left", "P2 Left", 2, true},
        {"p2-right", "P2 Right", 3, true},
    };
    return list;
}

void load() {
    for (auto& b : binds()) {
        b.key = Mod::get()->getSavedValue<int>("in." + b.id, 0);
    }
}

void setKey(Bind& bind, int key) {
    bind.key = key;
    Mod::get()->setSavedValue<int>("in." + bind.id, key);
}

bool handle(int key, bool down) {
    if (key == 0) return false;
    auto pl = PlayLayer::get();
    if (!pl || pl->m_isPaused) return false;
    bool used = false;
    for (auto const& b : binds()) {
        if (b.key == key) {
            pl->handleButton(down, b.button, !b.player2);
            used = true;
        }
    }
    return used;
}

} // namespace nova::inputs
