// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtString& MtString::format(MT_CTSTR format, ...) {
        va_list marker;
        const u32 sizeAlloc = 1024u;
        MT_CHAR temp[sizeAlloc];
        va_start(marker, format);
        vsnprintf(temp, sizeAlloc - 1u, format, marker);
        va_end(marker);
        release();
        create(temp);
        return *this;
}

__attribute__((weak)) MtString::STRING* MtString::concat(MtString::STRING* a, MtString::STRING* b) {
    u32 length = a->length + b->length;
    STRING* v = static_cast<STRING*>(mpAllocator->memAlloc(sizeof(STRING) + length, 16u));
    v->ref = 1;
    v->length = length;
    u8* d = v->str;
    size_t i;
    for (i = 0; i < a->length; i++) {
        *d++ = a->str[i];
    }
    for (i = 0; i < b->length; i++) {
        *d++ = b->str[i];
    }
    *d = '\0';
    return v;
}

s32 MtString::compare(MtString::STRING* a, MtString::STRING* b) const {
    size_t i = 0;
    if (a->length != 0) {
        do {
            if (a->str[i] != b->str[i]) {
                return a->str[i] - b->str[i];
            }
            i += 1ul;
        } while (i < a->length);
    }
    return 0;
}

MT_CTSTR MtString::stristr(MT_CTSTR from, MT_CTSTR key) {
    for (const MT_CHAR* pCursor = from; *pCursor != 0; pCursor++) {
        const MT_CHAR uCursor = (*pCursor & 0x80) ? *pCursor : static_cast<MT_CHAR>(toupper(*pCursor));
        const MT_CHAR uKey = (*key & 0x80) ? *key : static_cast<MT_CHAR>(toupper(*key));
        if (uCursor == uKey) {
            const MT_CHAR* pCmp = key;
            const MT_CHAR* pSrc = pCursor;
            while (true) {
                const MT_CHAR uSrc = (*pSrc & 0x80) ? *pSrc : static_cast<MT_CHAR>(toupper(*pSrc));
                const MT_CHAR uCmp = (*pCmp & 0x80) ? *pCmp : static_cast<MT_CHAR>(toupper(*pCmp));
                if (uCmp != uSrc) {
                    break;
                }
                pCmp++;
                pSrc++;
                if (*pCmp == 0) {
                    return pCursor;
                }
            }
        }
    }
    return nullptr;
}

void MtString::concat(MT_CHAR c) {
    const MT_CHAR s[2] = {c, 0};
    MtString t1(s);
    if (t1.value != nullptr) {
        if (value != nullptr) {
            STRING* t2 = concat(value, t1.value);
            if (value != nullptr && sceAtomicDecrement32(&value->ref) == 1) {
                mpAllocator->memFree(value);
            }
            value = t2;
        } else {
            value = t1.value;
            sceAtomicIncrement32(&value->ref);
        }
    }
}

void MtString::concat(MT_CTSTR str) {
    MtString t1(str);
    if (t1.value != nullptr) {
        if (value != nullptr) {
            STRING* t2 = concat(value, t1.value);
            if (value != nullptr && sceAtomicDecrement32(&value->ref) == 1) {
                mpAllocator->memFree(value);
            }
            value = t2;
        } else {
            value = t1.value;
            sceAtomicIncrement32(&value->ref);
        }
    }
}

