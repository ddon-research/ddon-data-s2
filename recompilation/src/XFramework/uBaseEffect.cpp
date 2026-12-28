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

inline uBaseEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBaseEffect::MyDTI uBaseEffect::DTI("uBaseEffect", &::uCoord::DTI, 464ul, 0u, 1u);

static auto ddon_emit_0x01b65980 __attribute__((used)) = &uBaseEffect::setDeltaTimeCoef;

static auto ddon_emit_0x01b65990 __attribute__((used)) = &uBaseEffect::getDeltaTimeCoef;

bool uBaseEffect::getTimerControlMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 64) >> 6);
}

bool uBaseEffect::getSchedulerMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 4) >> 2);
}

static auto ddon_emit_0x01b659f0 __attribute__((used)) = &uBaseEffect::setSchedulerMode;

bool uBaseEffect::getEventMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 8) >> 3);
}

static auto ddon_emit_0x01b65a20 __attribute__((used)) = &uBaseEffect::setEventMode;

static auto ddon_emit_0x01b65a40 __attribute__((used)) = &uBaseEffect::setTimerControlMode;

bool uBaseEffect::getTextureOmitMode() const {
    return static_cast<bool>(static_cast<unsigned long>(*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) >> 7);
}

static auto ddon_emit_0x01b65ae0 __attribute__((used)) = &uBaseEffect::setTextureOmitMode;

bool uBaseEffect::getVBInvalidMode() const {
    return static_cast<bool>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 273)) & 1);
}

static auto ddon_emit_0x01b65b10 __attribute__((used)) = &uBaseEffect::setVBInvalidMode;

bool uBaseEffect::getNoFogMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 273)) & 2) >> 1);
}

static auto ddon_emit_0x01b65b40 __attribute__((used)) = &uBaseEffect::setNoFogMode;

static auto ddon_emit_0x01b65c20 __attribute__((used)) = &uBaseEffect::getAxisType;

static auto ddon_emit_0x01b65c30 __attribute__((used)) = &uBaseEffect::getRelationType;

static auto ddon_emit_0x01b65c40 __attribute__((used)) = &uBaseEffect::setRelationType;

static auto ddon_emit_0x01b65c70 __attribute__((used)) = &uBaseEffect::getEndType;

static auto ddon_emit_0x01b65c80 __attribute__((used)) = &uBaseEffect::setEndType;

static auto ddon_emit_0x01b65cb0 __attribute__((used)) = &uBaseEffect::getTimer;

static auto ddon_emit_0x01b65cc0 __attribute__((used)) = &uBaseEffect::setTimer;

static auto ddon_emit_0x01b65d50 __attribute__((used)) = &uBaseEffect::getLoopFrame;

static auto ddon_emit_0x01b65e50 __attribute__((used)) = &uBaseEffect::getOfs;

static auto ddon_emit_0x01b65ed0 __attribute__((used)) = &uBaseEffect::getDir;

static auto ddon_emit_0x01b65f10 __attribute__((used)) = &uBaseEffect::getKillNo;

static auto ddon_emit_0x01b65f20 __attribute__((used)) = &uBaseEffect::setKillNo;

static auto ddon_emit_0x01b65f30 __attribute__((used)) = &uBaseEffect::getExclusionTrait;

static auto ddon_emit_0x01b65f40 __attribute__((used)) = &uBaseEffect::setExclusionTrait;

static auto ddon_emit_0x01b65f50 __attribute__((used)) = &uBaseEffect::getParticleVolume;

static auto ddon_emit_0x01b65f60 __attribute__((used)) = &uBaseEffect::getFilterVolume;

static auto ddon_emit_0x01b65f70 __attribute__((used)) = &uBaseEffect::setFilterVolume;

static auto ddon_emit_0x01b65fa0 __attribute__((used)) = &uBaseEffect::getLifeFrameVolume;

static auto ddon_emit_0x01b65fb0 __attribute__((used)) = &uBaseEffect::setLifeFrameVolume;

static auto ddon_emit_0x01b65ff0 __attribute__((used)) = &uBaseEffect::getCullingGroup;

static auto ddon_emit_0x01b66000 __attribute__((used)) = &uBaseEffect::setCullingGroup;

static auto ddon_emit_0x01b66070 __attribute__((used)) = &uBaseEffect::getBoundaryType;

