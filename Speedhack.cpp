#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include "Hacks.hpp"
#include "Macro.hpp"
#include <imgui-cocos.hpp>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif

using namespace geode::prelude;

namespace {

float g_lastPitch = 1.f;

void applyPitch(float pitch) {
    if (pitch == g_lastPitch) return;
    auto engine = FMODAudioEngine::get();
    if (!engine || !engine->m_globalChannel) return;
    engine->m_globalChannel->setPitch(pitch);
    g_lastPitch = pitch;
}

float g_lastFps = 0.f;

// FPS Bypass - nastavi interval vykreslovani (0 = puvodni 60 FPS)
void applyFps() {
    float want = nova::on("fps-bypass") ? nova::value("fps-value", 240.f) : 0.f;
    if (want == g_lastFps) return;
    g_lastFps = want;
    CCDirector::get()->setAnimationInterval(want > 0.f ? 1.0 / want : 1.0 / 60.0);
}

// Lock Cursor - mys zustane v okne hry, dokud se hraje (ne v pauze ani s otevrenym menu)
void applyCursorLock() {
#ifdef GEODE_IS_WINDOWS
    static bool locked = false;
    auto pl = PlayLayer::get();
    bool want = nova::on("lock-cursor") && pl && !pl->m_isPaused && !ImGuiCocos::get().isVisible();
    if (want) {
        HWND hwnd = GetForegroundWindow();
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (hwnd && pid == GetCurrentProcessId()) {
            RECT rc;
            GetClientRect(hwnd, &rc);
            POINT tl{rc.left, rc.top};
            POINT br{rc.right, rc.bottom};
            ClientToScreen(hwnd, &tl);
            ClientToScreen(hwnd, &br);
            RECT clip{tl.x, tl.y, br.x, br.y};
            ClipCursor(&clip);
            locked = true;
        }
        else {
            want = false;
        }
    }
    if (!want && locked) {
        ClipCursor(nullptr);
        locked = false;
    }
#endif
}

// Physics Extrapolation - ovlada samostatny mod CBF Extrapolate (port) pres jeho Soft Toggle
void syncCbfExtrapolate() {
    static int last = -1;
    int want = nova::on("physics-extrapolation") ? 1 : 0;
    if (want == last) return;
    last = want;
    if (auto mod = Loader::get()->getLoadedMod("pitr.cbfextrapolate-port")) {
        (void)mod->setSettingValue<bool>("soft-toggle", want == 0);
    }
}

} // namespace

class $modify(NovaScheduler, CCScheduler) {
    void update(float dt) {
        // Lock Delta - pri nahravani/prehravani makra pevna delka snimku (presnost)
        if (nova::macro::mode() != nova::macro::Mode::Off && nova::on("macro-lock-delta")) {
            dt = static_cast<float>(CCDirector::get()->getAnimationInterval());
        }
        float speed = nova::on("speedhack") ? nova::value("speedhack-value", 1.f) : 1.f;
        float pitch = nova::on("speedhack-audio") ? speed : 1.f;
        if (nova::on("pitch-shifter")) pitch *= nova::value("pitch-value", 1.f);
        applyPitch(pitch);
        applyCursorLock();
        syncCbfExtrapolate();
        applyFps();
        CCScheduler::update(dt * speed);
    }
};
