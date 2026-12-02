#include "Gui.hpp"
#include "Hacks.hpp"
#include "Stats.hpp"
#include "Inputs.hpp"
#include "Macro.hpp"

#include <Geode/Geode.hpp>
#include <imgui-cocos.hpp>
#include <algorithm>
#include <cctype>
#include <cstdio>

using namespace geode::prelude;

namespace nova::gui {

namespace {

constexpr float WINDOW_WIDTH = 215.f;

struct Settings {
    int menuKey = static_cast<int>(enumKeyCodes::KEY_Tab);
    float accent[3] = {0.25f, 0.55f, 0.95f}; // vlastni modry akcent
    float scale = 1.f;
};

Settings g_settings;
Hack* g_listening = nullptr;   // hack, kteremu se prave nastavuje klavesa
bool g_listeningMenuKey = false;
inputs::Bind* g_listeningInput = nullptr; // vlastni ovladani hrace, kteremu se nastavuje klavesa
char g_macroName[64] = "macro";
std::vector<std::string> g_macroList;
std::string g_macroStatus;
char g_search[64] = {};
bool g_resetLayout = false;

void loadSettings() {
    auto mod = Mod::get();
    g_settings.menuKey = mod->getSavedValue<int>("ui.menu-key", g_settings.menuKey);
    g_settings.accent[0] = mod->getSavedValue<float>("ui.accent-r", g_settings.accent[0]);
    g_settings.accent[1] = mod->getSavedValue<float>("ui.accent-g", g_settings.accent[1]);
    g_settings.accent[2] = mod->getSavedValue<float>("ui.accent-b", g_settings.accent[2]);
    g_settings.scale = mod->getSavedValue<float>("ui.scale", g_settings.scale);
}

void saveSettings() {
    auto mod = Mod::get();
    mod->setSavedValue<int>("ui.menu-key", g_settings.menuKey);
    mod->setSavedValue<float>("ui.accent-r", g_settings.accent[0]);
    mod->setSavedValue<float>("ui.accent-g", g_settings.accent[1]);
    mod->setSavedValue<float>("ui.accent-b", g_settings.accent[2]);
    mod->setSavedValue<float>("ui.scale", g_settings.scale);
}

std::string keyName(int key) {
    if (key == 0) return "-";
    auto name = CCKeyboardDispatcher::get()->keyToString(static_cast<enumKeyCodes>(key));
    return name ? name : fmt::format("#{}", key);
}

ImVec4 accent(float mul = 1.f, float alpha = 1.f) {
    return ImVec4(
        std::min(g_settings.accent[0] * mul, 1.f),
        std::min(g_settings.accent[1] * mul, 1.f),
        std::min(g_settings.accent[2] * mul, 1.f),
        alpha
    );
}

void applyTheme() {
    auto& style = ImGui::GetStyle();
    style = ImGuiStyle();
    style.WindowRounding = 6.f;
    style.FrameRounding = 4.f;
    style.GrabRounding = 4.f;
    style.PopupRounding = 4.f;
    style.WindowBorderSize = 0.f;
    style.WindowPadding = ImVec2(8.f, 6.f);
    style.ItemSpacing = ImVec2(6.f, 3.f);
    style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
    style.ScaleAllSizes(g_settings.scale);

    auto c = style.Colors;
    c[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.10f, 0.12f, 0.96f);
    c[ImGuiCol_PopupBg] = ImVec4(0.11f, 0.12f, 0.14f, 0.98f);
    c[ImGuiCol_Text] = ImVec4(0.92f, 0.93f, 0.95f, 1.f);
    c[ImGuiCol_TextDisabled] = ImVec4(0.55f, 0.57f, 0.62f, 1.f);
    c[ImGuiCol_TitleBg] = accent(0.8f);
    c[ImGuiCol_TitleBgActive] = accent();
    c[ImGuiCol_TitleBgCollapsed] = accent(0.6f);
    c[ImGuiCol_FrameBg] = ImVec4(0.16f, 0.17f, 0.20f, 1.f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.21f, 0.22f, 0.26f, 1.f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.26f, 0.30f, 1.f);
    c[ImGuiCol_CheckMark] = accent(1.2f);
    c[ImGuiCol_SliderGrab] = accent();
    c[ImGuiCol_SliderGrabActive] = accent(1.2f);
    c[ImGuiCol_Button] = ImVec4(0.16f, 0.17f, 0.20f, 1.f);
    c[ImGuiCol_ButtonHovered] = accent(0.7f);
    c[ImGuiCol_ButtonActive] = accent();
    c[ImGuiCol_Header] = accent(0.6f, 0.6f);
    c[ImGuiCol_HeaderHovered] = accent(0.7f, 0.8f);
    c[ImGuiCol_HeaderActive] = accent();
    c[ImGuiCol_Separator] = ImVec4(0.25f, 0.26f, 0.30f, 1.f);

    ImGui::GetIO().FontGlobalScale = g_settings.scale;
}

bool matchesSearch(Hack const& hack) {
    if (!g_search[0]) return true;
    auto lower = [](std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char ch) { return std::tolower(ch); });
        return s;
    };
    return lower(hack.name).find(lower(g_search)) != std::string::npos;
}

