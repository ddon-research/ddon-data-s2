// Reconstructed from the game's DWARF debug information.
#include <new>
#include <jpeg_dec.h>
#include <libsysmodule.h>
#include <stdio.h>
#include <string.h>
#include "rTextureJpeg.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtStream.h"
#include "nDrawBuffer.h"
#include "nDrawTexture.h"
#include "rTexture.h"
#include "sMain.h"
#include "sRender.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rTextureJpeg::getDTI() const {
    return rTextureJpeg::DTI;
}

rTextureJpeg* rTextureJpeg::createTextureJpeg(void* pJpegBuff, u32 buffSize, JOBHANDLE& jobHandle) {
    if (pJpegBuff == nullptr || buffSize == 0) {
        return nullptr;
    }
    rTextureJpeg* pTextureJpeg = new (16u) rTextureJpeg(pJpegBuff, buffSize);
    if (pTextureJpeg != nullptr) {
        pTextureJpeg->setUsage(false);
        jobHandle = sMain::getInstance()->addDelayJob(pTextureJpeg, static_cast<MT_MFUNC32>(static_cast<void (rTextureJpeg::*)(u32)>(&rTextureJpeg::decodeJpeg)), 0);
    }
    return pTextureJpeg;
}

void rTextureJpeg::deleteTextureJpeg(rTextureJpeg* pTextureJpeg) {
    if (pTextureJpeg == nullptr) {
        return;
    }
    delete pTextureJpeg;
}

rTextureJpeg::~rTextureJpeg() {
    mpJpegBuffer = nullptr;
}

void rTextureJpeg::decodeJpeg(u32 meaningless) {
    if (decodeJpeg()) {
        mState = mState | 1u;
    } else {
        mIsJpegDecodedFailed = true;
    }
}

