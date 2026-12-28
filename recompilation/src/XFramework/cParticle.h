#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtLogisticMap.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive2D.h"
#include "cPrim.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"

// Forward declarations
class MtColor;
struct MtFloat2;
struct MtFloat3;
class MtLogisticMap;
class MtMatrix;
class MtPoint;
class MtRangeF;
class MtRangeU16;
class MtVector3;
class MtVector4;
class cEffectAnim;
class cEffectUnitGenerator;
class cParticleGenerator;
class cParticleGeneratorClothPolygon;
class cParticleGeneratorCustom;
class cParticleGeneratorFilter;
class cParticleGeneratorHit;
class cParticleGeneratorLensFlare;
class cParticleGeneratorLiteBillboard;
class cParticleGeneratorPolygon;
class cParticleGeneratorPolygonStrip;
class cParticleGeneratorTrail;
class cPrim;
class cUnit;
namespace nEffect { class SimpleCurve; }
namespace nPrim { struct Material; }
namespace nPrim { struct Rect; }
class rEffectAnim;

// Declarations
class cAxisPolygon;
class cBillboard;
class cBillboardStrip;
class cClothChain;
class cClothCurve;
class cClothPolygonDrawParam;
class cClothStraight;
class cClothVertex;
class cClothZigzag;
class cCustomParticle;
class cEffectChain;
class cEffectClothPolygon;
class cEffectLineFix;
class cEffectLineFixEnd;
class cEffectLineLength;
class cEffectLineZigzag;
class cEffectStrip;
class cFilterParticle;
class cForceParticle;
class cGridNormal;
class cHitParticle;
class cLensFlare;
class cLightParticle;
class cLightShaft;
class cLine;
class cLineParticle;
class cMassBillboard;
class cMatrixParticle;
class cModelParticle;
class cParticle;
class cParticleAnimParam;
class cParticleDirForce;
class cParticleLifeCommon;
class cParticleLifeCurveframe;
class cParticleLifeFrame;
class cParticleLifeKeyframe;
class cParticleMoveAdd;
class cParticleMoveBase;
class cParticleMoveCommon;
class cParticleMoveMul;
class cParticleMoveNone;
class cParticleMovePathChain;
class cParticleMovePathKeyframe;
class cParticleMovePathLine;
class cParticleMovePathStrip;
class cParticleMoveSpin;
class cParticleSpotLight;
class cPointParticle;
class cPolygon;
class cPolygonDrawParam;
class cPolygonStrip;
class cPolyline;
class cPrimDrawParam;
class cPrimModel;
class cSizeBillboard;
class cTexline;
class cTrail;

// Type aliases from DWARF
using f32 = float;
using s32 = int;
using u32 = unsigned int;
using u8 = unsigned char;

class cClothPolygonDrawParam
{
public:
    cClothPolygonDrawParam(rEffectList::ResourceInfo* pResourceInfo, s32 OtDepth, s32 Zofs, f32 InpRate, s32 IntInpRate, bool LightingFlag);
public:
    MtColor mColor;  // offset: 0x0
    s32 mOtDepth;  // offset: 0x4
    s32 mZofs;  // offset: 0x8
    f32 mInpRate;  // offset: 0xc
    s32 mIntInpRate;  // offset: 0x10
    bool mLightingFlag;  // offset: 0x14
};

class cClothStraight
{
public:
    MtVector3 getSubPos(const MtMatrix& Wmat) const;
public:
    MtVector3 mSubOfs;  // offset: 0x0
};

class cClothVertex
{
    friend class cParticleGenerator;
public:
    enum CLOTH_STATUS
    {
        CLOTH_STATUS_UPDATE_VERTEX = 1,
    };
public:
    static u32 getParamBuffSize(u32 ClothType, u32 VertexNum);
    void init(u8* pParamBuff, u32 ClothType, u32 VertexNum);
    void initClothChainVertex(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate);
    void initClothChainVertexForce(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate, const MtVector3& ForceVec);
    void updateClothStraightVertex(cClothStraight* pClothStraight, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate);
    void updateClothChainVertex(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate, f32 Dt);
    void updateClothChainVertexForce(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate, f32 Dt, const MtVector3& ForceVec);
    void updateClothCurveVertex(rEffectList::EFL_PARAM_CLOTH_CURVE* pClothCurveParam, cClothCurve* pClothCurve, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate);
    void updateClothZigzagVertex(rEffectList::EFL_PARAM_CLOTH_ZIGZAG* pClothZigzagParam, cClothZigzag* pClothZigzag, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate);
    MtVector3* getPosArray();
    void applyWorldOffset(const MtVector3& Offset);
private:
    void initClothChainVertexCommon(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate);
private:
    u32 mClothType : 8;  // offset: 0x0
    u32 mVertexNum : 8;  // offset: 0x0
    u32 mClothVertex0802 : 8;  // offset: 0x0
    u32 mClothVertex0803 : 8;  // offset: 0x0
    MtVector3* mPos;  // offset: 0x8
    u32 mClothVertex3208;  // offset: 0x10
    u32 mClothVertex320c;  // offset: 0x14
};

class cEffectChain
{
public:
    enum CHAIN_STATUS
    {
        CHAIN_STATUS_BLEND = 1,
        CHAIN_STATUS_CALC_LENGTH = 2,
        CHAIN_STATUS_KEYFRAME_LENGTH = 4,
        CHAIN_STATUS_KEYFRAME_ROT = 8,
        CHAIN_STATUS_KEYFRAME_BLEND_ROT = 16,
        CHAIN_STATUS_KEYFRAME_BLEND_RATE = 32,
        CHAIN_STATUS_CONSTRAIN_ORD = 64,
        CHAIN_STATUS_CONSTRAIN_REV = 128,
        CHAIN_STATUS_RESET = 256,
        CHAIN_STATUS_STRETCH_LENGTH = 512,
    };
    enum CHAIN_MODE
    {
        CHAIN_MODE_PARTICLE = 0,
        CHAIN_MODE_PATH = 1,
        CHAIN_MODE_CLOTH_POLYGON = 2,
    };
public:
    void initChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, u32 DataIndex, f32 Length, const MtVector3& Vec, const MtVector3& ForceVec);
    void initBlendChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, u32 DataIndex, f32 Length, const MtVector3& Vec0, const MtVector3& Vec1, const MtVector3& ForceVec);
    void calcChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length);
    void calcChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length, const MtVector3& ForceVec);
    void calcBlendChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length);
    void calcBlendChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length, const MtVector3& ForceVec);
    MtVector3 blendChainVector(const MtVector3& Vec0, const MtVector3& Vec1, u32 No, u32 Max);
    MtVector3* getChainSpd() const;
    MtVector3* getChainOfs(u32 DataIndex) const;
    void applyWorldOffset(const MtVector3& Offset);
public:
    f32 mLength;  // offset: 0x0
    f32 mLengthAdd;  // offset: 0x4
    f32 mTotalLength;  // offset: 0x8
    f32 mAcceleration;  // offset: 0xc
    f32 mFrameInf;  // offset: 0x10
    f32 mVertexInf;  // offset: 0x14
    f32 mBlendRate;  // offset: 0x18
    u32 mStatus : 12;  // offset: 0x1c
    u32 mMode : 4;  // offset: 0x1c
    u32 mOfsNum : 8;  // offset: 0x1c
    u32 mHoldOfsNum : 8;  // offset: 0x1c
    u32 mLengthKeyframeTimer : 16;  // offset: 0x20
    u32 mRotKeyframeTimer : 16;  // offset: 0x20
    u32 mBlendRotKeyframeTimer : 16;  // offset: 0x24
    u32 mBlendRateKeyframeTimer : 16;  // offset: 0x24
    f32 mForceRate;  // offset: 0x28
    f32 mForceVertexAttenuateCoef;  // offset: 0x2c
    MtFloat3 mRotKeyframeRate;  // offset: 0x30
    MtFloat3 mBlendRotKeyframeRate;  // offset: 0x3c
    f32 mBlendRateKeyframeRate;  // offset: 0x48
    f32 mOriginalLength;  // offset: 0x4c
    MtVector3 mWorldDir;  // offset: 0x50
    MtVector3 mLocalDir;  // offset: 0x60
    MtVector3 mLocalBlendDir;  // offset: 0x70
    MtVector3 mWorldPos;  // offset: 0x80
};

class cEffectClothPolygon : public cEffectChain
{
public:
    void initClothPolygonVec(const MtVector3& Pos, MtVector3* pVecArray);
    void moveClothPolygonVec(const MtVector3& Pos, MtVector3* pVecArray, bool ResetFlag);
    void initClothPolygonChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, f32 Length, const MtVector3& Vec, const MtVector3& ForceVec);
    void initClothPolygonBlendChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, f32 Length, const MtVector3& Vec0, const MtVector3& Vec1, const MtVector3& ForceVec);
    void calcClothPolygonChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length, const MtVector3& ForceVec, u32 ChainNo);
    void calcClothPolygonChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length, const MtVector3& ForceVec, u32 ChainNo);
    void calcClothPolygonBlendChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length, const MtVector3& ForceVec, u32 ChainNo);
    void calcClothPolygonBlendChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length, const MtVector3& ForceVec, u32 ChainNo);
    void updateClothPolygonWave();
    f32 calcClothPolygonChainWaveForce(u32);
    MtVector3 calcClothPolygonWaveForceVec(u32, f32);
    void calcClothPolygonChainRestraint();
    void setBuffSize();
    MtVector3* getClothPolygonSpd(u32 ChainNo) const;
    MtVector3* getClothPolygonOfs(u32 ChainNo) const;
    MtVector3* getClothPolygonWorldPos(u32 ChainNo) const;
    f32* getChainWaveParamTop() const;
    f32 getChainWaveParam(u32) const;
    f32* getVertexWaveParamTop() const;
    f32 getVertexWaveParam(u32) const;
    void applyClothPolygonWorldOffset(const MtVector3& Offset);
public:
    u32 mChainNum : 8;  // offset: 0x90
    u32 mWaveFlag : 8;  // offset: 0x90
    u32 mVertexBuffSize : 16;  // offset: 0x90
    u32 mChainWaveParamOffset : 16;  // offset: 0x94
    u32 mVertexWaveParamOffset : 16;  // offset: 0x94
    f32 mVertexMaxCoef;  // offset: 0x98
    f32 mFoldDist;  // offset: 0x9c
    f32 mChainWaveForce;  // offset: 0xa0
    f32 mVertexWaveForce;  // offset: 0xa4
    u32 mClothPolygon3298;  // offset: 0xa8
    u32 mClothPolygon329c;  // offset: 0xac
    MtRangeF mChainWaveSpeed;  // offset: 0xb0
    MtRangeF mVertexWaveSpeed;  // offset: 0xb8
    MtLogisticMap mChainWaveCycle;  // offset: 0xc0
    MtLogisticMap mVertexWaveCycle;  // offset: 0xc8
    MtVector3 mNorm;  // offset: 0xd0
};

class cEffectLineFix
{
public:
    MtVector3 mRot[2];  // offset: 0x0
    MtVector3 mRotAdd;  // offset: 0x20
    MtVector3 mModelScale[2];  // offset: 0x30
    MtVector3 mModelScaleAdd;  // offset: 0x50
};

class cEffectLineLength
{
public:
    MtVector3 mRot[2];  // offset: 0x0
    MtVector3 mRotAdd;  // offset: 0x20
    f32 mLength[2];  // offset: 0x30
    f32 mLengthAdd;  // offset: 0x38
    u32 mLineLength323c;  // offset: 0x3c
};

class cEffectLineZigzag : public cEffectLineLength
{
public:
    MtVector3 mModelScale[2];  // offset: 0x40
    MtVector3 mModelScaleAdd;  // offset: 0x60
    MtVector3 mVertexAmplitude;  // offset: 0x70
    u32 mVertexRandCtr;  // offset: 0x80
    u32 mVertexUpdateTimer;  // offset: 0x84
    u32 mLineZigzag3288;  // offset: 0x88
    u32 mLineZigzag328c;  // offset: 0x8c
};

class cEffectStrip
{
public:
    void init(const MtVector3& Ofs);
public:
    MtVector3 mOfs;  // offset: 0x0
    u32 mPartsNo : 16;  // offset: 0x10
    u32 mRno : 8;  // offset: 0x10
    u32 mCalcDirFlag : 1;  // offset: 0x10
    u32 mCalcWorldDirFlag : 1;  // offset: 0x10
    u32 mSkiningFlag : 1;  // offset: 0x10
    u32 mPathLoopFlag : 1;  // offset: 0x10
    u32 mStripReserved0413 : 4;  // offset: 0x10
    u32 mVertexNo : 16;  // offset: 0x14
    u32 mVertexNum : 16;  // offset: 0x14
    f32 mBlendRate0;  // offset: 0x18
    f32 mBlendRate1;  // offset: 0x1c
};

class cGridNormal
{
public:
    cGridNormal(MtVector3* pGridPos, MtVector3* pGridNorm, MtVector3* pMeshNorm, u32 GridNumX, u32 GridNumY);
    void calc();
private:
    MtVector3 getMeshNorm0(u32 x, u32 y) const;
    MtVector3 getMeshNorm1(u32 x, u32 y) const;
    MtVector3 getMeshNormBlend(u32 x, u32 y) const;
private:
    MtVector3* mpGridPos;  // offset: 0x0
    MtVector3* mpGridNorm;  // offset: 0x8
    MtVector3* mpMeshNorm;  // offset: 0x10
    u32 mGridNumX : 8;  // offset: 0x18
    u32 mGridNumY : 8;  // offset: 0x18
    u32 mMeshNumX : 8;  // offset: 0x18
    u32 mMeshNumY : 8;  // offset: 0x18
};

