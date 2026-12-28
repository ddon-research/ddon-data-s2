// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include <system_error>
#include "uControlNpc.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEditParam.h"
#include "cEquipData.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpEquip.h"
#include "cpScrCollision.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCharacterEdit.h"
#include "rNpcCustomSkill.h"
#include "rNpcEditData.h"
#include "rNpcLedgerList.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "sMyRoom.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sReward.h"
#include "uCharacter.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uNpc.h"
#include "uPlayer.h"
#include "uStageMyRoom.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uControlNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uControlNpc::MyDTI uControlNpc::DTI("uControlNpc", &::uControl::DTI, 792ul, 0u, 0u);

MtObject* uControlNpc::MyDTI::newInstance() const {
    return new (16u) uControlNpc;
}

uControlNpc::~uControlNpc() {
}

void uControlNpc::createProperty(MtPropertyList& s) {
    this->uControl::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsScrAdjOff", &mIsScrAdjOff, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsAttend", &mIsAttend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsDispWepMain", &mIsDispWepMain, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsDispWepSub", &mIsDispWepSub, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsDisableTouchAction", &mIsDisableTouchAction, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsEyeClose", &mIsEyeClose, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsInvincible", &mIsInvincible, 0u, 0u);
}

void uControlNpc::setNpcName(MT_CTSTR name) {
    mNpcName = name;
    uDDOModel* pModel = getObjModel();
    if (pModel != nullptr && pModel->mIsNpc) {
        uNpc* pNpc = static_cast<uNpc*>(pModel);
        pNpc->setNpcName(mNpcName);
    }
}

void uControlNpc::updatePtr() {
}

void uControlNpc::setup() {
    this->uControl::setup();
    mIsDispWepMain = true;
    mIsDispWepSub = true;
    setupNpcLedgerParam();
    if (getNpcId() == 9012) {
        mIsInvincible = false;
        mIsDisableTouchAction = true;
    }
    cContextInterface::getCharacterEdit(mContextInterface.mpContextInstance)->mpEditParam->mUnitType = 2;
    mIsSetup = true;
}

void uControlNpc::setupNpcLedgerParam() {
    const s32 npcId = getNpcId();
    if (npcId == 9012) {
        setNpcName(sNpcManager::getInstance()->getNpcName(npcId));
        setClassName(sNpcManager::getInstance()->getNpcClassName(npcId));
        return;
    }
    MtString error;
    sNpcManager::getInstance()->setUTF8Msg(error, "未登録[No.%04d]", npcId);
    setNpcName(error);
    setClassName("");
    setSex(0);
    setJobId(1);
    setFinger(0);
    setVoiceType(0);
    setUnitType(0);
    setUnitTypeParam(0);
    const rNpcLedgerList* pLedgerList = sNpcManager::getInstance()->getLedgerList();
    if (pLedgerList == nullptr) {
        return;
    }
    const rNpcLedgerList::cItem* pNpcInfo = pLedgerList->searchNpcInfo(npcId);
    if (pNpcInfo == nullptr) {
        return;
    }
    setNpcName(sNpcManager::getInstance()->getNpcName(npcId));
    setClassName(sNpcManager::getInstance()->getNpcClassName(npcId));
    if (pNpcInfo->getSex() == 2) {
        mContextInterface.setSex(1);
        setSex(1);
    } else {
        mContextInterface.setSex(0);
        setSex(0);
    }
    if (pNpcInfo->getJobId() != 0 && pNpcInfo->getJobId() <= 10) {
        mContextInterface.setJob(pNpcInfo->getJobId());
        setJobId(pNpcInfo->getJobId());
    } else {
        mContextInterface.setJob(1);
        setJobId(1);
    }
    if (mDisableLedgerFinger) {
        setFinger(-1);
    } else {
        u8 finger = pNpcInfo->getFinger();
        if (finger == 0) {
            setFinger(-1);
        } else {
            setFinger(finger - 1);
        }
    }
    setVoiceType(pNpcInfo->getVoiceType());
    setUnitType(pNpcInfo->getUnitType());
    setUnitTypeParam(pNpcInfo->getUnitTypeParam());
    if (getUnitType() == 6) {
        u32 idx = getUnitTypeParam();
        mPawnId = sNpcManager::getInstance()->getNoraPawnId(idx);
        if (mPawnId == static_cast<u32>(-1)) {
            setForceDispOff(true);
        }
    } else if (getUnitType() == 18) {
        u32 tmpPawnId = getClanMyPartnerPawn();
        u32 myPawnSlotNo = -1;
        if (tmpPawnId == 0) {
            setForceDispOff(true);
        } else {
            cPawnListVec& pawnList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
            u32 pawnNum = pawnList.length();
            for (u32 i = 0; i < pawnNum; i++) {
                if (pawnList.at(i)->m_nPawnId == tmpPawnId) {
                    myPawnSlotNo = pawnList.at(i)->m_unSlotNo;
                    break;
                }
            }
            setMyPawnSlotNo(myPawnSlotNo, true);
        }
    } else if (getUnitType() == 19) {
        u32 idx = getUnitTypeParam();
        u32 tmpPawnId = getClanMemberPartnerPawn(idx);
        if (tmpPawnId == 0) {
            setForceDispOff(true);
        } else {
            mPawnId = tmpPawnId;
        }
    }
}

