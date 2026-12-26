#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "nWeather.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "res_ptr.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class cEfcHandle;
class cResource;
class rEffectProvider;
class rSoundRequest;

// Declarations
class cWSCEpv;
class cWSCParam;
class cWSCSound;
class cWSCSoundRnd;
class cWSCSoundVolume;
class cWSCTimer;
class cWeatherScriptCmd;
class cWeatherScriptCmds;
class cWeatherScriptIO;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cWSCParam : public cWeatherObjectSys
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
    cWSCParam();
    virtual ~cWSCParam();
public:
    res_ptr<cResource> mpRes;  // offset: 0x8
    cEfcHandle* mpEfcHandle;  // offset: 0x10
    const void* mpOwner;  // offset: 0x18
    nDDOUtility::cArray<unsigned int, 4> mFree;  // offset: 0x20
    f32 mFreeF32;  // offset: 0x30
    u32 mEfcEnd;  // offset: 0x34
    static MyDTI DTI;
};

class cWeatherScriptCmd : public cWeatherObjectRes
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
    cWeatherScriptCmd();
    virtual ~cWeatherScriptCmd() {}
    virtual void setupCmd(cWeatherScriptIO& io) const;  // vtable slot 6
    virtual bool updateCmd(cWeatherScriptIO& io) const;  // vtable slot 7
    virtual void endCmd(cWeatherScriptIO& io) const;  // vtable slot 8
    bool isUpdateForceEnd() const;
protected:
    bool isEnableStage() const;
public:
    virtual void load(MtDataReader& r);  // vtable slot 9
public:
    f32 mBeginFrame;  // offset: 0x8
    f32 mEndFrame;  // offset: 0xc
    nDDOUtility::cArray<unsigned int, 8> mEnableStageNo;  // offset: 0x10
    nDDOUtility::cArray<unsigned int, 8> mDisableStageNo;  // offset: 0x30
    static MyDTI DTI;
};

class cWeatherScriptCmds : public cWeatherObjectRes
{
public:
    enum
    {
        STEP_STOP = 0,
        STEP_BEGIN = 1,
        STEP_MAIN = 2,
        STEP_END = 3,
        STEP_NUM = 4,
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
    cWeatherScriptCmds();
    virtual ~cWeatherScriptCmds();
    void load(MtDataReader& r);
public:
    nDDOUtility::cArray<MtTypedArray<cWeatherScriptCmd>, 4> mScripts;  // offset: 0x8
    static MyDTI DTI;
};

class cWeatherScriptIO : public cWeatherObjectSys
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
    cWeatherScriptIO();
    virtual ~cWeatherScriptIO();
    void updatePtr();
    cWSCParam* getWSCParam(const void* pOwner);
    void releaseWSCParam(const void* pOwner);
    void releaseWSCParamAll();
public:
    MtTypedArray<cWSCParam> mWSCParams;  // offset: 0x8
    f32 mMoveFrame;  // offset: 0x28
    f32 mReqSoundVolumeAdd;  // offset: 0x2c
    f32 mRetSoundVolumeSub;  // offset: 0x30
    static MyDTI DTI;
};

class cWSCEpv : public cWeatherScriptCmd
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
    cWSCEpv();
    virtual void setupCmd(cWeatherScriptIO& io) const;  // vtable slot 6
    virtual bool updateCmd(cWeatherScriptIO& io) const;  // vtable slot 7
    virtual void endCmd(cWeatherScriptIO& io) const;  // vtable slot 8
    virtual void load(MtDataReader& r);  // vtable slot 9
public:
    cResPath<rEffectProvider> mResource;  // offset: 0x50
    s32 mIndexNo;  // offset: 0x58
    s32 mElementNo;  // offset: 0x5c
    static MyDTI DTI;
};

class cWSCSound : public cWeatherScriptCmd
{
public:
    enum
    {
        REQ_TYPE_DEF = 0,
        REQ_TYPE_LOOP = 1,
        REQ_TYPE_NUM = 2,
    };
    enum
    {
        REQ_SE_NONE = 0,
        REQ_SE_END = 1,
        REQ_SE_NUM = 2,
    };
    enum
    {
        FREE_IDX_REQ_SE = 0,
        FREE_IDX_NUM = 1,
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
    cWSCSound();
    virtual void setupCmd(cWeatherScriptIO& io) const;  // vtable slot 6
    virtual bool updateCmd(cWeatherScriptIO& io) const;  // vtable slot 7
    virtual void endCmd(cWeatherScriptIO& io) const;  // vtable slot 8
    virtual void load(MtDataReader& r);  // vtable slot 9
public:
    cResPath<rSoundRequest> mResource;  // offset: 0x50
    u32 mReqNo;  // offset: 0x58
    u32 mReqType;  // offset: 0x5c
    static MyDTI DTI;
};

class cWSCSoundRnd : public cWeatherScriptCmd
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
    cWSCSoundRnd();
    virtual void setupCmd(cWeatherScriptIO& io) const;  // vtable slot 6
    virtual bool updateCmd(cWeatherScriptIO& io) const;  // vtable slot 7
    virtual void endCmd(cWeatherScriptIO& io) const;  // vtable slot 8
    virtual void load(MtDataReader& r);  // vtable slot 9
public:
    cResPath<rSoundRequest> mResource;  // offset: 0x50
    f32 mReqFrame;  // offset: 0x58
    nDDOUtility::cArray<unsigned int, 4> mReqNos;  // offset: 0x5c
    static MyDTI DTI;
};