class cParticle
{
    friend class cEffectUnitGenerator;
    friend class cParticleGenerator;
    friend class cParticleGeneratorClothPolygon;
    friend class cParticleGeneratorCustom;
    friend class cParticleGeneratorHit;
    friend class cParticleGeneratorLiteBillboard;
    friend class cParticleGeneratorPolygonStrip;
    friend class cParticleGeneratorTrail;
public:
    enum PTCL_STATUS
    {
        PTCL_STATUS_UNIQUE0 = 1,
        PTCL_STATUS_UNIQUE1 = 2,
        PTCL_STATUS_UNIQUE2 = 4,
        PTCL_STATUS_UNIQUE3 = 8,
        PTCL_STATUS_UNIQUE4 = 16,
        PTCL_STATUS_UNIQUE5 = 32,
        PTCL_STATUS_UNIQUE6 = 64,
        PTCL_STATUS_UNIQUE7 = 128,
        PTCL_STATUS_CALC_SCALE = 256,
        PTCL_STATUS_CALC_LENGTH = 512,
        PTCL_STATUS_CALC_ROT = 1024,
        PTCL_STATUS_CALC_TEX_SCRL_U = 2048,
        PTCL_STATUS_CALC_TEX_SCRL_V = 4096,
        PTCL_STATUS_RESET_CLOTH = 8192,
        PTCL_STATUS_SYMMETRY = 16384,
        PTCL_STATUS_CURVE_MODEL_SCALE_ADD = 32768,
        PTCL_STATUS_KEYFRAME_INTENSITY = 65536,
        PTCL_STATUS_KEYFRAME_COLOR = 131072,
        PTCL_STATUS_KEYFRAME_PLACE_COLOR = 262144,
        PTCL_STATUS_KEYFRAME_PAT_NO = 524288,
        PTCL_STATUS_KEYFRAME_SCALE = 1048576,
        PTCL_STATUS_KEYFRAME_ROT = 2097152,
        PTCL_STATUS_KEYFRAME_LENGTH = 4194304,
        PTCL_STATUS_KEYFRAME_MODEL_SCALE = 8388608,
        PTCL_STATUS_KEYFRAME_UNIQUE0 = 16777216,
        PTCL_STATUS_KEYFRAME_UNIQUE1 = 33554432,
        PTCL_STATUS_KEYFRAME_UNIQUE2 = 67108864,
        PTCL_STATUS_KEYFRAME_UNIQUE3 = 134217728,
        PTCL_STATUS_KEYFRAME_LIFE_RATE = 268435456,
        PTCL_STATUS_KEYFRAME_TEX_SCRL_U = 536870912,
        PTCL_STATUS_KEYFRAME_TEX_SCRL_V = 1073741824,
        PTCL_STATUS_KEYFRAME_FORBID = -2147483648,
        PTCL_STATUS_UPDATE_SCALE = 1048832,
        PTCL_STATUS_UPDATE_ROT = 2098176,
        PTCL_STATUS_UPDATE_TEX_SCRL_U = 536872960,
        PTCL_STATUS_UPDATE_TEX_SCRL_V = 1073745920,
        PTCL_STATUS_CALC_ANGLE = 1,
        PTCL_STATUS_CALC_WIDTH = 2,
        PTCL_STATUS_CALC_HEIGHT = 4,
        PTCL_STATUS_CALC_A_RATIO = 8,
        PTCL_STATUS_KEYFRAME_ANGLE = 16777216,
        PTCL_STATUS_KEYFRAME_WIDTH = 33554432,
        PTCL_STATUS_KEYFRAME_HEIGHT = 67108864,
        PTCL_STATUS_CALC_HEAD_SIZE = 1,
        PTCL_STATUS_CALC_PLACE_SIZE = 2,
        PTCL_STATUS_OVERFLOW_SIZE = 4,
        PTCL_STATUS_KEYFRAME_HEAD_SIZE = 16777216,
        PTCL_STATUS_KEYFRAME_PLACE_SIZE = 33554432,
        PTCL_STATUS_UPDATE_PARTS_NO = 1,
        PTCL_STATUS_UPDATE_MATERIAL = 2,
        PTCL_STATUS_INIT_PARTS_NO = 4,
        PTCL_STATUS_CALC_PARTS_NO = 8,
        PTCL_STATUS_CONSTANT_MODEL_UV = 16,
        PTCL_STATUS_KEYFRAME_PARTS_NO = 16777216,
        PTCL_STATUS_KEYFRAME_PARTS_SPEED = 33554432,
        PTCL_STATUS_KEYFRAME_UPPER_RADIUS = 16777216,
        PTCL_STATUS_KEYFRAME_LOWER_RADIUS = 33554432,
        PTCL_STATUS_KEYFRAME_UPPER_HEIGHT = 67108864,
        PTCL_STATUS_KEYFRAME_LOWER_HEIGHT = 134217728,
        PTCL_STATUS_CALC_FILTER_COLOR = 1,
        PTCL_STATUS_CALC_FILTER_INTENSITY = 2,
        PTCL_STATUS_CALC_ATT_DIST = 1,
        PTCL_STATUS_CALC_ATT_DIST_SPOT = 2,
        PTCL_STATUS_CALC_RADIUS = 1,
        PTCL_STATUS_FOLLOW_CANCEL = 1,
    };
    enum PTCL_FLAG
    {
        PTCL_FLAG_KILL = 1,
        PTCL_FLAG_KEEP_HOLD_OFF = 2,
        PTCL_FLAG_STOP_ANIM = 4,
        PTCL_FLAG_STOP_ROT = 8,
        PTCL_FLAG_HIT = 16,
        PTCL_FLAG_BOUNCE = 32,
        PTCL_FLAG_UPDATE_LIFE = 64,
        PTCL_FLAG_CALC_DIR = 128,
        PTCL_FLAG_CALC_WORLD_DIR = 256,
        PTCL_FLAG_MOVE_ROT_LOCAL = 512,
        PTCL_FLAG_PATH_END = 1024,
        PTCL_FLAG_CONST_UPDATE = 2048,
        PTCL_FLAG_UPDATE_SIZE = 4096,
        PTCL_FLAG_ATTENUATE_ROT = 8192,
        PTCL_FLAG_DEPEND_DIR = 16384,
        PTCL_FLAG_RESERVED = 32768,
    };
    enum PTCL_RNO_LINE_FIX_END
    {
        PTCL_RNO_LINE_FIX_END_NONE = 0,
        PTCL_RNO_LINE_FIX_END_CHECK = 1,
        PTCL_RNO_LINE_FIX_END_RELEASE = 2,
    };
    enum PTCL_COLL_STATUS
    {
        PTCL_COLL_STATUS_CALC_RADIUS = 1,
    };
    enum PTCL_MOVE_RNO_TBL
    {
        PTCL_MOVE_RNO_STOP = 0,
        PTCL_MOVE_RNO_COLL = 1,
        PTCL_MOVE_RNO_MOVE = 2,
        PTCL_MOVE_RNO_KILL = 3,
    };
    enum PTCL_MOVE_STATUS
    {
        PTCL_MOVE_STATUS_CALC_PATH = 1,
        PTCL_MOVE_STATUS_CALC_ROT = 2,
        PTCL_MOVE_STATUS_KEYFRAME_ROT = 16,
        PTCL_MOVE_STATUS_KEYFRAME_FIXROT = 32,
        PTCL_MOVE_STATUS_KEYFRAME_SPEED = 64,
        PTCL_MOVE_STATUS_KEYFRAME_FALL_SPEED = 128,
        PTCL_MOVE_STATUS_CORRECT_INIT = 256,
        PTCL_MOVE_STATUS_CORRECT = 512,
        PTCL_MOVE_STATUS_CORRECT_RELEASE = 1024,
        PTCL_MOVE_STATUS_CALC_PATH_REACH = 2048,
        PTCL_MOVE_STATUS_CALC_PATH_REACH_REVERSE = 4096,
        PTCL_MOVE_STATUS_HIT_CANCEL = 192,
        PTCL_MOVE_STATUS_CALC_PATH_REACH_CONTROL = 6144,
    };
    enum PTCL_LIFE_RNO_TBL
    {
        PTCL_LIFE_RNO_HIDE = 0,
        PTCL_LIFE_RNO_APPEAR = 1,
        PTCL_LIFE_RNO_KEEP = 2,
        PTCL_LIFE_RNO_VANISH = 3,
        PTCL_LIFE_RNO_FINISH = 4,
    };
public:
    void constructParam(cParticle* pPrev, cParticle* pNext, u32 No);
    void start(u32 SetNo, u32 Status);
    void setVolumeBlendRate(u32 Rate);
    cParticle* getPrev() const;
    cParticle* getNext() const;
    cParticle* getNext(u32 SkipMask) const;
    cParticle* skip(u32 SkipMask);
    void setPrev(cParticle* pPrev);
    void setNext(cParticle* pNext);
    void setAnimEnableFlag(bool Flag);
    bool isEnable() const;
    void update(u32 Flag);
    const void* calcOffset(u32 Offset) const;
    u32 getOldDataIndex() const;
    u32 getCurDataIndex() const;
    u32 getVolumeBlendRate() const;
    u32 getParticleNo() const;
    u32 getSetNo() const;
    u32 isAnimEnable() const;
    u32 getTimer() const;
    u32 getFlag() const;
    void setFlag(u32 Flag);
    void addFlag(u32 Flag);
    bool isKill() const;
    u32 getStatus() const;
    void enableStatus(u32 Status);
    void disableStatus(u32 Status);
    void initMaterial(u32 BlendState, u32 AnimFlag, u32 PrimAttribute);
    void initIntensity(f32 Intensity);
    void initIntIntensity(u32 Intensity);
    void initIntensityKeyframeRate(f32 Rate);
    f32 getIntensityKeyframeRate() const;
    void setIntensity(f32 Intensity);
    void updateIntensity();
    u32 getCurIntIntensity() const;
    u32* getCurIntIntensityPtr();
    void setCurIntIntensity(u32);
    void initScale(f32 Scale, f32 ScaleAdd);
    const nPrim::Material& getMaterial() const;
    void setOldPos(const MtVector3& Pos);
    void setCurPos(const MtVector3& Pos);
    void initPos(const MtVector3& Pos);
    void applyWorldOffset(const MtVector3& Offset);
    const MtVector3& getOldPos() const;
    const MtVector3& getCurPos() const;
    f32 getOldScale() const;
    f32 getCurScale() const;
    f32 getScaleAdd() const;
    void setCurScale(f32 Scale);
    void setScaleAdd(f32 ScaleAdd);
    MtVector3 interpolatePos(f32 InpRate) const;
    f32 interpolateScale(f32 InpRate) const;
    u32 interpolateIntensity(s32 IntInpRate) const;
    void prefetch1();
    void prefetch2();
    void prefetch3();
    void prefetch4();
    cParticle* prefetchNext1(u32 SkipMask);
    cParticle* prefetchNext2(u32 SkipMask);
    cParticle* prefetchNext3(u32 SkipMask);
    cParticle* prefetchNext4(u32 SkipMask);
    bool updateSynchroEnable();
    cUnit* getSynchroUnit() const;
    void setSynchroUnit(cUnit* pUnit);
    void kill();
protected:
    cParticle* mpPrev;  // offset: 0x0
    cParticle* mpNext;  // offset: 0x8
    u32 mParticleNo : 16;  // offset: 0x10
    u32 mSetNo : 16;  // offset: 0x10
    u32 mFlag : 16;  // offset: 0x14
    u32 mVolumeBlendRate : 8;  // offset: 0x14
    u32 mCurDataIndex : 1;  // offset: 0x14
    u32 mOldDataIndex : 1;  // offset: 0x14
    u32 mEnableFlag : 1;  // offset: 0x14
    u32 mAnimEnableFlag : 1;  // offset: 0x14
    u32 mGeneralFlag0 : 1;  // offset: 0x14
    u32 mGeneralFlag1 : 1;  // offset: 0x14
    u32 mGeneralFlag2 : 1;  // offset: 0x14
    u32 mGeneralFlag3 : 1;  // offset: 0x14
    u32 mStatus;  // offset: 0x18
    u32 mTimer;  // offset: 0x1c
    nPrim::Material mMaterial;  // offset: 0x20
    MtVector3 mPos[2];  // offset: 0x30
    f32 mScale[2];  // offset: 0x50
    f32 mScaleAdd;  // offset: 0x58
    cUnit* mpSynchroUnit;  // offset: 0x60
    u32 mIntensity[2];  // offset: 0x68
    f32 mSrcIntensity;  // offset: 0x70
    f32 mSrcIntensityKeyframeRate;  // offset: 0x74
};

class cParticleAnimParam
{
public:
    u32 mAnimFlag;  // offset: 0x0
    u32 mSeqNo;  // offset: 0x4
    f32 mPatNoRate;  // offset: 0x8
    f32 mPatSpeed;  // offset: 0xc
    f32 mKeyframeRate;  // offset: 0x10
};

class cParticleDirForce
{
public:
    void initRot(const MtVector3& Rot, const MtVector3& RotAdd);
    void initDir(const MtVector3& Dir);
    const MtVector3& getRot(u32 DataIndex) const;
    const MtVector3& getRotAdd() const;
    const MtVector3& getDir(u32 DataIndex) const;
    void setRot(const MtVector3& Rot, u32 DataIndex);
    void setRotAdd(const MtVector3& RotAdd);
    void setDir(const MtVector3& Dir, u32 DataIndex);
    MtVector3 interpolateDir(u32 DataIndex, f32 InpRate) const;
    MtVector3 interpolateRot(u32 DataIndex, f32 InpRate) const;
private:
    MtVector3 mDir[2];  // offset: 0x0
    MtVector3 mRot[2];  // offset: 0x20
    MtVector3 mRotAdd;  // offset: 0x40
};

class cParticleLifeCommon
{
public:
    void curveLifeRate();
public:
    f32 mLifeRate;  // offset: 0x0
};

class cParticleLifeCurveframe : public cParticleLifeCommon
{
public:
    void reductionLifeFrame(u32 Shift);
public:
    u32 mLifeTimer : 16;  // offset: 0x4
    u32 mLifeRno : 8;  // offset: 0x4
    u32 mLifeCurveframe0807 : 8;  // offset: 0x4
    u32 mLifeCurveframe1608 : 16;  // offset: 0x8
    u32 mVanishFrame : 16;  // offset: 0x8
    u32 mCurveFrame : 16;  // offset: 0xc
    u32 mCurveTimer : 16;  // offset: 0xc
    nEffect::SimpleCurve mLifeRateCurve;  // offset: 0x10
};

class cParticleLifeFrame : public cParticleLifeCommon
{
public:
    void reductionLifeFrame(u32 Shift);
public:
    u32 mAppearFrame : 16;  // offset: 0x4
    u32 mKeepFrame : 16;  // offset: 0x4
    u32 mVanishFrame : 16;  // offset: 0x8
    u32 mLifeTimer : 16;  // offset: 0x8
    u32 mKeepHoldTimer : 16;  // offset: 0xc
    u32 mLifeRno : 8;  // offset: 0xc
    u32 mKeepHoldFlag : 1;  // offset: 0xc
    u32 mLifeFrame070f : 7;  // offset: 0xc
};

class cParticleLifeKeyframe : public cParticleLifeCommon
{
public:
    void reductionLifeFrame(u32 Shift);
public:
    f32 mLifeRateKeyframeRate;  // offset: 0x4
    u32 mVanishFrame : 16;  // offset: 0x8
    u32 mLifeTimer : 16;  // offset: 0x8
    u32 mLifeRno : 8;  // offset: 0xc
    u32 mLifeKeyframe080d : 8;  // offset: 0xc
    u32 mLifeKeyframe080e : 8;  // offset: 0xc
    u32 mLifeKeyframe080f : 8;  // offset: 0xc
};

class cParticleMoveCommon
{
public:
    bool isStop() const;
    bool isKill() const;
    void updateCurDir(const MtVector3& Dir);
public:
    MtVector3 mCurDir;  // offset: 0x0
    u32 mMoveRno : 2;  // offset: 0x10
    u32 mGravityScaleFlag : 1;  // offset: 0x10
    u32 mMoveCommon0100 : 1;  // offset: 0x10
    u32 mCollStatus : 4;  // offset: 0x10
    u32 mBounceCtr : 8;  // offset: 0x10
    u32 mCollCancelTimer : 8;  // offset: 0x10
    u32 mForceType : 8;  // offset: 0x10
    f32 mForceRate;  // offset: 0x14
    f32 mCollRadius;  // offset: 0x18
    f32 mBounceRate;  // offset: 0x1c
};

class cParticleMoveNone : public cParticleMoveCommon
{
public:
    cEffectStrip mStrip;  // offset: 0x20
};

class cParticleSpotLight
{
public:
    void initRot(const MtVector3& Rot, const MtVector3& RotAdd);
    void initDir(const MtVector3& Dir);
    void initAttenuate(f32 AttCone, f32 AttConeAdd, f32 AttSpread, f32 AttSpreadAdd);
    const MtVector3& getRot(u32 DataIndex) const;
    const MtVector3& getRotAdd() const;
    const MtVector3& getDir(u32 DataIndex) const;
    f32 getAttenuateCone(u32 DataIndex) const;
    f32 getAttenuateSpread(u32 DataIndex) const;
    void setRot(const MtVector3& Rot, u32 DataIndex);
    void setRotAdd(const MtVector3& RotAdd);
    void setDir(const MtVector3& Dir, u32 DataIndex);
    void updateAttenuate(u32 DataIndex);
    MtVector3 interpolateDir(u32 DataIndex, f32 InpRate) const;
    MtVector3 interpolateRot(u32 DataIndex, f32 InpRate) const;
    f32 interpolateAttenuateCone(u32, f32) const;
private:
    MtVector3 mDir[2];  // offset: 0x0
    MtVector3 mRot[2];  // offset: 0x20
    MtVector3 mRotAdd;  // offset: 0x40
    f32 mAttenuateCone[2];  // offset: 0x50
    f32 mAttenuateConeAdd;  // offset: 0x58
    u32 mSpotLight325c;  // offset: 0x5c
    f32 mAttenuateSpread[2];  // offset: 0x60
    f32 mAttenuateSpreadAdd;  // offset: 0x68
    u32 mSpotLight326c;  // offset: 0x6c
};

class cPointParticle : public cParticle
{
public:
    void initSrcColor(const MtColor& Color);
    void initSrcColorKeyframeRate(u32 Rate);
    void initColor(const MtColor& Color);
    const MtColor& getSrcColor() const;
    const MtColor& getCurColor() const;
    MtColor* getCurColorPtr();
    u32 getSrcColorKeyframeRate() const;
    void setSrcColor(const MtColor& Color);
    void setCurColor(const MtColor& Color);
    void updateCurColor();
    MtColor interpolateColor(s32 IntInpRate) const;
protected:
    MtColor mColor[2];  // offset: 0x78
    MtColor mSrcColor;  // offset: 0x80
    u32 mSrcColorKeyframeRate : 16;  // offset: 0x84
    u32 mPointParticle166e : 16;  // offset: 0x84
};

class cPolygonDrawParam
{
public:
    cPolygonDrawParam(rEffectList::ResourceInfo* pResourceInfo, rEffectList::EFL_PARTICLE_POLYGON* pPolygonParam);
public:
    f32 mDistortRate[4];  // offset: 0x0
    MtPoint mPatCenter;  // offset: 0x10
    u32 mBillboardType : 4;  // offset: 0x18
    u32 mFixType : 4;  // offset: 0x18
    u32 mDivideNum : 4;  // offset: 0x18
    u32 mDrawParam0421 : 4;  // offset: 0x18
    u32 mBillboardOrder : 1;  // offset: 0x18
    u32 mBillboardLookAt : 1;  // offset: 0x18
    u32 mDrawParam0622 : 6;  // offset: 0x18
    u32 mDrawParam0823 : 8;  // offset: 0x18
    u32 mDivideDist;  // offset: 0x1c
    MtColor mColor;  // offset: 0x20
};

class cPrimDrawParam
{
public:
    cPrimDrawParam(s32 OtDepth, s32 Zofs);
public:
    MtVector4 mParam;  // offset: 0x0
    MtColor mColor[2];  // offset: 0x10
    u32 mIntensity;  // offset: 0x18
    s32 mOtDepth;  // offset: 0x1c
    s32 mZofs;  // offset: 0x20
    u32 mDrawBuffOffset;  // offset: 0x24
    u32 mSplineDivideNum;  // offset: 0x28
    u32 mLayerDivideNum;  // offset: 0x2c
};

class cSizeBillboard : public cParticle
{
public:
    void initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    void initSrcColor(const MtColor& Color);
    void initSrcColorKeyframeRate(u32 Rate);
    void initColor(const MtColor& Color);
    void initAngle(f32 Angle, f32 AngleAdd);
    void initWidth(f32 Width, f32 WidthAdd, f32 Coef);
    void initHeight(f32 Height, f32 HeightAdd, f32 Coef);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    const MtColor& getSrcColor() const;
    const MtColor& getCurColor() const;
    MtColor* getCurColorPtr();
    u32 getSrcColorKeyframeRate() const;
    f32 getOldAngle() const;
    f32 getAngleAdd() const;
    f32 getWidthAdd() const;
    f32 getHeightAdd() const;
    f32 getNextWidth() const;
    f32 getNextHeight() const;
    void setSrcColor(const MtColor& Color);
    void setCurColor(const MtColor& Color);
    void setCurAngle(f32 Angle);
    void setAngleAdd(f32 AngleAdd);
    void setCurWidth(f32 Width, f32 Coef);
    void setCurHeight(f32 Height, f32 Coef);
    void updatePatNoRate();
    void updateCurColor();
    nPrim::Rect getSeqPatRect(rEffectAnim* pAnim, f32 InpRate) const;
    MtColor interpolateColor(s32 IntInpRate) const;
    MtVector4 interpolateParam(f32 InpRate) const;
    f32 interpolateAngle(f32 InpRate) const;
protected:
    cEffectAnim mAnim;  // offset: 0x78
    MtVector4 mParam[2];  // offset: 0x90
    f32 mPatNoRate[2];  // offset: 0xb0
    MtColor mColor[2];  // offset: 0xb8
    f32 mAngle[2];  // offset: 0xc0
    MtColor mSrcColor;  // offset: 0xc8
    u32 mSrcColorKeyframeRate : 16;  // offset: 0xcc
    u32 mSizeBillboard16ae : 16;  // offset: 0xcc
    f32 mPatNoKeyframeRate;  // offset: 0xd0
    f32 mAngleAdd;  // offset: 0xd4
    f32 mWidthAdd;  // offset: 0xd8
    f32 mHeightAdd;  // offset: 0xdc
};

class cTrail : public cParticle
{
    friend class cParticleGeneratorTrail;
public:
    void initTrail(rEffectList::EFL_PARTICLE_TRAIL* pTrailParam);
    void initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    void initTexScrollWorkOffset(u32 Offset);
    void initSrcColor(const MtColor& Color);
    void initSrcColorKeyframeRate(u32 Rate);
    void initColor(const MtColor& Color);
    void initSrcSize(f32 Size);
    void initSize(f32 Size);
    void initPatRepeatCoef(f32 Coef);
    void initVertexSizeAdd(f32 SizeAdd);
    void initVertexSizeWaitFrame(u32 WaitFrame);
    void initVertexAppearFrame(u32 AppearFrame);
    void initVertexKeepFrame(u32 KeepFrame);
    void initVertexVanishFrame(u32 VanishFrame);
    void initZigzagScale(f32 Scale);
    cEffectAnim* getAnim();
    u32 getTrailOfsNum() const;
    u32 getSamplingInterval() const;
    u32 getLastSamplingTimer() const;
    const MtColor& getSrcColor() const;
    const MtColor& getCurColor() const;
    MtColor* getCurColorPtr();
    f32 getPatNoKeyframeRate() const;
    u32 getSrcColorKeyframeRate() const;
    u32 getTexScrollWorkOffset() const;
    bool isTexScroll() const;
    f32 getPatRepeatCoef() const;
    f32 getVanishLength() const;
    f32 getSrcSize() const;
    f32 getSrcVtxSizeAdd() const;
    u32 getVertexSizeWaitFrame() const;
    u32 getVertexAppearFrame() const;
    u32 getVertexKeepFrame() const;
    u32 getVertexVanishFrame() const;
    f32 getZigzagScale() const;
    const MtVector3& getZigzagVector() const;
    bool isSamplingUpdateEnable() const;
    bool isTrailKeepHold() const;
    bool isVertexProcessing() const;
    bool isUpdateSizeOnFinish() const;
    bool isUpdateLifeOnFinish() const;
    bool isFollowTailPosition() const;
    void setSrcColor(const MtColor& Color);
    void setCurColor(const MtColor& Color);
    void setSrcSize(f32);
    void setCurSize(f32 Size);
    void setLastSamplingTimer(u32 Timer);
    void addVanishLength(f32 Length);
    void setZigzagVector(const MtVector3& Zigzag);
    void setSamplingUpdateEnable(bool EnableFlag);
    void setTrailKeepHoldEnable(bool EnableFlag);
    void updatePatNoRate();
    void updateCurColor();
    u32 getCurrentSamplingNum() const;
    rEffectAnim::SEQ_PAT* getSeqPat(rEffectAnim* pAnim, f32 InpRate) const;
    MtFloat2 interpolateTexScrollOffset(f32 InpRate) const;
    MtColor interpolateColor(s32 IntInpRate) const;
    f32 interpolateSize(f32 InpRate) const;
    MtRangeU16 calcVertexFrameRange(u32 VertexNum, u32 DivNum) const;
protected:
    cEffectAnim mAnim;  // offset: 0x78
    f32 mPatNoRate[2];  // offset: 0x88
    f32 mSize[2];  // offset: 0x90
    MtColor mColor[2];  // offset: 0x98
    MtColor mSrcColor;  // offset: 0xa0
    f32 mPatNoKeyframeRate;  // offset: 0xa4
    u32 mSrcColorKeyframeRate : 16;  // offset: 0xa8
    u32 mTexScrollWorkOffset : 16;  // offset: 0xa8
    u32 mTrailMaxOfsNum : 16;  // offset: 0xac
    u32 mTrailSamplingUpdate : 1;  // offset: 0xac
    u32 mTrailKeepHold : 1;  // offset: 0xac
    u32 mTrailVtxEnable : 1;  // offset: 0xac
    u32 mTrailVtxSizeStop : 1;  // offset: 0xac
    u32 mTrailVtxLifeStop : 1;  // offset: 0xac
    u32 mTrailFollowTailPos : 1;  // offset: 0xac
    u32 mTrail0296 : 2;  // offset: 0xac
    u32 mTrail0897 : 8;  // offset: 0xac
    u32 mTrail3298;  // offset: 0xb0
    u32 mTrail329c;  // offset: 0xb4
    u32 mSamplingInterval : 16;  // offset: 0xb8
    u32 mSamplingTimer : 16;  // offset: 0xb8
    u32 mSizeWaitFrame : 16;  // offset: 0xbc
    u32 mAppearFrame : 16;  // offset: 0xbc
    u32 mKeepFrame : 16;  // offset: 0xc0
    u32 mVanishFrame : 16;  // offset: 0xc0
    f32 mVanishLength;  // offset: 0xc4
    f32 mRepeatCoef;  // offset: 0xc8
    f32 mSrcSize;  // offset: 0xcc
    f32 mSrcVtxSizeAdd;  // offset: 0xd0
    f32 mZigzagScale;  // offset: 0xd4
    MtVector3 mZigzagVector;  // offset: 0xe0
};

