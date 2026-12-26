// Reconstructed from the game's DWARF debug information.
#include <new>
#include "apppeer.h"
#include "../../../slim/slim/basis/guibase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_int appExIMEEndPeer(slim_int in_bufflen, slim_char* out_buff);
using APPExIMEParam = APPExIMEParam_;
using slim_bool = unsigned int;
extern "C" slim_bool appExIMEStartPeer(APPExIMEParam* in_param);
using APPExJSParam = _tAPPExJSParam;
extern "C" void appExJSDialogEndPeer(APPExJSParam* out_param);
using APPExJSParam = _tAPPExJSParam;
using slim_bool = unsigned int;
extern "C" slim_bool appExJSDialogStartPeer(APPExJSParam* in_param);
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool appNotifyStatePeer(slim_int in_originator, slim_int in_status, slim_int in_param);
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_int appUploadSelectFilePeer(slim_char* out_filename);
extern "C" void snj_browser_event_add_command_suspend();
extern "C" void snj_browser_system_jsdcall(char* msg, char* msgtpl, int msgchrset, int dlgtyp);
extern "C" void snj_browser_system_notify(int typ);

slim_bool appNotifyStatePeer(slim_int in_originator, slim_int in_status, slim_int in_param) {
    if (in_originator == 1) {
        snj_browser_system_notify(in_status);
        return 1;
    } else {
        return 0;
    }
}

__attribute__((weak)) slim_bool appExIMEStartPeer(APPExIMEParam* in_param) {
    DDON_STUB("appExIMEStartPeer")
    return {};
}

__attribute__((weak)) slim_int appExIMEEndPeer(slim_int in_bufflen, slim_char* out_buff) {
    DDON_STUB("appExIMEEndPeer")
    return {};
}

slim_int appUploadSelectFilePeer(slim_char* out_filename) {
    return 0;
}

slim_bool appExJSDialogStartPeer(APPExJSParam* in_param) {
    snj_browser_system_jsdcall(reinterpret_cast<char*>(in_param->fMessage), reinterpret_cast<char*>(in_param->fValue), in_param->fCharset, in_param->fType);
    snj_browser_event_add_command_suspend();
    return 1;
}

__attribute__((weak)) void appExJSDialogEndPeer(APPExJSParam* out_param) {
    DDON_STUB("appExJSDialogEndPeer")
    /* stub */
}

