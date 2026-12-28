#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtMath.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffect2D.h"
#include "rEffectAnim.h"

// Forward declarations
class MtColor;
struct MtFloat2;
class MtMatrix;
class MtPoint;
class MtSize;
class MtVector3;
class MtVector4;
class cDraw;
class cEffectAnim;
class cEffectValueU32;
class cPrim;
namespace nEffect { struct KEYFRAME_INDEX; }
namespace nEffect { class SimpleCurve; }
namespace nPrim { struct Material; }
namespace nPrim { struct Rect; }
namespace nPrim { struct Vertex; }
class rEffectAnim;
class uEffect2D;

// Declarations
class cAnimParticle2D;
class cEffectLineFix2D;
class cEffectLineLength2D;
class cLine2D;
class cModel2D;
class cParticle2D;
class cParticle2DGenerator;
class cParticle2DLifeCurveframe;
class cParticle2DLifeFrame;
class cParticle2DLifeKeyframe;
class cParticle2DMoveAdd;
class cParticle2DMoveCommon;
class cParticle2DMoveCustom;
class cParticle2DMoveMul;
class cPolyline2D;
class cSprite2D;
class cTexline2D;

// Type aliases from DWARF
using f32 = float;
using s32 = int;
using u32 = unsigned int;
using u8 = unsigned char;

class cEffectLineFix2D
{
public:
    MtFloat2 mBaseScaleXY;  // offset: 0x0
    MtFloat2 mBaseScaleXYAdd;  // offset: 0x8
    f32 mBaseAngle;  // offset: 0x10
    f32 mBaseAngleAdd;  // offset: 0x14
    u32 mLineFix3218;  // offset: 0x18
    u32 mLineFix321c;  // offset: 0x1c
};

class cEffectLineLength2D
{
public:
    f32 mBaseLength;  // offset: 0x0
    f32 mBaseLengthAdd;  // offset: 0x4
    f32 mBaseAngle;  // offset: 0x8
    f32 mBaseAngleAdd;  // offset: 0xc
};

class cParticle2D
{
    friend class cParticle2DGenerator;
    friend class uEffect2D;
public:
    enum PTCL_FLAG
    {
        PTCL_FLAG_KILL = 1,
        PTCL_FLAG_KEEP_HOLD_OFF = 2,
        PTCL_FLAG_UPDATE_LIFE = 4,
        PTCL_FLAG_CALC_DIR = 8,
    };
    enum PTCL_LIFE_RNO_TBL
    {
        PTCL_LIFE_RNO_HIDE = 0,
        PTCL_LIFE_RNO_APPEAR = 1,
        PTCL_LIFE_RNO_KEEP = 2,
        PTCL_LIFE_RNO_VANISH = 3,
        PTCL_LIFE_RNO_FINISH = 4,
    };
    enum PTCL_STATUS
    {
        PTCL_STATUS_UNIQUE0 = 1,
        PTCL_STATUS_UNIQUE1 = 2,
        PTCL_STATUS_UNIQUE2 = 4,
        PTCL_STATUS_UNIQUE3 = 8,
        PTCL_STATUS_CALC_SCALE = 16,
        PTCL_STATUS_CALC_SCALE_XY = 32,
        PTCL_STATUS_CALC_ANGLE = 64,
        PTCL_STATUS_CALC_LENGTH = 128,
        PTCL_STATUS_CALC_TEX_SCRL_U = 256,
        PTCL_STATUS_CALC_TEX_SCRL_V = 512,
        PTCL_STATUS_CALC_UNIQUE0 = 1024,
        PTCL_STATUS_CALC_UNIQUE1 = 2048,
        PTCL_STATUS_CALC_ALL = 4080,
        PTCL_STATUS_KEYFRAME_INTENSITY = 4096,
        PTCL_STATUS_KEYFRAME_COLOR = 8192,
        PTCL_STATUS_KEYFRAME_PLACE_COLOR = 16384,
        PTCL_STATUS_KEYFRAME_PAT_NO = 32768,
        PTCL_STATUS_KEYFRAME_SCALE = 65536,
        PTCL_STATUS_KEYFRAME_SCALE_XY = 131072,
        PTCL_STATUS_KEYFRAME_ANGLE = 262144,
        PTCL_STATUS_KEYFRAME_LENGTH = 524288,
        PTCL_STATUS_KEYFRAME_LIFE_RATE = 1048576,
        PTCL_STATUS_KEYFRAME_MOVE_ROT = 2097152,
        PTCL_STATUS_KEYFRAME_MOVE_SPEED = 4194304,
        PTCL_STATUS_KEYFRAME_MOVE_GRV_SPEED = 8388608,
        PTCL_STATUS_KEYFRAME_TEX_SCRL_U = 16777216,
        PTCL_STATUS_KEYFRAME_TEX_SCRL_V = 33554432,
        PTCL_STATUS_KEYFRAME_UNIQUE0 = 67108864,
        PTCL_STATUS_KEYFRAME_UNIQUE1 = 134217728,
        PTCL_STATUS_KEYFRAME_ALL = 268431360,
        PTCL_STATUS_RESERVED0 = 268435456,
        PTCL_STATUS_RESERVED1 = 536870912,
        PTCL_STATUS_RESERVED2 = 1073741824,
        PTCL_STATUS_RESERVED3 = -2147483648,
        PTCL_STATUS_CALC_HEAD_SIZE = 1024,
        PTCL_STATUS_CALC_PLACE_SIZE = 2048,
        PTCL_STATUS_KEYFRAME_HEAD_SIZE = 67108864,
        PTCL_STATUS_KEYFRAME_PLACE_SIZE = 134217728,
        PTCL_STATUS_MODEL_ANIM_INIT = 1,
        PTCL_STATUS_MODEL_ANIM_MOVE = 2,
        PTCL_STATUS_CALC_ROT = 1024,
        PTCL_STATUS_KEYFRAME_MODEL_SCALE = 67108864,
        PTCL_STATUS_KEYFRAME_ROT = 134217728,
    };
public:
    void constructParam(cParticle2D* pPrev, cParticle2D* pNext, u32 No);
    void start(u32 SetNo);
    cParticle2D* getPrev() const;
    cParticle2D* getNext() const;
    void setPrev(cParticle2D* pPrev);
    void setNext(cParticle2D* pNext);
    bool isEnable() const;
    void update(u32 Flag);
    void* calcOffset(u32 Offset);
    u32 getOldDataIndex() const;
    u32 getCurDataIndex() const;
    u32 getParticleNo() const;
    u32 getSetNo() const;
    u32 getTimer() const;
    u32 getFlag() const;
    void setFlag(u32 Flag);
    void addFlag(u32 Flag);
    bool isKill() const;
    u32 getStatus() const;
    void enableStatus(u32 Status);
    void disableStatus(u32 Status);
    f32 getLifeRate();
    void setLifeRate(f32 LifeRate);
    u32 getLineType() const;
    u32 getLineOfsNum() const;
    void initMaterial(u32 No, u32 BlendState, u32 AnimFlag, u32 PrimAttribute);
    void initIntensity(u32 Intensity);
    void initIntIntensity(u32 Intensity);
    void initIntensityKeyframeRate(f32 Rate);
    void initPos(const MtFloat2& Pos);
    const nPrim::Material& getMaterial(u32 No) const;
    u32 getCurIntensity();
    u32* getCurIntIntensityPtr();
    f32 getIntensityKeyframeRate() const;
    f32 getBaseScale() const;
    f32 getBaseScaleAdd() const;
    const MtFloat2& getOldPos() const;
    const MtFloat2& getCurPos() const;
    void setBaseIntensity(u32 Intensity);
    void setBaseScale(f32 Scale);
    void setBaseScaleAdd(f32 ScaleAdd);
    void setOldPos(const MtFloat2&);
    void setCurPos(const MtFloat2& Pos);
    void updateIntensity();
    bool updateBaseScale(f32 BaseScaleAddCoef);
    u32 interpolateIntensity(s32 IntInpRate);
    void prefetch1();
    void prefetch2();
    void prefetch3();
    void prefetch4();
    void kill();
protected:
    cParticle2D* mpPrev;  // offset: 0x0
    cParticle2D* mpNext;  // offset: 0x8
    u32 mParticleNo : 16;  // offset: 0x10
    u32 mSetNo : 16;  // offset: 0x10
    u32 mFlag : 16;  // offset: 0x14
    u32 mEnableFlag : 1;  // offset: 0x14
    u32 mCurDataIndex : 1;  // offset: 0x14
    u32 mOldDataIndex : 1;  // offset: 0x14
    u32 mParticle050e : 5;  // offset: 0x14
    u32 mParticle080f : 8;  // offset: 0x14
    u32 mStatus;  // offset: 0x18
    u32 mTimer;  // offset: 0x1c
    nPrim::Material mMaterial[3];  // offset: 0x20
    MtFloat2 mPos[2];  // offset: 0x38
    f32 mBaseScale;  // offset: 0x48
    f32 mBaseScaleAdd;  // offset: 0x4c
    f32 mLifeRate;  // offset: 0x50
    u32 mLineType : 8;  // offset: 0x54
    u32 mLineOfsNum : 8;  // offset: 0x54
    u32 mParticle084e : 8;  // offset: 0x54
    u32 mParticle084f : 8;  // offset: 0x54
    u32 mIntensity[2];  // offset: 0x58
    u32 mBaseIntensity;  // offset: 0x60
    f32 mIntensityKeyframeRate;  // offset: 0x64
};