class cBillboard : public cParticle
{
public:
    void initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    void initSrcColor(const MtColor& Color);
    void initSrcColorKeyframeRate(u32 Rate);
    void initColor(const MtColor& Color);
    void initSize(f32 Size);
    void initAngle(f32 Angle, f32 AngleAdd);
    void initAspectRatio(f32 AspectRatio, f32 AspectRatioAdd);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    const MtColor& getSrcColor() const;
    const MtColor& getCurColor() const;
    MtColor* getCurColorPtr();
    u32 getSrcColorKeyframeRate() const;
    f32 getOldAngle() const;
    f32 getAngleAdd() const;
    f32 getOldAspectRatio() const;
    f32 getAspectRatioAdd() const;
    void setSrcColor(const MtColor& Color);
    void setCurColor(const MtColor& Color);
    void setCurSize(f32 Size);
    void setCurAngle(f32 Angle);
    void setAngleAdd(f32 AngleAdd);
    void setCurAspectRatio(f32 AspectRatio);
    void updatePatNoRate();
    void updateCurColor();
    nPrim::Rect getSeqPatRect(rEffectAnim* pAnim, f32 InpRate) const;
    u32 getSeqPatIndex(f32 InpRate) const;
    MtColor interpolateColor(s32 IntInpRate) const;
    MtVector4 interpolateParam(f32 InpRate) const;
    u32 interpolateSize(f32 InpRate) const;
    f32 interpolateAngle(f32 InpRate) const;
protected:
    cEffectAnim mAnim;  // offset: 0x78
    MtVector4 mParam[2];  // offset: 0x90
    MtColor mColor[2];  // offset: 0xb0
    MtColor mSrcColor;  // offset: 0xb8
    u32 mSrcColorKeyframeRate : 16;  // offset: 0xbc
    u32 mBillboard169e : 16;  // offset: 0xbc
    f32 mPatNoKeyframeRate;  // offset: 0xc0
    f32 mAngleAdd;  // offset: 0xc4
    f32 mAspectRatioAdd;  // offset: 0xc8
    u32 mBillboard32ac;  // offset: 0xcc
};

class cClothChain : public cClothStraight
{
public:
    MtVector3 interpolateDir(u32 No, u32 DataIndex, f32 InpRate) const;
    f32 interpolateLength(u32 DataIndex, f32 InpRate) const;
public:
    MtVector3 mDir[2][2];  // offset: 0x10
    f32 mLength[2];  // offset: 0x50
    f32 mLengthAdd;  // offset: 0x58
    u32 mConstOffTimer : 16;  // offset: 0x5c
    u32 mClothChain165e : 16;  // offset: 0x5c
    u32 mStatus : 16;  // offset: 0x60
    u32 mPreUpdateLoopNum : 16;  // offset: 0x60
    f32 mAcceleration;  // offset: 0x64
    f32 mFrameInf;  // offset: 0x68
    f32 mVertexInf;  // offset: 0x6c
    MtVector3 mLocalDir[2];  // offset: 0x70
    MtFloat3 mRotKeyframeRate[2];  // offset: 0x90
    f32 mDistConvRate;  // offset: 0xa8
    f32 mForceRate;  // offset: 0xac
    f32 mForceVertexAttenuateCoef;  // offset: 0xb0
    u32 mClothChain32b4;  // offset: 0xb4
    u32 mClothChain32b8;  // offset: 0xb8
    u32 mClothChain32bc;  // offset: 0xbc
};

class cClothCurve : public cClothStraight
{
public:
    MtVector3 interpolateDir(u32 DataIndex, f32 InpRate) const;
public:
    MtVector3 mDir[2];  // offset: 0x10
    MtVector3 mRot;  // offset: 0x30
    MtVector3 mRotAdd;  // offset: 0x40
    f32 mCurveCoef;  // offset: 0x50
    u32 mCurveType : 8;  // offset: 0x54
    u32 mClothCurve084d : 8;  // offset: 0x54
    u32 mCurveStatus : 16;  // offset: 0x54
    u32 mClothCurve3258;  // offset: 0x58
    u32 mClothCurve325c;  // offset: 0x5c
};

class cClothZigzag : public cClothCurve
{
public:
    MtVector3 interpolateModelScale(u32 DataIndex, f32 InpRate) const;
public:
    MtVector3 mModelScale[2];  // offset: 0x60
    MtVector3 mModelScaleAdd;  // offset: 0x80
    MtVector3 mVertexAmplitude;  // offset: 0x90
    u32 mVertexRandCtr;  // offset: 0xa0
    u32 mVertexUpdateTimer;  // offset: 0xa4
    u32 mClothZigzag3298;  // offset: 0xa8
    u32 mClothZigzag329c;  // offset: 0xac
};

class cCustomParticle : public cParticle
{
    friend class cParticleGeneratorCustom;
public:
    void initSrcColor(const MtColor&);
    void initSrcColorKeyframeRate(u32);
    void initColor(const MtColor&);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    const MtColor& getSrcColor() const;
    const MtColor& getCurColor() const;
    MtColor* getCurColorPtr();
    u32 getSrcColorKeyframeRate() const;
    void setSrcColor(const MtColor&);
    void setCurColor(const MtColor&);
    void updatePatNoRate();
    void updateCurColor();
    rEffectAnim::SEQ_PAT* getSeqPat(rEffectAnim*, f32) const;
    MtColor interpolateColor(s32) const;
protected:
    cEffectAnim mAnim;  // offset: 0x78
    f32 mPatNoRate[2];  // offset: 0x88
    MtColor mColor[2];  // offset: 0x90
    MtColor mSrcColor;  // offset: 0x98
    u32 mSrcColorKeyframeRate : 16;  // offset: 0x9c
    u32 mCustom1686 : 16;  // offset: 0x9c
    f32 mSrcScale;  // offset: 0xa0
    f32 mPatNoKeyframeRate;  // offset: 0xa4
};

class cEffectLineFixEnd
{
public:
    cEffectStrip mStrip;  // offset: 0x0
    f32 mReleaseDist;  // offset: 0x20
    u32 mLineFixEnd3214;  // offset: 0x24
    u32 mLineFixEnd3218;  // offset: 0x28
    u32 mLineFixEnd321c;  // offset: 0x2c
};

class cFilterParticle : public cParticle
{
    friend class cParticleGeneratorFilter;
public:
    void initRadialBlurFilter(rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER* pRadialBlurFilterParam, f32 LifeRate);
    void initColorCorrectFilter(rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER* pColorCorrectFilterParam, f32 LifeRate);
    void initGodRaysFilter(rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER* pGodRaysFilterParam, f32 LifeRate);
    void initBloomFilter(rEffectList::EFL_PARTICLE_BLOOM_FILTER* pBloomFilterParam, f32 LifeRate);
    void initFilterCommon(rEffectList::EFL_PARTICLE_FILTER* pFilterParam, f32 LifeRate);
    void moveRadialBlurFilter(rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER* pRadialBlurFilterParam, f32 LifeRate);
    void moveColorCorrectFilter(rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER* pColorCorrectFilterParam, f32 LifeRate);
    void moveGodRaysFilter(rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER* pGodRaysFilterParam, f32 LifeRate);
    void moveBloomFilter(rEffectList::EFL_PARTICLE_BLOOM_FILTER* pBloomFilterParam, f32 LifeRate);
    void moveFilterCommon(rEffectList::EFL_PARTICLE_FILTER* pFilterParam, f32 LifeRate);
    MtVector4 calcRadialBlurFilterColor(rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER* pRadialBlurFilterParam, f32 LifeRate);
    MtVector4 calcColorCorrectFilterColor(rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER* pColorCorrectFilterParam, f32 LifeRate);
    MtVector4 calcGodRaysFilterColor(rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER* pGodRaysFilterParam, f32 LifeRate);
    MtVector4 calcBloomFilterColor(rEffectList::EFL_PARTICLE_BLOOM_FILTER* pBloomFilterParam, f32 LifeRate);
    void initSrcColor(const MtColor& Color);
    void initSrcColorKeyframeRate(u32 Rate);
    const MtColor& getSrcColor() const;
    u32 getSrcColorKeyframeRate() const;
    void setSrcColor(const MtColor& Color);
    MtVector3 calcFilterColor(const MtVector3& FilterColor);
    MtVector4 calcFilterColor(const MtVector4& FilterColor);
    MtVector3 calcFilterGamma(const MtVector3& Gamma, f32 LifeRate) const;
    MtVector4 interpolateParam(f32 InpRate) const;
    MtVector4 interpolateColor(f32 InpRate) const;
    f32 interpolateLifeRate(f32 InpRate) const;
protected:
    MtVector4 mParam[2];  // offset: 0x80
    MtVector4 mColor[2];  // offset: 0xa0
    f32 mLifeRate[2];  // offset: 0xc0
    MtColor mSrcColor;  // offset: 0xc8
    u32 mSrcColorKeyframeRate : 16;  // offset: 0xcc
    u32 mFilter16ae : 16;  // offset: 0xcc
};

class cForceParticle : public cParticle
{
public:
    void initForce(rEffectList::EFL_PARTICLE_FORCE* pForceParam);
    u32 getGrassWindType() const;
    u32 getGrassDelayOfsNum() const;
    u32 getGrassWindGroup() const;
protected:
    u32 mGrassWindType : 8;  // offset: 0x78
    u32 mGrassDelayOfsNum : 8;  // offset: 0x78
    u32 mForce1662 : 16;  // offset: 0x78
    u32 mGrassWindGroup;  // offset: 0x7c
    u32 mForce3268;  // offset: 0x80
    u32 mForce326c;  // offset: 0x84
};

class cHitParticle : public cParticle
{
    friend class cParticleGeneratorHit;
public:
    void initSrcHitRadius(f32 Radius, f32 RadiusAdd, f32 RadiusMax);
    void initHitRadius(f32 Scale);
    bool updateCurHitRadius(f32 Scale);
    f32 interpolateHitRadius(f32 InpRate) const;
protected:
    f32 mHitRadius[2];  // offset: 0x78
    f32 mSrcHitRadius;  // offset: 0x80
    f32 mSrcHitRadiusAdd;  // offset: 0x84
    f32 mSrcHitRadiusMax;  // offset: 0x88
    u32 mHit3274;  // offset: 0x8c
    u32 mHit3278;  // offset: 0x90
    u32 mHit327c;  // offset: 0x94
};

class cLensFlare : public cParticle
{
    friend class cParticleGeneratorLensFlare;
public:
    void initLifeRate(f32 LifeRate);
    void initDir(const MtVector3& Dir, const MtMatrix& Wmat);
    void initRotKeyframeRate(const MtFloat3 KeyframeRate);
    const MtFloat3& getRotKeyframeRate() const;
    void setCurLifeRate(f32 LifeRate);
    void setCurLocalDir(const MtVector3& Dir);
    void updateCurDir(const MtMatrix& Wmat);
    MtVector3 interpolateDir(f32 InpRate) const;
    s32 interpolateLifeRate(f32 InpRate) const;
protected:
    MtVector3 mLocalDir[2];  // offset: 0x80
    MtVector3 mDir[2];  // offset: 0xa0
    f32 mLifeRate[2];  // offset: 0xc0
    MtFloat3 mRotKeyframeRate;  // offset: 0xc8
    u32 mLensFlare32b4;  // offset: 0xd4
    u32 mLensFlare32b8;  // offset: 0xd8
    u32 mLensFlare32bc;  // offset: 0xdc
};

class cLightParticle : public cParticle
{
public:
    void initLight(rEffectList::EFL_PARTICLE_LIGHT* pLightParam);
    void initSrcColor(const MtColor& Color);
    void initSrcColorKeyframeRate(u32 Rate);
    void initColor(const MtColor& Color);
    void initAttenuate(f32 AttStart, f32 AttStartAdd, f32 AttEnd, f32 AttEndAdd, f32 Scale);
    u32 getLightType() const;
    u32 getLightMode() const;
    u32 getLightAttribute() const;
    f32 getLightBalance() const;
    const MtColor& getSrcColor() const;
    u32 getSrcColorKeyframeRate() const;
    void setSrcColor(const MtColor& Color);
    void setCurColor(const MtColor& Color);
    void updateCurColor();
    bool updateSrcAttenuate();
    void updateCurAttenuate(f32 Scale);
    MtVector3 calcLightColor(const MtColor& Color);
    MtVector3 interpolateColor(f32 InpRate) const;
    f32 interpolateAttenuateStart(f32 InpRate) const;
    f32 interpolateAttenuateEnd(f32 InpRate) const;
    MtVector4 interpolateSpotLightAttenuate(cParticleSpotLight* pSpotLight, f32 InpRate) const;
protected:
    MtVector3 mColor[2];  // offset: 0x80
    f32 mAttenuateStart[2];  // offset: 0xa0
    f32 mAttenuateEnd[2];  // offset: 0xa8
    MtColor mSrcColor;  // offset: 0xb0
    u32 mSrcColorKeyframeRate : 16;  // offset: 0xb4
    u32 mLightType : 8;  // offset: 0xb4
    u32 mLightMode : 8;  // offset: 0xb4
    u32 mLightAttribute;  // offset: 0xb8
    f32 mLightBalance;  // offset: 0xbc
    f32 mSrcAttenuateStart;  // offset: 0xc0
    f32 mSrcAttenuateEnd;  // offset: 0xc4
    f32 mSrcAttenuateStartAdd;  // offset: 0xc8
    f32 mSrcAttenuateEndAdd;  // offset: 0xcc
};

class cLineParticle : public cParticle
{
public:
    void initSrcHeadColor(const MtColor& Color);
    void initSrcHeadColorKeyframeRate(u32 Rate);
    void initHeadColor(const MtColor& Color);
    void initSrcPlaceColor(const MtColor& Color);
    void initSrcPlaceColorKeyframeRate(u32 Rate);
    void initPlaceColor(const MtColor& Color);
    u32 getLineType() const;
    u32 getLineOfsNum() const;
    u32 getColorPlaceNo() const;
    u32 getColorPlaceType() const;
    bool isColorPlace() const;
    u32 getClothType() const;
    const MtColor& getSrcHeadColor() const;
    const MtColor& getCurHeadColor() const;
    u32 getSrcHeadColorKeyframeRate() const;
    const MtColor& getSrcPlaceColor() const;
    const MtColor& getCurPlaceColor() const;
    u32 getSrcPlaceColorKeyframeRate() const;
    MtColor* getCurColorPtr();
    void setSrcHeadColor(const MtColor& Color);
    void setCurHeadColor(const MtColor& Color);
    void setSrcPlaceColor(const MtColor& Color);
    void setCurPlaceColor(const MtColor& Color);
    void updateCurHeadColor();
    void updateCurPlaceColor();
    MtColor interpolateHeadColor(s32 IntInpRate) const;
    MtColor interpolatePlaceColor(s32 IntInpRate) const;
protected:
    MtColor mColor[2][2];  // offset: 0x78
    MtColor mSrcHeadColor;  // offset: 0x88
    MtColor mSrcPlaceColor;  // offset: 0x8c
    u32 mSrcHeadColorKeyframeRate : 16;  // offset: 0x90
    u32 mSrcPlaceColorKeyframeRate : 16;  // offset: 0x90
    u32 mLineType : 8;  // offset: 0x94
    u32 mLineOfsNum : 8;  // offset: 0x94
    u32 mColorPlaceNo : 8;  // offset: 0x94
    u32 mColorPlaceType : 4;  // offset: 0x94
    u32 mClothType : 4;  // offset: 0x94
};

class cMassBillboard : public cParticle
{
public:
    void initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    void initPatNoKeyframeRate(f32 Rate);
    void initSrcColor(const MtColor& Color);
    void initSrcColorKeyframeRate(u32 Rate);
    void initColor(const MtColor& Color);
    void initSize(f32 Size);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    const MtColor& getSrcColor() const;
    const MtColor& getCurColor() const;
    MtColor* getCurColorPtr();
    u32 getSrcColorKeyframeRate() const;
    void setSrcColor(const MtColor& Color);
    void setCurColor(const MtColor& Color);
    void setCurSize(f32 Size);
    void updatePatNoRate();
    void updateCurColor();
    u32 getSeqPatIndex(f32 InpRate) const;
    rEffectAnim::SEQ_PAT* getSeqPat(rEffectAnim*, f32) const;
    MtColor interpolateColor(s32 IntInpRate) const;
    u32 interpolateSize(f32 InpRate) const;
protected:
    cEffectAnim mAnim;  // offset: 0x78
    f32 mPatNoRate[2];  // offset: 0x88
    MtColor mColor[2];  // offset: 0x90
    f32 mSize[2];  // offset: 0x98
    MtColor mSrcColor;  // offset: 0xa0
    u32 mSrcColorKeyframeRate : 16;  // offset: 0xa4
    u32 mMassBillboard168e : 16;  // offset: 0xa4
};

