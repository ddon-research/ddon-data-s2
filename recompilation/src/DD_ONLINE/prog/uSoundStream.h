#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../XFramework/cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class rSoundStreamRequest;
class uCoord;
class uModel;
class uScheduler;

// Declarations
class uSoundStream;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s16 = short;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uSoundStream : public cUnit
{
public:
    enum
    {
        USE_MODE_GLOBAL = 0,
        USE_MODE_TARGET = 1,
        USE_MODE_NORMAL = 2,
        USE_MODE_MAX_NUM = 3,
    };
    enum
    {
        USE_R00_CALL = 0,
        USE_R00_FINISH = 1,
    };
    enum
    {
        END_REQ_CHECK_ALREADY_PLAY = 0,
        END_REQ_CHECK_NOTHING = 1,
        END_REQ_CHECK_ALREADY_PLAY_BATTLE = 2,
        END_REQ_CHECK_NOTHING_BATTLE = 3,
        END_REQ_CHECK_FIELD_CTRL = 4,
    };
    enum
    {
        STREAM_REQUEST_NO_PLAY = 0,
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
    uSoundStream();
    virtual ~uSoundStream();
    void init(uModel* pTarModel, rSoundStreamRequest* pStream);
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void sync();  // vtable slot 11
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void moveScheduler();
    void moveSchedulerLoop();
    uModel* getTarModel();
    void setTarModel(uModel* p_setModel);
    bool getDemoStartFlag();
    u32 getStreamId();
    rSoundStreamRequest* getStream();
    void setStream(rSoundStreamRequest* pStream);
    f32 getStreamVolume();
protected:
    virtual u32 getStreamStatus(rSoundStreamRequest* pRequest, const u32 reqNo, const u32 thisId);  // vtable slot 24
    virtual bool isDemoFinished();  // vtable slot 25
    virtual bool checkConditional();  // vtable slot 26
    virtual void setStreamVolume(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, f32 volume);  // vtable slot 27
    virtual void setStreamPitch(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, f32 pitch);  // vtable slot 28
    virtual void stopStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId);  // vtable slot 29
    virtual void requestStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId);  // vtable slot 30
    virtual void requestStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, MtVector3& pos);  // vtable slot 31
    virtual void requestStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, uCoord* pCoord, s32 jointId);  // vtable slot 32
    virtual void pauseStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId);  // vtable slot 33
    virtual void resumeStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId);  // vtable slot 34
    virtual void setSchedulerLines();  // vtable slot 35
    void endRequest();
    void setParentScheduler();
    void requestStreamPrepare();
    void setRequestStartFrame();
    void UpdatePtr(uScheduler* * ppScheduler);
    u32 getThisID();
    void setThisID(u32 id);
private:
    void callStreamNormal();
    void callStreamGlobal();
    void callStreamTar();
    bool checkIsRequest();
protected:
    u32 mStreamMode;  // offset: 0x48
    u32 mJointId;  // offset: 0x4c
    u32 mStreamId;  // offset: 0x50
    s32 mPrepareId;  // offset: 0x54
    s32 mOldPrepareId;  // offset: 0x58
    f32 mStreamVolume;  // offset: 0x5c
    f32 mEndStreamVolume;  // offset: 0x60
    f32 mStreamVolumeOld;  // offset: 0x64
    f32 mStreamPitch;  // offset: 0x68
    f32 mStreamPitchOld;  // offset: 0x6c
    s16 mAlreadyCheckReqNo[2];  // offset: 0x70
    u32 lineTbl[5];  // offset: 0x74
    rSoundStreamRequest* mpStream;  // offset: 0x88
    uModel* mpTgtModel;  // offset: 0x90
    MtVector3 mStreamPos;  // offset: 0xa0
    bool mStreamJointAttach;  // offset: 0xb0
    bool mIsUseThisID;  // offset: 0xb1
    bool mIsContinue;  // offset: 0xb2
    bool mIsFirstPlay;  // offset: 0xb3
    bool mStreamCallFlag;  // offset: 0xb4
    bool mOldStreamCallFlag;  // offset: 0xb5
    bool mDemoStartFlag;  // offset: 0xb6
    bool mConditionalFlag;  // offset: 0xb7
    s32 mConditionalNo;  // offset: 0xb8
    bool mBGMControlFlag;  // offset: 0xbc
    s32 mBGMSTQReqNo;  // offset: 0xc0
    u8 mEndReqMode;  // offset: 0xc4
    bool mbEndNotNormal;  // offset: 0xc5
    rSoundStreamRequest* mpEndStream;  // offset: 0xc8
    u32 mEndStreamId;  // offset: 0xd0
    uScheduler* mpScheduler;  // offset: 0xd8
    bool mIsPauseStream;  // offset: 0xe0
    s32 mRequestStartFrame;  // offset: 0xe4
    u32 mSchedulerFrame;  // offset: 0xe8
