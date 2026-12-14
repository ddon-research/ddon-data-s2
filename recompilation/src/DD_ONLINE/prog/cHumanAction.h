#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cAction.h"
#include "cpInput.h"
#include "../../generated/shared/nHuman.h"
#include "nShlBase.h"
#include "../../XFramework/uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cActParam;
class uDDOModel;
class uHuman;

// Declarations
class cHumanActBase;
class cHumanActEmotionBase;
class cHumanActEmotionLoop;
class cHumanActEmotionLoopEnd;
class cHumanActEmotionLoopEndNoIK;
class cHumanActEmotionRabbitJump;
class cHumanActSetNpcMotMyRoom;
class cHumanActSetNpcMotion;
class cHumanCustomBase;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

namespace nHumanActUtility {

    u32 getSequenceCountNum(uHuman& human, u32 bit, MOT_TYPE blend, u32 seqPage);
    f32 getAttackAngleY(uHuman& human, f32 range);
    f32 getAttackAngleY2(uHuman& human, f32 range);
    f32 getAttackAngleY3(uHuman& human, f32 range);
    f32 getAttackAngleY4(uHuman& human, f32 range);
    bool reqSetSynchronizeEffect(uHuman* pHuman, u32 epvType, u64 syncFlag, u32 endType, s32 indexNo, s32 elementNo, s32 JointNo, const MtVector3& offset);
    bool reqSetSynchronizeEffectToTarget(uHuman* pHuman, uDDOModel* pTarget, u32 epvType, u64 syncFlag, u32 endType, s32 indexNo, s32 elementNo, s32 JointNo, const MtVector3& offset);
    void reqOnSyncFlag(uHuman* pHuman, u64 syncFlag);
    void requestOnTutorialFlg(s32 questTarget);
    void setInvincibleTime(uHuman& human, f32 time, bool isApplyAbility);
    cpInput::unBtnInfo getSpecifiedCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman);
    cpInput::unBtnInfo getRendaCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman);
    bool searchMyShlFromShlID(uDDOModel& mod, nShlBase::SHL_ID id);
    bool cheakSequence(uHuman& human, u32 bit, u32 seqPage, MOT_TYPE s);
    bool judgeDirLorR(const MtVector3& v1, const MtVector3& v2);
    f32 getSequenceCountFrame(uHuman& human, u32 seqCnt, u32 bit, MOT_TYPE blend, u32 seqPage);
    cpInput::unBtnInfo getAllocatedBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman);
    f32 getSequenceCountFrame(u32 seqCnt, u32 bit, MOT_TYPE blend, u32 seqPage, uHuman* pHuman);
    void setCstmResource(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman);
    void resetCstmResource(uHuman* pHuman);
    void staminaRequestExternalUpdate(u32 bank, s32 index, bool isDeltaTime, u32 skillLv, uHuman* pHuman);
    u32 getActionNo(uDDOModel& mod);

}  // namespace nHumanActUtility

class cHumanActBase : public cAction
{
public:
    enum
    {
        UPDATE_VELOCITY_NONE = 0,
        UPDATE_VELOCITY_UPDATE = 1,
        UPDATE_VELOCITY_NO_SPD = 2,
        UPDATE_QUAT_CAM_DIR = 4,
        UPDATE_VELOCITY_CAM_DIR = 8,
        UPDATE_VELOCITY_NUM = 9,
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
    cHumanActBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    nHuman::HM_SKILL_LV getSkillLevel() const;
    void setSkillLevel(nHuman::HM_SKILL_LV lv);
protected:
    bool updateFinalQuat();
    bool updateFinalQuatAndVelocity(f32 velocityRate, u32 type);
    void changeJobCommonMotion(u32& motNo);
    void getCustomSkillIDAndLevelFromActNo(u32 ActionNo);
    void getCustomSkillIDAndLevelFromActNo_PreInit(u32 ActionNo);
    bool checkActParamBit(nHuman::HM_ACTPARAM_BIT bit);
    bool isCustomSKillBuildUp() const;
    void actionWorkFlag_On();
    void actionWorkFlag_Off();
    bool isActionWorkFlag_On() const;
    void setEndActNoSendOcdBadStatus();
private:
    void clearActionWorkFlag();
public:
    nHuman::CUSTOM_SKILL_ENUM getActCustomSkillId() const;
protected:
    uHuman* mpHuman;  // offset: 0x28
    const cActParam* mpParam;  // offset: 0x30
    nHuman::HM_SKILL_LV mSkillLv;  // offset: 0x38
    nHuman::CUSTOM_SKILL_ENUM mCustomSkillID;  // offset: 0x3c
    bool mIsBeforeActDrawingSword;  // offset: 0x40
public:
    static MyDTI DTI;
};

class cHumanActEmotionBase : public cHumanActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
protected:
    virtual void setEmotionFingerMot();  // vtable slot 18
protected:
    f32 mIntervalTime;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActEmotionLoop : public cHumanActEmotionBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActEmotionLoopEnd : public cHumanActEmotionBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActEmotionLoopEndNoIK : public cHumanActEmotionBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActEmotionRabbitJump : public cHumanActEmotionBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    bool isCanJump();
private:
    bool mISCanJump;  // offset: 0x48
    bool mIsBeginCharge;  // offset: 0x49
    bool mIsCalledSe;  // offset: 0x4a
public:
    static MyDTI DTI;
};

