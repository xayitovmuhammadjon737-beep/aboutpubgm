                                                                            
#ifndef ANDROID_MOD_MENU_MACROS_H
#define ANDROID_MOD_MENU_MACROS_H

#if defined(__aarch64__)                             
#include "../and64inlinehook/And64InlineHook.hpp"

#else                                                                                              
#include "../Substrate/SubstrateHook.h"
#include "../Substrate/CydiaSubstrate.h"

#endif

void hook(void *offset, void* ptr, void **orig)
{
#if defined(__aarch64__)
    A64HookFunction(offset, ptr, orig);
#else
    MSHookFunction(offset, ptr, orig);
#endif
}

#define HOOK(offset, ptr, orig) hook((void *)getAbsoluteAddress(targetLibName, string2Offset(offset)), (void *)ptr, (void **)&orig)
#define HOOK_LIB(lib, offset, ptr, orig) hook((void *)getAbsoluteAddress(lib, string2Offset(offset)), (void *)ptr, (void **)&orig)
#define HOOK_LIB_THUMB(lib, offset, ptr, orig) hook((void *)getAbsoluteAddress(lib, string2Offset(offset)+1), (void *)ptr, (void **)&orig)

#define HOOK_NO_ORIG(offset, ptr) hook((void *)getAbsoluteAddress(targetLibName, string2Offset(offset)), (void *)ptr, NULL)
#define HOOK_LIB_NO_ORIG(lib, offset, ptr) hook((void *)getAbsoluteAddress(lib, string2Offset(offset)), (void *)ptr, NULL)

#define HOOKSYM(sym, ptr, org) hook(dlsym(dlopen(targetLibName, 4), sym), (void *)ptr, (void **)&org)
#define HOOKSYM_LIB(lib, sym, ptr, org) hook(dlsym(dlopen(lib, 4), sym), (void *)ptr, (void **)&org)

#define HOOKSYM_NO_ORIG(sym, ptr)  hook(dlsym(dlopen(targetLibName, 4), sym), (void *)ptr, NULL)
#define HOOKSYM_LIB_NO_ORIG(lib, sym, ptr) hook(dlsym(dlopen(lib, 4), sym), (void *)ptr, NULL)

std::vector<MemoryPatch> memoryPatches;
std::vector<uint64_t> offsetVector;

                                    
void patchOffset(const char *fileName, uint64_t offset, std::string hexBytes, bool isOn) {

    MemoryPatch patch = MemoryPatch::createWithHex(fileName, offset, hexBytes);

                                                
    if (std::find(offsetVector.begin(), offsetVector.end(), offset) != offsetVector.end()) {
                                 
        std::vector<uint64_t>::iterator itr = std::find(offsetVector.begin(), offsetVector.end(), offset);
        patch = memoryPatches[std::distance(offsetVector.begin(), itr)];                                    
    } else {
        memoryPatches.push_back(patch);
        offsetVector.push_back(offset);
                        
    }

    if (!patch.isValid()) {
        LOGE("Failing offset: 0x%llu, please re-check the hex", offset);
        return;
    }
    if (isOn) {
        if (!patch.Modify()) {
            LOGE("Something went wrong while patching this offset: 0x%llu", offset);
        }
    } else {
        if (!patch.Restore()) {
            LOGE("Something went wrong while restoring this offset: 0x%llu", offset);
        }
    }
}

void patchOffsetSym(uintptr_t absolute_address, std::string hexBytes, bool isOn) {

    MemoryPatch patch = MemoryPatch::createWithHex(absolute_address, hexBytes);

                                                
    if (std::find(offsetVector.begin(), offsetVector.end(), absolute_address) != offsetVector.end()) {
                                 
        std::vector<uint64_t>::iterator itr = std::find(offsetVector.begin(), offsetVector.end(), absolute_address);
        patch = memoryPatches[std::distance(offsetVector.begin(), itr)];                                    
    } else {
        memoryPatches.push_back(patch);
        offsetVector.push_back(absolute_address);
                        
    }

    if (!patch.isValid()) {
        LOGE("Failing offset: 0x%llu, please re-check the hex", absolute_address);
        return;
    }
    if (isOn) {
        if (!patch.Modify()) {
            LOGE("Something went wrong while patching this offset: 0x%llu", absolute_address);
        }
    } else {
        if (!patch.Restore()) {
            LOGE("Something went wrong while restoring this offset: 0x%llu", absolute_address);
        }
    }
}

#define PATCH(offset, hex) patchOffset(targetLibName, string2Offset(offset), hex, true)
#define PATCH_LIB(lib, offset, hex) patchOffset(lib, string2Offset(offset), hex, true)

#define PATCH_SYM(sym, hex) patchOffset(dlsym(dlopen(targetLibName, 4), sym), hex, true)
#define PATCH_LIB_SYM(lib, sym, hex) patchOffset(dlsym(dlopen(lib, 4), sym), hex, true)

#define PATCH_SWITCH(offset, hex, boolean) patchOffset(targetLibName, string2Offset(offset), hex, boolean)
#define PATCH_LIB_SWITCH(lib, offset, hex, boolean) patchOffset(lib, string2Offset(offset), hex, boolean)

#define PATCH_SYM_SWITCH(sym, hex, boolean) patchOffsetSym((uintptr_t)dlsym(dlopen(targetLibName, 4), sym), hex, boolean)
#define PATCH_LIB_SYM_SWITCH(lib, sym, hex, boolean) patchOffsetSym((uintptr_t)dlsym(dlopen(lib, 4), sym), hex, boolean)

#define RESTORE(offset) patchOffset(targetLibName, string2Offset(offset), "", false)
#define RESTORE_LIB(lib, offset) patchOffset(lib, string2Offset(offset), "", false)

#define RESTORE_SYM(sym) patchOffsetSym((uintptr_t)dlsym(dlopen(targetLibName, 4), sym), "", false)
#define RESTORE_LIB_SYM(lib, sym) patchOffsetSym((uintptr_t)dlsym(dlopen(lib, 4), sym), "", false)

#endif                            