private:
    u32 mThisID;  // offset: 0xec
    bool mbPrepareOK;  // offset: 0xf0
public:
    static MyDTI DTI;
    static const u8 MAXNUM_SCHE_MOVELINES = 5;
    static const u32 ENDFLAG_INDEX = 65535;
    static const u8 SOUND_STREAM_ALREADY_CHECK_NUM = 2;
};

inline void* uSoundStream::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/uScheduler.h"

inline void uSoundStream::callStreamGlobal() {
    if (mpStream != nullptr) {
        requestStream(mpStream, mStreamId, getThisID(), mStreamPos);
        setRequestStartFrame();
    }
}

inline void uSoundStream::callStreamNormal() {
    if (mpStream != nullptr) {
        requestStream(mpStream, mStreamId, getThisID());
        setRequestStartFrame();
    }
}

inline MtAllocator* uSoundStream::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uSoundStream::DTI);
}

inline u32 uSoundStream::getThisID() {
    if (mIsUseThisID) {
        return mThisID;
    }
    return 0xFFFFFFFFu;
}

inline void* uSoundStream::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uSoundStream::DTI.::MtDTI::getID());
}

inline void uSoundStream::setThisID(u32 id) {
    mThisID = id;
}

inline uSoundStream::uSoundStream() {
    mpTgtModel = nullptr;
    mpStream = nullptr;
    mStreamId = 0;
    mPrepareId = -1;
    mOldPrepareId = -1;
    mStreamPos = MtVector3::Zero;
    mStreamMode = USE_MODE_NORMAL;
    mStreamVolume = 0.0f;
    mEndStreamVolume = 0.0f;
    mStreamVolumeOld = 0.0f;
    mStreamPitch = 0.0f;
    mStreamPitchOld = 0.0f;
    mStreamJointAttach = true;
    mRno0 = USE_R00_CALL;
    mJointId = 0;
    mIsContinue = false;
    mIsFirstPlay = true;
    mStreamCallFlag = false;
    mOldStreamCallFlag = false;
    mIsUseThisID = true;
    setThisID(static_cast<u32>(reinterpret_cast<uintptr_t>(this)));
    mRno0 = USE_R00_FINISH;
    uSoundStream::setSchedulerLines();
    mEndReqMode = END_REQ_CHECK_ALREADY_PLAY;
    mbEndNotNormal = false;
    mpEndStream = nullptr;
    mEndStreamId = 0;
    mDemoStartFlag = false;
    mpScheduler = nullptr;
    mIsPauseStream = false;
    mRequestStartFrame = -1;
    mSchedulerFrame = 0;
    mConditionalNo = -1;
    mConditionalFlag = false;
    mBGMControlFlag = true;
    mBGMSTQReqNo = -1;
    mbPrepareOK = false;
    for (u32 i = 0; i < 2; i++) {
        mAlreadyCheckReqNo[i] = -1;
    }
}

inline void uSoundStream::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSoundStream::DTI)->memFree(p_addr);
}

inline void uSoundStream::setRequestStartFrame() {
    if (this->mpScheduler == nullptr) {
        return;
    }
    this->mRequestStartFrame = static_cast<s32>(static_cast<unsigned int>(static_cast<long>(this->mpScheduler->mFrame)));
}
