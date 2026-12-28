// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsIKTarget.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "cpIKCtrl.h"
#include "uCnsDDOIK.h"
#include "../../XFramework/uConstraint.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCnsIKTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsIKTarget::MyDTI uCnsIKTarget::DTI("uCnsIKTarget", &::uConstraint::DTI, 168ul, 0u, 0u);

MtObject* uCnsIKTarget::MyDTI::newInstance() const {
    return new (16u) uCnsIKTarget;
}

void* uCnsIKTarget::operator new(size_t sz, u32 align) {
    return uCnsIKTarget::getAllocator()->memAlloc(sz, align, uCnsIKTarget::DTI.getID());
}

uCnsIKTarget::uCnsIKTarget() : mJoint(0), mpIKHandle(nullptr), mpIKCtrl(nullptr) {
}

uCnsIKTarget::~uCnsIKTarget() {
}

void uCnsIKTarget::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
}

MtUI* uCnsIKTarget::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsIKTarget::set(uModel* pModel, u32 JntNo, u32 Pri) {
    setModel(pModel);
    setPri(Pri);
    mJoint = JntNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsIKTarget::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsIKTarget::remove() {
    removeConstraint();
}

void uCnsIKTarget::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    mJoint = (*pJnts)->mNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsIKTarget::adjust(uModel::Joint* pJnt, uModel* pModel) {
    if (!mEnable) {
        return;
    }
    if (mpIKHandle != nullptr && mpIKCtrl != nullptr) {
        if (mpIKHandle->isIKActive() && mpIKHandle->mpTargetModel != nullptr && mpIKHandle->mTargetJntNo != 255) {
            mpIKHandle->setEffector(pJnt->mWmat);
            MtVector3 eff_pos = (-mpIKHandle->getOffset()).transformCoord(mpIKHandle->mEff);
            if (mpIKHandle->mType <= nIKCtrl::L_LEG) {
                uCnsDDOIK* pCnsIK = mpIKHandle->getCnsIK();
                if (pCnsIK != nullptr) {
                    pCnsIK->setEffectorPos(eff_pos);
                }
            }
        }
    }
}

void uCnsIKTarget::draw(cDraw* pDraw) {
}

void uCnsIKTarget::setResource(cResource* pRes) {
}

cResource* uCnsIKTarget::getResource() {
    return nullptr;
}

const MtDTI& uCnsIKTarget::getDTI() const {
    return uCnsIKTarget::DTI;
}