class cWSCSoundVolume : public cWeatherScriptCmd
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
    cWSCSoundVolume();
    virtual void setupCmd(cWeatherScriptIO& io) const;  // vtable slot 6
    virtual bool updateCmd(cWeatherScriptIO& io) const;  // vtable slot 7
    virtual void endCmd(cWeatherScriptIO& io) const;  // vtable slot 8
    virtual void load(MtDataReader& r);  // vtable slot 9
public:
    f32 mSoundVolume;  // offset: 0x50
    static MyDTI DTI;
};

class cWSCTimer : public cWeatherScriptCmd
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
    cWSCTimer();
    virtual bool updateCmd(cWeatherScriptIO& io) const;  // vtable slot 7
public:
    static MyDTI DTI;
};

inline void* cWSCEpv::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cWSCEpv::cWSCEpv() {
    this->mIndexNo = 0;
    this->mElementNo = 0;
}

inline void* cWSCParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cWSCSound::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cWSCSound::cWSCSound() {
    this->mReqNo = 0;
    this->mReqType = 0;
}

inline void* cWSCSoundRnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cWSCSoundRnd::cWSCSoundRnd() : mReqNos() {
    this->mReqFrame = 300.0f;
}

inline void* cWSCSoundVolume::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cWSCSoundVolume::cWSCSoundVolume() {
    this->mSoundVolume = 1.0f;
}

inline void* cWSCTimer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cWSCTimer::cWSCTimer() {
}

inline void* cWeatherScriptCmd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cWeatherScriptCmd::cWeatherScriptCmd() : mEnableStageNo(), mDisableStageNo() {
    this->mBeginFrame = 0.0f;
    this->mEndFrame = 0.0f;
}

inline void* cWeatherScriptCmds::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cWeatherScriptIO::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cWeatherScriptIO::cWeatherScriptIO() {
    this->mWSCParams.::MtArray::mAutoDelete = true;
    this->mMoveFrame = 0.0f;
    this->mReqSoundVolumeAdd = 0.0f;
    this->mRetSoundVolumeSub = 0.0f;
}

inline cWeatherScriptIO::~cWeatherScriptIO() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sGame.h"

inline cWSCParam::cWSCParam() : mpEfcHandle(nullptr), mpOwner(nullptr), mFree(), mFreeF32(0.0f), mEfcEnd(1) {
}

inline void* cWSCParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWSCParam::DTI)->memAlloc(sz, align, ::cWSCParam::DTI.::MtDTI::getID());
}

inline bool cWeatherScriptCmd::isEnableStage() const {
    const u32 stageNo = sGame::getInstance()->getStageNo();
    bool ret = true;
    for (u32 i = 0; i < 8; i++) {
        if (mEnableStageNo[i] != 0) {
            if (mEnableStageNo[i] == stageNo) {
                return true;
            }
            ret = false;
        }
    }
    return ret;
}

inline void cWeatherScriptIO::releaseWSCParam(const void* pOwner) {
    u32 num = mWSCParams.length();
    for (u32 i = 0; i < num; i++) {
        cWSCParam* p_param = mWSCParams[i];
        if (p_param == nullptr) {
            continue;
        }
        if (p_param->mpOwner == pOwner) {
            mWSCParams.erase(i);
            break;
        }
    }
}

inline void* cWSCEpv::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWSCEpv::DTI)->memAlloc(sz, align, ::cWSCEpv::DTI.::MtDTI::getID());
}

inline void cWSCEpv::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWSCEpv::DTI)->memFree(p_addr);
}

inline void cWSCParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWSCParam::DTI)->memFree(p_addr);
}

inline void* cWSCSound::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWSCSound::DTI)->memAlloc(sz, align, ::cWSCSound::DTI.::MtDTI::getID());
}

inline void cWSCSound::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWSCSound::DTI)->memFree(p_addr);
}

inline void* cWSCSoundRnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWSCSoundRnd::DTI)->memAlloc(sz, align, ::cWSCSoundRnd::DTI.::MtDTI::getID());
}

inline void cWSCSoundRnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWSCSoundRnd::DTI)->memFree(p_addr);
}

inline void* cWSCSoundVolume::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWSCSoundVolume::DTI)->memAlloc(sz, align, ::cWSCSoundVolume::DTI.::MtDTI::getID());
}

inline void cWSCSoundVolume::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWSCSoundVolume::DTI)->memFree(p_addr);
}

inline void* cWSCTimer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWSCTimer::DTI)->memAlloc(sz, align, ::cWSCTimer::DTI.::MtDTI::getID());
}

inline void cWSCTimer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWSCTimer::DTI)->memFree(p_addr);
}

inline void* cWeatherScriptCmd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWeatherScriptCmd::DTI)->memAlloc(sz, align, ::cWeatherScriptCmd::DTI.::MtDTI::getID());
}

inline void cWeatherScriptCmd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherScriptCmd::DTI)->memFree(p_addr);
}

inline void* cWeatherScriptCmds::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWeatherScriptCmds::DTI)->memAlloc(sz, align, ::cWeatherScriptCmds::DTI.::MtDTI::getID());
}

inline void cWeatherScriptCmds::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWeatherScriptCmds::DTI)->memFree(p_addr);
}

inline MtAllocator* cWeatherScriptIO::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cWeatherScriptIO::DTI);
}

inline void* cWeatherScriptIO::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWeatherScriptIO::DTI)->memAlloc(sz, align, ::cWeatherScriptIO::DTI.::MtDTI::getID());
}
