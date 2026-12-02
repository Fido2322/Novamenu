#pragma once
#include <string>
#include <vector>

// Custom Keybinds - vlastni klavesy pro ovladani hrace (skok, vlevo, vpravo, P1 i P2)
namespace nova::inputs {

struct Bind {
    std::string id;
    std::string name;
    int button;    // 1 = jump, 2 = left, 3 = right
    bool player2;
    int key = 0;   // cocos2d::enumKeyCodes, 0 = nenastaveno
};

std::vector<Bind>& binds();
void load();
void setKey(Bind& bind, int key);
// true = klavesa patri vlastnimu ovladani a byla poslana hre
bool handle(int key, bool down);

} // namespace nova::inputs
