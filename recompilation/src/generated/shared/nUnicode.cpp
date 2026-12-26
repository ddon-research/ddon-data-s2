// Reconstructed from the game's DWARF debug information.
#include <new>
#include <wchar.h>
#include "nUnicode.h"
#include "../../XFramework/nGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 nUnicode::GetLength(MT_CWSTR wstr) {
    return static_cast<unsigned int>(wcslen(wstr));
}

__attribute__((weak)) u32 nUnicode::GetForward(MT_WSTR wstr, u32 wcharIndex) {
    DDON_STUB("nUnicode::GetForward")
    return {};
}

u32 nUnicode::Copy(MT_WSTR dst, MT_CWSTR src, u32 maxCharacterCount) {
    u32 src_index = 0;
    u32 dst_index = 0;
    u32 copy_character_count = 0;
    do {
        const MT_WCHAR c = src[src_index++];
        dst[dst_index] = c;
        if (c == 0) {
            break;
        }
        dst_index++;
        const CHARACTER_TYPE char_type = GetCharType(c);
        if (char_type == CHARACTER_TYPE_SURROGATE_UPPER) {
            dst[dst_index] = src[src_index];
            src_index++;
            dst_index++;
        }
        copy_character_count++;
    } while (copy_character_count < maxCharacterCount);
    return dst_index;
}

u32 nUnicode::GetCharacterCount(MT_CWSTR wstr, u32 wcharCount) {
    u32 character_count = 0;
    u32 index = 0;
    while (index < wcharCount) {
        const MT_WCHAR c = wstr[index];
        if (c == 0) {
            break;
        }
        index += (c & 0xfc00) == 0xd800 ? 2 : 1;
        character_count++;
    }
    return character_count;
}

u32 nUnicode::GetIndexFromCount(MT_CWSTR wstr, u32 characterCount) {
    u32 index = 0;
    for (u32 i = 0; i < characterCount; ++i) {
        const MT_WCHAR c = wstr[i];
        if (c == 0) {
            break;
        }
        const u32 char_length = GetCharForwardLength(c);
        index += char_length;
    }
    return index;
}

u32 nUnicode::Insert(MT_WSTR dst, MT_CWSTR src, u32 wcharIndex, u32 maxCharacterCount) {
    u32 src_len_copy = 0;
    
    const u32 dst_count_first = GetCharacterCount(dst, wcharIndex);
    if (dst_count_first < maxCharacterCount) {
        const u32 src_count = GetCharacterCount(src, 0xffffffff);
        u32 src_count_copy = maxCharacterCount - dst_count_first;
        if (src_count_copy > src_count) {
            src_count_copy = src_count;
        }
        src_len_copy = GetIndexFromCount(src, src_count_copy);
    
        const u32 dst_first_and_src_count = dst_count_first + src_count_copy;
        if (dst_first_and_src_count < maxCharacterCount) {
            const u32 dst_count_second = GetCharacterCount(&dst[wcharIndex], 0xffffffff);
            u32 dst_count_second_copy = maxCharacterCount - dst_first_and_src_count;
            if (dst_count_second_copy > dst_count_second) {
                dst_count_second_copy = dst_count_second;
            }
            const u32 dst_len_second_copy = GetIndexFromCount(&dst[wcharIndex], dst_count_second_copy);
            for (u32 i = 1; i <= dst_len_second_copy; ++i) {
                const u32 copy_index = wcharIndex + dst_len_second_copy - i;
                dst[copy_index + src_len_copy] = dst[copy_index];
            }
            dst[wcharIndex + src_len_copy + dst_len_second_copy] = 0;
        } else {
            dst[wcharIndex + src_len_copy] = 0;
        }
    
        for (u32 i = 0; i < src_len_copy; ++i) {
            dst[wcharIndex + i] = src[i];
        }
    }
    return src_len_copy;
}

__attribute__((weak)) u32 nUnicode::ConvertUcs16toUtf8(MT_STR dst, MT_CWSTR wsrc, u32 maxCharacterCount) {
    DDON_STUB("nUnicode::ConvertUcs16toUtf8")
    return {};
}

u32 nUnicode::ConvertUtf8toUcs16(MT_WSTR wdst, MT_CTSTR src, u32 maxCharacterCount) {
    u32 wchar_count = 0;
    if (wdst == nullptr) {
        return wchar_count;
    }
    if (src != nullptr) {
        for (u32 i = 0; i < maxCharacterCount; i++) {
            u32 code = 0;
            nGUI::popToUnicode(code, src);
            if (code == 0) {
                break;
            }
            if ((code & 0xfffff800) == 0xd800) {
                wdst[wchar_count++] = 0x25a1;
            } else if (code >= 0x10000) {
                if (code <= 0x10ffff) {
                    const u32 h = ((code - 0x10000) >> 10) + 0xd800;
                    const u32 l = ((code - 0x10000) & 0x3ff) + 0xdc00;
                    wdst[wchar_count++] = h;
                    wdst[wchar_count++] = l;
                } else {
                    wdst[wchar_count++] = 0x25a1;
                }
            } else {
                wdst[wchar_count++] = code;
            }
        }
    }
    wdst[wchar_count] = 0;
    return wchar_count;
}

