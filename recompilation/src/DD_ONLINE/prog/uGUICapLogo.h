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
class rGUI;

// Declarations
class uGUICapLogo;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUICapLogo : public uGUIBase
{
public:
    class MyDTI;
    struct stFlowData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stFlowData
    {
    public:
        u32 startFlowId;  // offset: 0x0
        u32 endFlowId;  // offset: 0x4
        u32 skipEventNo;  // offset: 0x8
        u32 eventNo;  // offset: 0xc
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
    uGUICapLogo();
    virtual ~uGUICapLogo();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void callbackFlowEvent(u32 flowID, u32 eventNo);  // vtable slot 35
private:
    void updateInit();
    void updateWait();
    void updateExit();
    u32 evCtrlDecide(cControl::Message* msg);
    void skipFadeOut();
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    cControl* mpCtrl;  // offset: 0x8d0
    f32 mAlpha;  // offset: 0x8d8
    u32 mFlowSwitch;  // offset: 0x8dc
    bool mSkip;  // offset: 0x8e0
    u32 mNextFlow;  // offset: 0x8e4
    u32 mOldFlow;  // offset: 0x8e8
    bool mSkipEnable;  // offset: 0x8ec
public:
    static MyDTI DTI;
    static const stFlowData flowTbl[];
};

inline void* uGUICapLogo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uGUICapLogo::skipFadeOut() {
    if (mSkip) {
        mAlpha += -0.2f;
        if (mAlpha < 0.0f) {
            ++mNextFlow;
            mAlpha = 0.0f;
        }
        if (getInstNull()) {
            getInstNull()->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlpha));
        }
    }
}

inline MtAllocator* uGUICapLogo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUICapLogo::DTI);
}

inline void uGUICapLogo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICapLogo::DTI)->memFree(p_addr);
}
