#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtString;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class rGUI;
class rGUIMessage;
class sGUIExt;

// Declarations
class uGUITelop;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUITelop : public uGUIBase
{
    friend class sGUIExt;
public:
    enum
    {
        TYPE_CUTIN = 0,
        TYPE_FSM = 1,
    };
public:
    class MyDTI;
    struct DATA;
    struct PAGE;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct DATA
    {
    public:
        cGUIInstNull* mpInstNullD;  // offset: 0x0
        cGUIInstAnimation* mpInstName;  // offset: 0x8
        cGUIInstAnimation* mpInstMsg;  // offset: 0x10
        cGUIObjMessage* mpObjMsgName;  // offset: 0x18
        cGUIObjMessage* mpObjMsgMsg;  // offset: 0x20
    };
public:
    struct PAGE
    {
    public:
        bool mEnable;  // offset: 0x0
        MtString mNameNpc;  // offset: 0x8
        MtString mMessage;  // offset: 0x10
        f32 mCntSkipChk;  // offset: 0x18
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
    uGUITelop();
    virtual ~uGUITelop();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    rGUIMessage* getMessageResource();
    void setMessageResource(rGUIMessage* pRes);
    void setType(u32 uType = 1);
    void setNameNpc(MT_CTSTR msg, u32 uPage);
    void setMessage(MT_CTSTR msg, u32 uPage);
    void setCntSkipChk(f32 fCnt, u32 uPage);
    u32 getMessageIndex();
    void setMessageIndex(u32 n);
    u32 getPageNum();
    u32 getCurrentPage();
    u32 getFinalPageIdx();
    void ejectPage();
private:
    void updateInit();
    void updateWait();
    void updateExit();
    void adjustPositionName();
private:
    DATA mData;  // offset: 0x8c8
    PAGE mPage[64];  // offset: 0x8f0
    rGUI* mpGUIRes;  // offset: 0x10f0
    rGUIMessage* mpMessageResource;  // offset: 0x10f8
    u32 mMessageIndex;  // offset: 0x1100
    bool mReserve;  // offset: 0x1104
    u32 mType;  // offset: 0x1108
    f32 mCntSkip;  // offset: 0x110c
    u32 mCurrentPage;  // offset: 0x1110
public:
    static MyDTI DTI;
    static const u32 PAGE_MAX = 64;
};

inline void* uGUITelop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rGUIMessage* uGUITelop::getMessageResource() {
    return this->mpMessageResource;
}

inline void uGUITelop::setType(u32 uType) {
    this->mType = 1;
}

inline u32 uGUITelop::getMessageIndex() {
    return this->mMessageIndex;
}

inline u32 uGUITelop::getCurrentPage() {
    return this->mCurrentPage;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uGUITelop::adjustPositionName() {
    if (mType == TYPE_FSM) {
        if (mData.mpInstNullD != nullptr && mData.mpInstName != nullptr && mData.mpInstMsg != nullptr && mData.mpObjMsgName != nullptr && mData.mpObjMsgMsg != nullptr) {
            const f32 fOfsX = -12.0f;
            const f32 fOfsY = 0.0f;
            f32 fSizeW = mData.mpObjMsgMsg->getSize().x * 0.5f;
            MtVector4 t0 = mData.mpInstMsg->getPosition();
            t0.x += fOfsX - fSizeW;
            t0.y += fOfsY - mData.mpObjMsgMsg->getMessageHeight();
            mData.mpInstName->setPosition(t0);
            mData.mpInstNullD->setPositionX((mData.mpObjMsgMsg->getSize().x - mData.mpObjMsgMsg->getMessageWidth()) * 0.5f + mData.mpObjMsgName->getMessageWidth() * 0.5f);
        }
    }
}

inline MtAllocator* uGUITelop::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUITelop::DTI);
}

inline void uGUITelop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUITelop::DTI)->memFree(p_addr);
}
