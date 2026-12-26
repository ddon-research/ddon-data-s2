// The host stand-in for the PS4 SDK's `<jpeg_enc.h>`: only what the units use
// (sRender's screenshot), spelled as SDK 2.500's header does, with the values
// it gives (C linkage). The calls have no definition: the host encodes no
// picture, and a program's link traps each by name.
#pragma once

#include <cstdint>

typedef enum SceJpegEncAttribute { SCE_JPEG_ENC_ATTRIBUTE_NONE = 0 } SceJpegEncAttribute;
typedef enum SceJpegEncEncodeMode { SCE_JPEG_ENC_ENCODE_MODE_NORMAL = 0 } SceJpegEncEncodeMode;
typedef enum SceJpegEncColorSpace { SCE_JPEG_ENC_COLOR_SPACE_YCC = 1 } SceJpegEncColorSpace;
typedef enum SceJpegEncSamplingType { SCE_JPEG_ENC_SAMPLING_TYPE_422 = 1 } SceJpegEncSamplingType;
typedef enum SceJpegEncPixelFormat { SCE_JPEG_ENC_PIXEL_FORMAT_B8G8R8A8 = 1 } SceJpegEncPixelFormat;

typedef void* SceJpegEncHandle;

typedef struct SceJpegEncCreateParam {
    uint32_t thisSize;
    uint32_t attribute;
} SceJpegEncCreateParam;

typedef struct SceJpegEncEncodeParam {
    const void* imageMemAddr;
    void* jpegMemAddr;
    uint32_t imageMemSize;
    uint32_t jpegMemSize;
    uint32_t imageWidth;
    uint32_t imageHeight;
    uint32_t imagePitch;
    uint16_t pixelFormat;
    uint16_t encodeMode;
    uint16_t colorSpace;
    uint8_t samplingType;
    uint8_t compressionRatio;
    int32_t restartInterval;
} SceJpegEncEncodeParam;

typedef struct SceJpegEncOutputInfo {
    uint32_t dataSize;
    uint32_t processedHeight;
} SceJpegEncOutputInfo;

extern "C" {
int32_t sceJpegEncQueryMemorySize(const SceJpegEncCreateParam* param);
int32_t sceJpegEncCreate(const SceJpegEncCreateParam* param, void* memoryAddress,
                         uint32_t memorySize, SceJpegEncHandle* handle);
int32_t sceJpegEncEncode(SceJpegEncHandle handle, const SceJpegEncEncodeParam* param,
                         SceJpegEncOutputInfo* outputInfo);
int32_t sceJpegEncDelete(SceJpegEncHandle handle);
}
