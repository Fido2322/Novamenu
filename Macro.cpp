#include "Macro.hpp"
#include <algorithm>
#include <sstream>

using namespace geode::prelude;

namespace nova::macro {

namespace {

Mode g_mode = Mode::Off;
std::vector<Input> g_inputs;
size_t g_playIndex = 0;
bool g_injecting = false;

asp::fs::Path macroDir() {
    auto dir = Mod::get()->getSaveDir() / "macros";
    (void)file::createDirectoryAll(dir);
    return dir;
}

void releaseAll(GJBaseGameLayer* layer) {
    g_injecting = true;
    for (int button = 1; button <= 3; ++button) {
        layer->handleButton(false, button, true);
        layer->handleButton(false, button, false);
    }
    g_injecting = false;
}

} // namespace

Mode mode() { return g_mode; }

void setMode(Mode mode) {
    g_mode = mode;
    g_playIndex = 0;
}

std::vector<Input> const& inputs() { return g_inputs; }

void clear() {
    g_inputs.clear();
    g_playIndex = 0;
}

bool injecting() { return g_injecting; }

void record(GJBaseGameLayer* layer, int button, bool down, bool player1) {
    if (g_mode != Mode::Record || g_injecting) return;
    g_inputs.push_back({layer->m_currentStep, button, down, !player1});
}

void playFrame(GJBaseGameLayer* layer) {
    if (g_mode != Mode::Play) return;
    g_injecting = true;
    while (g_playIndex < g_inputs.size() && g_inputs[g_playIndex].step <= layer->m_currentStep) {
        auto const& in = g_inputs[g_playIndex++];
        layer->handleButton(in.down, in.button, !in.player2);
    }
    g_injecting = false;
}

void onReset(GJBaseGameLayer* layer) {
    if (g_mode == Mode::Off) return;
    int step = layer->m_currentStep;
    if (g_mode == Mode::Record) {
        // restart nebo navrat na checkpoint: zahodit vstupy za timto bodem
        std::erase_if(g_inputs, [step](Input const& in) { return in.step > step; });
    }
    else {
        g_playIndex = 0;
        while (g_playIndex < g_inputs.size() && g_inputs[g_playIndex].step < step) ++g_playIndex;
    }
    releaseAll(layer);
}

bool save(std::string const& name) {
    if (name.empty()) return false;
    std::ostringstream out;
    out << "novamacro 1\n";
    for (auto const& in : g_inputs) {
        out << in.step << ' ' << in.button << ' ' << (in.down ? 1 : 0) << ' ' << (in.player2 ? 1 : 0) << '\n';
    }
    return file::writeString(macroDir() / (name + ".txt").c_str(), out.str()).isOk();
}

bool load(std::string const& name) {
    auto res = file::readString(macroDir() / (name + ".txt").c_str());
    if (!res) return false;
    std::istringstream in(res.unwrap());
    std::string header;
    std::getline(in, header);
    if (header.rfind("novamacro", 0) != 0) return false;
    std::vector<Input> loaded;
    Input i{};
    int down = 0, p2 = 0;
    while (in >> i.step >> i.button >> down >> p2) {
        i.down = down != 0;
        i.player2 = p2 != 0;
        loaded.push_back(i);
    }
    std::stable_sort(loaded.begin(), loaded.end(), [](Input const& a, Input const& b) { return a.step < b.step; });
    g_inputs = std::move(loaded);
    g_playIndex = 0;
    return true;
}

std::vector<std::string> list() {
    std::vector<std::string> out;
    auto res = file::readDirectory(macroDir());
    if (!res) return out;
    for (auto const& path : res.unwrap()) {
        auto stem = path.stem().transform([](auto sv) { return std::string{sv}; }).value_or("");
        if (!stem.empty()) out.push_back(stem);
    }
    std::sort(out.begin(), out.end());
    return out;
}

} // namespace nova::macro