class cMatrixParticle : public cParticle
{
    friend class cParticleGenerator;
    friend class cParticleGeneratorClothPolygon;
public:
    void initRot(const MtVector3& Rot, const MtVector3& RotAdd);
    void initDir(const MtVector3& Dir);
    const MtVector3& getCurRot() const;
    const MtVector3& getOldRot() const;
    const MtVector3& getRotAdd() const;
    const MtVector3& getCurDir() const;
    const MtVector3& getOldDir() const;
    void setCurRot(const MtVector3& Rot);
    void setRotAdd(const MtVector3&);
    void setCurDir(const MtVector3& Dir);
    void setOldDir(const MtVector3& Dir);
    void updateRot();
    void updateRotAdd(f32 Coef);
    MtVector3 interpolateRot(f32 InpRate) const;
    MtVector3 interpolateDir(f32 InpRate) const;
protected:
    MtVector3 mRot[2];  // offset: 0x80
    MtVector3 mDir[2];  // offset: 0xa0
    MtVector3 mRotAdd;  // offset: 0xc0
};

class cModelParticle : public cMatrixParticle
{
public:
    bool initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param, u32 PatAnimFlag);
    void initPartsNo(f32 PartsNo, f32 PartsSpeed, u32 PrimitiveNo);
    void initSrcColor(const MtColor& Color);
    void initSrcColorKeyframeRate(u32 Rate);
    void initColor(const MtColor& Color);
    void initModelScale(const MtVector3& Scale, const MtVector3& ScaleAdd);
    void initModelAnimFlag(u32 AnimFlag);
    void initTexScrollWorkOffset(u32 Offset);
    void initSubTexScrollWorkOffset(u32 Offset, u32 Num, u32 No);
    void initShadowCastGroup(u32 ShadowCastGroup);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    bool isPatAnim() const;
    u32 getModelAnimFlag() const;
    f32 getPartsNo() const;
    f32 getPartsSpeed() const;
    u32 getPrimitiveNo() const;
    const MtColor& getSrcColor() const;
    const MtColor& getCurColor() const;
    MtColor* getCurColorPtr();
    u32 getSrcColorKeyframeRate() const;
    u32 getTexScrollWorkOffset() const;
    bool isTexScroll() const;
    bool isSubTexScroll() const;
    u32 getSubTexScrollWorkOffset() const;
    u32 getSubTexScrollWorkNum() const;
    bool isUVControl() const;
    MtFloat3 getModelScaleKeyframeRate() const;
    MtVector3 getCurModelScale() const;
    f32 getEnvMapPower() const;
    u32 getShadowCastGroup() const;
    void setPartsNo(f32 PartsNo, u32 PrimitiveNo);
    void setSrcColor(const MtColor& Color);
    void setCurColor(const MtColor& Color);
    void setCurModelScale(const MtVector3& Scale);
    void setEnvMapPower(f32 EnvMapPower);
    void updatePatNoRate();
    void updateCurColor();
    void updateModelScale();
    void updateModelScaleAdd(const MtVector3& ModelScaleAddCoef);
    void interpolateModelTexUVOffset(cPrim::UVOffset* pOffset, rEffectAnim* pAnim, f32 InpRate);
    MtVector3 interpolateModelScale(f32 InpRate) const;
    MtColor interpolateColor(s32 IntInpRate) const;
protected:
    cEffectAnim mAnim;  // offset: 0xd0
    f32 mPatNoRate[2];  // offset: 0xe0
    f32 mPatNoKeyframeRate;  // offset: 0xe8
    u32 mPatAnimFlag : 8;  // offset: 0xec
    u32 mModel08cd : 8;  // offset: 0xec
    u32 mModelAnimFlag : 16;  // offset: 0xec
    MtVector3 mModelScale[2];  // offset: 0xf0
    MtColor mColor[2];  // offset: 0x110
    f32 mEnvMapPower;  // offset: 0x118
    u32 mTexScrollWorkOffset : 16;  // offset: 0x11c
    u32 mSubTexScrollWorkOffset : 16;  // offset: 0x11c
    u32 mPrimitiveNo : 8;  // offset: 0x120
    u32 mSubTexScrollWorkNum : 2;  // offset: 0x120
    u32 mTexScrollKeyframe : 2;  // offset: 0x120
    u32 mShadowCastGroup : 4;  // offset: 0x120
    u32 mSrcColorKeyframeRate : 16;  // offset: 0x120
    MtColor mSrcColor;  // offset: 0x124
    f32 mPartsNo;  // offset: 0x128
    f32 mPartsSpeed;  // offset: 0x12c
    MtVector3 mModelScaleAdd;  // offset: 0x130
};

class cParticleMoveBase : public cParticleMoveCommon
{
public:
    f32 mSpeed;  // offset: 0x20
    f32 mAcceleration;  // offset: 0x24
    f32 mGravity;  // offset: 0x28
    f32 mFallSpeed;  // offset: 0x2c
    union
    {
    public:
        f32 mRotKeyframeRate[3];  // offset: 0x0
        u32 mRotKeyframeRandom[3];  // offset: 0x0
    };  // offset: 0x30
    f32 mSpeedKeyframeRate;  // offset: 0x3c
    f32 mFallSpeedKeyframeRate;  // offset: 0x40
    u32 mMoveStatus : 16;  // offset: 0x44
    u32 mReleaseTimer : 16;  // offset: 0x44
    f32 mDistance[2];  // offset: 0x48
};

class cParticleMoveMul : public cParticleMoveBase
{
public:
    MtVector3 mSpeedVec;  // offset: 0x50
};

class cParticleMovePathChain : public cParticleMoveBase
{
public:
    MtVector3 mOfs;  // offset: 0x50
    MtVector3 mRot;  // offset: 0x60
};

class cParticleMovePathKeyframe : public cParticleMoveBase
{
public:
    cEffectStrip mStrip;  // offset: 0x50
    MtVector3 mRot;  // offset: 0x70
    MtFloat3 mOfsKeyframeRate;  // offset: 0x80
    u32 mMovePathKeyframe327c;  // offset: 0x8c
};

class cParticleMovePathLine : public cParticleMoveBase
{
public:
    cEffectStrip mStrip;  // offset: 0x50
    MtVector3 mRot;  // offset: 0x70
};

class cParticleMovePathStrip : public cParticleMoveBase
{
public:
    cEffectStrip mStrip;  // offset: 0x50
    MtVector3 mRot;  // offset: 0x70
    f32 mDistanceRate[2];  // offset: 0x80
    u32 mReachFrame : 16;  // offset: 0x88
    u32 mReachTimer : 16;  // offset: 0x88
    u32 mMovePathStrip327c;  // offset: 0x8c
};

class cParticleMoveSpin : public cParticleMoveMul
{
public:
    MtVector3 getCirclePos(const MtVector3& Scale, u32 RotOrder) const;
    MtVector3 getCirclePos(const MtVector3& Scale, u32 RotOrder, u32 RotAxisType) const;
public:
    MtVector3 mCircleCenterPos;  // offset: 0x60
    MtVector3 mCircleRot;  // offset: 0x70
    MtVector3 mCircleRotAdd;  // offset: 0x80
    f32 mCircleRadius;  // offset: 0x90
    f32 mCircleRadiusAdd;  // offset: 0x94
    f32 mCircleAngle;  // offset: 0x98
    f32 mCircleAngleAdd;  // offset: 0x9c
};

class cPolygon : public cMatrixParticle
{
    friend class cParticleGeneratorClothPolygon;
    friend class cParticleGeneratorPolygon;
public:
    struct CLOTH_POLYGON_PARAM;
    struct ADHESION_PARAM;
public:
    using CLOTH_POLYGON_PARAM = cPolygon::CLOTH_POLYGON_PARAM;
    using ADHESION_PARAM = cPolygon::ADHESION_PARAM;
public:
    struct CLOTH_POLYGON_PARAM
    {
    public:
        u32 ChainNum : 8;  // offset: 0x0
        u32 VertexNum : 8;  // offset: 0x0
        u32 Offset : 16;  // offset: 0x0
    };
public:
    struct ADHESION_PARAM
    {
    public:
        u32 InfoNum : 16;  // offset: 0x0
        u32 UpdateFlag : 8;  // offset: 0x0
        u32 Param0803 : 8;  // offset: 0x0
    };
public:
    bool initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    void initTexScrollWorkOffset(u32 Offset);
    void initSrcColor(const MtColor& Color);
    void initSrcColorKeyframeRate(u32 Rate);
    void initColor(const MtColor& Color);
    void initWidth(f32 Width, f32 WidthAdd);
    void initHeight(f32 Height, f32 HeightAdd);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    u32 getTexScrollWorkOffset() const;
    bool isTexScroll() const;
    const MtColor& getSrcColor() const;
    const MtColor& getCurColor() const;
    MtColor* getCurColorPtr();
    u32 getSrcColorKeyframeRate() const;
    f32 getCurWidth() const;
    f32 getWidthAdd() const;
    f32 getHeightAdd() const;
    f32 getNextWidth() const;
    f32 getNextHeight() const;
    f32 getTangentCoef() const;
    u32 getBinormalFlag() const;
    u32 getTangentFlag() const;
    void setSrcColor(const MtColor& Color);
    void setCurColor(const MtColor& Color);
    void setCurWidth(f32 Width);
    void setCurHeight(f32 Height);
    void updatePatNoRate();
    void updateCurColor();
    rEffectAnim::SEQ_PAT* getSeqPat(rEffectAnim* pAnim, f32 InpRate) const;
    MtFloat2 interpolateTexScrollOffset(f32 InpRate) const;
    MtColor interpolateColor(s32 IntInpRate) const;
    f32 interpolateWidth(f32 InpRate) const;
    f32 interpolateHeight(f32 InpRate) const;
    void initAdhesion();
    void setAdhesionSizeUpdate();
    void setAlwaysAdhesionUpdate();
    void clearAdhesionUpdate();
    void setAdhesionInfoNum(u32 Num);
    bool isAdhesionUpdate() const;
    u32 getAdhesionInfoNum() const;
    void initClothPolygon(rEffectList::EFL_PARTICLE_CLOTH_POLYGON* pClothPolygonParam);
    u32 getClothPolygonChainNum() const;
    u32 getClothPolygonVertexNum() const;
    u32 getClothPolygonOffset() const;
    void drawClothPolygon(cPrim* pPrim, MtVector3* pPosBuff, rEffectAnim::SEQ_PAT* pSeqPat, const cClothPolygonDrawParam& DrawParam);
protected:
    cEffectAnim mAnim;  // offset: 0xd0
    f32 mWidth[2];  // offset: 0xe0
    f32 mHeight[2];  // offset: 0xe8
    MtColor mColor[2];  // offset: 0xf0
    f32 mPatNoRate[2];  // offset: 0xf8
    f32 mTangentCoef;  // offset: 0x100
    u32 mBinormalFlag : 8;  // offset: 0x104
    u32 mTangentFlag : 8;  // offset: 0x104
    u32 mTexScrollWorkOffset : 16;  // offset: 0x104
    union
    {
    public:
        cPolygon::CLOTH_POLYGON_PARAM mClothPolygonParam;  // offset: 0x0
        cPolygon::ADHESION_PARAM mAdhesionParam;  // offset: 0x0
    };  // offset: 0x108
    u32 mSrcColorKeyframeRate : 16;  // offset: 0x10c
    u32 mPolygon16ee : 16;  // offset: 0x10c
    MtColor mSrcColor;  // offset: 0x110
    f32 mWidthAdd;  // offset: 0x114
    f32 mHeightAdd;  // offset: 0x118
    f32 mPatNoKeyframeRate;  // offset: 0x11c
};

class cPolygonStrip : public cLineParticle
{
    friend class cParticleGeneratorPolygonStrip;
public:
    void initPolygonStrip(rEffectList::EFL_PARTICLE_POLYGON_STRIP* pPolygonStripParam);
    void initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    void initRot(const MtVector3& Rot, const MtVector3& RotAdd);
    void initWidth(f32 Width, f32 WidthAdd);
    void initOldStripPos();
    void initTimer(u32 StripTimer, u32 FollowTimer);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    const MtVector3& getOldRot() const;
    const MtVector3& getCurRot() const;
    const MtVector3& getRotAdd() const;
    const MtVector3& getCurStripPos(u32 No) const;
    f32 getWidthAdd() const;
    f32 getNextWidth() const;
    u32 getStripTimer() const;
    void setCurRot(const MtVector3& Rot);
    void setRotAdd(const MtVector3& RotAdd);
    void setCurWidth(f32 Width);
    void updatePatNoRate();
    void updateOldStripPos(const MtVector3& AxisVec);
    void updateCurStripPos(const MtVector3& AxisVec);
    void updateStripTimer();
    bool updateFollowTimer();
    void applyWorldOffsetStripPos(const MtVector3& Offset);
    rEffectAnim::SEQ_PAT* getSeqPat(rEffectAnim* pAnim, f32 InpRate) const;
    MtVector3 interpolateStripPos(u32 No, f32 InpRate) const;
    bool interpolateDrawParam(cPrimDrawParam& DrawParam, s32 IntInpRate, s32 Transparency) const;
protected:
    cEffectAnim mAnim;  // offset: 0x98
    f32 mPatNoRate[2];  // offset: 0xa8
    f32 mPatNoKeyframeRate;  // offset: 0xb0
    f32 mWidthPlaceRate;  // offset: 0xb4
    MtVector3 mStripPos[2][2];  // offset: 0xc0
    MtVector3 mRot[2];  // offset: 0x100
    f32 mWidth[2];  // offset: 0x120
    f32 mWidthAdd;  // offset: 0x128
    u32 mStripTimer : 16;  // offset: 0x12c
    u32 mFollowTimer : 16;  // offset: 0x12c
    MtVector3 mRotAdd;  // offset: 0x130
};

class cPolyline : public cLineParticle
{
public:
    void initPolyline(rEffectList::EFL_PARTICLE_POLYLINE* pPolylineParam);
    bool initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    void initTexScrollWorkOffset(u32 Offset);
    void initSrcHeadSize(f32 Size, f32 SizeAdd);
    void initHeadSize(f32 Size);
    void initSrcPlaceSize(f32 Size, f32 SizeAdd);
    void initPlaceSize(f32 Size);
    void initPatRepeatCoef(f32 Coef);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    u32 getTexScrollWorkOffset() const;
    bool isTexScroll() const;
    f32 getPatRepeatCoef() const;
    u32 getSizePlaceNo() const;
    u32 getSizePlaceType() const;
    bool isSizePlace() const;
    f32 getSrcHeadSize() const;
    f32 getSrcHeadSizeAdd() const;
    f32 getSrcPlaceSize() const;
    f32 getSrcPlaceSizeAdd() const;
    f32 getCurHeadSize() const;
    f32 getCurPlaceSize() const;
    void setSrcHeadSize(f32 Size);
    void setSrcPlaceSize(f32 Size);
    void setCurHeadSize(f32 Size);
    void setCurPlaceSize(f32 Size);
    void updatePatNoRate();
    nPrim::Rect getSeqPatRect(rEffectAnim* pAnim, f32 InpRate) const;
    MtFloat2 interpolateTexScrollOffset(f32 InpRate) const;
    f32 interpolateHeadSize(f32 InpRate) const;
    f32 interpolatePlaceSize(f32 InpRate) const;
protected:
    cEffectAnim mAnim;  // offset: 0x98
    f32 mPatNoRate[2];  // offset: 0xa8
    f32 mPatNoKeyframeRate;  // offset: 0xb0
    u32 mSizePlaceNo : 8;  // offset: 0xb4
    u32 mSizePlaceType : 4;  // offset: 0xb4
    u32 mPolyline049c : 4;  // offset: 0xb4
    u32 mPolyline089d : 8;  // offset: 0xb4
    u32 mTexScrollWorkOffset : 16;  // offset: 0xb8
    f32 mHeadSize[2];  // offset: 0xbc
    f32 mPlaceSize[2];  // offset: 0xc4
    f32 mSrcHeadSize;  // offset: 0xcc
    f32 mSrcHeadSizeAdd;  // offset: 0xd0
    f32 mSrcPlaceSize;  // offset: 0xd4
    f32 mSrcPlaceSizeAdd;  // offset: 0xd8
};

class cPrimModel : public cMatrixParticle
{
public:
    void initPrimModel(rEffectList::EFL_PARTICLE_PRIM_MODEL* pPrimModelParam);
    bool initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    void initTexScrollWorkOffset(u32 Offset);
    void initSrcHeadColor(const MtColor& Color);
    void initSrcHeadColorKeyframeRate(u32 Rate);
    void initHeadColor(const MtColor& Color);
    void initSrcPlaceColor(const MtColor& Color);
    void initSrcPlaceColorKeyframeRate(u32 Rate);
    void initPlaceColor(const MtColor& Color);
    void initModelScale(const MtVector3& Scale, const MtVector3& ScaleAdd);
    void initUpperRadius(f32 Radius, f32 RadiusAdd);
    void initLowerRadius(f32 Radius, f32 RadiusAdd);
    void initUpperHeight(f32 Height, f32 HeightAdd);
    void initLowerHeight(f32 Height, f32 HeightAdd);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    u32 getTexScrollWorkOffset() const;
    bool isTexScroll() const;
    s32 getColorPlaceNo() const;
    u32 getColorPlaceType() const;
    bool isColorPlace() const;
    const MtColor& getSrcHeadColor() const;
    const MtColor& getCurHeadColor() const;
    u32 getSrcHeadColorKeyframeRate() const;
    const MtColor& getSrcPlaceColor() const;
    const MtColor& getCurPlaceColor() const;
    u32 getSrcPlaceColorKeyframeRate() const;
    MtColor* getCurColorPtr();
    MtFloat3 getModelScaleKeyframeRate() const;
    MtVector3 getCurModelScale() const;
    f32 getUpperRadiusKeyframeRate() const;
    f32 getLowerRadiusKeyframeRate() const;
    f32 getUpperHeightKeyframeRate() const;
    f32 getLowerHeightKeyframeRate() const;
    void setSrcHeadColor(const MtColor& Color);
    void setCurHeadColor(const MtColor& Color);
    void setSrcPlaceColor(const MtColor& Color);
    void setCurPlaceColor(const MtColor& Color);
    void setCurModelScale(const MtVector3& Scale);
    void setCurUpperRadius(f32 Size);
    void setCurLowerRadius(f32 Size);
    void setCurUpperHeight(f32 Size);
    void setCurLowerHeight(f32 Size);
    void updatePatNoRate();
    void updateCurHeadColor();
    void updateCurPlaceColor();
    void updateModelScale();
    void updateUpperRadius();
    void updateLowerRadius();
    void updateUpperHeight();
    void updateLowerHeight();
    rEffectAnim::SEQ_PAT* getSeqPat(rEffectAnim* pAnim, f32 InpRate) const;
    MtFloat2 interpolateTexScrollOffset(f32 InpRate) const;
    MtVector3 interpolateModelScale(f32 InpRate) const;
    bool interpolateDrawParam(cPrimDrawParam& DrawParam, f32 InpRate, s32 IntInpRate, s32 Transparency) const;
protected:
    cEffectAnim mAnim;  // offset: 0xd0
    MtVector3 mModelScale[2];  // offset: 0xe0
    MtVector4 mParam[2];  // offset: 0x100
    MtColor mColor[2][2];  // offset: 0x120
    f32 mPatNoRate[2];  // offset: 0x130
    u32 mTexScrollWorkOffset : 16;  // offset: 0x138
    u32 mColorPlaceNo : 16;  // offset: 0x138
    u32 mColorPlaceType : 4;  // offset: 0x13c
    u32 mPrimModel0411c : 4;  // offset: 0x13c
    u32 mPrimModel0811d : 8;  // offset: 0x13c
    u32 mPrimModel0811e : 8;  // offset: 0x13c
    u32 mPrimModel0811f : 8;  // offset: 0x13c
    MtColor mSrcHeadColor;  // offset: 0x140
    MtColor mSrcPlaceColor;  // offset: 0x144
    u32 mSrcHeadColorKeyframeRate : 16;  // offset: 0x148
    u32 mSrcPlaceColorKeyframeRate : 16;  // offset: 0x148
    f32 mPatNoKeyframeRate;  // offset: 0x14c
    MtVector3 mModelScaleAdd;  // offset: 0x150
    f32 mRadiusAdd[2];  // offset: 0x160
    f32 mHeightAdd[2];  // offset: 0x168
};

