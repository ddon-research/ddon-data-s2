// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "cLayoutSetEnemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "Protocol/PacketData/Stage.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEquipData.h"
#include "cLayoutSet.h"
#include "cNetGameServer.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "cSetInfoCoord.h"
#include "cSetInfoEnemy.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpLayout.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nNetMsgData.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rLayout.h"
#include "rLayoutGroupParam.h"
#include "rLayoutPreset.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sEnemyManager.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sSetManager.h"
#include "sWorldOffset.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHumanEnemy.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cLayoutSetEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLayoutSetEnemy::MyDTI cLayoutSetEnemy::DTI("cLayoutSetEnemy", &::cLayoutSet::DTI, 136ul, 0u, 0u);

MtObject* cLayoutSetEnemy::MyDTI::newInstance() const {
    return new (16u) cLayoutSetEnemy;
}

void* cLayoutSetEnemy::operator new(size_t sz, u32 align) {
    return cLayoutSetEnemy::getAllocator()->memAlloc(sz, align, cLayoutSetEnemy::DTI.getID());
}

cLayoutSetEnemy::cLayoutSetEnemy() {
}

cLayoutSetEnemy::~cLayoutSetEnemy() {
    kill();
}

void cLayoutSetEnemy::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) void cLayoutSetEnemy::setup() {
    DDON_STUB("cLayoutSetEnemy::setup")
    /* stub */
}

s32 cLayoutSetEnemy::getEnemySetTblIndex(s32 uinitID) {
    rLayoutPreset* pPri = sSetManager::getInstance()->getLotPreset();
    unsigned int v3_9;
    if (pPri == nullptr) {
        v3_9 = 0xFFFFFFFF;
    } else {
        if (pPri->getDataNum() == 0) {
            v3_9 = 0xFFFFFFFF;
        } else {
            for (unsigned int i0_3 = 0;;) {
                cLayoutPreset* t0 = pPri->getData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mCtrlType == 32) {
                        if (t0->mID == static_cast<unsigned int>(uinitID)) {
                            v3_9 = i0_3;
                            return static_cast<s32>(v3_9);
                        }
                    }
                }
                if ((i0_3 + 1u) < pPri->getDataNum()) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_9 = 0xFFFFFFFF;
        }
    }
    return static_cast<s32>(v3_9);
}

void cLayoutSetEnemy::move() {
    this->cLayoutSet::move();
}

void cLayoutSetEnemy::finish() {
    u32 i = 0;
    if (mUnitDataArray.mLength != 0) {
        do {
            if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mUnitDataArray.mpArray[static_cast<int>(i)]) + 8)) - 2u) <= 3u) {
                if ((getGroupParam()->mSetCondition.mSimpleEv & 1u) == 0) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mUnitDataArray.mpArray[static_cast<int>(i)]) + 12)) <= 19u) {
                        sSetManager::getInstance()->mUnitDataEnemy[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mUnitDataArray.mpArray[static_cast<int>(i)]) + 12)].reserveCancel(mLayoutID, static_cast<u32>(static_cast<cLayoutSet::cUnitData*>(mUnitDataArray.mpArray[static_cast<int>(i)])->getSetInfo()->mID));
                    }
                }
            }
            i += 1u;
        } while (i < mUnitDataArray.mLength);
    }
}

void cLayoutSetEnemy::moveSetUnit() {
    if (mpRsrc == nullptr) {
        return;
    }
    if (mpRsrc->isUsage()) {
        if (canSetUnit()) {
            if (mpGroupParam != nullptr) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                    if (getGroupParam()->getIsLoadLotRes()) {
                        if (getGroupParam()->mKillAreaType == cGroupParam::KILL_AREA_SHAPE) {
                            moveSetUnitSever();
                        }
                    }
                } else {
                    if (getGroupParam()->mKillAreaType == cGroupParam::KILL_AREA_SHAPE) {
                        moveSetUnitSever();
                    }
                }
            }
        }
    }
}

