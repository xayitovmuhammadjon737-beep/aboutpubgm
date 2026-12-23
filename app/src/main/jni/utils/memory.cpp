#include "memory.h"
#include "../hooks/dobby/dobby.h"
#include "log.h"

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <fcntl.h>
#include <libgen.h>
#include <inttypes.h>
#include <sys/mman.h>

namespace Utils {

    void Hook(void *target, void *replace, void **backup) {
        if (!target || !replace) return;
        unsigned long page_size = sysconf(_SC_PAGESIZE);
        unsigned long size = page_size * sizeof(uintptr_t);
        if (mprotect((void *) ((uintptr_t) target - ((uintptr_t) target % page_size) - page_size), (size_t) size, PROT_EXEC | PROT_READ | PROT_WRITE) == 0) {
            DobbyHook(target, replace, backup);
        } else {
            DobbyHook(target, replace, backup);
        }
    }

    bool IsPtrValid(void *addr) {
        if (!addr) {
            return false;
        }
        // /dev/null may discard data without reading the supplied address.
        // Read our own memory instead, and fail closed if it cannot be checked.
        static const int fd = open("/proc/self/mem", O_RDONLY | O_CLOEXEC);
        if (fd == -1) return false;
        unsigned char bytes[4];
        return pread(fd, bytes, sizeof(bytes),
                     static_cast<off_t>(reinterpret_cast<uintptr_t>(addr))) ==
               static_cast<ssize_t>(sizeof(bytes));
    }

    uintptr_t GetBaseAddress(const char *name) {
        uintptr_t base = 0;
        char line[512];
        FILE *f = fopen("/proc/self/maps", "r");
        if (!f) {
            return 0;
        }
        while (fgets(line, sizeof line, f)) {
            uintptr_t tmpBase = 0;
            char tmpName[256] = {0};
            if (sscanf(line, "%" PRIXPTR "-%*" PRIXPTR " %*s %*s %*s %*s %s", &tmpBase, tmpName) > 0) {
                if (!strcmp(basename(tmpName), name)) {
                    base = tmpBase;
                    break;
                }
            }
        }
        fclose(f);
        return base;
    }

    uintptr_t GetEndAddress(const char *name) {
        uintptr_t end = 0;
        char line[512];
        FILE *f = fopen("/proc/self/maps", "r");
        if (!f) {
            return 0;
        }
        while (fgets(line, sizeof line, f)) {
            uintptr_t tmpEnd = 0;
            char tmpName[256] = {0};
            if (sscanf(line, "%*" PRIXPTR "-%" PRIXPTR " %*s %*s %*s %*s %s", &tmpEnd, tmpName) > 0) {
                if (!strcmp(basename(tmpName), name)) {
                    end = tmpEnd;
                } else {
                    if (end)
                        break;
                }
            }
        }
        fclose(f);
        return end;
    }

}
