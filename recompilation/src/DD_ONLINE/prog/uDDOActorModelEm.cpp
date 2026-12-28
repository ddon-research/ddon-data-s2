// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "uDDOActorModelEm.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cComponentManager.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpJointEx2.h"
#include "cpRootComponent.h"
#include "cpSoftBody.h"
#include "cpTinyChain.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCnsTinyChain.h"
#include "rDDOModelMontageEm.h"
#include "rEventParam.h"
#include "rJointEx2.h"
#include "../../XFramework/rModel.h"
#include "sArchiveManager.h"
#include "sEventManager.h"
#include "sGame.h"
#include "uDDOActorModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uDDOActorModelEm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDDOActorModelEm::MyDTI uDDOActorModelEm::DTI("uDDOActorModelEm", &::uDDOActorModel::DTI, 9744ul, 0u, 0u);

MtObject* uDDOActorModelEm::MyDTI::newInstance() const {
    return new (16u) uDDOActorModelEm;
}

uDDOActorModelEm::~uDDOActorModelEm() {
    if (mpDDOMontage == nullptr) {
        return;
    }
    mpDDOMontage->release();
    mpDDOMontage = nullptr;
}

void uDDOActorModelEm::setup() {
    this->uDDOActorModel::setup();
    initEnemy();
}

void uDDOActorModelEm::initEnemy() {
    cEventParam* param = sEventManager::getInstance()->getExecEventParam();
    MT_CHAR name[12];
    snprintf(name, 12ul, "EM%06d", static_cast<int>(mEnemyId));
    if (param == nullptr) {
        cResource* t3 = sArchiveManager::getInstance()->createRes(name, "RES_ID_MODEL", 1u, false);
        if (t3 != nullptr) {
            setModel(static_cast<rModel*>(t3));
            t3->release();
        }
    } else {
        MT_CHAR eventRes[12];
        snprintf(eventRes, 12ul, "st%04dev%03d", sGame::getInstance()->getStageNo(), param->mEvNo);
        MT_CHAR enemyRes[20];
        snprintf(enemyRes, 20ul, "RES_ID_MOD_EM%06d", static_cast<int>(mEnemyId));
        cResource* t2 = sArchiveManager::getInstance()->createRes(eventRes, enemyRes, 1u, false);
        if (t2 == nullptr) {
            cResource* t3 = sArchiveManager::getInstance()->createRes(name, "RES_ID_MODEL", 1u, false);
            if (t3 != nullptr) {
                setModel(static_cast<rModel*>(t3));
                t3->release();
            }
        } else {
            setModel(static_cast<rModel*>(t2));
            t2->release();
        }
    }
    cResource* t4 = sArchiveManager::getInstance()->createRes(name, "RES_ID_TINYCHAIN", 1u, false);
    if (t4 != nullptr) {
        cpComponent* t5 = mComponentMgr.getRootComponent()->find(cpTinyChain::DTI, true, true);
        if (t5 != nullptr) {
            static_cast<cpTinyChain*>(t5)->setCnsTinyChain(static_cast<uModel*>(this), static_cast<rCnsTinyChain*>(t4));
            t5->setActive(true);
        }
        t4->release();
    }
    cResource* t6 = sArchiveManager::getInstance()->createRes(name, "RES_ID_JOINTEX2", 1u, false);
    if (t6 != nullptr) {
        cpJointEx2* pJoint = static_cast<cpJointEx2*>(mComponentMgr.getRootComponent()->find(cpJointEx2::DTI, true, true));
        if (pJoint != nullptr) {
            pJoint->setResource(static_cast<rJointEx2*>(t6));
        }
        t6->release();
    }
}

void uDDOActorModelEm::createComponent() {
    cpTinyChain* pTinyChainComp = new (16u) cpTinyChain();
    if (pTinyChainComp != nullptr) {
        pTinyChainComp->setParent(getRootComponent());
        pTinyChainComp->setOwner(this);
        mpTinyChain = pTinyChainComp;
    }
    cpSoftBody* pSoftBody = new (16u) cpSoftBody();
    if (pSoftBody != nullptr) {
        pSoftBody->setOwner(this);
        pSoftBody->setParent(getRootComponent());
        mpSoftBody = pSoftBody;
    }
}