class cParticle2DGenerator
{
    friend class uEffect2D;
public:
    enum GEN_STATUS
    {
        GEN_STATUS_MOVE = 1,
        GEN_STATUS_DRAW = 2,
        GEN_STATUS_PARTICLE_MOVE = 4,
        GEN_STATUS_KEYFRAME_SET_NUM = 16,
        GEN_STATUS_KEYFRAME_RANGE = 32,
        GEN_STATUS_FINISH = 32768,
        GEN_STATUS_ACTIVE = 7,
        GEN_STATUS_KEYFRAME = 48,
    };
    enum GEN_RNO_TBL
    {
        GEN_RNO_INIT = 0,
        GEN_RNO_WAIT = 1,
        GEN_RNO_READY = 2,
        GEN_RNO_SET = 3,
        GEN_RNO_INTERVAL = 4,
        GEN_RNO_FINISH = 5,
    };
public:
    class ParticleParam;
public:
    class ParticleParam
    {
    public:
        ParticleParam();
    public:
        MtFloat2 mOfs;  // offset: 0x0
        MtFloat2 mDir;  // offset: 0x8
    };
public:
    void constructParam(uEffect2D* pOwner, u32 ParticleNum, u32 ParticleTotalSize, u8* pParticleBuffTop);
    bool setResourceParam(u32 ListNo, u32 GeneratorNo);
    void initParam();
    void resetParam();
    void restart();
    void finish();
    void updatePosition();
    bool move();
    void draw(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo, u8* pDrawBuff);
    u32 getStatus() const;
    u32 getColorCorrectType() const;
    rEffect2D::ResourceInfo* getResourceInfo() const;
    rEffect2D::E2D_GENERATOR* getGeneratorParam() const;
    rEffect2D::E2D_PARTICLE_COMMON* getParticleParam() const;
    rEffect2D::E2D_LIFE_FRAME* getLifeParam() const;
    rEffect2D::E2D_MOVE_COMMON* getMoveParam() const;
    u32 getGeneratorType() const;
    u32 getParticleType() const;
    u32 getLifeType() const;
    u32 getMoveType() const;
    u32 getGeneratorNo() const;
    u32 getListNo() const;
    u32 getStartRandCtr() const;
    void setRandCtr(u32 RandCtr);
    cParticle2D* openParticle(u32 SetNo);
    cParticle2D* closeParticle(cParticle2D* pParticle);
    void closeParticleAll();
    cParticle2D* getMoveTopParticle();
    cParticle2D* getParticle(u32 No);
    u32 getParticleNum() const;
    u32 getParticleMoveNum() const;
    u32 getTimer() const;
    const MtFloat2& getScreenPos() const;
    const MtColor& getColor(u32) const;
    const MtColor& getPlaceColor(u32) const;
    void setColor(const MtColor&, u32);
    void setPlaceColor(const MtColor&, u32);
    void setAllColor(const MtColor&);
    const MtColor& getOrgColor(u32) const;
    const MtColor& getOrgPlaceColor(u32) const;
    u32 getColorFlag() const;
    bool isColorEnable() const;
    bool isPlaceColorEnable() const;
    bool isColorBlend() const;
    void applyWorldOffset(const MtVector3& Offset);
    void setKeepHoldFlag(u32 Flag);
    bool isFinish() const;
    bool isDraw() const;
private:
    u32 getRand();
    f32 getRandF();
    u32 getRandFix8();
    void initColor(u32 ColorPlaceType, MtColor* pOrgPlaceColor);
    void updateDataIndex();
    u32 updateGenerator();
    void updateLevelCorrection();
    bool initParticle(cParticle2D* pParticle);
    void initParticlePos(cParticle2D* pParticle, ParticleParam& Param);
    void initParticleLifeFrame(cParticle2D* pParticle);
    void initParticleLifeKeyframe(cParticle2D* pParticle);
    void initParticleLifeHideframe(cParticle2D* pParticle);
    void initParticleLifeCurveframe(cParticle2D* pParticle);
    void initParticleMoveNone(cParticle2D* pParticle, const ParticleParam& Param);
    void initParticleMoveAdd(cParticle2D* pParticle, const ParticleParam& Param);
    void initParticleMoveMul(cParticle2D* pParticle, const ParticleParam& Param);
    void initParticleMoveCustom(cParticle2D* pParticle, const ParticleParam& Param);
    void initParticleSprite(cParticle2D* pParticle);
    void initParticlePolyline(cParticle2D* pParticle);
    void initParticleTexline(cParticle2D* pParticle);
    void initParticleLine(cParticle2D* pParticle);
    void initParticleModel(cParticle2D* pParticle);
    void initPrimMaterial(cParticle2D* pParticle, u32 AnimFlag);
    u32 initAnim(cAnimParticle2D* pAnimParticle, u32 AnimFlag);
    void initIntensity(cParticle2D* pParticle);
    void initBaseScale(cParticle2D* pParticle);
    MtColor calcBaseColor();
    MtColor calcBasePlaceColor();
    MtColor calcLifeColor(MtColor Color, f32 LifeRate);
    void initParticleLineOfs(cParticle2D* pParticle, void* pParam);
    void initParticleLineFollowOfs(cParticle2D* pParticle);
    void initParticleLineFixOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_FIX* pLineFixParam);
    void initParticleLineLengthOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_LENGTH* pLineLengthParam);
    void calcParticleLineFixOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_FIX* pLineFixParam, bool UpdateOldFlag);
    void calcParticleLineLengthOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_LENGTH* pLineLengthParam, bool UpdateOldFlag);
    MtMatrix calcParticleMatrix(f32 Angle, const MtFloat2& Dir, u32 ParticleFlag);
    void initParticleModelTexScroll(cModel2D* pModel);
    void moveParticleSpriteLoop();
    void moveParticlePolylineLoop();
    void moveParticleTexlineLoop();
    void moveParticleLineLoop();
    void moveParticleModelLoop();
    bool moveParticleSprite(cParticle2D* pParticle);
    bool moveParticlePolyline(cParticle2D* pParticle);
    bool moveParticleTexline(cParticle2D* pParticle);
    bool moveParticleLine(cParticle2D* pParticle);
    bool moveParticleModel(cParticle2D* pParticle);
    bool moveParticleCommon(cParticle2D* pParticle);
    bool moveParticleMoveNone(cParticle2D* pParticle);
    bool moveParticleMoveAdd(cParticle2D* pParticle);
    bool moveParticleMoveMul(cParticle2D* pParticle);
    bool moveParticleMoveCustom(cParticle2D* pParticle);
    bool moveParticleLifeFrame(cParticle2D* pParticle);
    bool moveParticleLifeKeyframe(cParticle2D* pParticle);
    bool moveParticleLifeHideframe(cParticle2D* pParticle);
    bool moveParticleLifeCurveframe(cParticle2D* pParticle);
    bool moveAnim(cAnimParticle2D* pAnimParticle);
    void moveIntensity(cParticle2D* pParticle);
    bool moveBaseScale(cParticle2D* pParticle);
    bool moveParticleLineOfs(cParticle2D* pParticle, void* pParam);
    void moveParticleLineFollowOfs(cParticle2D* pParticle);
    void moveParticleLineFixOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_FIX* pLineFixParam);
    bool moveParticleLineLengthOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_LENGTH* pLineLengthParam);
    void moveParticleModelTexScroll(cModel2D* pModel);
    void drawParticleSpriteLoop(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo);
    void drawParticlePolylineLoop(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo, u8* pDrawBuff);
    void drawParticleTexlineLoop(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo, u8* pDrawBuff);
    void drawParticleLineLoop(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo, u8* pDrawBuff);
    void drawParticleModelLoop(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo);
    MtVector4 getDrawPos(cDraw* pDraw) const;
    MtVector4 getDrawScale(cDraw* pDraw) const;
    MtVector4 getDrawLineScale(cDraw* pDraw) const;
    MtVector4 getDrawPolylineScale(cDraw* pDraw, f32* pSizeScale) const;
    MtSize getViewportSize(cDraw* pDraw) const;
    s32 getDrawPriorityDepth() const;
    f32 correctParticlePos(f32 Pos, s32 Size);
    MtVector4 calcParticleSpriteRange(const MtFloat2& Pos, const MtFloat2& Scale, const MtPoint& PatCenter, rEffectAnim::SEQ_PAT* pSeqPat, u32 FixAngle);
    MtVector4 calcParticlePolylineRange(const MtFloat2& Pos, MtFloat2* pOfs, u32 VertexNum, f32 HeadSize, f32 PlaceSize);
    MtVector4 calcParticleLineRange(const MtFloat2& Pos, MtFloat2* pOfs, u32 VertexNum);
    u32 calcParticleRepeat(MtFloat2* pPosArray, const MtFloat2& Pos, const MtFloat2& Ofs, const MtSize& Size, const MtVector4& Range);
    void setVertexOfs(cParticle2D* pParticle, MtFloat2* pOfsBuff, u32 OfsNum, const MtVector4& DrawScale);
    u32 setVertexOfsExt(cParticle2D* pParticle, MtFloat2* pOfsBuff, u32 OfsNum, const MtVector4& DrawScale);
    u32 setVertexOfsDiv(cParticle2D* pParticle, MtFloat2* pOfsBuff, u32 OfsNum, u32 DivNum, const MtVector4& DrawScale);
    u32 setVertexOfsDivExt(cParticle2D* pParticle, MtFloat2* pOfsBuff, u32 OfsNum, u32 DivNum, const MtVector4& DrawScale);
    u32 calcVertexOfsDiv(MtFloat2* pOfsBuff, MtFloat2* pBaseOfsBuff, u32 OfsNum, u32 DivNum);
    bool extractLineOfs(MtFloat2* pOfsBuff, u32 Max, cEffectValueU32& Line);
    void setVertexPos(nPrim::Vertex* pVertex, const MtFloat2& Pos, MtFloat2* pOfsBuff, u32 VertexNum);
    bool setPolylineVertexParam(cPolyline2D* pPolyline, nPrim::Vertex* pVertex, nPrim::Rect& Rect, const MtVector4& Param, s32 Transparency);
    bool setPolylineVertexParamExt(cPolyline2D* pPolyline, nPrim::Vertex* pVertex, nPrim::Rect& Rect, const MtVector4& Param, s32 Transparency, u32 VertexNum);
    bool setTexlineVertexParam(cTexline2D* pTexline, nPrim::Vertex* pVertex, s32 Transparency);
    bool setTexlineVertexParamExt(cTexline2D* pTexline, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum);
    void setTexlineVertexPattern(cTexline2D* pTexline, nPrim::Vertex* pVertex, u32 VertexNum);
    bool setLineVertexParam(cLine2D* pLine, nPrim::Vertex* pVertex, s32 Transparency);
    bool setLineVertexParamExt(cLine2D* pLine, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum);
    MtMatrix calcParticleModelDrawMatrix(const MtVector3& Scale, const MtVector3& Rot, u32 RotOrder);
    u32 getKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex) const;
    u32 getKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex, cParticle2D* pParticle) const;
