// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsLookAt.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rCnsLookAt.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uCnsLookAt::usage() {
}

const MtDTI& uCnsLookAt::getDTI() const {
    return uCnsLookAt::DTI;
}

uCnsLookAt::uCnsLookAt() {
    mDir = 2;
    mUp = 1;
    mJoint = 0;
    mTargetPos = MtVector3::Zero;
    mTargetWPos = MtVector3::Zero;
    mpTargetModel = nullptr;
    mTargetJointNo = 0xff;
    mpCnsLookAtRes = nullptr;
    mType = 0;
    setDirection(mDir);
    setUpvector(mUp);
}

uCnsLookAt::~uCnsLookAt() {
    if (mpCnsLookAtRes == nullptr) {
        return;
    }
    mpCnsLookAtRes->release();
    mpCnsLookAtRes = nullptr;
}

void uCnsLookAt::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsLookAtRes", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Joint", reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::getJoint), reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::setJointForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "mDir", reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::getDirection), reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::setDirection), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "mUp", reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::getUpvector), reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::setUpvector), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpTargetModel", reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::getTargetModel), reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::setTargetModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mpTargetJoint", reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::getTargetJoint), reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::setTargetJoint), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "TargetWPos", reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::getTargetWPos), reinterpret_cast<MT_MFUNC>(&::uCnsLookAt::setTargetWPos), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* uCnsLookAt::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsLookAt::move() {
    if (mpTargetModel != nullptr) {
        if ((mpTargetModel->mBeFlag - 1u) > 1u) {
            mpTargetModel = nullptr;
        }
    }
    this->uConstraint::move();
}

void uCnsLookAt::draw(cDraw* pDraw) {
}

void uCnsLookAt::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpTargetModel != nullptr) {
        return;
    }
    mTargetPos.x = offset.x + mTargetPos.x;
    mTargetPos.y = offset.y + mTargetPos.y;
    mTargetPos.z = offset.z + mTargetPos.z;
}

__attribute__((weak)) void uCnsLookAt::adjust(uModel::Joint* pJnt, uModel* pModel) {
    DDON_STUB("uCnsLookAt::adjust")
    /* stub */
}

void uCnsLookAt::setResource(cResource* pRes) {
    if (pRes != nullptr) {
        const MtDTI& t0 = pRes->getDTI();
        MT_CTSTR v0_1 = rCnsLookAt::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                setCnsLookAtRes(static_cast<rCnsLookAt*>(pRes));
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
        if (mpCnsLookAtRes != nullptr) {
            mpCnsLookAtRes->release();
            mpCnsLookAtRes = nullptr;
        }
    }
}

cResource* uCnsLookAt::getResource() {
    return mpCnsLookAtRes;
}

void uCnsLookAt::remove() {
    removeConstraint();
}

void uCnsLookAt::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

u32 uCnsLookAt::getDependentJointNum() {
    return mpTargetModel != nullptr;
}

uModel::Joint* uCnsLookAt::getDependentJoint(u32 Idx) {
    if (mpTargetModel != nullptr) {
        if ((mpTargetModel->mJointTable[mTargetJointNo] != 0xFF) && ((&mpTargetModel->mJoint[mpTargetModel->mJointTable[mTargetJointNo]]) != nullptr)) {
            return &mpTargetModel->mJoint[mpTargetModel->mJointTable[mTargetJointNo]];
        }
    }
    return nullptr;
}

void uCnsLookAt::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*pJnts) + 160);
    if (!uConstraint::checkJointNo(getModel(), static_cast<s32>(t0 >> 24))) {
        return;
    }
    mJoint = t0 >> 24;
    update();
}

void uCnsLookAt::set(uModel* pModel, rCnsLookAt* pRes, uModel* pTargetModel) {
    setModel(pModel);
    mpTargetModel = pTargetModel;
    setCnsLookAtRes(pRes);
}

void uCnsLookAt::setCnsLookAtRes(rCnsLookAt* pRes) {
    if (pRes == mpCnsLookAtRes) {
        return;
    }
    if (mpCnsLookAtRes != nullptr) {
        mpCnsLookAtRes->release();
        mpCnsLookAtRes = nullptr;
    }
    mpCnsLookAtRes = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
    this->uConstraint::setResource(static_cast<cResource*>(pRes));
    u8 t0 = pRes->mData.dir;
    unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 200);
    mDir = t0;
    mUp = pRes->mData.up;
    u8 t2 = pRes->mData.jointNo;
    if (uConstraint::checkJointNo(getModel(), t2)) {
        mJoint = t2;
        update();
        mTargetJointNo = pRes->mData.targetJointNo;
        f32 t3 = pRes->mData.targetPos.y;
        f32 t4 = pRes->mData.targetPos.z;
        mTargetPos.x = pRes->mData.targetPos.x;
        mTargetPos.y = t3;
        mTargetPos.z = t4;
        mTargetPos.pad_ = 0.0f;
    } else {
        mTargetJointNo = pRes->mData.targetJointNo;
        f32 t3 = pRes->mData.targetPos.y;
        f32 t4 = pRes->mData.targetPos.z;
        mTargetPos.x = pRes->mData.targetPos.x;
        mTargetPos.y = t3;
        mTargetPos.z = t4;
        mTargetPos.pad_ = 0.0f;
    }
}

bool uCnsLookAt::setJoint(u32 JntNo) {
    if (uConstraint::checkJointNo(getModel(), static_cast<s32>(JntNo))) {
        mJoint = JntNo;
        update();
        return true;
    } else {
        return false;
    }
}

static auto ddon_emit_0x01b67620 __attribute__((used)) = &uCnsLookAt::getJoint;

MtVector3 uCnsLookAt::getTargetWPos() {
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

void uCnsLookAt::setTargetWPos(const MtVector3& pos) {
    MtVector3 wpos = pos;
    if (mpTargetModel != nullptr) {
        uModel::Joint* joint = mpTargetModel->getJointFromNo(mTargetJointNo);
        if (joint != nullptr) {
            wpos = wpos.transform(joint->mWmat.inverseFast());
        } else {
            wpos = wpos.transform(mpTargetModel->getWorldMatrix(-1).inverseFast());
        }
    }
    mTargetPos = wpos;
}

void uCnsLookAt::setTargetModel(uModel* pModel) {
    mpTargetModel = pModel;
}

uModel* uCnsLookAt::getTargetModel() {
    return mpTargetModel;
}

void uCnsLookAt::setTargetJoint(u32 JntNo) {
    mTargetJointNo = JntNo;
}

static auto ddon_emit_0x01b676a0 __attribute__((used)) = &uCnsLookAt::getTargetJoint;

static auto ddon_emit_0x01b67680 __attribute__((used)) = &uCnsLookAt::getDirection;

static auto ddon_emit_0x01b67690 __attribute__((used)) = &uCnsLookAt::getUpvector;

void uCnsLookAt::setJointForProperty(u32 JntNo) {
    if (!uConstraint::checkJointNo(getModel(), static_cast<s32>(JntNo))) {
        return;
    }
    mJoint = JntNo;
    update();
}

inline uCnsLookAt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsLookAt::MyDTI uCnsLookAt::DTI("uCnsLookAt", &::uConstraint::DTI, 208ul, 0u, 0u);

MtObject* uCnsLookAt::MyDTI::newInstance() const {
    return new (16u) uCnsLookAt;
}

