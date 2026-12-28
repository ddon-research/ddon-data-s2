// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "str.h"
#include "../../MT/MtCollisionUtil.h"
#include "../../MT/MtString.h"
#include "../../DD_ONLINE/prog/HttpPatchDL/modules/httpPatch/httpPatch.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using MT_CHAR = char;
void stl_remove(MtString& str, MT_CHAR cut);
void stl_replace(MtString& str, const MtString& from, const MtString& to);
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
MtString stl_substr_after(MtString& str, MT_CTSTR p);
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
MtString stl_substr_before(MtString& str, MT_CTSTR p);
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;
u32 lexical_cast_u32_10(MT_CTSTR str);
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;
u32 lexical_cast_u32_16(MT_CTSTR str);
using MT_CHAR = char;
using httpdl_array_MtString = MtCollisionUtil::MtArrayTemplateEx<MtString, true, 1>;
void stl_split(httpdl_array_MtString& ary, MtString str, MT_CHAR delim);

size_t via::str::length(MT_CTSTR str) {
    return ::strlen(str);
}

MtString stl_substr_before(MtString& str, MT_CTSTR p) {
    MT_CHAR tmp[1024];
    s32 len = 0;
    for (MT_CTSTR i = str.ptr(); i < p; i++) {
        tmp[len++] = *i;
    }
    tmp[len] = '\0';
    return MtString(tmp);
}

MtString stl_substr_after(MtString& str, MT_CTSTR p) {
    MT_CHAR tmp[1024];
    s32 len = 0;
    for (MT_CTSTR i = p; i < str.ptr() + str.length(); i++) {
        tmp[len++] = *i;
    }
    tmp[len] = '\0';
    return MtString(tmp);
}

void stl_remove(MtString& str, MT_CHAR cut) {
    u32 len = str.length() + 1;
    if (len == 0) {
        return;
    }
    MT_STR ptr = const_cast<MT_STR>(str.ptr());
    MT_STR tmp = new MT_CHAR[len];
    MT_STR ptr_s = ptr;
    MT_STR tmp_s = tmp;
    for (u32 i = 0, c = 0; i < len; i++, ptr++) {
        if (*ptr != cut && *ptr != '\0') {
            c++;
        } else {
            if (c != 0) {
                memcpy(tmp_s, ptr_s, c);
                tmp_s += c;
            }
            c = 0;
            ptr_s = ptr + 1;
        }
    }
    *tmp_s = '\0';
    str = tmp;
    delete[] tmp;
}

void stl_replace(MtString& str, const MtString& from, const MtString& to) {
    MtString tmp;
    MT_CTSTR pos;
    while ((pos = MtString::strstr(str.ptr(), from.ptr())) != nullptr) {
        tmp = str;
        MT_STR ptr = const_cast<MT_STR>(tmp.ptr());
        int len = 0;
        MT_CTSTR s = str.ptr();
        MT_CTSTR e = s + str.length();
        for (; s < pos; s++) {
            ptr[len++] = *s;
        }
        for (u32 t = 0; t < to.length(); t++) {
            ptr[len++] = to.ptr()[t];
        }
        s += from.length();
        for (; s < e; s++) {
            ptr[len++] = *s;
        }
        ptr[len] = '\0';
        MtString w(ptr);
        str = w;
    }
}

void stl_split(httpdl_array_MtString& ary, MtString str, MT_CHAR delim) {
    u32 len = str.length() + 1;
    MT_STR ptr = const_cast<MT_STR>(str.ptr());
    MT_STR tmp = new MT_CHAR[len];
    memcpy(tmp, ptr, len);
    MT_STR ptr_s = ptr;
    MT_STR tmp_s = tmp;
    MT_STR tmp_i = tmp;
    int c = 0;
    for (u32 i = 0; i < len; i++, ptr_s++) {
        if (*ptr_s == delim || *ptr_s == '\0') {
            c++;
        }
    }
    ary.reserve(c);
    c = 0;
    for (u32 i = 0; i < len; i++, tmp_i++, c++) {
        if (*tmp_i == delim || *tmp_i == '\0') {
            *tmp_i = '\0';
            if (c > 1) {
                ary.add(MtString(tmp_s));
            }
            c = 0;
            tmp_s = tmp_i + 1;
        }
    }
    delete[] tmp;
}

__attribute__((weak)) u32 lexical_cast_u32_10(MT_CTSTR str) {
    DDON_STUB("lexical_cast_u32_10")
    return {};
}

__attribute__((weak)) u32 lexical_cast_u32_16(MT_CTSTR str) {
    DDON_STUB("lexical_cast_u32_16")
    return {};
}

