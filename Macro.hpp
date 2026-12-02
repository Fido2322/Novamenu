#pragma once
#include <Geode/Geode.hpp>
#include <string>
#include <vector>

// Replay / Macro - nahravani a prehravani vstupu podle cisla fyzikalniho kroku
namespace nova::macro {

enum class Mode { Off, Record, Play };

struct Input {
    int step;
    int button;   // 1 = jump, 2 = left, 3 = right
    bool down;
    bool player2;
};

Mode mode();
void setMode(Mode mode);
std::vector<Input> const& inputs();
void clear();

// hooky
bool injecting();                              // true = handleButton vola prehravani
void record(GJBaseGameLayer* layer, int button, bool down, bool player1);
void playFrame(GJBaseGameLayer* layer);        // pred kazdym update: poslat vstupy daneho kroku
void onReset(GJBaseGameLayer* layer);          // po restartu / checkpointu

// soubory v <save slozka modu>/macros/<name>.txt
bool save(std::string const& name);
bool load(std::string const& name);
std::vector<std::string> list();

} // namespace nova::macro
