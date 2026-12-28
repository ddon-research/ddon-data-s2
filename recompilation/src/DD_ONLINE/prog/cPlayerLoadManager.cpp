// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "cPlayerLoadManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "cArcLoader.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEditParam.h"
#include "cEquipData.h"
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEquip.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHumanArchive.h"
#include "nHumanMsg.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nWeapon.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "rDDOModelMontage.h"
#include "rEffectProvider.h"
#include "rItemList.h"
#include "../../XFramework/rSoundRequest.h"
#include "rWeaponResTable.h"
#include "rWepCateResTbl.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sControlManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "sGame.h"
#include "sItemManager.h"
#include "sMyRoom.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "uArmor.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nHumanArchive {
static const u32 customArcBeginIndexTbl[10][20] = {
    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19},
    {0, 1, 3, 4, 6, 7, 8, 9, 11, 12, 13, 14, 16, 17, 18, 19, 20, 21, 22, 23},
    {0, 2, 4, 6, 8, 10, 12, 13, 15, 16, 18, 20, 22, 23, 24, 25, 26, 27, 28, 29},
    {0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 25, 26, 27, 28, 29, 30, 31},
    {0, 2, 4, 6, 8, 9, 10, 11, 13, 15, 16, 18, 20, 21, 22, 23, 24, 25, 26, 27},
    {0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 25, 26, 27, 28, 29, 30, 31},
    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19},
    {0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 25, 26, 27, 28, 29, 30, 31},
    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19},
    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19},
};
}

namespace nHumanArchive {
static const u32 customArcNum[10][20] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 2, 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1},
    {2, 2, 2, 2, 2, 2, 1, 2, 1, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1},
    {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1},
    {2, 2, 2, 2, 1, 1, 1, 2, 2, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1},
    {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};
}

namespace nHumanArchive {
extern const MT_CTSTR job_safe_arc_tbl[10] = {
    nullptr,
    "job02safe",
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
};
}

inline cPlayerLoadManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlayerLoadManager::MyDTI cPlayerLoadManager::DTI("cPlayerLoadManager", &::MtObject::DTI, 2968ul, 0u, 0u);

MtObject* cPlayerLoadManager::MyDTI::newInstance() const {
    return new (16u) cPlayerLoadManager;
}

cPlayerLoadManager::cPlayerLoadManager() {
    mPlayerLoadStatus = 0;
    mReqData = 0;
    mIsJobChange = false;
    mFlagCsLoadRequest = false;
}

cPlayerLoadManager::~cPlayerLoadManager() {
    returnTicket();
}

void cPlayerLoadManager::returnTicket() {
    for (u32 i = 0; i < 46; i++) {
        returnTicketOnly(i);
    }
    setLoadStatus(0);
}

