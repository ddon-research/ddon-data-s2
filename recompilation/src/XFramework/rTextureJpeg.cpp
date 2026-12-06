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

__attribute__((weak)) rTextureJpeg* rTextureJpeg::createTextureJpeg(void* pJpegBuff, u32 buffSize, JOBHANDLE& jobHandle) {
    DDON_STUB("rTextureJpeg::createTextureJpeg")
    return nullptr;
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

__attribute__((weak)) bool rTextureJpeg::decodeJpeg() {
    DDON_STUB("rTextureJpeg::decodeJpeg")
    return {};
}

inline rTextureJpeg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rTextureJpeg::MyDTI rTextureJpeg::DTI("rTextureJpeg", &::rTexture::DTI, 280ul, 0u, 0u);

__attribute__((weak)) MtObject* rTextureJpeg::MyDTI::newInstance() const {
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

