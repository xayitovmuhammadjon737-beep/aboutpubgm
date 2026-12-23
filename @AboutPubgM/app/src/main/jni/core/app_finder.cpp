#include "app_finder.h"
#include "../utils/log.h"
#include "../utils/memory.h"

#include <unistd.h>

namespace Core {

    android_app *g_App   = nullptr;
    uintptr_t    g_UE4   = 0;
    uintptr_t    g_Anogs = 0;
    static ANativeActivity *s_manualActivity = nullptr;

    void AppFinder::SetActivity(ANativeActivity *activity) {
        s_manualActivity = activity;
    }

    void AppFinder::SetApp(android_app *app) {
        g_App = app;
        if (app && app->activity) {
            s_manualActivity = app->activity;
        }
    }

    ANativeActivity *AppFinder::GetActivity() {
        if (s_manualActivity) return s_manualActivity;
        if (g_App && g_App->activity) return g_App->activity;
        return nullptr;
    }

    android_app *AppFinder::GetApp() {
        return g_App;
    }

    bool AppFinder::WaitForAppAndActivity() {
        while (!g_UE4) {
            g_UE4 = Utils::GetBaseAddress("libUE4.so");
            if (!g_UE4) sleep(1);
        }
        while (!g_Anogs) {
            g_Anogs = Utils::GetBaseAddress("libanogs.so");
            if (!g_Anogs) sleep(1);
        }
        while (!g_App) {
            if (s_manualActivity) break;

            void *appAddr = reinterpret_cast<void *>(g_UE4 + kDefaultGNativeAndroidAppOffset);
            if (Utils::IsPtrValid(appAddr)) {
                android_app **appDoublePtr = reinterpret_cast<android_app **>(appAddr);
                if (appDoublePtr && Utils::IsPtrValid(appDoublePtr)) {
                    android_app *candidate = *appDoublePtr;
                    if (candidate && Utils::IsPtrValid(candidate)) {
                        if (candidate->activity && Utils::IsPtrValid(candidate->activity)) {
                            g_App = candidate;
                            break;
                        }
                    }
                }
            }
            sleep(1);
        }

        return (g_App && g_App->activity) || s_manualActivity != nullptr;
    }

}
