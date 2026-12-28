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

inline cLayoutSetOm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLayoutSetOm::MyDTI cLayoutSetOm::DTI("cLayoutSetOm", &::cLayoutSet::DTI, 136ul, 0u, 0u);

MtObject* cLayoutSetOm::MyDTI::newInstance() const {
    return new (16u) cLayoutSetOm;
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

void cLayoutSetOm::createProperty(MtPropertyList& s) {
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

void cLayoutSetOm::moveSetUnitClient() {
    if (sSetManager::getInstance()->isLayoutBurst() && !sSetManager::getInstance()->mIsSetWaitOffRequest) {
        if ((mLayoutID.mGroup & 31) != (sSetManager::getInstance()->mSetCount & 31)) {
            return;
        }
    }
    for (u32 i = 0; i < getUnitArray().length(); i++) {
        if (getUnitArray()[i] == nullptr && isUnitDataEmpty(i)) {
            getUnitArray()[i] = setLayoutUnitClient(mpRsrc, i, false, 0);
            if (getUnitArray()[i] != nullptr) {
                mIsDeleted = false;
            }
        }
    }
    if (isUpdateArea()) {
        for (u32 i = 0; i < getUnitArray().length(); i++) {
            if (getUnitArray()[i] != nullptr) {
                rLayout::SetInfo* psi = mpRsrc->getSetInfo(i);
                if (psi != nullptr) {
                    cSetInfoCoord* psic = static_cast<cSetInfoCoord*>(psi->mpInfo);
                    if (psic != nullptr && !isSplitSbc(psic->mTblIndex)) {
                        if (static_cast<sAreaExt*>(sArea::getInstance())->isLestaniaStage() || mSplitID.mSplitID != 0 || !sSetManager::getInstance()->mIsSetPersistentEvenIfNoSbc) {
                            deleteUnit(getUnitArray()[i]);
                        }
                    }
                }
            }
        }
    }
}

void cLayoutSetOm::moveSetUnitSever() {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        return;
    }
    if (!sGame::getInstance()->isParty()) {
        return;
    }
    cGroupParam* pGP = getGroupParam();
    if (pGP == nullptr) {
        return;
    }
    if (!pGP->isRequestList()) {
        CDataStageLayoutID layoutId = nLayout::createStageLayoutId(sGame::getInstance()->getStageNo(), pGP->getLayer(), pGP->getGroup());
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getItemSetList(layoutId)) {
            pGP->setRequestList(true);
        }
        return;
    }
    if (!pGP->isSetupList()) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[cNetGameServer::COM_GET_ITEM_SET_LIST] == sNetworkExt::NET_STAT_ERROR) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog();
        }
        return;
    }
    for (u32 i = 0; i < mUnitArray.length(); i++) {
        if (mUnitArray[i] != nullptr) {
            continue;
        }
        if (!isUnitDataEmpty(i)) {
            continue;
        }
        rLayout::SetInfo* psi = mpRsrc->getSetInfo(i);
        if (psi == nullptr) {
            continue;
        }
        cSetInfoCoord* psic = static_cast<cSetInfoCoord*>(psi->mpInfo);
        if (psic == nullptr) {
            continue;
        }
        if (psic->getAreaHitNo() >= 0) {
            u32 areaHitNoBit = 1u << psic->getAreaHitNo();
            if ((getAreaHitBit() & areaHitNoBit) != 0) {
                mUnitArray[i] = setLayoutUnitSever(mpRsrc, i, false, 0);
            }
        } else {
            mUnitArray[i] = setLayoutUnitSever(mpRsrc, i, false, 0);
        }
        if (mUnitArray[i] != nullptr) {
            mIsDeleted = false;
        }
    }
}

MtObject* cLayoutSetOm::setLayoutUnitClient(rLayout* pLayout, u32 no, bool isForceSet, u32 mode) {
    rLayout::SetInfo* psi = pLayout->getSetInfo(no);
    if (!psi) {
        return nullptr;
    }
    if (!sSetManager::getInstance()->isLayoutBurst() && !isForceSet) {
        if (!sSetManager::getInstance()->mIsSetWaitOffRequest) {
            const u32 stageSetCount = sSetManager::getInstance()->getSetCount() & 31;
            if (mLayoutID.mGroup & 1) {
                if (stageSetCount != (static_cast<u32>(psi->mID) & 31)) {
                    return nullptr;
                }
            } else {
                if (stageSetCount != ((static_cast<u32>(psi->mID) & 31) ^ 31)) {
                    return nullptr;
                }
            }
        }
    }
    cSetInfoCoord* psic = static_cast<cSetInfoCoord*>(psi->mpInfo);
    if (!psic) {
        return nullptr;
    }
    if (!isSplitSbc(psic->mTblIndex)) {
        if (mSplitID.mSplitID != 0 || !sSetManager::getInstance()->isSetPersistentEvenIfNoSbc()) {
            return nullptr;
        }
    }
    nLayout::U_KIND kind = nLayout::U_OM;
    if (mLotType == rLayout::TYPE_SCR) {
        kind = nLayout::U_OM_SCR;
    }
    u32 inner_id = (psi->mID >> 5) & 31;
    nLayout::stUniqueID uniqueId(nLayout::createUniqueID(kind, mLayoutID.mGroup, psi->mID, inner_id, sGame::getInstance()->getStageNo()));
    cOmControl* pCtrl = sOmManager::getInstance()->getOmCtrl(uniqueId.mUniqueId);
    if (pCtrl) {
        return pCtrl;
    }
    const cGroupParam* pGp = mpGroupParam;
    if (!pGp) {
        return nullptr;
    }
    MtVector3 pos = sWorldOffset::getInstance()->getOffsetPos(MtVector3(psic->mPosition));
    cOmParam* pOmParam = sOmManager::getInstance()->findOmParam(psic->mUnitID);
    if (!pOmParam || !pOmParam->chkVersion()) {
        return nullptr;
    }
    const cGroupParam* pGp2 = mpGroupParam;
    if (!pGp2) {
        return nullptr;
    }
    cOmControl* pCtrl2 = createUnitOm(psi);
    return pCtrl2;
}

