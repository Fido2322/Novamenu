#pragma once

#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace nova {

enum class HackType { Toggle, Float };

struct Hack {
    std::string id;
    std::string name;
    std::string category;
    std::string desc;
    HackType type = HackType::Toggle;
    bool enabled = false;
    float value = 0.f;
    float min = 0.f;
    float max = 1.f;
    float def = 0.f;    // vychozi hodnota (dvojklik na slider)
    bool cheat = false; // zapnuti aktivuje Auto Safe Mode
    int key = 0;        // cocos2d::enumKeyCodes, 0 = bez klavesy
};

class Hacks {
public:
    static Hacks& get();

    Hack& addToggle(std::string id, std::string name, std::string category,
                    std::string desc, bool cheat = false, bool def = false);
    Hack& addFloat(std::string id, std::string name, std::string category,
                   std::string desc, float def, float min, float max);

    Hack* find(std::string_view id);
    bool on(std::string_view id);
    float value(std::string_view id, float fallback = 0.f);

    void setEnabled(Hack& hack, bool enabled);
    void setValue(Hack& hack, float value);
    void setKey(Hack& hack, int key);

    // true, pokud je zapnuty jakykoli "cheat" hack
    bool cheatsActive();
    // true, pokud se nema ukladat progres (Safe Mode nebo Auto Safe Mode + cheat)
    bool safeModeActive();

    std::vector<std::string> const& categories() const { return m_categories; }
    std::vector<Hack*> inCategory(std::string_view category);
    std::vector<Hack*> all();

private:
    Hack& insert(Hack hack);
    void load(Hack& hack);

    std::map<std::string, Hack, std::less<>> m_hacks;
    std::vector<std::string> m_order;
    std::vector<std::string> m_categories;
};

inline bool on(std::string_view id) { return Hacks::get().on(id); }
inline float value(std::string_view id, float fallback = 0.f) { return Hacks::get().value(id, fallback); }

void registerHacks();

} // namespace nova
