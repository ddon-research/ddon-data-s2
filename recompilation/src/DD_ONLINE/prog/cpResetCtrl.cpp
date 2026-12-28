// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpResetCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cBakeModel.h"
#include "cComponentManager.h"
#include "../../XFramework/cUnit.h"
#include "cpBakeJoint.h"
#include "cpComponent.h"
#include "cpEquip.h"
#include "cpSoftBody.h"
#include "cpTinyChain.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sWorldOffset.h"
#include "uArmor.h"
#include "../../XFramework/uCamera.h"
#include "../../XFramework/uCoord.h"
#include "uCustomSimSoftBody.h"
#include "uDDOActorModel.h"
#include "uResetFlag.h"
#include "../../XFramework/uSimSoftBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpResetCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpResetCtrl::MyDTI cpResetCtrl::DTI("cpResetCtrl", &::cpComponent::DTI, 88ul, 0u, 0u);

MtObject* cpResetCtrl::MyDTI::newInstance() const {
    return new (16u) cpResetCtrl;
}

void* cpResetCtrl::operator new(size_t sz, u32 align) {
    return cpResetCtrl::getAllocator()->memAlloc(sz, align, cpResetCtrl::DTI.getID());
}

cpResetCtrl::cpResetCtrl() {
    mpResetFlag = nullptr;
}

cpResetCtrl::~cpResetCtrl() {
}

void cpResetCtrl::setup() {
    this->cpComponent::setup();
}

void cpResetCtrl::move() {
    nDDOUtility::updateUnitPtr(&mpResetFlag);
    if (mpResetFlag == nullptr) {
        return;
    }
    uDDOActorModel* pModel = static_cast<uDDOActorModel*>(getOwner());
    if (pModel == nullptr) {
        return;
    }
    bool active = false;
    f32 cameraDist = 0.0f;
    uCamera* p_cam = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
    if (p_cam != nullptr) {
        cameraDist = (sWorldOffset::getInstance()->getRealPos(pModel->getPos()) - p_cam->getCameraPos()).length();
    }
    if (!(cameraDist >= mpResetFlag->getSoftBodyLength())) {
        active = true;
    }
    cpEquip* pEquip = static_cast<cpEquip*>(pModel->getRootComponent()->find(cpEquip::DTI, true, true));
    cpBakeJoint* pBakeJoint = static_cast<cpBakeJoint*>(pModel->getRootComponent()->find(cpBakeJoint::DTI, true, true));
    if (pEquip != nullptr) {
        for (u32 i = 0; i < cpEquip::ARMOR_MAX; i++) {
            if (pBakeJoint != nullptr && pBakeJoint->isBaked()) {
                if (pEquip->getArmorInfo(i)->mBakeType == cpEquip::BAKE_TYPE_SOFT) {
                    cBakeModel* pBakeModel = pEquip->getArmorInfo(i)->getBakeModel();
                    if (pBakeModel != nullptr && pBakeModel->isKindOf(cBakeModel::DTI)) {
                        cBakeModelEx* pBakeModelEx = static_cast<cBakeModelEx*>(pBakeModel);
                        uSimSoftBody* pSimSoftBody = static_cast<uSimSoftBody*>(pBakeModelEx->mpCustomSoftBody);
                        if (pSimSoftBody != nullptr) {
                            if (mpResetFlag->getResetSoftBody() || mpResetFlag->getPauseSoftBody()) {
                                pSimSoftBody->restartSimulation(10);
                            }
                            if (mpResetFlag->getGrassWind()) {
                                pSimSoftBody->enableGrassWind();
                            } else {
                                pSimSoftBody->disableGrassWind();
                            }
                            pSimSoftBody->disableSimCulling();
                        }
                    }
                }
            } else {
                uArmor* pArmor = pEquip->getArmor(i);
                if (pArmor != nullptr && pArmor->mpSoftBody != nullptr) {
                    if (mpResetFlag->getResetSoftBody() || mpResetFlag->getPauseSoftBody()) {
                        pArmor->mpSoftBody->restartSimulation(10);
                    }
                    pArmor->mpSoftBody->setGrassWind(mpResetFlag->getGrassWind());
                    pArmor->mpSoftBody->setSimCulling(false);
                    pArmor->mpSoftBody->setActive(active);
                }
            }
        }
        if (pBakeJoint != nullptr && pBakeJoint->isBaked()) {
            if (pEquip->getHairInfo()->mBakeType == cpEquip::BAKE_TYPE_SOFT) {
                cBakeModel* pBakeModel = pEquip->getHairInfo()->getBakeModel();
                if (pBakeModel != nullptr && pBakeModel->isKindOf(cBakeModel::DTI)) {
                    cBakeModelEx* pBakeModelEx = static_cast<cBakeModelEx*>(pBakeModel);
                    uSimSoftBody* pSimSoftBody = static_cast<uSimSoftBody*>(pBakeModelEx->mpCustomSoftBody);
                    if (pSimSoftBody != nullptr) {
                        if (mpResetFlag->getResetSoftBody() || mpResetFlag->getPauseSoftBody()) {
                            pSimSoftBody->restartSimulation(10);
                        }
                        if (mpResetFlag->getGrassWind()) {
                            pSimSoftBody->enableGrassWind();
                        } else {
                            pSimSoftBody->disableGrassWind();
                        }
                        pSimSoftBody->disableSimCulling();
                    }
                }
            }
        } else {
            uArmor* pArmor = pEquip->getHair();
            if (pArmor != nullptr && pArmor->mpSoftBody != nullptr) {
                if (mpResetFlag->getResetSoftBody() || mpResetFlag->getPauseSoftBody()) {
                    pArmor->mpSoftBody->restartSimulation(10);
                }
                pArmor->mpSoftBody->setGrassWind(mpResetFlag->getGrassWind());
                pArmor->mpSoftBody->setSimCulling(false);
                pArmor->mpSoftBody->setActive(active);
            }
        }
    }
    if (mpResetFlag->getResetSoftBody() || mpResetFlag->getPauseSoftBody()) {
        cpTinyChain* pChain = static_cast<cpTinyChain*>(pModel->getRootComponent()->find(cpTinyChain::DTI, true, true));
        if (pChain != nullptr) {
            pChain->resetForEvent(mpResetFlag->getResetSoftBody() ? 200 : 20);
        }
    }
}

void cpResetCtrl::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResetFlag", reinterpret_cast<MtObject* *>(&mpResetFlag), 0u, 0u);
}

const MtDTI& cpResetCtrl::getDTI() const {
    return cpResetCtrl::DTI;
}

