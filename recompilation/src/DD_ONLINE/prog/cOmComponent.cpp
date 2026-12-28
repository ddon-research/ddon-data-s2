// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cOmComponent.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "cComponentManager.h"
#include "cEfcHandle.h"
#include "cGUIExtNetMgr.h"
#include "cNetGameServer.h"
#include "cObjHitCache.h"
#include "cOmControl.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpCatchCtrl.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpHeadCtrl.h"
#include "cpLayout.h"
#include "cpMotionSe.h"
#include "cpNpc.h"
#include "cpObjCollision.h"
#include "cpOmBlink.h"
#include "cpOmComponent.h"
#include "cpOmDropItem.h"
#include "cpOmGather.h"
#include "cpOmOutPost.h"
#include "cpOmPRT.h"
#include "cpRigidBody.h"
#include "cpRootComponent.h"
#include "cpSoftBody.h"
#include "cpTalk.h"
#include "cpTransparencyCtrl.h"
#include "cpUIOnHead.h"
#include "rCaughtInfoParam.h"
#include "../../XFramework/rDeformWeightMap.h"
#include "rEffectProvider.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rMotionList.h"
#include "rObjCollision.h"
#include "rOmParam.h"
#include "rSoundMotionSe.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#include "uPlayer.h"
#include "uSoundGenerator.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cOmComponent::cOmComponent() {
    mIsCallSe = false;
    mRno = 0u;
    mOmType = 0u;
    mUseComponent = 0u;
    mpOmModel = nullptr;
    mpOmControl = nullptr;
    memset(mphEfc, 0, sizeof(mphEfc));
    mbHit = false;
    mEnduranceHit = false;
    mpSoundRequest = nullptr;
    mpuCatchOld = nullptr;
    mbSlave = false;
    mSyncValue = 0u;
    mbReqKill = false;
}

cOmComponent::~cOmComponent() {
    for (u32 fcnt = 0; fcnt != 16; fcnt = fcnt + 1u) {
        if (mphEfc[fcnt] != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mphEfc[fcnt], 4u);
            mphEfc[fcnt] = nullptr;
        }
    }
}

void cOmComponent::finishFx(s32 index, uOmModel* puom) {
    if (puom == nullptr) {
        return;
    }
    if (index > -1) {
        if (static_cast<unsigned int>(index) <= 15) {
            if (puom->mOmComp.mphEfc[index] != nullptr) {
                static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(puom->mOmComp.mphEfc[index], 1u);
                puom->mOmComp.mphEfc[index] = nullptr;
            }
        }
    }
}

void cOmComponent::setEffect(s32 index, uOmModel* puom) {
    if (puom == nullptr || index < 0 || static_cast<u32>(index) > 15u) {
        return;
    }
    cpEffectProvider* pe = static_cast<cpEffectProvider*>(puom->getRootComponent()->find(cpEffectProvider::DTI, true, true));
    if (pe == nullptr) {
        return;
    }
    
    sEffectExt::EfcParam param;
    param.setParent(puom, -1);
    rEffectProvider* pr = pe->getResource(cpEffectProvider::EPV_TYPE_COMMON);
    if (puom->mOmComp.mphEfc[index] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(puom->mOmComp.mphEfc[index], 1u);
        puom->mOmComp.mphEfc[index] = nullptr;
    }
    puom->mOmComp.mphEfc[index] = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pr, index, 0, param, puom);
    if (puom->mOmComp.mpOmControl != nullptr && puom->mOmComp.mpOmControl->mpOmParam != nullptr) {
        const cOmParam* pParam = puom->mOmComp.mpOmControl->mpOmParam;
        for (u32 fcnt = 0u; fcnt < 4u; ++fcnt) {
            if (pParam->mFxIndex[fcnt] == index) {
                s32 seIndex = pParam->mSeIndex[fcnt];
                if (seIndex >= 0) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(
                        puom->mOmComp.mpSoundRequest, seIndex, reinterpret_cast<uintptr>(puom), puom->getWorldPos(), 0u, nullptr, nullptr);
                }
                break;
            }
        }
    }
}

