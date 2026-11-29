# Nova Menu (Geode mod pro GD 2.2091, Geode 6.1)

## Sestaveni na Windows
1. Nainstaluj Visual Studio 2022 (C++ desktop), CMake a Geode CLI.
2. `geode sdk install` a `geode sdk install-binaries`
3. Ve slozce projektu: `geode build`
4. Vysledny `build/pitr.novamenu.geode` zkopiruj do `Geometry Dash/geode/mods` (geode build ho obvykle nainstaluje sam).

## Sestaveni pres GitHub Actions
Nahraj projekt do GitHub repa, workflow `Build Nova Menu` vytvori `.geode` v Artifacts.

## Ovladani
- **Tab** otevre/zavre menu (zmena v okne Nova Menu).
- **Pravy klik** na hack: popis, nastaveni/smazani klavesy.
- Dvojklik na slider Speed = reset na 1.0.

## Struktura
- `src/core/Registry.cpp` - definice vsech hacku (pridani noveho = 1 radek)
- `src/core/Hacks.*` - registr, ukladani, Safe Mode logika
- `src/core/Keybinds.cpp` - hook klavesnice (menu + keybindy)
- `src/gui/Gui.cpp` - ImGui okna a tema
- `src/hacks/*.cpp` - hooky podle trid GD (PlayLayer, PlayerObject, ...)