class cTexline : public cLineParticle
{
public:
    void initTexline(rEffectList::EFL_PARTICLE_TEXLINE* pTexlineParam);
    void initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    void updatePatNoRate();
    rEffectAnim::SEQ_PAT* getSeqPat(rEffectAnim* pAnim, f32 InpRate) const;
protected:
    cEffectAnim mAnim;  // offset: 0x98
    f32 mPatNoRate[2];  // offset: 0xa8
    f32 mPatNoKeyframeRate;  // offset: 0xb0
    u32 mTexline329c;  // offset: 0xb4
};

class cAxisPolygon : public cPolygon
{
public:
    void initModelScale(const MtVector3& Scale, const MtVector3& ScaleAdd);
    MtFloat3 getModelScaleKeyframeRate() const;
    void setCurModelScale(const MtVector3& Scale);
    void updateModelScale();
    MtVector3 interpolateModelScale(f32 InpRate) const;
protected:
    MtVector3 mModelScale[2];  // offset: 0x120
    MtVector3 mModelScaleAdd;  // offset: 0x140
};

class cBillboardStrip : public cLineParticle
{
public:
    void initBillboardStrip(rEffectList::EFL_PARTICLE_BILLBOARD_STRIP* pBillboardStripParam);
    void initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    void initSize(f32 Size);
    void initAngle(f32 Angle, f32 AngleAdd);
    void initAspectRatio(f32 AspectRatio, f32 AspectRatioAdd);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    f32 getOldAngle() const;
    f32 getAngleAdd() const;
    f32 getOldAspectRatio() const;
    f32 getAspectRatioAdd() const;
    u32 getVertexInterpolateNum() const;
    void setCurSize(f32 Size);
    void setCurAngle(f32 Angle);
    void setAngleAdd(f32 AngleAdd);
    void setCurAspectRatio(f32 AspectRatio);
    void updatePatNoRate();
    nPrim::Rect getSeqPatRect(rEffectAnim* pAnim, f32 InpRate) const;
    bool interpolateDrawParam(cPrimDrawParam& DrawParam, f32 InpRate, s32 IntInpRate, s32 Transparency) const;
    void draw(cPrim* pPrim, MtVector3* pPos, u32 VertexNum, const nPrim::Rect& Rect, const cPrimDrawParam& DrawParam);
protected:
    cEffectAnim mAnim;  // offset: 0x98
    MtVector4 mParam[2];  // offset: 0xb0
    f32 mPatNoKeyframeRate;  // offset: 0xd0
    f32 mAngleAdd;  // offset: 0xd4
    f32 mAspectRatioAdd;  // offset: 0xd8
    u32 mVertexInterpolateNum : 8;  // offset: 0xdc
    u32 mBillboardStrip08bd : 8;  // offset: 0xdc
    u32 mBillboardStrip08be : 8;  // offset: 0xdc
    u32 mBillboardStrip08bf : 8;  // offset: 0xdc
};

class cLightShaft : public cMatrixParticle
{
public:
    void initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param);
    void initSrcColor(const MtColor& Color);
    void initSrcColorKeyframeRate(u32 Rate);
    void initColor(const MtColor& Color);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate() const;
    const MtColor& getSrcColor() const;
    const MtColor& getCurColor() const;
    MtColor* getCurColorPtr();
    u32 getSrcColorKeyframeRate() const;
    void setSrcColor(const MtColor& Color);
    void setCurColor(const MtColor& Color);
    void updatePatNoRate();
    void updateCurColor();
    rEffectAnim::SEQ_PAT* getSeqPat(rEffectAnim* pAnim, f32 InpRate) const;
    nPrim::Rect getSeqPatRect(rEffectAnim* pAnim, f32 InpRate) const;
    bool interpolateDrawParam(cPrimDrawParam& DrawParam, f32 InpRate, s32 IntInpRate, s32 Transparency) const;
    MtVector4 calcLightShaftColor(s32 IntInpRate);
protected:
    cEffectAnim mAnim;  // offset: 0xd0
    f32 mPatNoRate[2];  // offset: 0xe0
    MtColor mColor[2];  // offset: 0xe8
    MtColor mSrcColor;  // offset: 0xf0
    u32 mSrcColorKeyframeRate : 16;  // offset: 0xf4
    u32 mLightShaft16d6 : 16;  // offset: 0xf4
    f32 mPatNoKeyframeRate;  // offset: 0xf8
    u32 mLightShaft32dc;  // offset: 0xfc
};

class cLine : public cLineParticle
{
public:
    void initLine(rEffectList::EFL_PARTICLE_LINE* pLineParam);
};

class cParticleMoveAdd : public cParticleMoveBase
{
public:
    MtVector3 mSpeedVec;  // offset: 0x50
    MtVector3 mAccelerationVec;  // offset: 0x60
};

// Included after the classes: the generic bodies below need these complete.
#include "cEffect.h"

inline MtFloat3 cAxisPolygon::getModelScaleKeyframeRate() const {
    return MtFloat3(mModelScaleAdd.x, mModelScaleAdd.y, mModelScaleAdd.z);
}

inline void cAxisPolygon::initModelScale(const MtVector3& Scale, const MtVector3& ScaleAdd) {
    mModelScale[0] = mModelScale[1] = Scale;
    mModelScaleAdd = ScaleAdd;
    if ((mStatus & PTCL_STATUS_SYMMETRY) != 0) {
        mModelScale[0].x = mModelScale[1].x = -mModelScale[0].x;
        if ((mStatus & PTCL_STATUS_KEYFRAME_MODEL_SCALE) == 0) {
            mModelScaleAdd.x = -mModelScaleAdd.x;
        }
    }
}

inline MtVector3 cAxisPolygon::interpolateModelScale(f32 InpRate) const {
    const MtVector3 t0 = mModelScale[mOldDataIndex] * mScale[mOldDataIndex];
    const MtVector3 t1 = mModelScale[mCurDataIndex] * mScale[mCurDataIndex];
    f32 t2 = 1.0f - InpRate;
    MtVector3 t3;
    t3.x = t0.x * t2 + t1.x * InpRate;
    t3.y = t0.y * t2 + t1.y * InpRate;
    t3.z = t0.z * t2 + t1.z * InpRate;
    return t3;
}

inline void cAxisPolygon::setCurModelScale(const MtVector3& Scale) {
    mModelScale[mCurDataIndex] = Scale;
}

inline void cAxisPolygon::updateModelScale() {
    mModelScale[mCurDataIndex] = mModelScale[mOldDataIndex] + mModelScaleAdd;
}

inline f32 cBillboard::getAngleAdd() const {
    return mAngleAdd;
}

inline cEffectAnim* cBillboard::getAnim() {
    return &mAnim;
}

inline const MtColor& cBillboard::getCurColor() const {
    return mColor[mCurDataIndex];
}

inline MtColor* cBillboard::getCurColorPtr() {
    return &mColor[mCurDataIndex];
}

inline f32 cBillboard::getOldAngle() const {
    return mParam[mOldDataIndex].y;
}

inline f32 cBillboard::getPatNoKeyframeRate() const {
    return mPatNoKeyframeRate;
}

inline const MtColor& cBillboard::getSrcColor() const {
    return mSrcColor;
}

inline void cBillboard::initAngle(f32 Angle, f32 AngleAdd) {
    if ((getStatus() & PTCL_STATUS_SYMMETRY) != 0) {
        mParam[0].y = mParam[1].y = -Angle;
        if ((getStatus() & PTCL_STATUS_CALC_ANGLE) != 0) {
            mAngleAdd = -AngleAdd;
        } else {
            mAngleAdd = AngleAdd;
        }
    } else {
        mParam[0].y = mParam[1].y = Angle;
        mAngleAdd = AngleAdd;
    }
}

inline void cBillboard::initAspectRatio(f32 AspectRatio, f32 AspectRatioAdd) {
    mParam[0].z = mParam[1].z = AspectRatio;
    mAspectRatioAdd = AspectRatioAdd;
}

inline void cBillboard::initColor(const MtColor& Color) {
    mColor[0] = mColor[1] = Color;
}

inline void cBillboard::initSize(f32 Size) {
    mParam[0].x = mParam[1].x = Size;
}

inline void cBillboard::initSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cBillboard::initSrcColorKeyframeRate(u32 Rate) {
    mSrcColorKeyframeRate = Rate;
}

inline void cBillboard::setAngleAdd(f32 AngleAdd) {
    mAngleAdd = AngleAdd;
}

inline void cBillboard::setCurAngle(f32 Angle) {
    mParam[mCurDataIndex].y = Angle;
}

inline void cBillboard::setCurColor(const MtColor& Color) {
    mColor[mCurDataIndex] = Color;
}

inline void cBillboard::setCurSize(f32 Size) {
    mParam[mCurDataIndex].x = Size;
}

inline void cBillboard::updateCurColor() {
    mColor[mCurDataIndex] = mSrcColor;
}

inline void cBillboard::updatePatNoRate() {
    mParam[mCurDataIndex].w = mAnim.getPatNoRate();
}

inline f32 cBillboardStrip::getAngleAdd() const {
    // unproven
    return mAngleAdd;
}

inline cEffectAnim* cBillboardStrip::getAnim() {
    // unproven
    return &mAnim;
}

inline f32 cBillboardStrip::getAspectRatioAdd() const {
    // unproven
    return mAspectRatioAdd;
}

inline f32 cBillboardStrip::getOldAngle() const {
    // unproven
    return mParam[mOldDataIndex].y;
}

inline f32 cBillboardStrip::getOldAspectRatio() const {
    // unproven
    return mParam[mOldDataIndex].z;
}

inline f32 cBillboardStrip::getPatNoKeyframeRate() const {
    // unproven
    return mPatNoKeyframeRate;
}

inline nPrim::Rect cBillboardStrip::getSeqPatRect(rEffectAnim* pAnim, f32 InpRate) const {
    return mAnim.getSeqPat(pAnim, mParam[mOldDataIndex].w, mParam[mCurDataIndex].w, InpRate)->Rect;
}

inline void cBillboardStrip::initAngle(f32 Angle, f32 AngleAdd) {
    if ((getStatus() & PTCL_STATUS_SYMMETRY) != 0) {
        mParam[0].y = mParam[1].y = -Angle;
        if ((getStatus() & PTCL_STATUS_CALC_ANGLE) != 0) {
            mAngleAdd = -AngleAdd;
        } else {
            mAngleAdd = AngleAdd;
        }
    } else {
        mParam[0].y = mParam[1].y = Angle;
        mAngleAdd = AngleAdd;
    }
}

inline void cBillboardStrip::initAspectRatio(f32 AspectRatio, f32 AspectRatioAdd) {
    mParam[0].z = mParam[1].z = AspectRatio;
    mAspectRatioAdd = AspectRatioAdd;
}

inline void cBillboardStrip::initBillboardStrip(rEffectList::EFL_PARTICLE_BILLBOARD_STRIP* pBillboardStripParam) {
    mLineType = pBillboardStripParam->LineType;
    mLineOfsNum = pBillboardStripParam->LineOfsNum;
    mColorPlaceNo = pBillboardStripParam->ColorPlaceNo;
    mColorPlaceType = pBillboardStripParam->ColorPlaceType;
    mClothType = 4;
    mVertexInterpolateNum = pBillboardStripParam->VertexInterpolateNum;
}

inline void cBillboardStrip::initSize(f32 Size) {
    mParam[0].x = mParam[1].x = Size;
}

inline void cBillboardStrip::setAngleAdd(f32 AngleAdd) {
    // unproven
    mAngleAdd = AngleAdd;
}

inline void cBillboardStrip::setCurAngle(f32 Angle) {
    // unproven
    mParam[mCurDataIndex].y = Angle;
}

inline void cBillboardStrip::setCurAspectRatio(f32 AspectRatio) {
    // unproven
    mParam[mCurDataIndex].z = AspectRatio;
}

inline void cBillboardStrip::setCurSize(f32 Size) {
    // unproven
    mParam[mCurDataIndex].x = Size;
}

inline void cBillboardStrip::updatePatNoRate() {
    // unproven
    mParam[mCurDataIndex].w = mAnim.getPatNoRate();
}

inline cClothPolygonDrawParam::cClothPolygonDrawParam(rEffectList::ResourceInfo* pResourceInfo, s32 OtDepth, s32 Zofs, f32 InpRate, s32 IntInpRate, bool LightingFlag) {
    mColor = MtColor::Black;
    mOtDepth = OtDepth;
    mZofs = Zofs;
    mInpRate = InpRate;
    mIntInpRate = IntInpRate;
    mLightingFlag = LightingFlag;
}

inline MtVector3 cClothStraight::getSubPos(const MtMatrix& Wmat) const {
    return mSubOfs.transform(Wmat);
}

inline MtVector3* cClothVertex::getPosArray() {
    return mPos;
}

inline void cEffectChain::applyWorldOffset(const MtVector3& Offset) {
    mWorldPos += Offset;
}

inline MtVector3 cEffectChain::blendChainVector(const MtVector3& Vec0, const MtVector3& Vec1, u32 No, u32 Max) {
    f32 rate1 = static_cast<f32>(No) / static_cast<f32>(Max);
    f32 rate0 = 1.0f - rate1;
    if (mBlendRate < 0.5f) {
        rate0 += rate1 * (1.0f - mBlendRate * 2.0f);
        rate1 = 1.0f - rate0;
    } else if (mBlendRate > 0.5f) {
        rate1 += rate0 * ((mBlendRate - 0.5f) * 2.0f);
        rate0 = 1.0f - rate1;
    }
    return Vec0 * rate0 + Vec1 * rate1;
}

inline MtVector3* cEffectChain::getChainOfs(u32 DataIndex) const {
    return getChainSpd() + mOfsNum * (DataIndex + 1);
}

inline MtVector3* cEffectChain::getChainSpd() const {
    return reinterpret_cast<MtVector3*>(reinterpret_cast<u8*>(const_cast<cEffectChain*>(this)) + sizeof(cEffectChain));
}

inline MtVector3* cEffectClothPolygon::getClothPolygonOfs(u32 ChainNo) const {
    return reinterpret_cast<MtVector3*>(reinterpret_cast<uintptr>(this + 1) + ChainNo * mVertexBuffSize) + mOfsNum;
}

inline MtVector3* cEffectClothPolygon::getClothPolygonSpd(u32 ChainNo) const {
    return reinterpret_cast<MtVector3*>(reinterpret_cast<uintptr>(this + 1) + ChainNo * mVertexBuffSize);
}

inline MtVector3* cEffectClothPolygon::getClothPolygonWorldPos(u32 ChainNo) const {
    return reinterpret_cast<MtVector3*>(reinterpret_cast<uintptr>(this + 1) + ChainNo * mVertexBuffSize) + mOfsNum * 2;
}

inline void cEffectStrip::init(const MtVector3& Ofs) {
    // unproven
    mOfs = Ofs;
    mPartsNo = 0;
    mRno = 0;
    mCalcDirFlag = 0;
    mCalcWorldDirFlag = 0;
    mSkiningFlag = 0;
    mPathLoopFlag = 0;
    mStripReserved0413 = 0;
    mVertexNo = 0;
    mVertexNum = 0;
    mBlendRate0 = 0.0f;
    mBlendRate1 = 0.0f;
}

inline MtVector3 cFilterParticle::calcFilterColor(const MtVector3& FilterColor) {
    if ((mStatus & (PTCL_STATUS_UNIQUE0 | PTCL_STATUS_UNIQUE1)) == 0) {
        return FilterColor;
    }
    MtVector3 color = FilterColor;
    f32 intensity = 1.0f;
    for (u32 ctr = 0; ctr < 3; ctr++) {
        if (color[ctr] > intensity) {
            intensity = color[ctr];
        }
    }
    if (intensity > 1.0f) {
        f32 rate = 1.0f / intensity;
        color.x *= rate;
        color.y *= rate;
        color.z *= rate;
    }
    if (mStatus & PTCL_STATUS_UNIQUE1) {
        intensity = mSrcIntensity;
    }
    if (mStatus & PTCL_STATUS_UNIQUE0) {
        color.x = static_cast<f32>(mSrcColor.r) / 255.0f;
        color.y = static_cast<f32>(mSrcColor.g) / 255.0f;
        color.z = static_cast<f32>(mSrcColor.b) / 255.0f;
    }
    return MtVector3(intensity * color.x, intensity * color.y, intensity * color.z);
}

inline MtVector4 cFilterParticle::calcFilterColor(const MtVector4& FilterColor) {
    if ((mStatus & (PTCL_STATUS_UNIQUE0 | PTCL_STATUS_UNIQUE1)) == 0) {
        return FilterColor;
    }
    MtVector3 color = FilterColor;
    f32 alpha = FilterColor.w;
    f32 intensity = 1.0f;
    for (u32 ctr = 0; ctr < 3; ctr++) {
        if (color[ctr] > intensity) {
            intensity = color[ctr];
        }
    }
    if (intensity > 1.0f) {
        f32 rate = 1.0f / intensity;
        color.x *= rate;
        color.y *= rate;
        color.z *= rate;
    }
    if (mStatus & PTCL_STATUS_UNIQUE1) {
        intensity = mSrcIntensity;
    }
    if (mStatus & PTCL_STATUS_UNIQUE0) {
        color.x = static_cast<f32>(mSrcColor.r) / 255.0f;
        color.y = static_cast<f32>(mSrcColor.g) / 255.0f;
        color.z = static_cast<f32>(mSrcColor.b) / 255.0f;
        alpha = static_cast<f32>(mSrcColor.a) / 255.0f;
    }
    return MtVector4(intensity * color.x, intensity * color.y, intensity * color.z, alpha);
}

inline MtVector3 cFilterParticle::calcFilterGamma(const MtVector3& Gamma, f32 LifeRate) const {
    return MtVector3::One + (Gamma - MtVector3::One) * LifeRate;
}

inline u32 cFilterParticle::getSrcColorKeyframeRate() const {
    return mSrcColorKeyframeRate;
}

inline void cFilterParticle::initSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cFilterParticle::initSrcColorKeyframeRate(u32 Rate) {
    mSrcColorKeyframeRate = Rate;
}

inline MtVector4 cFilterParticle::interpolateColor(f32 InpRate) const {
    return MtVector4::lerp(mColor[mOldDataIndex], mColor[mCurDataIndex], InpRate);
}

inline f32 cFilterParticle::interpolateLifeRate(f32 InpRate) const {
    return (mLifeRate[mCurDataIndex] - mLifeRate[mOldDataIndex]) * InpRate + mLifeRate[mOldDataIndex];
}

inline MtVector4 cFilterParticle::interpolateParam(f32 InpRate) const {
    return MtVector4::lerp(mParam[mOldDataIndex], mParam[mCurDataIndex], InpRate);
}

inline void cFilterParticle::setSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline u32 cForceParticle::getGrassDelayOfsNum() const {
    return mGrassDelayOfsNum;
}

inline u32 cForceParticle::getGrassWindGroup() const {
    return mGrassWindGroup;
}

inline u32 cForceParticle::getGrassWindType() const {
    return mGrassWindType;
}

