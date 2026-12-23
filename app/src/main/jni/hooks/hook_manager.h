#pragma once

#include "dobby/dobby.h"

namespace Hooks {

    inline int Hook(void *address, void *replace_call, void **origin_call) {
        return DobbyHook(address, replace_call, origin_call);
    }

    inline void *ResolveSymbol(const char *image_name, const char *symbol_name) {
        return DobbySymbolResolver(image_name, symbol_name);
    }

}
