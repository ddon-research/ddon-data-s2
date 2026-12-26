#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../slim/slim/codec/bmp.h"
#include "../../../../slim/slim/codec/codec.h"
#include "../../../../slim/slim/codec/gif.h"
#include "../../../../slim/slim/basis/guibase.h"
#include "../../../../slim/slim/codec/ijgjpeg.h"
#include "../../../../slim/slim/codec/libpng.h"

// Forward declarations
struct TBMPDecoderClass_;
struct TGIFDecoderClass_;
struct TIJGJPEGDecoderClass_;
struct TLIBPNGDecoderClass_;
struct TRect_;
struct TWWWImageClass_;
struct TWWWPixelMapClassPool_;
struct iTFixedString_;
struct iTImageDecoder_;
struct iTString_;
struct iTWWWImage_;

// Declarations
struct TItemboxCompoAuxData_;

// Type aliases from DWARF
using TBMPDecoderClass = TBMPDecoderClass_;
using slim_word = unsigned int;
using TColor = slim_word;
using TFixedString = iTFixedString_* *;
using TGIFDecoderClass = TGIFDecoderClass_;
using TIJGJPEGDecoderClass = TIJGJPEGDecoderClass_;
using TImageDecoder = iTImageDecoder_* *;
using TLIBPNGDecoderClass = TLIBPNGDecoderClass_;
using TRect = TRect_;
using TString = iTString_* *;
using TURLString = TFixedString;
using TWWWImage = iTWWWImage_* *;
using TWWWImageClass = TWWWImageClass_;
using TWWWPixelMapClassPool = TWWWPixelMapClassPool_;
using slim_bool = unsigned int;
using slim_int = int;

struct TItemboxCompoAuxData_
{
public:
    slim_int fStateFlag;  // offset: 0x0
    slim_bool fMouseDownFlag;  // offset: 0x4
    slim_bool fFocusType;  // offset: 0x8
    TRect fImageRect;  // offset: 0xc
    TRect fFocusRect;  // offset: 0x1c
    TColor fBackGroundColor;  // offset: 0x2c
    TColor fTextColor;  // offset: 0x30
    TColor fFocusGroundColor;  // offset: 0x34
    TColor fFocusTextColor;  // offset: 0x38
    TColor fBorderColor;  // offset: 0x3c
    TColor fFocusHitColor;  // offset: 0x40
    slim_int fMarqueeMaxOffset;  // offset: 0x44
    slim_int fMarqueeOffset;  // offset: 0x48
    slim_int fIndex;  // offset: 0x4c
    TString fTitle;  // offset: 0x50
    TString fDefaultTitle;  // offset: 0x58
    TString fDescription;  // offset: 0x60
    TString fDefaultDescription;  // offset: 0x68
    slim_bool fIsViewTitle;  // offset: 0x70
    TURLString fLink;  // offset: 0x78
    TURLString fDefaultLink;  // offset: 0x80
    TWWWImage fImage;  // offset: 0x88
    TImageDecoder fImageDecoder;  // offset: 0x90
    TWWWImageClass fWWWImageClass;  // offset: 0x98
    TWWWPixelMapClassPool fWWWPixelMapClassPool;  // offset: 0x120
    TGIFDecoderClass fGIFDecoderClass;  // offset: 0x908
    TIJGJPEGDecoderClass fIJGJPEGDecoderClass;  // offset: 0x1940
    TLIBPNGDecoderClass fLIBPNGDecoderClass;  // offset: 0x1980
    TBMPDecoderClass fBMPDecoderClass;  // offset: 0x19b0
    slim_bool fIsPrevFocused;  // offset: 0x19e0
};
