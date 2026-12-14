#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cResPath.h"
#include "rCaughtInfoParam.h"
#include "../../XFramework/rCollision.h"
#include "../../XFramework/rDeformWeightMap.h"
#include "rEffectProvider.h"
#include "rJointInfo.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rMotionList.h"
#include "rObjCollision.h"
#include "../../XFramework/rRigidBody.h"
#include "rSoundMotionSe.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSwingModel.h"
#include "rTable.h"
#include "../../XFramework/rZone.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtStream;
class MtString;
class MtVector3;
class rCaughtInfoParam;
class rCollision;
class rDeformWeightMap;
class rEffectProvider;
class rJointInfo;
class rModel;
class rMotionList;
class rObjCollision;
class rRigidBody;
class rSoundMotionSe;
class rSoundRequest;
class rSwingModel;
class rZone;

// Declarations
class cOmParam;
class rOmParam;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cOmParam : public MtObject
{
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
    MT_CTSTR getModelPath();
    void setModelPath(const MtString& path);
    cOmParam();
    virtual ~cOmParam();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u32 getOmUnitID() const;
    u32 getOmFlag() const;
    bool isOmFlag(u32 flag) const;
    bool isOmStatus(u32 flag) const;
    bool isReqSeFlag(u32 flag) const;
    bool chkVersion() const;
    bool chkVersion(u32 targetVersion) const;
public:
    s32 mOmID;  // offset: 0x8
    u32 mUnitDTIID;  // offset: 0xc
    u32 mUseComponent;  // offset: 0x10
    u32 mOmSetType;  // offset: 0x14
    u32 mDetailBehavior;  // offset: 0x18
    u32 mReqSeFlag;  // offset: 0x1c
    MtString mOmComment;  // offset: 0x20
    u32 mColliOffFrame;  // offset: 0x28
    s32 mJointNum;  // offset: 0x2c
    s32 mTargetJntNo;  // offset: 0x30
    u32 padding0;  // offset: 0x34
    MtVector3 mTargetOfs;  // offset: 0x40
    u32 mMapIcon;  // offset: 0x50
    f32 mKillLength;  // offset: 0x54
    u32 mVersion;  // offset: 0x58
    bool mbUseNightColor;  // offset: 0x5c
    MtVector3 mNightColor;  // offset: 0x60
    f32 mRigidTime;  // offset: 0x70
    f32 mRigidForce;  // offset: 0x74
    f32 mRigidOfsY;  // offset: 0x78
    f32 mRigidVelocity;  // offset: 0x7c
    f32 mThrowVelocity;  // offset: 0x80
    f32 mThrowVectorY;  // offset: 0x84
    f32 mRigidWorldOfsY;  // offset: 0x88
    f32 mRigid1Frame;  // offset: 0x8c
    u32 mBlinkType;  // offset: 0x90
    u32 mArcTagID;  // offset: 0x94
    f32 mOffSeLength;  // offset: 0x98
    u32 padding1;  // offset: 0x9c
    MtVector3 mKeyOfs;  // offset: 0xa0
    bool mbAtk;  // offset: 0xb0
    u32 mShotGroup;  // offset: 0xb4
    s32 mWepType;  // offset: 0xb8
    bool mbNav;  // offset: 0xbc
    MtVector3 mNavOBBPos;  // offset: 0xc0
    MtVector3 mNavOBBExtent;  // offset: 0xd0
    cResPath<rModel> mrModel;  // offset: 0xe0
    cResPath<rObjCollision> mrObjCollision;  // offset: 0xe8
    cResPath<rMotionList> mrMotionList;  // offset: 0xf0
    cResPath<rSoundMotionSe> mrSoundMotionSe;  // offset: 0xf8
    cResPath<rSoundRequest> mrSoundRequest;  // offset: 0x100
    cResPath<rEffectProvider> mrEffectProvider;  // offset: 0x108
    cResPath<rSwingModel> mrSwingModel;  // offset: 0x110
    cResPath<rDeformWeightMap> mrSoftBody;  // offset: 0x118
    cResPath<rRigidBody> mrRigidBody;  // offset: 0x120
    cResPath<rModel> mrBrModel;  // offset: 0x128
    cResPath<rRigidBody> mrBrRigidBody;  // offset: 0x130
    cResPath<rDeformWeightMap> mrBrSoftBody;  // offset: 0x138
    cResPath<rCollision> mrCollision[2][2];  // offset: 0x140
    cResPath<rCaughtInfoParam> mrCaught;  // offset: 0x160
    cResPath<rZone> mrZone;  // offset: 0x168
    cResPath<rZone> mrOmZone;  // offset: 0x170
    cResPath<rJointInfo> mrJointInfo;  // offset: 0x178
    s32 mFxIndex[4];  // offset: 0x180
    s32 mSeIndex[4];  // offset: 0x190
    static MyDTI DTI;
    static const u32 DATA_VERSION = 56;
    static const u32 FxSndNum = 4;
};

