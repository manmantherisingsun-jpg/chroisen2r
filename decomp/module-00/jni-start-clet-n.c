/* Original object 0 (0x1244c-0x13920): the JNI glue between the Java activity
   (com.wine.chroisen2eng.Native) and the native game, in retail address order.
   Native method signatures follow the activity's `native` declarations
   (startCletN([SII)V, handleCletEventN(BII)V, timerCallbackN()V, chargeN(II)V,
   NetLitsenCallbackN([BI)V, TouchBackBtnN()I). The Java-side callbacks are reached through
   the activity object that startCletN keeps as a global reference: an unexported word,
   the first of this object's .bss. */
#include <jni.h>
#include <string.h>
#include <android/log.h>
#include "../include/runtime-globals.h"
#include "../include/port-integer.h"

static jobject javaObject;

/* Callees in other original objects. Prototypes are this object's call shapes. */
extern void startClet(jshort *data, char **values);
extern void handleCletEvent(int event, intptr_t x, int y);
extern void TimerCB(int first, int second);
extern void NetRequest(int kind, int first, int second);
extern void CallBackLitsen(unsigned char *data, int length);
extern int GetMenuStateVal(int slot), GetMenuStateDepth(void), GetDpadFuncVal(int menu);
extern void KeyProc(int kind, int key, int extra);

/* The Java VM, kept by JNI_OnLoad for GetEnv. */
JavaVM *gvm;

/* Java_com_wine_chroisen2eng_Native_startCletN 0x1244c, 156 bytes */
void Java_com_wine_chroisen2eng_Native_startCletN(JNIEnv *env, jobject thiz, jshortArray args, jint size,
                                                  jint kind) {
    __android_log_print(ANDROID_LOG_VERBOSE, "C2_native", "Java_com_wine_chroisen2eng_Native_startCletN");
    /* Text arguments for startClet: two 3-byte dimension strings and the kind. The retail frame holds three
       dimension rows and four argument pointers; startClet reads rows 0-1 and pointers 0-2. */
    char type[3], dimensions[3][3];
    char *values[4];
    type[0] = kind; type[1] = 0; type[2] = 0;
    dimensions[0][0] = (size >> 16) % 256;
    dimensions[0][1] = (size >> 16) / 256;
    dimensions[0][2] = 0;
    dimensions[1][0] = size; dimensions[1][1] = (unsigned)size >> 8; dimensions[1][2] = 0;
    values[0] = dimensions[0]; values[1] = dimensions[1]; values[2] = type;
    javaObject = (*env)->NewGlobalRef(env, thiz);
    startClet((*env)->GetShortArrayElements(env, args, NULL), values);
}

/* Java_com_wine_chroisen2eng_Native_handleCletEventN 0x124e8, 44 bytes */
void Java_com_wine_chroisen2eng_Native_handleCletEventN(JNIEnv *env, jobject thiz, jbyte event, jint x,
                                                        jint y) {
    __android_log_print(ANDROID_LOG_VERBOSE, "C2_native", "chroisen2 handleCletEventN %d %d", x, y);
    handleCletEvent(event, x, y);
}

/* Java_com_wine_chroisen2eng_Native_timerCallbackN 0x12514, 12 bytes */
void Java_com_wine_chroisen2eng_Native_timerCallbackN(JNIEnv *env, jobject thiz) { TimerCB(0, 0); }

/* Java_com_wine_chroisen2eng_Native_chargeN 0x12520, 60 bytes */
void Java_com_wine_chroisen2eng_Native_chargeN(JNIEnv *env, jobject thiz, jint status, jint amount) {
    int kind;
    if (status == 1) {
        __android_log_print(ANDROID_LOG_VERBOSE, "C2_native", "chroisen2 native Native_chargeN called %d %d",
                            status, amount);
        kind = 29;
        if (amount > 499) kind = 3;
        NetRequest(kind, 0, 0);
    }
}

