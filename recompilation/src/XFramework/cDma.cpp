// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cDma.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void cDma::alignedGetClass(void* pDst, void* pSrc, u32 sizeDma, cDma::DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine) {
    void* pRealDst = static_cast<u8*>(pDst) + sizeof(void*);
    void* pRealSrc = static_cast<u8*>(pSrc) + sizeof(void*);
    const u32 sizeRealDma = sizeDma - sizeof(void*);
    memcpy(pRealDst, pRealSrc, (sizeDma != 0) ? sizeRealDma : 0);
}

void cDma::wait(cDma::DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine) {
}

