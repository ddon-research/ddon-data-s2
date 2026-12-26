#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class MtAllocator;

// Declarations
class cDma;

// Type aliases from DWARF
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class cDma
{
public:
    enum DMA_TAG
    {
        TAG_02 = 2,
        TAG_03 = 3,
        TAG_04 = 4,
        TAG_05 = 5,
        TAG_06 = 6,
        TAG_07 = 7,
        TAG_08 = 8,
        TAG_09 = 9,
        TAG_10 = 10,
        TAG_11 = 11,
        TAG_12 = 12,
        TAG_13 = 13,
        TAG_14 = 14,
        TAG_15 = 15,
        TAG_16 = 16,
        TAG_17 = 17,
        TAG_18 = 18,
        TAG_19 = 19,
        TAG_20 = 20,
        TAG_21 = 21,
        TAG_22 = 22,
        TAG_23 = 23,
        TAG_24 = 24,
        TAG_25 = 25,
        TAG_26 = 26,
        TAG_27 = 27,
        TAG_28 = 28,
        TAG_29 = 29,
        TAG_30 = 30,
        TAG_31 = 31,
    };
public:
    cDma();
    virtual ~cDma() {}
    static void alignedGet(void* pDst, void* pSrc, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void alignedGetClass(void* pDst, void* pSrc, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void unalignedGet(void* pDst, void* pSrc, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void unalignedGetClass(void* pDst, void* pSrc, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void alignedPut(void* pSrc, void* pDst, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void alignedPutClass(void* pSrc, void* pDst, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void unalignedPut(void* pSrc, void* pDst, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void unalignedPutClass(void* pSrc, void* pDst, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static u8 u8Get(void* pSrc, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static u16 u16Get(void* pSrc, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static u32 u32Get(void* pSrc, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static u64 u64Get(void* pSrc, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static f32 f32Get(void* pSrc, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void u8Put(u8 value, void* pDst, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void u16Put(u16 value, void* pDst, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void u32Put(u32 value, void* pDst, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void u64Put(u64 value, void* pDst, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void f32Put(f32 value, void* pDst, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void alignedGetSmall(void* pDst, void* pSrc, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void alignedPutSmall(void* pSrc, void* pDst, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static u32 getAutoDmaSize(u32 sizeDma);
    static void* autoAlloc(u32 sizeDma, void* * ppBuffer, u32 sizeBuffer);
    static void* autoGet(void* pDst, void* pSrc, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void* autoGetClass(void* pDst, void* pSrc, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void* autoPut(void* pSrc, void* pDst, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void* autoPutClass(void* pSrc, void* pDst, u32 sizeDma, DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void wait(DMA_TAG tag, const char* szSourceFile, const u32 nSourceLine);
    static void* getAlignedAddr(void* pUnalignedBuffer, u32 align);
    static void* shiftBuffer(void* pUnalignedBuffer, u32 sizeBuffer);
    static void setAllocator(MtAllocator*);
    static MtAllocator* getAllocator();
    static void* operator new(size_t s);
    static void operator delete(void* padr);
    static void* operator new[](size_t s);
    static void operator delete[](void* padr);
public:
    static MtAllocator* mpAllocator;
};

inline cDma::cDma() {
}
