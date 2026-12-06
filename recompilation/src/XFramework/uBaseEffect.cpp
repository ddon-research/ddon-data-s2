// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uBaseEffect.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cResource.h"
#include "cUnit.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sCamera.h"
#include "sEffect.h"
#include "sMain.h"
#include "uCamera.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uBaseEffect::getDTI() const {
    return uBaseEffect::DTI;
}

uBaseEffect::uBaseEffect() {
    DDON_STUB("uBaseEffect::uBaseEffect")
    /* stub */
}

uBaseEffect::~uBaseEffect() {
    if (mpEffectList == nullptr) {
        return;
    }
    mpEffectList->release();
    mpEffectList = nullptr;
}

MtUI* uBaseEffect::createUI(MtProperty& prop) {
    return this->uCoord::createUI(prop);
}

u64 uBaseEffect::getSystemUnitGroup() const {
    return 16;
}

MT_CTSTR uBaseEffect::getName() {
    // Approximate from the ELF
    rEffectList* v0_0 = mpEffectList;
    unsigned int i0_1;
    unsigned int v0_3;
    if (v0_0 == nullptr) {
        return this->cUnit::getName();
    } else {
        i0_1 = 0;
        v0_3 = 0;
    }
    for (;;) {
        if (v0_0->mPath[i0_1] == 0) {
            break;
        } else {
            if (v0_0->mPath[i0_1] == 92) {
                v0_3 = i0_1 + 1u;
            }
            i0_1 += 1u;
        }
    }
    return &v0_0->mPath[v0_3];
}

__attribute__((weak)) void uBaseEffect::updateWorldMatrix() {
    DDON_STUB("uBaseEffect::updateWorldMatrix")
    /* stub */
}

__attribute__((weak)) void uBaseEffect::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("uBaseEffect::applyWorldOffset")
    /* stub */
}

void uBaseEffect::setParent(uCoord* pParent, s32 ParentNo) {
    setEffectParent(pParent);
    mParentNo = ParentNo;
}

void uBaseEffect::setEffectParent(uCoord* pParent) {
    mpParent = pParent;
    mParentDisableFlag = 0;
}

bool uBaseEffect::getSleepMode() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 2) >> 1);
}

void uBaseEffect::setSleepMode(bool Mode) {
    mStatus = !Mode ? (mStatus & 0xFFFFFFFDu) : (mStatus | 2u);
}

bool uBaseEffect::getSchedulerMode() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 4) >> 2);
}

static auto ddon_emit_0x01b659f0 __attribute__((used)) = &uBaseEffect::setSchedulerMode;

bool uBaseEffect::getEventMode() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 8) >> 3);
}

static auto ddon_emit_0x01b65a20 __attribute__((used)) = &uBaseEffect::setEventMode;

bool uBaseEffect::getTimerControlMode() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 64) >> 6);
}

static auto ddon_emit_0x01b65a40 __attribute__((used)) = &uBaseEffect::setTimerControlMode;

bool uBaseEffect::getTextureOmitMode() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>(*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) >> 7);
}

static auto ddon_emit_0x01b65ae0 __attribute__((used)) = &uBaseEffect::setTextureOmitMode;

bool uBaseEffect::getVBInvalidMode() const {
    // Approximate from the ELF
    return static_cast<bool>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 273)) & 1);
}

static auto ddon_emit_0x01b65b10 __attribute__((used)) = &uBaseEffect::setVBInvalidMode;

bool uBaseEffect::getNoFogMode() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 273)) & 2) >> 1);
}

static auto ddon_emit_0x01b65b40 __attribute__((used)) = &uBaseEffect::setNoFogMode;

bool uBaseEffect::getRestartFlag() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 16) >> 4);
}

void uBaseEffect::setRestartFlag(bool Flag) {
    mStatus = !Flag ? (mStatus & 0xFFFFFFEFu) : (mStatus | 16u);
}

static auto ddon_emit_0x01b65990 __attribute__((used)) = &uBaseEffect::getDeltaTimeCoef;

static auto ddon_emit_0x01b65980 __attribute__((used)) = &uBaseEffect::setDeltaTimeCoef;

static auto ddon_emit_0x01b65cb0 __attribute__((used)) = &uBaseEffect::getTimer;

static auto ddon_emit_0x01b65cc0 __attribute__((used)) = &uBaseEffect::setTimer;

static auto ddon_emit_0x01b65d50 __attribute__((used)) = &uBaseEffect::getLoopFrame;

void uBaseEffect::setLoopFrame(u32 LoopFrame) {
    // Approximate from the ELF
    if (LoopFrame == 0) {
        return;
    }
    if (LoopFrame <= 600u) {
        mLoopFrame = LoopFrame;
    }
}

static auto ddon_emit_0x01b65f10 __attribute__((used)) = &uBaseEffect::getKillNo;