private:
    uEffect2D* mpOwner;  // offset: 0x0
    u32 mGeneratorNo : 16;  // offset: 0x8
    u32 mListNo : 16;  // offset: 0x8
    u32 mStatus : 16;  // offset: 0xc
    u32 mParticleTotalSize : 16;  // offset: 0xc
    u32 mParticleNum : 16;  // offset: 0x10
    u32 mParticleMoveNum : 16;  // offset: 0x10
    MtMatrix mLmat;  // offset: 0x20
    MtVector3 mWorldPos;  // offset: 0x60
    MtFloat2 mScreenPos;  // offset: 0x70
    rEffect2D::ResourceInfo* mpResourceInfo;  // offset: 0x78
    u32 mGeneratorType : 8;  // offset: 0x80
    u32 mParticleType : 8;  // offset: 0x80
    u32 mLifeType : 8;  // offset: 0x80
    u32 mMoveType : 8;  // offset: 0x80
    rEffect2D::E2D_GENERATOR* mpGeneratorParam;  // offset: 0x88
    rEffect2D::E2D_PARTICLE_COMMON* mpParticleParam;  // offset: 0x90
    rEffect2D::E2D_LIFE_FRAME* mpLifeParam;  // offset: 0x98
    rEffect2D::E2D_MOVE_COMMON* mpMoveParam;  // offset: 0xa0
    u32 mRandCtr;  // offset: 0xa8
    u32 mStartRandCtr : 16;  // offset: 0xac
    u32 mWaitFrame : 16;  // offset: 0xac
    u32 mParticlePosOffset : 16;  // offset: 0xb0
    u32 mParticleLifeOffset : 16;  // offset: 0xb0
    u32 mParticleMoveOffset : 16;  // offset: 0xb4
    u32 mRno : 8;  // offset: 0xb4
    u32 mColorCorrectType : 4;  // offset: 0xb4
    u32 mCurDataIndex : 1;  // offset: 0xb4
    u32 mOldDataIndex : 1;  // offset: 0xb4
    u32 mEachFrameMode : 1;  // offset: 0xb4
    u32 mKeepHoldFlag : 1;  // offset: 0xb4
    cParticle2D* mpMoveTopParticle;  // offset: 0xb8
    cParticle2D* mpMoveBotParticle;  // offset: 0xc0
    cParticle2D* mpStockTopParticle;  // offset: 0xc8
    cParticle2D* mpStockBotParticle;  // offset: 0xd0
    u8* mpParticleBuff;  // offset: 0xd8
    u32 mPrimAttribute[3];  // offset: 0xe0
    u32 mTimer;  // offset: 0xec
    u32 mSetTimer : 16;  // offset: 0xf0
    u32 mLoopCtr : 16;  // offset: 0xf0
    u32 mSetParticleTotal;  // offset: 0xf4
    u32 mSetFrameTotal;  // offset: 0xf8
    f32 mSetFrameOfs;  // offset: 0xfc
    f32 mIntervalFrameOfs;  // offset: 0x100
    u32 mSetNumKeyframeRandom;  // offset: 0x104
    u32 mColorFlag : 8;  // offset: 0x108
    u32 mGenerator08cd : 8;  // offset: 0x108
    u32 mGenerator08ce : 8;  // offset: 0x108
    u32 mGenerator08cf : 8;  // offset: 0x108
    MtColor mColor[2];  // offset: 0x10c
    MtColor mPlaceColor[2];  // offset: 0x114
    MtColor* mpOrgColor;  // offset: 0x120
    MtColor* mpOrgPlaceColor;  // offset: 0x128
    u32 mGeneratorOptionFlag;  // offset: 0x130
    u32 mGenerator32ec;  // offset: 0x134
};

