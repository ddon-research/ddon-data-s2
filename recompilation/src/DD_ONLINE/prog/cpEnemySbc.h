#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpComponent.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cOmControl;
class uEnemy;

// Declarations
class cpEnemySbc;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpEnemySbc : public cpComponent
{
public:
    enum ENEMY_SBC_TYPE
    {
        SBC_TYPE_INVALID = 0,
        SBC_TYPE_TARASUKU = 1,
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
    cpEnemySbc();
    virtual ~cpEnemySbc();
    virtual void setup();  // vtable slot 6
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void kill();  // vtable slot 8
    virtual void updatePtr();  // vtable slot 9
    virtual void update();  // vtable slot 15
    void setEnemySbcType(ENEMY_SBC_TYPE sbcType);
    void setEnemySbc(bool flag);
    void setSbcPosAngle(MtVector3& pos, MtVector3& angle);
    void setTarasukSBCPartsOff();
    bool getIsSetSbc() const;
    bool isSbcActive(u32 partsNo);
protected:
    ENEMY_SBC_TYPE mSbcType;  // offset: 0x50
    cOmControl* mpOmCtrl;  // offset: 0x58
    uEnemy* mpEnemy;  // offset: 0x60
    bool mIsSetSbc;  // offset: 0x68
public:
    static MyDTI DTI;
};

inline void* cpEnemySbc::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool cpEnemySbc::getIsSetSbc() const {
    return this->mIsSetSbc;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cpEnemySbc::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpEnemySbc::DTI);
}

inline void cpEnemySbc::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpEnemySbc::DTI)->memFree(p_addr);
}