static auto ddon_emit_0x01b65f20 __attribute__((used)) = &uBaseEffect::setKillNo;

static auto ddon_emit_0x01b65f30 __attribute__((used)) = &uBaseEffect::getExclusionTrait;

static auto ddon_emit_0x01b65f40 __attribute__((used)) = &uBaseEffect::setExclusionTrait;

static auto ddon_emit_0x01b65ff0 __attribute__((used)) = &uBaseEffect::getCullingGroup;

static auto ddon_emit_0x01b66000 __attribute__((used)) = &uBaseEffect::setCullingGroup;

static auto ddon_emit_0x01b65c20 __attribute__((used)) = &uBaseEffect::getAxisType;

void uBaseEffect::setAxisType(u32 AxisType) {
    mAxisType = AxisType;
    if ((AxisType & 15u) != 6) {
        setDir(mDir);
    }
}

static auto ddon_emit_0x01b65c30 __attribute__((used)) = &uBaseEffect::getRelationType;

static auto ddon_emit_0x01b65c40 __attribute__((used)) = &uBaseEffect::setRelationType;

static auto ddon_emit_0x01b65c70 __attribute__((used)) = &uBaseEffect::getEndType;

static auto ddon_emit_0x01b65c80 __attribute__((used)) = &uBaseEffect::setEndType;

static auto ddon_emit_0x01b661b0 __attribute__((used)) = &uBaseEffect::getEffectList;

__attribute__((weak)) void uBaseEffect::setEffectList(rEffectList* pEffectList) {
    DDON_STUB("uBaseEffect::setEffectList")
    /* stub */
}

static auto ddon_emit_0x01b65e50 __attribute__((used)) = &uBaseEffect::getOfs;

void uBaseEffect::setOfs(const MtVector3& Ofs) {
    mOfs.x = Ofs.x;
    mOfs.y = Ofs.y;
    mOfs.z = Ofs.z;
    mOfs.pad_ = 0.0f;
}

static auto ddon_emit_0x01b65ed0 __attribute__((used)) = &uBaseEffect::getDir;

__attribute__((weak)) void uBaseEffect::setDir(const MtVector3& Dir) {
    DDON_STUB("uBaseEffect::setDir")
    /* stub */
}

__attribute__((weak)) void uBaseEffect::setQuatParentOfs(const MtQuaternion& Quat, uCoord* pParent, s32 ParentNo, const MtVector3& Ofs, u32 Order) {
    DDON_STUB("uBaseEffect::setQuatParentOfs")
    /* stub */
}

__attribute__((weak)) void uBaseEffect::setQuatPos(const MtQuaternion& Quat, const MtVector3& Pos, u32 Order) {
    DDON_STUB("uBaseEffect::setQuatPos")
    /* stub */
}

__attribute__((weak)) void uBaseEffect::setWmatOfs(const MtMatrix& Wmat, const MtVector3& Ofs, u32 Order) {
    DDON_STUB("uBaseEffect::setWmatOfs")
    /* stub */
}

__attribute__((weak)) void uBaseEffect::setDirParentOfs(const MtVector3& Dir, uCoord* pParent, s32 ParentNo, const MtVector3& Ofs, u32 Order, u32 AxisType) {
    DDON_STUB("uBaseEffect::setDirParentOfs")
    /* stub */
}

__attribute__((weak)) void uBaseEffect::setDirPos(const MtVector3& Dir, const MtVector3& Pos, u32 Order, u32 AxisType) {
    DDON_STUB("uBaseEffect::setDirPos")
    /* stub */
}

static auto ddon_emit_0x01b65f50 __attribute__((used)) = &uBaseEffect::getParticleVolume;

void uBaseEffect::setParticleVolume(u32 Volume) {
    if (Volume == 3) {
        mParticleVolume = 3;
    } else {
        mParticleVolume = ((sEffect::mpInstance)->mParticleVolume < Volume) ? (sEffect::mpInstance)->mParticleVolume : Volume;
    }
}

static auto ddon_emit_0x01b65f60 __attribute__((used)) = &uBaseEffect::getFilterVolume;

static auto ddon_emit_0x01b65f70 __attribute__((used)) = &uBaseEffect::setFilterVolume;

__attribute__((weak)) u32 uBaseEffect::getLifeFrameVolume() const {
    DDON_STUB("uBaseEffect::getLifeFrameVolume")
    return {};
}

static auto ddon_emit_0x01b65fb0 __attribute__((used)) = &uBaseEffect::setLifeFrameVolume;

static auto ddon_emit_0x01b66070 __attribute__((used)) = &uBaseEffect::getBoundaryType;

static auto ddon_emit_0x01b66080 __attribute__((used)) = &uBaseEffect::setBoundaryType;

