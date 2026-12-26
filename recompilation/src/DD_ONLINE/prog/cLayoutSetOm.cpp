// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cLayoutSetOm.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "Protocol/PacketData/Stage.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cLayoutSet.h"
#include "cNetGameServer.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "cSetInfoCoord.h"
#include "cSetInfoOm.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "rLayout.h"
#include "rLayoutGroupParam.h"
#include "rOmParam.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sWorldOffset.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uPlayer.h"
#include "uStageParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cLayoutSetOm::getDTI() const {
    return cLayoutSetOm::DTI;
}

void* cLayoutSetOm::operator new(size_t sz, u32 align) {
    return cLayoutSetOm::getAllocator()->memAlloc(sz, align, cLayoutSetOm::DTI.getID());
}

cLayoutSetOm::cLayoutSetOm() {
    mLotType = rLayout::TYPE_SCR;
}

cLayoutSetOm::~cLayoutSetOm() {
    kill();
}

void cLayoutSetOm::setup() {
    if (sArea::getInstance() != nullptr && static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
        for (u32 i = 0; i < mpRsrc->getSetInfoNum(); i++) {
            rLayout::SetInfo* psi = mpRsrc->getSetInfo(i);
            if (psi != nullptr) {
                cSetInfoCoord* psio = static_cast<cSetInfoCoord*>(psi->mpInfo);
                if (psio != nullptr) {
                    if (psio->mTblIndex < 0) {
                        MtVector3 pos = sWorldOffset::getInstance()->getOffsetPos(MtVector3(psio->mPosition));
                        psio->mTblIndex = static_cast<sAreaExt*>(sArea::getInstance())->getStageAreaNo(pos);
                    }
                }
            }
        }
    }
    cLayoutSet::setup();
}

void cLayoutSetOm::move() {
    this->cLayoutSet::move();
}

void cLayoutSetOm::finish() {
    deleteAllUnit();
}

void cLayoutSetOm::splitKillSub() {
}

void cLayoutSetOm::createProperty(MtPropertyList& s) {
}

