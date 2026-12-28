#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtMath.h"

// Forward declarations
struct MtFloat3;
class MtGeomConvex;
class MtMatrix;
class MtQuaternion;
class MtVector3;

// Declarations
namespace nChain { struct ChainInfo; }
namespace nChain { struct ColInfo; }
namespace nChain { class CollisionWork; }
namespace nChain { struct JointInfo; }
namespace nChain { struct JointWork; }
namespace nChain { struct chainParam; }
namespace nJointAnimator { struct JA_JOINT_BUFF; }

// Type aliases from DWARF
using f32 = float;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

namespace nChain {
    struct ChainInfo
    {
    public:
        u8 joint_info_num;  // offset: 0x0
        u8 chain_type;  // offset: 0x1
        u16 reserve;  // offset: 0x2
        u32 joint_info_offset;  // offset: 0x4
        u32 reserve1[2];  // offset: 0x8
        f32 grav_scaler;  // offset: 0x10
        f32 time_scaler;  // offset: 0x14
        f32 dump_scaler;  // offset: 0x18
        f32 freserve;  // offset: 0x1c
    };
}  // namespace nChain

namespace nChain {
    struct ColInfo
    {
    public:
        enum COLLISION_SHAPE
        {
            SHAPE_SPHERE = 0,
            SHAPE_CAPSULE = 1,
            SHAPE_AABB = 2,
            SHAPE_OBB = 3,
        };
        enum COLLISION_ATTRIBUTE
        {
            COL_ATTR_ATTACHED = 1,
        };
        enum
        {
            NO_REF_PAIRJOINT = 4095,
        };
    public:
        u32 attr;  // offset: 0x0
        u16 ref_joint_no;  // offset: 0x4
        u16 pair_joint_no;  // offset: 0x6
        u8 shape;  // offset: 0x8
        u8 reserve[3];  // offset: 0x9
        f32 reserve1;  // offset: 0xc
        MtFloat3 position;  // offset: 0x10
        u32 id;  // offset: 0x1c
        MtFloat3 extent;  // offset: 0x20
        f32 radius;  // offset: 0x2c
        MtFloat3 angle;  // offset: 0x30
        f32 reserve2;  // offset: 0x3c
    };
}  // namespace nChain

namespace nChain {
    class CollisionWork
    {
    public:
        CollisionWork();
        ~CollisionWork();
    public:
        u32 mAttr;  // offset: 0x0
        u32 mShape;  // offset: 0x4
        MtVector3 mScale;  // offset: 0x10
        MtMatrix mMat;  // offset: 0x20
        MtMatrix mFinalMat;  // offset: 0x60
        MtQuaternion mTargetQuat;  // offset: 0xa0
        MtQuaternion mQuat;  // offset: 0xb0
        MtQuaternion mBaseQuat;  // offset: 0xc0
        MtVector3 mTargetPos;  // offset: 0xd0
        MtVector3 mPos;  // offset: 0xe0
        MtVector3 mBasePos;  // offset: 0xf0
        f32 mSolveCtr;  // offset: 0x100
        f32 mSolveDelta;  // offset: 0x104
        MtVector3 mDeltaSpeed;  // offset: 0x110
        MtGeomConvex* mpGeomConvex;  // offset: 0x120
    };
}  // namespace nChain

namespace nChain {
    struct JointInfo
    {
    public:
        enum JOINT_ATTRIBUTE
        {
            JOINT_ATTR_CONSTRAINT = 1,
            JOINT_ATTR_ATTACHED = 2,
            JOINT_ATTR_NOROTATE = 4,
        };
        enum JOINT_COL_SHAPE
        {
            JOINT_COL_SPHERE = 1,
            JOINT_COL_CAPSULE = 2,
        };
    public:
        u32 attr;  // offset: 0x0
        u16 ref_joint_no;  // offset: 0x4
        u8 node_num;  // offset: 0x6
        u8 reserve0;  // offset: 0x7
        u32 reserve1[2];  // offset: 0x8
        MtFloat3 min_angle;  // offset: 0x10
        f32 spring_coef;  // offset: 0x1c
        MtFloat3 max_angle;  // offset: 0x20
        f32 dumping_coef;  // offset: 0x2c
        f32 mass;  // offset: 0x30
        u8 restrict_flag;  // offset: 0x34
        u8 col_shape;  // offset: 0x35
        u8 reserve2[2];  // offset: 0x36
        f32 col_radius;  // offset: 0x38
        f32 air_regist;  // offset: 0x3c
        u8 node_joint_no[4];  // offset: 0x40
        f32 friction;  // offset: 0x44
        f32 soft_coef;  // offset: 0x48
        f32 bend_regist;  // offset: 0x4c
        u32 reserve[3];  // offset: 0x50
    };
}  // namespace nChain