bool cPlayerLoadManager::isPlLoad(cContextInstance* pContext) {
    if (pContext != nullptr) {
        if (!cContextInterface::getContextEquip(pContext).isEquipChangeAll(static_cast<u8>(1), true)) {
            if (cContextInterface::getHumanType(pContext) == 1) {
                if (mArcTicket[17].mNum != 0) {
                    if (mArcTicket[18].mNum == 0) {
                        sSound* t0 = sSound::getInstance();
                        u32 t1 = cContextInterface::getSex(pContext);
                        u8 t2 = cContextInterface::getVoice(pContext);
                        if (static_cast<sSoundExt*>(t0)->createPawnVoiceArcTag(t1, t2, cContextInterface::getPawnPersonality(pContext)) == 0) {
                            if (mArcTicket[19].mNum == 0) {
                                sTalkManager* t3 = sTalkManager::getInstance();
                                if (t3->createPawnTalkArcTag(0u, cContextInterface::getPawnPersonality(pContext)) == 0) {
                                    if (mArcTicket[20].mNum == 0) {
                                        sSound* t4 = sSound::getInstance();
                                        u32 t5 = cContextInterface::getSex(pContext);
                                        if (static_cast<sSoundExt*>(t4)->createPawnTalkVoiceArcTag(t5, cContextInterface::getVoice(pContext)) == 0) {
                                            u8 t6 = cContextInterface::getHumanType(pContext);
                                            if ((t6 == 0) && (mArcTicket[35].mNum == 0)) {
                                                return true;
                                            }
                                            return mFlagCsLoadRequest;
                                        } else {
                                            return true;
                                        }
                                    } else {
                                        u8 t6 = cContextInterface::getHumanType(pContext);
                                        if ((t6 == 0) && (mArcTicket[35].mNum == 0)) {
                                            return true;
                                        }
                                        return mFlagCsLoadRequest;
                                    }
                                } else {
                                    return true;
                                }
                            } else {
                                if (mArcTicket[20].mNum == 0) {
                                    sSound* t4 = sSound::getInstance();
                                    u32 t5 = cContextInterface::getSex(pContext);
                                    if (static_cast<sSoundExt*>(t4)->createPawnTalkVoiceArcTag(t5, cContextInterface::getVoice(pContext)) == 0) {
                                        u8 t6 = cContextInterface::getHumanType(pContext);
                                        if ((t6 == 0) && (mArcTicket[35].mNum == 0)) {
                                            return true;
                                        }
                                        return mFlagCsLoadRequest;
                                    } else {
                                        return true;
                                    }
                                } else {
                                    u8 t6 = cContextInterface::getHumanType(pContext);
                                    if ((t6 == 0) && (mArcTicket[35].mNum == 0)) {
                                        return true;
                                    }
                                    return mFlagCsLoadRequest;
                                }
                            }
                        } else {
                            return true;
                        }
                    } else {
                        if (mArcTicket[19].mNum == 0) {
                            sTalkManager* t3 = sTalkManager::getInstance();
                            if (t3->createPawnTalkArcTag(0u, cContextInterface::getPawnPersonality(pContext)) == 0) {
                                if (mArcTicket[20].mNum == 0) {
                                    sSound* t4 = sSound::getInstance();
                                    u32 t5 = cContextInterface::getSex(pContext);
                                    if (static_cast<sSoundExt*>(t4)->createPawnTalkVoiceArcTag(t5, cContextInterface::getVoice(pContext)) == 0) {
                                        u8 t6 = cContextInterface::getHumanType(pContext);
                                        if ((t6 == 0) && (mArcTicket[35].mNum == 0)) {
                                            return true;
                                        }
                                        return mFlagCsLoadRequest;
                                    } else {
                                        return true;
                                    }
                                } else {
                                    u8 t6 = cContextInterface::getHumanType(pContext);
                                    if ((t6 == 0) && (mArcTicket[35].mNum == 0)) {
                                        return true;
                                    }
                                    return mFlagCsLoadRequest;
                                }
                            } else {
                                return true;
                            }
                        } else {
                            if (mArcTicket[20].mNum == 0) {
                                sSound* t4 = sSound::getInstance();
                                u32 t5 = cContextInterface::getSex(pContext);
                                if (static_cast<sSoundExt*>(t4)->createPawnTalkVoiceArcTag(t5, cContextInterface::getVoice(pContext)) == 0) {
                                    u8 t6 = cContextInterface::getHumanType(pContext);
                                    if ((t6 == 0) && (mArcTicket[35].mNum == 0)) {
                                        return true;
                                    }
                                    return mFlagCsLoadRequest;
                                } else {
                                    return true;
                                }
                            } else {
                                u8 t6 = cContextInterface::getHumanType(pContext);
                                if ((t6 == 0) && (mArcTicket[35].mNum == 0)) {
                                    return true;
                                }
                                return mFlagCsLoadRequest;
                            }
                        }
                    }
                } else {
                    return true;
                }
            } else {
                u8 t6 = cContextInterface::getHumanType(pContext);
                if ((t6 == 0) && (mArcTicket[35].mNum == 0)) {
                    return true;
                }
                return mFlagCsLoadRequest;
            }
        } else {
            return true;
        }
    } else {
        return false;
    }
}

void cPlayerLoadManager::condisionInit(cContextInstance* pContext) {
    cContextInterface::getContextEquip(pContext).condisionInit();
    mFlagCsLoadRequest = false;
}

void cPlayerLoadManager::condisionReset(cContextInstance* pContext) {
    cContextInterface::getContextEquip(pContext).condisionReset(static_cast<u8>(1), true);
    mFlagCsLoadRequest = false;
}

__attribute__((weak)) void cPlayerLoadManager::loadRequest(cContextInstance* pContext, rCharacterEdit* pEdit, u32 prio) {
    DDON_STUB("cPlayerLoadManager::loadRequest")
    /* stub */
}

