// The host stand-in for the PS4 SDK's `<jpeg_dec.h>`: only what the units use
// (rTextureJpeg's load), spelled as SDK 2.500's header does, with the values
// it gives (C linkage). The calls have no definition: the host decodes no
// picture, and a program's link traps each by name.
#pragma once

#include <cstdint>

typedef enum SceJpegDecDecodeMode { SCE_JPEG_DEC_DECODE_MODE_NORMAL = 0 } SceJpegDecDecodeMode;
typedef enum SceJpegDecColorSpace { SCE_JPEG_DEC_COLOR_SPACE_UNKNOWN = 0 } SceJpegDecColorSpace;
typedef enum SceJpegDecPixelFormat { SCE_JPEG_DEC_PIXEL_FORMAT_B8G8R8A8 = 1 } SceJpegDecPixelFormat;

typedef void* SceJpegDecHandle;

typedef struct SceJpegDecCreateParam {
    uint32_t thisSize;
    uint32_t attribute;
    uint32_t maxImageWidth;
} SceJpegDecCreateParam;

typedef struct SceJpegDecDecodeParam {
    const void* jpegMemAddr;
    void* imageMemAddr;
    void* coefficientMemAddr;
    uint32_t jpegMemSize;
    uint32_t imageMemSize;
    uint32_t coefficientMemSize;
    uint16_t decodeMode;
    uint16_t downScale;
    uint16_t pixelFormat;
    uint16_t alphaValue;
    uint32_t imagePitch;
} SceJpegDecDecodeParam;

typedef struct SceJpegDecParseParam {
    const void* jpegMemAddr;
    uint32_t jpegMemSize;
    uint16_t decodeMode;
    uint16_t downScale;
} SceJpegDecParseParam;

typedef struct SceJpegDecImageInfo {
    uint32_t imageWidth;
    uint32_t imageHeight;
    uint16_t colorSpace;
    uint16_t componentNumber;
    uint8_t componentId[4];
    uint8_t samplingFactor[4];
    uint32_t coefficientMemSize;
    uint32_t suitableCscAttribute;
    uint32_t outputImageWidth;
    uint32_t outputImageHeight;
} SceJpegDecImageInfo;

extern "C" {
int32_t sceJpegDecQueryMemorySize(const SceJpegDecCreateParam* param);
int32_t sceJpegDecCreate(const SceJpegDecCreateParam* param, void* memoryAddress,
                         uint32_t memorySize, SceJpegDecHandle* handle);
int32_t sceJpegDecDecode(SceJpegDecHandle handle, const SceJpegDecDecodeParam* param,
                         SceJpegDecImageInfo* imageInfo);
int32_t sceJpegDecDelete(SceJpegDecHandle handle);
int32_t sceJpegDecParseHeader(const SceJpegDecParseParam* param, SceJpegDecImageInfo* imageInfo);
}
