// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsTinyIK.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rCnsTinyIK.h"
#include "sCollision.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uCnsTinyIK::usage() {
}

const MtDTI& uCnsTinyIK::getDTI() const {
    return uCnsTinyIK::DTI;
}

uCnsTinyIK::uCnsTinyIK() : mCollisionParam(0x7fffffffu, 0x3fffffffu, nullptr, 0, 10, nullptr, true, 1, 0, true) {
    mAttr = 0;
    for (u32 i = 0; i < 4; i++) {
        mJointNo[i] = 255;
    }
    mIKDir = ADIR_NY;
    mIKUp = ADIR_Z;
    mFitDir = ADIR_Y;
    mFitUp = ADIR_NZ;
    mIKNormalAxis = getNormalAxis(mIKDir, mIKUp);
    mFitNormalAxis = getNormalAxis(mFitDir, mFitUp);
    mBlendMode = BLEND_EFF_POS;
    mJntRotMode = JNTROT_CHILD;
    mEffRotMode = EFFROT_CHILD;
    mFitMode = FITMODE_CHILD;
    mFitBlendMode = FITBLEND_GROUND_DIST;
    m3BonePushResist = 1.0f;
    m3BonePullResist = 1.0f;
    mCollisionMode = 0;
    mGroundOffset = 10.0f;
    mGroundBlendDist = 10.0f;
    mCheckGroundLengthUpper = 100.0f;
    mCheckGroundLengthLower = 100.0f;
    mCashTargetJntNo = 255;
    mCashRange = 100.0f;
    mJointNum = 0;
    mFitBlendRate = 0.0f;
    mEffPos = MtVector3::Zero;
    mGroundState = GROUND_FAR;
    mGroundLevel = 0.0f;
    mpCashShareIK = nullptr;
    mpCallBackFunc = nullptr;
    mpCallBackObj = nullptr;
    mEffState = EFFSTATE_NONE;
    mIsReady = false;
    mActive = false;
    mUpdateCash = false;
    mpResource = nullptr;
}

uCnsTinyIK::~uCnsTinyIK() {
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

void uCnsTinyIK::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getIKLiteResource), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setIKLiteResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "mJointNo", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getJointNo), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setJointNo), 160u, reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getJointNumMax), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setJointNumMax));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mIKDir", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getIKDir), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setIKDir), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mIKUp", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getIKUp), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setIKUp), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mFitDir", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getFitDir), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setFitDir), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mFitUp", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getFitUp), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setFitUp), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAttr", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getAttr), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setAttr), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mBlendMode", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getBlendMode), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setBlendMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mJntRotMode", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getJntRotMode), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setJntRotMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mEffRotMode", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getEffRotMode), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setEffRotMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mFitMode", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getFitMode), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setFitMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mFitBlendMode", reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::getFitBlendMode), reinterpret_cast<MT_MFUNC>(&::uCnsTinyIK::setFitBlendMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFitBlendRate", &mFitBlendRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffPos", &mEffPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "m3BonePushResist", &m3BonePushResist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "m3BonePullResist", &m3BonePullResist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCollisionMode", &mCollisionMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroundLevel", &mGroundLevel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroundOffset", &mGroundOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroundBlendDist", &mGroundBlendDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckGroundLengthUpper", &mCheckGroundLengthUpper, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckGroundLengthLower", &mCheckGroundLengthLower, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCashShareIK", reinterpret_cast<MtObject* *>(&mpCashShareIK), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCashTargetJntNo", &mCashTargetJntNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCashRange", &mCashRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "col_type", &mCollisionParam.type, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "col_group", &mCollisionParam.checkGroupBit, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "col_filter", &mCollisionParam.filter, 2048u, 0u);
}

MtUI* uCnsTinyIK::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsTinyIK::draw(cDraw* pDraw) {
}

