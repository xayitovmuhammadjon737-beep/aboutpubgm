#pragma once

#include <cstdint>
#include <cstddef>

namespace Utils {
    uintptr_t GetBaseAddress(const char *name);

    uintptr_t GetEndAddress(const char *name);

    bool IsPtrValid(void *addr);

    void Hook(void *target, void *replace, void **backup);

}
