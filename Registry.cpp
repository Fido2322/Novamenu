#include "Hacks.hpp"

namespace nova {

// Jedine misto, kde se hacky definuji. Novy hack = radek sem + hook v prislusnem .cpp
void registerHacks() {
    auto& h = Hacks::get();

    // ---- Level ----
    h.addToggle("noclip", "Noclip", "Level", "Hrac nemuze umrit.", true);
    h.addToggle("instant-complete", "Instant Complete", "Level", "Level se po startu ihned dokonci.", true);
    h.addToggle("jump-hack", "Jump Hack", "Level", "Skakani i ve vzduchu.", true);
    h.addToggle("freeze-player", "Freeze Player", "Level", "Zastavi pohyb hrace.", true);
    h.addToggle("auto-clicker", "Auto Clicker", "Level", "Automaticky klika.", true);
    h.addFloat("auto-clicker-interval", "Click Interval", "Level", "Pocet snimku mezi stisknutim a pustenim.", 5.f, 1.f, 60.f);
    h.addToggle("force-platformer", "Force Platformer", "Level", "Kazdy level jako platformer (plati po znovunacteni).", true);
    h.addToggle("noclip-limit", "Noclip Limits", "Level", "S noclipem umres, kdyz presnost klesne pod limit.", true);
    h.addFloat("noclip-limit-acc", "Min Accuracy", "Level", "Minimalni noclip presnost v %.", 90.f, 0.f, 100.f);
    h.addToggle("startpos-switcher", "StartPos Switcher", "Level", "Q / E prepina start posy.");
    h.addToggle("respawn-time", "Respawn Time", "Level", "Vlastni doba do respawnu.");
    h.addFloat("respawn-time-value", "Respawn (s)", "Level", "Doba do respawnu v sekundach.", 0.5f, 0.f, 2.f);
    h.addToggle("click-between-steps", "Click Between Steps", "Level", "Vstup se zpracuje mezi kroky fyziky (presnejsi kliky).");
    h.addToggle("show-layout", "Show Layout", "Level", "Skryje dekorace (projevi se po znovunacteni levelu).");
    h.addToggle("show-hitboxes", "Show Hitboxes", "Level", "Zobrazi hitboxy i mimo practice.");
    h.addToggle("hitboxes-on-death", "Show Hitboxes on Death", "Level", "Hitboxy se ukazou po smrti.");
    h.addToggle("hide-pause-menu", "Hide Pause Menu", "Level", "Pause menu je neviditelne (Esc dal funguje).");
    h.addToggle("no-new-best", "No New Best Popup", "Level", "Bez okna New Best.");
    h.addToggle("confirm-exit", "Confirm Exit", "Level", "Potvrzeni pred odchodem z levelu.");
    h.addToggle("confirm-reset", "Confirm Reset", "Level", "Potvrzeni pred restartem.");
    h.addToggle("confirm-full-reset", "Confirm Full Reset", "Level", "Potvrzeni pred restartem od zacatku.");
    h.addToggle("confirm-practice", "Confirm Practice", "Level", "Potvrzeni pred prepnutim do practice.");
    h.addToggle("confirm-normal", "Confirm Normal", "Level", "Potvrzeni pred prepnutim do normal modu.");

    // ---- Cosmetic ----
    h.addToggle("no-particles", "No Particles", "Cosmetic", "Nevykresluje particly.");
    h.addToggle("no-shake", "No Shake", "Cosmetic", "Vypne otresy kamery.");
    h.addToggle("no-camera-zoom", "No Camera Zoom", "Cosmetic", "Ignoruje zoom triggery.");
    h.addToggle("no-mirror", "No Mirror", "Cosmetic", "Ignoruje mirror portaly.");
    h.addToggle("no-glow", "No Glow", "Cosmetic", "Objekty bez glow (projevi se po znovunacteni levelu).");
    h.addToggle("no-death-effect", "No Death Effect", "Cosmetic", "Bez efektu smrti.");
    h.addToggle("no-respawn-flash", "No Respawn Flash", "Cosmetic", "Bez probliknuti pri respawnu.");
    h.addToggle("no-circle-effect", "No Circle Effect", "Cosmetic", "Bez kruhovych efektu.");
    h.addToggle("no-portal-circle", "No Portal Circle", "Cosmetic", "Bez kruhu pri pruchodu portalem.");
    h.addToggle("no-trail", "No Trail", "Cosmetic", "Skryje stopu hrace.");
    h.addToggle("trail-always-on", "Trail Always On", "Cosmetic", "Stopa hrace je videt porad.");
    h.addToggle("no-wave-trail", "No Wave Trail", "Cosmetic", "Skryje stopu wave.");
    h.addToggle("no-pulse", "No Pulse", "Cosmetic", "Objekty nepulzuji do rytmu hudby.");
    h.addToggle("no-wave-pulse", "No Wave Pulse", "Cosmetic", "Wave stopa nemeni sirku podle hudby.");
    h.addToggle("wave-pulse-size", "Wave Pulse Size", "Cosmetic", "Vlastni sila pulzu wave stopy.");
    h.addFloat("wave-pulse-size-value", "Pulse Size", "Cosmetic", "Nasobek pulzu wave stopy.", 1.f, 0.1f, 3.f);
    h.addToggle("solid-wave-trail", "Solid Wave Trail", "Cosmetic", "Neprusvitna stopa wave.");
    h.addToggle("no-ghost-trail", "No Ghost Trail", "Cosmetic", "Bez ghost efektu.");
    h.addToggle("no-dash-fire", "No Dash Fire", "Cosmetic", "Bez ohne pri dashi.");
    h.addToggle("no-robot-fire", "No Robot Fire", "Cosmetic", "Bez ohne robota.");
    h.addToggle("no-spider-dash", "No Spider Dash", "Cosmetic", "Bez efektu teleportu spidera.");
    h.addToggle("no-end-shake", "No End Shake", "Cosmetic", "Bez otresu pri dokonceni levelu.");
    h.addToggle("player-on-top", "Player on Top", "Cosmetic", "Hrac se kresli nad objekty (po znovunacteni levelu).");
    h.addToggle("hide-player", "Hide Player", "Cosmetic", "Skryje hrace.");
    h.addToggle("hide-pause-button", "Hide Pause Button", "Cosmetic", "Skryje tlacitko pauzy (po znovunacteni levelu).");

    // ---- Status ----
    h.addToggle("hide-status", "Hide Status", "Status", "Docasne skryje vsechny labely.");
    h.addFloat("status-scale", "Scale", "Status", "Velikost labelu.", 0.4f, 0.2f, 1.f);
    h.addFloat("status-opacity", "Opacity", "Status", "Pruhlednost labelu.", 0.8f, 0.1f, 1.f);
    h.addToggle("status-cheat-indicator", "Cheat Indicator", "Status", "Tecka vpravo dole: cervena = cheaty, zelena = cisto.");
    h.addToggle("status-testmode", "Testmode", "Status", "Zobrazi Testmode pri start pos / safe mode.");
    h.addToggle("status-fps", "FPS Counter", "Status", "Snimky za sekundu.");
    h.addToggle("status-cps", "CPS Counter", "Status", "Kliknuti za sekundu.");
    h.addToggle("status-noclip-acc", "Noclip Accuracy", "Status", "Procento snimku bez smrti.");
    h.addToggle("status-noclip-deaths", "Noclip Deaths", "Status", "Pocet smrti s noclipem.");
    h.addToggle("status-attempts", "Attempts", "Status", "Cislo pokusu.");
    h.addToggle("status-jumps", "Jumps", "Status", "Pocet skoku v pokusu.");
    h.addToggle("status-percent", "Percentage", "Status", "Presne procento.");
    h.addToggle("status-best-run", "Best Run", "Status", "Nejdelsi beh v teto relaci.");
    h.addToggle("status-level-time", "Level Time", "Status", "Cas v levelu.");
    h.addToggle("status-session", "Session Time", "Status", "Cas od spusteni hry.");
    h.addToggle("status-clock", "Clock", "Status", "Aktualni cas.");
    h.addToggle("status-frames", "Frame Counter", "Status", "Snimky v pokusu.");
    h.addToggle("status-position", "Position", "Status", "Pozice hrace.");
    h.addToggle("status-velocity", "Velocity", "Status", "Vertikalni rychlost hrace.");
    h.addToggle("status-dead", "Dead", "Status", "Zda je hrac mrtvy.");

    // ---- Bypass ----
    h.addToggle("unlock-icons", "Unlock Icons", "Bypass", "Vsechny ikony a barvy odemcene (jen lokalne).");
    h.addToggle("unlock-items", "Unlock Shop Items", "Bypass", "Polozky obchodu a vaultu odemcene (jen lokalne).");
    h.addToggle("text-length", "Text Length", "Bypass", "Bez limitu delky textu.");
    h.addToggle("char-filter", "Character Filter", "Bypass", "Povoli vsechny znaky v textovych polich.");

    // ---- Creator ----
    h.addToggle("copy-hack", "Copy Hack", "Creator", "Kazdy level jde zkopirovat.");
    h.addToggle("verify-hack", "Verify Hack", "Creator", "Upload bez verifikace.");
    h.addToggle("free-scroll", "Free Scroll", "Creator", "Neomezeny posun v editoru.");
    h.addToggle("level-edit", "Level Edit", "Creator", "Tlacitko Edit v pauze i u cizich levelu.");

    // ---- Speedhack ----
    h.addToggle("speedhack", "Enabled", "Speedhack", "Zapne zmenu rychlosti hry.", true);
    h.addFloat("speedhack-value", "Speed", "Speedhack", "Nasobek rychlosti hry.", 1.f, 0.1f, 3.f);
    h.addToggle("speedhack-audio", "Speedhack Audio", "Speedhack", "Hudba se zrychli/zpomali spolu s hrou.", false, true);

    // ---- Display / Universal ----
    h.addToggle("fps-bypass", "FPS Bypass", "Display", "Vlastni limit FPS.");
    h.addFloat("fps-value", "FPS", "Display", "Cilove FPS.", 240.f, 30.f, 1000.f);
    h.addToggle("frame-extrapolation", "Frame Extrapolation", "Display", "Plynulejsi obraz pri FPS nad 240 (jen vizualni).");
    h.addToggle("physics-extrapolation", "Physics Extrapolation", "Display", "Fyzikalni extrapolace z modu CBF Extrapolate (port) - musi byt nainstalovany. Vypne vlastni Frame Extrapolation.");
    h.addToggle("frame-interpolation-mode", "Interpolation Mode", "Display", "Vyhlazeni mezi kroky misto predpovedi (plynulejsi, zpozdeni ~4 ms).");
    h.addToggle("lock-cursor", "Lock Cursor", "Display", "Mys zustane v okne behem hrani.");
    h.addToggle("pitch-shifter", "Pitch Shifter", "Display", "Zmena vysky hudby.");
    h.addFloat("pitch-value", "Pitch", "Display", "Nasobek vysky tonu.", 1.f, 0.5f, 2.f);
    h.addToggle("no-transition", "No Transition", "Display", "Okamzite prepinani obrazovek.");

    // ---- Replay ----
    h.addToggle("macro-lock-delta", "Lock Delta", "Replay", "Pevna delka snimku pri nahravani a prehravani (presnost).", false, true);

    // ---- Keybinds ----
    h.addToggle("disable-keybinds-editor", "Disable in Editor", "Keybinds", "Klavesy hacku nefunguji v editoru.");

    // ---- Cheat Safety ----
    h.addToggle("auto-safe-mode", "Auto Safe Mode", "Cheat Safety", "Neuklada progres, kdyz je zapnuty cheat.", false, true);
    h.addToggle("safe-mode", "Safe Mode", "Cheat Safety", "Nikdy neuklada progres.");
}

} // namespace nova
