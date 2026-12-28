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
class rSoundRequest;
class uCoord;
class uModel;

// Declarations
class uSoundSe;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uSoundSe : public cUnit
{
public:
    enum
    {
        USE_MODE_GLOBAL = 0,
        USE_MODE_TGT_ATTACH = 1,
        USE_MODE_TGT_JOINT = 2,
        USE_MODE_TGT_JOINT_ATTACH = 3,
        USE_MODE_NORMAL = 4,
        USE_MODE_MAX_NUM = 5,
    };
    enum
    {
        SE_STATE_NONE = 0,
        SE_STATE_PLAY = 1,
        SE_STATE_STOP = 2,
    };
    enum
    {
        END_REQ_CHECK_ALREADY_PLAY = 0,
        END_REQ_CHECK_NOTHING = 1,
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
    uSoundSe();
    virtual ~uSoundSe();
    virtual void move();  // vtable slot 9
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void init(uModel* pTgtModel, rSoundRequest* pSe);
    uModel* getTgtModel();
    void setTgtModel(uModel* p_setModel);
    rSoundRequest* getSe();
    void setSe(rSoundRequest* pSe);
    u32 getSeId();
    u32 getRequestId();
    f32 getSeVolume();
    u32 getThisID();
    void setThisID(u32 id);
protected:
    virtual u32 getSeStatus(rSoundRequest* pRequest, const u32 reqNo, const u32 thisId);  // vtable slot 24
    virtual bool isDemoFinished();  // vtable slot 25
    virtual bool checkConditional();  // vtable slot 26
    virtual void stopSeModelTransOff();  // vtable slot 27
    virtual void setSeVolume(rSoundRequest* pRequest, u32 reqNo, u32 thisId, f32 volume);  // vtable slot 28
    virtual void setSePitch(rSoundRequest* pRequest, u32 reqNo, u32 thisId, f32 pitch);  // vtable slot 29
    virtual void stopSe(rSoundRequest* pRequest, u32 reqNo, u32 thisId);  // vtable slot 30
    virtual void requestSe(rSoundRequest* pRequest, u32 reqNo, u32 thisId);  // vtable slot 31
    virtual void requestSe(rSoundRequest* pRequest, u32 reqNo, u32 thisId, MtVector3& pos);  // vtable slot 32
    virtual void requestSe(rSoundRequest* pRequest, u32 reqNo, u32 thisId, uCoord* pCoord, s32 jointId);  // vtable slot 33
private:
    void callSeNormal();
    void callSeGlobal();
    void callSeTgt();
private:
    u32 mSeCallMode;  // offset: 0x48
    u32 mThisID;  // offset: 0x4c
    uModel* mpTgtModel;  // offset: 0x50
    s32 mJointId;  // offset: 0x58
    rSoundRequest* mpSe;  // offset: 0x60
    u32 mSeId;  // offset: 0x68
    f32 mSeVolume;  // offset: 0x6c
    MtVector3 mSePos;  // offset: 0x70
    u8 mSeState;  // offset: 0x80
    f32 mSePitch;  // offset: 0x84
    bool mSeCallFlag;  // offset: 0x88
    bool mIsUseThisID;  // offset: 0x89
    bool mOldSeCallFlag;  // offset: 0x8a
    bool mConditionalFlag;  // offset: 0x8b
    s32 mConditionalNo;  // offset: 0x8c
    u8 mEndReqMode;  // offset: 0x90
    rSoundRequest* mpEndRequest;  // offset: 0x98
    u32 mEndRequestId;  // offset: 0xa0
public:
    static MyDTI DTI;
};

inline void* uSoundSe::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* uSoundSe::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uSoundSe::DTI);
}

inline u32 uSoundSe::getThisID() {
    u32 thisID = -1;
    if (mIsUseThisID) {
        thisID = mThisID;
    }
    return thisID;
}

inline void* uSoundSe::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uSoundSe::DTI.::MtDTI::getID());
}

inline void uSoundSe::setThisID(u32 id) {
    mThisID = id;
}

inline uSoundSe::uSoundSe() {
    mpTgtModel = nullptr;
    mpSe = nullptr;
    mSeId = 0;
    mSePos = MtVector3::Zero;
    mSeVolume = 0.0f;
    mSeCallMode = USE_MODE_NORMAL;
    mSeState = SE_STATE_NONE;
    mJointId = 0;
    mSePitch = 0.0f;
    mSeCallFlag = false;
    mOldSeCallFlag = false;
    mConditionalNo = -1;
    mConditionalFlag = false;
    mIsUseThisID = true;
    setThisID(static_cast<u32>(reinterpret_cast<uintptr_t>(this)));
    mEndReqMode = END_REQ_CHECK_ALREADY_PLAY;
    mpEndRequest = nullptr;
    mEndRequestId = 0;
}

inline void uSoundSe::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSoundSe::DTI)->memFree(p_addr);
}