cWeaponResTable* cPlayerLoadManager::getWeaponArcTagEx(u16 wepId, u32 sex) {
    if (wepId != 0) {
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(wepId);
        if (pParam != nullptr) {
            u32 modelId = pParam->getModelTagId();
            return sGame::getInstance()->getWepResData(modelId, sex);
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

__attribute__((weak)) bool cPlayerLoadManager::requestLoadJobArchive(cContextInstance* pContext, bool isChange, u32 prio) {
    DDON_STUB("cPlayerLoadManager::requestLoadJobArchive")
    return {};
}

void cPlayerLoadManager::loadRequest(uControl* pCtrl, rCharacterEdit* pEdit, u32 prio) {
    loadRequest(pCtrl->getContextInst(), pEdit, prio);
    if (pCtrl->mCtrlType != 16) {
        return;
    }
    if (mArcTicket[44].mNum != 0) {
        return;
    }
    uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl);
    if (pCtrlNpc->getNpcItem() == 0) {
        return;
    }
    u32 tag_id = uWeapon::getNpcItemArcTag(pCtrlNpc->getNpcItem());
    if (tag_id == 0) {
        return;
    }
    mArcTicket[44].clear();
    mArcTicket[44].mPri = 1;
    mArcTicket[44].addTag(tag_id);
    mArcTicket[44].loadReqTag();
}

bool cPlayerLoadManager::isLoadFinish() {
    u32 i = 0;
    bool b2_0;
    for (;;) {
        if (mArcTicket[i].mNum != 0) {
            if (!mArcTicket[i].loadReqTag()) {
                return false;
            }
        }
        if ((i + 1u) <= 45u) {
            i += 1u;
        } else {
            b2_0 = true;
            break;
        }
    }
    return b2_0;
}

void cPlayerLoadManager::loadComplete(uHuman* pPl, cContextInstHm* pContext) {
    if (pPl == nullptr || pContext == nullptr) {
        return;
    }
    u32 sex = cContextInterface::getSex(pContext);
    u32 max = cEquipData::getEquipCategoryNum();
    for (u32 i = 0; i < max; i++) {
        u32 equipCate = cEquipData::convIndexToEquipCate(i);
        bool isChangeMyRoom = sMyRoom::getInstance()->isChangePlayerWear(equipCate, pContext);
        bool isRoomWear = sMyRoom::getInstance()->isReqPlayerRoomWear(pContext);
        bool isChange = cContextInterface::getContextEquip(pContext).getEquipCondition(equipCate);
        bool isHelmOff = false;
        if (equipCate == nCharacterData::EQUIP_SLOT_ARMOR_HELM) {
            isHelmOff = cContextInterface::getContextEquip(pContext).checkHelmVisualOff();
        }
        bool isLanternOff = false;
        if (equipCate == nCharacterData::EQUIP_SLOT_LANTERN) {
            isLanternOff = cContextInterface::getContextEquip(pContext).checkLanternVisualOff();
        }
        if (isChange || isChangeMyRoom) {
            cContextInterface::getContextEquip(pContext).setEquipCondition(equipCate, false);
            s8 colorPatern;
            const cItemParam* pItemParam = cContextInterface::getContextEquip(pContext).getEquipParam(equipCate, nCharacterData::EQUIP_TYPE_VISUAL, true);
            if (pItemParam != nullptr || isRoomWear) {
                u16 itemId;
                if (!isRoomWear) {
                    itemId = pItemParam->getItemNo();
                } else {
                    itemId = sMyRoom::getInstance()->getItemIdPlayerWearNew(equipCate, pContext);
                }
                rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemId);
                if (pParam != nullptr) {
                    if (!isRoomWear && pItemParam->getColorNo() >= 3) {
                        colorPatern = pItemParam->getColorNo() + 7;
                    } else {
                        colorPatern = pParam->getMaterialColNo();
                    }
                    if (pParam->mCategory == rItemList::CATEGORY_ARMS) {
                        if (pParam->isWeapon()) {
                            uHuman* pHuman = pPl;
                            setWeaponMotSe(pHuman, equipCate, itemId, sex);
                            createWeaponEx(pHuman, equipCate, static_cast<nWeapon::WEAPON_CATEGORY>(pParam->getWepCategory()), getWeaponArcTagEx(itemId, sex), pParam->getModelParts(), colorPatern);
                            setWeaponEPV(pHuman, equipCate, itemId);
                        } else if (pParam->isArmor()) {
                            u8 modelPartsNo = pParam->getModelParts();
                            if (isHelmOff || isLanternOff) {
                                modelPartsNo += 3;
                            }
                            createProtectorEx(pPl, equipCate, getWeaponArcTagEx(itemId, sex), modelPartsNo, colorPatern);
                        }
                    }
                }
            }
        }
    }
    u16 ab;
    u16 wb;
    if (sMyRoom::getInstance()->isReqPlayerChangeWear(pContext) && sMyRoom::getInstance()->isReqPlayerRoomWear(pContext)) {
        ab = sMyRoom::getInstance()->getItemIdPlayerWearNew(nCharacterData::EQUIP_SLOT_ARMOR_BODY, pContext);
        wb = sMyRoom::getInstance()->getItemIdPlayerWearNew(nCharacterData::EQUIP_SLOT_WEAR_BODY, pContext);
    } else {
        ab = cContextInterface::getEquipData(pContext, nCharacterData::EQUIP_SLOT_ARMOR_BODY, 1);
        wb = cContextInterface::getEquipData(pContext, nCharacterData::EQUIP_SLOT_WEAR_BODY, 1);
    }
    setProtectorSeType(pPl, sex, ab, wb);
    pPl->initBake();
}

void cPlayerLoadManager::setWeaponMotSe(uHuman* pHuman, u32 index, u32 itemId, u32 sex) {
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemId);
    if (pParam == nullptr) {
        return;
    }
    u32 wepCategory = pParam->getWepCategory();
    rSoundRequest* t0 = static_cast<sSoundExt*>(sSound::getInstance())->getSndWepResource(itemId, sex);
    if (t0 == nullptr) {
        rSoundRequest* t1 = static_cast<sSoundExt*>(sSound::getInstance())->getSndWepCategoryResource(wepCategory);
        if (t1 != nullptr) {
            if (index == 2) {
                pHuman->setMotionSeResource(t1, 6u);
            } else {
                if (index == 1) {
                    pHuman->setMotionSeResource(t1, 4u);
                }
            }
            t1->release();
        }
    } else {
        if (index == 2) {
            pHuman->setMotionSeResource(t0, 6u);
        } else {
            if (index == 1) {
                pHuman->setMotionSeResource(t0, 4u);
            }
        }
        t0->release();
    }
}

