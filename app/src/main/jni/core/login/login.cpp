#include "login.h"

#include <pthread.h>
#include <unistd.h>
#include <sys/stat.h>

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include <jni.h>
#include <android/native_activity.h>

#include <curl/curl.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/bio.h>

#include "../app_finder.h"

namespace {
//FREE PANEL -> @ModkeyRegisterRoBot | https://mod.wtf
const char* kAuthEndpoint = "https://mod.wtf/300/connect";
//FREE PANEL -> @ModkeyRegisterRoBot | https://mod.wtf
const char* kPublicKey = R"(-----BEGIN PUBLIC KEY-----

-----END PUBLIC KEY-----)";
//FREE PANEL -> @ModkeyRegisterRoBot | https://mod.wtf
pthread_mutex_t g_mutex = PTHREAD_MUTEX_INITIALIZER;

struct ScopedLock {
    explicit ScopedLock(pthread_mutex_t* m) : mutex(m) { pthread_mutex_lock(mutex); }
    ~ScopedLock() { pthread_mutex_unlock(mutex); }
    pthread_mutex_t* mutex;
};

Auth::State g_state    = Auth::State::Idle;
std::string g_message;
std::string g_username;
std::string g_expiry;
std::string g_token;
uint32_t    g_generation = 0;

pthread_once_t g_curlOnce = PTHREAD_ONCE_INIT;

struct LoginRequest {
    std::string key;
    bool        remember;
    uint32_t    generation;
};

std::string Trim(const std::string& value) {
    size_t begin = 0;
    size_t end   = value.size();
    while (begin < end && std::isspace((unsigned char) value[begin])) ++begin;
    while (end > begin && std::isspace((unsigned char) value[end - 1])) --end;
    return value.substr(begin, end - begin);
}

bool FindJsonKey(const std::string& json, size_t begin, size_t end,
                 const std::string& key, size_t& valuePos) {
    size_t i = begin;
    while (i < end) {
        if (json[i] != '"') { ++i; continue; }

        const size_t keyStart = i + 1;
        size_t j = keyStart;
        bool escaped = false;
        while (j < end) {
            const char c = json[j];
            if (escaped) { escaped = false; ++j; continue; }
            if (c == '\\') { escaped = true; ++j; continue; }
            if (c == '"') break;
            ++j;
        }
        if (j >= end) return false;

        const std::string found = json.substr(keyStart, j - keyStart);
        size_t k = j + 1;
        while (k < end && std::isspace((unsigned char) json[k])) ++k;
        if (k < end && json[k] == ':' && found == key) {
            ++k;
            while (k < end && std::isspace((unsigned char) json[k])) ++k;
            valuePos = k;
            return true;
        }
        i = j + 1;
    }
    return false;
}

bool ParseJsonStringValue(const std::string& json, size_t pos, size_t end,
                          std::string& out) {
    if (pos >= end || json[pos] != '"') return false;
    out.clear();
    size_t i = pos + 1;
    while (i < end) {
        const unsigned char c = (unsigned char) json[i++];
        if (c == '"') return true;
        if (c != '\\') { out.push_back((char) c); continue; }

        if (i >= end) return false;
        const char e = json[i++];
        switch (e) {
            case '"':  out.push_back('"');  break;
            case '\\': out.push_back('\\'); break;
            case '/':  out.push_back('/');  break;
            case 'b':  out.push_back('\b'); break;
            case 'f':  out.push_back('\f'); break;
            case 'n':  out.push_back('\n'); break;
            case 'r':  out.push_back('\r'); break;
            case 't':  out.push_back('\t'); break;
            case 'u': {
                if (end - i < 4) return false;
                unsigned cp = 0;
                for (int n = 0; n < 4; ++n) {
                    const char h = json[i++];
                    cp <<= 4;
                    if (h >= '0' && h <= '9') cp |= (unsigned) (h - '0');
                    else if (h >= 'a' && h <= 'f') cp |= (unsigned) (h - 'a' + 10);
                    else if (h >= 'A' && h <= 'F') cp |= (unsigned) (h - 'A' + 10);
                    else return false;
                }
                if (cp <= 0x7F) {
                    out.push_back((char) cp);
                } else if (cp <= 0x7FF) {
                    out.push_back((char) (0xC0 | (cp >> 6)));
                    out.push_back((char) (0x80 | (cp & 0x3F)));
                } else {
                    out.push_back((char) (0xE0 | (cp >> 12)));
                    out.push_back((char) (0x80 | ((cp >> 6) & 0x3F)));
                    out.push_back((char) (0x80 | (cp & 0x3F)));
                }
                break;
            }
            default:
                return false;
        }
    }
    return false;
}

