// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsWeapon.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/uConstraint.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uModel.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCnsWeapon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsWeapon::MyDTI uCnsWeapon::DTI("uCnsWeapon", &::uConstraint::DTI, 160ul, 0u, 0u);

MtObject* uCnsWeapon::MyDTI::newInstance() const {
    return new (16u) uCnsWeapon;
}

void* uCnsWeapon::operator new(size_t sz, u32 align) {
    return uCnsWeapon::getAllocator()->memAlloc(sz, align, uCnsWeapon::DTI.getID());
}

uCnsWeapon::uCnsWeapon() {
    mJoint = 0;
    mpWeapon = nullptr;
}

uCnsWeapon::~uCnsWeapon() {
}

void uCnsWeapon::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
}

MtUI* uCnsWeapon::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsWeapon::set(uModel* pModel, u32 JntNo, u32 Pri) {
    setModel(pModel);
    setPri(Pri);
    mJoint = JntNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsWeapon::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsWeapon::remove() {
    removeConstraint();
}

void uCnsWeapon::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    mJoint = (*pJnts)->mNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsWeapon::adjust(uModel::Joint* pJnt, uModel* pModel) {
    if (!mEnable) { return; }
    if (mpWeapon == nullptr) { return; }
    if (mpWeapon->mpOwner == nullptr) { return; }
    MtMatrix WMat;
    MtMatrix PMat;
    uModel::Joint* pPJnt;
    if (mpWeapon->mConstType == 0) {
        pPJnt = mpWeapon->mpOwner->getJointFromNo(mpWeapon->mCnsJntNo);
        if (pPJnt == nullptr) { return; }
        if (mJoint == 0) {
            MtMatrix offset;
            MtVector3 trans;
            MtVector3 scl;
            offset = mpWeapon->mOffsetRot;
            trans = mpWeapon->mOffsetTrans;
            PMat = pPJnt->mWmat;
            scl.x = PMat.m[0].length();
            scl.y = PMat.m[1].length();
            scl.z = PMat.m[2].length();
            PMat.m[0].setLength(1.0f);
            PMat.m[1].setLength(1.0f);
            PMat.m[2].setLength(1.0f);
            scl.x -= 1.0f;
            scl.y -= 1.0f;
            scl.z -= 1.0f;
            if (scl.x > 0.0f) { scl.x *= mpWeapon->mFatRate; }
            if (scl.y > 0.0f) { scl.y *= mpWeapon->mFatRate; }
            if (scl.z > 0.0f) { scl.z *= mpWeapon->mFatRate; }
            scl.x += 1.0f;
            scl.y += 1.0f;
            scl.z += 1.0f;
            trans.x *= scl.x;
            trans.y *= scl.y;
            trans.z *= scl.z;
            trans = trans.transformCoord(PMat);
            WMat = offset * PMat;
            WMat.m[0].setLength(mpWeapon->mWeaponScale * pPJnt->mScale.x);
            WMat.m[1].setLength(mpWeapon->mWeaponScale * pPJnt->mScale.y);
            WMat.m[2].setLength(mpWeapon->mWeaponScale * pPJnt->mScale.z);
            WMat.m[3] = MtVector4(trans.x, trans.y, trans.z, 1.0f);
        } else {
            WMat = pJnt->mWmat;
            WMat.m[0].setLength(mpWeapon->mWeaponScale * pPJnt->mScale.x);
            WMat.m[1].setLength(mpWeapon->mWeaponScale * pPJnt->mScale.y);
            WMat.m[2].setLength(mpWeapon->mWeaponScale * pPJnt->mScale.z);
        }
        pJnt->mWmat = WMat;
    } else if (mpWeapon->mConstType == 1) {
        if (mpWeapon->getParent() == nullptr || !mpWeapon->getParent()->isKindOf(uModel::DTI)) { return; }
        uModel* pParent = static_cast<uModel*>(mpWeapon->getParent());
        if (pParent == nullptr) { return; }
        uModel::Joint* pParentJnt = pParent->getJointFromNo(pJnt->getNo());
        if (pParentJnt == nullptr) { return; }
        pJnt->mWmat = pParentJnt->mWmat;
    }
}

void uCnsWeapon::draw(cDraw* pDraw) {
}

void uCnsWeapon::setResource(cResource* pRes) {
}

cResource* uCnsWeapon::getResource() {
    return nullptr;
}

const MtDTI& uCnsWeapon::getDTI() const {
    return uCnsWeapon::DTI;
}