inline void cForceParticle::initForce(rEffectList::EFL_PARTICLE_FORCE* pForceParam) {
    // unproven
    mGrassWindType = pForceParam->GrassWindType;
    mGrassDelayOfsNum = pForceParam->DelayOfsNum;
    mGrassWindGroup = pForceParam->GrassWindGroup;
}

inline f32 cHitParticle::interpolateHitRadius(f32 InpRate) const {
    return (mHitRadius[getCurDataIndex()] - mHitRadius[getOldDataIndex()]) * InpRate + mHitRadius[getOldDataIndex()];
}

inline const MtFloat3& cLensFlare::getRotKeyframeRate() const {
    return mRotKeyframeRate;
}

inline void cLensFlare::initDir(const MtVector3& Dir, const MtMatrix& Wmat) {
    mLocalDir[0] = mLocalDir[1] = Dir;
    mDir[0] = mDir[1] = Dir.transformNormal(Wmat);
}

inline void cLensFlare::initRotKeyframeRate(const MtFloat3 KeyframeRate) {
    mRotKeyframeRate = KeyframeRate;
}

inline MtVector3 cLensFlare::interpolateDir(f32 InpRate) const {
    const MtVector3& t0 = mDir[mOldDataIndex];
    const MtVector3& t1 = mDir[mCurDataIndex];
    f32 t2 = 1.0f - InpRate;
    MtVector3 Dir;
    Dir.x = t0.x * t2 + t1.x * InpRate;
    Dir.y = t0.y * t2 + t1.y * InpRate;
    Dir.z = t0.z * t2 + t1.z * InpRate;
    return Dir;
}

inline s32 cLensFlare::interpolateLifeRate(f32 InpRate) const {
    return static_cast<s32>(((mLifeRate[mCurDataIndex] - mLifeRate[mOldDataIndex]) * InpRate + mLifeRate[mOldDataIndex]) * 256.0f);
}

inline void cLensFlare::setCurLifeRate(f32 LifeRate) {
    mLifeRate[mCurDataIndex] = LifeRate;
}

inline void cLensFlare::setCurLocalDir(const MtVector3& Dir) {
    mLocalDir[mCurDataIndex] = Dir;
}

inline void cLensFlare::updateCurDir(const MtMatrix& Wmat) {
    mDir[mCurDataIndex] = mLocalDir[mCurDataIndex].transformNormal(Wmat);
}

inline MtVector3 cLightParticle::calcLightColor(const MtColor& Color) {
    // unproven
    return MtVector3(Color.r, Color.g, Color.b) * (Color.a * mSrcIntensity / 65025.0f);
}

inline u32 cLightParticle::getLightType() const {
    return mLightType;
}

inline const MtColor& cLightParticle::getSrcColor() const {
    return mSrcColor;
}

inline u32 cLightParticle::getSrcColorKeyframeRate() const {
    return mSrcColorKeyframeRate;
}

inline void cLightParticle::initAttenuate(f32 AttStart, f32 AttStartAdd, f32 AttEnd, f32 AttEndAdd, f32 Scale) {
    mSrcAttenuateStart = AttStart;
    mSrcAttenuateEnd = AttEnd;
    mSrcAttenuateStartAdd = AttStartAdd;
    mSrcAttenuateEndAdd = AttEndAdd;
    mAttenuateStart[0] = mAttenuateStart[1] = AttStart * Scale;
    mAttenuateEnd[0] = mAttenuateEnd[1] = AttEnd * Scale;
}

inline void cLightParticle::initColor(const MtColor& Color) {
    mColor[0] = mColor[1] = calcLightColor(Color);
}

inline void cLightParticle::initSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cLightParticle::initSrcColorKeyframeRate(u32 Rate) {
    mSrcColorKeyframeRate = Rate;
}

inline void cLightParticle::setCurColor(const MtColor& Color) {
    mColor[mCurDataIndex] = calcLightColor(Color);
}

inline void cLightParticle::setSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cLightParticle::updateCurAttenuate(f32 Scale) {
    mAttenuateStart[mCurDataIndex] = mSrcAttenuateStart * Scale;
    mAttenuateEnd[mCurDataIndex] = mSrcAttenuateEnd * Scale;
}

inline void cLightParticle::updateCurColor() {
    mColor[mCurDataIndex] = calcLightColor(mSrcColor);
}

inline bool cLightParticle::updateSrcAttenuate() {
    f32 attStart = mSrcAttenuateStart + mSrcAttenuateStartAdd;
    f32 attEnd = mSrcAttenuateEnd + mSrcAttenuateEndAdd;
    attStart = MtMath::clampLT0(attStart);
    attEnd = MtMath::clampLT0(attEnd);
    if (attStart <= 0.0f && attEnd <= 0.0f) {
        return false;
    }
    mSrcAttenuateStart = attStart;
    mSrcAttenuateEnd = attEnd;
    return true;
}

inline cEffectAnim* cLightShaft::getAnim() {
    // unproven
    return &mAnim;
}

inline const MtColor& cLightShaft::getCurColor() const {
    return mColor[mCurDataIndex];
}

inline MtColor* cLightShaft::getCurColorPtr() {
    return &mColor[mCurDataIndex];
}

inline f32 cLightShaft::getPatNoKeyframeRate() const {
    // unproven
    return mPatNoKeyframeRate;
}

inline rEffectAnim::SEQ_PAT* cLightShaft::getSeqPat(rEffectAnim* pAnim, f32 InpRate) const {
    // unproven
    return mAnim.getSeqPat(pAnim, mPatNoRate[mOldDataIndex], mPatNoRate[mCurDataIndex], InpRate);
}

inline nPrim::Rect cLightShaft::getSeqPatRect(rEffectAnim* pAnim, f32 InpRate) const {
    return pAnim != nullptr ? getSeqPat(pAnim, InpRate)->Rect : 0;
}

inline const MtColor& cLightShaft::getSrcColor() const {
    // unproven
    return mSrcColor;
}

inline u32 cLightShaft::getSrcColorKeyframeRate() const {
    // unproven
    return mSrcColorKeyframeRate;
}

inline void cLightShaft::initColor(const MtColor& Color) {
    mColor[0] = mColor[1] = Color;
}

inline void cLightShaft::initSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cLightShaft::initSrcColorKeyframeRate(u32 Rate) {
    mSrcColorKeyframeRate = Rate;
}

inline void cLightShaft::setCurColor(const MtColor& Color) {
    // unproven
    mColor[mCurDataIndex] = Color;
}

inline void cLightShaft::setSrcColor(const MtColor& Color) {
    // unproven
    mSrcColor = Color;
}

inline void cLightShaft::updateCurColor() {
    // unproven
    mColor[mCurDataIndex] = mSrcColor;
}

inline void cLightShaft::updatePatNoRate() {
    // unproven
    mPatNoRate[mCurDataIndex] = mAnim.getPatNoRate();
}

inline void cLine::initLine(rEffectList::EFL_PARTICLE_LINE* pLineParam) {
    mLineType = pLineParam->LineType;
    mLineOfsNum = pLineParam->LineOfsNum;
    mColorPlaceNo = pLineParam->ColorPlaceNo;
    mColorPlaceType = pLineParam->ColorPlaceType;
    mClothType = pLineParam->ClothType;
}

inline MtColor* cLineParticle::getCurColorPtr() {
    return mColor[mCurDataIndex];
}

inline const MtColor& cLineParticle::getCurHeadColor() const {
    return mColor[mCurDataIndex][0];
}

inline const MtColor& cLineParticle::getCurPlaceColor() const {
    return mColor[mCurDataIndex][1];
}

inline u32 cLineParticle::getLineOfsNum() const {
    return mLineOfsNum;
}

inline u32 cLineParticle::getLineType() const {
    // unproven
    return mLineType;
}

inline const MtColor& cLineParticle::getSrcHeadColor() const {
    return mSrcHeadColor;
}

inline u32 cLineParticle::getSrcHeadColorKeyframeRate() const {
    return mSrcHeadColorKeyframeRate;
}

inline const MtColor& cLineParticle::getSrcPlaceColor() const {
    return mSrcPlaceColor;
}

inline u32 cLineParticle::getSrcPlaceColorKeyframeRate() const {
    return mSrcPlaceColorKeyframeRate;
}

inline void cLineParticle::initHeadColor(const MtColor& Color) {
    mColor[0][0] = mColor[1][0] = Color;
}

inline void cLineParticle::initPlaceColor(const MtColor& Color) {
    mColor[0][1] = mColor[1][1] = Color;
}

inline void cLineParticle::initSrcHeadColor(const MtColor& Color) {
    mSrcHeadColor = Color;
}

inline void cLineParticle::initSrcHeadColorKeyframeRate(u32 Rate) {
    mSrcHeadColorKeyframeRate = Rate;
}

inline void cLineParticle::initSrcPlaceColor(const MtColor& Color) {
    mSrcPlaceColor = Color;
}

inline void cLineParticle::initSrcPlaceColorKeyframeRate(u32 Rate) {
    mSrcPlaceColorKeyframeRate = Rate;
}

inline bool cLineParticle::isColorPlace() const {
    return mColorPlaceType != 0;
}

inline void cLineParticle::setCurHeadColor(const MtColor& Color) {
    mColor[mCurDataIndex][0] = Color;
}

inline void cLineParticle::setCurPlaceColor(const MtColor& Color) {
    mColor[mCurDataIndex][1] = Color;
}

inline void cLineParticle::setSrcHeadColor(const MtColor& Color) {
    mSrcHeadColor = Color;
}

inline void cLineParticle::setSrcPlaceColor(const MtColor& Color) {
    mSrcPlaceColor = Color;
}

inline void cLineParticle::updateCurHeadColor() {
    mColor[mCurDataIndex][0] = mSrcHeadColor;
}

inline void cLineParticle::updateCurPlaceColor() {
    mColor[mCurDataIndex][1] = mSrcPlaceColor;
}

inline cEffectAnim* cMassBillboard::getAnim() {
    return &mAnim;
}

inline const MtColor& cMassBillboard::getCurColor() const {
    // unproven
    return mColor[mCurDataIndex];
}

inline MtColor* cMassBillboard::getCurColorPtr() {
    return &mColor[mCurDataIndex];
}

inline f32 cMassBillboard::getPatNoKeyframeRate() const {
    // workaround
    return *reinterpret_cast<const f32*>(&mMaterial);
}

inline const MtColor& cMassBillboard::getSrcColor() const {
    return mSrcColor;
}

inline u32 cMassBillboard::getSrcColorKeyframeRate() const {
    return mSrcColorKeyframeRate;
}

inline void cMassBillboard::initColor(const MtColor& Color) {
    // unproven
    mColor[0] = mColor[1] = Color;
}

inline void cMassBillboard::initPatNoKeyframeRate(f32 Rate) {
    // workaround
    *reinterpret_cast<f32*>(&mMaterial) = Rate;
}

inline void cMassBillboard::initSize(f32 Size) {
    // unproven
    mSize[0] = mSize[1] = Size;
}

inline void cMassBillboard::initSrcColor(const MtColor& Color) {
    // unproven
    mSrcColor = Color;
}

inline void cMassBillboard::initSrcColorKeyframeRate(u32 Rate) {
    // unproven
    mSrcColorKeyframeRate = Rate;
}

inline void cMassBillboard::setCurColor(const MtColor& Color) {
    mColor[mCurDataIndex] = Color;
}

inline void cMassBillboard::setCurSize(f32 Size) {
    mSize[mCurDataIndex] = Size;
}

inline void cMassBillboard::setSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cMassBillboard::updateCurColor() {
    mColor[mCurDataIndex] = mSrcColor;
}

inline void cMassBillboard::updatePatNoRate() {
    mPatNoRate[mCurDataIndex] = mAnim.getPatNoRate();
}

inline const MtVector3& cMatrixParticle::getCurDir() const {
    return mDir[mCurDataIndex];
}

inline const MtVector3& cMatrixParticle::getCurRot() const {
    return mRot[mCurDataIndex];
}

inline const MtVector3& cMatrixParticle::getRotAdd() const {
    return mRotAdd;
}

inline void cMatrixParticle::initDir(const MtVector3& Dir) {
    mDir[0] = mDir[1] = Dir;
}

inline MtVector3 cMatrixParticle::interpolateDir(f32 InpRate) const {
    const MtVector3& t0 = mDir[mOldDataIndex];
    const MtVector3& t1 = mDir[mCurDataIndex];
    f32 t2 = 1.0f - InpRate;
    MtVector3 Dir;
    Dir.x = t0.x * t2 + t1.x * InpRate;
    Dir.y = t0.y * t2 + t1.y * InpRate;
    Dir.z = t0.z * t2 + t1.z * InpRate;
    return Dir;
}

inline MtVector3 cMatrixParticle::interpolateRot(f32 InpRate) const {
    const MtVector3& t0 = mRot[mOldDataIndex];
    const MtVector3& t1 = mRot[mCurDataIndex];
    f32 t2 = 1.0f - InpRate;
    MtVector3 Rot;
    Rot.x = t0.x * t2 + t1.x * InpRate;
    Rot.y = t0.y * t2 + t1.y * InpRate;
    Rot.z = t0.z * t2 + t1.z * InpRate;
    return Rot;
}

inline void cMatrixParticle::setCurDir(const MtVector3& Dir) {
    mDir[mCurDataIndex] = Dir;
}

inline void cMatrixParticle::setOldDir(const MtVector3& Dir) {
    mDir[mOldDataIndex] = Dir;
}

inline cEffectAnim* cModelParticle::getAnim() {
    return &mAnim;
}

inline const MtColor& cModelParticle::getCurColor() const {
    return mColor[mCurDataIndex];
}

inline MtColor* cModelParticle::getCurColorPtr() {
    return &mColor[mCurDataIndex];
}

inline MtVector3 cModelParticle::getCurModelScale() const {
    return mModelScale[mCurDataIndex] * mScale[mCurDataIndex];
}

inline u32 cModelParticle::getModelAnimFlag() const {
    return mModelAnimFlag;
}

inline MtFloat3 cModelParticle::getModelScaleKeyframeRate() const {
    return MtFloat3(mModelScaleAdd.x, mModelScaleAdd.y, mModelScaleAdd.z);
}

inline f32 cModelParticle::getPartsNo() const {
    return mPartsNo;
}

inline f32 cModelParticle::getPartsSpeed() const {
    return mPartsSpeed;
}

inline f32 cModelParticle::getPatNoKeyframeRate() const {
    return mPatNoKeyframeRate;
}

inline const MtColor& cModelParticle::getSrcColor() const {
    return mSrcColor;
}

inline u32 cModelParticle::getSrcColorKeyframeRate() const {
    return mSrcColorKeyframeRate;
}

inline u32 cModelParticle::getSubTexScrollWorkNum() const {
    return mSubTexScrollWorkNum;
}

inline u32 cModelParticle::getSubTexScrollWorkOffset() const {
    return mSubTexScrollWorkOffset;
}

inline u32 cModelParticle::getTexScrollWorkOffset() const {
    return mTexScrollWorkOffset;
}

inline void cModelParticle::initColor(const MtColor& Color) {
    mColor[0] = mColor[1] = Color;
}

inline void cModelParticle::initModelAnimFlag(u32 AnimFlag) {
    mModelAnimFlag = AnimFlag;
}

inline void cModelParticle::initModelScale(const MtVector3& Scale, const MtVector3& ScaleAdd) {
    mModelScale[0] = mModelScale[1] = Scale;
    mModelScaleAdd = ScaleAdd;
}

inline void cModelParticle::initPartsNo(f32 PartsNo, f32 PartsSpeed, u32 PrimitiveNo) {
    mPartsNo = PartsNo;
    mPartsSpeed = PartsSpeed;
    mPrimitiveNo = PrimitiveNo;
}

inline void cModelParticle::initShadowCastGroup(u32 ShadowCastGroup) {
    mShadowCastGroup = ShadowCastGroup;
}

inline void cModelParticle::initSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cModelParticle::initSrcColorKeyframeRate(u32 Rate) {
    mSrcColorKeyframeRate = Rate;
}

inline void cModelParticle::initSubTexScrollWorkOffset(u32 Offset, u32 Num, u32 No) {
    mSubTexScrollWorkOffset = Offset;
    mSubTexScrollWorkNum = Num;
    mTexScrollKeyframe = No;
}

inline void cModelParticle::initTexScrollWorkOffset(u32 Offset) {
    mTexScrollWorkOffset = Offset;
}

inline bool cModelParticle::isPatAnim() const {
    return mPatAnimFlag != 0;
}

inline bool cModelParticle::isSubTexScroll() const {
    return mSubTexScrollWorkOffset != 0;
}

inline bool cModelParticle::isTexScroll() const {
    return mTexScrollWorkOffset != 0;
}

inline void cModelParticle::setCurColor(const MtColor& Color) {
    mColor[mCurDataIndex] = Color;
    mStatus |= PTCL_STATUS_UPDATE_MATERIAL;
}

inline void cModelParticle::setCurModelScale(const MtVector3& Scale) {
    mModelScale[mCurDataIndex] = Scale;
}

inline void cModelParticle::setEnvMapPower(f32 EnvMapPower) {
    mEnvMapPower = EnvMapPower;
}

inline void cModelParticle::setPartsNo(f32 PartsNo, u32 PrimitiveNo) {
    mPartsNo = PartsNo;
    mPrimitiveNo = PrimitiveNo;
    enableStatus(PTCL_STATUS_UPDATE_PARTS_NO);
}

inline void cModelParticle::setSrcColor(const MtColor& Color) {
    mSrcColor = Color;
    mStatus |= PTCL_STATUS_UPDATE_MATERIAL;
}

inline void cModelParticle::updateCurColor() {
    mColor[mCurDataIndex] = mSrcColor;
}

inline void cModelParticle::updateModelScale() {
    mModelScale[mCurDataIndex] = mModelScale[mOldDataIndex] + mModelScaleAdd;
}

inline void cModelParticle::updateModelScaleAdd(const MtVector3& ModelScaleAddCoef) {
    mModelScaleAdd.x *= ModelScaleAddCoef.x;
    mModelScaleAdd.y *= ModelScaleAddCoef.y;
    mModelScaleAdd.z *= ModelScaleAddCoef.z;
}

inline void cModelParticle::updatePatNoRate() {
    mPatNoRate[mCurDataIndex] = mAnim.getPatNoRate();
}

inline void cParticle::addFlag(u32 Flag) {
    mFlag |= Flag;
}

inline void cParticle::applyWorldOffset(const MtVector3& Offset) {
    mPos[0] += Offset;
    mPos[1] += Offset;
}

inline const void* cParticle::calcOffset(u32 Offset) const {
    return reinterpret_cast<const u8*>(this) + Offset;
}

inline void cParticle::constructParam(cParticle* pPrev, cParticle* pNext, u32 No) {
    mpPrev = pPrev;
    mpNext = pNext;
    mParticleNo = No;
    mEnableFlag = 0;
}

inline void cParticle::disableStatus(u32 Status) {
    mStatus &= ~Status;
}

inline void cParticle::enableStatus(u32 Status) {
    mStatus |= Status;
}

inline u32 cParticle::getCurDataIndex() const {
    return mCurDataIndex;
}

inline u32 cParticle::getCurIntIntensity() const {
    return mIntensity[mCurDataIndex];
}

inline u32* cParticle::getCurIntIntensityPtr() {
    return &mIntensity[mCurDataIndex];
}

inline const MtVector3& cParticle::getCurPos() const {
    // unproven
    return mPos[mCurDataIndex];
}

inline f32 cParticle::getCurScale() const {
    return mScale[mCurDataIndex];
}