bool ParseJsonRawValue(const std::string& json, size_t pos, size_t end,
                       std::string& out) {
    out.clear();
    size_t i = pos;
    while (i < end) {
        const char c = json[i];
        if (std::isspace((unsigned char) c) || c == ',' || c == '}' || c == ']') break;
        out.push_back(c);
        ++i;
    }
    return !out.empty();
}

bool GetJsonString(const std::string& json, size_t begin, size_t end,
                   const char* key, std::string& out) {
    size_t pos = 0;
    if (!FindJsonKey(json, begin, end, key, pos)) return false;
    if (pos >= end) return false;
    if (json[pos] == '"') return ParseJsonStringValue(json, pos, end, out);
    return ParseJsonRawValue(json, pos, end, out);
}

bool GetJsonBool(const std::string& json, size_t begin, size_t end,
                 const char* key, bool& out) {
    size_t pos = 0;
    if (!FindJsonKey(json, begin, end, key, pos)) return false;
    if (pos >= end) return false;

    if (json[pos] == '"') {
        std::string value;
        if (!ParseJsonStringValue(json, pos, end, value)) return false;
        out = (value == "true" || value == "1");
        return true;
    }
    if (json.compare(pos, 4, "true") == 0)  { out = true;  return true; }
    if (json.compare(pos, 5, "false") == 0) { out = false; return true; }
    if (json[pos] == '1') { out = true;  return true; }
    if (json[pos] == '0') { out = false; return true; }
    return false;
}

bool JsonObjectRange(const std::string& json, size_t valuePos, size_t end,
                     size_t& objectEnd) {
    if (valuePos >= end || json[valuePos] != '{') return false;

    int depth = 0;
    bool inString = false;
    bool escaped  = false;

    for (size_t i = valuePos; i < end; ++i) {
        const char c = json[i];
        if (inString) {
            if (escaped) escaped = false;
            else if (c == '\\') escaped = true;
            else if (c == '"') inString = false;
            continue;
        }
        if (c == '"') {
            inString = true;
        } else if (c == '{' || c == '[') {
            ++depth;
        } else if (c == '}' || c == ']') {
            --depth;
            if (depth == 0) {
                objectEnd = i;
                return true;
            }
        }
    }
    return false;
}

int Base64Value(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

std::vector<unsigned char> Base64Decode(const std::string& input) {
    std::vector<unsigned char> out;
    out.reserve(input.size() * 3 / 4);

    unsigned int accumulator = 0;
    int bits = 0;
    for (size_t i = 0; i < input.size(); ++i) {
        const unsigned char c = (unsigned char) input[i];
        if (c == '=') break;
        const int value = Base64Value(c);
        if (value < 0) continue;                         
        accumulator = (accumulator << 6) | (unsigned int) value;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back((unsigned char) ((accumulator >> bits) & 0xFF));
        }
    }
    return out;
}

