#pragma once

namespace nova::gui {

void init();
// vola se z hooku klavesnice; true = klavesa byla spotrebovana menu
bool handleKey(int key);
// true = menu prave ceka na stisk klavesy (nastavovani keybindu)
bool isListening();

} // namespace nova::gui
