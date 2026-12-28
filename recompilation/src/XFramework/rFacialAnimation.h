#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtFCurve.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class uFacial;

// Declarations
class rFacialAnimation;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class rFacialAnimation : public cResource
{
    friend class uFacial;
public:
    enum EYE_DEFAULT_TRACK
    {
        EYE_DEFAULT_TRACK_RY = 0,
        EYE_DEFAULT_TRACK_RX = 1,
        EYE_DEFAULT_TRACK_LY = 2,
        EYE_DEFAULT_TRACK_LX = 3,
        EYE_DEFAULT_TRACK_NUM = 4,
        EYE_DEFAULT_TRACK_NUM_SUB1 = 3,
    };
public:
    class MyDTI;
    struct Header;
    class TrackParam;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Header
    {
    public:
        u32 Magic;  // offset: 0x0
        u32 Version;  // offset: 0x4
        u32 TrackNum;  // offset: 0x8
        u32 FrameNum;  // offset: 0xc
        s32 EyeJointNoRight;  // offset: 0x10
        s32 EyeJointNoLeft;  // offset: 0x14
        bool FlgEnableExtendEye;  // offset: 0x18
        s32 ExtendEyeTrackNo[8];  // offset: 0x1c
    };
public:
    class TrackParam
    {
    public:
        TrackParam();
        ~TrackParam();
        bool load(MtDataReader& r);
        bool save(MtDataWriter& w);
        bool setFCurveDescKeyNum(u32 NewFCurveDescKeyNum);
        static void* operator new(size_t);
        static void* operator new[](size_t sz);
        static void* operator new(size_t, void*);
        static void* operator new[](size_t, void*);
        static void operator delete(void*);
        static void operator delete[](void* padr);
        void* memAlloc(size_t s);
        void memFree(void* padr);
        size_t memSize(void*);
        static MtAllocator* getAllocator();
    public:
        u32 FCurveDescKeyNum;  // offset: 0x0
        f32 FCurveDefaultValue;  // offset: 0x4
        MtFCurve::DescKey* pFCurveDescKey;  // offset: 0x8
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
    rFacialAnimation();
    virtual ~rFacialAnimation();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    f32 getValue(u32 TrackNo, f32 frame);
    f32 getValue(u32 TrackNo, f32 frame, s32 iKey);
    f32 getValue(u32 TrackNo, f32 frame, MtFCurve::DescKey* pKey, MtFCurve::DescKey* pKeyNext);
    s32 getEyeJointNoRight();
    s32 getEyeJointNoLeft();
    bool isEnableExtendEye();
    s32 getExtendEyeTrackNo(u32 TrackID);
    u32 getFrameNum();
    const TrackParam* getTrackParam() const;
    u32 getTrackNum() const;
    const MtFCurve::DescKey* getKey(u32 TrackNo, s32 TargetTrackKeyIndex);
    s32 getKeyIndex(u32 TrackNo, f32 frame, s32 StartKeyIndex);
    void* memAlloc(u32);
    void memFree(void*);
protected:
    Header mHeader;  // offset: 0x70
    TrackParam* mpTrackParam;  // offset: 0xb0
public:
    static MyDTI DTI;
    static const u32 DATA_VERSION;
    static const f32 LIMIT_HIGH_EX;
    static const f32 LIMIT_LOW_EX;
    static const f32 LIMIT_HIGH;
    static const f32 LIMIT_LOW;
    static const f32 LIMIT_HIGH_EYE;
    static const f32 LIMIT_LOW_EYE;
};

inline void* rFacialAnimation::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rFacialAnimation::rFacialAnimation() : mHeader() {
    this->::cResource::mAttr = 18;
    this->mpTrackParam = nullptr;
    this->mHeader.FrameNum = 100;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"

inline u32 rFacialAnimation::getTrackNum() const {
    return mHeader.TrackNum;
}

inline void* rFacialAnimation::TrackParam::memAlloc(size_t s) {
    // unproven
    return MtMemory::mpAllocatorType[12]->memAlloc(s, 16);
}

inline void rFacialAnimation::TrackParam::memFree(void* padr) {
    // unproven
    // workaround
    MtMemory::mpAllocatorType[12]->memFree(padr);
}

inline void rFacialAnimation::TrackParam::operator delete[](void* padr) {
    // unproven
    // workaround
    MtMemory::mpAllocatorType[12]->memFree(padr);
}

inline void* rFacialAnimation::TrackParam::operator new[](size_t sz) {
    // unproven
    return MtMemory::mpAllocatorType[12]->memAlloc(sz, 16);
}

inline void* rFacialAnimation::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rFacialAnimation::DTI)->memAlloc(sz, align, ::rFacialAnimation::DTI.::MtDTI::mID);
}

inline void rFacialAnimation::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rFacialAnimation::DTI)->memFree(p_addr);
}
