#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "cpChain.h"
#include "nJointAnimator.h"
#include "sCollision.h"
#include "uConstraint.h"
#include "uModel.h"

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
class cResource;
class cTrans;
class cpChain;
namespace nChain { struct ChainInfo; }
namespace nChain { struct ColInfo; }
namespace nChain { class CollisionWork; }
namespace nChain { struct JointInfo; }
namespace nChain { struct JointWork; }
namespace nChain { struct chainParam; }
namespace nJointAnimator { struct JA_JOINT_BUFF; }
class rChain;
class rChainCol;
class uModel;

// Declarations
class uCnsChain;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uCnsChain : public uConstraint
{
public:
    class MyDTI;
    class cCnsChild;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cCnsChild : public uConstraint
    {
    public:
        enum ATTR
        {
            ATTR_NOROTATE = 1,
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
        cCnsChild();
        virtual ~cCnsChild() {}
        virtual void createProperty(MtPropertyList& s) {}  // vtable slot 4
        virtual void setup() {}  // vtable slot 6
        virtual void moveAfter() {}  // vtable slot 10
        virtual void draw(cDraw* pDraw) {}  // vtable slot 12
        virtual void adjust(uModel::Joint* pjnt, uModel* pmod);  // vtable slot 29
        virtual void setResource(cResource* pRes) {}  // vtable slot 32
        virtual cResource* getResource();  // vtable slot 33
        virtual u32 getDependentJointNum();  // vtable slot 26
        virtual uModel::Joint* getDependentJoint(u32 idx);  // vtable slot 27
    public:
        uCnsChain* mpChain;  // offset: 0x98
        u32 mIndex;  // offset: 0xa0
        u32 mAttr;  // offset: 0xa4
        static MyDTI DTI;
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
    uCnsChain();
    virtual ~uCnsChain();
    virtual void setup() {}  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void sync() {}  // vtable slot 11
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual void trans(cTrans* ptrans) {}  // vtable slot 39
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool isForcedInvalid();
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
    void updateJoint();
    void updateAllJoint();
protected:
    void releaseBuffer();
    virtual uModel* getModel();  // vtable slot 34
    void setupJointBuff(uModel* ref_model);
    virtual void blendRotationByWMat();  // vtable slot 40
    virtual void blendRotationByQuat();  // vtable slot 41
    u8 getJointIndex(u32);
    MtMatrix getOrgJointWMatFromIndex(u32);
    MtVector3 getOrgJointWPosFromIndex(u32);
    MtMatrix getOrgJointWMatFromNo(u32 no);
    MtVector3 getOrgJointWPosFromNo(u32 no);
    MtMatrix getJointWMatFromIndex(u32);
    MtVector3 getJointWPosFromIndex(u32);
    MtMatrix getJointWMatFromNo(u32 no);
    MtVector3 getJointWPosFromNo(u32);
    void setJointWMatByIndex(u32, MtMatrix&);
    void setJointWPosByIndex(u32, MtVector3&);
    void setJointWMatByNo(u32 no, MtMatrix& mat);
    void setJointWPosByNo(u32 no, MtVector3& pos);
public:
    virtual void setModel(uModel* pModel);  // vtable slot 35
    uModel* getChainModel();
    void setChainModel(uModel*);
    void setChainResource(rChain* pResource);
    rChain* getChainResource();
    nChain::ChainInfo* getChainInfo(u32 no);
    nChain::JointWork* getJointWork(u32 no);
    nChain::JointInfo* getJointInfo(nChain::ChainInfo* chain_info);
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
    virtual void callChainMove();  // vtable slot 42
    bool isActiveColEnable();
    virtual void writeBackWMat();  // vtable slot 43
public:
    virtual void setPri(u32 pri);  // vtable slot 28
    virtual void update();  // vtable slot 30
    virtual void remove();  // vtable slot 31
    virtual void adjust(uModel::Joint*, uModel*) {}  // vtable slot 29
    virtual cResource* getResource();  // vtable slot 33
protected:
    uModel::Joint* getDependJoint(u32 idx);
    void setupConstraint();
    void deleteConstraint();
    void adjustCall(u32 idx, u32 attr);
    void chain();
    cCnsChild* getConstraint(u32);
    void setConstraint(cCnsChild*, u32);
    u32 getConstraintNum();
    void setConstraintNum(u32);
protected:
    uModel* mpModelOld;  // offset: 0x98
    f32 mBlendRatio;  // offset: 0xa0
    nJointAnimator::JA_JOINT_BUFF* mpCloneBuff;  // offset: 0xa8
    nJointAnimator::JA_JOINT_BUFF* mpWBBuff;  // offset: 0xb0
    u32 mJointNum;  // offset: 0xb8
    u8* mpJointNoTag;  // offset: 0xc0
    MtMatrix* mpJointBaseMatrix;  // offset: 0xc8
    MtMatrix* mpJointInvBaseMatrix;  // offset: 0xd0
    bool mAvailable;  // offset: 0xd8
    bool mForcedInvalid;  // offset: 0xd9
    rChain* mpChain;  // offset: 0xe0
    u32 mChainTimeStamp;  // offset: 0xe8
    nChain::JointWork* * mpJointWork;  // offset: 0xf0
    nChain::chainParam mCP;  // offset: 0x100
    bool mScrCollision;  // offset: 0x220
    bool mColliderCollision;  // offset: 0x221
    u32 mSbcType;  // offset: 0x224
    u32 mSbcFilter;  // offset: 0x228
    sCollision::PreTraverseInfo mPreTraverseInfo;  // offset: 0x230
    u32 mColliderType;  // offset: 0x240
    u32 mColliderFilter;  // offset: 0x244
    uModel* mpColModel;  // offset: 0x248
    uModel* mpColModelOld;  // offset: 0x250
    rChainCol* mpCollision;  // offset: 0x258
    u32 mColTimeStamp;  // offset: 0x260
    nChain::CollisionWork* mpCollisionWork;  // offset: 0x268
    bool mStaticColEnable;  // offset: 0x270
    s32 mHitCollisionID;  // offset: 0x274
    MtGeomAABB mBoundingAABB;  // offset: 0x280
    MtMatrix* mpColJointWMat;  // offset: 0x2b0
    u8 mpColJointNoTag[256];  // offset: 0x2b8
    sCollision::Node* mpColliderNode;  // offset: 0x3b8
    MtGeomConvex* mpColliderGeoms[8];  // offset: 0x3c0
    u32 mIntersectedColliderNum;  // offset: 0x400
    cpChain mChainJob;  // offset: 0x410
    cCnsChild* * mppCnsChildlen;  // offset: 0x1360
    bool mAdjustFirst;  // offset: 0x1368
    u32 mCnsNum;  // offset: 0x136c
    u8* mpDependJoints;  // offset: 0x1370
    u32 mDependJointNum;  // offset: 0x1378
    bool mCalcJoints[256];  // offset: 0x137c
public:
    static MyDTI DTI;
    static const u32 MAX_JOINT = 256;
    static const u32 NULL_JOINT = 255;
};

inline void* uCnsChain::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rChain* uCnsChain::getChainResource() {
    return this->mpChain;
}

inline rChainCol* uCnsChain::getColResource() {
    return this->mpCollision;
}

inline bool uCnsChain::getColliderCollision() {
    return this->mColliderCollision;
}

inline void* uCnsChain::cCnsChild::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uCnsChain::getAllocator() {
    return MtMemoryAllocator::getAllocator(DTI);
}

inline uCnsChain::cCnsChild::cCnsChild() {
    // unproven
}

inline MtAllocator* uCnsChain::cCnsChild::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCnsChain::cCnsChild::DTI);
}

inline void* uCnsChain::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uCnsChain::DTI)->memAlloc(sz, align, ::uCnsChain::DTI.::MtDTI::mID);
}

inline void uCnsChain::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsChain::DTI)->memFree(p_addr);
}

inline void uCnsChain::cCnsChild::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsChain::cCnsChild::DTI)->memFree(p_addr);
}
