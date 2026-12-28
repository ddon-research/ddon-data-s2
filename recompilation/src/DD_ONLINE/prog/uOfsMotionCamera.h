#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cCamInterporate.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uMotionCamera.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cCamInterAll;
class cCamInterporateVec3;
class uCamera;
class uModel;

// Declarations
class uOfsMotionCamera;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uOfsMotionCamera : public uMotionCamera
{
public:
    enum OPT_BIT
    {
        OPT_NONE = 0,
        OPT_INTERPORATE = 1,
    };
public:
    class MyDTI;
    class cAdjustParam;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cAdjustParam : public MtObject
    {
        friend class uOfsMotionCamera;
    public:
        enum ADJUST_TARGET_BIT
        {
            ADJ_NONE = 0,
            ADJ_TARGET = 1,
            ADJ_CAMERA = 2,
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
        cAdjustParam();
        virtual ~cAdjustParam();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void calcAdjustVector();
        void setTargetMdl(uModel* pModel);
        const uModel* getTargetMdl() const;
        void setAdjustJointNo(s32 no);
        s32 getAdjustJointNo() const;
        u32 getAdjustTargetFlag() const;
        u32 getAdjustTarget() const;
        f32 getAdjustWeight() const;
        const MtVector3& getAdjustVector() const;
    private:
        void createJointNoList();
        void createJointNoList(s32 num, uModel::Joint* pJoint);
        s32 getJointNoList(s32 no);
        void setJointNoList(s32 no, s32 value);
        s32 getJointNoListCount();
        void setJointNoListCount(s32 no);
        void setAdjustWeight(f32);
    private:
        u32 mAdjustTarget;  // offset: 0x8
        uModel* mpTarget;  // offset: 0x10
        s32 mJointNo;  // offset: 0x18
        f32 mAdjWeight;  // offset: 0x1c
        s32 mJointNum;  // offset: 0x20
        s32 mJointNoList[16];  // offset: 0x24
        MtVector3 mOrgJointPos;  // offset: 0x70
        MtVector3 mJointSubVec;  // offset: 0x80
        bool mIsJNLCreated;  // offset: 0x90
    public:
        static MyDTI DTI;
    private:
        static const s32 MAX_JOINT_NUM = 16;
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
    uOfsMotionCamera();
    virtual ~uOfsMotionCamera();
    virtual void setup();  // vtable slot 6
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void kill();  // vtable slot 16
private:
    void calcAdjustVector(MtVector3& out, u32 flag);
    void interpolate(MtVector3& pos, MtVector3& vel, const MtVector3& idealPos, f32 spring, f32 dumping, f32 rate);
    bool canGetAdjustParam(s32 index, u32 flag);
    void resetChInter();
private:
    sCamera::VIEWPORT_NO mViewportNo;  // offset: 0x198
    cAdjustParam mAdjustParamList[4];  // offset: 0x1a0
    MtVector3 mTargetOffset;  // offset: 0x420
    MtVector3 mCameraOffset;  // offset: 0x430
    MtVector3 mPlayerPos;  // offset: 0x440
    f32 mStartInterFrame;  // offset: 0x450
    f32 mEndInterFrame;  // offset: 0x454
    cCamInterAll mChInter;  // offset: 0x460
    u32 mOption;  // offset: 0x5a0
    u32 mCutOld;  // offset: 0x5a4
    f32 mFrameSpeed;  // offset: 0x5a8
    f32 mOldFrame;  // offset: 0x5ac
    f32 mInterPower;  // offset: 0x5b0
    cCamInterporateVec3 mInterCam;  // offset: 0x5c0
    cCamInterporateVec3 mInterTar;  // offset: 0x600
    uCamera* mpOldCamera;  // offset: 0x640
    bool mIsTargetReplace;  // offset: 0x648
    uModel* mpEyeTarget;  // offset: 0x650
    uModel* mpLookTarget;  // offset: 0x658
    uModel* mpNewEyeTarget;  // offset: 0x660
    uModel* mpNewLookTarget;  // offset: 0x668
public:
    static MyDTI DTI;
private:
    static const s32 MAX_PARAM_NUM = 4;
    static const f32 DEF_START_INTER_FRAME;
    static const f32 DEF_END_INTER_FRAME;
};

inline void* uOfsMotionCamera::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uOfsMotionCamera::cAdjustParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uOfsMotionCamera::cAdjustParam::setTargetMdl(uModel* pModel) {
    this->mpTarget = pModel;
}

inline const uModel* uOfsMotionCamera::cAdjustParam::getTargetMdl() const {
    return this->mpTarget;
}

inline void uOfsMotionCamera::cAdjustParam::setAdjustJointNo(s32 no) {
    if (this->mJointNo == no) {
        return;
    }
    this->mIsJNLCreated = false;
    this->mJointNo = no;
}

inline s32 uOfsMotionCamera::cAdjustParam::getAdjustJointNo() const {
    return this->mJointNo;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline bool uOfsMotionCamera::canGetAdjustParam(s32 index, u32 flag) {
    return (mAdjustParamList[index].getAdjustTargetFlag() & flag) &&
        mAdjustParamList[index].getTargetMdl() != nullptr &&
        mAdjustParamList[index].getAdjustJointNo() >= 0 &&
        mAdjustParamList[index].getAdjustWeight() > 0.0f;
}

inline u32 uOfsMotionCamera::cAdjustParam::getAdjustTargetFlag() const {
    return mAdjustTarget;
}

inline f32 uOfsMotionCamera::cAdjustParam::getAdjustWeight() const {
    return mAdjWeight;
}

inline void* uOfsMotionCamera::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uOfsMotionCamera::DTI)->memAlloc(sz, align, ::uOfsMotionCamera::DTI.::MtDTI::getID());
}

inline void uOfsMotionCamera::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uOfsMotionCamera::DTI)->memFree(p_addr);
}

inline void* uOfsMotionCamera::cAdjustParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uOfsMotionCamera::cAdjustParam::DTI)->memAlloc(sz, align, ::uOfsMotionCamera::cAdjustParam::DTI.::MtDTI::getID());
}

inline void uOfsMotionCamera::cAdjustParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uOfsMotionCamera::cAdjustParam::DTI)->memFree(p_addr);
}

inline uOfsMotionCamera::cAdjustParam::cAdjustParam() {
    this->mAdjustTarget = 1;
    this->mpTarget = nullptr;
    this->mJointNo = -1;
    this->mAdjWeight = 1.0f;
    this->mJointNoList[15] = 0;
    this->mJointNoList[13] = 0;
    this->mJointNoList[14] = 0;
    this->mJointNoList[11] = 0;
    this->mJointNoList[12] = 0;
    this->mJointNoList[9] = 0;
    this->mJointNoList[10] = 0;
    this->mJointNoList[7] = 0;
    this->mJointNoList[8] = 0;
    this->mJointNoList[5] = 0;
    this->mJointNoList[6] = 0;
    this->mJointNoList[3] = 0;
    this->mJointNoList[4] = 0;
    this->mJointNoList[1] = 0;
    this->mJointNoList[2] = 0;
    this->mJointNum = 0;
    this->mJointNoList[0] = 0;
    this->mOrgJointPos = ::MtVector3::Zero;
    this->mJointSubVec = ::MtVector3::Zero;
    this->mIsJNLCreated = false;
}
