#include "Hacks.hpp"

namespace nova {

// Jedine misto, kde se hacky definuji. Dalsi faze pridavaji radky sem
// a hook do src/hacks/<Kategorie>.cpp.
void registerHacks() {
    auto& h = Hacks::get();

    // ---- Level ----
    h.addToggle("noclip", "Noclip", "Level", "Hrac nemuze umrit.", true);
    h.addToggle("instant-complete", "Instant Complete", "Level", "Level se po startu ihned dokonci.", true);
    h.addToggle("jump-hack", "Jump Hack", "Level", "Skakani i ve vzduchu.", true);
    h.addToggle("freeze-player", "Freeze Player", "Level", "Zastavi pohyb hrace.", true);
    h.addToggle("show-hitboxes", "Show Hitboxes", "Level", "Zobrazi hitboxy i mimo practice.");
    h.addToggle("hide-pause-menu", "Hide Pause Menu", "Level", "Pause menu je neviditelne (Esc dal funguje).");

    // ---- Cosmetic ----
    h.addToggle("no-particles", "No Particles", "Cosmetic", "Nevykresluje particly.");
    h.addToggle("no-shake", "No Shake", "Cosmetic", "Vypne otresy kamery.");
    h.addToggle("no-glow", "No Glow", "Cosmetic", "Objekty bez glow (projevi se po znovunacteni levelu).");
    h.addToggle("no-death-effect", "No Death Effect", "Cosmetic", "Bez efektu smrti.");
    h.addToggle("no-respawn-flash", "No Respawn Flash", "Cosmetic", "Bez probliknuti pri respawnu.");
    h.addToggle("solid-wave-trail", "Solid Wave Trail", "Cosmetic", "Neprusvitna stopa wave.");
    h.addToggle("hide-player", "Hide Player", "Cosmetic", "Skryje hrace.");

    // ---- Speedhack ----
    h.addToggle("speedhack", "Enabled", "Speedhack", "Zapne zmenu rychlosti hry.", true);
    h.addFloat("speedhack-value", "Speed", "Speedhack", "Nasobek rychlosti hry.", 1.f, 0.1f, 3.f);
    h.addToggle("speedhack-audio", "Speedhack Audio", "Speedhack", "Hudba se zrychli/zpomali spolu s hrou.", false, true);

    // ---- Cheat Safety ----
    h.addToggle("auto-safe-mode", "Auto Safe Mode", "Cheat Safety", "Neuklada progres, kdyz je zapnuty cheat.", false, true);
    h.addToggle("safe-mode", "Safe Mode", "Cheat Safety", "Nikdy neuklada progres.");
}

} // namespace nova