class rOmParam : public rTable
{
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
    rOmParam();
    virtual const MtDTI& getDataDTI();  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u16 getDataVersion();  // vtable slot 18
    virtual bool load(MtStream& in);  // vtable slot 11
    bool loadData(MtDataReader& in);
    virtual bool save(MtStream& out);  // vtable slot 12
    bool saveData(MtDataWriter& out);
    bool loadData(MtDataReader& in, cOmParam* pData);
    bool saveData(MtDataWriter& out, cOmParam* pData);
    cOmParam* getData(u32 Idx);
    void setData(MtObject*, u32);
public:
    static MyDTI DTI;
};

inline void* cOmParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOmParam::~cOmParam() {
}

inline void* rOmParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

#include "../../MT/MtAllocator.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"
#include "uOmModel.h"

inline MtAllocator* cOmParam::getAllocator() {
    return MtMemoryAllocator::getAllocator(cOmParam::DTI);
}

inline void* cOmParam::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cOmParam::DTI)->memAlloc(sz, align, cOmParam::DTI.getID());
}

inline void cOmParam::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(cOmParam::DTI)->memFree(p_addr);
}

inline cOmParam::cOmParam()
    : mOmID(-1)
    , mUseComponent(0)
    , mOmSetType(0)
    , mDetailBehavior(0)
    , mReqSeFlag(0)
    , mColliOffFrame(0)
    , mJointNum(-1)
    , mTargetJntNo(-1)
    , padding0(0)
    , mTargetOfs(0.0f, 120.0f, 0.0f)
    , mMapIcon(0)
    , mKillLength(100.0f)
    , mbUseNightColor(false)
    , mNightColor(1.0f, 1.0f, 1.0f)
    , mRigidTime(0.0f)
    , mRigidForce(0.0f)
    , mRigidOfsY(50.0f)
    , mRigidVelocity(400.0f)
    , mRigidWorldOfsY(50.0f)
    , mRigid1Frame(0.0f)
    , mOffSeLength(10.0f)
    , padding1(0)
    , mKeyOfs(MtVector3::Zero)
    , mbNav(false)
    , mNavOBBPos(MtVector3::Zero)
    , mNavOBBExtent(50.0f, 50.0f, 50.0f)
{
    mbAtk = false;
    mShotGroup = 0;
    mWepType = 0;
    mThrowVelocity = 1000.0f;
    mThrowVectorY = 1.0f;
    mArcTagID = 0;
    mUnitDTIID = uOmModel::DTI.getID();
    mUseComponent = 0;
    mDetailBehavior = 0;
    mBlinkType = 0;
    mVersion = 0;
    for (u32 i = 0; i < FxSndNum; i++) {
        mFxIndex[i] = -1;
        mSeIndex[i] = -1;
    }
}

inline cOmParam* rOmParam::getData(u32 Idx) {
    return (Idx < mArray.length()) ? static_cast<cOmParam*>(mArray[Idx]) : nullptr;
}

inline bool rOmParam::saveData(MtDataWriter& out) {
    out.writeU32(mMagic);
    out.writeU16(cOmParam::DATA_VERSION);
    out.writeU16(0);
    out.writeU32(mArray.length());
    for (u32 i = 0; i < mArray.length(); i++) {
        cOmParam* pData = getData(i);
        if (pData != nullptr) {
            saveData(out, pData);
        }
    }
    return true;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/cResource.h"

inline void* rOmParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rOmParam::DTI)->memAlloc(sz, align, ::rOmParam::DTI.::MtDTI::getID());
}

inline void rOmParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rOmParam::DTI)->memFree(p_addr);
}

inline rOmParam::rOmParam() {
    this->::cResource::setAttribute(16u);
}
