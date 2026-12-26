#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TRect_;
struct iTImageDecoder_;
struct slim_opaque_;
struct slim_vhandle_;

// Declarations
struct TImageDecoderClass_;
struct TWWWImageClass_;
struct TWWWPixelMapClassGlobal_;
struct TWWWPixelMapClassPool_;
struct TWWWPixelMapClass_;
struct TWWWPixelMap_;
struct iTWWWImage_;

// Type aliases from DWARF
using slim_word = unsigned int;
using TColor = slim_word;
using TImageDecoder = iTImageDecoder_* *;
using TRect = TRect_;
using TWWWImage = iTWWWImage_* *;
using TWWWImageClass = TWWWImageClass_;
using TWWWPixelMap = TWWWPixelMap_;
using TWWWPixelMapClass = TWWWPixelMapClass_;
using TWWWPixelMapClassGlobal = TWWWPixelMapClassGlobal_;
using TWWWPixelMapClassPool = TWWWPixelMapClassPool_;
using slim_int = int;
using WWWPixelMap_DetermineResizeAlgorithmProc = slim_int(*)(TWWWPixelMap*, slim_int, slim_int);
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_opaque = slim_opaque_*;
using slim_vhandle = slim_vhandle_*;
using slim_wwwpixmap_externalized_lockunlock_pixel_proc = void* (*)(slim_opaque, void* *, void* *, slim_bool);

struct TImageDecoderClass_
{
public:
    slim_int(*fGetSizeProc)(void*, slim_int, slim_int, slim_int, slim_int, slim_int*, slim_int*);  // offset: 0x0
    TImageDecoder(*fNewProc)(void*);  // offset: 0x8
    void(*fDeleteProc)(TImageDecoder);  // offset: 0x10
    slim_int(*fProgressProc)(TImageDecoder, TWWWImage, slim_byte*, slim_int, slim_int, slim_int, slim_int);  // offset: 0x18
    slim_int(*fSetClipRectProc)(TImageDecoder, TRect*);  // offset: 0x20
    void(*fTidyFrameProc)(TImageDecoder, TWWWImage, slim_int);  // offset: 0x28
};

struct TWWWImageClass_
{
public:
    struct
    {
    public:
        slim_int fNativePixelMapType;  // offset: 0x0
    } fPixelMapTypeTo[31];  // offset: 0x0
    slim_int fAnimationImageMaxLoops;  // offset: 0x7c
    TWWWPixelMapClassPool* fPixelMapClassPool;  // offset: 0x80
};

struct TWWWPixelMapClassGlobal_
{
public:
    WWWPixelMap_DetermineResizeAlgorithmProc fDetermineResizeAlgorithmProc;  // offset: 0x0
};

struct TWWWPixelMapClass_
{
public:
    slim_int fPixelMapType;  // offset: 0x0
    slim_int fBytesPerPixel;  // offset: 0x4
    slim_bool(*fAllocPixelsProc)(TWWWPixelMap*);  // offset: 0x8
    void(*fFreePixelsProc)(TWWWPixelMap*);  // offset: 0x10
    void(*fFillRectTranspProc)(TWWWPixelMap*, TRect*);  // offset: 0x18
    void(*fFillRectProc)(TWWWPixelMap*, TRect*, TColor);  // offset: 0x20
    void(*fCopyAllToSameTypeProc)(TWWWPixelMap*, TWWWPixelMap*);  // offset: 0x28
    void(*fCopyPartialToSameTypeProc)(TWWWPixelMap*, slim_int, slim_int, TWWWPixelMap*);  // offset: 0x30
    slim_bool(*fResizeProc)(TWWWPixelMap*, slim_int, slim_int, TRect*, TWWWPixelMap*);  // offset: 0x38
    void(*fBitBltToSameTypeProc)(TWWWPixelMap*, slim_int, slim_int, TWWWPixelMap*, TRect*);  // offset: 0x40
    slim_bool(*fOptimizeProc)(TWWWPixelMap*, slim_int);  // offset: 0x48
    void(*fStretchBltToSameTypeProc)(TWWWPixelMap*, TWWWPixelMap*, TRect*, TRect*);  // offset: 0x50
    void(*fCopyAreaProc)(TWWWPixelMap*, TRect*, slim_int, slim_int);  // offset: 0x58
};