void uControlNpc::move() {
    uControl::move();
    updateDispWeapon();
    mPlDistCalcTimer -= sMain::getInstance()->getDeltaTime();
    if (mPlDistCalcTimer <= 0.0f) {
        uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
        if (pPl != nullptr) {
            mPlDistance = (getNetPos() - pPl->getPos()).length();
        }
        mPlDistCalcTimer = mPlDistCalcTime;
    }
    checkMasterChange();
    if (mpModel != nullptr && mpModel->isEnable()) {
        uCharacter* pChara = static_cast<uCharacter*>(mpModel);
        cpScrCollision* pScrCollision = pChara->getScrCollisionPtr();
        if (pScrCollision != nullptr) {
            bool isFallCtrl = true;
            if (isAttend()) {
                isFallCtrl = false;
            }
            if (pChara->isNpc()) {
                uNpc* pNpc = static_cast<uNpc*>(pChara);
                if (pNpc->isBattleModel()) {
                    isFallCtrl = false;
                }
            }
            if (isFallCtrl) {
                if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isSplitSbc(getNetPos())) {
                    pScrCollision->setEnableFall(true);
                } else {
                    pScrCollision->setEnableFall(false);
                }
            }
        }
    }
}

void uControlNpc::updateDispWeapon() {
    if (mpModel == nullptr) {
        return;
    }
    cpEquip* pEquipCp = mpModel->mpEquip;
    if (pEquipCp == nullptr) {
        return;
    }
    struct {
        u32 wepType;
        bool isDisp;
    } wepParam[] = {
        {0, mIsDispWepMain},
        {2, mIsDispWepMain},
        {1, mIsDispWepSub},
        {3, mIsDispWepSub},
    };
    const u32 wepParamNum = sizeof(wepParam) / sizeof(wepParam[0]);
    for (u32 i = 0; i < wepParamNum; i++) {
        uWeapon* pWeapon = pEquipCp->getWeapon(wepParam[i].wepType);
        if (pWeapon == nullptr) {
            continue;
        }
        pWeapon->offDDOModelFlag(2);
        if (!mpModel->isDDOModelFlag(1)) {
            pWeapon->offDDOModelFlag(1);
            continue;
        }
        if (wepParam[i].isDisp != pWeapon->isDDOModelFlag(1)) {
            if (wepParam[i].isDisp) {
                pWeapon->onDDOModelFlag(1);
            } else {
                pWeapon->offDDOModelFlag(1);
            }
        }
    }
}

__attribute__((weak)) void uControlNpc::checkMasterChange() {
    DDON_STUB("uControlNpc::checkMasterChange")
    /* stub */
}

__attribute__((weak)) void uControlNpc::setEquipInfo() {
    DDON_STUB("uControlNpc::setEquipInfo")
    /* stub */
}

void uControlNpc::setOwner(uDDOModel* pOwner) {
    mpModel = pOwner;
}

MT_CTSTR uControlNpc::getName() {
    if (mUnitName.value != nullptr) {
        if ("" != mUnitName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mUnitName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUnitName.value));
            }
            mUnitName.value = nullptr;
        }
    }
    mUnitName.format("CtrlNpc[%04d]", mNpcId);
    return mUnitName.ptr();
}