inline u32 cParticle::getFlag() const {
    return mFlag;
}

inline f32 cParticle::getIntensityKeyframeRate() const {
    return mSrcIntensityKeyframeRate;
}

inline const nPrim::Material& cParticle::getMaterial() const {
    return mMaterial;
}

inline cParticle* cParticle::getNext() const {
    return mpNext;
}

inline cParticle* cParticle::getNext(u32 SkipMask) const {
    // unproven
    if (mpNext != nullptr) {
        return mpNext->skip(SkipMask);
    }
    return nullptr;
}

inline u32 cParticle::getOldDataIndex() const {
    // unproven
    return mOldDataIndex;
}

inline const MtVector3& cParticle::getOldPos() const {
    // unproven
    return mPos[mOldDataIndex];
}

inline f32 cParticle::getOldScale() const {
    return mScale[mOldDataIndex];
}

inline u32 cParticle::getParticleNo() const {
    return mParticleNo;
}

inline cParticle* cParticle::getPrev() const {
    return mpPrev;
}

inline f32 cParticle::getScaleAdd() const {
    return mScaleAdd;
}

inline u32 cParticle::getStatus() const {
    return mStatus;
}

inline cUnit* cParticle::getSynchroUnit() const {
    return mpSynchroUnit;
}

inline u32 cParticle::getTimer() const {
    return mTimer;
}

inline u32 cParticle::getVolumeBlendRate() const {
    return mVolumeBlendRate;
}

inline void cParticle::initIntIntensity(u32 Intensity) {
    mIntensity[0] = mIntensity[1] = Intensity;
}

inline void cParticle::initIntensity(f32 Intensity) {
    mSrcIntensity = Intensity;
    mIntensity[0] = mIntensity[1] = static_cast<u32>(Intensity * 256.0f);
}

inline void cParticle::initIntensityKeyframeRate(f32 Rate) {
    mSrcIntensityKeyframeRate = Rate;
}

inline void cParticle::initMaterial(u32 BlendState, u32 AnimFlag, u32 PrimAttribute) {
    // workaround
    u64 data;
    [](nPrim::Material& material, u32 bs, u32 attr, u32 trans) {
        material.data = 0;
        material.bs_idx = bs;
        material.transform = trans;
        material.attribute = attr;
    }(reinterpret_cast<nPrim::Material&>(data), BlendState, PrimAttribute, ((AnimFlag >> 8) & 3) | ((AnimFlag >> 10) & 4));
    mMaterial.data = data;
    mMaterial.tex_handle = 0;
}

inline void cParticle::initScale(f32 Scale, f32 ScaleAdd) {
    mScale[0] = mScale[1] = Scale;
    mScaleAdd = ScaleAdd;
}

inline u32 cParticle::interpolateIntensity(s32 IntInpRate) const {
    return mIntensity[mOldDataIndex] + ((static_cast<s32>(mIntensity[mCurDataIndex] - mIntensity[mOldDataIndex]) * IntInpRate) >> 8);
}

inline MtVector3 cParticle::interpolatePos(f32 InpRate) const {
    const MtVector3& t0 = getOldPos();
    const MtVector3& t1 = getCurPos();
    f32 t2 = 1.0f - InpRate;
    MtVector3 Pos;
    Pos.x = t0.x * t2 + t1.x * InpRate;
    Pos.y = t0.y * t2 + t1.y * InpRate;
    Pos.z = t0.z * t2 + t1.z * InpRate;
    return Pos;
}

inline f32 cParticle::interpolateScale(f32 InpRate) const {
    return (mScale[mCurDataIndex] - mScale[mOldDataIndex]) * InpRate + mScale[mOldDataIndex];
}

inline u32 cParticle::isAnimEnable() const {
    return mAnimEnableFlag;
}

inline bool cParticle::isEnable() const {
    return mEnableFlag;
}

inline bool cParticle::isKill() const {
    return (mFlag & PTCL_FLAG_KILL) != 0;
}

inline void cParticle::prefetch1() {
    if (mpNext != nullptr) {
        __builtin_prefetch(mpNext, 0, 3);
    }
}

inline void cParticle::prefetch2() {
    if (mpNext != nullptr) {
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
    }
}

inline void cParticle::prefetch3() {
    if (mpNext != nullptr) {
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
    }
}

inline void cParticle::prefetch4() {
    if (mpNext != nullptr) {
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
    }
}

inline cParticle* cParticle::prefetchNext1(u32 SkipMask) {
    // unproven
    cParticle* pNext = getNext(SkipMask);
    if (pNext != nullptr) {
        __builtin_prefetch(pNext, 0, 3);
    }
    return pNext;
}

inline cParticle* cParticle::prefetchNext2(u32 SkipMask) {
    cParticle* pNext = getNext(SkipMask);
    if (pNext != nullptr) {
        __builtin_prefetch(pNext, 0, 3);
        __builtin_prefetch(pNext, 0, 3);
    }
    return pNext;
}

inline cParticle* cParticle::prefetchNext4(u32 SkipMask) {
    // unproven
    cParticle* pNext = mpNext;
    if (pNext != nullptr) {
        pNext = pNext->skip(SkipMask);
        if (pNext != nullptr) {
            __builtin_prefetch(pNext, 0, 3);
            __builtin_prefetch(pNext, 0, 3);
            __builtin_prefetch(pNext, 0, 3);
            __builtin_prefetch(pNext, 0, 3);
        }
    }
    return pNext;
}

inline void cParticle::setAnimEnableFlag(bool Flag) {
    mAnimEnableFlag = Flag;
}

inline void cParticle::setCurPos(const MtVector3& Pos) {
    // unproven
    mPos[mCurDataIndex] = Pos;
}

inline void cParticle::setCurScale(f32 Scale) {
    mScale[mCurDataIndex] = Scale;
}

inline void cParticle::setIntensity(f32 Intensity) {
    mSrcIntensity = Intensity;
}

inline void cParticle::setNext(cParticle* pNext) {
    mpNext = pNext;
}

inline void cParticle::setOldPos(const MtVector3& Pos) {
    mPos[mOldDataIndex] = Pos;
}

inline void cParticle::setPrev(cParticle* pPrev) {
    mpPrev = pPrev;
}

inline void cParticle::setScaleAdd(f32 ScaleAdd) {
    mScaleAdd = ScaleAdd;
}

inline void cParticle::setSynchroUnit(cUnit* pUnit) {
    mpSynchroUnit = pUnit;
}

inline void cParticle::setVolumeBlendRate(u32 Rate) {
    mVolumeBlendRate = Rate;
}

inline cParticle* cParticle::skip(u32 SkipMask) {
    if (SkipMask == 0) {
        return this;
    }
    cParticle* pParticle = this;
    while (pParticle != nullptr) {
        if ((pParticle->mParticleNo & (SkipMask & 3)) == 0) {
            return pParticle;
        }
        pParticle = pParticle->mpNext;
    }
    return nullptr;
}

inline void cParticle::start(u32 SetNo, u32 Status) {
    mSetNo = SetNo;
    mTimer = 0;
    mStatus = Status;
    mpSynchroUnit = nullptr;
    mVolumeBlendRate = 0;
    mCurDataIndex = 0;
    mOldDataIndex = 1;
    mEnableFlag = 1;
    mAnimEnableFlag = 0;
}

inline void cParticle::update(u32 Flag) {
    mCurDataIndex ^= 1u;
    mOldDataIndex ^= 1u;
    mPos[mCurDataIndex] = mPos[mOldDataIndex];
    mFlag = Flag;
    mTimer++;
}

inline void cParticle::updateIntensity() {
    mIntensity[mCurDataIndex] = static_cast<u32>(mSrcIntensity * 256.0f);
}

inline const MtVector3& cParticleDirForce::getDir(u32 DataIndex) const {
    return mDir[DataIndex];
}

inline const MtVector3& cParticleDirForce::getRot(u32 DataIndex) const {
    return mRot[DataIndex];
}

inline const MtVector3& cParticleDirForce::getRotAdd() const {
    return mRotAdd;
}

inline void cParticleDirForce::initDir(const MtVector3& Dir) {
    mDir[0] = mDir[1] = Dir;
}

inline void cParticleDirForce::initRot(const MtVector3& Rot, const MtVector3& RotAdd) {
    // unproven
    mRot[0] = mRot[1] = Rot;
    mRotAdd = RotAdd;
}

inline MtVector3 cParticleDirForce::interpolateDir(u32 DataIndex, f32 InpRate) const {
    const MtVector3& oldDir = mDir[DataIndex ^ 1];
    const MtVector3& curDir = mDir[DataIndex];
    f32 rate = 1.0f - InpRate;
    MtVector3 Dir;
    Dir.x = oldDir.x * rate + curDir.x * InpRate;
    Dir.y = oldDir.y * rate + curDir.y * InpRate;
    Dir.z = oldDir.z * rate + curDir.z * InpRate;
    return Dir;
}

inline MtVector3 cParticleDirForce::interpolateRot(u32 DataIndex, f32 InpRate) const {
    const MtVector3& oldRot = mRot[DataIndex ^ 1];
    const MtVector3& curRot = mRot[DataIndex];
    f32 rate = 1.0f - InpRate;
    MtVector3 Rot;
    Rot.x = oldRot.x * rate + curRot.x * InpRate;
    Rot.y = oldRot.y * rate + curRot.y * InpRate;
    Rot.z = oldRot.z * rate + curRot.z * InpRate;
    return Rot;
}

inline void cParticleDirForce::setDir(const MtVector3& Dir, u32 DataIndex) {
    mDir[DataIndex] = Dir;
}

inline void cParticleDirForce::setRot(const MtVector3& Rot, u32 DataIndex) {
    mRot[DataIndex] = Rot;
}

inline void cParticleDirForce::setRotAdd(const MtVector3& RotAdd) {
    mRotAdd = RotAdd;
}

inline void cParticleLifeCommon::curveLifeRate() {
    mLifeRate *= mLifeRate;
}

inline void cParticleLifeCurveframe::reductionLifeFrame(u32 Shift) {
    if (mCurveFrame) {
        mCurveFrame >>= Shift;
        if (mCurveFrame == 0) {
            mCurveFrame = 1;
        }
    }
    if (mVanishFrame) {
        mVanishFrame >>= Shift;
        if (mVanishFrame == 0) {
            mVanishFrame = 1;
        }
    }
}

inline void cParticleLifeFrame::reductionLifeFrame(u32 Shift) {
    // unproven
    if (mAppearFrame) {
        mAppearFrame >>= Shift;
        if (mAppearFrame == 0) {
            mAppearFrame = 1;
        }
    }
    if (mKeepFrame) {
        mKeepFrame >>= Shift;
        if (mKeepFrame == 0) {
            mKeepFrame = 1;
        }
    }
    if (mVanishFrame) {
        mVanishFrame >>= Shift;
        if (mVanishFrame == 0) {
            mVanishFrame = 1;
        }
    }
}

inline void cParticleLifeKeyframe::reductionLifeFrame(u32 Shift) {
    if (mVanishFrame) {
        mVanishFrame >>= Shift;
        if (mVanishFrame == 0) {
            mVanishFrame = 1;
        }
    }
}

inline bool cParticleMoveCommon::isKill() const {
    return mMoveRno == cParticle::PTCL_MOVE_RNO_KILL;
}

inline bool cParticleMoveCommon::isStop() const {
    return mMoveRno == cParticle::PTCL_MOVE_RNO_STOP;
}

inline void cParticleMoveCommon::updateCurDir(const MtVector3& Dir) {
    if (Dir.lengthSq() > 1.1920929e-07f) {
        mCurDir = Dir;
    }
}

inline const MtVector3& cParticleSpotLight::getDir(u32 DataIndex) const {
    return mDir[DataIndex];
}

inline const MtVector3& cParticleSpotLight::getRot(u32 DataIndex) const {
    return mRot[DataIndex];
}

inline const MtVector3& cParticleSpotLight::getRotAdd() const {
    return mRotAdd;
}

inline void cParticleSpotLight::initAttenuate(f32 AttCone, f32 AttConeAdd, f32 AttSpread, f32 AttSpreadAdd) {
    mAttenuateCone[0] = mAttenuateCone[1] = AttCone;
    mAttenuateConeAdd = AttConeAdd;
    mAttenuateSpread[0] = mAttenuateSpread[1] = AttSpread;
    mAttenuateSpreadAdd = AttSpreadAdd;
}

inline void cParticleSpotLight::initDir(const MtVector3& Dir) {
    mDir[0] = mDir[1] = Dir;
}

inline void cParticleSpotLight::initRot(const MtVector3& Rot, const MtVector3& RotAdd) {
    mRot[0] = mRot[1] = Rot;
    mRotAdd = RotAdd;
}

inline void cParticleSpotLight::setDir(const MtVector3& Dir, u32 DataIndex) {
    mDir[DataIndex] = Dir;
}

inline void cParticleSpotLight::setRot(const MtVector3& Rot, u32 DataIndex) {
    mRot[DataIndex] = Rot;
}

inline void cParticleSpotLight::setRotAdd(const MtVector3& RotAdd) {
    mRotAdd = RotAdd;
}

inline void cParticleSpotLight::updateAttenuate(u32 DataIndex) {
    f32 t0 = mAttenuateCone[DataIndex ^ 1] + mAttenuateConeAdd;
    if (0.0f > t0) {
        t0 = 0.0f;
    } else if (t0 > 180.0f) {
        t0 = 180.0f;
    }
    mAttenuateCone[DataIndex] = t0;
    f32 t1 = mAttenuateSpread[DataIndex ^ 1] + mAttenuateSpreadAdd;
    if (0.0f > t1) {
        t1 = 0.0f;
    } else if (t1 > 180.0f) {
        t1 = 180.0f;
    }
    mAttenuateSpread[DataIndex] = t1;
}

inline const MtColor& cPointParticle::getCurColor() const {
    return mColor[mCurDataIndex];
}

inline MtColor* cPointParticle::getCurColorPtr() {
    return &mColor[mCurDataIndex];
}

inline const MtColor& cPointParticle::getSrcColor() const {
    return mSrcColor;
}

inline u32 cPointParticle::getSrcColorKeyframeRate() const {
    return mSrcColorKeyframeRate;
}

inline void cPointParticle::initColor(const MtColor& Color) {
    mColor[0] = mColor[1] = Color;
}

inline void cPointParticle::initSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cPointParticle::initSrcColorKeyframeRate(u32 Rate) {
    mSrcColorKeyframeRate = Rate;
}

inline MtColor cPointParticle::interpolateColor(s32 IntInpRate) const {
    // unproven
    return MtColor::lerp(mColor[mOldDataIndex], mColor[mCurDataIndex], IntInpRate);
}

inline void cPointParticle::setCurColor(const MtColor& Color) {
    mColor[mCurDataIndex] = Color;
}

inline void cPointParticle::setSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cPointParticle::updateCurColor() {
    mColor[mCurDataIndex] = mSrcColor;
}

inline cEffectAnim* cPolygon::getAnim() {
    // unproven
    return &mAnim;
}

inline u32 cPolygon::getClothPolygonOffset() const {
    return mClothPolygonParam.Offset;
}

inline const MtColor& cPolygon::getCurColor() const {
    return mColor[mCurDataIndex];
}

inline MtColor* cPolygon::getCurColorPtr() {
    return &mColor[mCurDataIndex];
}

inline f32 cPolygon::getHeightAdd() const {
    // unproven
    return mHeightAdd;
}

inline f32 cPolygon::getNextHeight() const {
    // unproven
    return mHeight[mOldDataIndex] + mHeightAdd;
}

inline f32 cPolygon::getNextWidth() const {
    // unproven
    return mWidth[mOldDataIndex] + mWidthAdd;
}

inline f32 cPolygon::getPatNoKeyframeRate() const {
    // unproven
    return mPatNoKeyframeRate;
}

inline rEffectAnim::SEQ_PAT* cPolygon::getSeqPat(rEffectAnim* pAnim, f32 InpRate) const {
    if (pAnim != nullptr) {
        return mAnim.getSeqPat(pAnim, mPatNoRate[mOldDataIndex], mPatNoRate[mCurDataIndex], InpRate);
    }
    return nullptr;
}

inline const MtColor& cPolygon::getSrcColor() const {
    // unproven
    return mSrcColor;
}

inline u32 cPolygon::getSrcColorKeyframeRate() const {
    // unproven
    return mSrcColorKeyframeRate;
}

inline u32 cPolygon::getTexScrollWorkOffset() const {
    // unproven
    return mTexScrollWorkOffset;
}

inline f32 cPolygon::getWidthAdd() const {
    // unproven
    return mWidthAdd;
}

inline void cPolygon::initAdhesion() {
    mAdhesionParam.InfoNum = 0;
    mAdhesionParam.UpdateFlag = 0;
}

inline void cPolygon::initColor(const MtColor& Color) {
    mColor[0] = mColor[1] = Color;
}

inline void cPolygon::initHeight(f32 Height, f32 HeightAdd) {
    mHeight[0] = mHeight[1] = Height;
    mHeightAdd = HeightAdd;
}

inline void cPolygon::initSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cPolygon::initWidth(f32 Width, f32 WidthAdd) {
    mWidth[0] = mWidth[1] = Width;
    mWidthAdd = WidthAdd;
}

inline MtColor cPolygon::interpolateColor(s32 IntInpRate) const {
    return MtColor::lerp(mColor[mOldDataIndex], mColor[mCurDataIndex], IntInpRate);
}

inline bool cPolygon::isTexScroll() const {
    // unproven
    return mTexScrollWorkOffset != 0;
}

inline void cPolygon::setAdhesionSizeUpdate() {
    // unproven
    mAdhesionParam.UpdateFlag |= 1;
}

inline void cPolygon::setAlwaysAdhesionUpdate() {
    mAdhesionParam.UpdateFlag |= 0x10;
}

inline void cPolygon::setCurColor(const MtColor& Color) {
    // unproven
    mColor[mCurDataIndex] = Color;
}

inline void cPolygon::setCurHeight(f32 Height) {
    // unproven
    mHeight[mCurDataIndex] = Height;
}

inline void cPolygon::setCurWidth(f32 Width) {
    // unproven
    mWidth[mCurDataIndex] = Width;
}

inline void cPolygon::setSrcColor(const MtColor& Color) {
    // unproven
    mSrcColor = Color;
}

inline void cPolygon::updateCurColor() {
    // unproven
    mColor[mCurDataIndex] = mSrcColor;
}

inline void cPolygon::updatePatNoRate() {
    // unproven
    mPatNoRate[mCurDataIndex] = mAnim.getPatNoRate();
}

inline cPolygonDrawParam::cPolygonDrawParam(rEffectList::ResourceInfo* pResourceInfo, rEffectList::EFL_PARTICLE_POLYGON* pPolygonParam) {
    mPatCenter = pPolygonParam->PatCenter;
    mDistortRate[0] = pPolygonParam->DistortRate[0];
    mDistortRate[1] = pPolygonParam->DistortRate[1];
    mDistortRate[2] = pPolygonParam->DistortRate[2];
    mDistortRate[3] = pPolygonParam->DistortRate[3];
    mBillboardType = pPolygonParam->PolygonBillboardType;
    mBillboardOrder = pPolygonParam->PolygonBillboardOrder;
    mBillboardLookAt = pPolygonParam->PolygonBillboardLookAt;
    mFixType = pPolygonParam->PolygonFixType;
    mDivideNum = pPolygonParam->PolygonDivideNum;
    mDivideDist = pPolygonParam->PolygonDivideDist;
    mColor = MtColor::Black;
}