void uCnsTinyIK::setResource(cResource* pRes) {
    if (pRes != nullptr) {
        const MtDTI& t0 = pRes->getDTI();
        MT_CTSTR v0_1 = rCnsTinyIK::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                setIKLiteResource(static_cast<rCnsTinyIK*>(pRes));
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

cResource* uCnsTinyIK::getResource() {
    return mpResource;
}

void uCnsTinyIK::update() {
    // Approximate from the ELF
    remove();
    if (mpModel != nullptr) {
        unsigned int i0_0 = 0;
        unsigned int v1_0;
        for (;;) {
            if (mJointNo[i0_0] == 0xFF) {
                v1_0 = i0_0;
                break;
            } else {
                if (mpModel->mJointTable[mJointNo[i0_0]] == 0xFF) {
                    v1_0 = i0_0;
                    break;
                } else {
                    if ((&mpModel->mJoint[mpModel->mJointTable[mJointNo[i0_0]]]) == nullptr) {
                        v1_0 = i0_0;
                        break;
                    } else {
                        if (i0_0 != 0) {
                            mBoneLen[i0_0 - 1u] = __builtin_sqrtf(((mpModel->mJoint[mpModel->mJointTable[mJointNo[i0_0]]].mOffset.x * mpModel->mJoint[mpModel->mJointTable[mJointNo[i0_0]]].mOffset.x) + (mpModel->mJoint[mpModel->mJointTable[mJointNo[i0_0]]].mOffset.y * mpModel->mJoint[mpModel->mJointTable[mJointNo[i0_0]]].mOffset.y)) + (mpModel->mJoint[mpModel->mJointTable[mJointNo[i0_0]]].mOffset.z * mpModel->mJoint[mpModel->mJointTable[mJointNo[i0_0]]].mOffset.z));
                            if ((i0_0 + 1u) <= 3u) {
                                i0_0 += 1u;
                            } else {
                                v1_0 = i0_0 + 1u;
                                break;
                            }
                        } else {
                            i0_0 += 1u;
                        }
                    }
                }
            }
        }
        if (v1_0 == 4) {
            setConstraint(mpModel, mJointNo[3]);
            mIsReady = 1;
        } else {
            if (v1_0 == 3) {
                setConstraint(mpModel, mJointNo[2]);
                mIsReady = 1;
            }
        }
    }
}

void uCnsTinyIK::remove() {
    removeConstraint();
    mIsReady = 0;
}

__attribute__((weak)) void uCnsTinyIK::setIKLiteResource(rCnsTinyIK* pRes) {
    DDON_STUB("uCnsTinyIK::setIKLiteResource")
    /* stub */
}

static auto ddon_emit_0x01b68880 __attribute__((used)) = &uCnsTinyIK::getIKLiteResource;

static auto ddon_emit_0x01b68b10 __attribute__((used)) = &uCnsTinyIK::getAttr;

static auto ddon_emit_0x01b68b20 __attribute__((used)) = &uCnsTinyIK::setAttr;

static auto ddon_emit_0x01b688e0 __attribute__((used)) = &uCnsTinyIK::getIKDir;

void uCnsTinyIK::setIKDir(u32 dir) {
    mIKDir = dir;
    mIKNormalAxis = getNormalAxis(mIKDir, mIKUp);
}

static auto ddon_emit_0x01b68900 __attribute__((used)) = &uCnsTinyIK::getIKUp;

void uCnsTinyIK::setIKUp(u32 up) {
    mIKUp = up;
    mIKNormalAxis = getNormalAxis(mIKDir, mIKUp);
}

static auto ddon_emit_0x01b689f0 __attribute__((used)) = &uCnsTinyIK::getFitDir;

void uCnsTinyIK::setFitDir(u32 dir) {
    mFitDir = dir;
    mFitNormalAxis = getNormalAxis(mFitDir, mFitUp);
}

static auto ddon_emit_0x01b68a10 __attribute__((used)) = &uCnsTinyIK::getFitUp;

void uCnsTinyIK::setFitUp(u32 up) {
    mFitUp = up;
    mFitNormalAxis = getNormalAxis(mFitDir, mFitUp);
}

static auto ddon_emit_0x01b68b40 __attribute__((used)) = &uCnsTinyIK::getBlendMode;

void uCnsTinyIK::setBlendMode(u32 mode) {
    mBlendMode = mode;
}

static auto ddon_emit_0x01b68890 __attribute__((used)) = &uCnsTinyIK::getJointNo;

static auto ddon_emit_0x01b688a0 __attribute__((used)) = &uCnsTinyIK::setJointNo;

static auto ddon_emit_0x01b688c0 __attribute__((used)) = &uCnsTinyIK::getJointNumMax;

void uCnsTinyIK::setJointNumMax(u32 n) {
}

static auto ddon_emit_0x01b68ba0 __attribute__((used)) = &uCnsTinyIK::getJntRotMode;

void uCnsTinyIK::setJntRotMode(u32 mode) {
    mJntRotMode = mode;
}

static auto ddon_emit_0x01b68c00 __attribute__((used)) = &uCnsTinyIK::getEffRotMode;

void uCnsTinyIK::setEffRotMode(u32 mode) {
    mEffRotMode = mode;
}

u32 uCnsTinyIK::getFitBlendMode() const {
    return (static_cast<unsigned int>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 148)) | ((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 150)) * 65536)) >> 15) & 3u;
}

