#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "cpChain.h"
#include "nJointAnimator.h"
#include "sCollision.h"
#include "uJointAnimator.h"

// Forward declarations
class MtAllocator;
struct MtContact;
class MtDTI;
class MtGeomAABB;
class MtGeomConvex;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cDraw;
class cpChain;
namespace nChain { struct ChainInfo; }
namespace nChain { struct ColInfo; }
namespace nChain { class CollisionWork; }
namespace nChain { struct JointWork; }
namespace nChain { struct chainParam; }
class rChain;
class rChainCol;
class uModel;

// Declarations
class uChain;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uChain : public uJointAnimator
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
    uChain();
    virtual ~uChain();
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    uModel* getChainModel();
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    void setChainModel(uModel*);
    void setChainResource(rChain* pResource);
    rChain* getChainResource();
    nChain::ChainInfo* getChainInfo(u32 no);
    nChain::JointWork* getJointWork(u32 no);
    void createChainResource();
    void reset();
    void stabilize(u32 wait_cnt);
    void stabilizeForDemo(u32 wait_cnt);
    uModel* getCollisionModel();
    void setCollisionModel(uModel*);
    void setColResource(rChainCol* pResource);
    rChainCol* getColResource();
    void createColResource();
    nChain::ColInfo* getColInfo(u32 no);
    s32 getHitCollisionID();
    MtMatrix getColJointWMat(u8);
    MtVector3 getColJointWPos(u8);
    void enableColliderCollision();
    void disableColliderCollision();
    void setColliderCollision(bool flag);
    bool getColliderCollision();
    void enableScrCollision();
    void disableScrCollision();
protected:
    bool updateStatus();
    void setupJointWork();
    void chainMove(u32 chain_no);
    void applySpring(u32 chain_no);
    void restrictAngle(u32 chain_no);
    void updateWorldMatrix(u32 chain_no);
    void setupCollisionWork();
    void setCollisionDelta();
    void update2FinalCollision();
    void resetCollision();
    void updateCollision();
    void applyCollision(u32 chain_no);
    void applyColliderCollision(u32 chain_no);
    void applyChainCollision(u32 chain_no);
    void applyScrCollision(u32 chain_no);
    void applySpringChainType(u32 chain_no);
    void applySpringShakeType(u32 chain_no);
    void updateBoundingAABB();
    void colliderContactCallback(sCollision::CALLBACK_MODE mode, sCollision::Node* pThisNode, sCollision::Node* pNode, MtContact* pContact, u32 param, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool Hited);
    virtual void callChainMove();  // vtable slot 28
    bool isActiveColEnable();
    virtual void writeBackWMat();  // vtable slot 27
protected:
    rChain* mpChain;  // offset: 0x98
    u32 mChainTimeStamp;  // offset: 0xa0
    nChain::JointWork* * mpJointWork;  // offset: 0xa8
    nChain::chainParam mCP;  // offset: 0xb0
    bool mScrCollision;  // offset: 0x1d0
    bool mColliderCollision;  // offset: 0x1d1
    u32 mSbcType;  // offset: 0x1d4
    u32 mSbcFilter;  // offset: 0x1d8
    sCollision::PreTraverseInfo mPreTraverseInfo;  // offset: 0x1e0
    u32 mColliderType;  // offset: 0x1f0
    u32 mColliderFilter;  // offset: 0x1f4
    uModel* mpColModel;  // offset: 0x1f8
    uModel* mpColModelOld;  // offset: 0x200
    rChainCol* mpCollision;  // offset: 0x208
    u32 mColTimeStamp;  // offset: 0x210
    nChain::CollisionWork* mpCollisionWork;  // offset: 0x218
    bool mStaticColEnable;  // offset: 0x220
    s32 mHitCollisionID;  // offset: 0x224
    MtGeomAABB mBoundingAABB;  // offset: 0x230
    MtMatrix* mpColJointWMat;  // offset: 0x260
    u8 mpColJointNoTag[256];  // offset: 0x268
    sCollision::Node* mpColliderNode;  // offset: 0x368
    MtGeomConvex* mpColliderGeoms[8];  // offset: 0x370
    u32 mIntersectedColliderNum;  // offset: 0x3b0
    cpChain mChainJob;  // offset: 0x3c0
public:
    static MyDTI DTI;
};

inline void* uChain::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rChain* uChain::getChainResource() {
    return this->mpChain;
}

inline rChainCol* uChain::getColResource() {
    return this->mpCollision;
}

inline bool uChain::getColliderCollision() {
    return this->mColliderCollision;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uChain::getAllocator() {
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void* uChain::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uChain::DTI)->memAlloc(sz, align, ::uChain::DTI.::MtDTI::mID);
}

inline void uChain::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uChain::DTI)->memFree(p_addr);
}
