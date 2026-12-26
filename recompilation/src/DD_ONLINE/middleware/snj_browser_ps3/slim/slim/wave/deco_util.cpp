// Reconstructed from the game's DWARF debug information.
#include <new>
#include "wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using TWave = TWave_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_bool CommonUtil_ConfirmDialog(TWave* in_wave, slim_char* in_msg, slim_int in_type);
using TWave = TWave_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_bool CommonUtil_ConfirmDialogWithCheck(TWave* in_wave, slim_char* in_msg, slim_char* in_check_caption, slim_int in_type, slim_bool* out_stop);
using TWave = TWave_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_int CommonUtil_MessageDialogX(TWave* in_wave, slim_char* in_msg, slim_char* in_caption, slim_char* in_check_caption, slim_int in_type, slim_bool* out_check);
using TWave = TWave_;
using slim_byte = unsigned char;
using slim_char = slim_byte;
extern "C" void CommonUtil_NotificationDialog(TWave* in_wave, slim_char* in_msg);
using TWave = TWave_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
extern "C" void CommonUtil_NotificationDialogWithCheck(TWave* in_wave, slim_char* in_msg, slim_char* in_check_caption, slim_bool* out_stop);

__attribute__((weak)) void CommonUtil_NotificationDialog(TWave* in_wave, slim_char* in_msg) {
    DDON_STUB("CommonUtil_NotificationDialog")
    /* stub */
}

slim_int CommonUtil_MessageDialogX(TWave* in_wave, slim_char* in_msg, slim_char* in_caption, slim_char* in_check_caption, slim_int in_type, slim_bool* out_check) {
    return 0;
}

__attribute__((weak)) void CommonUtil_NotificationDialogWithCheck(TWave* in_wave, slim_char* in_msg, slim_char* in_check_caption, slim_bool* out_stop) {
    DDON_STUB("CommonUtil_NotificationDialogWithCheck")
    /* stub */
}

__attribute__((weak)) slim_bool CommonUtil_ConfirmDialog(TWave* in_wave, slim_char* in_msg, slim_int in_type) {
    DDON_STUB("CommonUtil_ConfirmDialog")
    return {};
}

__attribute__((weak)) slim_bool CommonUtil_ConfirmDialogWithCheck(TWave* in_wave, slim_char* in_msg, slim_char* in_check_caption, slim_int in_type, slim_bool* out_stop) {
    DDON_STUB("CommonUtil_ConfirmDialogWithCheck")
    return {};
}