class cParticle2DLifeCurveframe
{
public:
    f32 mLifeRate;  // offset: 0x0
    u32 mLifeTimer : 16;  // offset: 0x4
    u32 mLifeRno : 8;  // offset: 0x4
    u32 mLifeCurveframe0807 : 8;  // offset: 0x4
    u32 mLifeCurveframe1608 : 16;  // offset: 0x8
    u32 mVanishFrame : 16;  // offset: 0x8
    u32 mCurveFrame : 16;  // offset: 0xc
    u32 mCurveTimer : 16;  // offset: 0xc
    nEffect::SimpleCurve mLifeRateCurve;  // offset: 0x10
};

class cParticle2DLifeFrame
{
public:
    u32 mAppearFrame : 16;  // offset: 0x0
    u32 mKeepFrame : 16;  // offset: 0x0
    u32 mVanishFrame : 16;  // offset: 0x4
    u32 mLifeTimer : 16;  // offset: 0x4
    u32 mKeepHoldTimer : 16;  // offset: 0x8
    u32 mLifeRno : 8;  // offset: 0x8
    u32 mKeepHoldFlag : 1;  // offset: 0x8
    u32 mLifeFrame070b : 7;  // offset: 0x8
    f32 mLifeRate;  // offset: 0xc
};

class cParticle2DLifeKeyframe
{
public:
    f32 mLifeRate;  // offset: 0x0
    f32 mLifeRateKeyframeRate;  // offset: 0x4
    u32 mVanishFrame : 16;  // offset: 0x8
    u32 mLifeTimer : 16;  // offset: 0x8
    u32 mLifeRno : 8;  // offset: 0xc
    u32 mLifeKeyframe080d : 8;  // offset: 0xc
    u32 mLifeKeyframe080e : 8;  // offset: 0xc
    u32 mLifeKeyframe080f : 8;  // offset: 0xc
};

class cParticle2DMoveCommon
{
public:
    const MtFloat2& getDir() const;
    void setDir(const MtFloat2& Dir);
protected:
    MtFloat2 mDir;  // offset: 0x0
};

class cParticle2DMoveCustom : public cParticle2DMoveCommon
{
    friend class uEffect2D;
public:
    const MtFloat2& getOfs() const;
    void setOfs(const MtFloat2& Ofs);
protected:
    MtFloat2 mOfs;  // offset: 0x8
};

class cParticle2DMoveMul : public cParticle2DMoveCommon
{
public:
    f32 mSpeed;  // offset: 0x8
    f32 mSpeedCoef;  // offset: 0xc
    MtFloat2 mGravity;  // offset: 0x10
    MtFloat2 mSpeedVec;  // offset: 0x18
    MtFloat2 mGravitySpeed;  // offset: 0x20
    f32 mRotKeyframeRate;  // offset: 0x28
    f32 mSpeedKeyframeRate;  // offset: 0x2c
    MtFloat2 mGravitySpeedKeyframeRate;  // offset: 0x30
    u32 mMoveMul3238;  // offset: 0x38
    u32 mMoveMul323c;  // offset: 0x3c
};

class cAnimParticle2D : public cParticle2D
{
    friend class cParticle2DGenerator;
public:
    void initPatNoRate(f32 PatNoRate);
    void initPatNoKeyframeRate(f32 PatNoKeyframeRate);
    cEffectAnim* getAnim();
    f32 getPatNoKeyframeRate();
    void setCurPatNoRate(f32 PatNoRate);
    rEffectAnim::SEQ_PAT* getSeqPat(rEffectAnim* pAnim, f32 InpRate) const;
    nPrim::Rect getSeqPatRect(rEffectAnim* pAnim, f32 InpRate) const;
protected:
    cEffectAnim mAnim;  // offset: 0x68
    f32 mPatNoRate[2];  // offset: 0x78
    f32 mPatNoKeyframeRate;  // offset: 0x80
    u32 mAnimParticle327c;  // offset: 0x84
};

class cLine2D : public cParticle2D
{
public:
    void initLine(rEffect2D::E2D_PARTICLE_LINE* pLineParam);
    void initHeadColor(const MtColor& Color);
    void initPlaceColor(const MtColor& Color);
    u32 getColorPlaceNo() const;
    u32 getColorPlaceType() const;
    bool isColorPlace() const;
    const MtColor& getBaseHeadColor() const;
    const MtColor& getBasePlaceColor() const;
    u32 getBaseHeadColorKeyframeRate() const;
    u32 getBasePlaceColorKeyframeRate() const;
    const MtColor& getCurHeadColor() const;
    const MtColor& getCurPlaceColor() const;
    MtColor* getCurColorPtr();
    void setBaseHeadColor(const MtColor& Color);
    void setBasePlaceColor(const MtColor& Color);
    void setBaseHeadColorKeyframeRate(u32 KeyframeRate);
    void setBasePlaceColorKeyframeRate(u32 KeyframeRate);
    void setCurHeadColor(const MtColor& Color);
    void setCurPlaceColor(const MtColor& Color);
    void updateHeadColor();
    void updatePlaceColor();
    MtVector3 interpolateParam(f32 InpRate);
    MtColor interpolateHeadColor(s32 IntInpRate);
    MtColor interpolatePlaceColor(s32 IntInpRate);
protected:
    MtColor mColor[2][2];  // offset: 0x68
    MtColor mBaseHeadColor;  // offset: 0x78
    MtColor mBasePlaceColor;  // offset: 0x7c
    u32 mBaseHeadColorKeyframeRate : 16;  // offset: 0x80
    u32 mBasePlaceColorKeyframeRate : 16;  // offset: 0x80
    u32 mColorPlaceNo : 8;  // offset: 0x84
    u32 mColorPlaceType : 4;  // offset: 0x84
    u32 mLine047d : 4;  // offset: 0x84
    u32 mLine087e : 8;  // offset: 0x84
    u32 mLine087f : 8;  // offset: 0x84
};