void cPlayerLoadManager::createWeaponEx(uHuman* pPl, u32 index, nWeapon::WEAPON_CATEGORY wepCategory, cWeaponResTable* pWepResData, u8 partsPatern, s8 colorPatern) {
    bool t0 = cEquipData::isWepCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(index));
    if (pWepResData == nullptr) {
        return;
    }
    if (!t0) {
        return;
    }
    u32 main_or_sub = cEquipData::convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(index));
    uWeapon* t1 = uWeapon::createWeaponModel(wepCategory, pWepResData, static_cast<uModel*>(pPl), nWeapon::MODEL_TYPE_PRIMARY, partsPatern, colorPatern);
    if (t1 != nullptr) {
        if (pPl->mpEquip != nullptr) {
            pPl->mpEquip->setWeapon(main_or_sub, t1);
            t1->mDDOModelFlag = 2;
        }
    }
    if (wepCategory == nWeapon::BOW) {
        uWeapon* t2 = uWeapon::createWeaponModel(nWeapon::QUIVER, pWepResData, static_cast<uModel*>(pPl), nWeapon::MODEL_TYPE_SECONDARY, static_cast<u8>(0), static_cast<s8>(-1));
        if (t2 != nullptr) {
            if (pPl->mpEquip != nullptr) {
                pPl->mpEquip->setWeapon(main_or_sub + 2u, t2);
                t2->mDDOModelFlag = 2;
            }
        }
    } else {
        if (wepCategory == nWeapon::DAGGER) {
            uWeapon* t2 = uWeapon::createWeaponModel(nWeapon::DAGGER, pWepResData, static_cast<uModel*>(pPl), nWeapon::MODEL_TYPE_SECONDARY, partsPatern, colorPatern);
            if (t2 != nullptr) {
                if (pPl->mpEquip != nullptr) {
                    pPl->mpEquip->setWeapon(main_or_sub + 2u, t2);
                    t2->mDDOModelFlag = 2;
                }
            }
        } else {
            uWeapon* t2 = uWeapon::createWeaponModel(wepCategory, pWepResData, static_cast<uModel*>(pPl), nWeapon::MODEL_TYPE_SECONDARY, static_cast<u8>(0), static_cast<s8>(-1));
            if (t2 != nullptr) {
                if (pPl->mpEquip != nullptr) {
                    pPl->mpEquip->setWeapon(main_or_sub + 2u, t2);
                    t2->mDDOModelFlag = 2;
                }
            }
        }
    }
}