void cLayoutSetEnemy::moveSetUnitSever() {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        return;
    }
    cGroupParam* pGP = getGroupParam();
    if (pGP == nullptr) {
        return;
    }
    if (pGP->mIsResetList) {
        return;
    }
    if (!pGP->isRequestList()) {
        CDataStageLayoutID SLID = nLayout::createStageLayoutId(static_cast<u32>(sGame::getInstance()->getStageNo()), pGP->getLayer(), pGP->getGroup());
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEnemySetList(SLID, 0)) {
            pGP->setRequestList(true);
        }
        return;
    }
    if (!pGP->isSetupList()) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[cNetGameServer::COM_GET_ENEMY_SET_LIST] == sNetworkExt::NET_STAT_ERROR) {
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
        cGroupParam::EmSetInfo* pesi = pGP->getEmSetInfo(static_cast<u32>(psi->mID));
        if (pesi != nullptr) {
            if (pesi->mIsWaitGather) {
                continue;
            }
            mUnitArray[i] = setLayoutUnitSever(mpRsrc, i, false, 2);
        } else {
            cSetInfoEnemy* psie = static_cast<cSetInfoEnemy*>(psi->mpInfo);
            if (psie == nullptr) {
                continue;
            }
            if (psie->getAreaHitNo() >= 0) {
                u32 bit = 1 << psie->getAreaHitNo();
                if ((getAreaHitBit() & bit) != 0 || (mAppearBit & bit) != 0) {
                    moveSetUnitSubGroupSever(static_cast<u32>(psie->getAreaHitNo()), i);
                }
            } else if (psie->getSubGroupNo() >= 0) {
                u32 bit = 1 << psie->getSubGroupNo();
                if ((getSubGroupBit() & bit) != 0) {
                    moveSetUnitSubGroupSever(static_cast<u32>(psie->getSubGroupNo()), i);
                }
            } else {
                mUnitArray[i] = setLayoutUnitSever(mpRsrc, i, false, 2);
            }
        }
        if (mUnitArray[i] != nullptr) {
            mIsDeleted = false;
        }
    }
    addOmControlToDrop(pGP);
}

void cLayoutSetEnemy::moveSetUnitSubGroupSever(u32 flagNo, u32 idx) {
    u32 subGroupId = flagNo + 1;
    cGroupParam* pGP = getGroupParam();
    if (pGP == nullptr) {
        return;
    }
    if (!pGP->isRequestSubList(subGroupId)) {
        CDataStageLayoutID SLID = nLayout::createStageLayoutId(sGame::getInstance()->getStageNo(), pGP->getLayer(), pGP->getGroup());
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEnemySetList(SLID, subGroupId)) {
            pGP->setRequestSubList(subGroupId, true);
        }
        return;
    }
    if ((pGP->mSubGroupSetupBit & (1 << subGroupId)) == 0) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[cNetGameServer::COM_GET_ENEMY_SET_LIST] == sNetworkExt::NET_STAT_ERROR) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog();
        }
        return;
    }
    mUnitArray[idx] = setLayoutUnitSever(mpRsrc, idx, false, 2);
}

void cLayoutSetEnemy::addOmControlToDrop(cGroupParam* pGP) {
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl && static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->isSplitSbc(pPl->getWorldPos())) {
        for (u32 i = 0; i < pGP->getDropItemNum(); i++) {
            cGroupParam::DropItemInfo* pDrop = static_cast<cGroupParam::DropItemInfo*>(pGP->mDropItemList[i]);
            if (!pDrop || pDrop->mpOmControl || pDrop->mStatus == 255) {
                continue;
            }
            for (u32 j = 0; j < mpRsrc->getSetInfoNum(); j++) {
                rLayout::SetInfo* psi = mpRsrc->getSetInfo(j);
                if (!psi || psi->mID != pDrop->mID) {
                    continue;
                }
                cOmControl* pCtrl = sOmManager::getInstance()->createOmCtrl(0, false, 0, -1);
                if (!pCtrl) {
                    continue;
                }
                cSetInfoEnemy* psie = static_cast<cSetInfoEnemy*>(psi->mpInfo);
                if (!psie) {
                    continue;
                }
                MtVector3 originalDropPos(pDrop->mDropPos);
                if (pDrop->mSetType == 0 && !pGP->isKillAreaInside(pDrop->mDropPos)) {
                    originalDropPos = psie->mPosition;
                }
                MtVector3 dropPosAfterGroundCheck;
                sCollision::TriangleInfo collidedTri;
                sCollision::Param collisionParam(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
                collisionParam.setCollisionTarget(1, 0x20070000, 1, true);
                MtLineSegment upwardsRay;
                MtLineSegment downwardsRay;
                upwardsRay.p0 = upwardsRay.p1 = downwardsRay.p0 = downwardsRay.p1 = sWorldOffset::getInstance()->getOffsetPos(originalDropPos);
                upwardsRay.p1.y += 1000.0f;
                const u32 upwardsHit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(upwardsRay, false, &collidedTri, collisionParam);
                if (upwardsHit & (sCollision::HIT_WALL | sCollision::HIT_CEILING)) {
                    downwardsRay.p0.y = collidedTri.hit_pos.y;
                } else {
                    downwardsRay.p0.y = upwardsRay.p1.y;
                }
                downwardsRay.p1.y = downwardsRay.p0.y - 5000.0f;
                const u32 enemyThroughAttributeFilter = 88;
                const u32 downwardsHit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(downwardsRay, false, &collidedTri, collisionParam);
                if ((downwardsHit & (sCollision::HIT_GROUND | sCollision::HIT_SLOPE)) && (collidedTri.getAttribute() & enemyThroughAttributeFilter)) {
                    dropPosAfterGroundCheck = pPl->getSafePos();
                } else {
                    MtLineSegment dropCheckRay;
                    dropCheckRay.p0 = dropCheckRay.p1 = sWorldOffset::getInstance()->getOffsetPos(originalDropPos);
                    dropCheckRay.p0.y += 100.0f;
                    dropCheckRay.p1.y -= 5000.0f;
                    const u32 dropCheckHit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(dropCheckRay, false, &collidedTri, collisionParam);
                    if (dropCheckHit & (sCollision::HIT_GROUND | sCollision::HIT_SLOPE)) {
                        dropPosAfterGroundCheck = collidedTri.hit_pos;
                    } else {
                        dropPosAfterGroundCheck = pPl->getSafePos();
                    }
                }
                MtQuaternion quat = nDDOMath::getQuatAngleY(psie->mAngle.y);
                if (pDrop->mMdlType == 1) {
                    pCtrl->mLot.mOmID = 601002;
                    pCtrl->mLot.mScale = MtVector3(1.1f, 1.1f, 1.1f);
                } else {
                    pCtrl->mLot.mOmID = 601000;
                    pCtrl->mLot.mScale = MtVector3::One;
                }
                pCtrl->mLot.mPos = sWorldOffset::getInstance()->getRealPos(dropPosAfterGroundCheck);
                pCtrl->mLot.mQuat = quat;
                pCtrl->mLot.mLayoutId = mLayoutID;
                pCtrl->mLot.mSetNo = pDrop->mID;
                pCtrl->mLot.mpGroupParam = getGroupParam();
                pCtrl->mLot.mSplitId = mSplitID;
                pCtrl->mLot.mUniqueId = 0;
                pCtrl->mLot.mDropId = pDrop->mDropId;
                pCtrl->initLot();
                pDrop->mpOmControl = pCtrl;
            }
        }
    }
}