class cModel2D : public cParticle2D
{
    friend class cParticle2DGenerator;
public:
    void initModel(rEffect2D::E2D_PARTICLE_MODEL* pModelParam);
    void initPartsNo(f32 PartsNo, f32 PartsSpeed, u32 PrimitiveNo);
    void initColor(const MtColor& Color);
    void initModelScale(const MtVector4& ModelScale, const MtVector3& ModelScaleAdd);
    void initModelAnimFlag(u32 AnimFlag);
    void initRot(const MtVector3& Rot, const MtVector3& RotAdd);
    void initTexScrollWorkOffset(u32 Offset);
    f32 getPartsNo() const;
    f32 getPartsSpeed() const;
    u32 getPrimitiveNo() const;
    u32 getRotOrder() const;
    u32 getModelAnimFlag() const;
    f32 getEnvMapPower() const;
    const MtColor& getBaseColor() const;
    u32 getBaseColorKeyframeRate() const;
    const MtColor& getCurColor() const;
    MtColor* getCurColorPtr();
    const MtVector3& getModelScaleAdd() const;
    const MtVector3& getCurRot() const;
    const MtVector3& getOldRot() const;
    const MtVector3& getRotAdd() const;
    bool isTexScroll() const;
    void setPartsNo(f32 PartsNo, u32 PrimitiveNo);
    void setBaseColor(const MtColor& Color);
    void setBaseColorKeyframeRate(u32 KeyframeRate);
    void setCurColor(const MtColor& Color);
    void setCurModelScale(const MtVector4& ModelScale);
    void setCurRot(const MtVector3& Rot);
    void setRotAdd(const MtVector3&);
    void setEnvMapPower(f32);
    void updateColor();
    void updateModelScale();
    void updateRot(f32 Coef);
    MtColor interpolateColor(s32 IntInpRate);
    MtVector4 interpolateParam(f32 InpRate);
    MtVector3 interpolateRot(f32 InpRate);
    MtVector3 interpolateModelScale(f32 InpRate);
    MtFloat2 interpolateTexScrollOffset(f32 InpRate);
protected:
    MtVector3 mRot[2];  // offset: 0x70
    MtVector4 mModelScale[2];  // offset: 0x90
    MtColor mColor[2];  // offset: 0xb0
    MtColor mBaseColor;  // offset: 0xb8
    u32 mBaseColorKeyframeRate : 16;  // offset: 0xbc
    u32 mTexScrollWorkOffset : 16;  // offset: 0xbc
    MtVector3 mRotAdd;  // offset: 0xc0
    MtVector3 mModelScaleAdd;  // offset: 0xd0
    f32 mPartsNo;  // offset: 0xe0
    f32 mPartsSpeed;  // offset: 0xe4
    u32 mPrimitiveNo : 8;  // offset: 0xe8
    u32 mRotOrder : 4;  // offset: 0xe8
    u32 mModel04d9 : 4;  // offset: 0xe8
    u32 mModelAnimFlag : 16;  // offset: 0xe8
    f32 mEnvMapPower;  // offset: 0xec
};

class cParticle2DMoveAdd : public cParticle2DMoveCommon
{
public:
    f32 mSpeed;  // offset: 0x8
    f32 mAcceleration;  // offset: 0xc
    MtFloat2 mGravity;  // offset: 0x10
    MtFloat2 mSpeedVec;  // offset: 0x18
    MtFloat2 mAccelerationVec;  // offset: 0x20
    MtFloat2 mGravitySpeed;  // offset: 0x28
    f32 mRotKeyframeRate;  // offset: 0x30
    f32 mSpeedKeyframeRate;  // offset: 0x34
    MtFloat2 mGravitySpeedKeyframeRate;  // offset: 0x38
};

class cPolyline2D : public cAnimParticle2D
{
public:
    void initPolyline(rEffect2D::E2D_PARTICLE_POLYLINE* pPolylineParam);
    void initHeadColor(const MtColor& Color);
    void initPlaceColor(const MtColor& Color);
    void initBaseHeadSize(f32 Size, f32 SizeAdd);
    void initHeadSize(f32 Size);
    void initBasePlaceSize(f32 Size, f32 SizeAdd);
    void initPlaceSize(f32 Size);
    u32 getColorPlaceNo() const;
    u32 getColorPlaceType() const;
    bool isColorPlace() const;
    u32 getSizePlaceNo() const;
    u32 getSizePlaceType() const;
    bool isSizePlace() const;
    const MtColor& getBaseHeadColor() const;
    const MtColor& getBasePlaceColor() const;
    u32 getBaseHeadColorKeyframeRate() const;
    u32 getBasePlaceColorKeyframeRate() const;
    const MtColor& getCurHeadColor() const;
    const MtColor& getCurPlaceColor() const;
    MtColor* getCurColorPtr();
    f32 getBaseHeadSize() const;
    f32 getBaseHeadSizeAdd() const;
    f32 getBasePlaceSize() const;
    f32 getBasePlaceSizeAdd() const;
    f32 getCurHeadSize() const;
    f32 getCurPlaceSize() const;
    void setBaseHeadColor(const MtColor& Color);
    void setBasePlaceColor(const MtColor& Color);
    void setBaseHeadColorKeyframeRate(u32 KeyframeRate);
    void setBasePlaceColorKeyframeRate(u32 KeyframeRate);
    void setCurHeadColor(const MtColor& Color);
    void setCurPlaceColor(const MtColor& Color);
    void setBaseHeadSize(f32 Size);
    void setBasePlaceSize(f32 Size);
    void setCurHeadSize(f32 Size);
    void setCurPlaceSize(f32 Size);
    void updateHeadColor();
    void updatePlaceColor();
    MtVector4 interpolateParam(f32 InpRate);
    MtColor interpolateHeadColor(s32 IntInpRate);
    MtColor interpolatePlaceColor(s32 IntInpRate);
protected:
    f32 mHeadSize[2];  // offset: 0x88
    f32 mPlaceSize[2];  // offset: 0x90
    MtColor mColor[2][2];  // offset: 0x98
    f32 mBaseHeadSize;  // offset: 0xa8
    f32 mBaseHeadSizeAdd;  // offset: 0xac
    f32 mBasePlaceSize;  // offset: 0xb0
    f32 mBasePlaceSizeAdd;  // offset: 0xb4
    MtColor mBaseHeadColor;  // offset: 0xb8
    MtColor mBasePlaceColor;  // offset: 0xbc
    u32 mBaseHeadColorKeyframeRate : 16;  // offset: 0xc0
    u32 mBasePlaceColorKeyframeRate : 16;  // offset: 0xc0
    u32 mColorPlaceNo : 8;  // offset: 0xc4
    u32 mSizePlaceNo : 8;  // offset: 0xc4
    u32 mColorPlaceType : 4;  // offset: 0xc4
    u32 mSizePlaceType : 4;  // offset: 0xc4
    u32 mPolyline04bf : 8;  // offset: 0xc4
};

class cSprite2D : public cAnimParticle2D
{
public:
    void initColor(const MtColor& Color);
    void initScaleXY();
    void initAngle(f32 Angle);
    void initAngleAdd(f32 AngleAdd);
    const MtColor& getBaseColor() const;
    u32 getBaseColorKeyframeRate() const;
    const MtFloat2& getBaseScaleXY() const;
    const MtFloat2& getBaseScaleXYAdd() const;
    const MtColor& getCurColor() const;
    f32 getAngleAdd();
    MtColor* getCurColorPtr();
    void setBaseColor(const MtColor& Color);
    void setBaseColorKeyframeRate(u32 KeyframeRate);
    void setBaseScaleXY(const MtFloat2& ScaleXY);
    void setBaseScaleXYAdd(const MtFloat2& ScaleXYAdd);
    void setCurColor(const MtColor& Color);
    void setCurAngle(f32 Angle);
    void updateColor();
    bool updateBaseScaleXY();
    void updateKeyframeBaseScaleXY(const MtFloat2& BaseScaleXY);
    void updateScaleXY();
    void updateAngle(f32 AngleAddCoef);
    MtColor interpolateColor(s32 IntInpRate) const;
    MtVector4 interpolateParam(f32 InpRate);
    f32 interpolateAngle(f32 InpRate);
protected:
    f32 mScaleX[2];  // offset: 0x88
    f32 mScaleY[2];  // offset: 0x90
    f32 mAngle[2];  // offset: 0x98
    MtColor mColor[2];  // offset: 0xa0
    MtFloat2 mBaseScaleXY;  // offset: 0xa8
    MtFloat2 mBaseScaleXYAdd;  // offset: 0xb0
    MtColor mBaseColor;  // offset: 0xb8
    f32 mAngleAdd;  // offset: 0xbc
    u32 mBaseColorKeyframeRate : 16;  // offset: 0xc0
    u32 mSprite16ba : 16;  // offset: 0xc0
    u32 mSprite32bc;  // offset: 0xc4
};