void drawKeybindButton(Hack& hack) {
    // ImGui v GD dostava jen leve tlacitko mysi, proto keybind pres tlacitko vpravo
    std::string label = g_listening == &hack ? std::string("...") : keyName(hack.key);
    float w = std::max(ImGui::CalcTextSize(label.c_str()).x + ImGui::GetStyle().FramePadding.x * 2.f, 28.f * g_settings.scale);
    ImGui::SameLine(ImGui::GetWindowWidth() - ImGui::GetStyle().WindowPadding.x - w);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.f, 0.f, 0.f, 0.f));
    ImGui::PushStyleColor(ImGuiCol_Text, hack.key ? accent(1.3f) : ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
    if (ImGui::Button((label + "##kb-" + hack.id).c_str(), ImVec2(w, 0.f))) {
        g_listening = &hack;
    }
    ImGui::PopStyleColor(2);
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Klik = nastavit klavesu\nEsc = zrusit, Backspace = smazat");
    }
}

void drawHack(Hack& hack) {
    auto& hacks = Hacks::get();
    if (hack.type == HackType::Toggle) {
        bool v = hack.enabled;
        if (ImGui::Checkbox(hack.name.c_str(), &v)) {
            hacks.setEnabled(hack, v);
        }
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
            ImGui::SetTooltip("%s", hack.desc.c_str());
        }
        drawKeybindButton(hack);
    }
    else {
        float v = hack.value;
        ImGui::SetNextItemWidth(-1.f);
        auto fmtStr = hack.name + ": %.2f";
        if (ImGui::SliderFloat(("##" + hack.id).c_str(), &v, hack.min, hack.max, fmtStr.c_str())) {
            hacks.setValue(hack, v);
        }
        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
            hacks.setValue(hack, hack.def);
        }
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
            ImGui::SetTooltip("%s\n(dvojklik = vychozi hodnota)", hack.desc.c_str());
        }
    }
}

void beginWindow(char const* title, int index) {
    auto cond = g_resetLayout ? ImGuiCond_Always : ImGuiCond_FirstUseEver;
    float w = WINDOW_WIDTH * g_settings.scale;
    // okna vedle sebe, pri nedostatku mista se zalomi na dalsi radek
    int perRow = std::max(1, static_cast<int>((ImGui::GetIO().DisplaySize.x - 10.f) / (w + 8.f)));
    float x = 10.f + (index % perRow) * (w + 8.f);
    float y = 10.f + (index / perRow) * 420.f * g_settings.scale;
    ImGui::SetNextWindowPos(ImVec2(x, y), cond);
    ImGui::SetNextWindowSizeConstraints(ImVec2(w, 0.f), ImVec2(w, FLT_MAX));
    ImGui::Begin(title, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings);
}