std::string Md5Hex(const std::string& data) {
    std::string result;
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digestLength = 0;

    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    if (!ctx) return result;

    if (EVP_DigestInit_ex(ctx, EVP_md5(), nullptr) == 1 &&
        EVP_DigestUpdate(ctx, data.data(), data.size()) == 1 &&
        EVP_DigestFinal_ex(ctx, digest, &digestLength) == 1) {
        char hex[3];
        result.reserve(digestLength * 2);
        for (unsigned int i = 0; i < digestLength; ++i) {
            std::snprintf(hex, sizeof(hex), "%02x", digest[i]);
            result += hex;
        }
    }
    EVP_MD_CTX_free(ctx);
    return result;
}

                                                       
bool VerifyRsaSignature(const std::string& data, const std::string& signatureBase64,
                        const char* publicKeyPem) {
    std::vector<unsigned char> signature = Base64Decode(signatureBase64);
    if (signature.empty()) return false;

    if (signature.size() == 344) {
        std::string inner((const char*) signature.data(), signature.size());
        signature = Base64Decode(inner);
    }

    BIO* bio = BIO_new_mem_buf(publicKeyPem, -1);
    if (!bio) return false;

    EVP_PKEY* key = PEM_read_bio_PUBKEY(bio, nullptr, nullptr, nullptr);
    BIO_free(bio);
    if (!key) return false;

    const int keySize = EVP_PKEY_size(key);
    if (keySize <= 0 || signature.size() > (size_t) keySize) {
        EVP_PKEY_free(key);
        return false;
    }
    if (signature.size() < (size_t) keySize) {
        signature.insert(signature.begin(),
                         (size_t) keySize - signature.size(), 0);
    }

    bool valid = false;
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    if (ctx) {
        if (EVP_DigestVerifyInit(ctx, nullptr, EVP_sha256(), nullptr, key) == 1 &&
            EVP_DigestVerifyUpdate(ctx, data.data(), data.size()) == 1) {
            valid = EVP_DigestVerifyFinal(ctx, signature.data(), signature.size()) == 1;
        }
        EVP_MD_CTX_free(ctx);
    }

    EVP_PKEY_free(key);
    return valid;
}
//FREE PANEL -> @ModkeyRegisterRoBot | https://mod.wtf
bool EqualsIgnoreCase(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::tolower((unsigned char) a[i]) != std::tolower((unsigned char) b[i])) {
            return false;
        }
    }
    return true;
}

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

std::string JStringToStd(JNIEnv* env, jstring value) {
    if (!value) return std::string();
    const char* chars = env->GetStringUTFChars(value, nullptr);
    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        chars = nullptr;
    }
    std::string result = chars ? chars : "";
    if (chars) env->ReleaseStringUTFChars(value, chars);
    env->DeleteLocalRef(value);
    return result;
}

std::string JniStaticString(JNIEnv* env, jclass cls, const char* fieldName) {
    if (!env || !cls) return std::string();
    jfieldID field = env->GetStaticFieldID(cls, fieldName, "Ljava/lang/String;");
    if (env->ExceptionCheck() || !field) {
        ClearJniException(env);
        return std::string();
    }
    jstring value = (jstring) env->GetStaticObjectField(cls, field);
    return JStringToStd(env, value);
}

std::string GetAndroidId(JNIEnv* env, jobject context) {
    jclass secureClass  = FindClassSafe(env, "android/provider/Settings$Secure");
    jclass contextClass = FindClassSafe(env, "android/content/Context");
    if (!secureClass || !contextClass) {
        if (secureClass)  env->DeleteLocalRef(secureClass);
        if (contextClass) env->DeleteLocalRef(contextClass);
        return std::string();
    }

    jmethodID getString = env->GetStaticMethodID(
        secureClass, "getString",
        "(Landroid/content/ContentResolver;Ljava/lang/String;)Ljava/lang/String;");
    jmethodID getResolver = env->GetMethodID(
        contextClass, "getContentResolver", "()Landroid/content/ContentResolver;");

    if (env->ExceptionCheck() || !getString || !getResolver) {
        ClearJniException(env);
        env->DeleteLocalRef(contextClass);
        env->DeleteLocalRef(secureClass);
        return std::string();
    }

    std::string result;
    jobject resolver = env->CallObjectMethod(context, getResolver);
    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        resolver = nullptr;
    }
    jstring key = env->NewStringUTF("android_id");
    if (resolver && key) {
        jstring value = (jstring) env->CallStaticObjectMethod(secureClass, getString, resolver, key);
        if (env->ExceptionCheck()) {
            env->ExceptionClear();
            value = nullptr;
        }
        result = JStringToStd(env, value);
    }
    if (key) env->DeleteLocalRef(key);
    if (resolver) env->DeleteLocalRef(resolver);

    env->DeleteLocalRef(contextClass);
    env->DeleteLocalRef(secureClass);
    return result;
}

std::string NameUuidFromBytes(JNIEnv* env, const std::string& input) {
    jclass uuidClass = FindClassSafe(env, "java/util/UUID");
    if (!uuidClass) return std::string();

    jmethodID nameUuid = env->GetStaticMethodID(
        uuidClass, "nameUUIDFromBytes", "([B)Ljava/util/UUID;");
    jmethodID toString = env->GetMethodID(
        uuidClass, "toString", "()Ljava/lang/String;");

    if (env->ExceptionCheck() || !nameUuid || !toString) {
        ClearJniException(env);
        env->DeleteLocalRef(uuidClass);
        return std::string();
    }

    jbyteArray bytes = env->NewByteArray((jsize) input.size());
    if (!bytes) {
        env->DeleteLocalRef(uuidClass);
        return std::string();
    }
    env->SetByteArrayRegion(bytes, 0, (jsize) input.size(),
                            (const jbyte*) input.data());
    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        env->DeleteLocalRef(bytes);
        env->DeleteLocalRef(uuidClass);
        return std::string();
    }