MtObject* cLayoutSetOm::setLayoutUnitSever(rLayout* pLayout, u32 no, bool isForceSet, u32 mode) {
    rLayout::SetInfo* pSetInfoRes = pLayout->getSetInfo(no);
    if (pSetInfoRes == nullptr) {
        return nullptr;
    }
    cSetInfoCoord* pSetInfoCoord = static_cast<cSetInfoCoord*>(pSetInfoRes->mpInfo);
    if (pSetInfoCoord == nullptr) {
        return nullptr;
    }
    const s32 setInfoId = pSetInfoRes->mID;
    const s32 omUnitId = pSetInfoCoord->mUnitID;
    nLayout::U_KIND kind = nLayout::U_OM;
    if (mLotType == rLayout::TYPE_SCR) {
        kind = nLayout::U_OM_SCR;
    }
    u32 inner_id = (setInfoId >> 5) & 0x1f;
    nLayout::stUniqueID uniqueId(nLayout::createUniqueID(kind, mLayoutID.mGroup, setInfoId, inner_id, sGame::getInstance()->getStageNo()));
    cOmControl* pCtrl = sOmManager::getInstance()->getOmCtrl(uniqueId.mUniqueId);
    if (pCtrl != nullptr) {
        return pCtrl;
    }
    cGroupParam* pGp = getGroupParam();
    if (pGp == nullptr) {
        return nullptr;
    }
    cGroupParam::OmSetInfo* posi = pGp->getOmSetInfo(setInfoId);
    if (posi == nullptr) {
        if (!pGp->isRequestList() || !pGp->isSetupList()) {
            return nullptr;
        }
        cOmParam* pparam = sOmManager::getInstance()->findOmParam(omUnitId);
        if (pparam == nullptr) {
            return nullptr;
        }
        if (!(pparam->mDetailBehavior & 0x10000) && pSetInfoCoord->mUnitID != 522640) {
            return nullptr;
        }
        if (pGp->getDriftType() == cGroupParam::OM_DRIFT_NONE) {
            if (pGp->mSetInfoList.length() != 0) {
                pGp->setDriftType(cGroupParam::OM_DRIFT_EXIST);
            } else {
                pGp->setDriftType(cGroupParam::OM_DRIFT_NOT_EXIST);
            }
        }
        switch (pGp->getDriftType()) {
        case cGroupParam::OM_DRIFT_EXIST:
            if (pparam->mDetailBehavior & 0x10000) {
                pGp->addOmSetInfo(setInfoId, 0);
            }
            break;
        case cGroupParam::OM_DRIFT_NOT_EXIST:
            if (pSetInfoCoord->mUnitID == 522640) {
                pGp->addOmSetInfo(setInfoId, 0);
            }
            break;
        default:
            break;
        }
        return nullptr;
    }
    cOmParam* pOmParam = sOmManager::getInstance()->findOmParam(omUnitId);
    if (pOmParam == nullptr) {
        return nullptr;
    }
    if (!pOmParam->chkVersion()) {
        return nullptr;
    }
    const cGroupParam* pGp2 = getGroupParam();
    if (pGp2 == nullptr) {
        return nullptr;
    }
    cOmControl* pCtrl2 = createUnitOm(pSetInfoRes);
    if (pCtrl2 == nullptr) {
        return nullptr;
    }
    pCtrl2->mLot.mListStat = posi->mStatus;
    pCtrl2->moveMapIcon();
    return pCtrl2;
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

void cLayoutSetOm::updateUnitPtrArray(bool isErase) {
    u32 i = 0;
    while (i < mUnitArray.length()) {
        cOmControl* pCtrl = static_cast<cOmControl*>(mUnitArray[i]);
        if (pCtrl != nullptr) {
            if (!pCtrl->isEnableCtrl()) {
                mUnitArray[i] = nullptr;
            }
        }
        if (isErase && mUnitArray[i] == nullptr) {
            mUnitArray.erase(i);
            continue;
        }
        i++;
    }
}

const MtDTI& cLayoutSetOm::getDTI() const {
    return cLayoutSetOm::DTI;
}

bool cLayoutSetOm::isUseUnitData() const {
    return false;
}

bool cLayoutSetOm::isLoadAreaChangeSet() const {
    return true;
}

