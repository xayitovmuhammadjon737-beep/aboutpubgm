#include <pthread.h>
#include <unistd.h>
#include <jni.h>
//Link all channels -> @AboutPubgM  

//Link all channels -> @AboutPubgM  

//Link all channels -> @AboutPubgM  
#include "utils/log.h"
#include "core/app_finder.h"
#include "core/input_hook.h"
#include "overlay/overlay.h"
#include "ui/fonts/font_loader.h"
#include "ui/style.h"
#include "ui/menu.h"
#include "ui/login_page.h"
#include "features/corner_box.h"
#include "features/aim.h"
#include "features/silent_aim.h"
#include "features/bullet_track.h"
#include "features/memory.h"
#include "helper/kittymemory/MemoryPatch.h"
#include "protection/oxorany/oxorany.h"

namespace {

    void *RunOverlayThread(void *) {
        LOGI("RunOverlayThread started, waiting for activity...");

        while (!Core::AppFinder::GetActivity()) {
            usleep(100000);         
        }

        ANativeActivity *activity = Core::AppFinder::GetActivity();
        LOGI("RunOverlayThread: activity acquired (%p), starting GlesOverlay...", activity);

        Overlay::GlesOverlay::Options options;
        options.activity = activity;

        Overlay::GlesOverlay overlay(options);

        overlay.onInitialized = [&]() {
            ImGuiIO &io = ImGui::GetIO();

            constexpr float kMenuScale = 1.35f;

            UI::FontLoader::LoadFonts(io, 0.75f * kMenuScale);

            UI::Style::ApplyDefaultTheme(kMenuScale);

            UI::LoginPage::Init();
            UI::Menu::InitShadow();

            LOGI("RunOverlayThread: ImGui fonts and style initialized");
        };

        while (true) {
            if (!overlay.BeginFrame()) {
                usleep(16000);
                continue;
            }

            Core::InputHook::SetImGuiReady(true);

            if (!UI::LoginPage::IsLoggedIn()) {
                UI::LoginPage::Draw();
            } else {
                ImDrawList *bgDraw = ImGui::GetBackgroundDrawList();
                CornerBox::DrawESP(bgDraw);
                AimBot::Render(bgDraw);
                SilentAim::Render(bgDraw);
                BulletTrack::Render(bgDraw);
                Memory::Update();

                UI::Menu::Draw();
            }

            overlay.EndFrame();
        }

        return nullptr;
    }

    void *MainHookThread(void *) {
        if (Core::AppFinder::WaitForAppAndActivity()) {
            Core::InputHook::Install();
            uintptr_t UE4 = Core::g_UE4;
                                                                                                                     
                                                                                                                      
                                                                                                                      
                                                                                                                     
        } else {
                                            
        }

        return nullptr;
    }

}

__attribute__((constructor)) void _init() {

    pthread_t hookThread;
    pthread_create(&hookThread, nullptr, MainHookThread, nullptr);
    pthread_detach(hookThread);

    pthread_t overlayThread;
    pthread_create(&overlayThread, nullptr, RunOverlayThread, nullptr);
    pthread_detach(overlayThread);
}

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM *vm, void *reserved) {
    LOGI("JNI_OnLoad called");
    return JNI_VERSION_1_6;
}
