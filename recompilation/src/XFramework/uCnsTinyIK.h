#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "sCollision.h"
#include "uConstraint.h"
#include "uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cDraw;
class cResource;
class rCnsTinyIK;
class uModel;

// Declarations
class uCnsTinyIK;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uCnsTinyIK : public uConstraint
{
public:
    enum BlendMode
    {
        BLEND_JNT_ROT = 0,
        BLEND_EFF_POS = 1,
    };
    enum JntRotMode
    {
        JNTROT_UPVECTOR = 0,
        JNTROT_CHILD = 1,
    };
    enum EffRotMode
    {
        EFFROT_ORIGINAL = 0,
        EFFROT_CHILD = 1,
        EFFROT_PARAM = 2,
    };
    enum FitMode
    {
        FITMODE_UPVECTOR = 0,
        FITMODE_CHILD = 1,
        FITMODE_ORIGINAL = 2,
    };
    enum FitBlendMode
    {
        FITBLEND_GROUND_DIST = 0,
        FITBLEND_PARAM = 1,
    };
    enum Ground
    {
        GROUND_FAR = 0,
        GROUND_NEAR = 1,
        GROUND_TOUCH = 2,
    };
    enum Attribute
    {
        ATTR_ENABLE_EFF_POS = 1,
        ATTR_UPDATE_BONE_LENGTH = 2,
        ATTR_REVERSE_FIRST_JNT = 4,
        ATTR_REVERSE_SECOND_JNT = 8,
        ATTR_FIX_ROT_SECOND_JNT = 16,
        ATTR_GROUND_CHECK = 256,
        ATTR_GROUND_FIT = 512,
    };
    enum EffState
    {
        EFFSTATE_NONE = 0,
        EFFSTATE_PUSH = 1,
        EFFSTATE_PULL = 2,
    };
    enum CollisionMode
    {
        COL_DEFAULT = 0,
        COL_GROUNDLEVEL = 1,
        COL_CASH_LAST = 2,
        COL_CASH_RANGE = 3,
    };
public:
    class MyDTI;
public:
    using IK_APP_CALC_FUNC = void(MtObject::*)(uCnsTinyIK*);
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
    uCnsTinyIK();
    virtual ~uCnsTinyIK();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void setResource(cResource* pRes);  // vtable slot 32
    virtual cResource* getResource();  // vtable slot 33
    virtual void update();  // vtable slot 30
    virtual void remove();  // vtable slot 31
    void setIKLite(uModel* mpModel, rCnsTinyIK* pRes);
    void setCallBack(MtObject*, IK_APP_CALC_FUNC);
    void setIKLiteResource(rCnsTinyIK* pRes);
    rCnsTinyIK* getIKLiteResource();
    sCollision::PreTraverseInfo* getPreTraverseInfo();
    u32 getAttr() const;
    void setAttr(u32 flags);
    const MtVector3& getEffPos() const;
    void setEffPos(const MtVector3&);
    u32 getIKDir();
    void setIKDir(u32 dir);
    u32 getIKUp() const;
    void setIKUp(u32 up);
    u32 getFitDir() const;
    void setFitDir(u32 dir);
    u32 getFitUp() const;
    void setFitUp(u32 up);
    u32 getBlendMode() const;
    void setBlendMode(u32 mode);
    u8 getJointNo(u32 idx) const;
    void setJointNo(u8 no, u32 idx);
    u32 getJointNumMax() const;
    void setJointNumMax(u32 n);
    u32 getJntRotMode() const;
    void setJntRotMode(u32 mode);
    u32 getEffRotMode() const;
    void setEffRotMode(u32 mode);
    u32 getFitBlendMode() const;
    void setFitBlendMode(u32 mode);
    u32 getFitMode() const;
    void setFitMode(u32 mode);
    sCollision::Param* getScrollCollisionParam();
    f32 getGroundLevel() const;
    void setGroundLevel(f32);
    u32 getGroundState() const;
    f32 getGroundDistance() const;
    const MtVector3& getGroundNormal() const;
    f32 getFitBlendRate() const;
    void setFitBlendRate(f32);
    virtual void adjust(uModel::Joint* pjnt, uModel* pmod);  // vtable slot 29
protected:
    void calculate2BoneIK();
    void calculate3BoneIK();
    s32 checkGround(MtVector3& Pos);
    void updateCash();
    f32 getScale();
    u32 getNormalAxis(u32 dir, u32 up);
    void ikCommonCalcJointWmat(const u32 lastIdx, uModel::Joint* * pJnt, const MtVector3& ikNormalVec);
    void ikCommonCalcJointBlend(const u32 lastIdx, uModel::Joint* * pJnt);
    bool isEnableCashRangeProp();
    bool isEnableGroundLevelProp();
public:
    u32 mAttr : 12;  // offset: 0x90
    u32 mIKDir : 3;  // offset: 0x90
    u32 mIKUp : 3;  // offset: 0x94
    u32 mFitDir : 3;  // offset: 0x94
    u32 mFitUp : 3;  // offset: 0x94
    u32 mBlendMode : 1;  // offset: 0x94
    u32 mJntRotMode : 1;  // offset: 0x94
    u32 mEffRotMode : 2;  // offset: 0x94
    u32 mFitMode : 2;  // offset: 0x94
    u32 mFitBlendMode : 2;  // offset: 0x94
    u8 mJointNo[4];  // offset: 0x97
    f32 m3BonePullResist;  // offset: 0x9c
    f32 m3BonePushResist;  // offset: 0xa0
    u32 mCollisionMode;  // offset: 0xa4
    f32 mGroundOffset;  // offset: 0xa8
    f32 mGroundBlendDist;  // offset: 0xac
    f32 mCheckGroundLengthUpper;  // offset: 0xb0
    f32 mCheckGroundLengthLower;  // offset: 0xb4
    sCollision::Param mCollisionParam;  // offset: 0xc0
    u32 mCashTargetJntNo;  // offset: 0x1e0
    f32 mCashRange;  // offset: 0x1e4
protected:
    MtVector3 mEffPos;  // offset: 0x1f0
    MtVector3 mJointPos[4];  // offset: 0x200
    MtVector3 mGroundNormal;  // offset: 0x240
    sCollision::PreTraverseInfo mPreTraverseInfo;  // offset: 0x250
    sCollision::TriangleInfo mScrollCollisionCacheData_One;  // offset: 0x260
    u32 mJointNum;  // offset: 0x330
    f32 mBoneLen[3];  // offset: 0x334
    f32 mGroundDistance;  // offset: 0x340
    u32 mGroundState;  // offset: 0x344
    f32 mGroundLevel;  // offset: 0x348
    f32 mFitBlendRate;  // offset: 0x34c
    uCnsTinyIK* mpCashShareIK;  // offset: 0x350
    rCnsTinyIK* mpResource;  // offset: 0x358
    MtObject* mpCallBackObj;  // offset: 0x360
    IK_APP_CALC_FUNC mpCallBackFunc;  // offset: 0x368
    u32 mIKNormalAxis : 3;  // offset: 0x378
    u32 mFitNormalAxis : 3;  // offset: 0x378
    u32 mEffState : 2;  // offset: 0x378
    u32 mIsReady : 1;  // offset: 0x378
    u32 mActive : 1;  // offset: 0x378
    u32 mUpdateCash : 1;  // offset: 0x378
    u32 : 21;
public:
    static MyDTI DTI;
    static const s32 MaxJntNum = 4;
};

