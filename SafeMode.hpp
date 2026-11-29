#pragma once
#include <Geode/Geode.hpp>
#include "core/Hacks.hpp"

namespace nova {

// Po dobu existence docasne prepne level do "test modu" (jako start pos),
// takze hra neulozi progres. Puvodni hodnota se vzdy vrati.
struct SafeModeGuard {
    GJBaseGameLayer* layer;
    bool old;
    explicit SafeModeGuard(GJBaseGameLayer* l) : layer(l), old(l->m_isTestMode) {
        if (Hacks::get().safeModeActive()) layer->m_isTestMode = true;
    }
    ~SafeModeGuard() { layer->m_isTestMode = old; }
};

} // namespace nova