bool cLayoutSetEnemy::canSetUnit() const {
    cGroupParam* t0 = getGroupParam();
    if (t0 != nullptr) {
        if (t0->mAlivePriority != 0) {
            uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
            if (pPl != nullptr) {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isInitFade()) {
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
                return false;
            }
        } else {
            return false;
        }
    } else {
        return this->cLayoutSet::canSetUnit();
    }
}

MtObject* cLayoutSetEnemy::setLayoutUnit(rLayout* pLayout, u32 no, bool isForceSet, u32 mode) {
    if (pLayout != nullptr) {
        if (getGroupParam() != nullptr) {
            if (getGroupParam()->mKillAreaType == cGroupParam::KILL_AREA_SHAPE) {
                return setLayoutUnitSever(pLayout, no, isForceSet, mode);
            }
        }
    }
    return nullptr;
}

MtObject* cLayoutSetEnemy::setLayoutUnitSever(rLayout* pLayout, u32 no, bool isForceSet, u32 mode) {
    rLayout::SetInfo* psi = pLayout->getSetInfo(no);
    if (!psi) { return nullptr; }
    cSetInfoCoord* psic = static_cast<cSetInfoCoord*>(psi->mpInfo);
    if (!psic) { return nullptr; }
    cGroupParam::EmSetInfo* pesi = getGroupParam()->getEmSetInfo(psi->mID);
    if (!pesi) { return nullptr; }
    u32 innerId = 0;
    if (pesi->mPresetInfo.m_ucRepopNum) { innerId = pesi->mPresetInfo.m_ucRepopCount % 31; }
    nLayout::stUniqueID uniqueId(nLayout::createUniqueID(nLayout::U_ENEMY, getLayoutID().mGroup, psi->mID, innerId, sGame::getInstance()->getStageNo()));
    cUnit* pUnit = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId.mUniqueId);
    if (pUnit) { return pUnit; }
    if (pesi->mTblIndex < 0) { return nullptr; }
    cLayoutPreset* pPresetTbl = sSetManager::getInstance()->getLotPreset()->getData(pesi->mTblIndex);
    if (!pPresetTbl) { return nullptr; }
    if (pesi->mTblIndex < 0) { return nullptr; }
    sSetManager::stEmRegisterData regData;
    cGroupParam* pGp = getGroupParam();
    if (!pGp) { return nullptr; }
    u32 prio = pGp->getPriority();
    prio++;
    MtVector3 pos = sWorldOffset::getInstance()->getOffsetPos(psic->mPosition);
    u32 unitID = static_cast<u32>(-1);
    sSetManager::REG_RESULT result = sSetManager::REG_SUCCESS;
    bool isSet = false;
    if (pGp->isSetSimpleEv()) { unitID = 0; isSet = true; }
    else {
        result = sSetManager::getInstance()->registerEmData(getLayoutID(), getSplitID(), psi->mID, regData, prio, unitID, pos, getGroupParam());
        if (result == sSetManager::REG_SUCCESS) { isSet = true; }
        else if (result == sSetManager::REG_RESERVE) { mUnitDataArray[no]->reserve(unitID, prio, psi, nullptr, 0); }
    }
    if (!isSet) { return nullptr; }
    sSetManager::getInstance()->csLock();
    uControlEnemy* pCtrl = createUnitEnemy(psi, pPresetTbl, pesi);
    if (pCtrl) {
        f32 scale = pesi->mPresetInfo.m_usScale / 100.0f;
        u32 Lv = pesi->mPresetInfo.m_usLv;
        if (Lv == 0) { Lv = 1; }
        pCtrl->setSetScale(scale);
        pCtrl->setLv(Lv);
        pCtrl->setStartThinkTbl(pesi->mPresetInfo.m_ucStartThinkTblNo);
        pCtrl->setNamedParamsId(pesi->mPresetInfo.m_unNamedEnemyParamsId);
        pCtrl->setBigUI(pesi->mPresetInfo.m_bIsBossGauge);
        pCtrl->setIsAdvantageBgm(pesi->mPresetInfo.m_bIsBossBGM);
        pCtrl->setAreaBoss(pesi->mPresetInfo.m_bIsAreaBoss);
        pCtrl->setTargetType(pesi->mPresetInfo.m_ucEnemyTargetTypesId);
        pCtrl->setWaitting(pesi->mPresetInfo.m_bIsManualSet);
        pCtrl->setBloodEnemy(pesi->mPresetInfo.m_bIsBloodEnemy);
        pCtrl->setRaidBossID(pesi->mPresetInfo.m_unRaidBossID);
        pCtrl->setQuestId(pGp->getGroupQuestId());
        switch (pesi->mPresetInfo.m_ucInfectionType) {
        case 1: { pCtrl->setErosionMode(1); break; }
        case 2: { pCtrl->setErosionMode(2); break; }
        case 3: { pCtrl->setErosionMode(3); break; }
        case 4: { pCtrl->setErosionMode(4); break; }
        default: { pCtrl->setErosionMode(0); break; }
        }
        mUnitArray[no] = pCtrl;
        mUnitDataArray[no]->reserve(unitID, prio, psi, nullptr, 0);
        mUnitDataArray[no]->setState(STATE_MOVE);
        if (!getGroupParam()->isSetSimpleEv()) { sSetManager::getInstance()->setUnitDataEnemy(unitID, pCtrl, prio); }
    } else {
        mUnitDataArray[no]->setState(STATE_EMPTY);
        if (!getGroupParam()->isSetSimpleEv()) { sSetManager::getInstance()->reserveCancelUnitDataEnemy(unitID, getLayoutID(), psi->mID); }
    }
    sSetManager::getInstance()->csUnlock();
    return pCtrl;
}