/* Java_com_wine_chroisen2eng_Native_NetLitsenCallbackN 0x1255c, 84 bytes */
void Java_com_wine_chroisen2eng_Native_NetLitsenCallbackN(JNIEnv *env, jobject thiz, jbyteArray array,
                                                          jint length) {
    jboolean copied;
    jbyte *data;
    if (array == NULL) return;
    data = (*env)->GetByteArrayElements(env, array, &copied);
    memcpy(idata, data, length);
    (*env)->ReleaseByteArrayElements(env, array, data, 0);
    CallBackLitsen(idata, length);
}

/* JNI_OnLoad 0x125b0, 20 bytes */
jint JNI_OnLoad(JavaVM *vm, void *reserved) {
    gvm = vm;
    return JNI_VERSION_1_4;
}

/* GetEnv 0x125c4, 52 bytes */
JNIEnv *GetEnv(void) {
    /* The target leaves this slot uninitialized; zeroing it emits an extra store. */
    JNIEnv *env;
    (*gvm)->GetEnv(gvm, (void **)&env, JNI_VERSION_1_4);
    if (env == NULL) (*gvm)->AttachCurrentThread(gvm, &env, NULL);
    return env;
}

/* SetTimer 0x125f8, 88 bytes */
void SetTimer(int value) {
    JNIEnv *env = GetEnv();
    jclass klass = (*env)->GetObjectClass(env, javaObject);
    jmethodID id = (*env)->GetMethodID(env, klass, "setTimer", "(I)V");
    (*env)->CallVoidMethod(env, javaObject, id, value);
    (*env)->DeleteLocalRef(env, klass);
}

/* sendIBuyRequest 0x12650, 136 bytes */
void sendIBuyRequest(const char *name, int a, int b, int c) {
    JNIEnv *env = GetEnv();
    jstring text = (*env)->NewStringUTF(env, name);
    jclass klass = (*env)->GetObjectClass(env, javaObject);
    jmethodID id = (*env)->GetMethodID(env, klass, "buyItem", "(Ljava/lang/String;III)V");
    (*env)->CallVoidMethod(env, javaObject, id, text, a, b, c);
    (*env)->DeleteLocalRef(env, text);
    (*env)->DeleteLocalRef(env, klass);
}

/* getResourceSize 0x126d8, 120 bytes */
int getResourceSize(const char *name) {
    JNIEnv *env = GetEnv();
    jstring text;
    jclass klass;
    jmethodID id;
    int result;
    if (!name) return 0;
    text = (*env)->NewStringUTF(env, name);
    klass = (*env)->GetObjectClass(env, javaObject);
    id = (*env)->GetMethodID(env, klass, "getResourceSize", "(Ljava/lang/String;)I");
    result = (*env)->CallIntMethod(env, javaObject, id, text);
    (*env)->DeleteLocalRef(env, klass);
    (*env)->DeleteLocalRef(env, text);
    return result;
}

/* getResource 0x12750, 176 bytes: copy the requested bytes from the Java resource callback. */
void getResource(const char *name, void *output, unsigned size) {
    JNIEnv *env;
    jstring text;
    jclass klass;
    jmethodID id;
    jbyteArray array;
    if (!name) {
        return;
    }
    env = GetEnv();
    text = (*env)->NewStringUTF(env, name);
    klass = (*env)->GetObjectClass(env, javaObject);
    id = (*env)->GetMethodID(env, klass, "getResource", "(Ljava/lang/String;)[B");
    array = (*env)->CallObjectMethod(env, javaObject, id, text);
    if (array) {
        jboolean copied;
        jbyte *data = (*env)->GetByteArrayElements(env, array, &copied);
        memcpy(output, data, size);
        (*env)->ReleaseByteArrayElements(env, array, data, 0);
        (*env)->DeleteLocalRef(env, klass);
        (*env)->DeleteLocalRef(env, text);
    } else {
        /* Without an array the class reference is not released. */
        (*env)->DeleteLocalRef(env, text);
    }
}

/* getResourcePath 0x12800, 4 bytes */
int getResourcePath(void) { return 0; }

/* getDocumentFolder 0x12804, 12 bytes: document root used by platform file helpers. */
const char *getDocumentFolder(void) { return "/data/data/com.wine.chroisen2eng"; }