struct TWWWPixelMap_
{
public:
    TWWWPixelMapClassPool* fPixelMapClassPool;  // offset: 0x0
    TWWWPixelMapClass* fPixelMapClass;  // offset: 0x8
    slim_int fPixelMapType;  // offset: 0x10
    slim_int fPaletteType;  // offset: 0x14
    slim_int fPixelMapFlag;  // offset: 0x18
    slim_int fWidth;  // offset: 0x1c
    slim_int fHeight;  // offset: 0x20
    slim_int fRowBytes;  // offset: 0x24
    slim_int fMaskRowBytes;  // offset: 0x28
    slim_int fValidLines;  // offset: 0x2c
    slim_int fDirtyLineStart;  // offset: 0x30
    slim_int fDirtyLines;  // offset: 0x34
    slim_int fDelayTime;  // offset: 0x38
    union
    {
    public:
        struct
        {
        public:
            slim_vhandle fPixel;  // offset: 0x0
            slim_vhandle fMask;  // offset: 0x8
            slim_vhandle fPalette;  // offset: 0x10
        } Handle;  // offset: 0x0
        struct
        {
        public:
            void* fPixel;  // offset: 0x0
            void* fMask;  // offset: 0x8
            void* fPalette;  // offset: 0x10
        } Static;  // offset: 0x0
        struct
        {
        public:
            slim_opaque fUserData;  // offset: 0x0
            slim_wwwpixmap_externalized_lockunlock_pixel_proc fLockUnlockPixelProc;  // offset: 0x8
        } Externalized;  // offset: 0x0
    } u;  // offset: 0x40
};

struct iTWWWImage_
{
public:
    TWWWImageClass* fClass;  // offset: 0x0
    slim_int fFlag;  // offset: 0x8
    slim_int fFrames;  // offset: 0xc
    slim_int fLoops;  // offset: 0x10
    slim_int fWidth;  // offset: 0x14
    slim_int fHeight;  // offset: 0x18
    slim_int fCurFrame;  // offset: 0x1c
    slim_int fNextFrameExpire;  // offset: 0x20
    slim_int fCurLoop;  // offset: 0x24
    TWWWPixelMap fPixelMap0;  // offset: 0x28
    slim_vhandle fPixelMapArray;  // offset: 0x80
};

struct TWWWPixelMapClassPool_
{
public:
    TWWWPixelMapClassGlobal fPixelMapClassGlobal;  // offset: 0x0
    TWWWPixelMapClass fPixelMapClassARGB32;  // offset: 0x8
    TWWWPixelMapClass fPixelMapClassRGB32;  // offset: 0x68
    TWWWPixelMapClass fPixelMapClassRGB32MASK;  // offset: 0xc8
    TWWWPixelMapClass fPixelMapClassRGB16MASK;  // offset: 0x128
    TWWWPixelMapClass fPixelMapClassRGB16MASK_RE;  // offset: 0x188
    TWWWPixelMapClass fPixelMapClassARGB16;  // offset: 0x1e8
    TWWWPixelMapClass fPixelMapClassRGB16;  // offset: 0x248
    TWWWPixelMapClass fPixelMapClassRGB16_RE;  // offset: 0x2a8
    TWWWPixelMapClass fPixelMapClassRGAB16;  // offset: 0x308
    TWWWPixelMapClass fPixelMapClassRGB12MASK;  // offset: 0x368
    TWWWPixelMapClass fPixelMapClassRGB12;  // offset: 0x3c8
    TWWWPixelMapClass fPixelMapClassRGB8MASK;  // offset: 0x428
    TWWWPixelMapClass fPixelMapClassRGB8;  // offset: 0x488
    TWWWPixelMapClass fPixelMapClassCLUTINDEX;  // offset: 0x4e8
    TWWWPixelMapClass fPixelMapClassINDEX8;  // offset: 0x548
    TWWWPixelMapClass fPixelMapClassSPECIAL32MASK;  // offset: 0x5a8
    TWWWPixelMapClass fPixelMapClassSPECIAL32;  // offset: 0x608
    TWWWPixelMapClass fPixelMapClassSPECIAL16MASK;  // offset: 0x668
    TWWWPixelMapClass fPixelMapClassSPECIAL16;  // offset: 0x6c8
    TWWWPixelMapClass fPixelMapClassSPECIAL8MASK;  // offset: 0x728
    TWWWPixelMapClass fPixelMapClassSPECIAL8;  // offset: 0x788
};