//FREE PANEL -> @ModkeyRegisterRoBot | https://mod.wtf
    jobject uuid = env->CallStaticObjectMethod(uuidClass, nameUuid, bytes);
    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        uuid = nullptr;
    }
    std::string result;
    if (uuid) {
        jstring value = (jstring) env->CallObjectMethod(uuid, toString);
        if (env->ExceptionCheck()) {
            env->ExceptionClear();
            value = nullptr;
        }
        result = JStringToStd(env, value);
        env->DeleteLocalRef(uuid);
    }
    env->DeleteLocalRef(bytes);
    env->DeleteLocalRef(uuidClass);
    return result;
}

std::string BuildHardwareId(const std::string& licenseKey) {
    ANativeActivity* activity = Core::AppFinder::GetActivity();
    if (!activity || !activity->vm || !activity->clazz) return std::string("unknown");

    JavaVM* vm = activity->vm;
    JNIEnv* env = nullptr;
    bool attached = false;

    if (vm->GetEnv((void**) &env, JNI_VERSION_1_6) != JNI_OK) {
        if (vm->AttachCurrentThread(&env, nullptr) != JNI_OK) return std::string("unknown");
        attached = true;
    }

    jobject context = env->NewGlobalRef(activity->clazz);
    std::string raw = licenseKey;

    if (context) {
        raw += GetAndroidId(env, context);

        jclass buildClass = FindClassSafe(env, "android/os/Build");
        if (buildClass) {
            raw += JniStaticString(env, buildClass, "MODEL");
            raw += JniStaticString(env, buildClass, "BRAND");
            env->DeleteLocalRef(buildClass);
        }

        const std::string uuid = NameUuidFromBytes(env, raw);
        if (!uuid.empty()) raw = uuid;

        env->DeleteGlobalRef(context);
    }

    if (attached) vm->DetachCurrentThread();
    return raw;
}

std::string JniFilesDir(ANativeActivity* activity) {
    if (!activity || !activity->vm || !activity->clazz) return std::string();

    JavaVM* vm = activity->vm;
    JNIEnv* env = nullptr;
    bool attached = false;
    if (vm->GetEnv((void**) &env, JNI_VERSION_1_6) != JNI_OK) {
        if (vm->AttachCurrentThread(&env, nullptr) != JNI_OK) return std::string();
        attached = true;
    }

    std::string result;
    jobject context = env->NewGlobalRef(activity->clazz);
    jclass contextClass = FindClassSafe(env, "android/content/Context");
    if (context && contextClass) {
        jmethodID getFilesDir = env->GetMethodID(contextClass, "getFilesDir", "()Ljava/io/File;");
        if (env->ExceptionCheck() || !getFilesDir) {
            ClearJniException(env);
        } else {
            jobject file = env->CallObjectMethod(context, getFilesDir);
            if (env->ExceptionCheck()) {
                ClearJniException(env);
                file = nullptr;
            }
            if (file) {
                jclass fileClass = FindClassSafe(env, "java/io/File");
                if (fileClass) {
                    jmethodID getPath = env->GetMethodID(
                        fileClass, "getAbsolutePath", "()Ljava/lang/String;");
                    if (env->ExceptionCheck() || !getPath) {
                        ClearJniException(env);
                    } else {
                        jstring path = (jstring) env->CallObjectMethod(file, getPath);
                        if (env->ExceptionCheck()) {
                            ClearJniException(env);
                            path = nullptr;
                        }
                        result = JStringToStd(env, path);
                    }
                    env->DeleteLocalRef(fileClass);
                }
                env->DeleteLocalRef(file);
            }
        }
    }
    if (contextClass) env->DeleteLocalRef(contextClass);
    if (context) env->DeleteGlobalRef(context);

    if (attached) vm->DetachCurrentThread();
    return result;
}