/* WINEPlaySound 0x12810, 132 bytes */
void WINEPlaySound(const char *name, int a, int b) {
    JNIEnv *env;
    jstring text;
    jclass klass;
    jmethodID id;
    if (!name) return;
    env = GetEnv();
    text = (*env)->NewStringUTF(env, name);
    klass = (*env)->GetObjectClass(env, javaObject);
    id = (*env)->GetMethodID(env, klass, "GamePlaySound", "(Ljava/lang/String;II)V");
    (*env)->CallVoidMethod(env, javaObject, id, text, a, b);
    (*env)->DeleteLocalRef(env, klass);
    (*env)->DeleteLocalRef(env, text);
}

/* A void Java callback without arguments, or with the given int arguments. */
#define VOID_BRIDGE(name, method, signature, parameters, ...) \
    void name parameters { \
        JNIEnv *env = GetEnv(); \
        jclass klass = (*env)->GetObjectClass(env, javaObject); \
        jmethodID id = (*env)->GetMethodID(env, klass, method, signature); \
        (*env)->CallVoidMethod(env, javaObject, id, ##__VA_ARGS__); \
        (*env)->DeleteLocalRef(env, klass); \
    }
/* An int Java callback without arguments. */
#define INT_BRIDGE(name, method) \
    int name(void) { \
        JNIEnv *env = GetEnv(); \
        jclass klass = (*env)->GetObjectClass(env, javaObject); \
        jmethodID id = (*env)->GetMethodID(env, klass, method, "()I"); \
        int value = (*env)->CallIntMethod(env, javaObject, id); \
        (*env)->DeleteLocalRef(env, klass); \
        return value; \
    }
/* A logged void Java callback without arguments. */
#define LOGGED_BRIDGE(name, method, message) \
    void name(void) { \
        __android_log_print(ANDROID_LOG_VERBOSE, "C2_native", message); \
        JNIEnv *env = GetEnv(); \
        jclass klass = (*env)->GetObjectClass(env, javaObject); \
        jmethodID id = (*env)->GetMethodID(env, klass, method, "()V"); \
        (*env)->CallVoidMethod(env, javaObject, id); \
        (*env)->DeleteLocalRef(env, klass); \
    }

/* WINEStopSound 0x12894, 80 bytes */
VOID_BRIDGE(WINEStopSound, "GameStopSound", "()V", (void))
/* WINEVibrate 0x128e4, 80 bytes */
VOID_BRIDGE(WINEVibrate, "GameVibrate", "(II)V", (void))
/* WINESetBrightness 0x12934, 88 bytes */
VOID_BRIDGE(WINESetBrightness, "setBrightnessRelativity", "(I)V", (int value), value)

/* WINEGetPhoneNumber 0x1298c, 164 bytes */
void WINEGetPhoneNumber(char *output, int size) {
    JNIEnv *env = GetEnv();
    jclass klass = (*env)->GetObjectClass(env, javaObject);
    jmethodID id = (*env)->GetMethodID(env, klass, "getPhoneNumber", "()[B");
    jbyteArray array = (*env)->CallObjectMethod(env, javaObject, id);
    if (array) {
        jboolean copied;
        jbyte *data = (*env)->GetByteArrayElements(env, array, &copied);
        memcpy(output, data, size);
        __android_log_print(ANDROID_LOG_VERBOSE, "C2_native", "chroisen2 native WINEGetPhoneNumber %s", output);
        (*env)->ReleaseByteArrayElements(env, array, data, 0);
        (*env)->DeleteLocalRef(env, klass);
    }
}

/* WINEGetPhoneModel 0x12a30, 144 bytes */
void WINEGetPhoneModel(char *output, int size) {
    JNIEnv *env = GetEnv();
    jclass klass = (*env)->GetObjectClass(env, javaObject);
    jmethodID id = (*env)->GetMethodID(env, klass, "getPhoneModel", "()[B");
    jbyteArray array = (*env)->CallObjectMethod(env, javaObject, id);
    if (array) {
        jboolean copied;
        jbyte *data = (*env)->GetByteArrayElements(env, array, &copied);
        memcpy(output, data, size);
        (*env)->ReleaseByteArrayElements(env, array, data, 0);
        (*env)->DeleteLocalRef(env, klass);
    }
}

/* WINEconnect 0x12ac0, 84 bytes */
int WINEconnect(void) {
    JNIEnv *env = GetEnv();
    jclass klass = (*env)->GetObjectClass(env, javaObject);
    jmethodID id = (*env)->GetMethodID(env, klass, "connect", "()I");
    (*env)->CallIntMethod(env, javaObject, id);
    (*env)->DeleteLocalRef(env, klass);
    return 1;
}

/* WINEsendmsg 0x12b14, 144 bytes */
int WINEsendmsg(const jbyte *input, int size) {
    JNIEnv *env = GetEnv();
    jbyteArray array = (*env)->NewByteArray(env, size);
    jclass klass;
    jmethodID id;
    int result;
    (*env)->SetByteArrayRegion(env, array, 0, size, input);
    klass = (*env)->GetObjectClass(env, javaObject);
    id = (*env)->GetMethodID(env, klass, "sendmsg", "([BI)I");
    result = (*env)->CallIntMethod(env, javaObject, id, array, size);
    (*env)->DeleteLocalRef(env, klass);
    (*env)->DeleteLocalRef(env, array);
    return result;
}

/* WINEclose 0x12ba4, 104 bytes */
LOGGED_BRIDGE(WINEclose, "close", "chroisen2 native WINEclose")
/* WINECallMCenter 0x12c0c, 104 bytes */
LOGGED_BRIDGE(WINECallMCenter, "callmcenter", "chroisen2 native WINEclose")
/* WINEselectLanguage 0x12c74, 88 bytes */
VOID_BRIDGE(WINEselectLanguage, "selectLanguage", "(I)V", (int value), value)
/* GetLanguageChange 0x12ccc, 84 bytes */
INT_BRIDGE(GetLanguageChange, "GetLanguageChange")
/* GetLanguage 0x12d20, 84 bytes */
INT_BRIDGE(GetLanguage, "GetLanguage")

/* WINEsetString 0x12d74, 264 bytes */
int WINEsetString(const jbyte *input, int size, int a, int b, int c, int d, int e, char *output) {
    JNIEnv *env;
    jbyteArray array;
    jclass klass;
    jmethodID id;
    jbyteArray result;
    if (size <= 0) return 0;
    env = GetEnv();
    array = (*env)->NewByteArray(env, size);
    (*env)->SetByteArrayRegion(env, array, 0, size, input);
    klass = (*env)->GetObjectClass(env, javaObject);
    id = (*env)->GetMethodID(env, klass, "DrawText", "([BIIIII)[B");
    result = (*env)->CallObjectMethod(env, javaObject, id, array, a, b, c, d, e);
    if (result) {
        int count = (*env)->GetArrayLength(env, result);
        if (count > 0) {
            jboolean copied;
            jbyte *data = (*env)->GetByteArrayElements(env, result, &copied);
            memcpy(output, data, count);
            (*env)->ReleaseByteArrayElements(env, result, data, 0);
            (*env)->DeleteLocalRef(env, klass);
            (*env)->DeleteLocalRef(env, array);
            return count;
        }
        (*env)->DeleteLocalRef(env, NULL);
        return 0;
    }
    (*env)->DeleteLocalRef(env, result);
    return 0;
}

/* GetTextData 0x12e7c, 176 bytes */
void GetTextData(int a, int b, char *output) {
    JNIEnv *env = GetEnv();
    jclass klass = (*env)->GetObjectClass(env, javaObject);
    jmethodID id = (*env)->GetMethodID(env, klass, "GetTextData", "(II)[B");
    jbyteArray array = (*env)->CallObjectMethod(env, javaObject, id, a, b);
    int size = (*env)->GetArrayLength(env, array);
    if (array) {
        jboolean copied;
        jbyte *data = (*env)->GetByteArrayElements(env, array, &copied);
        memset(output, 0, size);
        memcpy(output, data, size);
        (*env)->ReleaseByteArrayElements(env, array, data, 0);
        (*env)->DeleteLocalRef(env, klass);
    }
}

/* WINEgetStrLen 0x12f2c, 84 bytes */
INT_BRIDGE(WINEgetStrLen, "GetStrLen")

/* WINEgetStrWidth 0x12f80, 156 bytes */
int WINEgetStrWidth(const jbyte *input, int size, int a, int b) {
    JNIEnv *env = GetEnv();
    jbyteArray array = (*env)->NewByteArray(env, size);
    jclass klass;
    jmethodID id;
    int result;
    (*env)->SetByteArrayRegion(env, array, 0, size, input);
    klass = (*env)->GetObjectClass(env, javaObject);
    id = (*env)->GetMethodID(env, klass, "GetStrWidth", "([BII)I");
    result = (*env)->CallIntMethod(env, javaObject, id, array, a, b);
    (*env)->DeleteLocalRef(env, klass);
    (*env)->DeleteLocalRef(env, array);
    return result;
}

/* WINEsetVIew 0x1301c, 88 bytes */
VOID_BRIDGE(WINEsetVIew, "setVIew", "(I)V", (int value), value)
/* WINEsetGlobalColor 0x13074, 88 bytes */
VOID_BRIDGE(WINEsetGlobalColor, "SetGlobalColor", "(I)V", (int value), value)

/* setIDInput 0x130cc, 108 bytes */
void setIDInput(int value) {
    __android_log_print(ANDROID_LOG_VERBOSE, "C2_native", "chroisen2 native setIDInput");
    JNIEnv *env = GetEnv();
    jclass klass = (*env)->GetObjectClass(env, javaObject);
    jmethodID id = (*env)->GetMethodID(env, klass, "setIDInput", "(I)V");
    (*env)->CallVoidMethod(env, javaObject, id, value);
    (*env)->DeleteLocalRef(env, klass);
}

/* getID 0x13138, 172 bytes */
void getID(char *output) {
    __android_log_print(ANDROID_LOG_VERBOSE, "C2_native", "chroisen2 native getID");
    JNIEnv *env = GetEnv();
    jclass klass = (*env)->GetObjectClass(env, javaObject);
    jmethodID id = (*env)->GetMethodID(env, klass, "getID", "()[B");
    jbyteArray array = (*env)->CallObjectMethod(env, javaObject, id);
    if (array) {
        jboolean copied;
        jbyte *data = (*env)->GetByteArrayElements(env, array, &copied);
        memset(output, 0, 12);
        memcpy(output, data, 12);
        (*env)->ReleaseByteArrayElements(env, array, data, 0);
        (*env)->DeleteLocalRef(env, klass);
    }
}

/* setGoldInput 0x131e4, 104 bytes */
LOGGED_BRIDGE(setGoldInput, "setGoldInput", "chroisen2 native setGoldInput")

/* getGold 0x1324c, 164 bytes */
void getGold(char *output) {
    __android_log_print(ANDROID_LOG_VERBOSE, "C2_native", "chroisen2 native getGold");
    JNIEnv *env = GetEnv();
    jclass klass = (*env)->GetObjectClass(env, javaObject);
    jmethodID id = (*env)->GetMethodID(env, klass, "getGold", "()[B");
    jbyteArray array = (*env)->CallObjectMethod(env, javaObject, id);
    if (array) {
        jboolean copied;
        jbyte *data = (*env)->GetByteArrayElements(env, array, &copied);
        memcpy(output, data, 12);
        (*env)->ReleaseByteArrayElements(env, array, data, 0);
        (*env)->DeleteLocalRef(env, klass);
    }
}

/* TabJoyView 0x132f0, 172 bytes */
void TabJoyView(const char *input) {
    __android_log_print(ANDROID_LOG_VERBOSE, "C2_native", "chroisen2 native TabJoyView === %s ", input);
    JNIEnv *env = GetEnv();
    jbyteArray array = (*env)->NewByteArray(env, strlen(input));
    jclass klass;
    jmethodID id;
    (*env)->SetByteArrayRegion(env, array, 0, strlen(input), (const jbyte *)input);
    klass = (*env)->GetObjectClass(env, javaObject);
    id = (*env)->GetMethodID(env, klass, "TabJoyView", "([B)V");
    (*env)->CallVoidMethod(env, javaObject, id, array);
    (*env)->DeleteLocalRef(env, klass);
    (*env)->DeleteLocalRef(env, array);
}

/* UnityAdsView 0x1339c, 104 bytes */
LOGGED_BRIDGE(UnityAdsView, "UnityAdsView", "chroisen2 native AdColonyView")
/* UnityAds2View 0x13404, 104 bytes */
LOGGED_BRIDGE(UnityAds2View, "UnityAds2View", "chroisen2 native AdColony2View")
/* AdMobView 0x1346c, 88 bytes */
VOID_BRIDGE(AdMobView, "AdMobView", "(I)V", (int value), value)
/* AdmobMainView 0x134c4, 104 bytes */
LOGGED_BRIDGE(AdmobMainView, "AdmobMainView", "chroisen2 native AdMobView")

/* AdmobFrontClearView 0x1352c, 112 bytes */
void AdmobFrontClearView(int value) {
    __android_log_print(ANDROID_LOG_VERBOSE, "C2_native", "chroisen2 native AdmobFrontClearView : %d", value);
    JNIEnv *env = GetEnv();
    jclass klass = (*env)->GetObjectClass(env, javaObject);
    jmethodID id = (*env)->GetMethodID(env, klass, "AdmobFrontClearView", "(I)V");
    (*env)->CallVoidMethod(env, javaObject, id, value);
    (*env)->DeleteLocalRef(env, klass);
}

/* AdViewFreeFlag 0x1359c, 96 bytes */
VOID_BRIDGE(AdViewFreeFlag, "AdViewFreeFlag", "(II)V", (int a, int b), a, b)
/* GetUnityAdsPoint 0x135fc, 84 bytes */
INT_BRIDGE(GetUnityAdsPoint, "GetUnityAdsPoint")
/* GetUnityAds2Point 0x13650, 84 bytes */
INT_BRIDGE(GetUnityAds2Point, "GetUnityAds2Point")
/* SetViewChange 0x136a4, 88 bytes */
VOID_BRIDGE(SetViewChange, "SetViewChange", "(I)V", (int value), value)
/* SetEventChange 0x136fc, 96 bytes */
VOID_BRIDGE(SetEventChange, "SetEventChange", "(II)V", (int a, int b), a, b)
/* ViewAchieve 0x1375c, 80 bytes */
VOID_BRIDGE(ViewAchieve, "ViewAchieve", "()V", (void))
/* SetAchieve 0x137ac, 88 bytes */
VOID_BRIDGE(SetAchieve, "SetAchieve", "(I)V", (int value), value)

/* TouchBackBtn 0x13804, 108 bytes */
int TouchBackBtn(void) {
    int flags;
    if (GetMenuStateVal(0) == 2) return 0;
    if (GetMenuStateVal(0) == 6 && GetMenuStateDepth() == 1 && GetMenuStateVal(1) == 0) return 0;
    if (GetMenuStateVal(0) == 1) return 0;
    flags = GetDpadFuncVal(GetMenuStateVal(0));
    if (GetMenuStateVal(0) != 7 && (flags & 0x10004)) KeyProc(2, -16, 0);
    return 1;
}

/* Java_com_wine_chroisen2eng_Native_TouchBackBtnN 0x13870, 8 bytes */
jint Java_com_wine_chroisen2eng_Native_TouchBackBtnN(JNIEnv *env, jobject thiz) { return TouchBackBtn(); }

/* SystemOut 0x13878, 2 bytes: the disabled debug log; callers pass a text and its length. */
void SystemOut(const char *text, int length) {}
/* SystemOut1 0x1387a, 2 bytes */
void SystemOut1(void) {}

/* LoadTerms 0x1387c, 80 bytes */
VOID_BRIDGE(LoadTerms, "LoadTerms", "()V", (void))
/* GetTerms 0x138cc, 84 bytes */
INT_BRIDGE(GetTerms, "GetTerms")
