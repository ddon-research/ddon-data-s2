// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rCloud.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "rTexture.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rCloud::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCloud::MyDTI rCloud::DTI("rCloud", &::cResource::DTI, 1344ul, 0u, 0u);

MtObject* rCloud::MyDTI::newInstance() const {
    return new (16u) rCloud;
}

void rCloud::usage() {
}

rCloud::~rCloud() {
    if (mpTexture == nullptr) {
        return;
    }
    mpTexture->release();
    mpTexture = nullptr;
}

bool rCloud::load(MtStream& in) {
    if (mpTexture) {
        mpTexture->release();
        mpTexture = nullptr;
    }
    MtDataReader r(in, 4096);
    s32 magic = r.readS32();
    u32 version = r.readU32();
    if (magic != 0x44554c43 || version != DATA_VERSION) {
        return false;
    }
    mRandomSeed = r.readS16();
    mBaseFps = r.readU8();
    mParticleNum = r.readU8();
    mParticleType = r.readU8();
    mAttribute = r.readU8();
    r.align(4);
    r.read(mGeneratePoint, sizeof(mGeneratePoint));
    r.read(mGenerateVelocity, sizeof(mGenerateVelocity));
    r.read(mGenerateSize, sizeof(mGenerateSize));
    r.read(mWaitTime, sizeof(mWaitTime));
    r.read(mTexcoord, sizeof(mTexcoord));
    r.read(mRot, sizeof(mRot));
    r.read(mRotOrder, sizeof(mRotOrder));
    r.read(mAspectRatio, sizeof(mAspectRatio));
    mPointFluctuation = r.readF32();
    mVelocityFluctuation = r.readF32();
    mSizeFluctuation = r.readF32();
    mWaitTimeFluctuation = r.readU16();
    mRotFluctuation = r.readV3();
    mAlphaIncreaseRate = r.readF32();
    mAlphaDecreaseRate = r.readF32();
    mSizeIncreaseRate = r.readF32();
    mPeriod = r.readU32();
    mTop = r.readF32();
    mBottom = r.readF32();
    mHighColorScale = r.readF32();
    mMediumColorScale = r.readF32();
    mDarkColorScale = r.readF32();
    r.read(&mTopAmbientColor, sizeof(mTopAmbientColor));
    r.read(&mBottomAmbientColor, sizeof(mBottomAmbientColor));
    MT_CHAR path[1024];
    r.readString(path, 1023);
    mpTexture = static_cast<rTexture*>(sResource::getInstance()->create(rTexture::DTI, path, sResource::MODE_BLOCKING));
    return true;
}

bool rCloud::save(MtStream& out) {
    MtDataWriter w(out, 4096, 4096);
    w.writeS32(0x44554c43);
    w.writeU32(2);
    w.writeS16(mRandomSeed);
    w.writeU8(mBaseFps);
    w.writeU8(mParticleNum);
    w.writeU8(mParticleType);
    w.writeU8(mAttribute);
    w.align(4);
    w.write(mGeneratePoint, sizeof(mGeneratePoint));
    w.write(mGenerateVelocity, sizeof(mGenerateVelocity));
    w.write(mGenerateSize, sizeof(mGenerateSize));
    w.write(mWaitTime, sizeof(mWaitTime));
    w.write(mTexcoord, sizeof(mTexcoord));
    w.write(mRot, sizeof(mRot));
    w.write(mRotOrder, sizeof(mRotOrder));
    w.write(mAspectRatio, sizeof(mAspectRatio));
    w.writeF32(mPointFluctuation);
    w.writeF32(mVelocityFluctuation);
    w.writeF32(mSizeFluctuation);
    w.writeU16(mWaitTimeFluctuation);
    w.writeV3(mRotFluctuation);
    w.writeF32(mAlphaIncreaseRate);
    w.writeF32(mAlphaDecreaseRate);
    w.writeF32(mSizeIncreaseRate);
    w.writeU32(mPeriod);
    w.writeF32(mTop);
    w.writeF32(mBottom);
    w.writeF32(mHighColorScale);
    w.writeF32(mMediumColorScale);
    w.writeF32(mDarkColorScale);
    w.write(&mTopAmbientColor, sizeof(mTopAmbientColor));
    w.write(&mBottomAmbientColor, sizeof(mBottomAmbientColor));
    w.writeString(mpTexture ? mpTexture->getPath() : "");
    return true;
}

const MtDTI& rCloud::getDTI() const {
    return rCloud::DTI;
}

MT_CTSTR rCloud::getExt() const {
    return "cld";
}

inline void rCloud::init() {
    // unproven
    mRandomSeed = -1;
    mBaseFps = 0;
    mParticleNum = 0;
    mParticleType = 0;
    mAttribute = 0;
    memset(mGeneratePoint, 0, sizeof(mGeneratePoint));
    memset(mGenerateVelocity, 0, sizeof(mGenerateVelocity));
    memset(mGenerateSize, 0, sizeof(mGenerateSize));
    memset(mWaitTime, 0, sizeof(mWaitTime));
    memset(mTexcoord, 0, sizeof(mTexcoord));
    memset(mRot, 0, sizeof(mRot));
    memset(mRotOrder, 0, sizeof(mRotOrder));
    for (u32 i = 0; i < mMaxParticleNum; i++) {
        mAspectRatio[i] = 1.0f;
    }
    mPointFluctuation = 0.0f;
    mVelocityFluctuation = 0.0f;
    mSizeFluctuation = 0.0f;
    mWaitTimeFluctuation = 0;
    mRotFluctuation = MtVector3::Zero;
    mAlphaIncreaseRate = 1.0f;
    mAlphaDecreaseRate = 1.0f;
    mSizeIncreaseRate = 1.0f;
    mpTexture = nullptr;
    mTop = 10000.0f;
    mBottom = -10000.0f;
    mTopAmbientColor = MtColor::White;
    mBottomAmbientColor = 0xff808080;
    mHighColorScale = 0.25f;
    mMediumColorScale = 0.125f;
    mDarkColorScale = 0.0625f;
    mPeriod = 7200;
}

inline void* rCloud::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rCloud::DTI.::MtDTI::getID());
}

inline rCloud::rCloud() {
    setAttribute(ATTR_NATIVE);
    init();
}

