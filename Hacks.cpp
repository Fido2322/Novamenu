#include "Hacks.hpp"
#include "Macro.hpp"

#include <Geode/Geode.hpp>
#include <algorithm>

using namespace geode::prelude;

namespace nova {

Hacks& Hacks::get() {
    static Hacks instance;
    return instance;
}

Hack& Hacks::insert(Hack hack) {
    if (std::find(m_categories.begin(), m_categories.end(), hack.category) == m_categories.end()) {
        m_categories.push_back(hack.category);
    }
    m_order.push_back(hack.id);
    auto [it, _] = m_hacks.insert_or_assign(hack.id, std::move(hack));
    this->load(it->second);
    return it->second;
}

Hack& Hacks::addToggle(std::string id, std::string name, std::string category,
                       std::string desc, bool cheat, bool def) {
    Hack h;
    h.id = std::move(id);
    h.name = std::move(name);
    h.category = std::move(category);
    h.desc = std::move(desc);
    h.type = HackType::Toggle;
    h.enabled = def;
    h.cheat = cheat;
    return this->insert(std::move(h));
}

Hack& Hacks::addFloat(std::string id, std::string name, std::string category,
                      std::string desc, float def, float min, float max) {
    Hack h;
    h.id = std::move(id);
    h.name = std::move(name);
    h.category = std::move(category);
    h.desc = std::move(desc);
    h.type = HackType::Float;
    h.value = def;
    h.def = def;
    h.min = min;
    h.max = max;
    return this->insert(std::move(h));
}

void Hacks::load(Hack& hack) {
    auto mod = Mod::get();
    hack.enabled = mod->getSavedValue<bool>("h." + hack.id, hack.enabled);
    hack.value = mod->getSavedValue<float>("v." + hack.id, hack.value);
    hack.key = mod->getSavedValue<int>("k." + hack.id, hack.key);
}

Hack* Hacks::find(std::string_view id) {
    auto it = m_hacks.find(id);
    return it == m_hacks.end() ? nullptr : &it->second;
}

bool Hacks::on(std::string_view id) {
    auto h = this->find(id);
    return h && h->enabled;
}

float Hacks::value(std::string_view id, float fallback) {
    auto h = this->find(id);
    return h ? h->value : fallback;
}

void Hacks::setEnabled(Hack& hack, bool enabled) {
    hack.enabled = enabled;
    Mod::get()->setSavedValue<bool>("h." + hack.id, enabled);
}

void Hacks::setValue(Hack& hack, float value) {
    hack.value = std::clamp(value, hack.min, hack.max);
    Mod::get()->setSavedValue<float>("v." + hack.id, hack.value);
}

void Hacks::setKey(Hack& hack, int key) {
    hack.key = key;
    Mod::get()->setSavedValue<int>("k." + hack.id, key);
}

bool Hacks::cheatsActive() {
    for (auto& [_, h] : m_hacks) {
        if (h.cheat && h.enabled) return true;
    }
    return false;
}

bool Hacks::safeModeActive() {
    bool cheats = this->cheatsActive() || macro::mode() == macro::Mode::Play;
    return this->on("safe-mode") || (this->on("auto-safe-mode") && cheats);
}

std::vector<Hack*> Hacks::inCategory(std::string_view category) {
    std::vector<Hack*> out;
    for (auto& id : m_order) {
        auto h = this->find(id);
        if (h && h->category == category) out.push_back(h);
    }
    return out;
}

std::vector<Hack*> Hacks::all() {
    std::vector<Hack*> out;
    for (auto& id : m_order) {
        if (auto h = this->find(id)) out.push_back(h);
    }
    return out;
}

} // namespace nova