void cOmComponent::initEffectProvider(uOmModel* puom, rEffectProvider* pRes) {
    if (pRes == nullptr) {
        return;
    }
    cpEffectProvider* p_epv = static_cast<cpEffectProvider*>(puom->getRootComponent()->find(cpEffectProvider::DTI, true, true));
    if (p_epv == nullptr) {
        return;
    }
    p_epv->setResource(pRes, cpEffectProvider::EPV_TYPE_COMMON);
    if (mpOmControl == nullptr) {
        return;
    }
    if (mpOmControl->mpOmParam == nullptr) {
        return;
    }
    if (mpOmControl->mLot.mbEnableSyncLight) {
        finishFx(4, puom);
        setEffect(4, puom);
    } else {
        finishFx(1, puom);
        if (mpOmControl->mLot.mbOffAutoEFF) {
            return;
        }
        if (!mpOmControl->mLot.mbOffOnlyAutoEFF) {
            u32 gimmick = 0;
            switch (mpOmControl->getOmID()) {
                case 510441:
                case 510442:
                case 510443:
                case 510444:
                case 510445:
                case 510446:
                case 510447:
                case 510448:
                case 510470:
                case 510471:
                    gimmick = mpOmControl->mPacket.getGimmick();
                    break;
            }
            if (gimmick == 0) {
                setEffect(1, puom);
            }
            return;
        }
    }
    if (mpOmControl->mpOmParam->isReqSeFlag(1)) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(puom->mOmComp.mpSoundRequest, 1, reinterpret_cast<uintptr>(puom), puom->getPos(), 0, nullptr, nullptr);
        mIsCallSe = true;
    }
}

void cOmComponent::initObjCollision(uOmModel* puom, rObjCollision* pRes) {
    eraseObjCollision(puom);
    if (puom == nullptr || pRes == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    cpObjCollisionBase* p_comp = static_cast<cpObjCollisionBase*>(puom->getRootComponent()->find(cpObjCollisionBase::DTI, true, true));
    if (p_comp == nullptr) {
        return;
    }
    p_comp->setResource(pRes, 0);
    switch (pctrl->mOmID) {
    case 508000:
    case 508020:
    case 508030:
    case 508031:
    case 508040:
    case 508041:
    case 508042:
    case 508043:
    case 508161:
        return;
    default:
        break;
    }
    if (mUseComponent & 0x40) {
        return;
    }
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        switch (pctrl->mOmID) {
        case 522240:
            return;
        case 610000:
            p_comp->createNodeFromIndex(0, 1, false, -1);
            p_comp->createNodeFromIndex(0, 2, false, -1);
            p_comp->setHitGroup(4);
            p_comp->setPushGroup(2);
            return;
        default:
            break;
        }
    } else {
        const cOmParam* pparam = sOmManager::getInstance()->findOmParam(pctrl->mOmID);
        if (pparam != nullptr && pparam->mbAtk) {
            p_comp->setHitGroup(5);
            switch (pctrl->mOmID) {
            case 522232:
            case 522233:
            case 522234:
            case 522235:
            case 522236:
            case 522680:
            case 522681:
            case 523000:
                p_comp->setPushGroup(3);
                break;
            default:
                p_comp->setPushGroup(0);
                break;
            }
            return;
        }
        switch (pctrl->mOmID) {
        case 522240:
            return;
        case 610000:
            p_comp->createNodeFromIndex(0, 1, false, -1);
            p_comp->createNodeFromIndex(0, 2, false, -1);
            p_comp->setHitGroup(4);
            p_comp->setPushGroup(2);
            return;
        case 522200:
            p_comp->createNodeFromIndex(0, 0, false, -1);
            p_comp->setHitGroup(6);
            p_comp->setPushGroup(0);
            return;
        case 522201:
            p_comp->createNodeFromIndex(0, 0, false, -1);
            p_comp->createNodeFromIndex(0, 3, false, -1);
            p_comp->setHitGroup(6);
            p_comp->setPushGroup(2);
            return;
        case 513020:
        case 513021:
        case 513022:
            p_comp->createNode(0, 0, -1, -1);
            p_comp->setHitGroup(6);
            p_comp->setPushGroup(0);
            return;
        case 507210:
        case 507211:
        case 522220:
        case 522221:
        case 522222:
        case 522223:
            p_comp->createNodeFromIndex(0, 0, false, -1);
            p_comp->setHitGroup(5);
            p_comp->setPushGroup(0);
            return;
        case 522230:
        case 522231:
        case 522630:
            p_comp->createNodeFromIndex(0, 0, false, -1);
            p_comp->setHitGroup(5);
            p_comp->setPushGroup(0);
            return;
        case 502865:
        case 502866:
        case 502867:
        case 502900:
        case 502901:
        case 507050:
        case 507060:
        case 507070:
        case 507090:
        case 507130:
        case 507131:
        case 507132:
        case 507142:
        case 507222:
            if (!pctrl->mLot.mbOffAutoEFF) {
                p_comp->createNodeFromIndex(0, 0, false, -1);
                p_comp->setHitGroup(5);
                p_comp->setPushGroup(0);
                return;
            }
            break;
        case 508001:
            if (!pctrl->mLot.mbOffAutoEFF) {
                p_comp->createNodeFromIndex(0, 0, false, -1);
                p_comp->setHitGroup(5);
                p_comp->setPushGroup(0);
                return;
            }
            break;
        case 508002:
            if (!pctrl->mLot.mbOffAutoEFF) {
                p_comp->createNodeFromIndex(0, 0, false, -1);
                p_comp->setHitGroup(5);
                p_comp->setPushGroup(0);
                return;
            }
            break;
        default:
            break;
        }
    }
    p_comp->createNode(0, 0, -1, -1);
    p_comp->setHitGroup(4);
    p_comp->setPushGroup(0);
}

