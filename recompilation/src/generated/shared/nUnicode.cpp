// Reconstructed from the game's DWARF debug information.
#include <new>
#include <wchar.h>
#include "nUnicode.h"
#include "../../XFramework/nGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 nUnicode::GetForward(MT_WSTR wstr, u32 wcharIndex) {
    u32 result_index;
    const u32 len = GetLength(wstr);
    if (wcharIndex < len) {
        const u32 char_length = GetCharForwardLength(wstr[wcharIndex]);
        result_index = wcharIndex + char_length;
        return result_index <= len ? result_index : static_cast<u32>(-1);
    }
    return static_cast<u32>(-1);
}

u32 nUnicode::GetLength(MT_CWSTR wstr) {
    return static_cast<unsigned int>(wcslen(wstr));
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

u32 nUnicode::ConvertUcs16toUtf8(MT_STR dst, MT_CWSTR wsrc, u32 maxCharacterCount) {
    u32 char_count = 0;
    if (dst != nullptr) {
        if (wsrc != nullptr) {
            u32 wchar_index = 0;
            for (u32 i = 0; i < maxCharacterCount; i++) {
                const MT_WCHAR wc = wsrc[wchar_index++];
                if (wc == 0) {
                    break;
                }
                u32 code = wc;
                const CHARACTER_TYPE char_type = GetCharType(wc);
                if (char_type == CHARACTER_TYPE_SURROGATE_UPPER) {
                    const MT_WCHAR wc_next = wsrc[wchar_index++];
                    const CHARACTER_TYPE char_type_next = GetCharType(wc_next);
                    if (char_type_next == CHARACTER_TYPE_SURROGATE_LOWER) {
                        code = ((wc - 0xd800) << 10) + (wc_next - 0xdc00) + 0x10000;
                    } else {
                        code = 0x25a1;
                    }
                } else if (char_type == CHARACTER_TYPE_SURROGATE_LOWER) {
                    code = 0x25a1;
                }
                MT_STR buffer = dst + char_count;
                u32 count = 0;
                if (code <= 0x7f) {
                    buffer[0] = code;
                    count = 1;
                } else if (code <= 0x7ff) {
                    buffer[0] = (code >> 6) | 0xc0;
                    buffer[1] = (code & 0x3f) | 0x80;
                    count = 2;
                } else if (code <= 0xffff) {
                    buffer[0] = (code >> 12) | 0xe0;
                    buffer[1] = ((code >> 6) & 0x3f) | 0x80;
                    buffer[2] = (code & 0x3f) | 0x80;
                    count = 3;
                } else if (code <= 0x1fffff) {
                    buffer[0] = (code >> 18) | 0xf0;
                    buffer[1] = ((code >> 12) & 0x3f) | 0x80;
                    buffer[2] = ((code >> 6) & 0x3f) | 0x80;
                    buffer[3] = (code & 0x3f) | 0x80;
                    count = 4;
                } else if (code <= 0x3ffffff) {
                    buffer[0] = (code >> 24) | 0xf8;
                    buffer[1] = ((code >> 18) & 0x3f) | 0x80;
                    buffer[2] = ((code >> 12) & 0x3f) | 0x80;
                    buffer[3] = ((code >> 6) & 0x3f) | 0x80;
                    buffer[4] = (code & 0x3f) | 0x80;
                    count = 5;
                } else if (code <= 0x7fffffff) {
                    buffer[0] = (code >> 30) | 0xfc;
                    buffer[1] = ((code >> 24) & 0x3f) | 0x80;
                    buffer[2] = ((code >> 18) & 0x3f) | 0x80;
                    buffer[3] = ((code >> 12) & 0x3f) | 0x80;
                    buffer[4] = ((code >> 6) & 0x3f) | 0x80;
                    buffer[5] = (code & 0x3f) | 0x80;
                    count = 6;
                }
                char_count += count;
            }
        }
        dst[char_count] = 0;
    }
    return char_count;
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

