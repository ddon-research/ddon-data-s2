// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsLookAtEyeball.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rCnsLookAtEyeball.h"
#include "uCnsLookAt.h"
#include "uCnsRotateLimit.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCnsLookAtEyeball::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsLookAtEyeball::MyDTI uCnsLookAtEyeball::DTI("uCnsLookAtEyeball", &::uConstraint::DTI, 1072ul, 0u, 0u);

MtObject* uCnsLookAtEyeball::MyDTI::newInstance() const {
    return new (16u) uCnsLookAtEyeball;
}

void uCnsLookAtEyeball::usage() {
}

uCnsLookAtEyeball::uCnsLookAtEyeball() {
    mREyeJointNo = 0;
    mLEyeJointNo = 0;
    mpTargetModel = nullptr;
    mREyeCns.setTargetModel(nullptr);
    mLEyeCns.setTargetModel(nullptr);
    mTargetPos = MtVector3::Zero;
    mREyeCns.mTargetPos = MtVector3::Zero;
    mLEyeCns.mTargetPos = MtVector3::Zero;
    setTargetWPos(MtVector3::Zero);
    mTargetJointNo = 255;
    mREyeCns.setTargetJoint(255);
    mLEyeCns.setTargetJoint(255);
    mRotLimitInside = 180.0f;
    mRotLimitOutside = 180.0f;
    mRotLimitUp = 180.0f;
    mRotLimitDown = 180.0f;
    mpResource = nullptr;
    mREyeCns.setDirection(uConstraint::Z);
    mREyeCns.setUpvector(uConstraint::X);
    mLEyeCns.setDirection(uConstraint::Z);
    mLEyeCns.setUpvector(uConstraint::X);
}

void uCnsLookAtEyeball::setTargetModel(uModel* pModel) {
    mpTargetModel = pModel;
    mREyeCns.setTargetModel(pModel);
    mLEyeCns.setTargetModel(pModel);
}

void uCnsLookAtEyeball::setTargetWPos(const MtVector3& pos) {
    MtVector3 wpos = pos;
    if (mpTargetModel != nullptr) {
        uModel::Joint* joint = mpTargetModel->getJointFromNo(mTargetJointNo);
        if (joint != nullptr) {
            wpos = MtVector4(wpos, 1.0f).transformPos(joint->mWmat.inverseFast());
        } else {
            wpos = MtVector4(wpos, 1.0f).transformPos(mpTargetModel->getWorldMatrix(-1).inverseFast());
        }
    }
    mTargetPos = wpos;
    mREyeCns.mTargetPos = mTargetPos;
    mLEyeCns.mTargetPos = mREyeCns.mTargetPos;
}

void uCnsLookAtEyeball::setTargetJoint(u32 JntNo) {
    mTargetJointNo = JntNo;
    mREyeCns.setTargetJoint(JntNo);
    mLEyeCns.setTargetJoint(JntNo);
}

uCnsLookAtEyeball::~uCnsLookAtEyeball() {
}

void uCnsLookAtEyeball::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResouce", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "LEyeJoint", reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::getREyeJntNo), reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::setREyeJntNoForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "REyeJoint", reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::getLEyeJntNo), reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::setLEyeJntNoForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpTargetModel", reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::getTargetModel), reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::setTargetModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mpTargetJoint", reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::getTargetJoint), reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::setTargetJoint), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "TargetWPos", reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::getTargetWPos), reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::setTargetWPos), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "LimitInside", reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::getLimitInside), reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::setLimitInside), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "LimitOutside", reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::getLimitOutside), reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::setLimitOutside), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "LimitUp", reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::getLimitUp), reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::setLimitUp), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "LimitDown", reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::getLimitDown), reinterpret_cast<MT_MFUNC>(&::uCnsLookAtEyeball::setLimitDown), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b5e460 __attribute__((used)) = &uCnsLookAtEyeball::getREyeJntNo;

void uCnsLookAtEyeball::setREyeJntNoForProperty(u32 JntNo) {
    uModel* t0 = getModel();
    if (!uConstraint::checkJointNo(t0, static_cast<s32>(JntNo))) {
        return;
    }
    setConstraint(t0, static_cast<s32>(JntNo));
    mREyeJointNo = JntNo;
    mREyeCns.setJoint(JntNo);
    mREyeLimit.setJointNo(JntNo);
}

static auto ddon_emit_0x01b5e4f0 __attribute__((used)) = &uCnsLookAtEyeball::getLEyeJntNo;

void uCnsLookAtEyeball::setLEyeJntNoForProperty(u32 JntNo) {
    uModel* t0 = getModel();
    if (!uConstraint::checkJointNo(t0, static_cast<s32>(JntNo))) {
        return;
    }
    setConstraint(t0, static_cast<s32>(JntNo));
    mLEyeJointNo = JntNo;
    mLEyeCns.setJoint(JntNo);
    mLEyeLimit.setJointNo(JntNo);
}

uModel* uCnsLookAtEyeball::getTargetModel() {
    return mpTargetModel;
}