bool uControlNpc::isDispClassName() {
    if (!mIsForceListTalk && (mLayout.mQuestId != 0)) {
        return false;
    }
    sNpcManager* t0 = sNpcManager::getInstance();
    if (t0->isHaveFunction(static_cast<u32>(getNpcId()))) {
        sNpcManager* t1 = sNpcManager::getInstance();
        if (t1->isHaveEnableFunction(static_cast<u32>(getNpcId()))) {
            return (*mFSMFilePath.ptr()) == 0;
        } else {
            return false;
        }
    } else {
        return (*mFSMFilePath.ptr()) == 0;
    }
}

MT_CTSTR uControlNpc::getClassName() {
    if (!mIsForceListTalk && (mLayout.mQuestId != 0)) {
        return "";
    }
    sNpcManager* t0 = sNpcManager::getInstance();
    if (t0->isHaveFunction(static_cast<u32>(getNpcId()))) {
        sNpcManager* t1 = sNpcManager::getInstance();
        if (t1->isHaveEnableFunction(static_cast<u32>(getNpcId()))) {
            if ((*mFSMFilePath.ptr()) == 0) {
                return mClassName.ptr();
            }
        }
        return "";
    } else {
        if ((*mFSMFilePath.ptr()) == 0) {
            return mClassName.ptr();
        } else {
            return "";
        }
    }
}

bool uControlNpc::isCharaData() {
    if (mPawnId == 0xFFFFFFFFu) {
        if (mMyPawnSlotNo == 0xFFFFFFFFu) {
            if ((mRentalPawnSlotNo == 0xFFFFFFFFu) && (mUnitType != 6)) {
                return true;
            }
        }
    }
    return mIsPawnData;
}

void uControlNpc::setPawnId(u32 pawnId, bool equip) {
    if (mPawnId != pawnId) {
        if (mpModel != nullptr) {
            mpModel->kill();
            mpModel = nullptr;
        }
        mPawnId = pawnId;
        mIsPawnData = false;
        mIsEquip = equip;
        mRnoGetPawnData = 0;
        mIsNpcInfo = false;
        mIsNpcArc = true;
        cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance).returnTicket();
        cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance).condisionInit(getContextInst());
        cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance).mPlayerLoadStatus = 0;
        cContextInterface::setPlayerLoadStatus(mContextInterface.mpContextInstance, 0);
    }
}

void uControlNpc::setMyPawnSlotNo(u32 slotNo, bool equip) {
    if (mMyPawnSlotNo != slotNo) {
        if (mpModel != nullptr) {
            mpModel->kill();
            mpModel = nullptr;
        }
        mMyPawnSlotNo = slotNo;
        mRentalPawnSlotNo = 0xFFFFFFFF;
        mIsPawnData = false;
        mIsEquip = equip;
        mRnoGetPawnData = 0;
        mIsNpcInfo = false;
        mIsNpcArc = true;
        cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance).returnTicket();
        cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance).condisionInit(getContextInst());
        cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance).mPlayerLoadStatus = 0;
        cContextInterface::setPlayerLoadStatus(mContextInterface.mpContextInstance, 0);
    }
}

void uControlNpc::setRentalPawnSlotNo(u32 slotNo, bool equip) {
    if (mRentalPawnSlotNo != slotNo) {
        if (mpModel != nullptr) {
            mpModel->kill();
            mpModel = nullptr;
        }
        mMyPawnSlotNo = 0xFFFFFFFF;
        mRentalPawnSlotNo = slotNo;
        mIsPawnData = false;
        mIsEquip = equip;
        mRnoGetPawnData = 0;
        mIsNpcInfo = false;
        mIsNpcArc = true;
        cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance).returnTicket();
        cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance).condisionInit(getContextInst());
        cContextInterface::getPlayerLoadMgr(mContextInterface.mpContextInstance).mPlayerLoadStatus = 0;
        cContextInterface::setPlayerLoadStatus(mContextInterface.mpContextInstance, 0);
    }
}

__attribute__((weak)) void uControlNpc::moveGetPawnData() {
    DDON_STUB("uControlNpc::moveGetPawnData")
    /* stub */
}

