#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cEfcHandle.h"
#include "cOcdBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cEfcHandle;
class cHitInfoAfter;

// Declarations
class cOcdEnchant;
class cOcdEnchantEnemy;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cOcdEnchant : public cOcdBase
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
    cOcdEnchant();
    virtual ~cOcdEnchant();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void setup();  // vtable slot 6
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
    virtual void multiInit(bool initFlag);  // vtable slot 12
    virtual void resetParam();  // vtable slot 13
    virtual void update();  // vtable slot 14
    virtual bool isEnableInit() const;  // vtable slot 15
    virtual bool isEnableMove() const;  // vtable slot 16
    virtual bool isEnableFinal() const;  // vtable slot 17
    virtual bool isEnableMoveAfter() const;  // vtable slot 18
    virtual bool isEnableMultiInit() const;  // vtable slot 19
    virtual bool isEnableEndAction() const;  // vtable slot 20
    virtual void updatePtr();  // vtable slot 7
    virtual void updateEfcHandle();  // vtable slot 8
    virtual void callbackDamage(cHitInfoAfter* pHitInfo);  // vtable slot 21
    void setupEnchantBakeWep();
    void resetEnchantBakeWep();
    void callEnchantEffect();
    void resetEffect();
private:
    s32 getElemType();
private:
    MtTypedArray<cEfcHandle> mEfcHandle;  // offset: 0x1e0
public:
    static MyDTI DTI;
};

class cOcdEnchantEnemy : public cOcdBase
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
    cOcdEnchantEnemy();
    virtual ~cOcdEnchantEnemy() {}
    virtual void setup();  // vtable slot 6
    virtual void init(bool initFlag);  // vtable slot 9
    virtual void move();  // vtable slot 10
    virtual void final();  // vtable slot 11
private:
    void initEnchant(bool initFlag);
    void finalEnchant();
    s32 getElemType();
public:
    static MyDTI DTI;
};

inline void* cOcdEnchant::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdEnchant::cOcdEnchant() {
}

inline void* cOcdEnchantEnemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cOcdEnchantEnemy::cOcdEnchantEnemy() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cOcdDamageInfo.h"
#include "cpMrlChangeRequest.h"
#include "uDDOModel.h"
#include "uHuman.h"

inline s32 cOcdEnchant::getElemType() {
    switch (mOcdUID) {
    case nObjCondition::OCD_ENCHANT_FIRE:
        return nDDOGame::ELEMENT_TYPE_FIRE;
    case nObjCondition::OCD_ENCHANT_ICE:
        return nDDOGame::ELEMENT_TYPE_ICE;
    case nObjCondition::OCD_ENCHANT_THUNDER:
        return nDDOGame::ELEMENT_TYPE_THUNDER;
    case nObjCondition::OCD_ENCHANT_HOLY:
        return nDDOGame::ELEMENT_TYPE_HOLY;
    case nObjCondition::OCD_ENCHANT_DARK:
        return nDDOGame::ELEMENT_TYPE_DARK;
    default:
        return nDDOGame::ELEMENT_TYPE_NONE;
    }
}

inline void cOcdEnchant::resetEnchantBakeWep() {
    uHuman* pHm = nullptr;
    if (mpModel->isHuman()) {
        pHm = static_cast<uHuman*>(mpModel);
    }
    if (pHm != nullptr && pHm->isBakeWep()) {
        cpMrlChangeRequest* pCpMrlReq = static_cast<cpMrlChangeRequest*>(pHm->getRootComponent()->find(cpMrlChangeRequest::DTI, true, true));
        if (pCpMrlReq != nullptr) {
            pCpMrlReq->requestResetMaterial();
        }
    }
}

inline s32 cOcdEnchantEnemy::getElemType() {
    switch (mOcdUID) {
    case nObjCondition::OCD_ENCHANT_FIRE:
        return nDDOGame::ELEMENT_TYPE_FIRE;
    case nObjCondition::OCD_ENCHANT_ICE:
        return nDDOGame::ELEMENT_TYPE_ICE;
    case nObjCondition::OCD_ENCHANT_THUNDER:
        return nDDOGame::ELEMENT_TYPE_THUNDER;
    case nObjCondition::OCD_ENCHANT_HOLY:
        return nDDOGame::ELEMENT_TYPE_HOLY;
    case nObjCondition::OCD_ENCHANT_DARK:
        return nDDOGame::ELEMENT_TYPE_DARK;
    default:
        return nDDOGame::ELEMENT_TYPE_NONE;
    }
}

inline void cOcdEnchantEnemy::initEnchant(bool initFlag) {
    if (mpModel == nullptr) {
        return;
    }
    cpMrlChangeRequest* pCpMrlReq = static_cast<cpMrlChangeRequest*>(mpModel->getRootComponent()->find(cpMrlChangeRequest::DTI, true, true));
    if (pCpMrlReq != nullptr) {
        pCpMrlReq->requestEnemyChangeElementMaterial(static_cast<nDDOGame::ELEMENT_TYPE>(getElemType()));
    }
}

inline void* cOcdEnchant::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdEnchant::DTI)->memAlloc(sz, align, ::cOcdEnchant::DTI.::MtDTI::getID());
}

inline void cOcdEnchant::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdEnchant::DTI)->memFree(p_addr);
}

inline void* cOcdEnchantEnemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOcdEnchantEnemy::DTI)->memAlloc(sz, align, ::cOcdEnchantEnemy::DTI.::MtDTI::getID());
}

inline void cOcdEnchantEnemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdEnchantEnemy::DTI)->memFree(p_addr);
}