static auto ddon_emit_0x01b5e580 __attribute__((used)) = &uCnsLookAtEyeball::getTargetJoint;

MtVector3 uCnsLookAtEyeball::getTargetWPos() {
    MtVector3 wpos = mTargetPos;
    if (mpTargetModel != nullptr) {
        uModel::Joint* joint = mpTargetModel->getJointFromNo(mTargetJointNo);
        if (joint != nullptr) {
            wpos = wpos.transform(joint->mWmat);
        } else {
            wpos = wpos.transform(mpTargetModel->getWorldMatrix(-1));
        }
    }
    return wpos;
}

f32 uCnsLookAtEyeball::getLimitInside() const {
    return mRotLimitInside;
}

void uCnsLookAtEyeball::setLimitInside(f32 deg) {
    if (deg > 180.0f) {
    } else {
        if (0.0f > deg) {
        } else {
            mRotLimitInside = deg;
        }
    }
}

f32 uCnsLookAtEyeball::getLimitOutside() const {
    return mRotLimitOutside;
}

void uCnsLookAtEyeball::setLimitOutside(f32 deg) {
    if (deg > 180.0f) {
    } else {
        if (0.0f > deg) {
        } else {
            mRotLimitOutside = deg;
        }
    }
}

f32 uCnsLookAtEyeball::getLimitUp() const {
    return mRotLimitUp;
}

void uCnsLookAtEyeball::setLimitUp(f32 deg) {
    if (deg > 180.0f) {
    } else {
        if (0.0f > deg) {
        } else {
            mRotLimitUp = deg;
        }
    }
}

f32 uCnsLookAtEyeball::getLimitDown() const {
    return mRotLimitDown;
}

void uCnsLookAtEyeball::setLimitDown(f32 deg) {
    if (deg > 180.0f) {
    } else {
        if (0.0f > deg) {
        } else {
            mRotLimitDown = deg;
        }
    }
}

MtUI* uCnsLookAtEyeball::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsLookAtEyeball::setModel(uModel* pmod) {
    (&mREyeCns)->setModel(pmod);
    (&mLEyeCns)->setModel(pmod);
    (&mREyeLimit)->setModel(pmod);
    (&mLEyeLimit)->setModel(pmod);
    this->uConstraint::setModel(pmod);
}

void uCnsLookAtEyeball::move() {
    mREyeCns.mBlend = mBlendWeight;
    mREyeCns.mBlendWeight = mREyeCns.mBlend;
    mLEyeCns.mBlend = mREyeCns.mBlendWeight;
    mLEyeCns.mBlendWeight = mLEyeCns.mBlend;
    (&mREyeCns)->setConstraintEnable(mEnable);
    (&mLEyeCns)->setConstraintEnable(mEnable);
    (&mREyeLimit)->setConstraintEnable(mEnable);
    (&mLEyeLimit)->setConstraintEnable(mEnable);
    (&mREyeCns)->setPri(mPri);
    (&mLEyeCns)->setPri(mPri);
    (&mREyeLimit)->setPri(mPri);
    (&mLEyeLimit)->setPri(mPri);
    updateLimit();
    this->uConstraint::move();
}

void uCnsLookAtEyeball::updateLimit() {
    MtVector3 rmin = mREyeLimit.getRotMin();
    MtVector3 lmax = mLEyeLimit.getRotMax();
    rmin.y = -mRotLimitInside;
    lmax.y = mRotLimitInside;
    mREyeLimit.setRotMin(rmin * mBlendWeight);
    mLEyeLimit.setRotMax(lmax * mBlendWeight);
    
    MtVector3 rmax = mREyeLimit.getRotMax();
    MtVector3 lmin = mLEyeLimit.getRotMin();
    rmax.y = mRotLimitOutside;
    lmin.y = -mRotLimitOutside;
    mREyeLimit.setRotMax(rmax * mBlendWeight);
    mLEyeLimit.setRotMin(lmin * mBlendWeight);
    
    rmin = mREyeLimit.getRotMin();
    lmin = mLEyeLimit.getRotMin();
    rmin.x = -mRotLimitUp;
    lmin.x = -mRotLimitUp;
    mREyeLimit.setRotMin(rmin * mBlendWeight);
    mLEyeLimit.setRotMin(lmin * mBlendWeight);
    
    rmax = mREyeLimit.getRotMax();
    lmax = mLEyeLimit.getRotMax();
    rmax.x = mRotLimitDown;
    lmax.x = mRotLimitDown;
    mREyeLimit.setRotMax(rmax * mBlendWeight);
    mLEyeLimit.setRotMax(lmax * mBlendWeight);
}