class cTexline2D : public cAnimParticle2D
{
public:
    void initTexline(rEffect2D::E2D_PARTICLE_TEXLINE* pTexlineParam);
    void initHeadColor(const MtColor& Color);
    void initPlaceColor(const MtColor& Color);
    u32 getColorPlaceNo() const;
    u32 getColorPlaceType() const;
    bool isColorPlace() const;
    const MtColor& getBaseHeadColor() const;
    const MtColor& getBasePlaceColor() const;
    u32 getBaseHeadColorKeyframeRate() const;
    u32 getBasePlaceColorKeyframeRate() const;
    const MtColor& getCurHeadColor() const;
    const MtColor& getCurPlaceColor() const;
    MtColor* getCurColorPtr();
    void setBaseHeadColor(const MtColor& Color);
    void setBasePlaceColor(const MtColor& Color);
    void setBaseHeadColorKeyframeRate(u32 KeyframeRate);
    void setBasePlaceColorKeyframeRate(u32 KeyframeRate);
    void setCurHeadColor(const MtColor& Color);
    void setCurPlaceColor(const MtColor& Color);
    void updateHeadColor();
    void updatePlaceColor();
    MtVector3 interpolateParam(f32 InpRate);
    MtColor interpolateHeadColor(s32 IntInpRate);
    MtColor interpolatePlaceColor(s32 IntInpRate);
protected:
    MtColor mColor[2][2];  // offset: 0x88
    MtColor mBaseHeadColor;  // offset: 0x98
    MtColor mBasePlaceColor;  // offset: 0x9c
    u32 mBaseHeadColorKeyframeRate : 16;  // offset: 0xa0
    u32 mBasePlaceColorKeyframeRate : 16;  // offset: 0xa0
    u32 mColorPlaceNo : 8;  // offset: 0xa4
    u32 mColorPlaceType : 4;  // offset: 0xa4
    u32 mTexline049d : 4;  // offset: 0xa4
    u32 mTexline089e : 8;  // offset: 0xa4
    u32 mTexline089f : 8;  // offset: 0xa4
};

inline u32 cParticle2DGenerator::getGeneratorNo() const {
    return this->mGeneratorNo;
}

inline cEffectAnim* cAnimParticle2D::getAnim() {
    return &mAnim;
}

inline f32 cAnimParticle2D::getPatNoKeyframeRate() {
    return mPatNoKeyframeRate;
}

inline rEffectAnim::SEQ_PAT* cAnimParticle2D::getSeqPat(rEffectAnim* pAnim, f32 InpRate) const {
    return mAnim.getSeqPat(pAnim, mPatNoRate[mOldDataIndex], mPatNoRate[mCurDataIndex], InpRate);
}

inline void cAnimParticle2D::initPatNoKeyframeRate(f32 PatNoKeyframeRate) {
    // unproven
    mPatNoKeyframeRate = PatNoKeyframeRate;
}

inline void cAnimParticle2D::initPatNoRate(f32 PatNoRate) {
    // unproven
    mPatNoRate[0] = mPatNoRate[1] = PatNoRate;
}

inline void cAnimParticle2D::setCurPatNoRate(f32 PatNoRate) {
    mPatNoRate[mCurDataIndex] = PatNoRate;
}

inline const MtColor& cLine2D::getBaseHeadColor() const {
    return mBaseHeadColor;
}

inline u32 cLine2D::getBaseHeadColorKeyframeRate() const {
    return mBaseHeadColorKeyframeRate;
}

inline const MtColor& cLine2D::getBasePlaceColor() const {
    return mBasePlaceColor;
}

inline u32 cLine2D::getBasePlaceColorKeyframeRate() const {
    return mBasePlaceColorKeyframeRate;
}

inline MtColor* cLine2D::getCurColorPtr() {
    return mColor[mCurDataIndex];
}

inline const MtColor& cLine2D::getCurHeadColor() const {
    return mColor[mCurDataIndex][0];
}

inline const MtColor& cLine2D::getCurPlaceColor() const {
    return mColor[mCurDataIndex][1];
}

inline void cLine2D::initHeadColor(const MtColor& Color) {
    mColor[0][0] = mColor[1][0] = Color;
}

inline void cLine2D::initLine(rEffect2D::E2D_PARTICLE_LINE* pLineParam) {
    mLineType = pLineParam->LineType;
    mLineOfsNum = pLineParam->LineOfsNum;
    mColorPlaceNo = pLineParam->ColorPlaceNo;
    mColorPlaceType = pLineParam->ColorPlaceType;
}

inline void cLine2D::initPlaceColor(const MtColor& Color) {
    mColor[0][1] = mColor[1][1] = Color;
}

inline bool cLine2D::isColorPlace() const {
    return mColorPlaceType != 0;
}

inline void cLine2D::setBaseHeadColor(const MtColor& Color) {
    mBaseHeadColor = Color;
}

inline void cLine2D::setBaseHeadColorKeyframeRate(u32 KeyframeRate) {
    mBaseHeadColorKeyframeRate = KeyframeRate;
}

inline void cLine2D::setBasePlaceColor(const MtColor& Color) {
    mBasePlaceColor = Color;
}

inline void cLine2D::setBasePlaceColorKeyframeRate(u32 KeyframeRate) {
    mBasePlaceColorKeyframeRate = KeyframeRate;
}

inline void cLine2D::setCurHeadColor(const MtColor& Color) {
    mColor[mCurDataIndex][0] = Color;
}

inline void cLine2D::setCurPlaceColor(const MtColor& Color) {
    mColor[mCurDataIndex][1] = Color;
}

inline void cLine2D::updateHeadColor() {
    mColor[mCurDataIndex][0] = mBaseHeadColor;
}

inline void cLine2D::updatePlaceColor() {
    mColor[mCurDataIndex][1] = mBasePlaceColor;
}

inline void cParticle2D::addFlag(u32 Flag) {
    mFlag |= Flag;
}

inline void* cParticle2D::calcOffset(u32 Offset) {
    return reinterpret_cast<u8*>(this) + Offset;
}

inline void cParticle2D::constructParam(cParticle2D* pPrev, cParticle2D* pNext, u32 No) {
    mpPrev = pPrev;
    mpNext = pNext;
    mParticleNo = No;
    mEnableFlag = 0;
}

inline void cParticle2D::enableStatus(u32 Status) {
    mStatus |= Status;
}

inline f32 cParticle2D::getBaseScale() const {
    return mBaseScale;
}

inline f32 cParticle2D::getBaseScaleAdd() const {
    // unproven
    return mBaseScaleAdd;
}

inline u32 cParticle2D::getCurDataIndex() const {
    return mCurDataIndex;
}

inline u32* cParticle2D::getCurIntIntensityPtr() {
    return &mIntensity[mCurDataIndex];
}

inline u32 cParticle2D::getCurIntensity() {
    return mIntensity[mCurDataIndex];
}

inline const MtFloat2& cParticle2D::getCurPos() const {
    return mPos[mCurDataIndex];
}

inline u32 cParticle2D::getFlag() const {
    return mFlag;
}

inline f32 cParticle2D::getIntensityKeyframeRate() const {
    // unproven
    return mIntensityKeyframeRate;
}

inline f32 cParticle2D::getLifeRate() {
    return mLifeRate;
}

inline u32 cParticle2D::getLineOfsNum() const {
    return mLineOfsNum;
}

inline u32 cParticle2D::getLineType() const {
    return mLineType;
}

inline cParticle2D* cParticle2D::getNext() const {
    // unproven
    return mpNext;
}

inline u32 cParticle2D::getOldDataIndex() const {
    return mOldDataIndex;
}

inline cParticle2D* cParticle2D::getPrev() const {
    // unproven
    return mpPrev;
}

inline u32 cParticle2D::getStatus() const {
    return mStatus;
}

