#include "clipboard.h"

#include <jni.h>
#include <android/native_activity.h>

#include "app_finder.h"

namespace Core {
namespace Clipboard {

namespace {

void ClearJniException(JNIEnv* env) {
    if (env && env->ExceptionCheck()) env->ExceptionClear();
}

jclass FindClassSafe(JNIEnv* env, const char* name) {
    if (!env) return nullptr;
    jclass cls = env->FindClass(name);
    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        return nullptr;
    }
    return cls;
}

std::string ReadClipboardText(JNIEnv* env, jobject context) {
    jclass contextClass   = FindClassSafe(env, "android/content/Context");
    jclass managerClass   = FindClassSafe(env, "android/content/ClipboardManager");
    jclass clipDataClass  = FindClassSafe(env, "android/content/ClipData");
    jclass clipItemClass  = FindClassSafe(env, "android/content/ClipData$Item");
    jclass charSeqClass   = FindClassSafe(env, "java/lang/CharSequence");

    std::string result;

    do {
        if (!contextClass || !managerClass || !clipDataClass ||
            !clipItemClass || !charSeqClass) {
            break;
        }

        jmethodID getSystemService = env->GetMethodID(
            contextClass, "getSystemService",
            "(Ljava/lang/String;)Ljava/lang/Object;");
        if (env->ExceptionCheck() || !getSystemService) {
            ClearJniException(env);
            break;
        }

        jstring serviceName = env->NewStringUTF("clipboard");
        if (!serviceName) break;

        jobject manager = env->CallObjectMethod(context, getSystemService, serviceName);
        if (env->ExceptionCheck()) {
            ClearJniException(env);
            manager = nullptr;
        }
        env->DeleteLocalRef(serviceName);
        if (!manager) break;

        jmethodID getPrimaryClip = env->GetMethodID(
            managerClass, "getPrimaryClip", "()Landroid/content/ClipData;");
        if (env->ExceptionCheck() || !getPrimaryClip) {
            ClearJniException(env);
            env->DeleteLocalRef(manager);
            break;
        }

        jobject clip = env->CallObjectMethod(manager, getPrimaryClip);
        if (env->ExceptionCheck()) {
            ClearJniException(env);
            clip = nullptr;
        }
        env->DeleteLocalRef(manager);
        if (!clip) break;

        jmethodID getItemCount = env->GetMethodID(clipDataClass, "getItemCount", "()I");
        jmethodID getItemAt = env->GetMethodID(
            clipDataClass, "getItemAt", "(I)Landroid/content/ClipData$Item;");
        if (env->ExceptionCheck() || !getItemCount || !getItemAt) {
            ClearJniException(env);
            env->DeleteLocalRef(clip);
            break;
        }

        const jint count = env->CallIntMethod(clip, getItemCount);
        if (env->ExceptionCheck()) {
            ClearJniException(env);
            env->DeleteLocalRef(clip);
            break;
        }
        if (count <= 0) {
            env->DeleteLocalRef(clip);
            break;
        }

        jobject item = env->CallObjectMethod(clip, getItemAt, (jint) 0);
        if (env->ExceptionCheck()) {
            ClearJniException(env);
            item = nullptr;
        }
        env->DeleteLocalRef(clip);
        if (!item) break;

        jmethodID getText = env->GetMethodID(
            clipItemClass, "getText", "()Ljava/lang/CharSequence;");
        if (env->ExceptionCheck() || !getText) {
            ClearJniException(env);
            env->DeleteLocalRef(item);
            break;
        }

        jobject text = env->CallObjectMethod(item, getText);
        if (env->ExceptionCheck()) {
            ClearJniException(env);
            text = nullptr;
        }
        env->DeleteLocalRef(item);
        if (!text) break;

        jmethodID toString = env->GetMethodID(
            charSeqClass, "toString", "()Ljava/lang/String;");
        if (env->ExceptionCheck() || !toString) {
            ClearJniException(env);
            env->DeleteLocalRef(text);
            break;
        }

        jstring value = (jstring) env->CallObjectMethod(text, toString);
        if (env->ExceptionCheck()) {
            ClearJniException(env);
            value = nullptr;
        }
        env->DeleteLocalRef(text);
        if (!value) break;

        const char* chars = env->GetStringUTFChars(value, nullptr);
        if (env->ExceptionCheck()) {
            ClearJniException(env);
            chars = nullptr;
        }
        if (chars) {
            result = chars;
            env->ReleaseStringUTFChars(value, chars);
        }
        env->DeleteLocalRef(value);
    } while (false);

    if (charSeqClass)  env->DeleteLocalRef(charSeqClass);
    if (clipItemClass) env->DeleteLocalRef(clipItemClass);
    if (clipDataClass) env->DeleteLocalRef(clipDataClass);
    if (managerClass)  env->DeleteLocalRef(managerClass);
    if (contextClass)  env->DeleteLocalRef(contextClass);
    return result;
}

}             

std::string GetText() {
    ANativeActivity* activity = AppFinder::GetActivity();
    if (!activity || !activity->vm || !activity->clazz) return std::string();

    JavaVM* vm = activity->vm;
    JNIEnv* env = nullptr;
    bool attached = false;
    if (vm->GetEnv((void**) &env, JNI_VERSION_1_6) != JNI_OK) {
        if (vm->AttachCurrentThread(&env, nullptr) != JNI_OK) return std::string();
        attached = true;
    }

    jobject context = env->NewGlobalRef(activity->clazz);
    std::string result;
    if (context) {
        result = ReadClipboardText(env, context);
        env->DeleteGlobalRef(context);
    }

    if (attached) vm->DetachCurrentThread();
    return result;
}

}                       
}                  