inline void cPolygonStrip::applyWorldOffsetStripPos(const MtVector3& Offset) {
    // unproven
    for (u32 i = 0; i < 2; i++) {
        for (u32 j = 0; j < 2; j++) {
            mStripPos[i][j] += Offset;
        }
    }
}

inline cEffectAnim* cPolygonStrip::getAnim() {
    return &mAnim;
}

inline const MtVector3& cPolygonStrip::getCurRot() const {
    // unproven
    return mRot[mCurDataIndex];
}

inline const MtVector3& cPolygonStrip::getCurStripPos(u32 No) const {
    return mStripPos[mCurDataIndex][No];
}

inline f32 cPolygonStrip::getNextWidth() const {
    // unproven
    return mWidth[mOldDataIndex] + mWidthAdd;
}

inline const MtVector3& cPolygonStrip::getOldRot() const {
    // unproven
    return mRot[mOldDataIndex];
}

inline f32 cPolygonStrip::getPatNoKeyframeRate() const {
    // unproven
    return mPatNoKeyframeRate;
}

inline const MtVector3& cPolygonStrip::getRotAdd() const {
    // unproven
    return mRotAdd;
}

inline rEffectAnim::SEQ_PAT* cPolygonStrip::getSeqPat(rEffectAnim* pAnim, f32 InpRate) const {
    return mAnim.getSeqPat(pAnim, mPatNoRate[mOldDataIndex], mPatNoRate[mCurDataIndex], InpRate);
}

inline f32 cPolygonStrip::getWidthAdd() const {
    // unproven
    return mWidthAdd;
}

inline void cPolygonStrip::initOldStripPos() {
    mStripPos[mOldDataIndex][0] = mStripPos[mCurDataIndex][0];
    mStripPos[mOldDataIndex][1] = mStripPos[mCurDataIndex][1];
}

inline void cPolygonStrip::initTimer(u32 StripTimer, u32 FollowTimer) {
    mStripTimer = StripTimer;
    mFollowTimer = FollowTimer;
}

inline void cPolygonStrip::setCurRot(const MtVector3& Rot) {
    // unproven
    mRot[mCurDataIndex] = Rot;
}

inline void cPolygonStrip::setCurWidth(f32 Width) {
    // unproven
    mWidth[mCurDataIndex] = Width;
}

inline void cPolygonStrip::setRotAdd(const MtVector3& RotAdd) {
    // unproven
    mRotAdd = RotAdd;
}

inline void cPolygonStrip::updatePatNoRate() {
    // unproven
    mPatNoRate[mCurDataIndex] = mAnim.getPatNoRate();
}

inline cEffectAnim* cPolyline::getAnim() {
    return &mAnim;
}

inline f32 cPolyline::getCurHeadSize() const {
    return mHeadSize[mCurDataIndex];
}

inline f32 cPolyline::getPatNoKeyframeRate() const {
    return mPatNoKeyframeRate;
}

inline f32 cPolyline::getSrcHeadSize() const {
    return mSrcHeadSize;
}

inline f32 cPolyline::getSrcHeadSizeAdd() const {
    return mSrcHeadSizeAdd;
}

inline f32 cPolyline::getSrcPlaceSize() const {
    return mSrcPlaceSize;
}

inline f32 cPolyline::getSrcPlaceSizeAdd() const {
    return mSrcPlaceSizeAdd;
}

inline u32 cPolyline::getTexScrollWorkOffset() const {
    return mTexScrollWorkOffset;
}

inline void cPolyline::initHeadSize(f32 Size) {
    mHeadSize[0] = mHeadSize[1] = Size;
}

inline void cPolyline::initPatRepeatCoef(f32 Coef) {
    mPatNoKeyframeRate = Coef;
}

inline void cPolyline::initPlaceSize(f32 Size) {
    mPlaceSize[0] = mPlaceSize[1] = Size;
}

inline void cPolyline::initPolyline(rEffectList::EFL_PARTICLE_POLYLINE* pPolylineParam) {
    mLineType = pPolylineParam->LineType;
    mLineOfsNum = pPolylineParam->LineOfsNum;
    mColorPlaceNo = pPolylineParam->ColorPlaceNo;
    mColorPlaceType = pPolylineParam->ColorPlaceType;
    mSizePlaceNo = pPolylineParam->SizePlaceNo;
    mSizePlaceType = pPolylineParam->SizePlaceType;
    mClothType = pPolylineParam->ClothType;
}

inline void cPolyline::initSrcHeadSize(f32 Size, f32 SizeAdd) {
    mSrcHeadSize = Size;
    mSrcHeadSizeAdd = SizeAdd;
}

inline void cPolyline::initSrcPlaceSize(f32 Size, f32 SizeAdd) {
    mSrcPlaceSize = Size;
    mSrcPlaceSizeAdd = SizeAdd;
}

inline bool cPolyline::isSizePlace() const {
    return mSizePlaceType != 0;
}

inline bool cPolyline::isTexScroll() const {
    return mTexScrollWorkOffset != 0;
}

inline void cPolyline::setCurHeadSize(f32 Size) {
    mHeadSize[mCurDataIndex] = Size;
}

inline void cPolyline::setCurPlaceSize(f32 Size) {
    mPlaceSize[mCurDataIndex] = Size;
}

inline void cPolyline::setSrcHeadSize(f32 Size) {
    mSrcHeadSize = Size;
}

inline void cPolyline::setSrcPlaceSize(f32 Size) {
    mSrcPlaceSize = Size;
}

inline void cPolyline::updatePatNoRate() {
    mPatNoRate[mCurDataIndex] = mAnim.getPatNoRate();
}

inline cPrimDrawParam::cPrimDrawParam(s32 OtDepth, s32 Zofs) : mOtDepth(OtDepth), mZofs(Zofs) {
}

inline cEffectAnim* cPrimModel::getAnim() {
    // unproven
    return &mAnim;
}

inline MtColor* cPrimModel::getCurColorPtr() {
    return mColor[mCurDataIndex];
}

inline const MtColor& cPrimModel::getCurHeadColor() const {
    // unproven
    return mColor[mCurDataIndex][0];
}

inline MtVector3 cPrimModel::getCurModelScale() const {
    return mModelScale[mCurDataIndex] * mScale[mCurDataIndex];
}

inline f32 cPrimModel::getLowerHeightKeyframeRate() const {
    // unproven
    return mHeightAdd[1];
}

inline f32 cPrimModel::getLowerRadiusKeyframeRate() const {
    // unproven
    return mRadiusAdd[1];
}

inline MtFloat3 cPrimModel::getModelScaleKeyframeRate() const {
    // unproven
    return MtFloat3(mModelScaleAdd.x, mModelScaleAdd.y, mModelScaleAdd.z);
}

inline f32 cPrimModel::getPatNoKeyframeRate() const {
    // unproven
    return mPatNoKeyframeRate;
}

inline rEffectAnim::SEQ_PAT* cPrimModel::getSeqPat(rEffectAnim* pAnim, f32 InpRate) const {
    return mAnim.getSeqPat(pAnim, mPatNoRate[mOldDataIndex], mPatNoRate[mCurDataIndex], InpRate);
}

inline const MtColor& cPrimModel::getSrcHeadColor() const {
    // unproven
    return mSrcHeadColor;
}

inline u32 cPrimModel::getSrcHeadColorKeyframeRate() const {
    // unproven
    return mSrcHeadColorKeyframeRate;
}

inline const MtColor& cPrimModel::getSrcPlaceColor() const {
    // unproven
    return mSrcPlaceColor;
}

inline u32 cPrimModel::getSrcPlaceColorKeyframeRate() const {
    // unproven
    return mSrcPlaceColorKeyframeRate;
}

inline u32 cPrimModel::getTexScrollWorkOffset() const {
    // unproven
    return mTexScrollWorkOffset;
}

inline f32 cPrimModel::getUpperHeightKeyframeRate() const {
    // unproven
    return mHeightAdd[0];
}

inline f32 cPrimModel::getUpperRadiusKeyframeRate() const {
    // unproven
    return mRadiusAdd[0];
}

inline MtFloat2 cPrimModel::interpolateTexScrollOffset(f32 InpRate) const {
    return static_cast<const cTextureScroll*>(calcOffset(mTexScrollWorkOffset))->interpolateTexOffset(getCurDataIndex(), InpRate, MtFloat2::Zero);
}

inline bool cPrimModel::isColorPlace() const {
    // unproven
    return mColorPlaceType != 0;
}

inline bool cPrimModel::isTexScroll() const {
    // unproven
    return mTexScrollWorkOffset != 0;
}

inline void cPrimModel::setCurHeadColor(const MtColor& Color) {
    // unproven
    mColor[mCurDataIndex][0] = Color;
}

inline void cPrimModel::setCurLowerHeight(f32 Size) {
    // unproven
    mParam[mCurDataIndex].w = Size;
}

inline void cPrimModel::setCurLowerRadius(f32 Size) {
    // unproven
    mParam[mCurDataIndex].y = Size;
}

inline void cPrimModel::setCurModelScale(const MtVector3& Scale) {
    // unproven
    mModelScale[mCurDataIndex] = Scale;
}

inline void cPrimModel::setCurPlaceColor(const MtColor& Color) {
    // unproven
    mColor[mCurDataIndex][1] = Color;
}

inline void cPrimModel::setCurUpperHeight(f32 Size) {
    // unproven
    mParam[mCurDataIndex].z = Size;
}

inline void cPrimModel::setCurUpperRadius(f32 Size) {
    // unproven
    mParam[mCurDataIndex].x = Size;
}

inline void cPrimModel::setSrcHeadColor(const MtColor& Color) {
    // unproven
    mSrcHeadColor = Color;
}

inline void cPrimModel::setSrcPlaceColor(const MtColor& Color) {
    // unproven
    mSrcPlaceColor = Color;
}

inline void cPrimModel::updateCurHeadColor() {
    // unproven
    mColor[mCurDataIndex][0] = mSrcHeadColor;
}

inline void cPrimModel::updateCurPlaceColor() {
    // unproven
    mColor[mCurDataIndex][1] = mSrcPlaceColor;
}

inline void cPrimModel::updateLowerHeight() {
    // unproven
    mParam[mCurDataIndex].w = mParam[mOldDataIndex].w + mHeightAdd[1];
}

inline void cPrimModel::updateLowerRadius() {
    // unproven
    mParam[mCurDataIndex].y = mParam[mOldDataIndex].y + mRadiusAdd[1];
}

inline void cPrimModel::updateModelScale() {
    // unproven
    mModelScale[mCurDataIndex] = mModelScale[mOldDataIndex] + mModelScaleAdd;
}

inline void cPrimModel::updatePatNoRate() {
    // unproven
    mPatNoRate[mCurDataIndex] = mAnim.getPatNoRate();
}

inline void cPrimModel::updateUpperHeight() {
    // unproven
    mParam[mCurDataIndex].z = mParam[mOldDataIndex].z + mHeightAdd[0];
}

inline void cPrimModel::updateUpperRadius() {
    // unproven
    mParam[mCurDataIndex].x = mParam[mOldDataIndex].x + mRadiusAdd[0];
}

inline f32 cSizeBillboard::getAngleAdd() const {
    return mAngleAdd;
}

inline cEffectAnim* cSizeBillboard::getAnim() {
    return &mAnim;
}

inline const MtColor& cSizeBillboard::getCurColor() const {
    return mColor[mCurDataIndex];
}

inline MtColor* cSizeBillboard::getCurColorPtr() {
    return &mColor[mCurDataIndex];
}

inline f32 cSizeBillboard::getHeightAdd() const {
    return mHeightAdd;
}

inline f32 cSizeBillboard::getNextHeight() const {
    return mParam[mOldDataIndex].w + mHeightAdd;
}

inline f32 cSizeBillboard::getNextWidth() const {
    return mParam[mOldDataIndex].z + mWidthAdd;
}

inline f32 cSizeBillboard::getOldAngle() const {
    return mAngle[mOldDataIndex];
}

inline f32 cSizeBillboard::getPatNoKeyframeRate() const {
    return mPatNoKeyframeRate;
}

inline const MtColor& cSizeBillboard::getSrcColor() const {
    return mSrcColor;
}

inline u32 cSizeBillboard::getSrcColorKeyframeRate() const {
    return mSrcColorKeyframeRate;
}

inline f32 cSizeBillboard::getWidthAdd() const {
    return mWidthAdd;
}

inline void cSizeBillboard::initAngle(f32 Angle, f32 AngleAdd) {
    if ((getStatus() & PTCL_STATUS_SYMMETRY) != 0) {
        mAngle[0] = mAngle[1] = -Angle;
        if ((getStatus() & PTCL_STATUS_CALC_ANGLE) != 0) {
            mAngleAdd = -AngleAdd;
        } else {
            mAngleAdd = AngleAdd;
        }
    } else {
        mAngle[0] = mAngle[1] = Angle;
        mAngleAdd = AngleAdd;
    }
}

inline void cSizeBillboard::initColor(const MtColor& Color) {
    mColor[0] = mColor[1] = Color;
}

inline void cSizeBillboard::initHeight(f32 Height, f32 HeightAdd, f32 Coef) {
    mParam[0].y = mParam[1].y = Height * Coef;
    mParam[0].w = mParam[1].w = Height;
    mHeightAdd = HeightAdd;
}

inline void cSizeBillboard::initSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cSizeBillboard::initSrcColorKeyframeRate(u32 Rate) {
    mSrcColorKeyframeRate = Rate;
}

inline void cSizeBillboard::initWidth(f32 Width, f32 WidthAdd, f32 Coef) {
    mParam[0].x = mParam[1].x = Width * Coef;
    mParam[0].z = mParam[1].z = Width;
    mWidthAdd = WidthAdd;
}

inline void cSizeBillboard::setAngleAdd(f32 AngleAdd) {
    mAngleAdd = AngleAdd;
}

inline void cSizeBillboard::setCurAngle(f32 Angle) {
    mAngle[mCurDataIndex] = Angle;
}

inline void cSizeBillboard::setCurColor(const MtColor& Color) {
    mColor[mCurDataIndex] = Color;
}

inline void cSizeBillboard::setCurHeight(f32 Height, f32 Coef) {
    mParam[mCurDataIndex].w = Height;
    mParam[mCurDataIndex].y = Height * Coef;
}

inline void cSizeBillboard::setCurWidth(f32 Width, f32 Coef) {
    mParam[mCurDataIndex].z = Width;
    mParam[mCurDataIndex].x = Width * Coef;
}

inline void cSizeBillboard::setSrcColor(const MtColor& Color) {
    mSrcColor = Color;
}

inline void cSizeBillboard::updateCurColor() {
    mColor[mCurDataIndex] = mSrcColor;
}

inline void cSizeBillboard::updatePatNoRate() {
    mPatNoRate[mCurDataIndex] = mAnim.mPatNoRate;
}

inline cEffectAnim* cTexline::getAnim() {
    return &mAnim;
}

inline f32 cTexline::getPatNoKeyframeRate() const {
    // unproven
    return mPatNoKeyframeRate;
}

inline rEffectAnim::SEQ_PAT* cTexline::getSeqPat(rEffectAnim* pAnim, f32 InpRate) const {
    return mAnim.getSeqPat(pAnim, mPatNoRate[mOldDataIndex], mPatNoRate[mCurDataIndex], InpRate);
}

inline void cTexline::initTexline(rEffectList::EFL_PARTICLE_TEXLINE* pTexlineParam) {
    mLineType = pTexlineParam->LineType;
    mLineOfsNum = pTexlineParam->LineOfsNum;
    mColorPlaceNo = pTexlineParam->ColorPlaceNo;
    mColorPlaceType = pTexlineParam->ColorPlaceType;
    mClothType = pTexlineParam->ClothType;
}

inline void cTexline::updatePatNoRate() {
    // unproven
    mPatNoRate[mCurDataIndex] = mAnim.getPatNoRate();
}

inline cEffectAnim* cTrail::getAnim() {
    // unproven
    return &mAnim;
}

inline MtColor* cTrail::getCurColorPtr() {
    return &mColor[mCurDataIndex];
}

inline u32 cTrail::getCurrentSamplingNum() const {
    // unproven
    u32 ofsNum = mTrailMaxOfsNum;
    u32 sampleNum = mSamplingTimer / mSamplingInterval + 2;
    return sampleNum < ofsNum ? sampleNum : ofsNum;
}

inline u32 cTrail::getLastSamplingTimer() const {
    return mSamplingTimer;
}

inline f32 cTrail::getPatNoKeyframeRate() const {
    // unproven
    return mPatNoKeyframeRate;
}

inline f32 cTrail::getPatRepeatCoef() const {
    return mRepeatCoef;
}

inline u32 cTrail::getSamplingInterval() const {
    return mSamplingInterval;
}

inline const MtColor& cTrail::getSrcColor() const {
    // unproven
    return mSrcColor;
}

inline u32 cTrail::getSrcColorKeyframeRate() const {
    // unproven
    return mSrcColorKeyframeRate;
}

inline f32 cTrail::getSrcSize() const {
    // unproven
    return mSrcSize;
}

inline f32 cTrail::getSrcVtxSizeAdd() const {
    return mSrcVtxSizeAdd;
}

inline u32 cTrail::getTexScrollWorkOffset() const {
    // unproven
    return mTexScrollWorkOffset;
}

inline u32 cTrail::getTrailOfsNum() const {
    return mTrailMaxOfsNum;
}

inline f32 cTrail::getVanishLength() const {
    return mVanishLength;
}

inline u32 cTrail::getVertexAppearFrame() const {
    return mAppearFrame;
}

inline u32 cTrail::getVertexKeepFrame() const {
    return mKeepFrame;
}

inline u32 cTrail::getVertexSizeWaitFrame() const {
    return mSizeWaitFrame;
}

inline u32 cTrail::getVertexVanishFrame() const {
    return mVanishFrame;
}

inline f32 cTrail::interpolateSize(f32 InpRate) const {
    f32 t0 = mSize[mCurDataIndex];
    f32 t1 = mSize[mOldDataIndex];
    return t1 + (t0 - t1) * InpRate;
}

inline MtFloat2 cTrail::interpolateTexScrollOffset(f32 InpRate) const {
    return static_cast<const cTextureScroll*>(calcOffset(mTexScrollWorkOffset))->interpolateTexOffset(getCurDataIndex(), InpRate, MtFloat2::Zero);
}

inline bool cTrail::isSamplingUpdateEnable() const {
    return mTrailSamplingUpdate;
}

inline bool cTrail::isTexScroll() const {
    return mTexScrollWorkOffset != 0;
}

inline bool cTrail::isUpdateLifeOnFinish() const {
    return (mTrailSamplingUpdate | mTrailVtxLifeStop) == 0;
}

inline bool cTrail::isUpdateSizeOnFinish() const {
    return mTrailSamplingUpdate | mTrailVtxSizeStop;
}

inline bool cTrail::isVertexProcessing() const {
    return mTrailVtxEnable;
}

inline void cTrail::setCurColor(const MtColor& Color) {
    // unproven
    mColor[mCurDataIndex] = Color;
}

inline void cTrail::setCurSize(f32 Size) {
    // unproven
    mSize[mCurDataIndex] = Size;
}

inline void cTrail::setSrcColor(const MtColor& Color) {
    // unproven
    mSrcColor = Color;
}

inline void cTrail::updateCurColor() {
    // unproven
    mColor[mCurDataIndex] = mSrcColor;
}

inline void cTrail::updatePatNoRate() {
    // unproven
    mPatNoRate[mCurDataIndex] = mAnim.getPatNoRate();
}