std::string GetFilesDir() {
    ANativeActivity* activity = Core::AppFinder::GetActivity();
    if (activity && activity->internalDataPath && activity->internalDataPath[0]) {
        return std::string(activity->internalDataPath);
    }

    const std::string viaJni = JniFilesDir(activity);
    if (!viaJni.empty()) return viaJni;

    return std::string("/data/local/tmp");
}

std::string GetKeyPath() {
    return GetFilesDir() + "/auth.key";
}

void InitializeCurl() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

size_t WriteToString(void* contents, size_t size, size_t count, void* userData) {
    const size_t total = size * count;
    std::string* output = static_cast<std::string*>(userData);
    if (output) output->append(static_cast<const char*>(contents), total);
    return total;
}
//FREE PANEL -> @ModkeyRegisterRoBot | https://mod.wtf
CURLcode PerformLoginRequest(const std::string& licenseKey,
                             const std::string& hardwareId,
                             std::string& response) {
    pthread_once(&g_curlOnce, InitializeCurl);

    CURL* curl = curl_easy_init();
    if (!curl) return CURLE_FAILED_INIT;

    char* escapedKey = curl_easy_escape(curl, licenseKey.c_str(), 0);
    char* escapedSerial = curl_easy_escape(curl, hardwareId.c_str(), 0);

    std::string body = "game=pubg&user_key=";
    body += escapedKey ? escapedKey : "";
    body += "&serial=";
    body += escapedSerial ? escapedSerial : "";

    if (escapedKey) curl_free(escapedKey);
    if (escapedSerial) curl_free(escapedSerial);

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/x-www-form-urlencoded");
    headers = curl_slist_append(headers, "Accept: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, kAuthEndpoint);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, (long) body.size());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteToString);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 20L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "hygen-client/1.0");
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);

    const CURLcode result = curl_easy_perform(curl);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return result;
}

bool ValidateResponse(const std::string& licenseKey,
                      const std::string& hardwareId,
                      const std::string& body,
                      std::string& message,
                      std::string& token,
                      std::string& expiry) {
    if (body.empty()) {
        message = "Empty response from the licence server.";
        return false;
    }

    bool status = false;
    if (!GetJsonBool(body, 0, body.size(), "status", status)) {
        message = "Invalid response from the licence server.";
        return false;
    }

    if (!status) {
        std::string reason;
        if (GetJsonString(body, 0, body.size(), "reason", reason) && !reason.empty()) {
            message = reason;
        } else {
            message = "Licence rejected by the server.";
        }
        return false;
    }

    size_t dataPos = 0;
    size_t dataEnd = 0;
    if (!FindJsonKey(body, 0, body.size(), "data", dataPos) ||
        !JsonObjectRange(body, dataPos, body.size(), dataEnd)) {
        message = "Malformed response from the licence server.";
        return false;
    }

    if (!GetJsonString(body, dataPos, dataEnd, "token", token) || token.empty()) {
        message = "The server did not return an access token.";
        return false;
    }

    std::string real;
    std::string signature;
    GetJsonString(body, dataPos, dataEnd, "real", real);
    GetJsonString(body, dataPos, dataEnd, "EXP", expiry);
    GetJsonString(body, dataPos, dataEnd, "xcli4_c", signature);


                                                                                                  
                          
      
                               
                                                                 
                        
        
      
                                                                                   
                                                                 
                        
        
    (void) signature;

    if (real.empty()) {
        real = "pubg-" + licenseKey + "-" + hardwareId +
               "-Vm8Lk7Uj2JmsjCPVPVjrLa7zgfx3uz9E";
    }

    if (!EqualsIgnoreCase(Md5Hex(real), token)) {
        message = "Token mismatch error.";
        return false;
    }

    message = "Authentication successful.";
    return true;
}

bool IsGenerationCurrent(uint32_t generation) {
    ScopedLock lock(&g_mutex);
    return generation == g_generation;
}

void UpdateState(uint32_t generation, Auth::State state, const std::string& message) {
    ScopedLock lock(&g_mutex);
    if (generation != g_generation) return;
    g_state = state;
    g_message = message;
}