__attribute__((weak)) void uBaseEffect::setDummyU32(u32) {
}

__attribute__((weak)) void uBaseEffect::doFinish() {
}

void uBaseEffect::doRestart() {
    restart();
}

void uBaseEffect::doClear() {
    // Approximate from the ELF
    if (mpEffectList != nullptr) {
        mpEffectList->release();
        mpEffectList = nullptr;
    }
    mTimer = 0;
    mParentDisableFlag = 0;
    mBoundaryFlag = 0;
    mLoopNum = 0;
}

__attribute__((weak)) void uBaseEffect::doKeepHoldOff() {
}

static auto ddon_emit_0x01b660c0 __attribute__((used)) = &uBaseEffect::getTransparency;

__attribute__((weak)) void uBaseEffect::setTransparency(f32 Rate) {
    for (u32 t1 = 0; t1 < 8u; t1++) {
        mTransparencyParam.mTransparency[t1] = Rate;
    }
}

__attribute__((weak)) u32 uBaseEffect::getPrimAttribute(rEffectList::EFL_PARTICLE_COMMON* pParticleParam) const {
    DDON_STUB("uBaseEffect::getPrimAttribute")
    return {};
}

__attribute__((weak)) nPrim::Material uBaseEffect::getPrimMaterial(u32 BlendState, u32 AnimFlag, u32 PrimAttribute) {
    DDON_STUB("uBaseEffect::getPrimMaterial")
    __builtin_unreachable();
}

__attribute__((weak)) nPrim::Material uBaseEffect::addPrimMaterialAttribute(const nPrim::Material& BaseMaterial, u32 AnimFlag) {
    DDON_STUB("uBaseEffect::addPrimMaterialAttribute")
    __builtin_unreachable();
}

__attribute__((weak)) void uBaseEffect::calcPolygonVertexPos(MtVector3* pPos, u32 PolygonFixType, u32 RotAxisType, const MtPoint& PatCenter, const f32* pDistortRate, const MtMatrix& Wmat, f32 Width, f32 Height, rEffectAnim::SEQ_PAT* pSeqPat, u32 AnimFlag) {
    DDON_STUB("uBaseEffect::calcPolygonVertexPos")
    /* stub */
}

void uBaseEffect::restart() {
    // Approximate from the ELF
    mStatus = (mStatus & 0xE0FFFFCCu) | 1u;
    mTimeInterpolationRate = 1.0f;
    mIntTimeInterpolationRate = 256;
    mTimer = 0;
    mParentDisableFlag = 0;
    mLoopNum = 0;
}

bool uBaseEffect::finish() {
    // Approximate from the ELF
    u32 t0 = mStatus;
    mStatus = t0 & 0xFFFFFFDFu;
    if ((mStatus & 4u) != 0) {
        setSleepMode(true);
        return false;
    } else {
        kill();
        return true;
    }
}

void uBaseEffect::updateDeltaTimeRate() {
    f32 t0 = mBaseFps;
    f32 t1 = mDeltaTimeCoef;
    f32 t2 = mDeltaTime;
    mDeltaTimeRate = (t1 * t2) * (t0 / (sEffect::mpInstance)->sEffect::getFps());
}

bool uBaseEffect::checkRelation() {
    return true;
}

bool uBaseEffect::checkEnd() {
    if ((mEndType & 15u) != 2) {
        if ((mEndType & 15u) != 1) {
            if ((mEndType & 15u) == 0) {
                doFinish();
            }
            return false;
        } else {
            return true;
        }
    } else {
        doKeepHoldOff();
        return false;
    }
}

__attribute__((weak)) u32 uBaseEffect::updateBoundaryControl() {
    DDON_STUB("uBaseEffect::updateBoundaryControl")
    return {};
}

__attribute__((weak)) bool uBaseEffect::isCulling(cDraw* pDraw) const {
    DDON_STUB("uBaseEffect::isCulling")
    return {};
}

__attribute__((weak)) u32 uBaseEffect::calcAnimFlag(u32 AnimFlag, u32* pRandCtr) {
    DDON_STUB("uBaseEffect::calcAnimFlag")
    return {};
}

__attribute__((weak)) MtColor uBaseEffect::calcSrcColor(MtColor* pResColor, u32 ColorFlag, u32* pRandCtr) {
    DDON_STUB("uBaseEffect::calcSrcColor")
    __builtin_unreachable();
}

__attribute__((weak)) bool uBaseEffect::isBoundaryCulling(u32 ViewportNo) const {
    DDON_STUB("uBaseEffect::isBoundaryCulling")
    return {};
}

inline uBaseEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBaseEffect::MyDTI uBaseEffect::DTI("uBaseEffect", &::uCoord::DTI, 464ul, 0u, 1u);

MtObject* uBaseEffect::MyDTI::newInstance() const {
    return nullptr;
}

