#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cControl;
class cGUIInstAnimation;
class cTalkStatePawnExpeditionReward;
class rGUI;
class rSoundRequest;

// Declarations
class uGUIPawnExpeditionResult;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIPawnExpeditionResult : public uGUIBase
{
    friend class cTalkStatePawnExpeditionReward;
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_IN = 1,
        FLOW_WAIT = 2,
        FLOW_OUT = 3,
        FLOW_END = 4,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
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
    uGUIPawnExpeditionResult();
    virtual ~uGUIPawnExpeditionResult();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    void setSpotId(u32 spot_id);
private:
    void setFlowId(u32 flow_id);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void setupIn();
    void updateIn();
    void setupWait();
    void updateWait();
    void setupOut();
    void updateOut();
    void eventDecide();
    u32 evCtrlDecide(cControl::Message* msg);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rSoundRequest* mpSndRes;  // offset: 0x8d0
    u32 mFlowId;  // offset: 0x8d8
    u32 mSpotId;  // offset: 0x8dc
    cGUIInstAnimation* mpInstAnim;  // offset: 0x8e0
    f32 mFrameCounter;  // offset: 0x8e8
    cControl* mpDecideCtrl;  // offset: 0x8f0
public:
    static MyDTI DTI;
};

inline void* uGUIPawnExpeditionResult::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGUIPawnExpeditionResult::setSpotId(u32 spot_id) {
    this->mSpotId = spot_id;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/uGUI.h"

inline MtAllocator* uGUIPawnExpeditionResult::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIPawnExpeditionResult::DTI);
}

inline void uGUIPawnExpeditionResult::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPawnExpeditionResult::DTI)->memFree(p_addr);
}

inline void uGUIPawnExpeditionResult::updateIn() {
    if (!this->::uGUI::isEndAnimation(static_cast<cGUIInstance*>(this->mpInstAnim))) {
        return;
    }
    this->mFlowId = 2;
    if (this->mpDecideCtrl != nullptr) {
        this->mpDecideCtrl->mCtrlF = this->mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    this->mFrameCounter = (::sMain::mpInstance)->mFps * 3.0f;
}