void uControlNpc::setJobParam() {
    nJobParam::cJobInfo jobInfo;
    u32 hp = 0;
    sNpcManager::getInstance()->calcJobParam(mJobId, mJobLv, jobInfo, hp, this, mIsUseJobParamEx);
    cContextInstHm* pConHm = static_cast<cContextInstHm*>(getContextInst());
    if (pConHm) {
        cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(pConHm);
        if (pPlInfo) {
            nJobParam::cHumanBaseInfo base;
            f32 currentHp;
            if (isCommunicate() && (pConHm->mIsValid & cContextInstance::ATTR_CREATE)) {
                currentHp = cContextInterface::getHp(pConHm, nullptr, 0);
            } else {
                currentHp = hp;
            }
            base.setHP(currentHp);
            base.setMaxHP(hp);
            base.setFinalMaxHP(hp);
            base.setStamina(1000.0f);
            base.setMaxStamina(1000.0f);
            base.setFinalMaxStamina(1000.0f);
            base.setLostPower(120);
            base.setAbilityCapacity(10);
            base.setAbilityCapaLv(1);
            base.setLostNum(3);
            base.setMaxLostNum(3);
            pPlInfo->setBaseInfo(base);
            pPlInfo->setJobInfo(mJobId, jobInfo);
            if (mThinkIndex) {
                cNpcCustomSkill* pCustom = sNpcManager::getInstance()->getNpcCustomSkill(mThinkIndex);
                if (pCustom) {
                    if (pCustom->mCustomSkill1 != nHuman::CUSTOM_SKILL_ID_NONE) {
                        pPlInfo->setCustomSkillPalletR(static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCustom->mCustomSkill1), nHuman::CUSTOM_SKILL_PALLET_1, nHuman::CSUTOM_SKILL_GROUP_CURRENT);
                        pPlInfo->setCustomSkillLvJob(static_cast<nHuman::JOB_ENUM>(mJobId), static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCustom->mCustomSkill1), static_cast<nHuman::HM_SKILL_LV>(pCustom->mCustomSkillLv1));
                    }
                    if (pCustom->mCustomSkill2 != nHuman::CUSTOM_SKILL_ID_NONE) {
                        pPlInfo->setCustomSkillPalletR(static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCustom->mCustomSkill2), nHuman::CUSTOM_SKILL_PALLET_2, nHuman::CSUTOM_SKILL_GROUP_CURRENT);
                        pPlInfo->setCustomSkillLvJob(static_cast<nHuman::JOB_ENUM>(mJobId), static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCustom->mCustomSkill2), static_cast<nHuman::HM_SKILL_LV>(pCustom->mCustomSkillLv2));
                    }
                    if (pCustom->mCustomSkill3 != nHuman::CUSTOM_SKILL_ID_NONE) {
                        pPlInfo->setCustomSkillPalletL(static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCustom->mCustomSkill3), nHuman::CUSTOM_SKILL_PALLET_1, nHuman::CSUTOM_SKILL_GROUP_CURRENT);
                        pPlInfo->setCustomSkillLvJob(static_cast<nHuman::JOB_ENUM>(mJobId), static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCustom->mCustomSkill3), static_cast<nHuman::HM_SKILL_LV>(pCustom->mCustomSkillLv3));
                    }
                    if (pCustom->mCustomSkill4 != nHuman::CUSTOM_SKILL_ID_NONE) {
                        pPlInfo->setCustomSkillPalletL(static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCustom->mCustomSkill4), nHuman::CUSTOM_SKILL_PALLET_2, nHuman::CSUTOM_SKILL_GROUP_CURRENT);
                        pPlInfo->setCustomSkillLvJob(static_cast<nHuman::JOB_ENUM>(mJobId), static_cast<nHuman::CUSTOM_SKILL_ENUM>(pCustom->mCustomSkill4), static_cast<nHuman::HM_SKILL_LV>(pCustom->mCustomSkillLv4));
                    }
                    if (pCustom->mNormalSkillBit & 2) {
                        pPlInfo->setNormalSkillLvJob(static_cast<nHuman::JOB_ENUM>(mJobId), nHuman::GROW_NORMAL_SKILL_ID_01, nHuman::HM_SKILL_LV_01);
                    }
                    if (pCustom->mNormalSkillBit & 4) {
                        pPlInfo->setNormalSkillLvJob(static_cast<nHuman::JOB_ENUM>(mJobId), nHuman::GROW_NORMAL_SKILL_ID_02, nHuman::HM_SKILL_LV_01);
                    }
                    if (pCustom->mNormalSkillBit & 8) {
                        pPlInfo->setNormalSkillLvJob(static_cast<nHuman::JOB_ENUM>(mJobId), nHuman::GROW_NORMAL_SKILL_ID_03, nHuman::HM_SKILL_LV_01);
                    }
                }
            }
        }
    }
}