void uCnsLookAtEyeball::setCnsLookAtEyeballRes(rCnsLookAtEyeball* pRes) {
    if (pRes != mpResource) {
        if (mpResource != nullptr) {
            mpResource->release();
            mpResource = nullptr;
        }
        mpResource = pRes;
        if (pRes != nullptr) {
            pRes->addRef();
            this->uConstraint::setResource(static_cast<cResource*>(pRes));
            f32 t0 = pRes->mTargetPos.x;
            f32 t1 = pRes->mTargetPos.y;
            f32 t2 = pRes->mTargetPos.z;
            mTargetPos.x = t0;
            mTargetPos.y = t1;
            mTargetPos.z = t2;
            mTargetPos.pad_ = 0.0f;
            mREyeCns.mTargetPos.x = mTargetPos.x;
            mREyeCns.mTargetPos.y = mTargetPos.y;
            mREyeCns.mTargetPos.z = mTargetPos.z;
            mREyeCns.mTargetPos.pad_ = 0.0f;
            mLEyeCns.mTargetPos.x = mREyeCns.mTargetPos.x;
            mLEyeCns.mTargetPos.y = mREyeCns.mTargetPos.y;
            mLEyeCns.mTargetPos.z = mREyeCns.mTargetPos.z;
            mLEyeCns.mTargetPos.pad_ = 0.0f;
            u32 t3 = pRes->mREyeJointNo;
            uModel* t4 = getModel();
            if (uConstraint::checkJointNo(t4, static_cast<s32>(t3))) {
                setConstraint(t4, static_cast<s32>(t3));
                mREyeJointNo = t3;
                mREyeCns.setJoint(t3);
                mREyeLimit.setJointNo(t3);
            }
            u32 t5 = pRes->mLEyeJointNo;
            uModel* t6 = getModel();
            if (uConstraint::checkJointNo(t6, static_cast<s32>(t5))) {
                setConstraint(t6, static_cast<s32>(t5));
                mLEyeJointNo = t5;
                mLEyeCns.setJoint(t5);
                mLEyeLimit.setJointNo(t5);
            }
            if (pRes->mRotLimitInside > 180.0f) {
            } else {
                if (0.0f > pRes->mRotLimitInside) {
                } else {
                    mRotLimitInside = pRes->mRotLimitInside;
                }
            }
            if (pRes->mRotLimitOutside > 180.0f) {
            } else {
                if (0.0f > pRes->mRotLimitOutside) {
                } else {
                    mRotLimitOutside = pRes->mRotLimitOutside;
                }
            }
            if (pRes->mRotLimitUp > 180.0f) {
            } else {
                if (0.0f > pRes->mRotLimitUp) {
                } else {
                    mRotLimitUp = pRes->mRotLimitUp;
                }
            }
            if (pRes->mRotLimitDown > 180.0f) {
            } else {
                if (0.0f > pRes->mRotLimitDown) {
                } else {
                    mRotLimitDown = pRes->mRotLimitDown;
                }
            }
        }
    }
}

void uCnsLookAtEyeball::remove() {
    uModel* pModel = getModel();
    removeConstraint(pModel, static_cast<s32>(mREyeJointNo));
    removeConstraint(pModel, static_cast<s32>(mLEyeJointNo));
    mREyeCns.uCnsLookAt::remove();
    mLEyeCns.uCnsLookAt::remove();
    mREyeLimit.uCnsRotateLimit::remove();
    mLEyeLimit.uCnsRotateLimit::remove();
}

void uCnsLookAtEyeball::update() {
    remove();
    setREyeJntNo(mREyeJointNo);
    setLEyeJntNo(mLEyeJointNo);
    mREyeCns.update();
    mLEyeCns.update();
    mREyeLimit.update();
    mLEyeLimit.update();
}

void uCnsLookAtEyeball::adjust(uModel::Joint* pJnt, uModel* pModel) {
}

void uCnsLookAtEyeball::draw(cDraw* pDraw) {
}

void uCnsLookAtEyeball::setResource(cResource* pRes) {
    if (pRes != nullptr) {
        const MtDTI& t0 = pRes->getDTI();
        MT_CTSTR v0_1 = rCnsLookAtEyeball::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                setCnsLookAtEyeballRes(static_cast<rCnsLookAtEyeball*>(pRes));
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    } else {
        if (mpResource != nullptr) {
            mpResource->release();
            mpResource = nullptr;
        }
    }
}

cResource* uCnsLookAtEyeball::getResource() {
    return mpResource;
}

const MtDTI& uCnsLookAtEyeball::getDTI() const {
    return uCnsLookAtEyeball::DTI;
}

inline bool uCnsLookAtEyeball::setLEyeJntNo(u32 JntNo) {
    uModel* pModel = getModel();
    if (checkJointNo(pModel, JntNo)) {
        setConstraint(pModel, JntNo);
        mLEyeJointNo = JntNo;
        mLEyeCns.setJoint(JntNo);
        mLEyeLimit.setJointNo(JntNo);
        return true;
    }
    return false;
}

inline bool uCnsLookAtEyeball::setREyeJntNo(u32 JntNo) {
    uModel* pModel = getModel();
    if (checkJointNo(pModel, JntNo)) {
        setConstraint(pModel, JntNo);
        mREyeJointNo = JntNo;
        mREyeCns.setJoint(JntNo);
        mREyeLimit.setJointNo(JntNo);
        return true;
    }
    return false;
}