void uDDOActorModelEm::move() {
    uDDOActorModel::move();
    if (mpSoftBody != nullptr && mpSoftBody->getSoftBodyResource() != mprDeformWeightMap) {
        mprDeformWeightMap = mpSoftBody->getSoftBodyResource();
        mpSoftBody->setSoftBody(this, mprDeformWeightMap, 1);
    }
    if (mSoftBodyPause != mSoftBodyPauseOld) {
        pauseEquipSoftBody(mSoftBodyPause);
    }
    mSoftBodyPauseOld = mSoftBodyPause;
    if (mpTinyChain != nullptr) {
        if (mChainActiveOld != mChainActive) {
            mpTinyChain->setActive(mChainActive);
        }
    }
    mChainActiveOld = mChainActive;
}

void uDDOActorModelEm::draw(cDraw* pDraw) {
    if (mpSoftBody != nullptr) {
        if (mpSoftBody->isSoftBodyDraw()) {
            mpSoftBody->draw(pDraw);
        } else {
            this->uDDOActorModel::draw(pDraw);
        }
    } else {
        this->uDDOActorModel::draw(pDraw);
    }
}

void uDDOActorModelEm::createProperty(MtPropertyList& s) {
    this->uDDOActorModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mEnemyId", reinterpret_cast<MT_MFUNC>(&::uDDOActorModelEm::getEnemyId), reinterpret_cast<MT_MFUNC>(&::uDDOActorModelEm::setEnemyId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mMontageId", reinterpret_cast<MT_MFUNC>(&::uDDOActorModelEm::getMontageId), reinterpret_cast<MT_MFUNC>(&::uDDOActorModelEm::setMontageId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpDDOMontage", "resource", reinterpret_cast<MT_MFUNC>(&::uDDOActorModelEm::getDDOMontage), reinterpret_cast<MT_MFUNC>(&::uDDOActorModelEm::setDDOMontage), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpSoftBody", reinterpret_cast<MtObject* *>(&mpSoftBody), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSoftBodyPause", &mSoftBodyPause, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChainActive", &mChainActive, 0u, 0u);
}

static auto ddon_emit_0x01ad4560 __attribute__((used)) = &uDDOActorModelEm::getEnemyId;

void uDDOActorModelEm::setEnemyId(u32 id) {
    mEnemyId = id;
}

static auto ddon_emit_0x01ad4570 __attribute__((used)) = &uDDOActorModelEm::getMontageId;

void uDDOActorModelEm::setMontageId(s32 id) {
    if (mpDDOMontage == nullptr) {
        return;
    }
    if (mMontageId == id) {
        return;
    }
    mMontageId = id;
    if (id > -1) {
        mpDDOMontage->applyMontage(static_cast<uModel*>(this), static_cast<u32>(id), rDDOModelMontageEm::PARTS_SET, true);
    } else {
        mPartsDisp[14] = 0xFFFFFFFF;
        mPartsDisp[15] = 0xFFFFFFFF;
        mPartsDisp[12] = 0xFFFFFFFF;
        mPartsDisp[13] = 0xFFFFFFFF;
        mPartsDisp[10] = 0xFFFFFFFF;
        mPartsDisp[11] = 0xFFFFFFFF;
        mPartsDisp[8] = 0xFFFFFFFF;
        mPartsDisp[9] = 0xFFFFFFFF;
        mPartsDisp[6] = 0xFFFFFFFF;
        mPartsDisp[7] = 0xFFFFFFFF;
        mPartsDisp[4] = 0xFFFFFFFF;
        mPartsDisp[5] = 0xFFFFFFFF;
        mPartsDisp[2] = 0xFFFFFFFF;
        mPartsDisp[3] = 0xFFFFFFFF;
        mPartsDisp[0] = 0xFFFFFFFF;
        mPartsDisp[1] = 0xFFFFFFFF;
    }
}

static auto ddon_emit_0x01ad4580 __attribute__((used)) = &uDDOActorModelEm::getDDOMontage;

void uDDOActorModelEm::setDDOMontage(rDDOModelMontageEm* pRes) {
    if (pRes == mpDDOMontage) {
        return;
    }
    if (mpDDOMontage != nullptr) {
        mpDDOMontage->release();
        mpDDOMontage = nullptr;
    }
    mpDDOMontage = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

const MtDTI& uDDOActorModelEm::getDTI() const {
    return uDDOActorModelEm::DTI;
}

