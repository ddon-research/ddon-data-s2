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

__attribute__((weak)) MtString stl_substr_before(MtString& str, MT_CTSTR p) {
    DDON_STUB("stl_substr_before")
    __builtin_unreachable();
}

__attribute__((weak)) MtString stl_substr_after(MtString& str, MT_CTSTR p) {
    DDON_STUB("stl_substr_after")
    __builtin_unreachable();
}

__attribute__((weak)) void stl_remove(MtString& str, MT_CHAR cut) {
    DDON_STUB("stl_remove")
    /* stub */
}

__attribute__((weak)) void stl_replace(MtString& str, const MtString& from, const MtString& to) {
    DDON_STUB("stl_replace")
    /* stub */
}

__attribute__((weak)) void stl_split(httpdl_array_MtString& ary, MtString str, MT_CHAR delim) {
    DDON_STUB("stl_split")
    /* stub */
}

__attribute__((weak)) u32 lexical_cast_u32_10(MT_CTSTR str) {
    DDON_STUB("lexical_cast_u32_10")
    return {};
}

__attribute__((weak)) u32 lexical_cast_u32_16(MT_CTSTR str) {
    DDON_STUB("lexical_cast_u32_16")
    return {};
}