MtObject* cLayoutSetOm::setLayoutUnit(rLayout* pLayout, u32 no, bool isForceSet, u32 mode) {
    if (pLayout != nullptr) {
        if ((getGroupParam() != nullptr) && (getGroupParam()->mKillAreaType == cGroupParam::KILL_AREA_ALL)) {
            return setLayoutUnitClient(pLayout, no, isForceSet, mode);
        }
        return setLayoutUnitSever(pLayout, no, false, mode);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) MtObject* cLayoutSetOm::setLayoutUnitClient(rLayout* pLayout, u32 no, bool isForceSet, u32 mode) {
    DDON_STUB("cLayoutSetOm::setLayoutUnitClient")
    return nullptr;
}

__attribute__((weak)) MtObject* cLayoutSetOm::setLayoutUnitSever(rLayout* pLayout, u32 no, bool isForceSet, u32 mode) {
    DDON_STUB("cLayoutSetOm::setLayoutUnitSever")
    return nullptr;
}

bool cLayoutSetOm::deleteAllUnit() {
    bool ret = false;
    for (u32 i = 0; i < mUnitArray.length(); i++) {
        cOmControl* pOmControl = static_cast<cOmControl*>(mUnitArray[i]);
        if (pOmControl != nullptr) {
            sOmManager::getInstance()->releaseOmCtrl(pOmControl);
            ret = true;
        }
    }
    return ret;
}

void cLayoutSetOm::deleteUnit(MtObject* pObj) {
    const MtDTI& t0 = pObj->getDTI();
    MT_CTSTR v0_1 = cOmControl::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            sOmManager::getInstance()->releaseOmCtrl(static_cast<cOmControl*>(pObj));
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

__attribute__((weak)) void cLayoutSetOm::updateUnitPtrArray(bool isErase) {
    DDON_STUB("cLayoutSetOm::updateUnitPtrArray")
    /* stub */
}

bool cLayoutSetOm::canSetUnit() const {
    if (mLotType == rLayout::TYPE_PLAN) {
        cGroupParam* t0 = getGroupParam();
        if (t0 != nullptr) {
            if (t0->mKillAreaType != cGroupParam::KILL_AREA_ALL) {
                uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
                if (pPl != nullptr) {
                    MtVector3 frame72(sWorldOffset::getInstance()->getRealPos(pPl->getWorldPos()));
                    if (t0->isKillAreaInside(frame72)) {
                        return this->cLayoutSet::canSetUnit();
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return this->cLayoutSet::canSetUnit();
            }
        } else {
            return this->cLayoutSet::canSetUnit();
        }
    } else {
        return this->cLayoutSet::canSetUnit();
    }
}

bool cLayoutSetOm::isUseUnitData() const {
    return false;
}

bool cLayoutSetOm::isLoadAreaChangeSet() const {
    return true;
}

void cLayoutSetOm::moveSetUnit() {
    if (mpRsrc == nullptr) {
        return;
    }
    if (mpRsrc->isUsage()) {
        if (canSetUnit()) {
            if (mpGroupParam != nullptr) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
                    if (getGroupParam()->mKillAreaType != cGroupParam::KILL_AREA_ALL) {
                        moveSetUnitSever();
                    } else {
                        moveSetUnitClient();
                    }
                } else {
                    moveSetUnitClient();
                }
            }
        }
    }
}

__attribute__((weak)) void cLayoutSetOm::moveSetUnitClient() {
    DDON_STUB("cLayoutSetOm::moveSetUnitClient")
    /* stub */
}

__attribute__((weak)) void cLayoutSetOm::moveSetUnitSever() {
    DDON_STUB("cLayoutSetOm::moveSetUnitSever")
    /* stub */
}

cOmControl* cLayoutSetOm::createUnitOm(const rLayout::SetInfo* psi) {
    cSetInfoCoord* psic = static_cast<cSetInfoCoord*>(psi->mpInfo);
    if (psic == nullptr) {
        return nullptr;
    }
    if (psic->mUnitID == 522500 || psic->mUnitID == 522650) {
        return nullptr;
    }
    cOmParam* pOmParam = sOmManager::getInstance()->findOmParam(psic->mUnitID);
    if (pOmParam == nullptr) {
        return nullptr;
    }
    if (psic->isKindOf(cSetInfoOm::DTI)) {
        cSetInfoOm* psio = static_cast<cSetInfoOm*>(psic);
        if (psio->mAreaReleaseNo != 0) {
            if (sQuestManagerExt::getInstance()->isAreaRelease(psio->mAreaReleaseNo)) {
                if (psio->mAreaReleaseOFF) {
                    return nullptr;
                }
            } else {
                if (psio->mAreaReleaseON) {
                    return nullptr;
                }
            }
        }
    }
    nLayout::U_KIND kind = nLayout::U_OM;
    if (mLotType == rLayout::TYPE_SCR) {
        kind = nLayout::U_OM_SCR;
    }
    u32 inner_id = (psi->mID >> 5) & 0x1f;
    nLayout::stUniqueID uniqueId(nLayout::createUniqueID(kind, mLayoutID.mGroup, psi->mID, inner_id, sGame::getInstance()->getStageNo()));
    if (pOmParam->mUseComponent & 0x800) {
        s32 encountArea = -1;
        if (getGroupParam()->mKillAreaType != cGroupParam::KILL_AREA_ALL) {
            encountArea = getGroupParam()->getGroup();
        }
        // workaround
        cContextInstance* pInst = reinterpret_cast<cContextInstance*>(sContextManager::getInstance()->searchContextOm(uniqueId.mUniqueId));
        if (pInst == nullptr) {
            sContextManager::getInstance()->requestCreateContextInst(11, uniqueId.mUniqueId, encountArea);
            return nullptr;
        }
        uControl* pCtrl = sSetManager::getInstance()->createControlInstance(48, uniqueId.mUniqueId, getGroupParam()->getGroup());
        if (pCtrl != nullptr) {
            pCtrl->setContextInst(pInst);
            MtVector3 pos = sWorldOffset::getInstance()->getOffsetPos(MtVector3(psic->mPosition));
            pCtrl->setSetPos(pos);
            pCtrl->setSetDir(psic->mAngle.y);
        }
    }
    MtVector3 pos(psic->mPosition);
    if (getGroupParam()->isParts()) {
                    pos += getGroupParam()->getPartsOffset();
    }
    MtQuaternion quat;
    MtMatrix mat;
    mat.setRotateZXY(MtVector3(psic->mAngle));
    quat.setRotationMatrix(mat);
    if (quat.w < 0.0f) {
        quat *= -1.0f;
    }
    cOmControl* pCtrl = sOmManager::getInstance()->createOmCtrl(psic->mUnitID, false, 0, -1);
    if (pCtrl == nullptr) {
        return nullptr;
    }
    pCtrl->mLot.mOmID = psic->mUnitID;
    pCtrl->mLot.mPos = pos;
    pCtrl->mLot.mQuat = quat;
    pCtrl->mLot.mScale = psic->mScale;
    pCtrl->mLot.mLayoutId = mLayoutID;
    pCtrl->mLot.mSetNo = psi->mID;
    pCtrl->mLot.mpGroupParam = getGroupParam();
    pCtrl->mLot.mSplitId = mSplitID;
    pCtrl->mLot.mUniqueId = uniqueId.mUniqueId;
    if (psic->isKindOf(cSetInfoOm::DTI)) {
        cSetInfoOm* psio = static_cast<cSetInfoOm*>(psic);
        psio->applyParam(pCtrl->mLot);
    }
    uStagePartsCtrl* pPartsCtrl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStagePartsCtrl();
    if (pPartsCtrl != nullptr) {
        pCtrl->mFloorGroupNo = pPartsCtrl->getPartsGroupNo(pos);
    }
    pCtrl->initLot();
    return pCtrl;
}

inline cLayoutSetOm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLayoutSetOm::MyDTI cLayoutSetOm::DTI("cLayoutSetOm", &::cLayoutSet::DTI, 136ul, 0u, 0u);

MtObject* cLayoutSetOm::MyDTI::newInstance() const {
    return new (16u) cLayoutSetOm;
}