inline void* uCnsTinyIK::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCnsTinyIK* uCnsTinyIK::getIKLiteResource() {
    return this->mpResource;
}

inline u32 uCnsTinyIK::getAttr() const {
    return this->mAttr;
}

inline void uCnsTinyIK::setAttr(u32 flags) {
    this->mAttr = flags;
}

inline u32 uCnsTinyIK::getIKDir() {
    return this->mIKDir;
}

inline u32 uCnsTinyIK::getIKUp() const {
    return this->mIKUp;
}

inline u32 uCnsTinyIK::getFitDir() const {
    return this->mFitDir;
}

inline u32 uCnsTinyIK::getFitUp() const {
    return this->mFitUp;
}

inline u32 uCnsTinyIK::getBlendMode() const {
    return this->mBlendMode;
}

inline u8 uCnsTinyIK::getJointNo(u32 idx) const {
    return this->mJointNo[idx];
}

inline void uCnsTinyIK::setJointNo(u8 no, u32 idx) {
    if (idx <= 3u) {
        this->mJointNo[idx] = no;
        this->update();
    }
}

inline u32 uCnsTinyIK::getJointNumMax() const {
    return 4;
}

inline u32 uCnsTinyIK::getJntRotMode() const {
    return this->mJntRotMode;
}

inline u32 uCnsTinyIK::getEffRotMode() const {
    return this->mEffRotMode;
}

inline u32 uCnsTinyIK::getFitMode() const {
    return this->mFitMode;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uCnsTinyIK::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uCnsTinyIK::DTI)->memAlloc(sz, align, ::uCnsTinyIK::DTI.::MtDTI::mID);
}

inline void uCnsTinyIK::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsTinyIK::DTI)->memFree(p_addr);
}
