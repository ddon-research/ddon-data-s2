#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtStream;
class MtVector3;
class rTexture;

// Declarations
class rCloud;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s16 = short;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class rCloud : public cResource
{
public:
    enum Attribute
    {
        RANDOM_HFLIP = 1,
        RANDOM_VFLIP = 2,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    rCloud();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    rTexture* getTexture() const;
    u8 getParticleNum() const;
    u8 getParticleType() const;
    u8 getAttribute() const;
    u8 getBaseFps() const;
    s16 getRandomSeed() const;
    MtVector3 getGeneratePoint(u32 index) const;
    MtVector3 getGenerateVelocity(u32 index) const;
    f32 getGenerateSize(u32 index) const;
    u16 getWaitTime(u32 index) const;
    const u16* getTexcoord(u32 index) const;
    MtVector3 getRot(u32 index) const;
    u32 getRotOrder(u32 index) const;
    f32 getAspectRatio(u32 index) const;
    f32 getPointFluctuation() const;
    f32 getVelocityFluctuation() const;
    f32 getSizeFluctuation() const;
    u16 getWaitTimeFluctuation() const;
    MtVector3 getRotFluctuation() const;
    f32 getAlphaIncreaseRate() const;
    f32 getAlphaDecreaseRate() const;
    f32 getSizeIncreaseRate() const;
    f32 getTop() const;
    f32 getBottom() const;
    MtColor getTopAmbientColor() const;
    MtColor getBottomAmbientColor() const;
    u32 getPeriod() const;
    f32 getHighColorScale() const;
    f32 getMediumColorScale() const;
    f32 getDarkColorScale() const;
protected:
    virtual ~rCloud();
private:
    void init();
protected:
    s16 mRandomSeed;  // offset: 0x70
    u8 mBaseFps;  // offset: 0x72
    u8 mParticleNum;  // offset: 0x73
    u8 mParticleType;  // offset: 0x74
    u8 mAttribute;  // offset: 0x75
    MtVector3 mGeneratePoint[16];  // offset: 0x80
    MtVector3 mGenerateVelocity[16];  // offset: 0x180
    f32 mGenerateSize[16];  // offset: 0x280
    u16 mWaitTime[16];  // offset: 0x2c0
    u16 mTexcoord[64];  // offset: 0x2e0
    MtVector3 mRot[16];  // offset: 0x360
    u32 mRotOrder[16];  // offset: 0x460
    f32 mAspectRatio[16];  // offset: 0x4a0
    f32 mPointFluctuation;  // offset: 0x4e0
    f32 mVelocityFluctuation;  // offset: 0x4e4
    f32 mSizeFluctuation;  // offset: 0x4e8
    u16 mWaitTimeFluctuation;  // offset: 0x4ec
    MtVector3 mRotFluctuation;  // offset: 0x4f0
    f32 mAlphaIncreaseRate;  // offset: 0x500
    f32 mAlphaDecreaseRate;  // offset: 0x504
    f32 mSizeIncreaseRate;  // offset: 0x508
    u32 mPeriod;  // offset: 0x50c
    f32 mTop;  // offset: 0x510
    f32 mBottom;  // offset: 0x514
    f32 mHighColorScale;  // offset: 0x518
    f32 mMediumColorScale;  // offset: 0x51c
    f32 mDarkColorScale;  // offset: 0x520
    MtColor mTopAmbientColor;  // offset: 0x524
    MtColor mBottomAmbientColor;  // offset: 0x528
    rTexture* mpTexture;  // offset: 0x530
public:
    static MyDTI DTI;
protected:
    static const u32 DATA_VERSION = 2;
    static const u32 mMaxParticleNum = 16;
};

inline void* rCloud::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rCloud::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rCloud::DTI);
}

inline f32 rCloud::getAspectRatio(u32 index) const {
    return mAspectRatio[index];
}

inline u8 rCloud::getAttribute() const {
    return mAttribute;
}

inline MtVector3 rCloud::getGeneratePoint(u32 index) const {
    return mGeneratePoint[index];
}

inline f32 rCloud::getGenerateSize(u32 index) const {
    return mGenerateSize[index];
}

inline MtVector3 rCloud::getGenerateVelocity(u32 index) const {
    return mGenerateVelocity[index];
}

inline u8 rCloud::getParticleNum() const {
    return mParticleNum;
}

inline f32 rCloud::getPointFluctuation() const {
    return mPointFluctuation;
}

inline s16 rCloud::getRandomSeed() const {
    return mRandomSeed;
}

inline f32 rCloud::getSizeFluctuation() const {
    return mSizeFluctuation;
}

inline const u16* rCloud::getTexcoord(u32 index) const {
    return &mTexcoord[index * 4];
}

inline f32 rCloud::getVelocityFluctuation() const {
    return mVelocityFluctuation;
}

inline u16 rCloud::getWaitTime(u32 index) const {
    return mWaitTime[index];
}

inline u16 rCloud::getWaitTimeFluctuation() const {
    return mWaitTimeFluctuation;
}

inline void rCloud::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCloud::DTI)->memFree(p_addr);
}
