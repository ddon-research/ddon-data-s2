// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "jsobjobj.h"
#include "jsval.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_byte = unsigned char;
using slim_char = slim_byte;
extern "C" void appJSExtendFunctionAdd(slim_char* fname, void* pFunc);
extern "C" void appJSExtendFunctionTableInit();
using TJSCCodeInfo = TJSCCodeInfo_;
extern "C" TJSCCodeInfo* appJSExtendTablePeer();
extern "C" int appJSExtend_Check(void* eng);
extern "C" int appJSExtend_GetArgNum(void* argv);
extern "C" int appJSExtend_GetArgType(void* argv, int n);
extern "C" int appJSExtend_GetInt(void* eng, void* argv, int n, int* num);
extern "C" int appJSExtend_GetString(void* eng, void* argv, int n, char* dst, int dstsiz);
extern "C" int appJSExtend_GetStringMemSize(void* eng, void* argv, int n);
extern "C" void appJSExtend_ReturnBool(void* eng, int num);
extern "C" void appJSExtend_ReturnNull(void* eng);
extern "C" void appJSExtend_ReturnString(void* eng, char* s);
extern "C" void appJSExtend_ReturnVoid(void* eng);

__attribute__((weak)) int appJSExtend_Check(void* eng) {
    DDON_STUB("appJSExtend_Check")
    return {};
}

int appJSExtend_GetArgNum(void* argv) {
    return static_cast<int>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(argv) + 16)) - (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(argv) + 12)));
}

__attribute__((weak)) int appJSExtend_GetArgType(void* argv, int n) {
    DDON_STUB("appJSExtend_GetArgType")
    return {};
}

__attribute__((weak)) int appJSExtend_GetInt(void* eng, void* argv, int n, int* num) {
    DDON_STUB("appJSExtend_GetInt")
    return {};
}

__attribute__((weak)) int appJSExtend_GetStringMemSize(void* eng, void* argv, int n) {
    DDON_STUB("appJSExtend_GetStringMemSize")
    return {};
}

__attribute__((weak)) int appJSExtend_GetString(void* eng, void* argv, int n, char* dst, int dstsiz) {
    DDON_STUB("appJSExtend_GetString")
    return {};
}

__attribute__((weak)) void appJSExtend_ReturnBool(void* eng, int num) {
    DDON_STUB("appJSExtend_ReturnBool")
    /* stub */
}

__attribute__((weak)) void appJSExtend_ReturnNull(void* eng) {
    DDON_STUB("appJSExtend_ReturnNull")
    /* stub */
}

__attribute__((weak)) void appJSExtend_ReturnVoid(void* eng) {
    DDON_STUB("appJSExtend_ReturnVoid")
    /* stub */
}

__attribute__((weak)) void appJSExtend_ReturnString(void* eng, char* s) {
    DDON_STUB("appJSExtend_ReturnString")
    /* stub */
}

__attribute__((weak)) void appJSExtendFunctionTableInit() {
    DDON_STUB("appJSExtendFunctionTableInit")
    /* stub */
}

__attribute__((weak)) void appJSExtendFunctionAdd(slim_char* fname, void* pFunc) {
    DDON_STUB("appJSExtendFunctionAdd")
    /* stub */
}

__attribute__((weak)) TJSCCodeInfo* appJSExtendTablePeer() {
    DDON_STUB("appJSExtendTablePeer")
    return nullptr;
}

