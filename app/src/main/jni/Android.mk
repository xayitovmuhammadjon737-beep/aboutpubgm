LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := libdobby
LOCAL_SRC_FILES := hooks/dobby/libdobby.a
LOCAL_EXPORT_C_INCLUDES := $(LOCAL_PATH)/hooks/dobby
include $(PREBUILT_STATIC_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libcurl
LOCAL_SRC_FILES := core/login/curl/curl-android-arm64-v8a/lib/libcurl.a
LOCAL_EXPORT_C_INCLUDES := $(LOCAL_PATH)/core/login/curl/curl-android-arm64-v8a/include
include $(PREBUILT_STATIC_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libssl
LOCAL_SRC_FILES := core/login/curl/openssl-android-arm64-v8a/lib/libssl.a
LOCAL_EXPORT_C_INCLUDES := $(LOCAL_PATH)/core/login/curl/openssl-android-arm64-v8a/include
include $(PREBUILT_STATIC_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libcrypto
LOCAL_SRC_FILES := core/login/curl/openssl-android-arm64-v8a/lib/libcrypto.a
LOCAL_EXPORT_C_INCLUDES := $(LOCAL_PATH)/core/login/curl/openssl-android-arm64-v8a/include
include $(PREBUILT_STATIC_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := ezpasta

LOCAL_CFLAGS   := -O3 -fvisibility=hidden -ffunction-sections -fdata-sections -w
LOCAL_CPPFLAGS := -O3 -std=c++17 -fvisibility=hidden -ffunction-sections -fdata-sections -w -fexceptions -frtti -D__forceinline=inline -fms-extensions -DCURL_STATICLIB
LOCAL_LDFLAGS  := -Wl,--gc-sections -Wl,--strip-all

LOCAL_C_INCLUDES := $(LOCAL_PATH) \
                    $(LOCAL_PATH)/sdk \
                    $(LOCAL_PATH)/helper/kittymemory \
                    $(LOCAL_PATH)/helper/includes \
                    $(LOCAL_PATH)/protection/oxorany \
                    $(LOCAL_PATH)/core/login \
                    $(LOCAL_PATH)/core/login/curl/curl-android-arm64-v8a/include \
                    $(LOCAL_PATH)/core/login/curl/openssl-android-arm64-v8a/include \
                    $(LOCAL_PATH)/vendor \
                    $(LOCAL_PATH)/vendor/imgui \
                    $(LOCAL_PATH)/vendor/imgui/backends \
                    $(LOCAL_PATH)/hooks/dobby

LOCAL_SRC_FILES := main.cpp \
                   utils/memory.cpp \
                   core/app_finder.cpp \
                   core/clipboard.cpp \
                   core/input_hook.cpp \
                   core/login/login.cpp \
                   overlay/overlay.cpp \
                   helper/kittymemory/MemoryPatch.cpp \
                   helper/kittymemory/KittyMemory.cpp \
                   helper/kittymemory/KittyUtils.cpp \
                   protection/oxorany/oxorany.cpp \
                   features/esp_math.cpp \
                   features/esp_draw.cpp \
                   features/corner_box.cpp \
                   features/aim.cpp \
                   features/silent_aim.cpp \
                   features/bullet_track.cpp \
                   features/memory.cpp \
                   sdk/SDK/PUBGM_Basic.cpp \
                   sdk/SDK/PUBGM_Basic_functions.cpp \
                   sdk/SDK/PUBGM_CoreUObject_functions.cpp \
                   sdk/SDK/PUBGM_Engine_functions.cpp \
                   sdk/SDK/PUBGM_Gameplay_functions.cpp \
                   sdk/SDK/PUBGM_ShadowTrackerExtra_functions.cpp \
                   ui/fonts/font_loader.cpp \
                   ui/style.cpp \
                   ui/login_page.cpp \
                   ui/menu.cpp \
                   ui/neon_glass.cpp \
                   ui/widgets/child.cpp \
                   ui/widgets/checkbox.cpp \
                   ui/widgets/toggle.cpp \
                   ui/widgets/combo.cpp \
                   ui/widgets/radiobutton.cpp \
                   ui/widgets/segmented.cpp \
                   vendor/imgui/imgui.cpp \
                   vendor/imgui/imgui_draw.cpp \
                   vendor/imgui/imgui_demo.cpp \
                   vendor/imgui/imgui_tables.cpp \
                   vendor/imgui/imgui_widgets.cpp \
                   vendor/imgui/backends/imgui_impl_android.cpp \
                   vendor/imgui/backends/imgui_impl_opengl3.cpp

LOCAL_STATIC_LIBRARIES := libdobby libcurl libssl libcrypto
LOCAL_LDLIBS := -llog -landroid -lEGL -lGLESv3 -lz -ldl

include $(BUILD_SHARED_LIBRARY)
