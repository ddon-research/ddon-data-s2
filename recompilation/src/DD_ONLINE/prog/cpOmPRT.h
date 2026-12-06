#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpOmComponent.h"
#include "../../generated/shared/nDDOModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cEfcHandle;
class uDDOModel;

// Declarations
class cpOmPRT;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cpOmPRT : public cpOmBase
{
public:
    enum
    {
        RNO_WAIT = 0,
        RNO_SELECT_LEADER_BOOT = 1,
        RNO_SELECT_LEADER_READY = 2,
        RNO_SELECT_LEADER_READY_CANCEL = 3,
        RNO_SELECT_LEADER_GO = 4,
        RNO_SELECT_LEADER_GO2 = 5,
        RNO_SELECT_READY = 6,
        RNO_SELECT_READY_CANCEL = 7,
    };
    enum
    {
        MES_TYPE_TIMER = 0,
        MES_TYPE_SELECT = 1,
    };
    enum
    {
        SELECT_YES = 0,
        SELECT_NO = 1,
        SELECT_START = 0,
        SELECT_RESET = 1,
        SELECT_CANCEL = 2,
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
    cpOmPRT();
    virtual ~cpOmPRT();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void updateEfcHandle();  // vtable slot 10
    void reqMessage(u32 text);
    void reqSelectDialog(u32 text, u32 defPos);
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    bool chkBattleState();
public:
    u8 mMesType;  // offset: 0xf0
    f32 mMesTimer;  // offset: 0xf4
    cEfcHandle* mpEfcHandle;  // offset: 0xf8
    u32 mRno;  // offset: 0x100
    u32 mQuestNo;  // offset: 0x104
    bool mIsReadyAll;  // offset: 0x108
    bool mIsReady;  // offset: 0x109
    static MyDTI DTI;
};

inline void* cpOmPRT::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cpOmPRT::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmPRT::DTI);
}

inline void cpOmPRT::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmPRT::DTI)->memFree(p_addr);
}