void drawMenuWindow() {
    beginWindow("Nova Menu", 0);

    ImGui::SetNextItemWidth(-1.f);
    ImGui::InputTextWithHint("##search", "Hledat...", g_search, sizeof(g_search));

    ImGui::Text("Menu klavesa:");
    ImGui::SameLine();
    auto label = g_listeningMenuKey ? std::string("...") : keyName(g_settings.menuKey);
    if (ImGui::SmallButton((label + "##menukey").c_str())) {
        g_listeningMenuKey = true;
    }

    if (ImGui::ColorEdit3("Akcent", g_settings.accent, ImGuiColorEditFlags_NoInputs)) {
        applyTheme();
        saveSettings();
    }
    if (ImGui::IsItemDeactivatedAfterEdit()) saveSettings();

    ImGui::SetNextItemWidth(-1.f);
    float scale = g_settings.scale;
    if (ImGui::SliderFloat("##scale", &scale, 0.75f, 2.f, "Scale %.2fx")) {
        g_settings.scale = scale;
    }
    if (ImGui::IsItemDeactivatedAfterEdit()) {
        applyTheme();
        saveSettings();
    }

    if (ImGui::Button("Reset rozlozeni", ImVec2(-1.f, 0.f))) {
        g_resetLayout = true;
    }

    // Utility - jen kdyz bezi level
    if (auto pl = PlayLayer::get()) {
        ImGui::Separator();
        if (ImGui::Button("Restart Level", ImVec2(-1.f, 0.f))) {
            pl->resetLevel();
        }
        if (ImGui::Button(pl->m_isPracticeMode ? "Normal Mode" : "Practice Mode", ImVec2(-1.f, 0.f))) {
            pl->togglePracticeMode(!pl->m_isPracticeMode);
        }
        if (ImGui::Button("Uncomplete Level", ImVec2(-1.f, 0.f)) && pl->m_level) {
            GameStatsManager::get()->uncompleteLevel(pl->m_level);
        }
    }
    if (ImGui::Button("Otevrit save slozku", ImVec2(-1.f, 0.f))) {
        file::openFolder(dirs::getSaveDir());
    }

    auto& hacks = Hacks::get();
    if (hacks.safeModeActive()) {
        ImGui::TextColored(ImVec4(1.f, 0.75f, 0.3f, 1.f), "Safe Mode aktivni");
    }
    ImGui::End();
}

void drawInputBind(inputs::Bind& bind) {
    ImGui::TextUnformatted(bind.name.c_str());
    std::string label = g_listeningInput == &bind ? std::string("...") : keyName(bind.key);
    float w = std::max(ImGui::CalcTextSize(label.c_str()).x + ImGui::GetStyle().FramePadding.x * 2.f, 28.f * g_settings.scale);
    ImGui::SameLine(ImGui::GetWindowWidth() - ImGui::GetStyle().WindowPadding.x - w);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.f, 0.f, 0.f, 0.f));
    ImGui::PushStyleColor(ImGuiCol_Text, bind.key ? accent(1.3f) : ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
    if (ImGui::Button((label + "##in-" + bind.id).c_str(), ImVec2(w, 0.f))) {
        g_listeningInput = &bind;
    }
    ImGui::PopStyleColor(2);
}

// Okno Keybinds: vlastni ovladani hrace + prehled klaves u hacku
void drawKeybindsExtra() {
    ImGui::SeparatorText("Ovladani hrace");
    for (auto& bind : inputs::binds()) drawInputBind(bind);

    ImGui::SeparatorText("Klavesy hacku");
    bool any = false;
    for (auto hack : Hacks::get().all()) {
        if (hack->key == 0) continue;
        any = true;
        ImGui::TextUnformatted(hack->name.c_str());
        auto k = keyName(hack->key);
        ImGui::SameLine(ImGui::GetWindowWidth() - ImGui::GetStyle().WindowPadding.x - ImGui::CalcTextSize(k.c_str()).x);
        ImGui::TextDisabled("%s", k.c_str());
    }
    if (!any) ImGui::TextDisabled("Zadne klavesy");
    if (any && ImGui::Button("Smazat vsechny klavesy", ImVec2(-1.f, 0.f))) {
        for (auto hack : Hacks::get().all()) Hacks::get().setKey(*hack, 0);
    }
}

// Okno Replay: nahravani, prehravani a soubory maker
void drawReplayExtra() {
    using macro::Mode;
    auto mode = macro::mode();
    char const* modeName = mode == Mode::Record ? "Nahravani" : mode == Mode::Play ? "Prehravani" : "Vypnuto";
    ImGui::Text("Stav: %s", modeName);
    ImGui::Text("Vstupu: %d", static_cast<int>(macro::inputs().size()));

    float half = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
    if (ImGui::Button(mode == Mode::Record ? "Stop##rec" : "Record", ImVec2(half, 0.f))) {
        macro::setMode(mode == Mode::Record ? Mode::Off : Mode::Record);
    }
    ImGui::SameLine();
    if (ImGui::Button(mode == Mode::Play ? "Stop##play" : "Play", ImVec2(half, 0.f))) {
        macro::setMode(mode == Mode::Play ? Mode::Off : Mode::Play);
    }
    if (ImGui::Button("Smazat vstupy", ImVec2(-1.f, 0.f))) macro::clear();

    ImGui::SeparatorText("Soubor");
    ImGui::SetNextItemWidth(-1.f);
    ImGui::InputTextWithHint("##macroname", "nazev", g_macroName, sizeof(g_macroName));
    if (ImGui::Button("Save", ImVec2(half, 0.f))) {
        g_macroStatus = macro::save(g_macroName) ? "Ulozeno" : "Ulozeni selhalo";
        g_macroList = macro::list();
    }
    ImGui::SameLine();
    if (ImGui::Button("Load", ImVec2(half, 0.f))) {
        g_macroStatus = macro::load(g_macroName) ? "Nacteno" : "Soubor nenalezen";
    }
    if (ImGui::Button("Obnovit seznam", ImVec2(-1.f, 0.f))) g_macroList = macro::list();
    for (auto const& name : g_macroList) {
        if (ImGui::Selectable(name.c_str(), name == g_macroName)) {
            std::snprintf(g_macroName, sizeof(g_macroName), "%s", name.c_str());
        }
    }
    if (!g_macroStatus.empty()) ImGui::TextDisabled("%s", g_macroStatus.c_str());
}