__attribute__((weak)) void uCnsTinyIK::setFitBlendMode(u32 mode) {
    DDON_STUB("uCnsTinyIK::setFitBlendMode")
    /* stub */
}

static auto ddon_emit_0x01b68c60 __attribute__((used)) = &uCnsTinyIK::getFitMode;

void uCnsTinyIK::setFitMode(u32 mode) {
    mFitMode = mode;
}

void uCnsTinyIK::adjust(uModel::Joint* pjnt, uModel* pmod) {
    // Approximate from the ELF
    if (mEnable) {
        unsigned int i0_0 = 0;
        unsigned char* p0_1 = &mJointNo[0];
        unsigned int v1_0;
        for (;;) {
            if ((*p0_1) == 0xFF) {
                v1_0 = i0_0;
                break;
            } else {
                if (pmod->mJointTable[*p0_1] == 0xFF) {
                    v1_0 = i0_0;
                    break;
                } else {
                    if ((&pmod->mJoint[pmod->mJointTable[*p0_1]]) == nullptr) {
                        v1_0 = i0_0;
                        break;
                    } else {
                        if ((i0_0 + 1u) <= 3u) {
                            i0_0 += 1u;
                            p0_1 += 1;
                        } else {
                            v1_0 = i0_0 + 1u;
                            break;
                        }
                    }
                }
            }
        }
        if (v1_0 == 4) {
            calculate3BoneIK();
            mActive = 1;
            mJointNum = 4;
        } else {
            if (v1_0 == 3) {
                calculate2BoneIK();
                mActive = 1;
                mJointNum = 3;
            } else {
                mActive = 0;
                mJointNum = 0;
            }
        }
    }
}

__attribute__((weak)) void uCnsTinyIK::calculate2BoneIK() {
    DDON_STUB("uCnsTinyIK::calculate2BoneIK")
    /* stub */
}

__attribute__((weak)) void uCnsTinyIK::calculate3BoneIK() {
    DDON_STUB("uCnsTinyIK::calculate3BoneIK")
    /* stub */
}

__attribute__((weak)) s32 uCnsTinyIK::checkGround(MtVector3& Pos) {
    DDON_STUB("uCnsTinyIK::checkGround")
    return {};
}

__attribute__((weak)) void uCnsTinyIK::ikCommonCalcJointWmat(const u32 lastIdx, uModel::Joint* * pJnt, const MtVector3& ikNormalVec) {
    DDON_STUB("uCnsTinyIK::ikCommonCalcJointWmat")
    /* stub */
}

__attribute__((weak)) void uCnsTinyIK::ikCommonCalcJointBlend(const u32 lastIdx, uModel::Joint* * pJnt) {
    DDON_STUB("uCnsTinyIK::ikCommonCalcJointBlend")
    /* stub */
}

inline uCnsTinyIK::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsTinyIK::MyDTI uCnsTinyIK::DTI("uCnsTinyIK", &::uConstraint::DTI, 896ul, 0u, 0u);

MtObject* uCnsTinyIK::MyDTI::newInstance() const {
    return new (16u) uCnsTinyIK;
}

inline u32 uCnsTinyIK::getNormalAxis(u32 dir, u32 up) {
    // unproven
    u32 axis = 0;
    switch (dir & ADIR_AXIS_MASK) {
    case ADIR_X:
        switch (up & ADIR_AXIS_MASK) {
        case ADIR_Y:
            axis = ADIR_NZ;
            break;
        case ADIR_Z:
            axis = ADIR_Y;
            break;
        default:
            return 0;
        }
        break;
    case ADIR_Y:
        switch (up & ADIR_AXIS_MASK) {
        case ADIR_Z:
            axis = ADIR_NX;
            break;
        case ADIR_X:
            axis = ADIR_Z;
            break;
        default:
            return 0;
        }
        break;
    case ADIR_Z:
        switch (up & ADIR_AXIS_MASK) {
        case ADIR_X:
            axis = ADIR_NY;
            break;
        case ADIR_Y:
            axis = ADIR_X;
            break;
        default:
            return 0;
        }
        break;
    default:
        return 0;
    }
    if ((dir ^ up) & ADIR_NEGATIVE) {
        if (axis & ADIR_NEGATIVE) {
            axis &= ADIR_AXIS_MASK;
        } else {
            axis |= ADIR_NEGATIVE;
        }
    }
    return axis;
}