__attribute__((weak)) uControlEnemy* cLayoutSetEnemy::createUnitEnemy(rLayout::SetInfo* psi, const cLayoutPreset* preset, cGroupParam::EmSetInfo* pesi) {
    DDON_STUB("cLayoutSetEnemy::createUnitEnemy")
    return nullptr;
}

__attribute__((weak)) uControlEnemy* cLayoutSetEnemy::createControl(u32 EmId, nLayout::stUniqueID* pUniqueId, cSetInfoEnemy* pSetInfoEm, cContextInstance* pContext) {
    DDON_STUB("cLayoutSetEnemy::createControl")
    return nullptr;
}

bool cLayoutSetEnemy::deleteAllUnit() {
    bool ret = false;
    for (u32 i = 0; i < mUnitArray.length(); i++) {
        uControlEnemy* pUnit = static_cast<uControlEnemy*>(mUnitArray[i]);
        if (pUnit != nullptr) {
            sControlManager::getInstance()->releaseUnit(pUnit);
            ret = true;
        }
    }
    return ret;
}

void cLayoutSetEnemy::deleteUnit(MtObject* pObj) {
    const MtDTI& t0 = pObj->getDTI();
    MT_CTSTR v0_1 = uControl::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            sControlManager::getInstance()->releaseUnit(static_cast<uControl*>(pObj));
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

MtObject* cLayoutSetEnemy::getUnit(u32 id) {
    if (mUnitArray.mLength != 0) {
        u32 i = 0;
        do {
            uControlEnemy* pCB = static_cast<uControlEnemy*>(mUnitArray.mpArray[i]);
            if (pCB != nullptr) {
                if (pCB->mLayout.mSetNo == static_cast<int>(id)) {
                    return pCB;
                }
            }
            i += 1u;
        } while (i < mUnitArray.mLength);
    }
    return nullptr;
}

const MtDTI& cLayoutSetEnemy::getDTI() const {
    return cLayoutSetEnemy::DTI;
}

