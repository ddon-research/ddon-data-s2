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

// Declarations
class cpContentsEnemy;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpContentsEnemy : public cpComponent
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
    virtual void move();  // vtable slot 7
    cpContentsEnemy();
    virtual ~cpContentsEnemy();
    void onBaphometFoundationAction();
    void offBaphometFoundationAction();
    bool getBaphometFoundationAction();
private:
    void moveBaphmetEXM();
protected:
    u32 mOldBuffLevel;  // offset: 0x50
    bool mFlgBaphometFoundationAction;  // offset: 0x54
    bool mIsDivideSetupOld;  // offset: 0x55
public:
    static MyDTI DTI;
};

inline void* cpContentsEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cpContentsEnemy::onBaphometFoundationAction() {
    this->mFlgBaphometFoundationAction = true;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpActionManager.h"
#include "uEnemy.h"

inline void cpContentsEnemy::moveBaphmetEXM() {
    if (!mFlgBaphometFoundationAction) {
        return;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(getOwner());
    if (pEnemy == nullptr) {
        return;
    }
    if (pEnemy->getEnemyID() == 0x20601 && pEnemy->getActMgrPtr() != nullptr) {
        u32 act_no = pEnemy->getActMgrPtr()->getActionNo();
        if (act_no == 4261) {
            mFlgBaphometFoundationAction = false;
        }
    }
}

inline MtAllocator* cpContentsEnemy::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpContentsEnemy::DTI);
}

inline void cpContentsEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpContentsEnemy::DTI)->memFree(p_addr);
}