void cOmComponent::eraseObjCollision(uOmModel* puom) {
    if (puom == nullptr) {
        return;
    }
    cpComponent* t0 = puom->mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true);
    if (t0 == nullptr) {
        return;
    }
    static_cast<cpObjCollisionBase*>(t0)->setResource(static_cast<rObjCollision*>(nullptr), 0u);
    static_cast<cpObjCollisionBase*>(t0)->killNodeAll();
}

bool cOmComponent::isOnFlag(u32 flag) {
    if (((flag >> 8) & 4u) != 0) {
        if ((mpOmControl != nullptr) && (mpOmControl->mOmID == 522157)) {
            return true;
        }
    }
    return (flag & mUseComponent) != 0;
}

void cOmComponent::killNodeAll(uOmModel* puom) {
    if (puom == nullptr) {
        return;
    }
    cpObjCollisionBase* p_comp = static_cast<cpObjCollisionBase*>(puom->mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true));
    if (p_comp == nullptr) {
        return;
    }
    p_comp->killNodeAll();
}

void cOmComponent::initMotionSe(uOmModel* puom, const cOmParam* pParam) {
    if (puom == nullptr) {
        return;
    }
    cpComponent* t0 = puom->mComponentMgr.getRootComponent()->find(cpMotionSe::DTI, true, true);
    if (t0 == nullptr) {
        return;
    }
    cResource* t1 = sArchiveManager::getInstance()->createRes(pParam->mrSoundMotionSe.getResId(), 1u, false);
    if (t1 != nullptr) {
        static_cast<cpMotionSe*>(t0)->setMotionSe(static_cast<rSoundMotionSe*>(t1));
        t1->release();
        cResource* t2 = sArchiveManager::getInstance()->createRes(pParam->mrSoundRequest.getResId(), 1u, false);
        if (t2 != nullptr) {
            static_cast<cpMotionSe*>(t0)->setRequest(static_cast<rSoundRequest*>(t2), 0u);
            t2->release();
        }
    } else {
        cResource* t2 = sArchiveManager::getInstance()->createRes(pParam->mrSoundRequest.getResId(), 1u, false);
        if (t2 != nullptr) {
            static_cast<cpMotionSe*>(t0)->setRequest(static_cast<rSoundRequest*>(t2), 0u);
            t2->release();
        }
    }
}

void cOmComponent::updateEfcHandle() {
    for (u32 fcnt = 0; fcnt != 16; fcnt = fcnt + 1u) {
        if (mphEfc[fcnt] != nullptr) {
            if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mphEfc[fcnt])) {
                mphEfc[fcnt]->mpOwner = nullptr;
                mphEfc[fcnt] = nullptr;
            }
        }
    }
}

