#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "cCoprocessor.h"

// Forward declarations
class MtGeomConvex;
class MtMatrix;
class MtVector3;
namespace nChain { struct ChainInfo; }
namespace nChain { struct ColInfo; }
namespace nChain { class CollisionWork; }
namespace nChain { struct JointInfo; }
namespace nChain { struct JointWork; }
namespace nChain { struct chainParam; }
namespace nJointAnimator { struct JA_JOINT_BUFF; }

// Declarations
class cpChain;

// Type aliases from DWARF
using s32 = int;
using u32 = unsigned int;
using u8 = unsigned char;

class alignas(16) cpChain : public CoprocessorObject
{
public:
    cpChain();
    virtual ~cpChain() {}
    virtual void initialize();  // vtable slot 6
    virtual void update();  // vtable slot 7
    virtual void finalize();  // vtable slot 8
protected:
    void allUpdate();
    void applySpring();
    void applySpringChainType();
    void applySpringShakeType();
    void restrictAngle();
    void updateCollision();
    void applyChainCollision();
    void updateWorldMatrix();
    nChain::ChainInfo* getChainInfo();
    nChain::JointInfo* getJointInfo(nChain::ChainInfo* chain_info);
    nChain::JointWork* getJointWork();
    nChain::ColInfo* getColInfo(u32 col_no);
    MtVector3 getOrgJointWPosFromNo(u32 no);
    MtMatrix getOrgJointWMatFromNo(u32 no);
    MtMatrix getJointWMatFromNo(u32 no);
    void setJointWMatByNo(u32 no, MtMatrix& mat);
    void setJointWPosByNo(u32 no, MtVector3& pos);
    bool isActiveColEnable();
    void getCollisionGeom();
protected:
    u32 mPhase;  // offset: 0xef0
    bool mActiveColEnable;  // offset: 0xef4
    bool mStaticColEnable;  // offset: 0xef5
    s32 mHitCollisionID;  // offset: 0xef8
    s32 mJointNum;  // offset: 0xefc
    u32 mIntersectedColliderNum;  // offset: 0xf00
    nChain::chainParam* mpCP;  // offset: 0xf08
    nChain::ChainInfo* mpChainInfo;  // offset: 0xf10
    nChain::JointWork* mpJointWork;  // offset: 0xf18
    u8* mpJointNoTag;  // offset: 0xf20
    nJointAnimator::JA_JOINT_BUFF* mpCloneBuff;  // offset: 0xf28
    nJointAnimator::JA_JOINT_BUFF* mpWBBuff;  // offset: 0xf30
    nChain::ColInfo* mpColInfo;  // offset: 0xf38
    nChain::CollisionWork* mpCollisionWork;  // offset: 0xf40
    MtGeomConvex* * mpGeomConvex;  // offset: 0xf48
};

inline cpChain::cpChain() {
    // unproven
}