inline u32 cParticle2D::getTimer() const {
    // unproven
    return mTimer;
}

inline void cParticle2D::initIntIntensity(u32 Intensity) {
    mIntensity[0] = mIntensity[1] = Intensity;
}

inline void cParticle2D::initIntensity(u32 Intensity) {
    mBaseIntensity = mIntensity[0] = mIntensity[1] = Intensity;
}

inline void cParticle2D::initIntensityKeyframeRate(f32 Rate) {
    mIntensityKeyframeRate = Rate;
}

inline void cParticle2D::initMaterial(u32 No, u32 BlendState, u32 AnimFlag, u32 PrimAttribute) {
    // unproven
    u64 data;
    [](nPrim::Material& material, u32 bs, u32 attr, u32 trans) {
        material.data = 0;
        material.bs_idx = bs;
        material.transform = trans;
        material.attribute = attr;
    }(reinterpret_cast<nPrim::Material&>(data), BlendState, PrimAttribute, ((AnimFlag >> 8) & 3) | ((AnimFlag >> 10) & 4));
    mMaterial[No].data = data;
    mMaterial[No].tex_handle = 0;
}

inline void cParticle2D::initPos(const MtFloat2& Pos) {
    mPos[0] = mPos[1] = Pos;
}

inline void cParticle2D::kill() {
    // unproven
    mEnableFlag = 0;
}

inline void cParticle2D::prefetch3() {
    if (mpNext != nullptr) {
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
    }
}

inline void cParticle2D::prefetch4() {
    if (mpNext != nullptr) {
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
        __builtin_prefetch(mpNext, 0, 3);
    }
}

inline void cParticle2D::setBaseIntensity(u32 Intensity) {
    // unproven
    mBaseIntensity = Intensity;
}

inline void cParticle2D::setBaseScale(f32 Scale) {
    mBaseScale = Scale;
}

inline void cParticle2D::setBaseScaleAdd(f32 ScaleAdd) {
    mBaseScaleAdd = ScaleAdd;
}

inline void cParticle2D::setCurPos(const MtFloat2& Pos) {
    mPos[mCurDataIndex] = Pos;
}

inline void cParticle2D::setLifeRate(f32 LifeRate) {
    mLifeRate = LifeRate;
}

inline void cParticle2D::setNext(cParticle2D* pNext) {
    // unproven
    mpNext = pNext;
}

inline void cParticle2D::setPrev(cParticle2D* pPrev) {
    // unproven
    mpPrev = pPrev;
}

inline void cParticle2D::start(u32 SetNo) {
    // unproven
    mSetNo = SetNo;
    mEnableFlag = 1;
    mCurDataIndex = 0;
    mOldDataIndex = 1;
    mStatus = 0;
    mTimer = 0;
    mLifeRate = 1.0f;
}

inline void cParticle2D::update(u32 Flag) {
    mCurDataIndex ^= 1u;
    mOldDataIndex ^= 1u;
    mPos[mCurDataIndex] = mPos[mOldDataIndex];
    mFlag = Flag;
    mTimer++;
}

inline bool cParticle2D::updateBaseScale(f32 BaseScaleAddCoef) {
    // unproven
    mBaseScale += mBaseScaleAdd;
    if (mBaseScale <= 0.0f) {
        return false;
    }
    mBaseScaleAdd *= BaseScaleAddCoef;
    return true;
}

inline void cParticle2D::updateIntensity() {
    // unproven
    mIntensity[mCurDataIndex] = mBaseIntensity;
}

inline void cParticle2DGenerator::applyWorldOffset(const MtVector3& Offset) {
    mWorldPos += Offset;
}

inline MtColor cParticle2DGenerator::calcLifeColor(MtColor Color, f32 LifeRate) {
    if (mLifeType != rEffect2D::LIFE_TYPE_NONE) {
        s32 rate = static_cast<s32>(LifeRate * 256.0f);
        switch (mLifeType) {
        case rEffect2D::LIFE_TYPE_FRAME_ALPHA:
        case rEffect2D::LIFE_TYPE_KEYFRAME_ALPHA:
        case rEffect2D::LIFE_TYPE_HIDEFRAME_ALPHA:
        case rEffect2D::LIFE_TYPE_CURVEFRAME_ALPHA:
            Color.a = (Color.a * rate) >> 8;
            break;
        case rEffect2D::LIFE_TYPE_FRAME_COLOR:
        case rEffect2D::LIFE_TYPE_KEYFRAME_COLOR:
        case rEffect2D::LIFE_TYPE_HIDEFRAME_COLOR:
        case rEffect2D::LIFE_TYPE_CURVEFRAME_COLOR:
            Color.r = (Color.r * rate) >> 8;
            Color.g = (Color.g * rate) >> 8;
            Color.b = (Color.b * rate) >> 8;
            break;
        }
    }
    return Color;
}

inline u32 cParticle2DGenerator::getColorCorrectType() const {
    return mColorCorrectType;
}

inline u32 cParticle2DGenerator::getLifeType() const {
    return mLifeType;
}

inline u32 cParticle2DGenerator::getMoveType() const {
    return mMoveType;
}

inline cParticle2D* cParticle2DGenerator::getParticle(u32 No) {
    return reinterpret_cast<cParticle2D*>(mpParticleBuff + mParticleTotalSize * No);
}

inline u32 cParticle2DGenerator::getParticleType() const {
    return mParticleType;
}

inline u32 cParticle2DGenerator::getRand() {
    return MtMath::randomT(++mRandCtr);
}

inline f32 cParticle2DGenerator::getRandF() {
    return MtMath::randomTF(++mRandCtr);
}

inline u32 cParticle2DGenerator::getRandFix8() {
    u32 rand = getRand();
    return (rand & 0xff) != 0 ? rand & 0xff : rand & 0x100;
}

inline const MtFloat2& cParticle2DGenerator::getScreenPos() const {
    return mScreenPos;
}

inline u32 cParticle2DGenerator::getTimer() const {
    // unproven
    return mTimer;
}

inline void cParticle2DGenerator::setKeepHoldFlag(u32 Flag) {
    mKeepHoldFlag = Flag;
}

inline void cParticle2DGenerator::updateDataIndex() {
    mCurDataIndex ^= 1;
    mOldDataIndex ^= 1;
}

inline cParticle2DGenerator::ParticleParam::ParticleParam() {
    mOfs = mDir = MtFloat2::Zero;
}

inline const MtFloat2& cParticle2DMoveCommon::getDir() const {
    return mDir;
}

inline void cParticle2DMoveCommon::setDir(const MtFloat2& Dir) {
    mDir = Dir;
}

inline const MtFloat2& cParticle2DMoveCustom::getOfs() const {
    // unproven
    return mOfs;
}

inline void cParticle2DMoveCustom::setOfs(const MtFloat2& Ofs) {
    // unproven
    mOfs = Ofs;
}

inline const MtColor& cPolyline2D::getBaseHeadColor() const {
    return mBaseHeadColor;
}

inline u32 cPolyline2D::getBaseHeadColorKeyframeRate() const {
    return mBaseHeadColorKeyframeRate;
}

inline f32 cPolyline2D::getBaseHeadSize() const {
    return mBaseHeadSize;
}

inline f32 cPolyline2D::getBaseHeadSizeAdd() const {
    return mBaseHeadSizeAdd;
}

inline const MtColor& cPolyline2D::getBasePlaceColor() const {
    return mBasePlaceColor;
}

inline u32 cPolyline2D::getBasePlaceColorKeyframeRate() const {
    return mBasePlaceColorKeyframeRate;
}

inline f32 cPolyline2D::getBasePlaceSize() const {
    return mBasePlaceSize;
}

inline f32 cPolyline2D::getBasePlaceSizeAdd() const {
    return mBasePlaceSizeAdd;
}

inline MtColor* cPolyline2D::getCurColorPtr() {
    return mColor[mCurDataIndex];
}