void cOmComponent::keyOffSe() {
    if (mpOmModel == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(mpSoundRequest, 1u, reinterpret_cast<const uintptr>(mpOmModel), sSoundExt::SE_SEARCH_KEY_ALL);
}

void cOmComponent::loopSeControl(uBaseModel* pum) {
    if (mpSoundRequest == nullptr || pum == nullptr) {
        return;
    }
    if (mpOmControl == nullptr) {
        return;
    }
    if (mpOmControl->mLot.mbOffAutoEFF) {
        return;
    }
    if (mpOmControl->mpOmParam == nullptr) {
        return;
    }
    if ((mpOmControl->mpOmParam->mUseComponent & 1) != 0 && mpOmControl->mLot.mListStat == 0xff) {
        return;
    }
    if (mpOmControl->mpOmParam->isReqSeFlag(1)) {
        uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
        f32 limit = mpOmControl->mpOmParam->mOffSeLength;
        limit *= limit;
        limit *= 10000.0f;
        if (pPl != nullptr) {
            f32 len = (pPl->getWorldPos() - pum->getWorldPos()).lengthSq();
            if (!mIsCallSe && limit > len) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRequest, 1, reinterpret_cast<uintptr>(pum), pum->getWorldPos(), 0, nullptr, nullptr);
                mIsCallSe = true;
            } else if (mIsCallSe && len > limit) {
                static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(mpSoundRequest, 1, reinterpret_cast<uintptr>(pum), sSoundExt::SE_SEARCH_KEY_ALL);
                mIsCallSe = false;
            }
        }
    }
}

__attribute__((weak)) void cOmComponent::setup(uBaseModel* pum) {
    DDON_STUB("cOmComponent::setup")
    /* stub */
}

void cOmComponent::reqKill() {
    mbReqKill = true;
    if (mpOmModel == nullptr) {
        return;
    }
    cpTransparencyCtrl* pCtrl = static_cast<cpTransparencyCtrl*>(mpOmModel->mComponentMgr.getRootComponent()->find(cpTransparencyCtrl::DTI, true, true));
    if (pCtrl == nullptr) {
        return;
    }
    pCtrl->startChangeTrp(1.0f, 0.0f, 15.0f);
}

void cOmComponent::updatePtr() {
    if (mpuCatchOld != nullptr) {
        if (!mpuCatchOld->isEnable()) {
            mpuCatchOld = nullptr;
        }
    }
    if (mpOmControl != nullptr) {
        if (mpOmControl->mRnoState != cOmControl::RNO_STATE_ENABLE) {
            mpOmControl = nullptr;
            return;
        }
        uBaseModel*& t1 = mpOmControl->mpuModel;
        if (t1 != nullptr) {
            if (!t1->isEnable()) {
                t1 = nullptr;
            }
        }
        uOmSimple*& t2 = mpOmControl->mpuModel2;
        if (t2 != nullptr) {
            if (!t2->isEnable()) {
                t2 = nullptr;
            }
        }
        uSoundGenerator*& t3 = mpOmControl->mpuSndGen;
        if (t3 != nullptr) {
            if (!t3->isEnable()) {
                t3 = nullptr;
            }
        }
    }
}

void cOmComponent::move(uBaseModel* pum) {
    if (pum == nullptr) {
        return;
    }
    loopSeControl(pum);
    if (!mbReqKill) {
        return;
    }
    cpTransparencyCtrl* pCtrl = static_cast<cpTransparencyCtrl*>(mpOmModel->mComponentMgr.getRootComponent()->find(cpTransparencyCtrl::DTI, true, true));
    if (pCtrl != nullptr) {
        if (!pCtrl->mIsActive) {
            mpOmModel->kill();
        }
    } else {
        mpOmModel->kill();
    }
}

void cOmComponent::kill(uBaseModel* pum) {
    if (mpOmModel != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(
            mpSoundRequest, 1u, reinterpret_cast<const uintptr>(mpOmModel), sSoundExt::SE_SEARCH_KEY_ALL);
    }
    if (mpSoundRequest != nullptr) {
        mpSoundRequest->release();
        mpSoundRequest = nullptr;
    }
    
    if (mOmType != 1u) {
        return;
    }
    uOmModel* puom = static_cast<uOmModel*>(pum);
    if (puom == nullptr) {
        return;
    }
    puom->setMotionList(nullptr, 0u);
    cpObjCollisionBase* t1 = static_cast<cpObjCollisionBase*>(
        puom->mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true));
    if (t1 != nullptr) {
        t1->setResource(static_cast<rObjCollision*>(nullptr), 0u);
        t1->killNodeAll();
    }
    if (puom->mOmComp.mphEfc[1] != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(puom->mOmComp.mphEfc[1], 1u);
        puom->mOmComp.mphEfc[1] = nullptr;
    }
}

__attribute__((weak)) void cOmComponent::createComponent(cpComponent* pRootCP, MtObject* pOwner, u32 questNo) {
    DDON_STUB("cOmComponent::createComponent")
    /* stub */
}