bool rTextureJpeg::decodeJpeg() {
    nDraw::Texture* pHandle = nullptr;
    setHandle(pHandle);
    int ret;
    ret = ::sceSysmoduleLoadModule(SCE_SYSMODULE_JPEG_DEC);
    if (ret < 0) {
        return false;
    }
    SceJpegDecParseParam parseParam;
    SceJpegDecImageInfo imageInfo;
    SceJpegDecCreateParam createParam;
    SceJpegDecHandle handle;
    SceJpegDecDecodeParam decodeParam;
    parseParam.jpegMemAddr = mpJpegBuffer;
    parseParam.jpegMemSize = mJpegBufferSize;
    parseParam.decodeMode = SCE_JPEG_DEC_DECODE_MODE_NORMAL;
    parseParam.downScale = 1;
    ret = ::sceJpegDecParseHeader(&parseParam, &imageInfo);
    if (ret < 0) {
        ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
        return false;
    }
    u32 outputWidth = imageInfo.outputImageWidth;
    u32 outputHeight = imageInfo.outputImageHeight;
    if (imageInfo.colorSpace == SCE_JPEG_DEC_COLOR_SPACE_UNKNOWN) {
        ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
        return false;
    }
    void* pCoefficientMemory = nullptr;
    u32 _CoefficientMemorySize = 0;
    void* pDecoderMemory = nullptr;
    u32 _DecoderMemorySize = 0;
    if (imageInfo.coefficientMemSize != 0) {
        _CoefficientMemorySize = imageInfo.coefficientMemSize;
        pCoefficientMemory = MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(_CoefficientMemorySize, 16);
        if (pCoefficientMemory == nullptr) {
            ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
            return false;
        }
    }
    createParam.thisSize = sizeof(createParam);
    createParam.attribute = imageInfo.suitableCscAttribute;
    createParam.maxImageWidth = imageInfo.outputImageWidth;
    ret = ::sceJpegDecQueryMemorySize(&createParam);
    if (ret < 0) {
        if (pCoefficientMemory != nullptr) {
            MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pCoefficientMemory);
        }
        ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
        return false;
    }
    _DecoderMemorySize = ret;
    pDecoderMemory = MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(_DecoderMemorySize, 16);
    if (pDecoderMemory == nullptr) {
        if (pCoefficientMemory != nullptr) {
            MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pCoefficientMemory);
        }
        ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
        return false;
    }
    ret = ::sceJpegDecCreate(&createParam, pDecoderMemory, _DecoderMemorySize, &handle);
    if (ret < 0) {
        ::printf("(PS4)Error: sceJpegDecCreate(), ret 0x%08x\n", ret);
        if (pCoefficientMemory != nullptr) {
            MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pCoefficientMemory);
        }
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pDecoderMemory);
        ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
        return false;
    }
    void* pWorkMemory = nullptr;
    u32 _WorkMemorySize = outputWidth * outputHeight * 4;
    pWorkMemory = MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(_WorkMemorySize, 16);
    if (pWorkMemory == nullptr) {
        if (pCoefficientMemory != nullptr) {
            MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pCoefficientMemory);
        }
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pDecoderMemory);
        ::sceJpegDecDelete(handle);
        ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
        return false;
    }
    memset(pWorkMemory, 0, _WorkMemorySize);
    decodeParam.jpegMemAddr = mpJpegBuffer;
    decodeParam.jpegMemSize = mJpegBufferSize;
    decodeParam.imageMemAddr = pWorkMemory;
    decodeParam.imageMemSize = _WorkMemorySize;
    decodeParam.decodeMode = parseParam.decodeMode;
    decodeParam.downScale = parseParam.downScale;
    decodeParam.pixelFormat = SCE_JPEG_DEC_PIXEL_FORMAT_B8G8R8A8;
    decodeParam.imagePitch = 0;
    decodeParam.alphaValue = 255;
    decodeParam.coefficientMemAddr = pCoefficientMemory;
    decodeParam.coefficientMemSize = _CoefficientMemorySize;
    ret = ::sceJpegDecDecode(handle, &decodeParam, nullptr);
    if (ret < 0) {
        if (pCoefficientMemory != nullptr) {
            MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pCoefficientMemory);
        }
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pDecoderMemory);
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pWorkMemory);
        ::sceJpegDecDelete(handle);
        ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
        return false;
    }
    ret = ::sceJpegDecDelete(handle);
    if (ret < 0) {
        if (pCoefficientMemory != nullptr) {
            MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pCoefficientMemory);
        }
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pDecoderMemory);
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pWorkMemory);
        ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
        return false;
    }
    if (pCoefficientMemory != nullptr) {
        MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pCoefficientMemory);
    }
    MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pDecoderMemory);
    bool isFailed = false;
    MtMemoryStream inStream(pWorkMemory, _WorkMemorySize, MtMemoryStream::MODE_READ);
    MtDataReader in(inStream, 4096);
    nDraw::Texture* pTex;
    if (sRender::getInstance()->isSRGBEnable()) {
        pTex = new (16u) nDraw::Texture(outputWidth, outputHeight, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM_SRGB, nDraw::USAGE_DEFAULT, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    } else {
        pTex = new (16u) nDraw::Texture(outputWidth, outputHeight, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_DEFAULT, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    MtSize sz;
    if (sRender::getInstance()->isSRGBEnable()) {
        sz = nDraw::Texture::calcBufferSize(outputWidth, outputHeight, 0, nDraw::FORMAT_B8G8R8A8_UNORM_SRGB);
    } else {
        sz = nDraw::Texture::calcBufferSize(outputWidth, outputHeight, 0, nDraw::FORMAT_B8G8R8A8_UNORM);
    }
    nDraw::MAPPED_TEXTURE lr = pTex->map(0, nDraw::MAP_WRITE_DISCARD, nullptr);
    u8* pDst = static_cast<u8*>(lr.pdata);
    for (u32 y = 0; y < static_cast<u32>(sz.h); y++) {
        if (in.read(pDst, sz.w) != static_cast<u32>(sz.w)) {
            isFailed = true;
            break;
        }
        pDst += lr.pitch;
    }
    pTex->unmap(0);
    inStream.close();
    MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(pWorkMemory);
    if (isFailed) {
        if (pTex != nullptr) {
            pTex->release();
        }
        ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
        return false;
    }
    mOrgWidth = outputWidth;
    mOrgHeight = outputHeight;
    mOrgDepth = 1;
    mOrgInvWidth = 1.0f / mOrgWidth;
    mOrgInvHeight = 1.0f / mOrgHeight;
    mDetailBias = 0;
    ::sceSysmoduleUnloadModule(SCE_SYSMODULE_JPEG_DEC);
    pHandle = pTex;
    setHandle(pHandle);
    return pHandle != nullptr;
}

inline rTextureJpeg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rTextureJpeg::MyDTI rTextureJpeg::DTI("rTextureJpeg", &::rTexture::DTI, 280ul, 0u, 0u);

MtObject* rTextureJpeg::MyDTI::newInstance() const {
    void* t1 = MtMemoryAllocator::getAllocator(rTextureJpeg::DTI)->memAlloc(sizeof(rTextureJpeg), 16u, rTextureJpeg::DTI.getID());
    // workaround
    new (t1) rTexture();
    rTextureJpeg* t2 = new (t1) rTextureJpeg(*static_cast<rTextureJpeg*>(t1));
    t2->mpJpegBuffer = nullptr;
    t2->mJpegBufferSize = 0;
    t2->mIsJpegDecodedFailed = false;
    t2->mAttr = 16;
    return t2;
}

inline void* rTextureJpeg::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(rTextureJpeg::DTI)->memAlloc(sz, align, rTextureJpeg::DTI.getID());
}

inline rTextureJpeg::rTextureJpeg(void* pJpegBuff, u32 buffSize) {
    mpJpegBuffer = pJpegBuff;
    mJpegBufferSize = buffSize;
    mIsJpegDecodedFailed = false;
    setAttribute(ATTR_NATIVE);
}