void drawCategoryWindows() {
    auto& hacks = Hacks::get();
    int index = 1;
    for (auto& category : hacks.categories()) {
        beginWindow(category.c_str(), index++);
        for (auto hack : hacks.inCategory(category)) {
            if (!matchesSearch(*hack)) continue;
            drawHack(*hack);
        }
        if (category == "Keybinds") drawKeybindsExtra();
        if (category == "Replay") drawReplayExtra();
        ImGui::End();
    }
}

void drawListeningPopup() {
    if (!isListening()) return;
    auto& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::Begin("##listen", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings);
    char const* target = g_listening ? g_listening->name.c_str()
        : g_listeningInput ? g_listeningInput->name.c_str()
        : "otevreni menu";
    ImGui::Text("Stiskni klavesu pro: %s", target);
    ImGui::TextDisabled("Esc = zrusit, Backspace = smazat");
    ImGui::End();
}

void draw() {
    drawMenuWindow();
    drawCategoryWindows();
    drawListeningPopup();
    g_resetLayout = false;
}

} // namespace

void init() {
    loadSettings();
    inputs::load();
    ImGuiCocos::get()
        .setup([] {
            ImGui::GetIO().IniFilename = nullptr;
            applyTheme();
        })
        .draw([] { draw(); });
    ImGuiCocos::get().setVisible(false);
}

bool isListening() {
    return g_listening || g_listeningMenuKey || g_listeningInput;
}

bool handleKey(int key) {
    auto esc = static_cast<int>(enumKeyCodes::KEY_Escape);

    // nastavovani klavesy
    if (g_listening) {
        if (key == static_cast<int>(enumKeyCodes::KEY_Backspace)) Hacks::get().setKey(*g_listening, 0);
        else if (key != esc) Hacks::get().setKey(*g_listening, key);
        g_listening = nullptr;
        return true;
    }
    if (g_listeningInput) {
        if (key == static_cast<int>(enumKeyCodes::KEY_Backspace)) inputs::setKey(*g_listeningInput, 0);
        else if (key != esc) inputs::setKey(*g_listeningInput, key);
        g_listeningInput = nullptr;
        return true;
    }
    if (g_listeningMenuKey) {
        if (key != esc) {
            g_settings.menuKey = key;
            saveSettings();
        }
        g_listeningMenuKey = false;
        return true;
    }

    // otevreni / zavreni menu
    if (key == g_settings.menuKey) {
        ImGuiCocos::get().toggle();
        return true;
    }

    // pri psani do vyhledavani keybindy nespoustet
    if (ImGuiCocos::get().isVisible() && ImGui::GetCurrentContext() && ImGui::GetIO().WantTextInput) {
        return false;
    }

    // StartPos Switcher: Q = predchozi, E = dalsi
    if (nova::on("startpos-switcher") && PlayLayer::get()) {
        if (key == static_cast<int>(enumKeyCodes::KEY_Q)) { nova::switchStartPos(-1); return true; }
        if (key == static_cast<int>(enumKeyCodes::KEY_E)) { nova::switchStartPos(1); return true; }
    }

    // keybindy hacku (volitelne vypnute v editoru)
    if (nova::on("disable-keybinds-editor") && LevelEditorLayer::get()) return false;
    bool consumed = false;
    for (auto hack : Hacks::get().all()) {
        if (hack->type == HackType::Toggle && hack->key == key) {
            Hacks::get().setEnabled(*hack, !hack->enabled);
            consumed = true;
        }
    }
    return consumed;
}

} // namespace nova::gui
