#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../generated/shared/nFlag.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cGUIInstAnimation;
class cGUIObjMessage;
class rGUI;

// Declarations
struct HintParam;
class uGUIExHint;

// Type aliases from DWARF
using CheckHintTimingFunc = bool(*)();
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

struct HintParam
{
public:
    nFlag::SYSTEM_FIX_FLAG mSystemFixFlag;  // offset: 0x0
    u32 mMsgId;  // offset: 0x4
    CheckHintTimingFunc mCheckFunc;  // offset: 0x8
};

class uGUIExHint : public uGUIBase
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
    static void Move();
    uGUIExHint();
    virtual ~uGUIExHint();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
private:
    void updateExit();
    void updateInit();
    void updateMain();
    void setMessage(u32 msgId);
    void erase();
    void updateMessage();
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    cGUIInstAnimation* mpINST_msg_hint;  // offset: 0x8d0
    cGUIObjMessage* mpOBJ_msg_hint_m_hint;  // offset: 0x8d8
    u32 mMsgId;  // offset: 0x8e0
    u32 mRequestMsgId;  // offset: 0x8e4
    uGUIBase::cInputGuideMonitor mInputGuideMonitor;  // offset: 0x8e8
public:
    static MyDTI DTI;
private:
    static uGUIExHint* mpInstance;
};

inline void* uGUIExHint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGUIExHint::erase() {
    this->mRequestMsgId = 4;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uGUIExHint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIExHint::DTI)->memAlloc(sz, align, ::uGUIExHint::DTI.::MtDTI::getID());
}

inline uGUIExHint::uGUIExHint() : uGUIBase(0, false), mpGUIRes(nullptr), mpINST_msg_hint(nullptr), mpOBJ_msg_hint_m_hint(nullptr), mMsgId(4), mRequestMsgId(4) {
    mBaseF |= 32u;
    mEndType = 0;
    setArcTag(rArchiveListArray::convTagId("uGUIExHint"), 0, false);
}

inline void uGUIExHint::updateMessage() {
    if (mInputGuideMonitor.checkUpdate() || mRequestMsgId != mMsgId) {
        if (mRequestMsgId <= 3) {
            cGUIUtility::setMessage(mpOBJ_msg_hint_m_hint, getGMDMsg(mRequestMsgId, 0));
        }
        mMsgId = mRequestMsgId;
    }
}

inline void uGUIExHint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIExHint::DTI)->memFree(p_addr);
}