class cHumanActSetNpcMotMyRoom : public cHumanActBase
{
public:
    enum
    {
        SEQ_DISP_ITEM = 18,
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
    u32 getMotionNo() const;
    u32 getNoHokan() const;
    u32 getIndex() const;
    u32 getEmotion() const;
    s32 getPlayMotNo() const;
    s32 getMotIndex() const;
    void setNextMotion();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsCancel;  // offset: 0x41
    bool mIsLoop;  // offset: 0x42
    s32 mNextNPCMotIndex;  // offset: 0x44
    s32 mCancelNPCMotIndex;  // offset: 0x48
    s32 mNPCMotIndex;  // offset: 0x4c
    f32 mNPCMotTimer;  // offset: 0x50
    u32 mMotNo;  // offset: 0x54
    u8 mSex;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cHumanActSetNpcMotion : public cHumanActBase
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
    u32 getCategory() const;
    u32 getMotionNo() const;
    u32 getNoHokan() const;
    s32 getMotIndex() const;
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    s32 mNextNPCMotIndex;  // offset: 0x44
    s32 mNPCMotIndex;  // offset: 0x48
    f32 mNPCMotTimer;  // offset: 0x4c
    MtVector3 mInitPos;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cHumanCustomBase : public cHumanActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    cpInput::unBtnInfo getAllocatedBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID);
    cpInput::unBtnInfo getSpecifiedCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID);
    f32 getSequenceCountFrame(u32 seqCnt, u32 bit, MOT_TYPE blend, u32 seqPage);
    void setCstmResource(nHuman::CUSTOM_SKILL_ENUM skillID);
    void resetCstmResource();
    void staminaRequestExternalUpdate(u32 bank, s32 index, bool isDeltaTime);
public:
    static MyDTI DTI;
};

inline void* cHumanActBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHumanActBase::cHumanActBase() {
    this->mpParam = nullptr;
    this->mpHuman = nullptr;
    this->mSkillLv = static_cast<nHuman::HM_SKILL_LV>(1);
    this->mCustomSkillID = static_cast<nHuman::CUSTOM_SKILL_ENUM>(255);
    this->mIsBeforeActDrawingSword = false;
}

inline void* cHumanActEmotionBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionLoopEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionLoopEndNoIK::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionRabbitJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSetNpcMotMyRoom::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 cHumanActSetNpcMotMyRoom::getMotIndex() const {
    return this->mNPCMotIndex;
}

inline void* cHumanActSetNpcMotion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 cHumanActSetNpcMotion::getMotIndex() const {
    return this->mNPCMotIndex;
}

inline void* cHumanCustomBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cHumanActBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActBase::DTI)->memAlloc(sz, align, ::cHumanActBase::DTI.::MtDTI::getID());
}

inline void cHumanActBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActBase::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionBase::DTI)->memAlloc(sz, align, ::cHumanActEmotionBase::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionBase::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoop::DTI)->memAlloc(sz, align, ::cHumanActEmotionLoop::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoop::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionLoopEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopEnd::DTI)->memAlloc(sz, align, ::cHumanActEmotionLoopEnd::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionLoopEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionLoopEndNoIK::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopEndNoIK::DTI)->memAlloc(sz, align, ::cHumanActEmotionLoopEndNoIK::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionLoopEndNoIK::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopEndNoIK::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionRabbitJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionRabbitJump::DTI)->memAlloc(sz, align, ::cHumanActEmotionRabbitJump::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionRabbitJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionRabbitJump::DTI)->memFree(p_addr);
}

inline void* cHumanActSetNpcMotMyRoom::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSetNpcMotMyRoom::DTI)->memAlloc(sz, align, ::cHumanActSetNpcMotMyRoom::DTI.::MtDTI::getID());
}

inline void cHumanActSetNpcMotMyRoom::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSetNpcMotMyRoom::DTI)->memFree(p_addr);
}

inline void cHumanActSetNpcMotion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSetNpcMotion::DTI)->memFree(p_addr);
}
