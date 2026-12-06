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
class MtRangeF;
class MtRangeU16;
class MtVector3;
class MtVector4;
class cClothPolygonDrawParam;
class cClothZigzag;
class cEffectAnim;
class cEffectUnitGenerator;
class cParticleGenerator;
class cParticleGeneratorPolygonStrip;
class cParticleGeneratorTrail;
class cParticleSpotLight;
class cPrim;
class cUnit;
namespace nEffect { class SimpleCurve; }
namespace nPrim { struct Material; }
namespace nPrim { struct Rect; }
class rEffectAnim;

// Declarations
class cBillboard;
class cBillboardStrip;
class cClothChain;
class cClothCurve;
class cClothStraight;
class cClothVertex;
class cEffectChain;
class cEffectClothPolygon;
class cEffectLineFix;
class cEffectLineFixEnd;
class cEffectLineLength;
class cEffectLineZigzag;
class cEffectStrip;
class cFilterParticle;
class cLightParticle;
class cLightShaft;
class cLine;
class cLineParticle;
class cMatrixParticle;
class cModelParticle;
class cParticle;
class cParticleAnimParam;
class cParticleLifeCommon;
class cParticleLifeCurveframe;
class cParticleLifeFrame;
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
class cPolygon;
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

class cParticle
{
    friend class cEffectUnitGenerator;
    friend class cParticleGenerator;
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

class cMatrixParticle : public cParticle
{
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