inline const MtColor& cPolyline2D::getCurHeadColor() const {
    return mColor[mCurDataIndex][0];
}

inline f32 cPolyline2D::getCurHeadSize() const {
    return mHeadSize[mCurDataIndex];
}

inline bool cPolyline2D::isColorPlace() const {
    return mColorPlaceType != 0;
}

inline bool cPolyline2D::isSizePlace() const {
    return mSizePlaceType != 0;
}

inline void cPolyline2D::setBaseHeadColor(const MtColor& Color) {
    mBaseHeadColor = Color;
}

inline void cPolyline2D::setBaseHeadSize(f32 Size) {
    mBaseHeadSize = Size;
}

inline void cPolyline2D::setBasePlaceColor(const MtColor& Color) {
    mBasePlaceColor = Color;
}

inline void cPolyline2D::setBasePlaceSize(f32 Size) {
    mBasePlaceSize = Size;
}

inline void cPolyline2D::setCurHeadColor(const MtColor& Color) {
    mColor[mCurDataIndex][0] = Color;
}

inline void cPolyline2D::setCurHeadSize(f32 Size) {
    mHeadSize[mCurDataIndex] = Size;
}

inline void cPolyline2D::setCurPlaceColor(const MtColor& Color) {
    mColor[mCurDataIndex][1] = Color;
}

inline void cPolyline2D::setCurPlaceSize(f32 Size) {
    mPlaceSize[mCurDataIndex] = Size;
}

inline void cPolyline2D::updateHeadColor() {
    mColor[mCurDataIndex][0] = mBaseHeadColor;
}

inline void cPolyline2D::updatePlaceColor() {
    mColor[mCurDataIndex][1] = mBasePlaceColor;
}

inline f32 cSprite2D::getAngleAdd() {
    return mAngleAdd;
}

inline const MtColor& cSprite2D::getBaseColor() const {
    return mBaseColor;
}

inline u32 cSprite2D::getBaseColorKeyframeRate() const {
    return mBaseColorKeyframeRate;
}

inline const MtFloat2& cSprite2D::getBaseScaleXYAdd() const {
    return mBaseScaleXYAdd;
}

inline const MtColor& cSprite2D::getCurColor() const {
    return mColor[mCurDataIndex];
}

inline MtColor* cSprite2D::getCurColorPtr() {
    return &mColor[mCurDataIndex];
}

inline void cSprite2D::initAngle(f32 Angle) {
    mAngle[0] = mAngle[1] = Angle;
}

inline void cSprite2D::initAngleAdd(f32 AngleAdd) {
    mAngleAdd = AngleAdd;
}

inline void cSprite2D::initColor(const MtColor& Color) {
    mColor[0] = mColor[1] = Color;
}

inline void cSprite2D::initScaleXY() {
    mScaleX[0] = mScaleX[1] = mBaseScaleXY.x * mBaseScale;
    mScaleY[0] = mScaleY[1] = mBaseScaleXY.y * mBaseScale;
}

inline void cSprite2D::setBaseColor(const MtColor& Color) {
    mBaseColor = Color;
}

inline void cSprite2D::setBaseColorKeyframeRate(u32 KeyframeRate) {
    mBaseColorKeyframeRate = KeyframeRate;
}

inline void cSprite2D::setBaseScaleXY(const MtFloat2& ScaleXY) {
    mBaseScaleXY = ScaleXY;
}

inline void cSprite2D::setBaseScaleXYAdd(const MtFloat2& ScaleXYAdd) {
    mBaseScaleXYAdd = ScaleXYAdd;
}

inline void cSprite2D::setCurAngle(f32 Angle) {
    mAngle[mCurDataIndex] = Angle;
}

inline void cSprite2D::setCurColor(const MtColor& Color) {
    mColor[mCurDataIndex] = Color;
}

inline void cSprite2D::updateAngle(f32 AngleAddCoef) {
    mAngle[mCurDataIndex] = mAngle[mOldDataIndex] + mAngleAdd;
    mAngleAdd *= AngleAddCoef;
}

inline bool cSprite2D::updateBaseScaleXY() {
    mBaseScaleXY.x += mBaseScaleXYAdd.x;
    if (mBaseScaleXY.x <= 0.0f) {
        return false;
    }
    mBaseScaleXY.y += mBaseScaleXYAdd.y;
    if (mBaseScaleXY.y <= 0.0f) {
        return false;
    }
    return true;
}

inline void cSprite2D::updateColor() {
    mColor[mCurDataIndex] = mBaseColor;
}

inline void cSprite2D::updateKeyframeBaseScaleXY(const MtFloat2& BaseScaleXY) {
    mBaseScaleXY = BaseScaleXY;
    if (mBaseScaleXY.x < 0.0f) {
        mBaseScaleXY.x = 0.0f;
    }
    if (mBaseScaleXY.y < 0.0f) {
        mBaseScaleXY.y = 0.0f;
    }
}

inline void cSprite2D::updateScaleXY() {
    mScaleX[mCurDataIndex] = mBaseScaleXY.x * mBaseScale;
    mScaleY[mCurDataIndex] = mBaseScaleXY.y * mBaseScale;
}

inline const MtColor& cTexline2D::getBaseHeadColor() const {
    return mBaseHeadColor;
}

inline u32 cTexline2D::getBaseHeadColorKeyframeRate() const {
    return mBaseHeadColorKeyframeRate;
}

inline const MtColor& cTexline2D::getBasePlaceColor() const {
    return mBasePlaceColor;
}

inline u32 cTexline2D::getBasePlaceColorKeyframeRate() const {
    return mBasePlaceColorKeyframeRate;
}

inline MtColor* cTexline2D::getCurColorPtr() {
    return mColor[mCurDataIndex];
}

inline const MtColor& cTexline2D::getCurHeadColor() const {
    return mColor[mCurDataIndex][0];
}

inline const MtColor& cTexline2D::getCurPlaceColor() const {
    return mColor[mCurDataIndex][1];
}

inline void cTexline2D::initHeadColor(const MtColor& Color) {
    mColor[0][0] = mColor[1][0] = Color;
}

inline void cTexline2D::initPlaceColor(const MtColor& Color) {
    mColor[0][1] = mColor[1][1] = Color;
}

inline void cTexline2D::initTexline(rEffect2D::E2D_PARTICLE_TEXLINE* pTexlineParam) {
    mLineType = pTexlineParam->LineType;
    mLineOfsNum = pTexlineParam->LineOfsNum;
    mColorPlaceNo = pTexlineParam->ColorPlaceNo;
    mColorPlaceType = pTexlineParam->ColorPlaceType;
}

inline bool cTexline2D::isColorPlace() const {
    return mColorPlaceType != 0;
}

inline void cTexline2D::setBaseHeadColor(const MtColor& Color) {
    mBaseHeadColor = Color;
}

inline void cTexline2D::setBaseHeadColorKeyframeRate(u32 KeyframeRate) {
    mBaseHeadColorKeyframeRate = KeyframeRate;
}

inline void cTexline2D::setBasePlaceColor(const MtColor& Color) {
    mBasePlaceColor = Color;
}

inline void cTexline2D::setBasePlaceColorKeyframeRate(u32 KeyframeRate) {
    mBasePlaceColorKeyframeRate = KeyframeRate;
}

inline void cTexline2D::setCurHeadColor(const MtColor& Color) {
    mColor[mCurDataIndex][0] = Color;
}

inline void cTexline2D::setCurPlaceColor(const MtColor& Color) {
    mColor[mCurDataIndex][1] = Color;
}

inline void cTexline2D::updateHeadColor() {
    mColor[mCurDataIndex][0] = mBaseHeadColor;
}

inline void cTexline2D::updatePlaceColor() {
    mColor[mCurDataIndex][1] = mBasePlaceColor;
}
