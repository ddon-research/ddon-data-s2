#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../XFramework/cUnit.h"
#include "rSoundSequenceSe.h"
#include "../../XFramework/sUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class rSoundRequest;
class rSoundSequenceSe;
class uCoord;
class uModel;

// Declarations
class uSoundSequenceSe;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s16 = short;
using s32 = int;
using s8 = signed char;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class uSoundSequenceSe : public cUnit
{
public:
    enum
    {
        STATE_NONE = 0,
        STATE_PLAY = 1,
        STATE_STOP = 2,
        STATE_PAUSE = 3,
        STATE_RESET = 4,
    };
    enum
    {
        MODE_NORMAL = 0,
        MODE_JOINT = 1,
        MODE_JOINT_ATTACH = 2,
        MODE_WORLD_POS = 3,
    };
public:
    class MyDTI;
    struct SoundSeqWork;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct SoundSeqWork
    {
    public:
        void reset();
    public:
        bool IsEnd;  // offset: 0x0
        u16 CommandIndexNow;  // offset: 0x2
        f32 Timer;  // offset: 0x4
        f32 NowVolume;  // offset: 0x8
        s8 LoopIndex;  // offset: 0xc
        s8 LoopStartIndex[4];  // offset: 0xd
        s16 LoopCount[4];  // offset: 0x12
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
    uSoundSequenceSe();
    virtual ~uSoundSequenceSe();
    virtual void move();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void playSoundSequenceSe(rSoundSequenceSe* pReq);
    void stopSoundSequenceSe();
    void resetSequenceSeWork();
    void setSequenceSe(rSoundSequenceSe* pRes);
    void setSeqState(s8 state);
    void setCallPos(const MtVector3& pos);
    void setRequestMode(s8 mode);
    void setIsSetCallPos(bool flag);
    rSoundSequenceSe* getSequenceSe();
    void setTgtModel(uModel* pUnit);
    void setJointNo(u32 jntNo);
    void setIsAutoDelete(bool);
    virtual MOVE_LINE getSeqSeUnitMoveLine();  // vtable slot 24
private:
    void UpdatePtr(uModel* * ppUnit);
protected:
    virtual void requestSe(rSoundRequest* pSrq, u32 reqNo, u32 thisId);  // vtable slot 25
    virtual void requestSe(rSoundRequest* pSrq, u32 reqNo, u32 thisId, const MtVector3& pos);  // vtable slot 26
    virtual void requestSe(rSoundRequest* pSrq, u32 reqNo, u32 thisId, uCoord* pCoord, s32 jntNo);  // vtable slot 27
    virtual void keyOffSe(rSoundRequest* pSrq, u32 reqNo, u32 thisId);  // vtable slot 28
    virtual void setSeVolumeRatio(rSoundRequest* pSrq, u32 reqNo, u32 thisId, f32 volume);  // vtable slot 29
    virtual void setSePosition(rSoundRequest* pSrq, u32 reqNo, u32 thisId, const MtVector3& pos);  // vtable slot 30
    virtual bool isPause();  // vtable slot 31
    void playSequenceSe(rSoundSequenceSe* pRes);
    void requestSe(rSoundRequest* pSrq, rSoundSequenceSe::SequenceSe* pSeqSe);
    void controlVolume();
    void controlSePos();
    void createSequenceSeWork(rSoundSequenceSe* pRes);
protected:
    s8 mSeqState;  // offset: 0x48
    s8 mSeqStateOld;  // offset: 0x49
    s8 mRequestMode;  // offset: 0x4a
    s16 mJointNo;  // offset: 0x4c
    f32 mVolume;  // offset: 0x50
    bool mIsSetCallPos;  // offset: 0x54
    bool mIsAutoDelete;  // offset: 0x55
    rSoundSequenceSe* mpSequenceSe;  // offset: 0x58
    SoundSeqWork* mpSeqSeWork;  // offset: 0x60
    uModel* mpTgtModel;  // offset: 0x68
    MtVector3 mCallPos;  // offset: 0x70
public:
    static MyDTI DTI;
};

inline void* uSoundSequenceSe::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundSequenceSe* uSoundSequenceSe::getSequenceSe() {
    return this->mpSequenceSe;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/uModel.h"

inline void uSoundSequenceSe::UpdatePtr(uModel* * ppUnit) {
    if (*ppUnit != nullptr && !(*ppUnit)->isEnable()) {
        *ppUnit = nullptr;
    }
}

inline void uSoundSequenceSe::controlSePos() {
    if (!mIsSetCallPos) {
        return;
    }
    if (mpSequenceSe == nullptr) {
        return;
    }
    rSoundRequest* pSrq = mpSequenceSe->getSoundRequest();
    if (pSrq == nullptr) {
        return;
    }
    setSePosition(pSrq, 0xffffffffu, static_cast<u32>(reinterpret_cast<size_t>(this)), mCallPos);
}

inline void uSoundSequenceSe::createSequenceSeWork(rSoundSequenceSe* pRes) {
    if (mpSeqSeWork) {
        delete[] mpSeqSeWork;
    }
    mpSeqSeWork = new SoundSeqWork[pRes->getDataNum()];
    resetSequenceSeWork();
}

inline void uSoundSequenceSe::resetSequenceSeWork() {
    if (mpSequenceSe) {
        u32 dataNum = mpSequenceSe->getDataNum();
        for (u32 i = 0; i < dataNum; ++i) {
            mpSeqSeWork[i].reset();
        }
    }
}

inline void uSoundSequenceSe::setIsSetCallPos(bool flag) {
    mIsSetCallPos = flag;
}

inline void uSoundSequenceSe::setJointNo(u32 jntNo) {
    mJointNo = jntNo;
}

inline void uSoundSequenceSe::setRequestMode(s8 mode) {
    mRequestMode = mode;
}

inline void uSoundSequenceSe::setSeqState(s8 state) {
    mSeqState = state;
}

inline void uSoundSequenceSe::setTgtModel(uModel* pUnit) {
    mpTgtModel = pUnit;
}

inline void uSoundSequenceSe::SoundSeqWork::reset() {
    IsEnd = false;
    CommandIndexNow = 0;
    Timer = 0.0f;
    NowVolume = 0.0f;
    LoopIndex = 0;
    for (u32 i = 0; i < 4; ++i) {
        LoopStartIndex[i] = 0;
        LoopCount[i] = 0;
    }
}

inline MtAllocator* uSoundSequenceSe::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uSoundSequenceSe::DTI);
}

inline void uSoundSequenceSe::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSoundSequenceSe::DTI)->memFree(p_addr);
}

inline void uSoundSequenceSe::setCallPos(const MtVector3& pos) {
    this->mCallPos.x = pos.x;
    this->mCallPos.y = pos.y;
    this->mCallPos.z = pos.z;
    this->mCallPos.pad_ = 0.0f;
}