namespace nChain {
    struct JointWork
    {
    public:
        enum
        {
            JOINT_ROOT = 1,
            JOINT_LEAF = 2,
            NODE_PARENT = 4,
            NODE_NEIGHBOR = 8,
            NODE_CHILD = 16,
        };
    public:
        MtMatrix mWorldMat;  // offset: 0x0
        MtQuaternion mQuat;  // offset: 0x40
        MtVector3 mSpeed;  // offset: 0x50
        MtVector3 mPos;  // offset: 0x60
        MtVector3 mOldPos;  // offset: 0x70
        MtVector3 mForce;  // offset: 0x80
        MtVector3 mExForce;  // offset: 0x90
        MtVector3 mRandomExForce;  // offset: 0xa0
        MtVector3 mJointVec[4];  // offset: 0xb0
        f32 mLength[4];  // offset: 0xf0
        f32 mOrgLength[4];  // offset: 0x100
        u32 mNodeJointWorkIdx[4];  // offset: 0x110
        u32 mNodeAttr[4];  // offset: 0x120
        u32 mJointAttr;  // offset: 0x130
        u32 mRefJointNo;  // offset: 0x134
        u32 padding[2];  // offset: 0x138
    };
}  // namespace nChain

namespace nChain {
    struct chainParam
    {
    public:
        u32 mChainInfoNum;  // offset: 0x0
        u32 mColInfoNum;  // offset: 0x4
        f32 mBaseDelta;  // offset: 0x8
        f32 mSolveDelta;  // offset: 0xc
        f32 mGravity;  // offset: 0x10
        f32 mSpeedDump;  // offset: 0x14
        u32 mSolve;  // offset: 0x18
        bool mTransApplyWorld;  // offset: 0x1c
        bool mExforceFlag;  // offset: 0x1d
        bool mExforceApplyWorld;  // offset: 0x1e
        bool mRandomDumpingFlag;  // offset: 0x1f
        f32 mMotionBlendRatio;  // offset: 0x20
        MtVector3 mRandomExforce;  // offset: 0x30
        MtVector3 mConstantExforce;  // offset: 0x40
        f32 mRandomForceStep;  // offset: 0x50
        f32 mRandomForceTheta;  // offset: 0x54
        f32 mRandomCtr;  // offset: 0x58
        f32 mTimeScale;  // offset: 0x5c
        f32 mLooseRange;  // offset: 0x60
        f32 mBendRegistRatio;  // offset: 0x64
        u32 mStabilizeCtr;  // offset: 0x68
        MtVector3 mOldWorldPos;  // offset: 0x70
        MtVector3 mTransDiffVector;  // offset: 0x80
        MtMatrix mRotMat;  // offset: 0x90
        MtGeomConvex* mpColliderGeoms[8];  // offset: 0xd0
        u32 mIntersectedColliderNum;  // offset: 0x110
    };
}  // namespace nChain

namespace nJointAnimator {
    struct JA_JOINT_BUFF
    {
    public:
        MtMatrix joint_wmat;  // offset: 0x0
        MtVector3 joint_scale;  // offset: 0x40
        MtQuaternion joint_quat;  // offset: 0x50
        MtVector3 joint_trans;  // offset: 0x60
    };
}  // namespace nJointAnimator

inline nChain::CollisionWork::CollisionWork() : mpGeomConvex(nullptr) {
}

inline nChain::CollisionWork::~CollisionWork() {
    // unproven
    if (mpGeomConvex != nullptr) {
        delete mpGeomConvex;
        mpGeomConvex = nullptr;
    }
}
