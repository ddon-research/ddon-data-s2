#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjPolygon;
class rGUI;

// Declarations
class uGUIPopBuffBonus;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIPopBuffBonus : public uGUIBase
{
public:
    class MyDTI;
    struct stMain;
    struct stBonusItem;
    struct stVar;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stBonusItem
    {
    public:
        stBonusItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIObjMessage* mpObjMsgBonus;  // offset: 0x10
        cGUIObjMessage* mpObjMsgExp;  // offset: 0x18
        cGUIObjPolygon* mpObjPolyLine;  // offset: 0x20
    };
public:
    struct stVar
    {
    public:
        stVar();
    public:
        s32 mBaseSize;  // offset: 0x0
        s32 mOneLineOffset;  // offset: 0x4
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        uGUIPopBuffBonus::stBonusItem mItem[6];  // offset: 0x8
        u32 mCurrent;  // offset: 0xf8
        s32 mHeight;  // offset: 0xfc
        s32 mHeightMax;  // offset: 0x100
        f32 mTimer;  // offset: 0x104
        f32 mLineBasePos;  // offset: 0x108
        bool mIsChangePage;  // offset: 0x10c
        static const u32 item_num = 6;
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
    uGUIPopBuffBonus();
    virtual ~uGUIPopBuffBonus();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
private:
    void updateWait();
    void updateExit();
    void setupItem();
    MT_CTSTR getBuffInfo(u32 id);
    bool setupBonusPos(stBonusItem& bonus);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    stMain mMain;  // offset: 0x8d0
    stVar mVar;  // offset: 0x9e0
public:
    static MyDTI DTI;
};

inline void* uGUIPopBuffBonus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPopBuffBonus::stVar::stVar() {
    this->mBaseSize = 0;
    this->mOneLineOffset = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline uGUIPopBuffBonus::stBonusItem::stBonusItem() : mpInstNull(nullptr), mpInstAnim(nullptr), mpObjMsgBonus(nullptr), mpObjMsgExp(nullptr), mpObjPolyLine(nullptr) {
}

inline uGUIPopBuffBonus::stMain::stMain() : mpInstNull(nullptr), mCurrent(0u), mHeight(0), mHeightMax(0), mTimer(0.0f), mLineBasePos(0.0f), mIsChangePage(false) {
}

inline MtAllocator* uGUIPopBuffBonus::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIPopBuffBonus::DTI);
}

inline void uGUIPopBuffBonus::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPopBuffBonus::DTI)->memFree(p_addr);
}
