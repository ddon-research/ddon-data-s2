// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include "nAutomation.h"
#include "../MT/MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nAutomation {
static u32 mCallbackNum;
}

namespace nAutomation {
static void* mCallbackList[4];
}

__attribute__((weak)) void nAutomation::finalize() {
    DDON_STUB("nAutomation::finalize")
    /* stub */
}

u32 nAutomation::encodeURL(MT_CHAR* pDst, const MT_CHAR* pSrc) {
    u32 nUsed = 1;
    char* w = pDst;
    const char* p = pSrc;
    while (*p != '\0') {
        const char c = *p++;
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '.' || c == '_') {
            if (w != nullptr) {
                *w++ = c;
            }
            nUsed++;
        } else if (c == ' ') {
            if (w != nullptr) {
                *w++ = '+';
            }
            nUsed++;
        } else {
            if (w != nullptr) {
                sprintf(w, "%%%02X", static_cast<u8>(c));
                w += 3;
            }
            nUsed += 3;
        }
    }
    return nUsed;
}