void cPlayerLoadManager::setWeaponEPV(uHuman* pHuman, u32 index, u32 itemId) {
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemId);
    if (pParam == nullptr) {
        return;
    }
    u32 wepCategory = pParam->getWepCategory();
    rEffectProvider* prResource = static_cast<sEffectExt*>(sEffect::getInstance())->getEpvResourceFromWeaponCategory(wepCategory);
    cpEffectProvider* cpEpv = static_cast<cpEffectProvider*>(pHuman->mComponentMgr.getRootComponent()->find(cpEffectProvider::DTI, true, true));
    cpEpv->setResource(prResource, static_cast<cpEffectProvider::EPV_TYPE>(static_cast<unsigned long>(index != 1) | 4));
    if (prResource != nullptr) {
        prResource->release();
    }
    if (wepCategory != 7) {
        return;
    }
    rEffectProvider* prResourceYadutu = static_cast<sEffectExt*>(sEffect::getInstance())->getEpvResourceFromWeaponCategory(10u);
    cpEpv->setResource(prResourceYadutu, cpEffectProvider::EPV_TYPE_SWEAPON);
    if (prResourceYadutu == nullptr) {
        return;
    }
    prResourceYadutu->release();
}

void cPlayerLoadManager::createProtectorEx(uHuman* pPl, u32 slot, cWeaponResTable* pWepResData, u8 partsPatern, s8 colorPatern) {
    bool t0 = cEquipData::isArmorCategory(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(slot));
    if (pWepResData == nullptr) {
        return;
    }
    if (!t0) {
        return;
    }
    u32 index = cEquipData::convEquipCateArmorToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(slot));
    if (slot == 15) {
        uWeapon* pWeapon = uWeapon::createWeaponModel(nWeapon::OTHER_MODEL_INDEX_LANTERN, pWepResData, static_cast<uModel*>(pPl), partsPatern, colorPatern);
        if (pWeapon != nullptr) {
            if (pPl->mpEquip != nullptr) {
                pPl->mpEquip->setLantern(pWeapon);
                pWeapon->mDDOModelFlag = 2;
            }
        }
    } else {
        if (pPl->uDDOModel::mIsHumanEnemy) {
            uHumanEnemy* pEm = static_cast<uHumanEnemy*>(pPl);
            if (pEm->isMontageRandom()) {
                uArmor* t1 = uArmor::createArmorModelHumanEnemy(pWepResData, static_cast<uModel*>(pPl));
                if (t1 != nullptr) {
                    if (pPl->mpEquip != nullptr) {
                        pPl->mpEquip->setArmor(index, t1);
                        t1->mDDOModelFlag = 2;
                    }
                }
            } else {
                uArmor* t2 = uArmor::createArmorModel(pWepResData, static_cast<uModel*>(pPl), partsPatern, colorPatern);
                if (t2 != nullptr) {
                    if (pPl->mpEquip != nullptr) {
                        pPl->mpEquip->setArmor(index, t2);
                        t2->mDDOModelFlag = 2;
                    }
                }
            }
        } else {
            uArmor* t2 = uArmor::createArmorModel(pWepResData, static_cast<uModel*>(pPl), partsPatern, colorPatern);
            if (t2 != nullptr) {
                if (pPl->mpEquip != nullptr) {
                    pPl->mpEquip->setArmor(index, t2);
                    t2->mDDOModelFlag = 2;
                }
            }
        }
    }
}

void cPlayerLoadManager::setProtectorSeType(uHuman* pHuman, u32 sex, u16 armorItemId, u16 wearItemId) {
    if (pHuman == nullptr) {
        return;
    }
    cWeaponResTable* pWepResTbl;
    rSoundRequest* prResource;
    u16 itemId = 0;
    prResource = static_cast<sSoundExt*>(sSound::getInstance())->getSndWepResource(armorItemId, sex);
    if (prResource == nullptr) {
        pWepResTbl = getWeaponArcTagEx(armorItemId, sex);
        if (pWepResTbl != nullptr) {
            itemId = armorItemId;
        } else {
            pWepResTbl = getWeaponArcTagEx(wearItemId, sex);
            itemId = wearItemId;
        }
    } else {
        pHuman->setMotionSeResource(prResource, 8);
        prResource->release();
        return;
    }
    if (pWepResTbl != nullptr) {
        ARC_TAGID ArcTagId = rArchiveListArray::convTagId(pWepResTbl->getArcTag());
        if (sArchiveManager::getInstance()->getTagLoadState(ArcTagId) != 0) {
            pHuman->setMotionSeResource(nullptr, 8);
            return;
        }
        rDDOModelMontage* pMontage = static_cast<rDDOModelMontage*>(sArchiveManager::getInstance()->createRes(pWepResTbl->getMontageResId(), 1, false));
        if (pMontage != nullptr) {
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemId);
            if (pParam != nullptr) {
                u8 SeType = pMontage->getSeType(pParam->getModelParts());
                pMontage->release();
                rSoundRequest* prResource = static_cast<sSoundExt*>(sSound::getInstance())->getArmorSeSrqResource(SeType);
                if (prResource != nullptr) {
                    pHuman->setMotionSeResource(prResource, 8);
                    return;
                }
            }
        }
    }
    pHuman->setMotionSeResource(nullptr, 8);
}