static auto ddon_emit_0x01b66080 __attribute__((used)) = &uBaseEffect::setBoundaryType;

static auto ddon_emit_0x01b660c0 __attribute__((used)) = &uBaseEffect::getTransparency;

void uBaseEffect::setTransparency(f32 Rate) {
    for (u32 t1 = 0; t1 < 8u; t1++) {
        mTransparencyParam.mTransparency[t1] = Rate;
    }
}

void uBaseEffect::setDummyU32(u32) {
}

static auto ddon_emit_0x01b661b0 __attribute__((used)) = &uBaseEffect::getEffectList;

bool uBaseEffect::getSleepMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 2) >> 1);
}

void uBaseEffect::setSleepMode(bool Mode) {
    mStatus = !Mode ? (mStatus & 0xFFFFFFFDu) : (mStatus | 2u);
}

bool uBaseEffect::getRestartFlag() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 16) >> 4);
}

void uBaseEffect::setRestartFlag(bool Flag) {
    mStatus = !Flag ? (mStatus & 0xFFFFFFEFu) : (mStatus | 16u);
}

MtObject* uBaseEffect::MyDTI::newInstance() const {
    return nullptr;
}

uBaseEffect::uBaseEffect() {
    constructBaseEffect();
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

void uBaseEffect::updateWorldMatrix() {
    if (mpParent != nullptr) {
        if (mpParent->getBeFlag() == cUnit::BEFLAG_PRE_MOVE || mpParent->getBeFlag() == cUnit::BEFLAG_MOVE) {
            MtMatrix lmat;
            lmat.setRotateQuaternion(mQuat);
            lmat.m[3] = MtVector4(mOfs, 1.0f);
            if (mRelationType == 3) {
                mWmatBase.m[0] = lmat.m[0];
                mWmatBase.m[1] = lmat.m[1];
                mWmatBase.m[2] = lmat.m[2];
                mWmatBase.m[3] = MtVector4(mPos, 1.0f);
            } else {
                if (mParentNo < 0) {
                    mWmatBase = lmat * mpParent->mWmat;
                } else {
                    mWmatBase = lmat * mpParent->getWorldMatrix(mParentNo);
                }
                mPos = MtVector3(mWmatBase.m[3]);
                if (mRelationType == 2) {
                    mWmatBase.m[0] = lmat.m[0];
                    mWmatBase.m[1] = lmat.m[1];
                    mWmatBase.m[2] = lmat.m[2];
                }
            }
            if (!checkRelation()) {
                if (checkEnd()) {
                    mStatus |= STATUS_FINISH;
                }
            }
        } else {
            setEffectParent(nullptr);
            mQuat.setRotationMatrix(mWmatBase);
            mPos = MtVector3(mWmatBase.m[3]);
            if (checkEnd()) {
                mStatus |= STATUS_FINISH;
            }
            mParentDisableFlag = 1;
        }
    } else {
        mWmatBase.setRotateQuaternion(mQuat);
        mWmatBase.m[3] = MtVector4(mPos, 1.0f);
    }
    mWmat.m[0] = mWmatBase.m[0] * mScale.x;
    mWmat.m[1] = mWmatBase.m[1] * mScale.y;
    mWmat.m[2] = mWmatBase.m[2] * mScale.z;
    mWmat.m[3] = mWmatBase.m[3];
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

void uBaseEffect::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mWmat.m[3] += MtVector4(offset, 0.0f);
    mWmatBase.m[3] += MtVector4(offset, 0.0f);
    mPos += offset;
}

void uBaseEffect::setParent(uCoord* pParent, s32 ParentNo) {
    setEffectParent(pParent);
    mParentNo = ParentNo;
}

void uBaseEffect::setEffectList(rEffectList* pEffectList) {
    if (mpEffectList != nullptr) {
        mpEffectList->release();
        mpEffectList = nullptr;
    }
    mpEffectList = pEffectList;
    applyUnitParam();
    if (mpEffectList != nullptr) {
        pEffectList->addRef();
        mBaseFps = mpEffectList->getBaseFps();
    } else {
        mStatus |= STATUS_IMPROPER_RESOURCE;
        mBaseFps = sMain::getInstance()->getFps();
        return;
    }
    mDrawMode = 0;
}

void uBaseEffect::setAxisType(u32 AxisType) {
    mAxisType = AxisType;
    if ((AxisType & 15u) != 6) {
        setDir(mDir);
    }
}

void uBaseEffect::setDir(const MtVector3& Dir) {
    mDir = Dir;
    if (mDir == MtVector3::Zero) {
        return;
    }
    MtVector3 localDir;
    if (mpParent != nullptr && (mpParent->getBeFlag() == cUnit::BEFLAG_PRE_MOVE || mpParent->getBeFlag() == cUnit::BEFLAG_MOVE) && mRelationType < 2) {
        MtMatrix wmat;
        if (mParentNo < 0) {
            wmat = mpParent->mWmat;
        } else {
            wmat = mpParent->getWorldMatrix(mParentNo);
        }
        localDir = mDir.transformNormal(wmat.inverse()).normalize();
    } else {
        localDir = mDir;
    }
    mQuat.setRotationArc(
        mAxisType == 0 ? MtVector3::AxisX :
        mAxisType == 1 ? MtVector3(-1.0f, 0.0f, 0.0f) :
        mAxisType == 2 ? MtVector3::AxisY :
        mAxisType == 3 ? MtVector3(0.0f, -1.0f, 0.0f) :
        (mAxisType == 4 || mAxisType == 6) ? MtVector3::AxisZ :
        mAxisType == 5 ? MtVector3(0.0f, 0.0f, -1.0f) :
        MtVector3::Zero,
        localDir);
}

void uBaseEffect::setQuatParentOfs(const MtQuaternion& Quat, uCoord* pParent, s32 ParentNo, const MtVector3& Ofs, u32 Order) {
    mQuat = Quat;
    setEffectParent(pParent);
    mParentNo = ParentNo;
    mOfs = Ofs;
    if (mpParent != nullptr && (mpParent->getBeFlag() == cUnit::BEFLAG_PRE_MOVE || mpParent->getBeFlag() == cUnit::BEFLAG_MOVE)) {
        MtMatrix lmat;
        lmat.setRotateQuaternion(mQuat);
        lmat.m[3] = MtVector4(mOfs, 1.0f);
        if (mRelationType == 3) {
            mWmatBase.m[0] = lmat.m[0];
            mWmatBase.m[1] = lmat.m[1];
            mWmatBase.m[2] = lmat.m[2];
            mWmatBase.m[3] = MtVector4(mPos, 1.0f);
        } else {
            if (mParentNo < 0) {
                mWmatBase = lmat * mpParent->mWmat;
            } else {
                mWmatBase = lmat * mpParent->getWorldMatrix(mParentNo);
            }
            mPos = MtVector3(mWmatBase.m[3]);
            if (mRelationType == 2) {
                mWmatBase.m[0] = lmat.m[0];
                mWmatBase.m[1] = lmat.m[1];
                mWmatBase.m[2] = lmat.m[2];
            }
        }
    } else {
        mPos = Ofs;
        mWmatBase.setRotateQuaternion(mQuat);
        mWmatBase.m[3] = MtVector4(mPos, 1.0f);
    }
    mWmat.m[0] = mWmatBase.m[0] * mScale.x;
    mWmat.m[1] = mWmatBase.m[1] * mScale.y;
    mWmat.m[2] = mWmatBase.m[2] * mScale.z;
    mWmat.m[3] = mWmatBase.m[3];
    mOrder = Order;
}

void uBaseEffect::setQuatPos(const MtQuaternion& Quat, const MtVector3& Pos, u32 Order) {
    setQuat(Quat);
    setEffectParent(nullptr);
    mParentNo = -1;
    mOfs = MtVector3::Zero;
    setPos(Pos);
    mWmatBase.setRotateQuaternion(mQuat);
    mWmatBase.m[3] = MtVector4(mPos, 1.0f);
    mWmat.m[0] = mWmatBase.m[0] * mScale.x;
    mWmat.m[1] = mWmatBase.m[1] * mScale.y;
    mWmat.m[2] = mWmatBase.m[2] * mScale.z;
    mWmat.m[3] = mWmatBase.m[3];
    setOrder(Order);
}

void uBaseEffect::setWmatOfs(const MtMatrix& Wmat, const MtVector3& Ofs, u32 Order) {
    mWmat = mWmatBase = Wmat;
    mOfs = Ofs;
    mQuat.setRotationMatrix(mWmat);
    mPos = mOfs.transform(mWmat);
    setOrder(Order);
}

void uBaseEffect::setDirParentOfs(const MtVector3& Dir, uCoord* pParent, s32 ParentNo, const MtVector3& Ofs, u32 Order, u32 AxisType) {
    setQuatParentOfs(MtQuaternion::Identity, pParent, ParentNo, Ofs, Order);
    mAxisType = AxisType;
    setDir(Dir);
}

void uBaseEffect::setDirPos(const MtVector3& Dir, const MtVector3& Pos, u32 Order, u32 AxisType) {
    setQuatPos(MtQuaternion::Identity, Pos, Order);
    mAxisType = AxisType;
    setDir(Dir);
}

void uBaseEffect::setParticleVolume(u32 Volume) {
    if (Volume == 3) {
        mParticleVolume = 3;
    } else {
        mParticleVolume = ((sEffect::mpInstance)->mParticleVolume < Volume) ? (sEffect::mpInstance)->mParticleVolume : Volume;
    }
}

void uBaseEffect::doFinish() {
}

void uBaseEffect::doRestart() {
    restart();
}

void uBaseEffect::doClear() {
    if (mpEffectList != nullptr) {
        mpEffectList->release();
        mpEffectList = nullptr;
    }
    mTimer = 0;
    mParentDisableFlag = 0;
    mBoundaryFlag = 0;
    mLoopNum = 0;
}

void uBaseEffect::doKeepHoldOff() {
}

__attribute__((weak)) u32 uBaseEffect::getPrimAttribute(rEffectList::EFL_PARTICLE_COMMON* pParticleParam) const {
    DDON_STUB("uBaseEffect::getPrimAttribute")
    return {};
}

__attribute__((weak)) nPrim::Material uBaseEffect::getPrimMaterial(u32 BlendState, u32 AnimFlag, u32 PrimAttribute) {
    DDON_STUB("uBaseEffect::getPrimMaterial")
    __builtin_unreachable();
}

nPrim::Material uBaseEffect::addPrimMaterialAttribute(const nPrim::Material& BaseMaterial, u32 AnimFlag) {
    nPrim::Material material = BaseMaterial;
    if (AnimFlag & 0x200) {
        material.transform |= nPrim::Material::XFORM_VFLIP;
    }
    if (AnimFlag & 0x100) {
        material.transform |= nPrim::Material::XFORM_HFLIP;
    }
    if (AnimFlag & 0x1000) {
        material.transform |= nPrim::Material::XFORM_LROTATE90;
    }
    return material;
}

void uBaseEffect::calcPolygonVertexPos(MtVector3* pPos, u32 PolygonFixType, u32 RotAxisType, const MtPoint& PatCenter, const f32* pDistortRate, const MtMatrix& Wmat, f32 Width, f32 Height, rEffectAnim::SEQ_PAT* pSeqPat, u32 AnimFlag) {
    f32 w0 = 0.0f, w1 = 0.0f, h0 = 0.0f, h1 = 0.0f;
    switch (PolygonFixType) {
    case 0:
        w0 = -Width;
        w1 = Width;
        h0 = Height;
        h1 = -Height;
        break;
    case 1:
        w0 = 0.0f;
        w1 = Width * 2.0f;
        h0 = 0.0f;
        h1 = Height * -2.0f;
        break;
    case 2:
        w0 = Width * -2.0f;
        w1 = 0.0f;
        h0 = 0.0f;
        h1 = Height * -2.0f;
        break;
    case 3:
        w0 = 0.0f;
        w1 = Width * 2.0f;
        h0 = Height * 2.0f;
        h1 = 0.0f;
        break;
    case 4:
        w0 = Width * -2.0f;
        w1 = 0.0f;
        h0 = Height * 2.0f;
        h1 = 0.0f;
        break;
    case 5:
        w0 = -Width;
        w1 = Width;
        h0 = 0.0f;
        h1 = Height * -2.0f;
        break;
    case 6:
        w0 = -Width;
        w1 = Width;
        h0 = Height * 2.0f;
        h1 = 0.0f;
        break;
    case 7:
        w0 = 0.0f;
        w1 = Width * 2.0f;
        h0 = Height;
        h1 = -Height;
        break;
    case 8:
        w0 = Width * -2.0f;
        w1 = 0.0f;
        h0 = Height;
        h1 = -Height;
        break;
    case 9: {
        f32 wCoef = 1.0f, hCoef = 1.0f;
        if (pSeqPat) {
            wCoef = PatCenter.x / static_cast<f32>(pSeqPat->W) * 2.0f;
            hCoef = PatCenter.y / static_cast<f32>(pSeqPat->H) * 2.0f;
        }
        if (AnimFlag & rEffectAnim::ANIM_FLAG_HFLIP) {
            wCoef = 2.0f - wCoef;
        }
        if (AnimFlag & rEffectAnim::ANIM_FLAG_VFLIP) {
            hCoef = 2.0f - hCoef;
        }
        if (AnimFlag & rEffectAnim::ANIM_FLAG_ROT) {
            f32 ctemp = 2.0f - wCoef;
            wCoef = hCoef;
            hCoef = ctemp;
        }
        w0 = -(wCoef * Width);
        w1 = (2.0f - wCoef) * Width;
        h0 = hCoef * Height;
        h1 = (hCoef - 2.0f) * Height;
        break;
    }
    }
    MtVector3 vec[4];
    switch (RotAxisType) {
    case 0:
        vec[0] = MtVector3(0.0f, w0, h0);
        vec[1] = MtVector3(0.0f, w1, h0);
        vec[2] = MtVector3(0.0f, w0, h1);
        vec[3] = MtVector3(0.0f, w1, h1);
        break;
    case 1:
        vec[0] = MtVector3(0.0f, -w0, h0);
        vec[1] = MtVector3(0.0f, -w1, h0);
        vec[2] = MtVector3(0.0f, -w0, h1);
        vec[3] = MtVector3(0.0f, -w1, h1);
        break;
    case 2:
        vec[0] = MtVector3(-w0, 0.0f, h0);
        vec[1] = MtVector3(-w1, 0.0f, h0);
        vec[2] = MtVector3(-w0, 0.0f, h1);
        vec[3] = MtVector3(-w1, 0.0f, h1);
        break;
    case 3:
        vec[0] = MtVector3(w0, 0.0f, h0);
        vec[1] = MtVector3(w1, 0.0f, h0);
        vec[2] = MtVector3(w0, 0.0f, h1);
        vec[3] = MtVector3(w1, 0.0f, h1);
        break;
    case 4:
    case 6:
        vec[0] = MtVector3(w0, h0, 0.0f);
        vec[1] = MtVector3(w1, h0, 0.0f);
        vec[2] = MtVector3(w0, h1, 0.0f);
        vec[3] = MtVector3(w1, h1, 0.0f);
        break;
    case 5:
        vec[0] = MtVector3(-w0, h0, 0.0f);
        vec[1] = MtVector3(-w1, h0, 0.0f);
        vec[2] = MtVector3(-w0, h1, 0.0f);
        vec[3] = MtVector3(-w1, h1, 0.0f);
        break;
    default:
        vec[0] = vec[1] = vec[2] = vec[3] = MtVector3::Zero;
        break;
    }
    u32 index[4];
    if (AnimFlag & rEffectAnim::ANIM_FLAG_ROT) {
        index[0] = 1;
        index[1] = 3;
        index[2] = 0;
        index[3] = 2;
    } else {
        index[0] = 0;
        index[1] = 1;
        index[2] = 2;
        index[3] = 3;
    }
    for (u32 ctr = 0; ctr < 4; ++ctr) {
        vec[ctr] *= pDistortRate[ctr];
        pPos[index[ctr]] = vec[ctr].transform(Wmat);
    }
}

void uBaseEffect::restart() {
    mStatus = (mStatus & 0xE0FFFFCCu) | 1u;
    mTimeInterpolationRate = 1.0f;
    mIntTimeInterpolationRate = 256;
    mTimer = 0;
    mParentDisableFlag = 0;
    mLoopNum = 0;
}

bool uBaseEffect::finish() {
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

u32 uBaseEffect::updateBoundaryControl() {
    mBoundaryResult = 4;
    if (isBoundaryEnable()) {
        bool clipFlag = true;
        u32 drawView = getDrawView();
        for (u32 ctr = 0; ctr < 8; ctr++) {
            if (sCamera::getInstance()->getViewport(static_cast<sCamera::VIEWPORT_NO>(ctr))->getCamera() == nullptr) {
                continue;
            }
            if (!(drawView & (1 << ctr))) {
                continue;
            }
            if (!isBoundaryCulling(ctr)) {
                clipFlag = false;
                break;
            }
        }
        switch (mBoundaryType) {
        case 1:
            if (clipFlag) {
                mBoundaryResult = 1;
            }
            break;
        case 2:
            if (clipFlag) {
                mBoundaryResult = 2;
            }
            break;
        case 3:
            if (clipFlag) {
                mBoundaryResult = 3;
            }
            break;
        default:
            mBoundaryResult = 0;
            break;
        }
    }
    return mBoundaryResult;
}

bool uBaseEffect::isBoundaryCulling(u32 ViewportNo) const {
    rEffectList::EFL_UNIT* pUnitParam = mpEffectList->getUnitParam();
    rEffectList::EFL_PARAM_BOUNDARY* pBoundaryParam = pUnitParam->getBoundaryParam();
    if (pBoundaryParam) {
        f32 largestScale;
        if (pUnitParam->UnitOptionFlag & rEffectList::UNIT_OPTION_FLAG_BOUNDARY_LOCAL_SCALE) {
            largestScale = mScale.x > mScale.y ? mScale.x : mScale.y;
            largestScale = mScale.z > largestScale ? mScale.z : largestScale;
        } else {
            MtVector3 scale(
                mWmatBase.m[0].lengthSq(),
                mWmatBase.m[1].lengthSq(),
                mWmatBase.m[2].lengthSq()
            );
            largestScale = scale.x > scale.y ? scale.x : scale.y;
            largestScale = scale.z > largestScale ? scale.z : largestScale;
            largestScale = sqrtf(largestScale);
        }
        u32 boundaryFlag = pUnitParam->BoundaryFlag;
        if (boundaryFlag & rEffectList::BOUNDARY_DIST) {
            uCamera* pCamera = sCamera::getInstance()->getCamera(static_cast<sCamera::VIEWPORT_NO>(ViewportNo));
            if (pCamera != nullptr) {
                if ((mPos - pCamera->getWorldPosFast()).lengthSq() > pBoundaryParam->BoundingDistanceSQ) {
                    return true;
                }
            }
        }
        if (boundaryFlag & rEffectList::BOUNDARY_SPHERE) {
            if (sCamera::getInstance()->isDispSphere(
                    static_cast<sCamera::VIEWPORT_NO>(ViewportNo),
                    MtSphere(mPos, pBoundaryParam->BoundingRadius * largestScale))) {
                return false;
            }
        }
        if (boundaryFlag & rEffectList::BOUNDARY_AABB) {
            MtAABB aabb(pBoundaryParam->BoundingBox.minpos * largestScale,
                        pBoundaryParam->BoundingBox.maxpos * largestScale);
            aabb += mPos;
            if (sCamera::getInstance()->isDispAABB(static_cast<sCamera::VIEWPORT_NO>(ViewportNo), aabb)) {
                return false;
            }
        }
        if (boundaryFlag & (rEffectList::BOUNDARY_SPHERE | rEffectList::BOUNDARY_AABB)) {
            return true;
        }
    }
    return false;
}

bool uBaseEffect::isCulling(cDraw* pDraw) const {
    // workaround
    extern MtVector3 getCameraPos(cDraw*) __asm__("_ZN7nEffect12getCameraPosEP5cDraw");
    if (!mBoundaryFlag || mBoundaryType == 2) {
        return false;
    }
    rEffectList::EFL_UNIT* pUnitParam = mpEffectList->getUnitParam();
    if (pUnitParam == nullptr) {
        return false;
    }
    rEffectList::EFL_PARAM_BOUNDARY* pBoundaryParam = pUnitParam->getBoundaryParam();
    if (pBoundaryParam == nullptr) {
        return false;
    }
    f32 largestScale;
    if (pUnitParam->UnitOptionFlag & 0x20) {
        f32 xy = mScale.x > mScale.y ? mScale.x : mScale.y;
        largestScale = mScale.z > xy ? mScale.z : xy;
    } else {
        MtVector3 scale;
        scale.x = mWmatBase.m[0].lengthSq();
        scale.y = mWmatBase.m[1].lengthSq();
        scale.z = mWmatBase.m[2].lengthSq();
        f32 xy = scale.x > scale.y ? scale.x : scale.y;
        largestScale = __builtin_sqrtf(scale.z > xy ? scale.z : xy);
    }
    u32 boundaryFlag = pUnitParam->BoundaryFlag;
    if (boundaryFlag & 4) {
        if (pBoundaryParam->BoundingDistanceSQ < (mPos - getCameraPos(pDraw)).lengthSq()) {
            return true;
        }
    }
    if (boundaryFlag & 1) {
        if (pDraw->intersectSphere(MtSphere(mPos, largestScale * pBoundaryParam->BoundingRadius)) >= 0) {
            return false;
        }
    }
    if (boundaryFlag & 2) {
        MtAABB aabb(pBoundaryParam->BoundingBox.minpos * largestScale, pBoundaryParam->BoundingBox.maxpos * largestScale);
        aabb += mPos;
        if (pDraw->intersectAABB(aabb) >= 0) {
            return false;
        }
    }
    return (boundaryFlag & 3) != 0;
}

u32 uBaseEffect::calcAnimFlag(u32 AnimFlag, u32* pRandCtr) {
    u32 animFlag = AnimFlag;
    if (animFlag & 0x10) {
        animFlag |= (MtMath::randomT(++(*pRandCtr)) & 1) << 2;
    }
    if (animFlag & 0x800) {
        animFlag |= (MtMath::randomT(++(*pRandCtr)) & 1) << 9;
    }
    if (animFlag & 0x400) {
        animFlag |= (MtMath::randomT(++(*pRandCtr)) & 1) << 8;
    }
    return animFlag;
}

MtColor uBaseEffect::calcSrcColor(MtColor* pResColor, u32 ColorFlag, u32* pRandCtr) {
    if (ColorFlag & 0xf) {
        if (ColorFlag & 0x10) {
            return MtColor::lerp(pResColor[0], pResColor[1], MtFloat4(MtMath::randomTF(++(*pRandCtr)), MtMath::randomTF(++(*pRandCtr)), MtMath::randomTF(++(*pRandCtr)), MtMath::randomTF(++(*pRandCtr))));
        }
        return MtColor::lerp(pResColor[0], pResColor[1], MtMath::randomTF(++(*pRandCtr)));
    }
    if (ColorFlag & 0x20) {
        if (!(MtMath::randomT(++(*pRandCtr)) & 1)) {
            return pResColor[1];
        }
    }
    return pResColor[0];
}

const MtDTI& uBaseEffect::getDTI() const {
    return uBaseEffect::DTI;
}

void uBaseEffect::setEffectParent(uCoord* pParent) {
    mpParent = pParent;
    mParentDisableFlag = 0;
}

inline void uBaseEffect::applyUnitParam() {
    mBoundaryFlag = 0;
    if (mpEffectList != nullptr) {
        rEffectList::EFL_UNIT* pUnitParam = mpEffectList->getUnitParam();
        if (pUnitParam != nullptr) {
            if (pUnitParam->UnitOptionFlag & rEffectList::UNIT_OPTION_FLAG_DRAW_VIEW) {
                setDrawView(pUnitParam->DrawView);
            }
            if (pUnitParam->UnitOptionFlag & rEffectList::UNIT_OPTION_FLAG_BOUNDARY_TYPE) {
                mBoundaryType = pUnitParam->BoundaryType;
            }
            if (pUnitParam->BoundaryFlag != 0) {
                mBoundaryFlag = 1;
            }
        }
    }
}

inline void uBaseEffect::constructBaseEffect() {
    mDrawMode = 0;
    mStatus = STATUS_INIT;
    mpEffectList = nullptr;
    mBaseFps = sMain::getInstance()->getFps();
    mDeltaTimeRate = 1.0f;
    mDeltaTimeCoef = 1.0f;
    mTimeInterpolationRate = 1.0f;
    mIntTimeInterpolationRate = 256;
    mTimer = 0;
    mLoopNum = 0;
    mLoopFrame = 1;
    mKillNo = 0;
    mExclusionTrait = 0;
    mAxisType = 6;
    mRelationType = 0;
    mEndType = 0;
    mCullingGroup = 8;
    mCreateFlag = 0;
    mParentDisableFlag = 0;
    setParticleVolume(2);
    mFilterVolume = 2;
    mLifeFrameVolume = 2;
    mBoundaryType = 0;
    mParentModelFlag = 0;
    mBoundaryFlag = 0;
    mBoundaryResult = 4;
    mpRelationParent = nullptr;
    mWmat = mWmatBase = MtMatrix::Identity;
    mOfs = MtVector3::Zero;
    mDir = MtVector3::Zero;
    mTransparencyParam.setTransparency(1.0f);
}

