#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "uDDOActorModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cDraw;
class cpSoftBody;
class cpTinyChain;
class rDDOModelMontageEm;
class rDeformWeightMap;

// Declarations
class uDDOActorModelEm;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uDDOActorModelEm : public uDDOActorModel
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
    uDDOActorModelEm();
    virtual ~uDDOActorModelEm();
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
    virtual void setup();  // vtable slot 6
    virtual void createComponent();  // vtable slot 45
    void initEnemy();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setEnemyId(u32 id);
    u32 getEnemyId();
    void setMontageId(s32 id);
    s32 getMontageId();
    void setDDOMontage(rDDOModelMontageEm* pRes);
    rDDOModelMontageEm* getDDOMontage();
    void pauseEquipSoftBody(bool isPause);
private:
    u32 mEnemyId;  // offset: 0x25e0
    s32 mMontageId;  // offset: 0x25e4
    rDDOModelMontageEm* mpDDOMontage;  // offset: 0x25e8
public:
    cpSoftBody* mpSoftBody;  // offset: 0x25f0
    rDeformWeightMap* mprDeformWeightMap;  // offset: 0x25f8
    cpTinyChain* mpTinyChain;  // offset: 0x2600
    bool mSoftBodyPause;  // offset: 0x2608
    bool mSoftBodyPauseOld;  // offset: 0x2609
    bool mChainActive;  // offset: 0x260a
    bool mChainActiveOld;  // offset: 0x260b
    static MyDTI DTI;
};

inline void* uDDOActorModelEm::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uDDOActorModelEm::getEnemyId() {
    return this->mEnemyId;
}

inline s32 uDDOActorModelEm::getMontageId() {
    return this->mMontageId;
}

inline rDDOModelMontageEm* uDDOActorModelEm::getDDOMontage() {
    return this->mpDDOMontage;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpSoftBody.h"

inline MtAllocator* uDDOActorModelEm::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uDDOActorModelEm::DTI);
}

inline void* uDDOActorModelEm::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uDDOActorModelEm::DTI.::MtDTI::getID());
}

inline void uDDOActorModelEm::pauseEquipSoftBody(bool isPause) {
    if (mpSoftBody != nullptr) {
        mpSoftBody->setPause(isPause);
    }
}

inline uDDOActorModelEm::uDDOActorModelEm() : mpSoftBody(nullptr), mprDeformWeightMap(nullptr) {
    mEnemyId = 0;
    mMontageId = -1;
    mpDDOMontage = nullptr;
    mSoftBodyPause = false;
    mSoftBodyPauseOld = false;
    mChainActive = false;
    mChainActiveOld = false;
    createComponent();
}

inline void uDDOActorModelEm::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDDOActorModelEm::DTI)->memFree(p_addr);
}
