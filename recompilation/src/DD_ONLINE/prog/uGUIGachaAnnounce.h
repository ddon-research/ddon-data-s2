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
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjColorAdjust;
class cGUIObjMessage;
class cGUIObjPolygon;
class cGUIObjTexture;
class cGUIObjTextureSet;
class rEffectProvider;
class rGUI;
class rSoundRequest;
class uGUIEventSkip;
class uScreenSpace;

// Declarations
class uGUIGachaAnnounce;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIGachaAnnounce : public uGUIBase
{
public:
    enum
    {
        SELECT_NONE = 0,
        SELECT_DECIDE = 1,
        SELECT_CANCEL = 2,
    };
    enum ANNOUNCE_RANK
    {
        RANK_S = 0,
        RANK_A = 1,
        RANK_B = 2,
        RANK_C = 3,
        RANK_D = 4,
        RANK_NUM = 5,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_START = 67,
    };
public:
    class MyDTI;
    struct stMain;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIInstAnimation* mpInstAnmAnnounce;  // offset: 0x0
        cGUIInstNull* mpInstNullIcon;  // offset: 0x8
        cGUIObjMessage* mpObjMsgItem;  // offset: 0x10
        cGUIObjTextureSet* mpObjTexSetRank[5];  // offset: 0x18
        cGUIObjTextureSet* mpObjTexSetItem[5];  // offset: 0x40
        cGUIObjTexture* mpObjTexRank;  // offset: 0x68
        cGUIObjTexture* mpObjTexCntrl;  // offset: 0x70
        cGUIObjPolygon* mpObjMouseover;  // offset: 0x78
        cGUIObjColorAdjust* mpObjColorAdjust;  // offset: 0x80
        uGUIBase::cReferenceUIIconItem mIcon;  // offset: 0x90
        u32 mRank;  // offset: 0x210
        f32 mEffectCallFrameOffset[5];  // offset: 0x214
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
    uGUIGachaAnnounce();
    virtual ~uGUIGachaAnnounce();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    virtual void moveAfter();  // vtable slot 10
    bool isDecide();
    void clearButton();
    void setupItem();
    void start();
    void setBox(bool flag);
private:
    void updateInit();
    void updateWait();
    void updateExit();
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void init();
    void evDecide();
    void evStart();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlStart(cControl::Message* msg);
    s32 getCtrlPos(cControl*);
    void callEffect(u32 element_no);
    void hideEffect();
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    cGUIInstNull* mpInstNull;  // offset: 0x8d0
    rSoundRequest* mpSeRes;  // offset: 0x8d8
    rEffectProvider* mpEffectRes;  // offset: 0x8e0
    cControl* mpButtonCtrl;  // offset: 0x8e8
    stMain mMain;  // offset: 0x8f0
    uGUIEventSkip* mpGUISkip;  // offset: 0xb20
    uScreenSpace* mpScreenSpace;  // offset: 0xb28
    uGUIBase::cReferenceUIBtnGuide mBtnGuide;  // offset: 0xb30
    u32 mSelectResult;  // offset: 0xbc8
    u32 mOldFlowId;  // offset: 0xbcc
    u32 mGetItemNum;  // offset: 0xbd0
    u32 mAnnounceItemNum;  // offset: 0xbd4
    bool mIsCallingEffect;  // offset: 0xbd8
    bool mBox;  // offset: 0xbd9
public:
    static MyDTI DTI;
};

inline void* uGUIGachaAnnounce::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGUIGachaAnnounce::evStart() {
    this->::uGUIBase::mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGachaAnnounce::updateExit);
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline uGUIGachaAnnounce::stMain::stMain() : mpInstAnmAnnounce(nullptr), mpInstNullIcon(nullptr), mpObjMsgItem(nullptr), mpObjTexRank(nullptr), mpObjTexCntrl(nullptr), mpObjMouseover(nullptr), mpObjColorAdjust(nullptr) {
    for (u32 i = 0; i < 5; ++i) {
        mpObjTexSetItem[i] = nullptr;
    }
    for (u32 i = 0; i < 5; ++i) {
        mpObjTexSetRank[i] = nullptr;
    }
    for (u32 i = 0; i < 5; ++i) {
        mEffectCallFrameOffset[i] = 0.0f;
    }
    mRank = 0;
}

inline MtAllocator* uGUIGachaAnnounce::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIGachaAnnounce::DTI);
}

inline void uGUIGachaAnnounce::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIGachaAnnounce::DTI)->memFree(p_addr);
}
