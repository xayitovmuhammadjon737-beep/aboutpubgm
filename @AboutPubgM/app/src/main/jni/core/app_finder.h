#pragma once

#include <android/native_activity.h>
#include "android_native_app_glue.h"
#include "offsets.h"
#include <cstdint>

namespace Core {

    extern android_app *g_App;
    extern uintptr_t    g_UE4;
    extern uintptr_t    g_Anogs;

    class AppFinder {
    public:
        static constexpr uintptr_t kDefaultGNativeAndroidAppOffset = Offsets::GNativeAndroidApp_Offset;
        static bool WaitForAppAndActivity();
        static void SetActivity(ANativeActivity *activity);
        static void SetApp(android_app *app);

        static ANativeActivity *GetActivity();
        static android_app *GetApp();
    };

}