void cPlayerLoadManager::requestHumanEnemyEquipRes(uHuman* pPl, cContextInstHm* pContext) {
    u32 sex = cContextInterface::getSex(pContext);
    u32 max = cEquipData::getEquipCategoryNum();
    for (u32 i = 0; i < max; i++) {
        u32 equipCate = cEquipData::convIndexToEquipCate(i);
        cContextInterface::getContextEquip(pContext).setEquipCondition(equipCate, false);
        const cItemParam* pItemParam = cContextInterface::getContextEquip(pContext).getEquipParam(equipCate, 1, true);
        if (pItemParam != nullptr) {
            u16 itemId = pItemParam->getItemNo();
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemId);
            if (pParam != nullptr && pParam->mCategory == rItemList::CATEGORY_ARMS) {
                if (pParam->isWeapon()) {
                    uHuman* pHuman = pPl;
                    setWeaponMotSe(pHuman, equipCate, itemId, sex);
                    setWeaponEPV(pHuman, equipCate, itemId);
                } else if (pParam->isArmor()) {
                }
            }
        }
    }
    setProtectorSeType(pPl, sex, cContextInterface::getEquipData(pContext, nCharacterData::EQUIP_SLOT_ARMOR_BODY, 0), cContextInterface::getEquipData(pContext, nCharacterData::EQUIP_SLOT_WEAR_BODY, 0));
}

void cPlayerLoadManager::killWeapon(uHuman* pPl, cContextInstance* pContext) {
    u32 max = cEquipData::getEquipCategoryNum();
    for (u32 i = 0; i < max; i++) {
        nCharacterData::EQUIP_SLOT_TYPE equipCate = cEquipData::convIndexToEquipCate(i);
        if (sMyRoom::getInstance()->isChangePlayerWear(equipCate, pContext) || cContextInterface::getContextEquip(static_cast<cContextInstHm*>(pContext)).isEquipChange(1, equipCate, true)) {
            if (equipCate == nCharacterData::EQUIP_SLOT_WEP_MAIN || equipCate == nCharacterData::EQUIP_SLOT_WEP_SUB || equipCate == nCharacterData::EQUIP_SLOT_LANTERN) {
                if (pPl != nullptr) {
                    if (pPl->mpEquip != nullptr) {
                        if (equipCate == nCharacterData::EQUIP_SLOT_LANTERN) {
                            pPl->mpEquip->setLantern(nullptr);
                        } else {
                            u32 index = cEquipData::convEquipCateWepToIndex(equipCate);
                            pPl->mpEquip->setWeapon(index, nullptr);
                            pPl->mpEquip->setWeapon(index + 2, nullptr);
                        }
                    }
                    if (equipCate == nCharacterData::EQUIP_SLOT_LANTERN) {
                        returnTicketOnly(cEquipData::convEquipCateToIndex(equipCate));
                    } else {
                        returnTicketOnly(cEquipData::convEquipCateWepToIndex(equipCate));
                    }
                }
                if (equipCate != nCharacterData::EQUIP_SLOT_LANTERN) {
                    returnTicketOnly(cEquipData::convEquipCateWepToIndex(equipCate) + 15);
                }
            } else {
                if (pPl != nullptr) {
                    if (pPl->mpEquip != nullptr) {
                        u32 index = cEquipData::convEquipCateArmorToIndex(equipCate);
                        pPl->mpEquip->setArmor(index, nullptr);
                    }
                    returnTicketOnly(cEquipData::convEquipCateToIndex(equipCate));
                }
            }
        }
    }
}

void cPlayerLoadManager::requestChangeCSArchive(cContextInstance* pContext) {
    mFlagCsLoadRequest = true;
}

const MtDTI& cPlayerLoadManager::getDTI() const {
    return cPlayerLoadManager::DTI;
}

