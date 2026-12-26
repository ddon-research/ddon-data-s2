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

const MtDTI& uControlNpc::getDTI() const {
    return uControlNpc::DTI;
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

__attribute__((weak)) void uControlNpc::move() {
    DDON_STUB("uControlNpc::move")
    /* stub */
}

void uControlNpc::setOwner(uDDOModel* pOwner) {
    mpModel = pOwner;
}

__attribute__((weak)) s32 uControlNpc::getNpcId() {
    DDON_STUB("uControlNpc::getNpcId")
    return {};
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

void uControlNpc::setNpcName(MT_CTSTR name) {
    mNpcName = name;
    uDDOModel* pModel = getObjModel();
    if (pModel != nullptr && pModel->mIsNpc) {
        uNpc* pNpc = static_cast<uNpc*>(pModel);
        pNpc->setNpcName(mNpcName);
    }
}

__attribute__((weak)) void uControlNpc::setJobParam() {
    DDON_STUB("uControlNpc::setJobParam")
    /* stub */
}

void uControlNpc::setInvincible(bool IsInvincible) {
    mIsInvincible = IsInvincible;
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

__attribute__((weak)) void uControlNpc::setEquipInfo() {
    DDON_STUB("uControlNpc::setEquipInfo")
    /* stub */
}

__attribute__((weak)) void uControlNpc::moveGetPawnData() {
    DDON_STUB("uControlNpc::moveGetPawnData")
    /* stub */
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

bool uControlNpc::isDisableTouchAction() {
    if (!mIsDisableTouchAction) {
        return isFadeOut();
    } else {
        return true;
    }
}

u32 uControlNpc::getFunctionType(u32 Idx) {
    sNpcManager* t0 = sNpcManager::getInstance();
    return t0->getFunctionId(static_cast<u32>(getNpcId()), Idx);
}

__attribute__((weak)) void uControlNpc::checkMasterChange() {
    DDON_STUB("uControlNpc::checkMasterChange")
    /* stub */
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

__attribute__((weak)) void uControlNpc::setupNpcLedgerParam() {
    DDON_STUB("uControlNpc::setupNpcLedgerParam")
    /* stub */
}

inline uControlNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uControlNpc::MyDTI uControlNpc::DTI("uControlNpc", &::uControl::DTI, 792ul, 0u, 0u);

MtObject* uControlNpc::MyDTI::newInstance() const {
    return new (16u) uControlNpc;
}