void* LoginThread(void* userData) {
    LoginRequest* request = static_cast<LoginRequest*>(userData);
    const std::string key = request->key;
    const bool remember = request->remember;
    const uint32_t generation = request->generation;
    delete request;
//FREE PANEL -> @ModkeyRegisterRoBot | https://mod.wtf
    UpdateState(generation, Auth::State::Connecting, "Contacting the licence server...");

    const std::string hardwareId = BuildHardwareId(key);
    if (!IsGenerationCurrent(generation)) return nullptr;

    std::string response;
    const CURLcode code = PerformLoginRequest(key, hardwareId, response);
    if (!IsGenerationCurrent(generation)) return nullptr;

    if (code != CURLE_OK) {
        UpdateState(generation, Auth::State::Failed,
                    std::string("Network error: ") + curl_easy_strerror(code));
        return nullptr;
    }

    UpdateState(generation, Auth::State::Verifying, "Validating licence token...");

    std::string message;
    std::string token;
    std::string expiry;
    if (!ValidateResponse(key, hardwareId, response, message, token, expiry)) {
        UpdateState(generation, Auth::State::Failed, message);
        return nullptr;
    }

    {
        ScopedLock lock(&g_mutex);
        if (generation != g_generation) return nullptr;
        g_state    = Auth::State::Success;
        g_message  = message;
        g_username = key;
        g_expiry   = expiry;
        g_token    = token;

        if (remember) Auth::SaveKey(key);
        else          Auth::ClearSavedKey();
    }

    return nullptr;
}

}             

namespace Auth {

void Initialize() {
    pthread_once(&g_curlOnce, InitializeCurl);

    {
        ScopedLock lock(&g_mutex);
        if (g_state == State::Connecting || g_state == State::Verifying ||
            g_state == State::Success) {
            return;
        }
    }

    const std::string saved = GetSavedKey();
    if (!saved.empty()) {
        Login(saved, true);
    }
}

bool Login(const std::string& licenseKey, bool rememberKey) {
    const std::string key = Trim(licenseKey);
    if (key.empty()) {
        ScopedLock lock(&g_mutex);
        g_generation++;
        g_state   = State::Failed;
        g_message = "Please enter your licence key.";
        g_username.clear();
        g_expiry.clear();
        g_token.clear();
        return false;
    }

    uint32_t generation = 0;
    {
        ScopedLock lock(&g_mutex);
        if (g_state == State::Connecting || g_state == State::Verifying) return false;

        ++g_generation;
        generation = g_generation;
        g_state    = State::Connecting;
        g_message  = "Contacting the licence server...";
        g_username.clear();
        g_expiry.clear();
        g_token.clear();
    }

    LoginRequest* request = new LoginRequest();
    request->key        = key;
    request->remember   = rememberKey;
    request->generation = generation;

    pthread_t thread;
    if (pthread_create(&thread, nullptr, LoginThread, request) != 0) {
        delete request;
        ScopedLock lock(&g_mutex);
        if (generation == g_generation) {
            g_state   = State::Failed;
            g_message = "Unable to start the authentication thread.";
        }
        return false;
    }

    pthread_detach(thread);
    return true;
}

void Logout() {
    ScopedLock lock(&g_mutex);
    ++g_generation;
    g_state = State::Idle;
    g_message.clear();
    g_username.clear();
    g_expiry.clear();
    g_token.clear();
    ClearSavedKey();
}
//FREE PANEL -> @ModkeyRegisterRoBot | https://mod.wtf
State GetState() {
    ScopedLock lock(&g_mutex);
    return g_state;
}

bool IsBusy() {
    ScopedLock lock(&g_mutex);
    return g_state == State::Connecting || g_state == State::Verifying;
}

bool IsLoggedIn() {
    ScopedLock lock(&g_mutex);
    return g_state == State::Success;
}

std::string GetMessage() {
    ScopedLock lock(&g_mutex);
    return g_message;
}

std::string GetUsername() {
    ScopedLock lock(&g_mutex);
    return g_username;
}

std::string GetExpiry() {
    ScopedLock lock(&g_mutex);
    return g_expiry;
}

std::string GetSavedKey() {
    std::ifstream file(GetKeyPath().c_str(), std::ios::in | std::ios::binary);
    if (!file.good()) return std::string();

    std::string key;
    std::getline(file, key);
    return Trim(key);
}

void SaveKey(const std::string& key) {
    const std::string path = GetKeyPath();
    std::ofstream file(path.c_str(), std::ios::out | std::ios::binary | std::ios::trunc);
    if (!file.good()) return;
    file << Trim(key);
    file.close();
    chmod(path.c_str(), S_IRUSR | S_IWUSR);
}

void ClearSavedKey() {
    unlink(GetKeyPath().c_str());
}

}                  