void uControlNpc::setHumanData(u32 type, u32 index) {
    const cContextInstHm* pHumanCon;
    u32 idx = -1;
    if (type == 7) {
        if (index == 0) {
            idx = sGame::getInstance()->getSelfMemberIndex();
        } else {
            for (u32 i = 0; i < index; i++) {
                do {
                    idx++;
                } while (!sGame::getInstance()->isParty(idx) || sGame::getInstance()->isMySelfPartyMemberIndex(idx));
            }
        }
    } else {
        for (u32 i = 0; i <= index; i++) {
            do {
                idx++;
            } while (!sGame::getInstance()->isParty(idx));
        }
    }
    pHumanCon = sContextManager::getInstance()->getContextPartyPlayerIndex(idx, true);
    if (pHumanCon == nullptr) {
        return;
    }
    cContextInterface& pCon = mContextInterface;
    setSex(cContextInterface::getSex(pHumanCon));
    pCon.setName(cContextInterface::getName(pHumanCon));
    pCon.setSex(cContextInterface::getSex(pHumanCon));
    pCon.setJob(cContextInterface::getJob(pHumanCon));
    const rCharacterEdit* pEdit = cContextInterface::getCharacterEdit(pHumanCon);
    cContextInstHm* pConHm = static_cast<cContextInstHm*>(getContextInst());
    cContextInterface::getCharacterEdit(pConHm)->mpEditParam->copy(pEdit->mpEditParam, false);
    if (mClothType == 100) {
        cEquipData* pEquip = new (16u) cEquipData;
        if (mSex != 0) {
            pEquip->setEquipNoItemParam(5, 0, 9833u);
        } else {
            pEquip->setEquipNoItemParam(5, 0, 9819u);
        }
        cContextInterface::getContextEquip(pConHm).copyEquipData(pEquip);
        delete pEquip;
    } else {
        cContextInterface::getContextEquip(pConHm).copyEquipData(const_cast<cEquipData*>(&cContextInterface::getContextEquipConst(pHumanCon)));
    }
    mJobId = cContextInterface::getJob(pHumanCon);
    mIsEditData = true;
}

u32 uControlNpc::getFunctionType(u32 Idx) {
    sNpcManager* t0 = sNpcManager::getInstance();
    return t0->getFunctionId(static_cast<u32>(getNpcId()), Idx);
}

bool uControlNpc::isUseMotionListLight() {
    if (mIsFsmEventNpc) {
        return false;
    } else {
        if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isPartyLargeStage()) {
            if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea() && !sGame::getInstance()->isPlayPrologue()) {
                return mLayout.mQuestId != 0;
            }
            return false;
        } else {
            return true;
        }
    }
}

bool uControlNpc::isArcLoadFinish() {
    if (isFsmEventNpc() && !sNpcManager::getInstance()->isFinishLoadFsmMotionArc()) {
        return false;
    }
    sNpcManager* t0 = sNpcManager::getInstance();
    u32 voiceType = t0->getNpcVoiceType(static_cast<u32>(getNpcId()));
    if (sNpcManager::getInstance()->isCommonVoiceCategory(voiceType) && !sNpcManager::getInstance()->isFinishLoadCommonVoiceArc(voiceType)) {
        return false;
    }
    return this->uControl::isArcLoadFinish();
}

void uControlNpc::setAttend(bool IsAttend) {
    mIsAttend = IsAttend;
    if (mpModel != nullptr) {
        if (mpModel->mIsNpc) {
            if (IsAttend) {
                static_cast<uNpc*>(mpModel)->setCheckedCollisionBtl();
            } else {
                static_cast<uNpc*>(mpModel)->setCheckedCollisionNml();
            }
            if (mIsAttend) {
                mIsInvincible = false;
            }
        } else {
            if (IsAttend) {
                mIsInvincible = false;
            }
        }
    } else {
        if (IsAttend) {
            mIsInvincible = false;
        }
    }
}

void uControlNpc::setInvincible(bool IsInvincible) {
    mIsInvincible = IsInvincible;
}

s32 uControlNpc::getNpcId() {
    if (sNpcManager::getInstance()->getNpcUnitType(uControl::getNpcId()) == 17) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanBaseInfoRef().ConciergeInfo().m_unNpcId;
    }
    return uControl::getNpcId();
}

bool uControlNpc::isDisableTouchAction() {
    if (!mIsDisableTouchAction) {
        return isFadeOut();
    } else {
        return true;
    }
}

const MtDTI& uControlNpc::getDTI() const {
    return uControlNpc::DTI;
}

