// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sGUIExt.h"
#include "Protocol/PacketData/AreaMaster.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/Item.h"
#include "Protocol/PacketData/JobMaster.h"
#include "Protocol/PacketData/JobOrbTree.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCharSet.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Skill.h"
#include "Protocol/PacketData/Stage.h"
#include "aCharacterEdit.h"
#include "aGame.h"
#include "aInit.h"
#include "aStage.h"
#include "aTitle.h"
#include "cAcquirementData.h"
#include "cArcLoader.h"
#include "../../XFramework/cArea.h"
#include "Browser/cBrowserPS4_h.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEndContentsManager.h"
#include "cEquipData.h"
#include "cGUIExtNetMgr.h"
#include "cGUIFloorManager.h"
#include "cGUIKeepString.h"
#include "../../XFramework/cGUIMessageAnalyzer.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cPcTouchAction.h"
#include "cPlDeadFlow.h"
#include "cQuestTask.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "cServerUIClientControl.h"
#include "../../XFramework/cSystem.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpInput.h"
#include "cpInputPad.h"
#include "cpPawnThink.h"
#include "nCharacterData.h"
#include "nCharacterEdit.h"
#include "../../generated/shared/nDDOModel.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nErosionEnemyBase.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIAim.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIHudJob10.h"
#include "nGUIItem.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nInputText.h"
#include "../../generated/shared/nKeyCustom.h"
#include "nMarker.h"
#include "nNet.h"
#include "nQuest.h"
#include "rAchievement.h"
#include "rAcquirement.h"
#include "rArchiveListArray.h"
#include "rEmblemColorTable.h"
#include "rFieldAreaList.h"
#include "rFieldMapData.h"
#include "../../XFramework/rGUIFont.h"
#include "../../XFramework/rGUIIconInfo.h"
#include "rGUIMapSetting.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "rMapSpotData.h"
#include "rMapSpotStageList.h"
#include "rReplaceWardGmdList.h"
#include "../../XFramework/rScheduler.h"
#include "../../XFramework/rSoundRequest.h"
#include "rStageInfo.h"
#include "rStageMap.h"
#include "rStartPosArea.h"
#include "rTargetCursorOffset.h"
#include "rTbl2ChatMacro.h"
#include "rTblMenuComm.h"
#include "../../XFramework/rTexture.h"
#include "../../XFramework/rTextureJpeg.h"
#include "rWarpLocation.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "../../XFramework/sApp.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sBrowser.h"
#include "../../XFramework/sCamera.h"
#include "sCaplinkManager.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sEnemyManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardExt.h"
#include "../../XFramework/sMain.h"
#include "sMarker.h"
#include "../../XFramework/sMouse.h"
#include "sMouseExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "../../XFramework/sPlatformUtil.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "sReward.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWorldOffset.h"
#include "uCharacter.h"
#include "uCharacterEdit.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uGUI.h"
#include "uGUIActionPalette.h"
#include "uGUIAim.h"
#include "uGUIAnnounce.h"
#include "uGUIBase.h"
#include "uGUIBaseExt.h"
#include "uGUIBrowserBG.h"
#include "uGUIChargesHUD.h"
#include "uGUIChat.h"
#include "uGUICommunityList.h"
#include "uGUIDamage.h"
#include "uGUIEngageInfo.h"
#include "uGUIExHint.h"
#include "uGUIFKeyPalette.h"
#include "uGUIGainInfo.h"
#include "uGUIGameMenu.h"
#include "uGUIGauge.h"
#include "uGUIGaugeArts.h"
#include "uGUIGaugeArtsV01_03.h"
#include "uGUIGaugeEnemyBoss.h"
#include "uGUIGaugeExp.h"
#include "uGUIGaugeNpc.h"
#include "uGUIGaugeSkill.h"
#include "uGUIGaugeSorcery.h"
#include "uGUIHudCustomSkillPallet.h"
#include "uGUIHudJob10Gauge.h"
#include "uGUIIndicator.h"
#include "uGUIInfo.h"
#include "uGUIInputText.h"
#include "uGUILoading.h"
#include "uGUIMap.h"
#include "uGUIMapMini.h"
#include "uGUIMouseOverCursor.h"
#include "uGUIMousePointer.h"
#include "uGUINpcWindow.h"
#include "uGUIOption.h"
#include "uGUIPlace.h"
#include "uGUIPointer.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopCnvWnd.h"
#include "uGUIQuestActive.h"
#include "uGUIQuestBoard.h"
#include "uGUIQuestDelivery.h"
#include "uGUIQuestInfo.h"
#include "uGUIQueueAnnounce.h"
#include "uGUIQueueAnnounceLvUp.h"
#include "uGUIRankingBoard.h"
#include "uGUIShakeEnemy.h"
#include "uGUIShakeStick.h"
#include "uGUIShopTitle.h"
#include "uGUISkill.h"
#include "uGUISystemMsg.h"
#include "uGUITelop.h"
#include "uGUITextHud.h"
#include "uGUITutorialAnnounce.h"
#include "uGUITutorialPop.h"
#include "uHuman.h"
#include "uPlayer.h"
#include "uStageParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nUnicode {
static const MT_CHAR ALTERNATE_UTF8[4] = {
    -30,
    -106,
    -95,
    0,
};
}

static const u32 reward_emotion_voice_id_table[5] = {
    66,
    52,
    54,
    65,
    68,
};

static const u32 reward_emotion_no_table[5] = {
    69,
    45,
    46,
    47,
    48,
};

static const MT_CHAR CLANEMBLEMMARK_ARCNAME_FORMAT[7] = {
    99,
    101,
    37,
    48,
    52,
    100,
    0,
};

const MtDTI& sGUIExt::getDTI() const {
    return sGUIExt::DTI;
}

void* sGUIExt::operator new(size_t sz, u32 align) {
    return sGUIExt::getAllocator()->memAlloc(sz, align, sGUIExt::DTI.getID());
}

__attribute__((noinline)) sGUIExt::~sGUIExt() {
    DDON_STUB("sGUIExt::~sGUIExt")
    /* stub */
}

sGUIExt::stGatheringData* sGUIExt::getGatheringData(MtObject* pWho) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    int i0_0 = 0;
    int i2_1;
    stGatheringData* v3_7;
    for (;;) {
        if (mGatheringDataArray.elems[i0_0].mUse) {
            if (pWho == mGatheringDataArray.elems[i0_0].mpWho) {
                v3_7 = &mGatheringDataArray.elems[i0_0];
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return v3_7;
            }
        }
        if ((i0_0 + 1) <= 3) {
            i0_0 = i0_0 + 1;
        } else {
            i2_1 = 0;
            break;
        }
    }
    for (;;) {
        if (mGatheringDataArray.elems[i2_1].mUse) {
            if ((i2_1 + 1) <= 3) {
                i2_1 = i2_1 + 1;
            } else {
                v3_7 = nullptr;
                break;
            }
        } else {
            mGatheringDataArray.elems[i2_1].mUse = true;
            mGatheringDataArray.elems[i2_1].mpWho = pWho;
            v3_7 = &mGatheringDataArray.elems[i2_1];
            break;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return v3_7;
}

void sGUIExt::releaseGatheringData(MtObject* pWho) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    s32 i = 0;
    u32 v1_0;
    unsigned int i1_7;
    u32 v2_0;
    for (;;) {
        if (mGatheringDataArray.elems[i].mUse) {
            if (pWho == mGatheringDataArray.elems[i].mpWho) {
                mGatheringDataArray.elems[i].mpWho = nullptr;
                mGatheringDataArray.elems[i].mUse = false;
                if (mGatheringDataArray.elems[i].mOmSendList.mLength != 0) {
                    v1_0 = mGatheringDataArray.elems[i].mOmSendList.mLength;
                    i1_7 = 0;
                    for (;;) {
                        if (mGatheringDataArray.elems[i].mOmSendList.mpArray[i1_7] == nullptr) {
                            v2_0 = v1_0;
                        } else {
                            delete mGatheringDataArray.elems[i].mOmSendList.mpArray[i1_7];
                            v2_0 = mGatheringDataArray.elems[i].mOmSendList.mLength;
                        }
                        if ((i1_7 + 1u) < v2_0) {
                            v1_0 = v2_0;
                            i1_7 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                if (mGatheringDataArray.elems[i].mOmSendList.mpArray != nullptr) {
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGatheringDataArray.elems[i].mOmSendList.mpArray));
                }
                mGatheringDataArray.elems[i].mOmSendList.mpArray = nullptr;
                mGatheringDataArray.elems[i].mOmSendList.mBufsiz = 0;
                mGatheringDataArray.elems[i].mOmSendList.mLength = 0;
            }
        }
        if ((i + 1) != 4) {
            i = i + 1;
        } else {
            break;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sGUIExt::resetSendItemParameter(bool isInitItem) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mSendItemParam.mpUnit = nullptr;
    if (isInitItem) {
        mSendItemParam.mItem.init();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setSendItemParameter(cUnit* pUnit, nGUIItem::cItem& item) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (pUnit != nullptr) {
        mSendItemParam.mpUnit = pUnit->isEnable() ? pUnit : static_cast<cUnit*>(nullptr);
    } else {
        mSendItemParam.mpUnit = nullptr;
    }
    mSendItemParam.mItem.copy(item);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

cUnit* sGUIExt::getSendItemUnit() {
    if (mSendItemParam.mpUnit != nullptr) {
        if (!mSendItemParam.mpUnit->isEnable()) {
            mSendItemParam.mpUnit = nullptr;
            return nullptr;
        } else {
            return mSendItemParam.mpUnit;
        }
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void sGUIExt::createAimUnit() {
    if (mpAimUnit != nullptr) {
        mpAimUnit->kill();
        mpAimUnit = nullptr;
    }
    mpAimUnit = new (16u) uGUIAim;
    sUnit::getInstance()->addBottom(LINE_18, mpAimUnit, sUnitExt::GPT_UI_SUB);
}

void sGUIExt::killAimUnit() {
    if (mpAimUnit == nullptr) {
        return;
    }
    mpAimUnit->kill();
    mpAimUnit = nullptr;
}

u32 sGUIExt::setAimTargetMarker(nGUIAim::TARGET_MARKER_TYPE targetMarkerType, nDDOModel::LOCKON_TARGET_TYPE lockOnTargetType, const MtVector3& targetPos) {
    if (mpAimUnit != nullptr) {
        return mpAimUnit->setTargetMarker(targetMarkerType, lockOnTargetType, targetPos);
    } else {
        return 0xFFFFFFFF;
    }
}

void sGUIExt::endAimTargetMarker(u32 targetMarkerId) {
    if (mpAimUnit == nullptr) {
        return;
    }
    mpAimUnit->endTargetMarker(targetMarkerId);
}

void sGUIExt::setAimTargetMarkerPos(u32 targetMarkerId, const MtVector3& pos) {
    if (mpAimUnit == nullptr) {
        return;
    }
    mpAimUnit->setTargetMarkerPos(targetMarkerId, pos);
}

bool sGUIExt::updateAimTargetMarkerId(u32& targetMarkerId) {
    if (mpAimUnit != nullptr) {
        if (!mpAimUnit->isValidTargetMarkerId(targetMarkerId)) {
            targetMarkerId = 0xFFFFFFFF;
            return false;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

void sGUIExt::clearAllAimTargetMarkers() {
    if (mpAimUnit == nullptr) {
        return;
    }
    mpAimUnit->clearAllAimTargetMarkers();
}

void sGUIExt::onMagicBowShot() {
    if (mpAimUnit == nullptr) {
        return;
    }
    mpAimUnit->onMagicBowShot();
}

void sGUIExt::begin() {
    // Approximate from the ELF
    this->sGUI::begin();
    if (sCamera::getInstance() != nullptr) {
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sCamera::getInstance()) + 3516) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sCamera::getInstance()) + 3516)) & 247;
    }
    if (mMouse.mpGUIMOC != nullptr) {
        mMouse.mpGUIMOC->beginMouseOverCursor();
    }
    mLifeGaugeWorks.elems[0].update(0);
    mLifeGaugeWorks.elems[1].update(1);
    mLifeGaugeWorks.elems[2].update(2);
    mLifeGaugeWorks.elems[3].update(3);
    mLifeGaugeWorks.elems[4].update(4);
    mLifeGaugeWorks.elems[5].update(5);
    mLifeGaugeWorks.elems[6].update(6);
    mLifeGaugeWorks.elems[7].update(7);
}

__attribute__((weak)) void sGUIExt::move() {
    DDON_STUB("sGUIExt::move")
    /* stub */
}

void sGUIExt::setup() {
    this->sGUI::setup();
    if (mpKeepString == nullptr) {
        mpKeepString = new (16u) cGUIKeepString;
    }
    if (mpServerUIControl != nullptr) {
        return;
    }
    mpServerUIControl = new (16u) cServerUIClientControl;
}

void sGUIExt::reset() {
    this->sGUI::reset();
}

void sGUIExt::updatePtr() {
    // Approximate from the ELF
    if (mpSingletonMenu != nullptr) {
        if (!mpSingletonMenu->isEnable()) {
            mpSingletonMenu = nullptr;
        }
    }
    if (mpGUIDamage != nullptr) {
        if (!mpGUIDamage->isEnable()) {
            mpGUIDamage = nullptr;
        }
    }
    if (mpGUIActionPalette != nullptr) {
        if (!mpGUIActionPalette->isEnable()) {
            mpGUIActionPalette = nullptr;
        }
    }
    if (mpGUIFKeyPalette != nullptr) {
        if (!mpGUIFKeyPalette->isEnable()) {
            mpGUIFKeyPalette = nullptr;
        }
    }
    if (mpGUIIndicator != nullptr) {
        if (!mpGUIIndicator->isEnable()) {
            mpGUIIndicator = nullptr;
        }
    }
    if (mpGUINetIndicator != nullptr) {
        if (!mpGUINetIndicator->isEnable()) {
            mpGUINetIndicator = nullptr;
        }
    }
    if (mpGUIQuestBoard != nullptr) {
        if (!mpGUIQuestBoard->isEnable()) {
            mpGUIQuestBoard = nullptr;
        }
    }
    if (mpGUIClanQuestBoard != nullptr) {
        if (!mpGUIClanQuestBoard->isEnable()) {
            mpGUIClanQuestBoard = nullptr;
        }
    }
    if (mpGUIQuestInfo != nullptr) {
        if (!mpGUIQuestInfo->isEnable()) {
            mpGUIQuestInfo = nullptr;
        }
    }
    if (mpGUIQuestActive != nullptr) {
        if (!mpGUIQuestActive->isEnable()) {
            mpGUIQuestActive = nullptr;
        }
    }
    if (mpGUIQueueAnnounce != nullptr) {
        if (!mpGUIQueueAnnounce->isEnable()) {
            mpGUIQueueAnnounce = nullptr;
        }
    }
    if (mpGUIQuestDelivery != nullptr) {
        if (!mpGUIQuestDelivery->isEnable()) {
            mpGUIQuestDelivery = nullptr;
        }
    }
    if (mpGUISkill != nullptr) {
        if (!mpGUISkill->isEnable()) {
            mpGUISkill = nullptr;
        }
    }
    if (mpGUIShopTitle != nullptr) {
        if (!mpGUIShopTitle->isEnable()) {
            mpGUIShopTitle = nullptr;
        }
    }
    if (mpGUIGameMenu != nullptr) {
        if (!mpGUIGameMenu->isEnable()) {
            mpGUIGameMenu = nullptr;
        }
    }
    if (mpGUIGauge != nullptr) {
        if (!mpGUIGauge->isEnable()) {
            mpGUIGauge = nullptr;
        }
    }
    if (mpGUIGaugeExp != nullptr) {
        if (!mpGUIGaugeExp->isEnable()) {
            mpGUIGaugeExp = nullptr;
        }
    }
    if (mpGUIGaugeEnemyBoss != nullptr) {
        if (!mpGUIGaugeEnemyBoss->isEnable()) {
            mpGUIGaugeEnemyBoss = nullptr;
        }
    }
    if (mpGUIGaugeSkill != nullptr) {
        if (!mpGUIGaugeSkill->isEnable()) {
            mpGUIGaugeSkill = nullptr;
        }
    }
    if (mpGUIGaugeSorcery != nullptr) {
        if (!mpGUIGaugeSorcery->isEnable()) {
            mpGUIGaugeSorcery = nullptr;
        }
    }
    if (mpGUIGaugeArts != nullptr) {
        if (!mpGUIGaugeArts->isEnable()) {
            mpGUIGaugeArts = nullptr;
        }
    }
    if (mpGUIGaugeArtsV01_03 != nullptr) {
        if (!mpGUIGaugeArtsV01_03->isEnable()) {
            mpGUIGaugeArtsV01_03 = nullptr;
        }
    }
    if (mpGUIHudJob10Gauge != nullptr) {
        if (!mpGUIHudJob10Gauge->isEnable()) {
            mpGUIHudJob10Gauge = nullptr;
        }
    }
    if (mpGUITouchTargetSelector != nullptr) {
        if (!mpGUITouchTargetSelector->isEnable()) {
            mpGUITouchTargetSelector = nullptr;
        }
    }
    if (mpGUITextHud != nullptr) {
        if (!mpGUITextHud->isEnable()) {
            mpGUITextHud = nullptr;
        }
    }
    if (mpGUIHudCustomSkillPallet != nullptr) {
        if (!mpGUIHudCustomSkillPallet->isEnable()) {
            mpGUIHudCustomSkillPallet = nullptr;
        }
    }
    if (mpGUIEngageInfo != nullptr) {
        if (!mpGUIEngageInfo->isEnable()) {
            mpGUIEngageInfo = nullptr;
        }
    }
    if (mpGUIShakeEnemy != nullptr) {
        if (!mpGUIShakeEnemy->isEnable()) {
            mpGUIShakeEnemy = nullptr;
        }
    }
    if (mpGUIChargesHUD != nullptr) {
        if (!mpGUIChargesHUD->isEnable()) {
            mpGUIChargesHUD = nullptr;
        }
    }
    if (mpGUIPointer != nullptr) {
        if (!mpGUIPointer->isEnable()) {
            mpGUIPointer = nullptr;
        }
    }
    if (mpGUILoading != nullptr) {
        if (!mpGUILoading->isEnable()) {
            mpGUILoading = nullptr;
        }
    }
    if (mpGUIPlace != nullptr) {
        if (!mpGUIPlace->isEnable()) {
            mpGUIPlace = nullptr;
        }
    }
    if (mpGUIBrowserBG != nullptr) {
        if (!mpGUIBrowserBG->isEnable()) {
            mpGUIBrowserBG = nullptr;
        }
    }
    if (mpGUIDownAnnounce != nullptr) {
        if (!mpGUIDownAnnounce->isEnable()) {
            mpGUIDownAnnounce = nullptr;
        }
    }
    if (mpGUINoLeaderAnnounce != nullptr) {
        if (!mpGUINoLeaderAnnounce->isEnable()) {
            mpGUINoLeaderAnnounce = nullptr;
        }
    }
    if (mpGUIEntryBoardReadyAnnounce != nullptr) {
        if (!mpGUIEntryBoardReadyAnnounce->isEnable()) {
            mpGUIEntryBoardReadyAnnounce = nullptr;
        }
    }
    if (mpGUIEntryBoardDepartAnnounce != nullptr) {
        if (!mpGUIEntryBoardDepartAnnounce->isEnable()) {
            mpGUIEntryBoardDepartAnnounce = nullptr;
        }
    }
    if (mpGUIEntryBoardReentryAnnounce != nullptr) {
        if (!mpGUIEntryBoardReentryAnnounce->isEnable()) {
            mpGUIEntryBoardReentryAnnounce = nullptr;
        }
    }
    if (mpGUIDisableContentsAnnounce != nullptr) {
        if (!mpGUIDisableContentsAnnounce->isEnable()) {
            mpGUIDisableContentsAnnounce = nullptr;
        }
    }
    if (mpGUINoSituationAnnounce != nullptr) {
        if (!mpGUINoSituationAnnounce->isEnable()) {
            mpGUINoSituationAnnounce = nullptr;
        }
    }
    if (mpGUIAnnounce != nullptr) {
        if (!mpGUIAnnounce->isEnable()) {
            mpGUIAnnounce = nullptr;
        }
    }
    if (mpGUIInfo != nullptr) {
        if (!mpGUIInfo->isEnable()) {
            mpGUIInfo = nullptr;
        }
    }
    if (mpGUITutorialAnnounce != nullptr) {
        if (!mpGUITutorialAnnounce->isEnable()) {
            mpGUITutorialAnnounce = nullptr;
        }
    }
    if (mpGUICommunityList != nullptr) {
        if (!mpGUICommunityList->isEnable()) {
            mpGUICommunityList = nullptr;
        }
    }
    if (mpAimUnit != nullptr) {
        if (!mpAimUnit->isEnable()) {
            mpAimUnit = nullptr;
        }
    }
    if (mpGUITelop != nullptr) {
        if (!mpGUITelop->isEnable()) {
            mpGUITelop = nullptr;
        }
    }
    if (mpUnitCharacterEdit != nullptr) {
        if (!mpUnitCharacterEdit->isEnable()) {
            mpUnitCharacterEdit = nullptr;
        }
    }
    if (mSendItemParam.mpUnit != nullptr) {
        if (!mSendItemParam.mpUnit->isEnable()) {
            mSendItemParam.mpUnit = nullptr;
        }
    }
    mPcTouchAction.updatePtr();
    if (mpGUIGainInfo[0] != nullptr) {
        if ((mpGUIGainInfo[0]->::cUnit::mBeFlag - 1u) > 1u) {
            mpGUIGainInfo[0] = nullptr;
        }
    }
    if (mpGUIGainInfo[1] != nullptr) {
        if ((mpGUIGainInfo[1]->::cUnit::mBeFlag - 1u) > 1u) {
            mpGUIGainInfo[1] = nullptr;
        }
    }
    if (mpGUIGainInfo[2] != nullptr) {
        if ((mpGUIGainInfo[2]->::cUnit::mBeFlag - 1u) > 1u) {
            mpGUIGainInfo[2] = nullptr;
        }
    }
    if (mpGUIGainInfo[3] != nullptr) {
        if ((mpGUIGainInfo[3]->::cUnit::mBeFlag - 1u) > 1u) {
            mpGUIGainInfo[3] = nullptr;
        }
    }
    if (mpGUIGainInfo[4] != nullptr) {
        if ((mpGUIGainInfo[4]->::cUnit::mBeFlag - 1u) > 1u) {
            mpGUIGainInfo[4] = nullptr;
        }
    }
    if (mpGUIGainInfo[5] != nullptr) {
        if ((mpGUIGainInfo[5]->::cUnit::mBeFlag - 1u) > 1u) {
            mpGUIGainInfo[5] = nullptr;
        }
    }
    if (mpGUIGainInfo[6] != nullptr) {
        if ((mpGUIGainInfo[6]->::cUnit::mBeFlag - 1u) > 1u) {
            mpGUIGainInfo[6] = nullptr;
        }
    }
    if (mpGUIGainInfo[7] != nullptr) {
        if ((mpGUIGainInfo[7]->::cUnit::mBeFlag - 1u) > 1u) {
            mpGUIGainInfo[7] = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUINpcWindow != nullptr) {
        if (!mpGUINpcWindow->isEnable()) {
            mpGUINpcWindow = nullptr;
        }
    }
    if (mChat.mpGUIChat != nullptr) {
        if (!mChat.mpGUIChat->isEnable()) {
            mChat.mpGUIChat = nullptr;
        }
    }
}

void sGUIExt::createProperty(MtPropertyList& s) {
    this->sGUI::createProperty(s);
}

bool sGUIExt::callbackInvalidCharacter(cGUIMessageAnalyzer* pAnalyzer, rGUIFont* pFont, u32 code) {
    // Approximate from the ELF
    const rGUIFont::CHAR* const font_char = pFont->searchChar(9633u);
    if ((pFont->mAttr & 1u) != 0) {
        if ((font_char != nullptr) && ((font_char->isValid & 1u) != 0)) {
            pAnalyzer->analyzeMessage(nUnicode::ALTERNATE_UTF8, 3u);
            return true;
        }
    } else {
        if (font_char != nullptr) {
            pAnalyzer->analyzeMessage(nUnicode::ALTERNATE_UTF8, 3u);
            return true;
        }
    }
    return false;
}

void sGUIExt::setupIconFont(u8 uType) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        const ARC_TAGID cmn_arc_tag = rArchiveListArray::convTagId("gui_cmn");
        ARC_TAGID t0 = rArchiveListArray::convTagId("gui_cmn_ps4");
        sArchiveManager* t1 = sArchiveManager::getInstance();
        rGUIIconInfo* pIconRes = static_cast<rGUIIconInfo*>(t1->createRes(cmn_arc_tag, rArchiveListArray::convSearchId((uType == 0) ? "RES_ID_DDOBTN_GII" : "RES_ID_DDOBTN_PC_GII"), 1u, false));
        sGUI::getInstance()->setIconInfo(pIconRes);
        if (pIconRes != nullptr) {
            pIconRes->release();
            sArchiveManager* t2 = sArchiveManager::getInstance();
            if (uType != 0) {
                cResource* t3 = t2->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_BUTTON_PC_GFD"), 1u, false);
                sGUI::getInstance()->setIconFont(static_cast<rGUIFont*>(t3));
                if (t3 != nullptr) {
                    t3->release();
                }
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            } else {
                cResource* t3 = t2->createRes(t0, rArchiveListArray::convSearchId("RES_ID_BUTTON_PS4_GFD"), 1u, false);
                sGUI::getInstance()->setIconFont(static_cast<rGUIFont*>(t3));
                if (t3 != nullptr) {
                    t3->release();
                }
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            }
        } else {
            sArchiveManager* t2 = sArchiveManager::getInstance();
            if (uType != 0) {
                cResource* t3 = t2->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_BUTTON_PC_GFD"), 1u, false);
                sGUI::getInstance()->setIconFont(static_cast<rGUIFont*>(t3));
                if (t3 != nullptr) {
                    t3->release();
                }
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            } else {
                cResource* t3 = t2->createRes(t0, rArchiveListArray::convSearchId("RES_ID_BUTTON_PS4_GFD"), 1u, false);
                sGUI::getInstance()->setIconFont(static_cast<rGUIFont*>(t3));
                if (t3 != nullptr) {
                    t3->release();
                }
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            }
        }
    } else {
        const ARC_TAGID cmn_arc_tag = rArchiveListArray::convTagId("gui_cmn");
        ARC_TAGID t0 = rArchiveListArray::convTagId("gui_cmn_ps4");
        sArchiveManager* t1 = sArchiveManager::getInstance();
        rGUIIconInfo* pIconRes = static_cast<rGUIIconInfo*>(t1->createRes(cmn_arc_tag, rArchiveListArray::convSearchId((uType == 0) ? "RES_ID_DDOBTN_GII" : "RES_ID_DDOBTN_PC_GII"), 1u, false));
        sGUI::getInstance()->setIconInfo(pIconRes);
        if (pIconRes != nullptr) {
            pIconRes->release();
            sArchiveManager* t2 = sArchiveManager::getInstance();
            if (uType != 0) {
                cResource* t3 = t2->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_BUTTON_PC_GFD"), 1u, false);
                sGUI::getInstance()->setIconFont(static_cast<rGUIFont*>(t3));
                if (t3 != nullptr) {
                    t3->release();
                }
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            } else {
                cResource* t3 = t2->createRes(t0, rArchiveListArray::convSearchId("RES_ID_BUTTON_PS4_GFD"), 1u, false);
                sGUI::getInstance()->setIconFont(static_cast<rGUIFont*>(t3));
                if (t3 != nullptr) {
                    t3->release();
                }
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            }
        } else {
            sArchiveManager* t2 = sArchiveManager::getInstance();
            if (uType != 0) {
                cResource* t3 = t2->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_BUTTON_PC_GFD"), 1u, false);
                sGUI::getInstance()->setIconFont(static_cast<rGUIFont*>(t3));
                if (t3 != nullptr) {
                    t3->release();
                }
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            } else {
                cResource* t3 = t2->createRes(t0, rArchiveListArray::convSearchId("RES_ID_BUTTON_PS4_GFD"), 1u, false);
                sGUI::getInstance()->setIconFont(static_cast<rGUIFont*>(t3));
                if (t3 != nullptr) {
                    t3->release();
                }
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void sGUIExt::loadResidentResource() {
    DDON_STUB("sGUIExt::loadResidentResource")
    /* stub */
}

void sGUIExt::setupResidentUnit() {
    // Approximate from the ELF
    mMouse.createGUI();
    if (mpGUIIndicator != nullptr) {
        mpGUIIndicator->kill();
        mpGUIIndicator = nullptr;
    }
    uGUIIndicator* t0 = new (16u) uGUIIndicator;
    if ((mpGUIIndicator = t0) != nullptr) {
        unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16) = t2 & 0xFFFFBFFFu;
        if ((t2 & 18439u) == 18434) {
            t0->callbackChangeVisibleTrueToFalse();
        }
        sUnit::getInstance()->addBottom(LINE_17, static_cast<cUnit*>(mpGUIIndicator), sUnitExt::GPT_UI_MAIN);
    }
    if (mpGUINetIndicator != nullptr) {
        mpGUINetIndicator->kill();
        mpGUINetIndicator = nullptr;
    }
    uGUIIndicator* t3 = new (16u) uGUIIndicator;
    if ((mpGUINetIndicator = t3) != nullptr) {
        unsigned int t5 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t3) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t3) + 16) = t5 & 0xFFFFBFFFu;
        if ((t5 & 18439u) == 18434) {
            t3->callbackChangeVisibleTrueToFalse();
        }
        uGUIIndicator* v5_2;
        if (mpGUINetIndicator == nullptr) {
            v5_2 = nullptr;
        } else {
            mpGUINetIndicator->mType = 2;
            v5_2 = mpGUINetIndicator;
        }
        sUnit::getInstance()->addBottom(LINE_17, static_cast<cUnit*>(v5_2), sUnitExt::GPT_UI_MAIN);
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPointer != nullptr) {
        mpGUIPointer->kill();
        mpGUIPointer = nullptr;
    }
    uGUIPointer* t6 = new (16u) uGUIPointer;
    if ((mpGUIPointer = t6) == nullptr) {
        mpGUIPointer;
    } else {
        sUnit::getInstance()->addBottom(LINE_17, static_cast<cUnit*>(t6), sUnitExt::GPT_UI_NOSTOP);
    }
    if (mpGUILoading != nullptr) {
        mpGUILoading->kill();
        mpGUILoading = nullptr;
    }
    uGUILoading* t7 = new (16u) uGUILoading;
    if ((mpGUILoading = t7) == nullptr) {
        mpGUILoading;
    } else {
        sUnit::getInstance()->addBottom(LINE_17, static_cast<cUnit*>(t7), sUnitExt::GPT_UI_NOSTOP);
    }
    if (mpGUIInfo != nullptr) {
        mpGUIInfo->kill();
        mpGUIInfo = nullptr;
    }
    uGUIInfo* t8 = new (16u) uGUIInfo;
    if ((mpGUIInfo = t8) == nullptr) {
        mpGUIInfo;
    } else {
        sUnit::getInstance()->addBottom(LINE_17, static_cast<cUnit*>(t8), sUnitExt::GPT_UI_MAIN);
    }
    createInputText();
    if (mpGUIBrowserBG != nullptr) {
        mpGUIBrowserBG->kill();
        mpGUIBrowserBG = nullptr;
    }
    uGUIBrowserBG* t9 = new (16u) uGUIBrowserBG;
    if ((mpGUIBrowserBG = t9) != nullptr) {
        sUnit::getInstance()->addBottom(LINE_17, static_cast<cUnit*>(t9), sUnitExt::GPT_UI_MAIN);
        sBrowser::getInstance()->setJSCallback_jumpSetSizeByType(static_cast<MtObject*>(this), static_cast<sBrowser::JSCallback_jumpSetSizeByType>(&::sGUIExt::browserCallBack));
        return;
    }
}

__attribute__((weak)) void sGUIExt::setupGUICursorPointer() {
    DDON_STUB("sGUIExt::setupGUICursorPointer")
    /* stub */
}

__attribute__((weak)) void sGUIExt::deleteResidentResource() {
    DDON_STUB("sGUIExt::deleteResidentResource")
    /* stub */
}

void sGUIExt::killResidentUnit() {
    // Approximate from the ELF
    if (mMouse.mpGUI != nullptr) {
        mMouse.mpGUI->kill();
        mMouse.mpGUI = nullptr;
    }
    if (mMouse.mpGUIMOC != nullptr) {
        mMouse.mpGUIMOC->kill();
        mMouse.mpGUIMOC = nullptr;
    }
    if (mpGUIIndicator != nullptr) {
        mpGUIIndicator->kill();
        mpGUIIndicator = nullptr;
    }
    if (mpGUINetIndicator != nullptr) {
        mpGUINetIndicator->kill();
        mpGUINetIndicator = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPointer != nullptr) {
        mpGUIPointer->kill();
        mpGUIPointer = nullptr;
    }
    if (mpGUILoading != nullptr) {
        mpGUILoading->kill();
        mpGUILoading = nullptr;
    }
    if (mpGUIInfo != nullptr) {
        mpGUIInfo->kill();
        mpGUIInfo = nullptr;
    }
    if (mpGUIInputText != nullptr) {
        mpGUIInputText->kill();
        mpGUIInputText = nullptr;
    }
    if (mpGUIPopCnvWnd != nullptr) {
        mpGUIPopCnvWnd->kill();
        mpGUIPopCnvWnd = nullptr;
    }
    if (mpGUIBrowserBG != nullptr) {
        mpGUIBrowserBG->kill();
        mpGUIBrowserBG = nullptr;
    }
}

__attribute__((weak)) MT_CTSTR sGUIExt::getNormalSkillName(u32 job_id, u32 index) {
    sGUIExt* const t1 = static_cast<sGUIExt*>(sGUI::getInstance());
    const cAcquirement::cNormalSkillData* pData = static_cast<cAcquirement::cNormalSkillData*>(t1->getSkillDataBase(t1->mpNormalSkillData, job_id));
    if (pData != nullptr) {
        const u32 t2 = pData->getMsgIndex(index);
        const u32 t3 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(job_id));
        if (t3 <= 9u) {
            if (mpMsgNormalSkill[t3] != nullptr) {
                if (mpMsgNormalSkill[t3]->mMessageNum > t2) {
                    return mpMsgNormalSkill[t3]->rGUIMessage::getMessage(t2);
                }
            }
        }
    }
    return "";
}

MT_CTSTR sGUIExt::getNormalSkillNameFromMsgIndex(u32 job_id, u32 msg_index) {
    const u32 res_index = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(job_id));
    if (res_index <= 9u) {
        if (mpMsgNormalSkill[res_index] != nullptr) {
            if (msg_index < mpMsgNormalSkill[res_index]->mMessageNum) {
                return mpMsgNormalSkill[res_index]->rGUIMessage::getMessage(msg_index);
            }
        }
    }
    return "";
}

__attribute__((weak)) MT_CTSTR sGUIExt::getCustomSkillName(u32 job_id, u32 skill_id) {
    DDON_STUB("sGUIExt::getCustomSkillName")
    return {};
}

__attribute__((weak)) MT_CTSTR sGUIExt::getAbilityName(u32 ability_id) {
    const cGUIExtNetMgr::BasicAbilityInfo& info = static_cast<sGUIExt*>(sGUI::getInstance())->mNetMgr.getAbilityParam(ability_id);
    if (mpMsgAbility != nullptr) {
        if (info.mMsgIndex < mpMsgAbility->mMessageNum) {
            return mpMsgAbility->getMessage(info.mMsgIndex);
        }
    }
    return "";
}

__attribute__((weak)) MT_CTSTR sGUIExt::getAbilityExplain(rGUIMessage* pRes, u32 ability_id) {
    const cGUIExtNetMgr::BasicAbilityInfo& info = static_cast<sGUIExt*>(sGUI::getInstance())->mNetMgr.getAbilityParam(ability_id);
    if (pRes != nullptr) {
        if (info.mMsgIndex < pRes->mMessageNum) {
            return pRes->getMessage(info.mMsgIndex);
        }
    }
    return "";
}

MT_CTSTR sGUIExt::getStageName(u32 uMsgId) {
    if (mpMsgStageName != nullptr) {
        if (uMsgId < mpMsgStageName->mMessageNum) {
            return mpMsgStageName->getMessage(uMsgId);
        }
    }
    return "";
}

__attribute__((weak)) MT_CTSTR sGUIExt::getAreaNameFromId(u32 area_id) {
    DDON_STUB("sGUIExt::getAreaNameFromId")
    return {};
}

__attribute__((weak)) MT_CTSTR sGUIExt::getLandNameFromId(u32 land_id) {
    DDON_STUB("sGUIExt::getLandNameFromId")
    return {};
}

MT_CTSTR sGUIExt::getJobName(u32 job_id) {
    // Approximate from the ELF
    const nGUIExt::JobParam* const job_param = cGUIUtility::GetJobParamFromJobId(job_id);
    if (job_param != nullptr) {
        rGUIMessage* t0 = mpMsgJobName;
        if (t0 != nullptr) {
            const u32 job_name_msg_id = job_param->mJobNameMsgId;
            if (job_name_msg_id < t0->mMessageNum) {
                if (job_name_msg_id != 0xFFFFFFFFu) {
                    const rGUIMessage::INDEX* t1 = t0->getIndex(job_name_msg_id);
                    if (t1 != nullptr) {
                        return t0->getMessage(t1->index);
                    } else {
                        return "";
                    }
                } else {
                    return "";
                }
            } else {
                return "";
            }
        } else {
            return "";
        }
    } else {
        return "";
    }
}

MT_CTSTR sGUIExt::getWeaponCtgrName(u32 uWeaponCtgr) {
    static const u32 tblMsgIdx[15] = {
        0,
        1,
        2,
        3,
        4,
        5,
        6,
        7,
        8,
        9,
        0,
        10,
        11,
        12,
        0,
    };
    // Approximate from the ELF
    if (uWeaponCtgr <= 14u) {
        rGUIMessage* t0 = mpMsgWeaponCtgrName;
        if (t0 != nullptr) {
            if (tblMsgIdx[uWeaponCtgr] < t0->mIndexNum) {
                const rGUIMessage::INDEX* t1 = t0->getIndex(tblMsgIdx[uWeaponCtgr]);
                if (t1 != nullptr) {
                    return t0->getMessage(t1->index);
                } else {
                    return "";
                }
            } else {
                return "";
            }
        } else {
            return "";
        }
    } else {
        return "";
    }
}

MT_CTSTR sGUIExt::getAchievementName(u32 achievement_id) {
    return cGUIUtility::GetMsgFromIndexName(mpMsgAchievementName, "ACHIEVEMENT_NAME_%d", achievement_id);
}

__attribute__((weak)) bool sGUIExt::isCustomSkillMsg(MT_CTSTR str, u32 job_id) {
    DDON_STUB("sGUIExt::isCustomSkillMsg")
    return {};
}

u32 sGUIExt::getWarpInfoNum() {
    if (mpWarpLocation != nullptr) {
        return mpWarpLocation->getDataNum();
    } else {
        return 0;
    }
}

const cWarpLocation* sGUIExt::getWarpInfo(u32 idx) {
    if (mpWarpLocation != nullptr) {
        return mpWarpLocation->getData(idx);
    } else {
        return nullptr;
    }
}

const cAchievementData* sGUIExt::getAchievementData(u32 achievement_id) {
    // Approximate from the ELF
    cAchievementData* v2_0;
    if (mpAchievement == nullptr) {
        v2_0 = nullptr;
    } else {
        if (mpAchievement->getDataNum() == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cAchievementData* t0 = mpAchievement->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mID == achievement_id) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < mpAchievement->getDataNum()) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

void sGUIExt::loadCustomSkillData(u32 job_id) {
    mpNowJobCustomSkillData->load(job_id);
}

__attribute__((weak)) cAcquirement::cCustomSkillData* sGUIExt::getCustomSkillData(u32 job_id) {
    DDON_STUB("sGUIExt::getCustomSkillData")
    return nullptr;
}

__attribute__((weak)) cAcquirement::cNormalSkillData* sGUIExt::getNormalSkillData(u32 job_id) {
    DDON_STUB("sGUIExt::getNormalSkillData")
    return nullptr;
}

void sGUIExt::releaseSkillData() {
    mpNowJobCustomSkillData->release();
    mpCustomSkillData[0]->cAcquirement::cSkillDataBase::release();
    mpNormalSkillData[0]->cAcquirement::cSkillDataBase::release();
    mpCustomSkillData[1]->cAcquirement::cSkillDataBase::release();
    mpNormalSkillData[1]->cAcquirement::cSkillDataBase::release();
    mpCustomSkillData[2]->cAcquirement::cSkillDataBase::release();
    mpNormalSkillData[2]->cAcquirement::cSkillDataBase::release();
}

__attribute__((weak)) cAcquirement::cSkillDataBase* sGUIExt::getSkillDataBase(cAcquirement::cSkillDataBase* (&Array)[3], u32 job_id) {
    DDON_STUB("sGUIExt::getSkillDataBase")
    return nullptr;
}

u32 sGUIExt::getCharacterEditMode() {
    // Approximate from the ELF
    cUnit* v0_3 = mpUnitCharacterEdit;
    nGUIExt::CHARA_EDIT v2_8;
    if (v0_3 == nullptr) {
        v2_8 = nGUIExt::CHARA_EDIT_NONE;
    } else {
        const MtDTI& t0 = v0_3->getDTI();
        MT_CTSTR v0_1 = uCharacterEdit::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                uCharacterEdit* pEdit = static_cast<uCharacterEdit*>(v0_3);
                v2_8 = pEdit->getEdit();
                return static_cast<u32>(v2_8);
            }
        }
        v2_8 = nGUIExt::CHARA_EDIT_NONE;
    }
    return static_cast<u32>(v2_8);
}

void sGUIExt::deleteTelop() {
    if (mpGUITelop == nullptr) {
        return;
    }
    mpGUITelop->kill();
    mpGUITelop = nullptr;
}

__attribute__((weak)) void sGUIExt::createTelopFSM(MT_CTSTR name, MT_CTSTR msg, f32 fTimer) {
    if (mpGUITelop != nullptr) {
        mpGUITelop->kill();
        mpGUITelop = nullptr;
    }
    mpGUITelop = new (16u) uGUITelop;
    sUnit::getInstance()->addBottom(LINE_18, mpGUITelop, sUnitExt::GPT_UI_SUB);
    if (mpGUITelop != nullptr) {
        mpGUITelop->mEndType = uGUIBase::ENDTYPE_EXIT;
        mpGUITelop->setType(uGUITelop::TYPE_FSM);
        mpGUITelop->setNameNpc(name, 0u);
        mpGUITelop->setMessage(msg, 0u);
        mpGUITelop->setCntSkipChk(fTimer, 0u);
    }
}

void sGUIExt::addTelopFSM(MT_CTSTR name, MT_CTSTR msg, f32 fTimer) {
    if (mpGUITelop == nullptr) {
        return;
    }
    u32 uPageNum = mpGUITelop->getPageNum();
    mpGUITelop->setNameNpc(name, uPageNum);
    mpGUITelop->setMessage(msg, uPageNum);
    mpGUITelop->setCntSkipChk(fTimer, uPageNum);
}

bool sGUIExt::isTelopFSMEnd() {
    if (mpGUITelop != nullptr) {
        return mpGUITelop->mResult == uGUIBase::RESULT_EXIT;
    } else {
        return true;
    }
}

void sGUIExt::setVisibleTelop(bool b) {
    // Approximate from the ELF
    if (mpGUITelop == nullptr) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUITelop) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUITelop) + 16) = !b ? (t0 & 0xFFFFBFFFu) : (t0 | 16384u);
    if ((t0 & 18439u) != 18434) {
        return;
    }
    if (((!b ? (t0 & 0xFFFFBFFFu) : (t0 | 16384u)) & 18439u) == 18434) {
        return;
    }
    mpGUITelop->callbackChangeVisibleTrueToFalse();
}

u32 sGUIExt::getTelopCurrentPage() {
    if (mpGUITelop != nullptr) {
        return mpGUITelop->getCurrentPage();
    } else {
        return 0;
    }
}

u32 sGUIExt::getTelopFinalPageIdx() {
    if (mpGUITelop != nullptr) {
        return mpGUITelop->getFinalPageIdx();
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 sGUIExt::getPrioGrpFromIssueIdx(u32 uIssueIdx) {
    DDON_STUB("sGUIExt::getPrioGrpFromIssueIdx")
    return {};
}

u32 sGUIExt::getIssuePriority(u32 uIssueIdx) {
    if (uIssueIdx <= 399u) {
        return mPrioHandle[uIssueIdx].mPrio;
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 sGUIExt::issuePriority(u32 uPrioGrp) {
    DDON_STUB("sGUIExt::issuePriority")
    return {};
}

__attribute__((weak)) void sGUIExt::returnPriority(u32 uIssueIdx) {
    DDON_STUB("sGUIExt::returnPriority")
    /* stub */
}

void sGUIExt::setPrioHandleDistCam(u32 uIssueIdx, f32 fDist) {
    if (uIssueIdx <= 399u) {
        if (mPrioHandle[uIssueIdx].mPrio != 0xFFFFFFFFu) {
            mPrioHandle[uIssueIdx].mDistCam = fDist;
        }
    }
}

__attribute__((weak)) void sGUIExt::requestSE(rSoundRequest* pSndReq, u32 uReqNo) {
    DDON_STUB("sGUIExt::requestSE")
    /* stub */
}

__attribute__((weak)) void sGUIExt::requestSE(u32 uType, u32 uReqNo) {
    DDON_STUB("sGUIExt::requestSE")
    /* stub */
}

__attribute__((weak)) void sGUIExt::bootupGameUI() {
}

void sGUIExt::finishGameUI() {
    mDivItemIcon.clear();
    setReqTutorialAnnounce(ANNOUNCE_TYPE_NONE, false);
}

bool sGUIExt::isBlackOut() {
    // Approximate from the ELF
    if ((sArea::getInstance() != nullptr) && static_cast<sAreaExt*>(sArea::getInstance())->isAreaLoading()) {
        return true;
    }
    if (sGame::getInstance() != nullptr) {
        if (sGame::getInstance()->isFadeEnd()) {
            if (!sGame::getInstance()->isFadeBlack()) {
                return false;
            }
        }
        return true;
    } else {
        return false;
    }
}

uGUIBase* sGUIExt::newSingletonMenu(const MtDTI* pDTI) {
    if (pDTI != nullptr) {
        setSingletonMenu(static_cast<uGUIBase*>(pDTI->newInstance()));
        return mpSingletonMenu;
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void sGUIExt::setSingletonMenu(uGUIBase* p) {
    // Approximate from the ELF
    if (p == nullptr) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpSingletonMenu != nullptr) {
        mpSingletonMenu->kill();
        mpSingletonMenu = nullptr;
    }
    mpSingletonMenu = p;
    sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(p), sUnitExt::GPT_UI_SUB);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::killSingletonMenu() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpSingletonMenu != nullptr) {
        mpSingletonMenu->kill();
        mpSingletonMenu = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sGUIExt::isExitSituationForSingletonMenu() {
    // Approximate from the ELF
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer != nullptr) {
        if (!pPlayer->isDead()) {
            bool t0 = pPlayer->isCanOpenGameMenu();
            return !t0;
        }
    }
    return true;
}

void sGUIExt::noticeUpdateButtonGuide() {
    mUpdateButtonGuideFrame = sMain::getInstance()->getFrameTimer();
}

bool sGUIExt::setActiveNumBox(void* numBox) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mActiveNumBoxId == nullptr) {
        if (numBox != nullptr) {
            mActiveNumBoxId = numBox;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return true;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return false;
}

void sGUIExt::resetActiveNumBox(void* numBox) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (numBox != nullptr) {
        if (numBox == mActiveNumBoxId) {
            mActiveNumBoxId = nullptr;
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sGUIExt::isActiveNumBox() {
    return mActiveNumBoxId != nullptr;
}

void sGUIExt::saveString(u32 Type, MT_CTSTR pString, u32 Arg) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpKeepString != nullptr) {
        mpKeepString->saveString(Type, pString, Arg);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::getSaveString(u32 Type, MtString& OutBuff, u32* pArg) {
    DDON_STUB("sGUIExt::getSaveString")
    /* stub */
}

void sGUIExt::setPS4ShareNG(bool IsNG) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        s32 t0 = mRefCountForPS4ShareNG;
        if (IsNG) {
            mRefCountForPS4ShareNG = t0 + 1;
            if (t0 == 0) {
                sPlatformUtil::getInstance()->setEnable(false, 23u);
            }
        } else {
            if (t0 > 0) {
                mRefCountForPS4ShareNG = t0 - 1;
                if (t0 <= 1) {
                    mRefCountForPS4ShareNG = 0;
                    sPlatformUtil::getInstance()->setEnable(true, 23u);
                    sPlatformUtil::getInstance()->setSharePlayApproveMode(nPlatformUtil::nSharePlay::APPROVE_MODE::SCREEN_ONLY);
                }
            }
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        s32 t0 = mRefCountForPS4ShareNG;
        if (IsNG) {
            mRefCountForPS4ShareNG = t0 + 1;
            if (t0 == 0) {
                sPlatformUtil::getInstance()->setEnable(false, 23u);
            }
        } else {
            if (t0 > 0) {
                mRefCountForPS4ShareNG = t0 - 1;
                if (t0 <= 1) {
                    mRefCountForPS4ShareNG = 0;
                    sPlatformUtil::getInstance()->setEnable(true, 23u);
                    sPlatformUtil::getInstance()->setSharePlayApproveMode(nPlatformUtil::nSharePlay::APPROVE_MODE::SCREEN_ONLY);
                }
            }
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

__attribute__((weak)) void sGUIExt::reqWindowActive(const nGUIExt::stWindowActive& WindowActive) {
    DDON_STUB("sGUIExt::reqWindowActive")
    /* stub */
}

void sGUIExt::reqWindowActive(uGUIBase* pGUI) {
    if (pGUI == nullptr) {
        return;
    }
    reqWindowActive(pGUI->mWindowActive);
}

__attribute__((weak)) bool sGUIExt::isWindowActive(const nGUIExt::stWindowActive& WindowActive) {
    DDON_STUB("sGUIExt::isWindowActive")
    return {};
}

__attribute__((weak)) bool sGUIExt::isWindowActiveEx(const nGUIExt::stWindowActive& WindowActive) {
    DDON_STUB("sGUIExt::isWindowActiveEx")
    return {};
}

__attribute__((weak)) void sGUIExt::offWindowActive(const nGUIExt::stWindowActive& WindowActive) {
    DDON_STUB("sGUIExt::offWindowActive")
    /* stub */
}

__attribute__((weak)) void sGUIExt::eraseHistoryWindowActive(const nGUIExt::stWindowActive& WindowActive) {
    DDON_STUB("sGUIExt::eraseHistoryWindowActive")
    /* stub */
}

__attribute__((weak)) s32 sGUIExt::getWindowActiveMgrNo() {
    DDON_STUB("sGUIExt::getWindowActiveMgrNo")
    return {};
}

__attribute__((weak)) void sGUIExt::releaseWindowActiveMgrNo(nGUIExt::stWindowActive& WindowActive) {
    DDON_STUB("sGUIExt::releaseWindowActiveMgrNo")
    /* stub */
}

__attribute__((weak)) void sGUIExt::mgrWindowActive() {
    DDON_STUB("sGUIExt::mgrWindowActive")
    /* stub */
}

__attribute__((weak)) void sGUIExt::offWindowActiveCore(const nGUIExt::stWindowActive& WindowActive) {
    DDON_STUB("sGUIExt::offWindowActiveCore")
    /* stub */
}

__attribute__((weak)) void sGUIExt::reqUseItemFromUI(sItemManager::cItemBag* pItemBag, MT_CTSTR UID, u32 uNum) {
    DDON_STUB("sGUIExt::reqUseItemFromUI")
    /* stub */
}

__attribute__((weak)) sItemManager::stRequest* sGUIExt::reqDeleteItemsFromUI(sItemManager::cItemBag* pItemBag, StorageItemUIDListVec& itemArray) {
    DDON_STUB("sGUIExt::reqDeleteItemsFromUI")
    return nullptr;
}

__attribute__((weak)) sItemManager::stRequest* sGUIExt::reqSellItemsFromUI(sItemManager::cItemBag* pItemBag, StorageItemUIDListVec& itemArray) {
    DDON_STUB("sGUIExt::reqSellItemsFromUI")
    return nullptr;
}

__attribute__((weak)) sItemManager::stRequest* sGUIExt::reqMoveItemFromUI(sItemManager::cItemBag* pItemBag, nItem::E_STORAGE_TYPE from, nItem::E_STORAGE_TYPE to, MT_CTSTR UID, u32 uNum, s32 uTargetSlotNo) {
    DDON_STUB("sGUIExt::reqMoveItemFromUI")
    return nullptr;
}

__attribute__((weak)) sItemManager::stRequest* sGUIExt::reqMoveItemsFromUI(sItemManager::cItemBag* pItemBag, nItem::E_STORAGE_TYPE uBaseNo, MoveItemUIDFromToVec& itemArray) {
    DDON_STUB("sGUIExt::reqMoveItemsFromUI")
    return nullptr;
}

__attribute__((weak)) sItemManager::stRequest* sGUIExt::reqGetItemFromPickUI(u32 type, sItemManager::cItemBag* pItemBag, sGUIExt::stGatheringData* pData) {
    DDON_STUB("sGUIExt::reqGetItemFromPickUI")
    return nullptr;
}

__attribute__((weak)) sItemManager::stRequest* sGUIExt::reqExchangeItemFromUI(sItemManager::cItemBag* pItemBag, MoveItemUIDFromToVec& itemArray) {
    DDON_STUB("sGUIExt::reqExchangeItemFromUI")
    return nullptr;
}

__attribute__((weak)) void sGUIExt::useItemReflection(rItemList::rParam* pParam, bool* isBsRecover, bool isPawn) {
    DDON_STUB("sGUIExt::useItemReflection")
    /* stub */
}

__attribute__((weak)) void sGUIExt::callbackUseItemReq(void* param) {
    DDON_STUB("sGUIExt::callbackUseItemReq")
    /* stub */
}

__attribute__((weak)) void sGUIExt::callbackUseItemReqSubPawnRecoverOCD(u32 ocd, u32 itemKindType) {
    DDON_STUB("sGUIExt::callbackUseItemReqSubPawnRecoverOCD")
    /* stub */
}

__attribute__((weak)) void sGUIExt::callbackUseItemReqSubPawnCatchOCD(u32 ocd, u32 itemKindType, f32 itemKindParam) {
    DDON_STUB("sGUIExt::callbackUseItemReqSubPawnCatchOCD")
    /* stub */
}

__attribute__((weak)) void sGUIExt::callbackDeleteItemReq(void* param) {
    DDON_STUB("sGUIExt::callbackDeleteItemReq")
    /* stub */
}

__attribute__((weak)) void sGUIExt::callbackSellItemReq(void* param) {
    DDON_STUB("sGUIExt::callbackSellItemReq")
    /* stub */
}

__attribute__((weak)) void sGUIExt::callbackMoveItemReq(void* param) {
    DDON_STUB("sGUIExt::callbackMoveItemReq")
    /* stub */
}

__attribute__((weak)) void sGUIExt::callbackGetItemFromOmReq(void* param) {
    if (param != nullptr) {
        const s32 err_code = static_cast<sItemManager::stRequest*>(param)->mErrCode;
        if (err_code < 0) {
            MT_CTSTR t1 = "";
            rGUIMessage* t2 = mpMsgSystemLog;
            if (t2 != nullptr) {
                const rGUIMessage::INDEX* t3 = t2->getIndex(0x8eu);
                if (t3 != nullptr) {
                    t1 = t2->getMessage(t3->index);
                }
            }
            requestAnnounce(t1, uGUIAnnounce::COLOR_RED, nullptr, nullptr, 0, 0, true);
    
            sChat* t4 = sChat::getInstance();
            MT_CTSTR t5 = "";
            rGUIMessage* t6 = mpMsgSystemLog;
            if (t6 != nullptr) {
                const rGUIMessage::INDEX* t7 = t6->getIndex(0x8eu);
                if (t7 != nullptr) {
                    t5 = t6->getMessage(t7->index);
                }
            }
            t4->addMessage(t5, sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true,
                           nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        }
    }
    mItemCBF &= ~ITEMCBF_GET;
}

__attribute__((weak)) void sGUIExt::callbackExchangeItemReq(void* param) {
    DDON_STUB("sGUIExt::callbackExchangeItemReq")
    /* stub */
}

__attribute__((weak)) void sGUIExt::callbackRewardReceive(void* param) {
    DDON_STUB("sGUIExt::callbackRewardReceive")
    /* stub */
}

__attribute__((weak)) void sGUIExt::callbackSuppliesReceive(void* param) {
    sItemManager::stRequest* pParam = static_cast<sItemManager::stRequest*>(param);
    if (pParam != nullptr && pParam->mErrCode < 0) {
        MT_CTSTR t1 = "";
        rGUIMessage* t2 = mpMsgSystemLog;
        if (t2 != nullptr) {
            const rGUIMessage::INDEX* t3 = t2->getIndex(0x8eu);
            if (t3 != nullptr) {
                t1 = t2->getMessage(t3->index);
            }
        }
        requestAnnounce(t1, uGUIAnnounce::COLOR_RED, nullptr, nullptr, 0, 0, true);
    
        sChat* t4 = sChat::getInstance();
        MT_CTSTR t5 = "";
        rGUIMessage* t6 = mpMsgSystemLog;
        if (t6 != nullptr) {
            const rGUIMessage::INDEX* t7 = t6->getIndex(0x8eu);
            if (t7 != nullptr) {
                t5 = t6->getMessage(t7->index);
            }
        }
        t4->addMessage(t5, sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true,
                       nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
    }
    mItemCBF &= ~ITEMCBF_SUPPLIES;
}

__attribute__((weak)) void sGUIExt::setChangeEquipParam(u32 slot, cItemParam* pParam) {
    if (slot - 17u < 2u) {
        return;
    }
    const u32 index = cEquipData::convEquipCateToIndex(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(slot));
    if (index > 14) {
        return;
    }
    sGUIExt::stChangeEquipInfo& info = mChangeEquip[index];
    info.mpItemParam = nullptr;
    info.mIsRemove = false;
    if (pParam == nullptr) {
        info.mIsRemove = true;
        return;
    }
    u32 t1 = 13;
    const u32 t3 = pParam->getItemNo();
    const rItemList::rItemParam* t2 = sItemManager::getInstance()->getItemParam(t3);
    if (t2 != nullptr) {
        t1 = t2->getEquipCategory();
    }
    switch (slot) {
    case nCharacterData::EQUIP_SLOT_WEP_MAIN:
        if (t1 == 1) {
            info.mpItemParam = pParam;
        }
        break;
    case nCharacterData::EQUIP_SLOT_WEP_SUB:
        if (t1 == 2) {
            info.mpItemParam = pParam;
        }
        break;
    case nCharacterData::EQUIP_SLOT_ARMOR_HELM:
        if (t1 == 3) {
            info.mpItemParam = pParam;
        }
        break;
    case nCharacterData::EQUIP_SLOT_ARMOR_BODY:
        if (t1 == 4) {
            info.mpItemParam = pParam;
        }
        break;
    case nCharacterData::EQUIP_SLOT_WEAR_BODY:
        if (t1 == 5) {
            info.mpItemParam = pParam;
        }
        break;
    case nCharacterData::EQUIP_SLOT_ARMOR_ARM:
        if (t1 == 6) {
            info.mpItemParam = pParam;
        }
        break;
    case nCharacterData::EQUIP_SLOT_ARMOR_LEG:
        if (t1 == 7) {
            info.mpItemParam = pParam;
        }
        break;
    case nCharacterData::EQUIP_SLOT_WEAR_LEG:
        if (t1 == 8) {
            info.mpItemParam = pParam;
        }
        break;
    case nCharacterData::EQUIP_SLOT_ACCESSORY:
        if (t1 == 9) {
            info.mpItemParam = pParam;
        }
        break;
    case nCharacterData::EQUIP_SLOT_JEWELRY1:
    case nCharacterData::EQUIP_SLOT_JEWELRY2:
    case nCharacterData::EQUIP_SLOT_JEWELRY3:
    case nCharacterData::EQUIP_SLOT_JEWELRY4:
    case nCharacterData::EQUIP_SLOT_JEWELRY5:
        if (t1 == 10) {
            info.mpItemParam = pParam;
        }
        break;
    case nCharacterData::EQUIP_SLOT_LANTERN:
        if (t1 == 11) {
            info.mpItemParam = pParam;
        }
        break;
    }
}

__attribute__((weak)) void sGUIExt::requestChangeEquip(u32 bagType, nCharacterData::EQUIP_TYPE equipType, u32 pawnId) {
    DDON_STUB("sGUIExt::requestChangeEquip")
    /* stub */
}

__attribute__((weak)) void sGUIExt::callbackEquipChange(void* param) {
    sGUIExt* t1 = static_cast<sGUIExt*>(sGUI::getInstance());
    
    if (t1->mpEquipList != nullptr) {
        delete t1->mpEquipList;
        t1->mpEquipList = nullptr;
    }
    
    memset(static_cast<void*>(t1->mChangeEquip), 0, sizeof(t1->mChangeEquip));
}

__attribute__((weak)) u32 sGUIExt::getEquipSlotTableIndexFromEquipSlotType(u32 equip_slot_type) {
    DDON_STUB("sGUIExt::getEquipSlotTableIndexFromEquipSlotType")
    return {};
}

void sGUIExt::callbackJobChange(void* param) {
    // Approximate from the ELF
    static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF = static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF & 0xFFFFFBFFu;
}

u32 sGUIExt::requestGetJobChangeList(bool isForceUpdate) {
    // Approximate from the ELF
    if (!isForceUpdate && (mNetMgr.getJobChangeList().mLength != 0)) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[10].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 10;
}

u32 sGUIExt::requestGetCustomSkillParam(u32 job_id, bool isForceUpdate) {
    // Approximate from the ELF
    if (((static_cast<unsigned long>(mNetMgr.mData.ReleasedJobBit) >> static_cast<unsigned long>(job_id & 31u)) & 1ul) != 0) {
        if (!isForceUpdate && mNetMgr.isReceiveCustomSkillParam(job_id)) {
            return 0;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        mNetMgr.mReqData[1].Bit = static_cast<unsigned int>(static_cast<unsigned long>(mNetMgr.mReqData[1].Bit) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(job_id) & 31)));
        mNetMgr.mReqData[1].IsRequest = true;
        mNetMgr.mIsComplete = false;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return 1;
    } else {
        return 0;
    }
}

u32 sGUIExt::requestGetAbilityParam(u32 job_id, bool isForceUpdate) {
    // Approximate from the ELF
    if (job_id != 0) {
        if (((static_cast<unsigned long>(mNetMgr.mData.ReleasedJobBit) >> static_cast<unsigned long>(job_id & 31u)) & 1ul) != 0) {
            if (!isForceUpdate && (((static_cast<unsigned long>(mNetMgr.mData.ReceiveAbilityParam) >> static_cast<unsigned long>(job_id & 31u)) & 1ul) != 0)) {
                return 0;
            }
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            mNetMgr.mReqData[2].Bit = static_cast<unsigned int>(static_cast<unsigned long>(mNetMgr.mReqData[2].Bit) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(job_id) & 31)));
            mNetMgr.mReqData[2].IsRequest = true;
            mNetMgr.mIsComplete = false;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return 2;
        } else {
            return 0;
        }
    } else {
        if (!isForceUpdate && (((static_cast<unsigned long>(mNetMgr.mData.ReceiveAbilityParam) >> static_cast<unsigned long>(job_id & 31u)) & 1ul) != 0)) {
            return 0;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        mNetMgr.mReqData[2].Bit = mNetMgr.mReqData[2].Bit | 2048u;
        mNetMgr.mReqData[2].IsRequest = true;
        mNetMgr.mIsComplete = false;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return 2;
    }
}

u32 sGUIExt::requestGetLearnedCustomSkill(bool isForceUpdate) {
    // Approximate from the ELF
    if (mNetMgr.mData.ReceiveCustomSkill && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[3].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 3;
}

u32 sGUIExt::requestGetLearnedNormalSkill(bool isForceUpdate) {
    // Approximate from the ELF
    if (mNetMgr.mData.ReceiveNormalSkill && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[4].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 4;
}

u32 sGUIExt::requestGetLearnedAbility(bool isForceUpdate) {
    // Approximate from the ELF
    if (mNetMgr.mData.ReceiveAbility && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[5].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 5;
}

u32 sGUIExt::requestGetSetCustomSkill(u32 job_id, bool isForceUpdate) {
    // Approximate from the ELF
    if (((static_cast<unsigned long>(mNetMgr.mData.ReleasedJobBit) >> static_cast<unsigned long>(job_id & 31u)) & 1ul) != 0) {
        if (((static_cast<unsigned long>(mNetMgr.mData.ReceiveSetCustomSkill) & (1ul << static_cast<unsigned long>(static_cast<unsigned char>(job_id) & 31))) != 0) && !isForceUpdate) {
            return 0;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        mNetMgr.mReqData[6].Bit = static_cast<unsigned int>(static_cast<unsigned long>(mNetMgr.mReqData[6].Bit) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(job_id) & 31)));
        mNetMgr.mReqData[6].IsRequest = true;
        mNetMgr.mIsComplete = false;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return 6;
    } else {
        return 0;
    }
}

u32 sGUIExt::requestGetSetAbility(bool isForceUpdate) {
    // Approximate from the ELF
    if (mNetMgr.mData.ReceiveSetAbility && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[7].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 7;
}

u32 sGUIExt::requestGetPresetAbility(bool isForceUpdate) {
    // Approximate from the ELF
    if (mNetMgr.mData.ReceivePresetAbility && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[8].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 8;
}

u32 sGUIExt::requestGetAbilityCost(bool isForceUpdate) {
    // Approximate from the ELF
    if (mNetMgr.mData.ReceiveAbilityCost && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[9].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 9;
}

u32 sGUIExt::requestGetDogmaOrb(bool isForceUpdate) {
    // Approximate from the ELF
    if (mNetMgr.mData.ReceiveDogmaOrb && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[11].Param = 0;
    mNetMgr.mReqData[11].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 11;
}

u32 sGUIExt::requestGetOrbGainExtendParam(bool isForceUpdate) {
    // Approximate from the ELF
    if (mNetMgr.mData.ReceiveOrbGainExtendParam && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[12].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 12;
}

u32 sGUIExt::requestGetPawnDogmaOrb(u32 PawnId, bool isForceUpdate) {
    // Approximate from the ELF
    if (mNetMgr.mData.ReceiveDogmaOrb && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[13].Param = PawnId;
    mNetMgr.mReqData[13].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 13;
}

u32 sGUIExt::requestGetPawnLearnedCustomSkill(u32 pawn_id, bool isForceUpdate) {
    // Approximate from the ELF
    checkPawnSkillReceiveId(pawn_id);
    if (mNetMgr.mData.ReceivePawnCustomSkill && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[14].Param = pawn_id;
    mNetMgr.mReqData[14].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 14;
}

u32 sGUIExt::requestGetPawnLearnedNormalSkill(u32 pawn_id, bool isForceUpdate) {
    // Approximate from the ELF
    checkPawnSkillReceiveId(pawn_id);
    if (mNetMgr.mData.ReceivePawnNormalSkill && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[15].Param = pawn_id;
    mNetMgr.mReqData[15].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 15;
}

u32 sGUIExt::requestGetPawnLearnedAbility(u32 pawn_id, bool isForceUpdate) {
    // Approximate from the ELF
    checkPawnSkillReceiveId(pawn_id);
    if (mNetMgr.mData.ReceivePawnAbility && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[16].Param = pawn_id;
    mNetMgr.mReqData[16].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 16;
}

u32 sGUIExt::requestGetPawnSetCustomSkill(u32 pawn_id, u32 job_id, bool isForceUpdate) {
    // Approximate from the ELF
    checkPawnSkillReceiveId(pawn_id);
    if ((((static_cast<unsigned long>(mNetMgr.mData.ReceivePawnSetCustomSkill) >> static_cast<unsigned long>(job_id & 31u)) & 1ul) != 0) && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[17].Param = pawn_id;
    mNetMgr.mReqData[17].Bit = static_cast<unsigned int>(static_cast<unsigned long>(mNetMgr.mReqData[17].Bit) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(job_id) & 31)));
    mNetMgr.mReqData[17].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 17;
}

u32 sGUIExt::requestGetPawnSetAbility(u32 pawn_id, bool isForceUpdate) {
    // Approximate from the ELF
    checkPawnSkillReceiveId(pawn_id);
    if (mNetMgr.mData.ReceivePawnSetAbility && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[18].Param = pawn_id;
    mNetMgr.mReqData[18].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 18;
}

u32 sGUIExt::requestGetPawnAbilityCost(u32 pawn_id, bool isForceUpdate) {
    // Approximate from the ELF
    checkPawnSkillReceiveId(pawn_id);
    if (mNetMgr.mData.ReceivePawnAbilityCost && !isForceUpdate) {
        return 0;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[19].Param = pawn_id;
    mNetMgr.mReqData[19].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 19;
}

__attribute__((weak)) void sGUIExt::checkPawnSkillReceiveId(u32 pawn_id) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mNetMgr.mData.ReceiveSkillAbilityPawnId != pawn_id) {
        mNetMgr.mData.ReceiveSkillAbilityPawnId = pawn_id;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        mNetMgr.mData.ReceivePawnSetCustomSkill = 0;
        mNetMgr.mData.ReceivePawnAbilityCost = false;
        mNetMgr.mData.ReceivePawnCustomSkill = false;
        mNetMgr.mData.ReceivePawnNormalSkill = false;
        mNetMgr.mData.ReceivePawnAbility = false;
        mNetMgr.mData.ReceivePawnSetAbility = false;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

u32 sGUIExt::requestSaveArisenCardData(const CDataArisenProfile& Profile) {
    // Approximate from the ELF
    mNetMgr.setArisenCardProfile(Profile);
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[21].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 21;
}

u32 sGUIExt::requestSavePawnCardData(u32 PawnId, const CDataArisenProfile& Profile, MtString& Comment) {
    // Approximate from the ELF
    mNetMgr.setArisenCardProfile(Profile);
    mNetMgr.setArisenCardComment(Comment);
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mNetMgr.mReqData[22].Param = PawnId;
    mNetMgr.mReqData[22].IsRequest = true;
    mNetMgr.mIsComplete = false;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 22;
}

__attribute__((weak)) const JobChangeInfoVec& sGUIExt::getJobChangeList(u32 pawn_id) {
    DDON_STUB("sGUIExt::getJobChangeList")
    __builtin_unreachable();
}

__attribute__((weak)) const JobChangeInfoVec& sGUIExt::getJobReleaseList(u32 pawn_id) {
    DDON_STUB("sGUIExt::getJobReleaseList")
    __builtin_unreachable();
}

__attribute__((weak)) void sGUIExt::getMargeJobChangeList(u32 pawn_id, JobChangeInfoVec& out) {
    DDON_STUB("sGUIExt::getMargeJobChangeList")
    /* stub */
}

bool sGUIExt::isPawnDisableAbility(u32 abilityId) {
    // Approximate from the ELF
    u32 i = 0;
    unsigned short* p3 = &mNetMgr.mData.PawnDisableAbility[0];
    do {
        if ((*p3) == abilityId) {
            return true;
        }
        i += 1u;
        p3 += static_cast<int>(1);
    } while (i <= 47u);
    return false;
}

bool sGUIExt::isLearnedNormalSkill(const NormalSkillParamVec& list, u32 job_id, u32 index) {
    // Approximate from the ELF
    if (list.mLength != 0) {
        u32 i = 0;
        do {
            if (list.mpArray[i] != nullptr) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(list.mpArray[i]) + 8)) == job_id) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(list.mpArray[i]) + 16)) == index) {
                        return true;
                    }
                }
            }
            i += 1u;
        } while (i < list.mLength);
    }
    return false;
}

const CSkillLevelParam* sGUIExt::getCustomSkillLevelParam(const SkillLevelParamVec& list, u32 lv) {
    // Approximate from the ELF
    if (lv == 0) {
        return nullptr;
    }
    if (list.mLength == 0) {
        return nullptr;
    }
    u32 i = 0;
    do {
        if (list.mpArray[i] != nullptr) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(list.mpArray[i]) + 20)) != 0) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(list.mpArray[i]) + 8)) == lv) {
                    return static_cast<const CSkillLevelParam*>(list.mpArray[i]);
                }
            }
        }
        i += 1u;
    } while (i < list.mLength);
    return nullptr;
}

__attribute__((weak)) void sGUIExt::initJobOrbTreeInfo(const MtTypedArray<CDataJobOrbTreeStatus>& list) {
    DDON_STUB("sGUIExt::initJobOrbTreeInfo")
    /* stub */
}

__attribute__((weak)) void sGUIExt::clearJobOrbTreeInfo() {
    DDON_STUB("sGUIExt::clearJobOrbTreeInfo")
    /* stub */
}

const CJobOrbTreeStatus* sGUIExt::getJobOrbTreeInfo(u8 job_id) {
    // Approximate from the ELF
    u8* v0_0 = &mJobOrbTreeInfoList[0].m_ucJobID;
    for (unsigned int i0_1 = 0; i0_1 <= 9u; v0_0 += 16, i0_1 = i0_1 + 1u) {
        if ((*v0_0) == job_id) {
            return &mJobOrbTreeInfoList[i0_1];
        }
    }
    return nullptr;
}

__attribute__((weak)) void sGUIExt::setJobOrbTreeInfo(const CJobOrbTreeStatus& in_info) {
    DDON_STUB("sGUIExt::setJobOrbTreeInfo")
    /* stub */
}

u32 sGUIExt::requestPawnContext(u32 pawn_id, cContextInstHm* pRecvContext) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (mPawnContextId != pawn_id) {
        if (pRecvContext != nullptr) {
            mPawnContextId = pawn_id;
            mpPawnContext = pRecvContext;
            mNetMgr.mReqData[24].IsRequest = true;
            mNetMgr.mIsComplete = false;
            return 24;
        }
    }
    return 0;
}

__attribute__((weak)) void sGUIExt::setRecvPawnData(const cCharacterData::stPawnData& pawn_data) {
    DDON_STUB("sGUIExt::setRecvPawnData")
    /* stub */
}

void sGUIExt::clearRequestPawnContext() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mPawnContextId = 0;
    mpPawnContext = nullptr;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) rTexture* sGUIExt::getCaplinkIcon(u32 index) {
    DDON_STUB("sGUIExt::getCaplinkIcon")
    return nullptr;
}

void sGUIExt::setCaplinkIcon(void* ppng, size_t size, s32 id) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    u32 v0_0 = mCaplinkIcon.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mCaplinkIcon.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 280)) == static_cast<unsigned int>(id)) {
                static_cast<cTexturePNG*>(v0_1[static_cast<int>(i0_2)])->set(ppng, size);
                return;
            } else {
                if ((i0_2 + 1u) < v0_0) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void sGUIExt::loadCaplinkProfileIcon() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    sCaplinkManager* v0_8 = sCaplinkManager::getInstance();
    if (v0_8->mIconUrl.mLength != 0) {
        u32 v0_0 = v0_8->mIconUrl.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_8->mIconUrl.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                if (static_cast<sCaplinkManager::cIconUrl*>(v0_8->mIconUrl.mpArray[i0_3])->mCategory != 6) {
                    v1_0 = v0_0;
                } else {
                    getCaplinkIcon(i0_3);
                    v1_0 = v0_8->mIconUrl.mLength;
                }
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void sGUIExt::loadCaplinkTrophyIcon() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    sCaplinkManager* v0_8 = sCaplinkManager::getInstance();
    if (v0_8->mIconUrl.mLength != 0) {
        u32 v0_0 = v0_8->mIconUrl.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_8->mIconUrl.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                if (static_cast<sCaplinkManager::cIconUrl*>(v0_8->mIconUrl.mpArray[i0_3])->mType != 81) {
                    v1_0 = v0_0;
                } else {
                    getCaplinkIcon(i0_3);
                    v1_0 = v0_8->mIconUrl.mLength;
                }
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void sGUIExt::deleteCaplinkIcon() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    if (mCaplinkIcon.mLength != 0) {
        u32 v0_0 = mCaplinkIcon.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCaplinkIcon.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mCaplinkIcon.mpArray[i0_3];
                v1_0 = mCaplinkIcon.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCaplinkIcon.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCaplinkIcon.mpArray));
    }
    mCaplinkIcon.mpArray = nullptr;
    mCaplinkIcon.mBufsiz = 0;
    mCaplinkIcon.mLength = 0;
}

__attribute__((weak)) bool sGUIExt::replaceNGWord(nGUIExt::NG_WORD_TYPE type, MT_STR pDstStr, MT_CTSTR pSrcStr, u32 uLength) {
    DDON_STUB("sGUIExt::replaceNGWord")
    return {};
}

__attribute__((weak)) void sGUIExt::getTargetCursorOffsetFromResource(u32 type, u32 id, s32& out_jointNo, MtVector3& out_offset) {
    DDON_STUB("sGUIExt::getTargetCursorOffsetFromResource")
    /* stub */
}

MT_CTSTR sGUIExt::getMsgFromIdxInfo(const rGUIMessage* pMsg, u32 uIdxId) {
    if (uIdxId != 0xFFFFFFFFu) {
        if (pMsg != nullptr) {
            const rGUIMessage::INDEX* pIndex = pMsg->getIndex(uIdxId);
            if (pIndex != nullptr) {
                return pMsg->getMessage(pIndex->index);
            } else {
                return "";
            }
        } else {
            return "";
        }
    } else {
        return "";
    }
}

__attribute__((weak)) void sGUIExt::getEnemyName(nGUIExt::StringEnemyName& nameDst, uCharacter* pEnemy) {
    DDON_STUB("sGUIExt::getEnemyName")
    /* stub */
}

__attribute__((weak)) void sGUIExt::getEnemyName(nGUIExt::StringEnemyName& nameDst, u32 uEnemyId, u32 uEnemyNamedId, nErosionEnemyBase::EROSION_LEVEL erosionLevel, bool isErosionSmallEnemy) {
    DDON_STUB("sGUIExt::getEnemyName")
    /* stub */
}

__attribute__((weak)) void sGUIExt::getNamedEnemyName(nGUIExt::StringEnemyName& nameDst, MT_CTSTR pDefaultName, u32 uEnemyNamedId) {
    DDON_STUB("sGUIExt::getNamedEnemyName")
    /* stub */
}

MT_CTSTR sGUIExt::getEnemyNameFromGroupId(u32 enemy_group_id) {
    const rGUIMessage* pMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgEnemyName();
    const u32 msg_index = sEnemyManager::getInstance()->getMsgIndexFromEnemyGroup(enemy_group_id);
    if (pMsg != nullptr) {
        if (msg_index < pMsg->mMessageNum) {
            return pMsg->getMessage(msg_index);
        }
    }
    return "";
}

MT_CTSTR sGUIExt::getMsgTmpMessageCtgrMessage(u32 uCtgr) {
    rGUIMessage* pMsg = getMsgTmpMsgCtgr();
    if (pMsg != nullptr) {
        const rGUIMessage::INDEX* pIndex = pMsg->getIndex(uCtgr);
        if (pIndex != nullptr) {
            return pMsg->getMessage(pIndex->index);
        } else {
            return "";
        }
    } else {
        return "";
    }
}

MT_CTSTR sGUIExt::getMsgTmpMessage(u32 uCtgr, u32 uId, bool bUseId2) {
    rGUIMessage* pMsg = getMsgTmpMsg();
    if (pMsg != nullptr) {
        if (mpTblMenuCommTmpMessage != nullptr) {
            u32 uMsgId = mpTblMenuCommTmpMessage->getMsgId(uCtgr, uId, bUseId2);
            if (uMsgId != 0xFFFFFFFFu) {
                const rGUIMessage::INDEX* pIndex = pMsg->getIndex(uMsgId);
                if (pIndex != nullptr) {
                    return pMsg->getMessage(pIndex->index);
                } else {
                    return "";
                }
            } else {
                return "";
            }
        } else {
            const rGUIMessage::INDEX* pIndex = pMsg->getIndex(uId);
            if (pIndex != nullptr) {
                return pMsg->getMessage(pIndex->index);
            } else {
                return "";
            }
        }
    } else {
        return "";
    }
}

u32 sGUIExt::getTmpMessageVoiceId(u32 uCtgr, u32 uId) {
    if (mpTblMenuCommTmpMessage != nullptr) {
        return mpTblMenuCommTmpMessage->getVoiceId(uCtgr, uId);
    } else {
        return 0xFFFFFFFF;
    }
}

u32 sGUIExt::getTmpMessageVoiceId(u32 uMsgId) {
    if (mpTblMenuCommTmpMessage != nullptr) {
        return mpTblMenuCommTmpMessage->searchVoiceIdFromMsgId(uMsgId);
    } else {
        return 0xFFFFFFFF;
    }
}

u32 sGUIExt::getTmpMessageCtgrMsgNum(u32 uCtgr) {
    if (mpTblMenuCommTmpMessage != nullptr) {
        return mpTblMenuCommTmpMessage->getMsgNum(uCtgr);
    } else {
        return 0;
    }
}

u32 sGUIExt::getTmpMessageCtgrNum() {
    if (mpTblMenuCommTmpMessage != nullptr) {
        return mpTblMenuCommTmpMessage->getCtgrNum();
    } else {
        return 0;
    }
}

bool sGUIExt::isBattle() {
    return sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE;
}

bool sGUIExt::isPartyLarge() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true);
}

__attribute__((weak)) bool sGUIExt::isEnableRimWarp(bool isPermitLargeParty) {
    DDON_STUB("sGUIExt::isEnableRimWarp")
    return {};
}

__attribute__((weak)) bool sGUIExt::isEnableRimWarpDecide(bool isPermitLargeParty) {
    DDON_STUB("sGUIExt::isEnableRimWarpDecide")
    return {};
}

MT_CTSTR sGUIExt::getMsgEmotionCtgrMessage(u32 uCtgr) {
    rGUIMessage* pMsg = getMsgEmotionCtgr();
    if (pMsg != nullptr) {
        const rGUIMessage::INDEX* pIndex = pMsg->getIndex(uCtgr);
        if (pIndex != nullptr) {
            return pMsg->getMessage(pIndex->index);
        } else {
            return "";
        }
    } else {
        return "";
    }
}

MT_CTSTR sGUIExt::getMsgEmotionMessageFromIndex(u32 CategoryId, u32 MenuIdx) {
    u32 resid = getEmotionCheckedMsgIdCore(CategoryId, MenuIdx, false);
    if (resid != 0xFFFFFFFFu) {
        return getMsgEmotionMessage(CategoryId, resid);
    } else {
        return "";
    }
}

__attribute__((weak)) MT_CTSTR sGUIExt::getMsgEmotionMessage(u32 CategoryId, u32 ResourceIdx) {
    rGUIMessage* pmsg = getMsgEmotion();
    if (pmsg != nullptr) {
        if (mpTblMenuCommEmotion != nullptr) {
            u32 msgid = mpTblMenuCommEmotion->getMsgId(CategoryId, ResourceIdx, false);
            if (msgid != 0xFFFFFFFFu) {
                const rGUIMessage::INDEX* pguiindex = pmsg->getIndex(msgid);
                if (pguiindex != nullptr) {
                    return pmsg->getMessage(pguiindex->index);
                } else {
                    return "";
                }
            } else {
                return "";
            }
        } else {
            const rGUIMessage::INDEX* pguiindex = pmsg->getIndex(ResourceIdx);
            if (pguiindex != nullptr) {
                return pmsg->getMessage(pguiindex->index);
            } else {
                return "";
            }
        }
    } else {
        return "";
    }
}

u32 sGUIExt::getEmotionIdx(u32 uCtgr, u32 uIndex) {
    if (mpTblMenuCommEmotion != nullptr) {
        u32 t0 = getEmotionCheckedMsgIdCore(uCtgr, uIndex, false);
        u32 retIdx = mpTblMenuCommEmotion->getVoiceId(uCtgr, t0);
        return (retIdx <= 71u) ? retIdx : 0xFFFFFFFFu;
    } else {
        return 0xFFFFFFFF;
    }
}

u32 sGUIExt::getEmotionResIdxFromEmotionIdx(u32 uCtgr, u32 uEmotionIdx) {
    // Approximate from the ELF
    unsigned int v2_0;
    if (mpTblMenuCommEmotion == nullptr) {
        v2_0 = 0;
    } else {
        u32 uMax = mpTblMenuCommEmotion->getMsgNum(uCtgr);
        if (uMax == 0) {
            v2_0 = 0;
        } else {
            for (unsigned int i0_10 = 0;;) {
                if (uEmotionIdx != mpTblMenuCommEmotion->getVoiceId(uCtgr, i0_10)) {
                    if ((i0_10 + 1u) < uMax) {
                        i0_10 += 1u;
                    } else {
                        break;
                    }
                } else {
                    v2_0 = i0_10;
                    return v2_0;
                }
            }
            v2_0 = 0;
        }
    }
    return v2_0;
}

u32 sGUIExt::getEmotionId(u32 uIdx) {
    static const u32 tblEmotId[72] = {
        242,
        243,
        244,
        245,
        246,
        247,
        248,
        249,
        250,
        251,
        252,
        253,
        254,
        352,
        256,
        257,
        258,
        259,
        260,
        261,
        262,
        263,
        264,
        265,
        266,
        267,
        268,
        269,
        270,
        271,
        274,
        273,
        349,
        285,
        275,
        276,
        277,
        278,
        279,
        280,
        281,
        283,
        284,
        302,
        286,
        288,
        290,
        291,
        298,
        353,
        303,
        305,
        307,
        309,
        311,
        313,
        315,
        317,
        319,
        321,
        323,
        325,
        327,
        329,
        331,
        333,
        335,
        337,
        339,
        341,
        343,
        345,
    };
    if (uIdx <= 71u) {
        return tblEmotId[uIdx];
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 sGUIExt::getEmotionIdFromMenuIndex(u32 uCtgr, u32 uIndex) {
    DDON_STUB("sGUIExt::getEmotionIdFromMenuIndex")
    return {};
}

u32 sGUIExt::getEmotionCtgrIdxFromEmotionId(u32 uEmotionId) {
    if (mpTblMenuCommEmotion != nullptr) {
        return mpTblMenuCommEmotion->searchCtgrIdxFromVoiceId(uEmotionId);
    } else {
        return 0xFFFFFFFF;
    }
}

__attribute__((weak)) u32 sGUIExt::getEmotionMsgIdxFromEmotionId(u32 uEmotionId) {
    DDON_STUB("sGUIExt::getEmotionMsgIdxFromEmotionId")
    return {};
}

u32 sGUIExt::getEmotionMsgIdFromEmotionId(u32 uEmotionId) {
    if (mpTblMenuCommEmotion != nullptr) {
        return mpTblMenuCommEmotion->searchMsgIdFromVoiceId(uEmotionId, false);
    } else {
        return 0xFFFFFFFF;
    }
}

__attribute__((weak)) u32 sGUIExt::getEmotionCtgrMsgNum(u32 CategoryId) {
    DDON_STUB("sGUIExt::getEmotionCtgrMsgNum")
    return {};
}

u32 sGUIExt::getEmotionCtgrNum() {
    if (mpTblMenuCommEmotion != nullptr) {
        return mpTblMenuCommEmotion->getCtgrNum();
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 sGUIExt::getEmotionNo(u32 uCtgr, u32 uId, bool IsMan) {
    DDON_STUB("sGUIExt::getEmotionNo")
    return {};
}

s32 sGUIExt::getProfileEmotionCtgrMsgNum(u32 CategoryId) {
    return static_cast<s32>(getEmotionCtgrMsgNumCore(CategoryId, true));
}

MT_CTSTR sGUIExt::getMsgProfileEmotionMessageFromIndex(u32 CategoryId, u32 MenuIdx) {
    u32 resid = getEmotionCheckedMsgIdCore(CategoryId, MenuIdx, true);
    if (resid != 0xFFFFFFFFu) {
        return getMsgEmotionMessage(CategoryId, resid);
    } else {
        return "";
    }
}

__attribute__((weak)) u32 sGUIExt::getEmotionCtgrMsgNumCore(u32 CategoryId, bool IsCheckRating) {
    DDON_STUB("sGUIExt::getEmotionCtgrMsgNumCore")
    return {};
}

__attribute__((weak)) u32 sGUIExt::getEmotionCheckedMsgIdCore(u32 CategoryId, u32 MenuIdx, bool IsCheckRating) {
    DDON_STUB("sGUIExt::getEmotionCheckedMsgIdCore")
    return {};
}

__attribute__((weak)) void sGUIExt::setupRatingInfo() {
    DDON_STUB("sGUIExt::setupRatingInfo")
    /* stub */
}

MT_CTSTR sGUIExt::getMsgPawnOrderCtgrMessage(u32 uCtgr) {
    rGUIMessage* pMsg = getMsgPawnOrderCtgr();
    if (pMsg != nullptr) {
        const rGUIMessage::INDEX* pIndex = pMsg->getIndex(uCtgr);
        if (pIndex != nullptr) {
            return pMsg->getMessage(pIndex->index);
        } else {
            return "";
        }
    } else {
        return "";
    }
}

MT_CTSTR sGUIExt::getMsgPawnOrderMessage(u32 uCtgr, u32 uId) {
    rGUIMessage* pMsg = getMsgPawnOrder();
    if (pMsg != nullptr) {
        if (mpTblMenuCommPawnOrder != nullptr) {
            u32 uMsgId = mpTblMenuCommPawnOrder->getMsgId(uCtgr, uId, false);
            if (uMsgId != 0xFFFFFFFFu) {
                const rGUIMessage::INDEX* pIndex = pMsg->getIndex(uMsgId);
                if (pIndex != nullptr) {
                    return pMsg->getMessage(pIndex->index);
                } else {
                    return "";
                }
            } else {
                return "";
            }
        } else {
            const rGUIMessage::INDEX* pIndex = pMsg->getIndex(uId);
            if (pIndex != nullptr) {
                return pMsg->getMessage(pIndex->index);
            } else {
                return "";
            }
        }
    } else {
        return "";
    }
}

u32 sGUIExt::getPawnOrderCtgrMsgNum(u32 uCtgr) {
    if (mpTblMenuCommPawnOrder != nullptr) {
        return mpTblMenuCommPawnOrder->getMsgNum(uCtgr);
    } else {
        return 0;
    }
}

u32 sGUIExt::getPawnOrderCtgrNum() {
    if (mpTblMenuCommPawnOrder != nullptr) {
        return mpTblMenuCommPawnOrder->getCtgrNum();
    } else {
        return 0;
    }
}

u32 sGUIExt::getPawnOrderOrderId(u32 uCtgr, u32 uId) {
    if (mpTblMenuCommPawnOrder != nullptr) {
        return mpTblMenuCommPawnOrder->getVoiceId(uCtgr, uId);
    } else {
        return 0xFFFFFFFF;
    }
}

__attribute__((weak)) void sGUIExt::moveReqTutorialAnnounce() {
    DDON_STUB("sGUIExt::moveReqTutorialAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::setReqTutorialAnnounce(sGUIExt::ANNOUNCE_TYPE type, bool bReq) {
    DDON_STUB("sGUIExt::setReqTutorialAnnounce")
    /* stub */
}

sGUIExt::ANNOUNCE_TYPE sGUIExt::getReqTutorialAnnounceType() const {
    if (mIsReqTutorialAnnouce) {
        if (mpGUITutorialAnnounce != nullptr) {
            return mpGUITutorialAnnounce->getAnnounceType();
        }
    }
    return ANNOUNCE_TYPE_NONE;
}

__attribute__((weak)) void sGUIExt::moveTutorialPopFromTA() {
    DDON_STUB("sGUIExt::moveTutorialPopFromTA")
    /* stub */
}

__attribute__((weak)) void sGUIExt::bootupChat() {
    if (mThreadSafe | cSystem::mJobSafe) {
        mCS.lock();
    }
    
    if (mChat.mpGUIChat != nullptr) {
        mChat.mpGUIChat->kill();
        mChat.mpGUIChat = nullptr;
    }
    if ((mChat.mpGUIChat = new (16u) uGUIChat()) != nullptr) {
        sUnit::getInstance()->addBottom(LINE_17, mChat.mpGUIChat, sUnitExt::GPT_UI_NOSTOP);
    }
    mChat.bootup();
    
    if (mThreadSafe | cSystem::mJobSafe) {
        mCS.unlock();
    }
}

__attribute__((weak)) void sGUIExt::finishChat() {
    DDON_STUB("sGUIExt::finishChat")
    /* stub */
}

void sGUIExt::noticeChatLogReset() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mChat.mpGUIChat != nullptr) {
        if (mChat.mpGUIChat->isEnable()) {
            mChat.mpGUIChat->noticeLogReset();
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sGUIExt::noticeChatLogAdd(s32 sFiterGrp) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mChat.mpGUIChat != nullptr) {
        if (mChat.mpGUIChat->isEnable()) {
            bool t0 = mChat.mpGUIChat->noticeLogAdd(sFiterGrp);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                int t1 = scePthreadMutexUnlock(&mCS.mCSection);
                if (t1 != 0) {
                    abort();
                }
                return t0;
            } else {
                return t0;
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                int t1 = scePthreadMutexUnlock(&mCS.mCSection);
                if (t1 != 0) {
                    abort();
                }
                return false;
            } else {
                return false;
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            int t1 = scePthreadMutexUnlock(&mCS.mCSection);
            if (t1 != 0) {
                abort();
            }
            return false;
        } else {
            return false;
        }
    }
}

void sGUIExt::updateChatForm() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mChat.getGUIChat() != nullptr) {
        mChat.getGUIChat()->mUpdF = mChat.getGUIChat()->mUpdF | 16u;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sGUIExt::isChatMenuUI() {
    if (mChat.mpGUIChat != nullptr) {
        if (mChat.mpGUIChat->isEnable()) {
            return mChat.mpGUIChat->isMenuUI();
        }
    }
    return false;
}

bool sGUIExt::isChatMenuUISubMenu() {
    if (mChat.mpGUIChat != nullptr) {
        if (mChat.mpGUIChat->isEnable()) {
            return mChat.mpGUIChat->isMenuUISubMenu();
        }
    }
    return false;
}

bool sGUIExt::isChatInput() {
    if (mChat.mpGUIChat != nullptr) {
        if (mChat.mpGUIChat->isEnable()) {
            return mChat.mpGUIChat->isChatInput();
        }
    }
    return false;
}

void sGUIExt::setupChatTell() {
    // Approximate from the ELF
    uGUIChat* t0 = mChat.mpGUIChat;
    if (t0 == nullptr) {
        return;
    }
    if (t0->isEnable()) {
        if (t0->isMenuUI()) {
            if (mChat.mpGUIChat != nullptr) {
                if (mChat.mpGUIChat->isEnable()) {
                    if (mChat.mpGUIChat->isMenuUISubMenu()) {
                        if (mChat.mpGUIChat->isEnable()) {
                            if (sChat::getInstance()->getTellCharacterId() != 0) {
                                mChat.mpGUIChat->mIsReqTellState = true;
                                mChat.mChatArea = 6;
                                sChat::getInstance()->mChatArea = 6;
                            }
                        }
                    }
                }
            }
        } else {
            if (mChat.mpGUIChat != nullptr) {
                if (mChat.mpGUIChat->isEnable()) {
                    if (sChat::getInstance()->getTellCharacterId() != 0) {
                        mChat.mpGUIChat->mIsReqTellState = true;
                        mChat.mChatArea = 6;
                        sChat::getInstance()->mChatArea = 6;
                    }
                }
            }
        }
    } else {
        if (mChat.mpGUIChat->isEnable()) {
            if (sChat::getInstance()->getTellCharacterId() != 0) {
                mChat.mpGUIChat->mIsReqTellState = true;
                mChat.mChatArea = 6;
                sChat::getInstance()->mChatArea = 6;
            }
        }
    }
}

__attribute__((weak)) void sGUIExt::reqChatNActive(bool bDispOff, bool bForbid) {
    DDON_STUB("sGUIExt::reqChatNActive")
    /* stub */
}

void sGUIExt::setChatForbid(bool bForbid) {
    if (mChat.mpGUIChat == nullptr) {
        return;
    }
    if (mChat.mpGUIChat->isEnable()) {
        mChat.mpGUIChat->mIsForbid = bForbid;
    }
}

bool sGUIExt::isChatForbid() {
    if (mChat.mpGUIChat != nullptr) {
        if (mChat.mpGUIChat->isEnable()) {
            return mChat.mpGUIChat->isForbid();
        }
    }
    return false;
}

__attribute__((weak)) MtColor sGUIExt::getChatChFilterColor(u32 uType) {
    DDON_STUB("sGUIExt::getChatChFilterColor")
    __builtin_unreachable();
}

void sGUIExt::setChatAlpha(f32 fAlpha) {
    if (mChat.getGUIChat() == nullptr) {
        return;
    }
    mChat.getGUIChat()->mAlpha = fAlpha;
}

__attribute__((weak)) MtRectF sGUIExt::getChatFormSize() const {
    DDON_STUB("sGUIExt::getChatFormSize")
    __builtin_unreachable();
}

__attribute__((weak)) void sGUIExt::createDamage() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIDamage != nullptr) {
        mpGUIDamage->kill();
        mpGUIDamage = nullptr;
    }
    mpGUIDamage = new (16u) uGUIDamage();
    if (mpGUIDamage != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIDamage, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteDamage() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIDamage != nullptr) {
        mpGUIDamage->kill();
        mpGUIDamage = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::generateDamageUI(u8 uType, s32 sValue, f32 fRate, u32 uDmgF, const MtVector3* vPos) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIDamage != nullptr) {
        mpGUIDamage->generateInstance(uType, sValue, fRate, uDmgF, vPos);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::createShakeStick() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIShakeStick != nullptr) {
        mpGUIShakeStick->kill();
        mpGUIShakeStick = nullptr;
    }
    mpGUIShakeStick = new (16u) uGUIShakeStick();
    if (mpGUIShakeStick != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIShakeStick, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteShakeStick() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIShakeStick != nullptr) {
        mpGUIShakeStick->kill();
        mpGUIShakeStick = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setShakeStickCount(s32 count, s32 countMax) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIShakeStick != nullptr) {
        mpGUIShakeStick->setCount(count, countMax);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setShakeStickSuccess() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIShakeStick != nullptr) {
        mpGUIShakeStick->setSuccess();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::requestAnnounce(MT_CTSTR pMsg, u32 color_type, MT_CTSTR pAnalyzerMsg0, MT_CTSTR pAnalyzerMsg1, u32 AnalyzerNum0, u32 AnalyzerNum1, bool isAnalyze) {
    DDON_STUB("sGUIExt::requestAnnounce")
    /* stub */
}

void sGUIExt::requestAnnounceAnalyzeOff(MT_CTSTR pMsg, u32 color_type) {
    requestAnnounce(pMsg, color_type, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, false);
}

__attribute__((weak)) void sGUIExt::clearAnnounce() {
    DDON_STUB("sGUIExt::clearAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::createNoLeaderAnnounce(MT_CTSTR msg) {
    DDON_STUB("sGUIExt::createNoLeaderAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::createEntryReadyAnnounce(MT_CTSTR msg) {
    if (mpGUIEntryBoardReadyAnnounce != nullptr) {
        return;
    }
    uGUIAnnounce* const gui_announce = new (16u) uGUIAnnounce;
    if (gui_announce == nullptr) {
        return;
    }
    mpGUIEntryBoardReadyAnnounce = gui_announce;
    // workaround
    MT_CHAR* const t1 = reinterpret_cast<MT_CHAR*>(gui_announce);
    *reinterpret_cast<u32*>(t1 + 0xa9c) = uGUIAnnounce::TYPE_ENTRYBOARD_READY;
    // workaround
    alignas(size_t) MT_CHAR t2[sizeof(AnnounceString)];
    MT_CHAR* const t3 = t2 + sizeof(u32);
    if (msg != nullptr) {
        if (t3 != msg) {
            s32 t4 = static_cast<s32>(strlen(msg));
            if (t4 > static_cast<s32>(sizeof(AnnounceString) - sizeof(u32) - 1)) {
                t4 = sizeof(AnnounceString) - sizeof(u32) - 1;
            }
            *reinterpret_cast<u32*>(t2) = t4;
            if (t4 != 0) {
                memcpy(t3, msg, static_cast<u32>(t4));
                *reinterpret_cast<MT_CHAR*>(reinterpret_cast<size_t>(t2) + static_cast<u32>(t4) + sizeof(u32)) = 0;
            } else {
                t3[0] = 0;
            }
        }
    } else {
        t3[0] = 0;
        *reinterpret_cast<u32*>(t2) = 0;
    }
    memcpy(t1 + 0x998, t2, sizeof(AnnounceString));
    *reinterpret_cast<u32*>(t1 + 0xaa0) = uGUIAnnounce::COLOR_BLUE;
    *reinterpret_cast<f32*>(t1 + 0xaa4) = 90.0f;
    *reinterpret_cast<bool*>(t1 + 0xaa8) = true;
    *reinterpret_cast<bool*>(t1 + 0xaa9) = false;
    sUnit::getInstance()->addBottom(LINE_17, gui_announce, sUnitExt::GPT_UI_MAIN);
}

__attribute__((weak)) void sGUIExt::createEntryDepartAnnounce(MT_CTSTR msg) {
    DDON_STUB("sGUIExt::createEntryDepartAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::createEntryReentryAnnounce(MT_CTSTR msg) {
    DDON_STUB("sGUIExt::createEntryReentryAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::createDisableContentsAnnounce(MT_CTSTR msg) {
    DDON_STUB("sGUIExt::createDisableContentsAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::createNoSituationAnnounce(MT_CTSTR msg) {
    DDON_STUB("sGUIExt::createNoSituationAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::checkCreateDepartReentryAnnounce() {
    DDON_STUB("sGUIExt::checkCreateDepartReentryAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::requestInfomation(sGUIExt::INFO_FLAG flag, MT_CTSTR pAnalyzeMsg0, MT_CTSTR pAnalyzeMsg1) {
    DDON_STUB("sGUIExt::requestInfomation")
    /* stub */
}

__attribute__((weak)) void sGUIExt::requestInfomation(sGUIExt::INFO_FLAG flag, MT_CTSTR pMsg, MT_CTSTR pAnalyzerMsg0, MT_CTSTR pAnalyzerMsg1, bool isAnalyze) {
    DDON_STUB("sGUIExt::requestInfomation")
    /* stub */
}

void sGUIExt::clearInfomation(bool isHideInfomation) {
    mpInfomationListHead = nullptr;
    mInfomationList[0].reset();
    mInfomationList[1].reset();
    mInfomationList[2].reset();
    mInfomationList[3].reset();
    mInfomationList[4].reset();
    mInfomationList[5].reset();
    mInfomationList[6].reset();
    mInfomationList[7].reset();
    if (!isHideInfomation) {
        return;
    }
    if (mpGUIInfo == nullptr) {
        return;
    }
    mpGUIInfo->setFlowId(0u);
}

void sGUIExt::createActionPalette() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIActionPalette != nullptr) {
        mpGUIActionPalette->kill();
        mpGUIActionPalette = nullptr;
    }
    if ((mpGUIActionPalette = new (16u) uGUIActionPalette) != nullptr) {
        setActionPaletteVisible(false);
        sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(mpGUIActionPalette), sUnitExt::GPT_UI_SUB);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::deleteActionPalette() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIActionPalette != nullptr) {
        mpGUIActionPalette->kill();
        mpGUIActionPalette = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::setActionPaletteVisible(bool bVisible) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIActionPalette != nullptr) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIActionPalette) + 16);
        if ((mpGUIActionPalette->mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIActionPalette) + 16) = !bVisible ? (t0 & 0xFFFFBFFFu) : (t0 | 16384u);
            if ((t0 & 18439u) == 18434) {
                if (((!bVisible ? (t0 & 0xFFFFBFFFu) : (t0 | 16384u)) & 18439u) != 18434) {
                    mpGUIActionPalette->callbackChangeVisibleTrueToFalse();
                }
            }
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sGUIExt::setActionPaletteSCMEditMode(u32 uMode, bool bFKey) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIActionPalette != nullptr) {
        mpGUIActionPalette->setSCMEditMode(uMode);
    }
    if (bFKey) {
        if (mpGUIFKeyPalette != nullptr) {
            mpGUIFKeyPalette->setSCMEditMode(uMode);
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::createFKeyPalette() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIFKeyPalette != nullptr) {
        mpGUIFKeyPalette->kill();
        mpGUIFKeyPalette = nullptr;
    }
    mpGUIFKeyPalette = new (16u) uGUIFKeyPalette();
    if (mpGUIFKeyPalette != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIFKeyPalette, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteFKeyPalette() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIFKeyPalette != nullptr) {
        mpGUIFKeyPalette->kill();
        mpGUIFKeyPalette = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::updateFKeyPaletteGuide() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIFKeyPalette != nullptr) {
        mpGUIFKeyPalette->mIsUpdateKeyGuideSCM = true;
        mpGUIFKeyPalette->mIsUpdateKeyGuideSCC = true;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setIndicatorType(u32 uType) {
    // Approximate from the ELF
    if (uType != 2) {
        if (uType <= 1u) {
            if (mpGUIIndicator != nullptr) {
                mpGUIIndicator->mType = uType;
            }
        }
    } else {
        if (mpGUINetIndicator != nullptr) {
            mpGUINetIndicator->mType = uType;
        }
    }
}

void sGUIExt::setSaveIndicatorVisibleOff(bool bVisible) {
    mDispOffIndicator = bVisible;
}

void sGUIExt::reqDispCommIndicator() {
    // Approximate from the ELF
    if (mDispCommIndicator) {
        if (0.0f > mCommIndicatorTimer) {
            mCommIndicatorTimer = 0.0f;
        }
    } else {
        mCommIndicatorTimer = 60.0f;
        mDispCommIndicator = true;
        if (mpGUINetIndicator != nullptr) {
            mpGUINetIndicator->mType = 2;
            if (mpGUINetIndicator != nullptr) {
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUINetIndicator) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUINetIndicator) + 16) = t0 | 16384u;
                if ((t0 & 18439u) == 18434) {
                    if (((t0 | 16384u) & 18439u) != 18434) {
                        mpGUINetIndicator->callbackChangeVisibleTrueToFalse();
                    }
                }
            }
        }
    }
}

void sGUIExt::createGameMenu(u32 uMenuId, s32 infoFlag, u32 infoId) {
    setSingletonMenu(static_cast<uGUIBase*>((&uGUIGameMenu::DTI)->newInstance()));
    mpGUIGameMenu = static_cast<uGUIGameMenu*>(mpSingletonMenu);
    static_cast<uGUIGameMenu*>(mpSingletonMenu)->wakeup(uMenuId, true, infoFlag, infoId);
    moveMenuUIF();
}

bool sGUIExt::isGameMenuOpenEnable(bool bChkEnableMenuUI) {
    if (bChkEnableMenuUI) {
        if (mIsEnableMenuUI) {
            return false;
        }
    }
    if ((mpGUIGameMenu != nullptr) && (mpGUIGameMenu->mResult != uGUIBase::RESULT_EXIT)) {
        return false;
    }
    return isGameMenuOpenEnableWithoutUI();
}

__attribute__((weak)) bool sGUIExt::isGameMenuOpenEnableWithoutUI() {
    DDON_STUB("sGUIExt::isGameMenuOpenEnableWithoutUI")
    return {};
}

u32 sGUIExt::getEndSelectGameMenu() {
    if (mpGUIGameMenu != nullptr) {
        return static_cast<u32>(mpGUIGameMenu->getEndSelect());
    } else {
        return 0;
    }
}

void sGUIExt::initGameMenuEndSelect() {
    if (mpGUIGameMenu == nullptr) {
        return;
    }
    mpGUIGameMenu->mEndSelect = uGUIGameMenu::SELECT_NONE;
}

bool sGUIExt::isGameMenuCreate(uGUIBase* pGUI) {
    if (mpGUIGameMenu != nullptr) {
        return mpGUIGameMenu->isGameMenuCreate(pGUI);
    } else {
        return false;
    }
}

bool sGUIExt::isGachaActiveGameMenu() {
    if (mpGUIGameMenu != nullptr) {
        return mpGUIGameMenu->isGachaActive();
    } else {
        return false;
    }
}

__attribute__((weak)) void sGUIExt::createQuestActive() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIQuestActive != nullptr) {
        mpGUIQuestActive->kill();
        mpGUIQuestActive = nullptr;
    }
    mpGUIQuestActive = new (16u) uGUIQuestActive();
    if (mpGUIQuestActive != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIQuestActive, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteQuestActive() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIQuestActive != nullptr) {
        mpGUIQuestActive->kill();
        mpGUIQuestActive = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::addQuestActiveContentPoint(u32 point) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIQuestActive != nullptr) {
        mpGUIQuestActive->evAddPoint(point);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::addQuestActiveContentTime(f32 time) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIQuestActive != nullptr) {
        mpGUIQuestActive->evAddTime(time);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setMoveQuestActive(bool flg) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIQuestActive != nullptr) {
        mpGUIQuestActive->setGUIMove(flg);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::addQueueAnnounce(u32 uScheduleId, u32 uType, u32 uState, MT_CTSTR name, MT_CTSTR info, s32 number) {
    DDON_STUB("sGUIExt::addQueueAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::addQueueAnnounce(sGUIExt::stQueueAnnounce* pQueue) {
    DDON_STUB("sGUIExt::addQueueAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::addQueueAnnounceMulti(sGUIExt::stQueueAnnounce* pQueue) {
    DDON_STUB("sGUIExt::addQueueAnnounceMulti")
    /* stub */
}

__attribute__((weak)) void sGUIExt::clearQueueAnnounce() {
    DDON_STUB("sGUIExt::clearQueueAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::createGauge() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGauge != nullptr) {
        mpGUIGauge->kill();
        mpGUIGauge = nullptr;
    }
    mpGUIGauge = new (16u) uGUIGauge();
    if (mpGUIGauge != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIGauge, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteGauge() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGauge != nullptr) {
        mpGUIGauge->kill();
        mpGUIGauge = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setGaugeVisible(bool bVisible) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGauge != nullptr) {
        mpGUIGauge->mVisibleState = bVisible;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sGUIExt::isGaugeVisible() {
    if (mpGUIGauge != nullptr) {
        return mpGUIGauge->isVisibleState();
    } else {
        return false;
    }
}

void sGUIExt::addGauge(s32 memberIndex) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGauge != nullptr) {
        mpGUIGauge->addGauge(memberIndex);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::removeGauge(s32 memberIndex) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGauge != nullptr) {
        mpGUIGauge->removeGauge(memberIndex);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

const sGUIExt::cLifeGaugeWork* sGUIExt::refLifeGaugeWork(s32 memberIndex) const {
    // Approximate from the ELF
    if (static_cast<unsigned int>(memberIndex) <= 7) {
        return &mLifeGaugeWorks.elems[static_cast<unsigned int>(memberIndex)];
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void sGUIExt::createGaugeExp() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeExp != nullptr) {
        mpGUIGaugeExp->kill();
        mpGUIGaugeExp = nullptr;
    }
    mpGUIGaugeExp = new (16u) uGUIGaugeExp();
    if (mpGUIGaugeExp != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIGaugeExp, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteGaugeExp() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeExp != nullptr) {
        mpGUIGaugeExp->kill();
        mpGUIGaugeExp = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::attachGaugeEnemyBoss(uCharacter* pCharacter, bool isFirstOnly) {
    DDON_STUB("sGUIExt::attachGaugeEnemyBoss")
    /* stub */
}

__attribute__((weak)) void sGUIExt::createGaugeSkill() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeSkill != nullptr) {
        mpGUIGaugeSkill->kill();
        mpGUIGaugeSkill = nullptr;
    }
    mpGUIGaugeSkill = new (16u) uGUIGaugeSkill();
    if (mpGUIGaugeSkill != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIGaugeSkill, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteGaugeSkill() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeSkill != nullptr) {
        mpGUIGaugeSkill->kill();
        mpGUIGaugeSkill = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setGaugeSkillVisible(bool isVisible) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeSkill != nullptr) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIGaugeSkill) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIGaugeSkill) + 16) = !isVisible ? (t0 & 0xFFFFBFFFu) : (t0 | 16384u);
        if ((t0 & 18439u) == 18434) {
            if (((!isVisible ? (t0 & 0xFFFFBFFFu) : (t0 | 16384u)) & 18439u) != 18434) {
                mpGUIGaugeSkill->callbackChangeVisibleTrueToFalse();
            }
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sGUIExt::gaugeSkillRendaStart(nKeyCustom::KB_CUSTOM keyCustom, bool isIgnoreModifierKey) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeSkill != nullptr) {
        mpGUIGaugeSkill->rendaStart(keyCustom, isIgnoreModifierKey);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::gaugeSkillRendaEnd() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeSkill != nullptr) {
        mpGUIGaugeSkill->rendaEnd();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::gaugeSkillRendaUpdate(u32 count, u32 countMax, u32 level, u32 levelMax) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeSkill != nullptr) {
        mpGUIGaugeSkill->rendaUpdate(count, countMax, level, levelMax);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::createGaugeSorcery() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeSorcery != nullptr) {
        mpGUIGaugeSorcery->kill();
        mpGUIGaugeSorcery = nullptr;
        uGUIGaugeSorcery* t0 = new (16u) uGUIGaugeSorcery;
        if ((mpGUIGaugeSorcery = t0) != nullptr) {
            sUnit::getInstance()->addBottom(LINE_17, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_MAIN);
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        uGUIGaugeSorcery* t0 = new (16u) uGUIGaugeSorcery;
        if ((mpGUIGaugeSorcery = t0) != nullptr) {
            sUnit::getInstance()->addBottom(LINE_17, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_MAIN);
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

__attribute__((weak)) void sGUIExt::createGaugeArts() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeArts != nullptr) {
        mpGUIGaugeArts->kill();
        mpGUIGaugeArts = nullptr;
    }
    mpGUIGaugeArts = new (16u) uGUIGaugeArts();
    if (mpGUIGaugeArts != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIGaugeArts, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

__attribute__((weak)) void sGUIExt::createGaugeArtsV01_03() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIGaugeArtsV01_03 != nullptr) {
        mpGUIGaugeArtsV01_03->kill();
        mpGUIGaugeArtsV01_03 = nullptr;
    }
    mpGUIGaugeArtsV01_03 = new (16u) uGUIGaugeArtsV01_03();
    if (mpGUIGaugeArtsV01_03 != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIGaugeArtsV01_03, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

__attribute__((weak)) void sGUIExt::createHudJob10Gauge() {
    if (mThreadSafe || cSystem::mJobSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIHudJob10Gauge != nullptr) {
        mpGUIHudJob10Gauge->kill();
        mpGUIHudJob10Gauge = nullptr;
    }
    if ((mpGUIHudJob10Gauge = new (16u) uGUIHudJob10Gauge) != nullptr) {
        mpGUIHudJob10Gauge->setAutoShow(true);
        sUnit::getInstance()->addBottom(LINE_18, mpGUIHudJob10Gauge, sUnitExt::GPT_UI_SUB);
    }
    if (!(mThreadSafe || cSystem::mJobSafe)) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::deleteHudJob10Gauge() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIHudJob10Gauge != nullptr) {
        mpGUIHudJob10Gauge->kill();
        mpGUIHudJob10Gauge = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::HudJob10Gauge_updateState(nGUIHudJob10::GAUGE_MODE geugeMode, f32 geugeValue, f32 geugeValueMax) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIHudJob10Gauge != nullptr) {
        mpGUIHudJob10Gauge->updateState(geugeMode, geugeValue, geugeValueMax);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::createJobHud(u32 jobId) {
    // Approximate from the ELF
    if (static_cast<int>(jobId) <= 254) {
        switch (jobId - 3u) {
            case 0:
            {
                static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeArts();
                break;
            }
            case 2:
            {
                static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeArts();
                break;
            }
            case 3:
            {
                static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeSorcery();
                if (jobId != 9) {
                    if (jobId == 255) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeArts();
                        static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeArtsV01_03();
                    }
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeArtsV01_03();
                }
                break;
            }
            case 6:
            {
                static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeArtsV01_03();
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        if (jobId == 255) {
            static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeSorcery();
            if (jobId != 9) {
                static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeArts();
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeArtsV01_03();
        }
    }
}

__attribute__((weak)) void sGUIExt::deleteJobHud() {
    DDON_STUB("sGUIExt::deleteJobHud")
    /* stub */
}

__attribute__((weak)) void sGUIExt::createTouchTargetSelector() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUITouchTargetSelector != nullptr) {
        mpGUITouchTargetSelector->kill();
        mpGUITouchTargetSelector = nullptr;
    }
    mpGUITouchTargetSelector = new (16u) uGUITouchTargetSelector();
    if (mpGUITouchTargetSelector != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUITouchTargetSelector, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteTouchTargetSelector() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUITouchTargetSelector != nullptr) {
        mpGUITouchTargetSelector->kill();
        mpGUITouchTargetSelector = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::createTextHud() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUITextHud != nullptr) {
        mpGUITextHud->kill();
        mpGUITextHud = nullptr;
    }
    mpGUITextHud = new (16u) uGUITextHud();
    if (mpGUITextHud != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUITextHud, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteTextHud() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUITextHud != nullptr) {
        mpGUITextHud->kill();
        mpGUITextHud = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::startTextHud(u32 hudMsgId, u32 optionHudMsgId) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUITextHud != nullptr) {
        mpGUITextHud->setMessage(hudMsgId, optionHudMsgId);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::startTextHud(u32 hudMsgId, nKeyCustom::KB_CUSTOM keyCustom, bool isIgnoreModifier) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUITextHud != nullptr) {
        mpGUITextHud->setMessage(hudMsgId, keyCustom, isIgnoreModifier);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::endTextHud() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUITextHud != nullptr) {
        mpGUITextHud->erase();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::createHudCustomSkillPallet() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIHudCustomSkillPallet != nullptr) {
        mpGUIHudCustomSkillPallet->kill();
        mpGUIHudCustomSkillPallet = nullptr;
    }
    mpGUIHudCustomSkillPallet = new (16u) uGUIHudCustomSkillPallet();
    if (mpGUIHudCustomSkillPallet != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIHudCustomSkillPallet, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteHudCustomSkillPallet() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIHudCustomSkillPallet != nullptr) {
        mpGUIHudCustomSkillPallet->kill();
        mpGUIHudCustomSkillPallet = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::showHudCustomSkillPallet(nHuman::CUSTOM_SKILL_GROUP customSkillGroup) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIHudCustomSkillPallet != nullptr) {
        mpGUIHudCustomSkillPallet->initCustomSkillGroup(customSkillGroup);
        mpGUIHudCustomSkillPallet->show();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::hideHudCustomSkillPallet() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIHudCustomSkillPallet != nullptr) {
        mpGUIHudCustomSkillPallet->hide();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::switchHudCustomSkillPallet(nHuman::CUSTOM_SKILL_GROUP customSkillGroup) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIHudCustomSkillPallet != nullptr) {
        mpGUIHudCustomSkillPallet->switchCustomSkillGroup(customSkillGroup);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::createShakeEnemy() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIShakeEnemy != nullptr) {
        mpGUIShakeEnemy->kill();
        mpGUIShakeEnemy = nullptr;
    }
    mpGUIShakeEnemy = new (16u) uGUIShakeEnemy();
    if (mpGUIShakeEnemy != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIShakeEnemy, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteShakeEnemy() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIShakeEnemy != nullptr) {
        mpGUIShakeEnemy->kill();
        mpGUIShakeEnemy = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::createEngageInfo() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIEngageInfo != nullptr) {
        mpGUIEngageInfo->kill();
        mpGUIEngageInfo = nullptr;
    }
    mpGUIEngageInfo = new (16u) uGUIEngageInfo();
    if (mpGUIEngageInfo != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIEngageInfo, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteEngageInfo() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIEngageInfo != nullptr) {
        mpGUIEngageInfo->kill();
        mpGUIEngageInfo = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::createGainInfo() {
    // Approximate from the ELF
    u64 v0_9 = sUnitExt::GPT_UI_SUB;
    for (u32 i = 0; i != 8; i = i + 1u) {
        if (mpGUIGainInfo[i] != nullptr) {
            mpGUIGainInfo[i]->kill();
            mpGUIGainInfo[i] = nullptr;
        }
        uGUIGainInfo* t0 = new (16u) uGUIGainInfo;
        if ((mpGUIGainInfo[i] = t0) != nullptr) {
            t0->setSleep(true);
            sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(mpGUIGainInfo[i]), v0_9);
        }
    }
}

void sGUIExt::deleteGainInfo() {
    if (mpGUIGainInfo[0] != nullptr) {
        mpGUIGainInfo[0]->kill();
        mpGUIGainInfo[0] = nullptr;
    }
    if (mpGUIGainInfo[1] != nullptr) {
        mpGUIGainInfo[1]->kill();
        mpGUIGainInfo[1] = nullptr;
    }
    if (mpGUIGainInfo[2] != nullptr) {
        mpGUIGainInfo[2]->kill();
        mpGUIGainInfo[2] = nullptr;
    }
    if (mpGUIGainInfo[3] != nullptr) {
        mpGUIGainInfo[3]->kill();
        mpGUIGainInfo[3] = nullptr;
    }
    if (mpGUIGainInfo[4] != nullptr) {
        mpGUIGainInfo[4]->kill();
        mpGUIGainInfo[4] = nullptr;
    }
    if (mpGUIGainInfo[5] != nullptr) {
        mpGUIGainInfo[5]->kill();
        mpGUIGainInfo[5] = nullptr;
    }
    if (mpGUIGainInfo[6] != nullptr) {
        mpGUIGainInfo[6]->kill();
        mpGUIGainInfo[6] = nullptr;
    }
    if (mpGUIGainInfo[7] != nullptr) {
        mpGUIGainInfo[7]->kill();
        mpGUIGainInfo[7] = nullptr;
    }
}

__attribute__((weak)) void sGUIExt::addGainInfoQueue(u32 uType, s32 sData0, s32 sData1) {
    DDON_STUB("sGUIExt::addGainInfoQueue")
    /* stub */
}

void sGUIExt::clearGainInfoQueue() {
    memset(static_cast<void*>(&mGainInfoQueue[0][0].mEnable), 0, 2048ul);
}

__attribute__((weak)) void sGUIExt::createSystemMsg(MT_CTSTR msg, u32 errType, u32 baseInitFlags) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if ((mpGUISystemMsg = new (16u) uGUISystemMsg(errType, baseInitFlags, false)) != nullptr) {
        mpGUISystemMsg->setText(msg, -1);
        sUnit::getInstance()->addBottom(LINE_17, static_cast<cUnit*>(mpGUISystemMsg), sUnitExt::GPT_UI_NOSTOP);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::createSystemMsg(MT_CTSTR msg, u32 errType) {
    createSystemMsg(msg, errType, 0u);
}

void sGUIExt::createSystemMsg(MT_CTSTR msg) {
    createSystemMsg(msg, 0u, 0u);
}

void sGUIExt::deleteSystemMsg() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sGUIExt::isSystemMsg() {
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg->isEnable()) {
            return mpGUISystemMsg->mResult != uGUIBase::RESULT_EXIT;
        }
    }
    return false;
}

__attribute__((weak)) void sGUIExt::setSystemMsgWindowInfo(sGUIExt::stSystemMsg Info) {
    DDON_STUB("sGUIExt::setSystemMsgWindowInfo")
    /* stub */
}

void sGUIExt::setSystemMsgMode(u32 uMode) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mMode = uMode;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setSystemMsgSkipType(u32 uSkipType) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mSkipType = uSkipType;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setSystemMsgCntSkipChk(f32 fCnt) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mCntSkipChk = fCnt;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::addSystemMsgChoiceInfo(MT_CTSTR msg, u32 uScheduleId, s32 sPage) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->addChoiceInfo(msg, uScheduleId, nHuman::JOB_ID_NONE, sPage, true);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

s32 sGUIExt::getSystemMsgChoicePos(s32 sPage) {
    if (mpGUISystemMsg != nullptr) {
        return mpGUISystemMsg->getChoicePos(sPage);
    } else {
        return -1;
    }
}

void sGUIExt::exitSystemMsg() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg->mpExitFunc != static_cast<void(uGUIBase::*)()>(0)) {
            mpGUISystemMsg->mpCurrentFunc = mpGUISystemMsg->mpExitFunc;
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setSystemMsgMAWText(u32 uIdx, s32 sNum, s32 sPage) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->setMsgAnalyzeWorkText(uIdx, sNum, sPage);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setSystemMsgRealText(MT_CTSTR pText, s32 sPage) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->setTextReal(pText, sPage);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::createChargesHUD() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIChargesHUD != nullptr) {
        mpGUIChargesHUD->kill();
        mpGUIChargesHUD = nullptr;
    }
    mpGUIChargesHUD = new (16u) uGUIChargesHUD();
    if (mpGUIChargesHUD != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIChargesHUD, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deleteChargesHUD() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIChargesHUD != nullptr) {
        mpGUIChargesHUD->kill();
        mpGUIChargesHUD = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::addDataChargesHUD(u32 charges, u32 disp_flag, MT_CTSTR edit) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIChargesHUD != nullptr) {
        mpGUIChargesHUD->addData(charges, disp_flag, edit);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::addAttributeChargesHUD(u32 attr, u32 disp_flag) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIChargesHUD != nullptr) {
        mpGUIChargesHUD->addAttribute(attr, disp_flag);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::deleteDataChargesHUD() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIChargesHUD != nullptr) {
        mpGUIChargesHUD->deleteData();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setPointerPos(const MtVector2& pos, bool isMove) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPointer != nullptr) {
        mpGUIPointer->setPointerPos(pos, isMove * 2);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::hidePointer(u32 uPrio) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPointer != nullptr) {
        mpGUIPointer->hideReq(uPrio);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::pickPointerSkill(u32 id, u32 type, u32 lv, u32 uPrio) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPointer != nullptr) {
        mpGUIPointer->pickSkill(id, type, lv, uPrio);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::releasePointerItem() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPointer != nullptr) {
        mpGUIPointer->releaseItem();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::clearPointerGuideMsg() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPointer != nullptr) {
        mPointerGuideClearFlag = true;
        mpGUIPointer->clearGuideMsg();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::updatePointerGuide(u32 uPrio) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (!mPointerGuideClearFlag) {
        if (mpGUIPointer != nullptr) {
            mUpdatePointerGuideSetFlag = true;
            mPointerGuideUpdate = true;
            mpGUIPointer->updateGuideMsg(uPrio);
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::setPointerGuideMsg(MT_CTSTR msg, u32 height_type, bool isForceDraw, nKeyCustom::KB_CUSTOM keyCustom) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPointer != nullptr) {
        if (msg != nullptr) {
            if ((*msg) != 0) {
                mPointerGuideClearFlag = false;
                mpGUIPointer->setGuideMsg(msg, height_type, keyCustom, isForceDraw);
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::pointerGuideReq(cUnit* pUnit, u32 Type, u32 Prio, u32 DispPrio, MT_CTSTR str, nKeyCustom::KB_CUSTOM keyCustom) {
    DDON_STUB("sGUIExt::pointerGuideReq")
    /* stub */
}

__attribute__((weak)) void sGUIExt::setPointerPosReq(uGUIBase* pUnit, const MtVector2& pos, u32 uPrio, u32 uUnitPrioGrp, const MtVector2* pPopTarget) {
    DDON_STUB("sGUIExt::setPointerPosReq")
    /* stub */
}

__attribute__((weak)) MtVector3 sGUIExt::getPointerPosPopCmd() {
    DDON_STUB("sGUIExt::getPointerPosPopCmd")
    __builtin_unreachable();
}

MtVector2 sGUIExt::getPointerRequestPosPrev() {
    MtVector2 result;
    if (mpGUIPointer != nullptr) {
        result.x = mpGUIPointer->mRequestPosPrev.x;
        result.y = mpGUIPointer->mRequestPosPrev.y;
    } else {
        result.x = 0.0f;
        result.y = 0.0f;
    }
    return result;
}

void sGUIExt::setPopReqSetting(uGUIPopCmd01* pGUI) {
    // Approximate from the ELF
    if (pGUI == nullptr) {
        return;
    }
    if (mpGUIPointer == nullptr) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mpGUIPointer->setPopCmdPrio(pGUI->getBasePointerPriority());
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sGUIExt::isEnablePosPopCmd() {
    // Approximate from the ELF
    if (mpGUIPointer != nullptr) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
            bool t0 = mpGUIPointer->isEnablePosPopCmd();
            if (mThreadSafe || (cSystem::mJobSafe)) {
                int t1 = scePthreadMutexUnlock(&mCS.mCSection);
                if (t1 != 0) {
                    abort();
                }
                return t0;
            } else {
                return t0;
            }
        } else {
            bool t0 = mpGUIPointer->isEnablePosPopCmd();
            if (mThreadSafe || (cSystem::mJobSafe)) {
                int t1 = scePthreadMutexUnlock(&mCS.mCSection);
                if (t1 != 0) {
                    abort();
                }
                return t0;
            } else {
                return t0;
            }
        }
    } else {
        return true;
    }
}

__attribute__((weak)) void sGUIExt::createNpcWindow() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->kill();
        mpGUINpcWindow = nullptr;
    }
    mpGUINpcWindow = new (16u) uGUINpcWindow();
    if (mpGUINpcWindow != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUINpcWindow, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::restartNpcWindow() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->restart();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::killNpcWindow() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->kill();
        mpGUINpcWindow = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::addNpcWindowText(MT_CTSTR text) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->addPageInfo(text);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

MT_CTSTR sGUIExt::getNpcWindowText(s32 sPage) {
    if (mpGUINpcWindow != nullptr) {
        return mpGUINpcWindow->getText(sPage);
    } else {
        return "";
    }
}

void sGUIExt::setNpcWindowInfo(MT_CTSTR name, u32 uNpcGender, u32 uNpcEnj, bool bNpcEnjDisp) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->setNpcName(name);
        mpGUINpcWindow->mNpcGender = uNpcGender;
        mpGUINpcWindow->mNpcEnj = uNpcEnj;
        mpGUINpcWindow->mNpcEnjDisp = bNpcEnjDisp;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setNpcWindowTimer(f32 fSec) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->mCntSkipChk = fSec;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setNpcWindowChoiceTitle(MT_CTSTR text, s32 sPage) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->setChoiceTitle(text, sPage);
        mpGUINpcWindow->mReqUpdateDisp = true;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::addNpcWindowChoiceInfo(MT_CTSTR text, u32 uScheduleId, nHuman::JOB_ENUM job, s32 sPage, bool isDispLv) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->addChoiceInfo(text, uScheduleId, job, sPage, isDispLv);
        mpGUINpcWindow->mReqUpdateDisp = true;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

s32 sGUIExt::getNpcWindowChoiceSelectedPos(s32 sPage) {
    if (mpGUINpcWindow != nullptr) {
        return mpGUINpcWindow->getChoicePos(-1);
    } else {
        return -3;
    }
}

bool sGUIExt::isNpcWindowEnd() {
    if (mpGUINpcWindow != nullptr) {
        if (mpGUINpcWindow->mResult != uGUIBase::RESULT_EXIT) {
            return !mpGUINpcWindow->isMessageWait();
        }
    }
    return true;
}

u32 sGUIExt::getNpcWindowCurrentPage() {
    if (mpGUINpcWindow != nullptr) {
        return mpGUINpcWindow->getCurrentPage();
    } else {
        return 0;
    }
}

u32 sGUIExt::getNpcWindowFinalPageIdx() {
    if (mpGUINpcWindow != nullptr) {
        return mpGUINpcWindow->getFinalPageIdx();
    } else {
        return 0;
    }
}

void sGUIExt::finishNpcWindow() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->finish();
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::deleteNpcWindow() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->kill();
        mpGUINpcWindow = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setNpcWindowMAWText(u32 uIdx, MT_CTSTR pMsg, s32 sPage) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->setMsgAnalyzeWorkText(uIdx, pMsg, sPage);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setNpcWindowMAWText(u32 uIdx, s32 sNum, s32 sPage) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->setMsgAnalyzeWorkText(uIdx, sNum, sPage);
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::setNpcWindowScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    DDON_STUB("sGUIExt::setNpcWindowScheduleId")
    /* stub */
}

void sGUIExt::setNpcWindowAutoColor(bool autoColor) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->mMsgAnalyzeAutoColor = autoColor;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setNpcWindowAutoClear(bool autoClear) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->mMsgAnalyzeAutoClear = autoClear;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

uGUIBase* sGUIExt::createRankingBoard() {
    setSingletonMenu(static_cast<uGUIBase*>((&uGUIRankingBoard::DTI)->newInstance()));
    return mpSingletonMenu;
}

uGUIBase* sGUIExt::createEventBoard() {
    return nullptr;
}

void sGUIExt::createQuestBoard() {
    static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::QUEST_BOARD, sGUIExt::SHOPTITLE_TYPE::NODISP);
    if (mpGUIQuestBoard != nullptr) {
        return;
    }
    setSingletonMenu(static_cast<uGUIBase*>((&uGUIQuestBoard::DTI)->newInstance()));
    mpGUIQuestBoard = static_cast<uGUIQuestBoard*>(mpSingletonMenu);
}

__attribute__((weak)) void sGUIExt::deleteQuestBoard() {
    sGUIExt* t1 = static_cast<sGUIExt*>(sGUI::getInstance());
    
    if (t1->mThreadSafe || cSystem::mJobSafe) {
        if (scePthreadMutexLock(&t1->mCS.mCSection) != 0) {
            abort();
        }
    }
    if (t1->mpGUIShopTitle != nullptr) {
        t1->mpGUIShopTitle->kill();
        t1->mpGUIShopTitle = nullptr;
    }
    if (t1->mThreadSafe || cSystem::mJobSafe) {
        if (scePthreadMutexUnlock(&t1->mCS.mCSection) != 0) {
            abort();
        }
    }
    
    if (mpGUIQuestBoard == mpSingletonMenu) {
        if (mThreadSafe || cSystem::mJobSafe) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        if (mpSingletonMenu != nullptr) {
            mpSingletonMenu->kill();
            mpSingletonMenu = nullptr;
        }
        if (mThreadSafe || cSystem::mJobSafe) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        mpGUIQuestBoard = nullptr;
    }
}

bool sGUIExt::isExecuteQuestBoard() {
    if ((mpGUIQuestBoard != nullptr) && (mpGUIQuestBoard == mpSingletonMenu)) {
        return mpGUIQuestBoard->mResult == uGUIBase::RESULT_NONE;
    }
    return false;
}

void sGUIExt::createClanQuestBoard() {
    // Approximate from the ELF
    static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::CLAN_QUEST_BOARD, sGUIExt::SHOPTITLE_TYPE::NODISP);
    if (mpGUIClanQuestBoard != nullptr) {
        return;
    }
    setSingletonMenu(static_cast<uGUIBase*>((&uGUIQuestBoard::DTI)->newInstance()));
    mpGUIClanQuestBoard = static_cast<uGUIQuestBoard*>(mpSingletonMenu);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpSingletonMenu) + 8364) = 1;
}

__attribute__((weak)) void sGUIExt::deleteClanQuestBoard() {
    sGUIExt* t1 = static_cast<sGUIExt*>(sGUI::getInstance());
    if (t1->mThreadSafe || cSystem::mJobSafe) {
        if (scePthreadMutexLock(&t1->mCS.mCSection) != 0) {
            abort();
        }
    }
    if (t1->mpGUIShopTitle != nullptr) {
        t1->mpGUIShopTitle->kill();
        t1->mpGUIShopTitle = nullptr;
    }
    if (t1->mThreadSafe || cSystem::mJobSafe) {
        if (scePthreadMutexUnlock(&t1->mCS.mCSection) != 0) {
            abort();
        }
    }
    
    if (mpGUIClanQuestBoard == mpSingletonMenu) {
        if (mThreadSafe || cSystem::mJobSafe) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        if (mpSingletonMenu != nullptr) {
            mpSingletonMenu->kill();
            mpSingletonMenu = nullptr;
        }
        if (mThreadSafe || cSystem::mJobSafe) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        mpGUIClanQuestBoard = nullptr;
    }
}

bool sGUIExt::isExecuteClanQuestBoard() {
    if ((mpGUIClanQuestBoard != nullptr) && (mpGUIClanQuestBoard == mpSingletonMenu)) {
        return mpGUIClanQuestBoard->mResult == uGUIBase::RESULT_NONE;
    }
    return false;
}

__attribute__((weak)) void sGUIExt::createQuestInfo(const MtVector3& pos, nQuest::SCHEDULE_ID* pSchedule) {
    DDON_STUB("sGUIExt::createQuestInfo")
    /* stub */
}

__attribute__((weak)) void sGUIExt::deleteQuestInfo() {
    DDON_STUB("sGUIExt::deleteQuestInfo")
    /* stub */
}

u32 sGUIExt::getQuestInfoResult() {
    if (mpGUIQuestInfo != nullptr) {
        if (mpGUIQuestInfo == mpSingletonMenu) {
            return mpGUIQuestInfo->getQuestInfoResult();
        }
    }
    return 3;
}

void sGUIExt::createDelivery() {
    // Approximate from the ELF
    if (mpGUIQuestDelivery != nullptr) {
        return;
    }
    setSingletonMenu(static_cast<uGUIBase*>((&uGUIQuestDelivery::DTI)->newInstance()));
    mpGUIQuestDelivery = static_cast<uGUIQuestDelivery*>(mpSingletonMenu);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpSingletonMenu) + 2272) = 1;
}

__attribute__((weak)) void sGUIExt::deleteDelivery() {
    DDON_STUB("sGUIExt::deleteDelivery")
    /* stub */
}

bool sGUIExt::isExecuteDelivery() {
    if ((mpGUIQuestDelivery != nullptr) && (mpGUIQuestDelivery == mpSingletonMenu)) {
        return mpGUIQuestDelivery->mResult == uGUIBase::RESULT_NONE;
    }
    return false;
}

__attribute__((weak)) void sGUIExt::createDeliveryItem(nQuest::cGUIDeliveryData* pIndexData) {
    DDON_STUB("sGUIExt::createDeliveryItem")
    /* stub */
}

__attribute__((weak)) void sGUIExt::deleteDeliveryItem() {
    DDON_STUB("sGUIExt::deleteDeliveryItem")
    /* stub */
}

bool sGUIExt::isExecuteDeliveryItem() {
    if ((mpGUIQuestDelivery != nullptr) && (mpGUIQuestDelivery == mpSingletonMenu)) {
        return mpGUIQuestDelivery->mResult == uGUIBase::RESULT_NONE;
    }
    return false;
}

__attribute__((weak)) void sGUIExt::createShopTitle(sGUIExt::SHOPTITLE_TYPE::TitleType Title, sGUIExt::SHOPTITLE_TYPE::Type Type) {
    DDON_STUB("sGUIExt::createShopTitle")
    /* stub */
}

__attribute__((weak)) void sGUIExt::createShopTitle(MT_CTSTR title, MT_CTSTR sub_title, sGUIExt::SHOPTITLE_TYPE::Type Type) {
    DDON_STUB("sGUIExt::createShopTitle")
    /* stub */
}

void sGUIExt::deleteShopTitle() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIShopTitle != nullptr) {
        mpGUIShopTitle->kill();
        mpGUIShopTitle = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::createMapGrid(u32 uMapType) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mMap.mMapType = uMapType;
    mMap.mRno0 = 1;
    mMap.mIsUsageStage = true;
    mMap.mIsFollowPlPos = true;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setFocusMap(uGUIMap* pGUIMap) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mMap.getGUIMap() != nullptr) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMap.getGUIMap()) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMap.getGUIMap()) + 16) = t0 & 0xFFFFF3FFu;
        if ((t0 & 18439u) == 18434) {
            mMap.getGUIMap()->callbackChangeVisibleTrueToFalse();
        }
    }
    if (pGUIMap != nullptr) {
        const MtDTI& t1 = pGUIMap->getDTI();
        MT_CTSTR v0_1 = uGUIMap::DTI.mName;
        for (const MtDTI* v0_0 = &t1;;) {
            if (v0_1 == v0_0->mName) {
                mMap.mpGUIMap = pGUIMap;
                unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pGUIMap) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pGUIMap) + 16) = t2 | 3072u;
                if ((t2 & 18439u) == 18434) {
                    if (((t2 | 3072u) & 18439u) != 18434) {
                        pGUIMap->callbackChangeVisibleTrueToFalse();
                    }
                }
                mMap.mIsReloadGridMapTex = true;
                mMap.mIsReloadFloor = true;
                pGUIMap->clearUpdFrm();
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                        return;
                    }
                }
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
    mMap.mpGUIMap = nullptr;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

uGUIMap* sGUIExt::getFocusMap() {
    // Approximate from the ELF
    uGUIMap* v2_0;
    if (mMap.getGUIMap() == nullptr) {
        v2_0 = nullptr;
    } else {
        const MtDTI& t0 = mMap.getGUIMap()->getDTI();
        MT_CTSTR v0_1 = uGUIMap::DTI.mName;
        if (v0_1 != t0.mName) {
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_0->mpParent == nullptr) {
                    v2_0 = nullptr;
                    return v2_0;
                } else {
                    if (v0_1 != v0_0->mpParent->mName) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
        v2_0 = mMap.getGUIMap();
    }
    return v2_0;
}

void sGUIExt::setMapModeMini(u32 uMode) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mMap.mModeMini = uMode;
    mMap.mIsReloadForce = true;
    static_cast<sPadExt*>(sPad::getInstance())->onAutoRunButtonHold();
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

u32 sGUIExt::getMapModeMini() {
    return mMap.mModeMini;
}

void sGUIExt::setMapMapType(u32 uType, u32 uTargetStage) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (sArea::getInstance() != nullptr) {
        if (uType == 1) {
            mMap.mMapType = static_cast<u32>(!static_cast<sAreaExt*>(sArea::getInstance())->isField());
        } else {
            mMap.mMapType = uType;
        }
    } else {
        mMap.mMapType = uType;
    }
    if (sMarker::getInstance() != nullptr) {
        u32 fieldId = sMarker::getInstance()->getFieldAreaIdFromBelongStage(static_cast<s32>(uTargetStage));
        mMap.mTargetStage = static_cast<u32>(sMarker::getInstance()->getStageNoFromFieldAreaId(fieldId, uTargetStage));
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        mMap.mTargetStage = uTargetStage;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

__attribute__((weak)) void sGUIExt::setLoadingAreaNo(s32 sStageNo, s32 sStartPosNo, bool bCheckLobby) {
    DDON_STUB("sGUIExt::setLoadingAreaNo")
    /* stub */
}

__attribute__((weak)) void sGUIExt::createPlaceName() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPlace != nullptr) {
        mpGUIPlace->kill();
        mpGUIPlace = nullptr;
    }
    mpGUIPlace = new (16u) uGUIPlace();
    if (mpGUIPlace != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpGUIPlace, sUnitExt::GPT_UI_SUB);
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
}

void sGUIExt::deletePlaceName() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPlace != nullptr) {
        mpGUIPlace->kill();
        mpGUIPlace = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::dispStageName(s32 sStageNo) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPlace != nullptr) {
        if (!mpGUIPlace->isDisp()) {
            mpGUIPlace->setStageName(sStageNo);
            mpGUIPlace->startDisp();
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::dispSpotName(u32 spotId) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPlace != nullptr) {
        if (!mpGUIPlace->isDisp()) {
            mpGUIPlace->setSpotName(spotId);
            mpGUIPlace->startDisp();
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sGUIExt::createInputText() {
    if (mpGUIInputText != nullptr) {
        mpGUIInputText->kill();
        mpGUIInputText = nullptr;
    }
    {
        uGUIInputText* const unit = new (16u) uGUIInputText();
        if (unit != nullptr) {
            sUnit::getInstance()->addBottom(LINE_17, unit, sUnitExt::GPT_UI_NOSTOP);
            mpGUIInputText = unit;
        }
    }
    if (mpGUIPopCnvWnd != nullptr) {
        mpGUIPopCnvWnd->kill();
        mpGUIPopCnvWnd = nullptr;
    }
    {
        uGUIPopCnvWnd* const unit = new (16u) uGUIPopCnvWnd();
        if (unit != nullptr) {
            sUnit::getInstance()->addBottom(LINE_17, unit, sUnitExt::GPT_UI_NOSTOP);
            mpGUIPopCnvWnd = unit;
        }
    }
}

bool sGUIExt::isInputTextVisible() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (mpGUIInputText != nullptr) {
        return mpGUIInputText->isTextVisible();
    } else {
        return false;
    }
}

f32 sGUIExt::getInputTextCaretWidth() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (mpGUIInputText != nullptr) {
        return mpGUIInputText->getCaretWidth();
    } else {
        return 0.0f;
    }
}

void sGUIExt::setInputTextPosScale(const cGUIObjMessage* objMessage, const MtVector3& unitPos, f32 scale) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (mpGUIInputText == nullptr) {
        return;
    }
    mpGUIInputText->setPosScale(objMessage, unitPos, scale);
}

void sGUIExt::setInputTextProperty(const MtFloat2& pos, const MtSize& fontSize, const MtFloat2& messageSize, u32 autoWrap, u32 layout, u32 controlPoint, f32 instNullScale, f32 inputModeIconWidth, bool isWallpaper, const MtFloat2* maskSize) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (mpGUIInputText == nullptr) {
        return;
    }
    mpGUIInputText->setProperty(pos, fontSize, messageSize, autoWrap, layout, controlPoint, instNullScale, inputModeIconWidth, isWallpaper, maskSize);
}

void sGUIExt::setInputTextProperty(const cGUIObjMessage* objMessage, const MtVector3& unitPos, f32 instNullScale, f32 inputModeIconWidth, const cGUIObjPolygon* objMask) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (mpGUIInputText == nullptr) {
        return;
    }
    mpGUIInputText->setProperty(objMessage, unitPos, instNullScale, inputModeIconWidth, objMask);
}

__attribute__((weak)) const MtRectF sGUIExt::applyInputTextContext(const nInputText::Context& inputTextContext) {
    DDON_STUB("sGUIExt::applyInputTextContext")
    __builtin_unreachable();
}

void sGUIExt::applyCandidateList(const nInputText::CandidateList& candidateList, const MtRectF& compositionRect, bool isDispCompositionRectSide) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (mpGUIPopCnvWnd == nullptr) {
        return;
    }
    mpGUIPopCnvWnd->applyCandidateList(candidateList, compositionRect, isDispCompositionRectSide);
}

__attribute__((weak)) void sGUIExt::startBrowser(MT_CTSTR URL, f32 PosX, f32 PosY, f32 WebSizeW, f32 WebSizeH, bool isMenu, bool isShareNG, u32 browserBuffSize) {
    DDON_STUB("sGUIExt::startBrowser")
    /* stub */
}

__attribute__((weak)) void sGUIExt::startBrowserNoBG(MT_CTSTR URL, f32 PosX, f32 PosY, f32 WebSizeW, f32 WebSizeH) {
    DDON_STUB("sGUIExt::startBrowserNoBG")
    /* stub */
}

void sGUIExt::setBrowserNoCloseMode() {
    sBrowser::getInstance()->mIsInputEnable = false;
    if (mpGUIBrowserBG == nullptr) {
        return;
    }
    mpGUIBrowserBG->setCancelNoActive();
}

void sGUIExt::addBrowserGuide(sGUIExt::BROWSER_GUIDE GuideType) {
    if (mpGUIBrowserBG == nullptr) {
        return;
    }
    mpGUIBrowserBG->addGuide(GuideType);
}

void sGUIExt::setBrowserActive(bool IsActive) {
    if (mpGUIBrowserBG != nullptr) {
        if (!mIsBrowserNoBG) {
            if ((mpGUIBrowserBG->mBaseF & 128u) != 0) {
                sBrowser::getInstance()->mIsInputEnable = IsActive;
            } else {
                if (IsActive) {
                    mpGUIBrowserBG->reactive();
                } else {
                    mpGUIBrowserBG->setNoActive();
                }
            }
        } else {
            sBrowser::getInstance()->mIsInputEnable = IsActive;
        }
    } else {
        sBrowser::getInstance()->mIsInputEnable = IsActive;
    }
}

__attribute__((weak)) void sGUIExt::endBrowser() {
    DDON_STUB("sGUIExt::endBrowser")
    /* stub */
}

bool sGUIExt::isExecBrowser() {
    return mIsBrowserExec;
}

bool sGUIExt::isEnableBrowser() {
    if (mIsBrowserExec) {
        return sBrowser::getInstance()->isInputEnable();
    } else {
        return false;
    }
}

void sGUIExt::browserCallBack(s32& Width, s32& Height, MT_CTSTR TypeName, MT_CTSTR Url) {
    if (mpGUIBrowserBG == nullptr) {
        return;
    }
    mpGUIBrowserBG->setWebSize(static_cast<float>(Width), static_cast<float>(Height));
    mpGUIBrowserBG->restart();
}

nGUIExt::BROWSER_RESULT sGUIExt::getBrowserResult() {
    if (mpGUIBrowserBG != nullptr) {
        return mpGUIBrowserBG->getBrowserResult();
    } else {
        return nGUIExt::BROWSER_RESULT_CANCEL;
    }
}

void sGUIExt::setLowPriorityBrowser() {
    if (mpGUIBrowserBG == nullptr) {
        return;
    }
    mpGUIBrowserBG->replacePriority(10u);
}

void sGUIExt::resetPriorityBrowser() {
    if (mpGUIBrowserBG == nullptr) {
        return;
    }
    mpGUIBrowserBG->replacePriority(11u);
}

void sGUIExt::stopBrowserOperate() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mIsBrowserExec) {
        mIsStopBrowserOperate = true;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::cancelStopBrowserOperate() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mIsStopBrowserOperate) {
        mIsStopBrowserOperate = false;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::setBrowserPos(f32 PosX, f32 PosY) {
    if (mpGUIBrowserBG == nullptr) {
        return;
    }
    mpGUIBrowserBG->mPos.x = PosX;
    mpGUIBrowserBG->mPos.y = PosY;
    mpGUIBrowserBG->mPos.pad_ = 0.0f;
}

__attribute__((weak)) void sGUIExt::setupBrowserDrawByLoadingState() {
    DDON_STUB("sGUIExt::setupBrowserDrawByLoadingState")
    /* stub */
}

bool sGUIExt::isBrowserInputEnable() {
    // Approximate from the ELF
    if ((mMenuUIF & 20u) != 0) {
        return false;
    } else {
        if ((sArea::getInstance() != nullptr) && static_cast<sAreaExt*>(sArea::getInstance())->isAreaLoading()) {
            return false;
        }
        if (sGame::getInstance() != nullptr) {
            if (sGame::getInstance()->isFadeEnd() && !sGame::getInstance()->isFadeBlack()) {
                return true;
            }
            return false;
        } else {
            return true;
        }
    }
}

bool sGUIExt::isChangeBannerSize(f32 scale, const MtSize& screen_size) {
    if (mBannerDispScale == scale) {
        return screen_size.wh != mBannerDispScreenSize.wh;
    } else {
        return true;
    }
}

__attribute__((weak)) bool sGUIExt::initEventBanner() {
    DDON_STUB("sGUIExt::initEventBanner")
    return {};
}

void sGUIExt::wakeupEventBanner() {
    // Approximate from the ELF
    if (!mIsEventBannerInit) {
        initEventBanner();
    }
    if (mpGUIBrowserBG != nullptr) {
        mpGUIBrowserBG->setGUIMove(true);
        if (mpGUIBrowserBG != nullptr) {
            if (!mIsBrowserNoBG) {
                if ((mpGUIBrowserBG->mBaseF & 128u) != 0) {
                    sBrowser::getInstance()->mIsInputEnable = true;
                } else {
                    mpGUIBrowserBG->reactive();
                }
            } else {
                sBrowser::getInstance()->mIsInputEnable = true;
            }
        } else {
            sBrowser::getInstance()->mIsInputEnable = true;
        }
        mpGUIBrowserBG->setBGDispOffMode(true);
        mpGUIBrowserBG->clearGuide();
        mpGUIBrowserBG->mIsKeyOff = true;
        if (mpGUIBrowserBG != nullptr) {
            mpGUIBrowserBG->setWindowActive(false);
            mpGUIBrowserBG->mIsKeyOff = true;
            mpGUIBrowserBG->replacePriority(10u);
        }
    }
    mIsBrowserExec = false;
    mIsActiveEventBanner = false;
    sBrowser::getInstance()->mIsInputEnable = false;
}

__attribute__((weak)) void sGUIExt::sleepEventBanner() {
    DDON_STUB("sGUIExt::sleepEventBanner")
    /* stub */
}

void sGUIExt::exitEventBanner() {
    endBrowser();
    mIsEventBannerInit = false;
    mIsActiveEventBanner = false;
}

void sGUIExt::setActiveEventBanner(bool IsActive) {
    // Approximate from the ELF
    if (mpGUIBrowserBG != nullptr) {
        mpGUIBrowserBG->setWindowActive(IsActive);
        mpGUIBrowserBG->mIsKeyOff = !IsActive;
        mpGUIBrowserBG->replacePriority(static_cast<u32>(static_cast<unsigned long>(IsActive) | 10));
        mIsBrowserExec = IsActive;
        mIsActiveEventBanner = mIsBrowserExec;
        sBrowser* t0 = sBrowser::getInstance();
        if (IsActive) {
            t0->mFunctionButton = t0->mFunctionButton & 0xFFFFFFFBu;
        }
        t0->mIsInputEnable = IsActive;
    } else {
        mIsBrowserExec = IsActive;
        mIsActiveEventBanner = mIsBrowserExec;
        sBrowser* t0 = sBrowser::getInstance();
        if (IsActive) {
            t0->mFunctionButton = t0->mFunctionButton & 0xFFFFFFFBu;
        }
        t0->mIsInputEnable = IsActive;
    }
}

inline void sGUIExt::mgrBrowser() {
    if (!mIsBrowserExec) {
        return;
    }
    if (!mIsBrowserNoBG) {
        if (mpGUIBrowserBG != nullptr) {
            if ((mpGUIBrowserBG->mBaseF & 128u) != 0) {
                mIsBrowserExec = false;
            }
        } else {
            if (!(sBrowser::mpInstance)->sBrowser::isBusy()) {
                mIsBrowserExec = false;
            }
        }
    } else {
        if (!(sBrowser::mpInstance)->sBrowser::isBusy()) {
            mIsBrowserExec = false;
        }
    }
}

void sGUIExt::setOpenCommunityList(uGUICommunityList* pGUICommunityList) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mpGUICommunityList = pGUICommunityList;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sGUIExt::reqCloseCommunityList() {
    if (getOpenCommunityList() == nullptr) {
        return;
    }
    getOpenCommunityList()->mReqClose = true;
}

void sGUIExt::setInputState(bool flg) {
    if (flg) {
        sceAtomicAdd32Relaxed(&mInputState, 1);
    } else {
        sceAtomicAdd32Relaxed(&mInputState, -1);
    }
}

__attribute__((weak)) void sGUIExt::moveMenuUIF() {
    DDON_STUB("sGUIExt::moveMenuUIF")
    /* stub */
}

__attribute__((weak)) void sGUIExt::movePlayerIdlingEmotion() {
    DDON_STUB("sGUIExt::movePlayerIdlingEmotion")
    /* stub */
}

__attribute__((weak)) void sGUIExt::moveOnlineStatusAFK() {
    DDON_STUB("sGUIExt::moveOnlineStatusAFK")
    /* stub */
}

void sGUIExt::setServerOption() {
    mServerOption.mIsDispHeadArmorPl = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispHeadArmorPl;
    mServerOption.mIsDispHeadArmorPawn = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispHeadArmorPawn;
    mServerOption.mIsDispLanternPl = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispLanternPl;
    mServerOption.mIsDispLanternPawn = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispLanternPawn;
    mServerOption.mIsClanNtc = sGame::getInstance()->mCharData.isClanNtc();
}

__attribute__((weak)) void sGUIExt::moveServerOption() {
    DDON_STUB("sGUIExt::moveServerOption")
    /* stub */
}

__attribute__((weak)) void sGUIExt::moveChargeInfo() {
    DDON_STUB("sGUIExt::moveChargeInfo")
    /* stub */
}

__attribute__((weak)) void sGUIExt::moveAnnounce() {
    DDON_STUB("sGUIExt::moveAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::moveInfomation() {
    DDON_STUB("sGUIExt::moveInfomation")
    /* stub */
}

__attribute__((weak)) void sGUIExt::moveQueueAnnounce() {
    DDON_STUB("sGUIExt::moveQueueAnnounce")
    /* stub */
}

__attribute__((weak)) void sGUIExt::moveGainInfoQueue() {
    DDON_STUB("sGUIExt::moveGainInfoQueue")
    /* stub */
}

void sGUIExt::movePointer() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpGUIPointer != nullptr) {
        mpGUIPointer->setupPosFromReq();
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (sMain::getInstance()->mSkip != 0) {
        if (mUpdatePointerGuideSetFlag) {
            if (!mPointerGuideUpdate) {
                mUpdatePointerGuideSetFlag = false;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                if (mpGUIPointer != nullptr) {
                    mpGUIPointer->hideGuide();
                }
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
            } else {
                mPointerGuideUpdate = false;
            }
        }
    } else {
        if (!sMain::getInstance()->mPause) {
            if (mUpdatePointerGuideSetFlag) {
                if (!mPointerGuideUpdate) {
                    mUpdatePointerGuideSetFlag = false;
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                    if (mpGUIPointer != nullptr) {
                        mpGUIPointer->hideGuide();
                    }
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                } else {
                    mPointerGuideUpdate = false;
                }
            }
        }
    }
}

void sGUIExt::movePointerGuide() {
    // Approximate from the ELF
    if (mRequestPointerGude.mpUnit != nullptr) {
        if (mRequestPointerGude.mType == 2) {
            sGUI* t0 = sGUI::getInstance();
            if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexLock(&t0->mCS.mCSection) != 0) {
                    abort();
                }
            }
            if (static_cast<sGUIExt*>(t0)->mpGUIPointer != nullptr) {
                static_cast<sGUIExt*>(t0)->mPointerGuideClearFlag = true;
                static_cast<sGUIExt*>(t0)->mpGUIPointer->clearGuideMsg();
            }
            if (t0->mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&t0->mCS.mCSection) != 0) {
                    abort();
                }
            }
            mRequestPointerGude.mpUnit = nullptr;
        } else {
            if (mRequestPointerGude.mType == 1) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(mRequestPointerGude.mMsg.ptr(), 1u, false, mRequestPointerGude.mKeyCustom);
                sGUI* t1 = sGUI::getInstance();
                u32 t2 = mRequestPointerGude.mDispPrio;
                if (t1->mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexLock(&t1->mCS.mCSection) != 0) {
                        abort();
                    }
                }
                if (!static_cast<sGUIExt*>(t1)->mPointerGuideClearFlag) {
                    if (static_cast<sGUIExt*>(t1)->mpGUIPointer != nullptr) {
                        *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(t1) + 865) = 257;
                        static_cast<sGUIExt*>(t1)->mpGUIPointer->updateGuideMsg(t2);
                    }
                }
                if (t1->mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&t1->mCS.mCSection) != 0) {
                        abort();
                    }
                }
                mRequestPointerGude.mpUnit = nullptr;
            } else {
                mRequestPointerGude.mpUnit = nullptr;
            }
        }
    } else {
        mRequestPointerGude.mpUnit = nullptr;
    }
}

__attribute__((weak)) void sGUIExt::resetNgward(nGUIExt::NG_WORD_TYPE type) {
    DDON_STUB("sGUIExt::resetNgward")
    /* stub */
}

__attribute__((weak)) void sGUIExt::setupNgWord(rGUIMessage* pRes, nGUIExt::NG_WORD_TYPE type, bool isReset) {
    DDON_STUB("sGUIExt::setupNgWord")
    /* stub */
}

__attribute__((weak)) void sGUIExt::setSameWordMap(rGUIMessage* pRes, bool isReset) {
    DDON_STUB("sGUIExt::setSameWordMap")
    /* stub */
}

void sGUIExt::setSameWordMap(rReplaceWardGmdList* pRes, bool isReset) {
    // Approximate from the ELF
    if (pRes != nullptr) {
        if (isReset) {
            if (mSameWardInfoArray.mLength != 0) {
                u32 v0_0 = mSameWardInfoArray.mLength;
                unsigned int i0_3 = 0;
                u32 v1_0;
                for (;;) {
                    if (mSameWardInfoArray.mpArray[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        delete mSameWardInfoArray.mpArray[i0_3];
                        v1_0 = mSameWardInfoArray.mLength;
                    }
                    if ((i0_3 + 1u) < v1_0) {
                        v0_0 = v1_0;
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (mSameWardInfoArray.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSameWardInfoArray.mpArray));
            }
            mSameWardInfoArray.mpArray = nullptr;
            mSameWardInfoArray.mBufsiz = 0;
            mSameWardInfoArray.mLength = 0;
        }
        u32 dataNum = pRes->getDataNum();
        if (dataNum != 0) {
            for (unsigned int i4_3 = 0;;) {
                cReplaceWardGmdList* t0 = pRes->getData(i4_3);
                if (t0 != nullptr) {
                    cResource* t1 = sArchiveManager::getInstance()->createRes(t0->mGmdResPath.mId, 1u, false);
                    if (t1 != nullptr) {
                        setSameWordMap(static_cast<rGUIMessage*>(t1), false);
                        t1->release();
                    }
                }
                if (dataNum != (i4_3 + 1u)) {
                    i4_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

__attribute__((weak)) void sGUIExt::replaceSameWord(sGUIExt::cReplaceWardMap* pReplaceWardMapArray, u32 arraySize) {
    DDON_STUB("sGUIExt::replaceSameWord")
    /* stub */
}

__attribute__((weak)) bool sGUIExt::isRegistedReplaceWard2(MT_CTSTR str) const {
    DDON_STUB("sGUIExt::isRegistedReplaceWard2")
    return {};
}

__attribute__((weak)) void sGUIExt::analyzeTagExtend(cGUIMessageAnalyzer* pAnalyzer, u32 tag, MT_CTSTR pParam, bool end, uGUI* pUnit) {
    DDON_STUB("sGUIExt::analyzeTagExtend")
    /* stub */
}

__attribute__((weak)) u32 sGUIExt::analyzeTagIcon(MT_CTSTR pParam, nGUI::ICON_INFO* pIconInfo) {
    DDON_STUB("sGUIExt::analyzeTagIcon")
    return {};
}

__attribute__((weak)) void sGUIExt::setAnalyzerMsgEx(cGUIMessageAnalyzer* pAnalyzer, uGUI* pUnit, MT_CTSTR format) {
    DDON_STUB("sGUIExt::setAnalyzerMsgEx")
    /* stub */
}

__attribute__((weak)) void sGUIExt::analyzeTagKeyCustom(cGUIMessageAnalyzer* pAnalyzer, MT_CTSTR pParam, u8 actPltType) {
    DDON_STUB("sGUIExt::analyzeTagKeyCustom")
    /* stub */
}

__attribute__((weak)) void sGUIExt::analyzeTagKeyCustomText(cGUIMessageAnalyzer* pAnalyzer, MT_CTSTR pParam, u8 actPltType) {
    nGUIExt::StringKeyName key_name;
    
    if (pParam != nullptr) {
        if (*pParam != '\0') {
            const nKeyCustom::KB_CUSTOM key_custom =
                sInputManager::getInstance()->getCustomKeyIdFromTagParam(pParam);
            if (key_custom != 0) {
                if (actPltType == 1) {
                    cGUIUtility::getKeyText(
                        key_name, key_custom,
                        static_cast<cGUIUtility::ICON_TAG_OUT_TYPE>(0),
                        static_cast<cGUIUtility::ICON_TAG_JOINT_TYPE>(1), 0);
                } else if (actPltType == 0) {
                    cGUIUtility::getPadText(
                        key_name, key_custom,
                        static_cast<cGUIUtility::ICON_TAG_OUT_TYPE>(0),
                        static_cast<cGUIUtility::ICON_TAG_JOINT_TYPE>(1), 0);
                }
            }
        }
    
        const u32 key_name_length = *reinterpret_cast<const u32*>(&key_name);
        if (key_name_length != 0) {
            pAnalyzer->analyzeMessage(
                reinterpret_cast<MT_CTSTR>(&key_name) + sizeof(u32),
                key_name_length);
            return;
        }
    }
    
    const auto* t1 = static_cast<const sGUIExt*>(sGUI::getInstance())->mpMsgKeyName;
    
    MT_CTSTR t2 = "";
    if (t1 != nullptr) {
        const auto* t3 = t1->getIndex(0x17);
        if (t3 != nullptr) {
            t2 = t1->getMessage(*reinterpret_cast<const u32*>(t3) & 0x7fffffffu);
        }
    }
    const MT_CTSTR blank_name = t2;
    pAnalyzer->analyzeMessage(blank_name, static_cast<u32>(strlen(blank_name)));
}

__attribute__((weak)) void sGUIExt::sortPrioHandleDistCam(u32 uPrioGrp) {
    DDON_STUB("sGUIExt::sortPrioHandleDistCam")
    /* stub */
}

bool sGUIExt::isHighResolution() {
    // Approximate from the ELF
    if (sRender::getInstance() != nullptr) {
        if (sRender::getInstance()->mScreenSize.w <= 1679) {
            return false;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) u32 sGUIExt::checkEditNameFlag(MT_CTSTR Name, nCharacterEdit::EDIT_NAME_TYPE nameType, nGUIExt::CHARA_EDIT editType) const {
    DDON_STUB("sGUIExt::checkEditNameFlag")
    return {};
}

__attribute__((weak)) nCharacterEdit::EDIT_NAME_CHECK sGUIExt::checkEditNameType(MT_CTSTR FirstName, MT_CTSTR LastName, nGUIExt::CHARA_EDIT editType) const {
    DDON_STUB("sGUIExt::checkEditNameType")
    return {};
}

bool sGUIExt::isLobbyWarpRequest(s32 stage_no) {
    // Approximate from the ELF
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby() && (sGame::getInstance()->mStageNo == stage_no)) {
        return true;
    }
    return false;
}

__attribute__((weak)) u32 sGUIExt::dlTicketRequest() {
    DDON_STUB("sGUIExt::dlTicketRequest")
    return {};
}

__attribute__((weak)) bool sGUIExt::dlTicketWaiting(u32& pRequestNo) {
    DDON_STUB("sGUIExt::dlTicketWaiting")
    return {};
}

__attribute__((weak)) void sGUIExt::dlTicketReturn(u32 requestNo) {
    DDON_STUB("sGUIExt::dlTicketReturn")
    /* stub */
}

__attribute__((weak)) void sGUIExt::moveDlTicket() {
    DDON_STUB("sGUIExt::moveDlTicket")
    /* stub */
}

s32 sGUIExt::getClanEmblemMarkNum() const {
    return 33;
}

__attribute__((weak)) bool sGUIExt::getClanEmblemArcName(sGUIExt::ClanEmblemMarkArcNameString& arcName, s32 markId) const {
    DDON_STUB("sGUIExt::getClanEmblemArcName")
    return {};
}

s32 sGUIExt::getClanEmblemBaseNum() const {
    return 18;
}

s32 sGUIExt::getClanEmblemColorNum(uGUIBase* pGUI) const {
    if (pGUI->getEmblemColorTableRes() != nullptr) {
        return static_cast<s32>(pGUI->getEmblemColorTableRes()->getDataNum());
    } else {
        return 2;
    }
}

__attribute__((weak)) MtColor sGUIExt::getClanEmblemColor(uGUIBase* pGUI, s32 colorId) const {
    DDON_STUB("sGUIExt::getClanEmblemColor")
    __builtin_unreachable();
}

bool sGUIExt::isPlActThrow(MT_CTSTR str) {
    if ((*str) != '\0') {
        cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
        if (pContext != nullptr) {
            uHuman* pPlayer = sPlayerManager::getInstance()->getPlayer(pContext);
            if ((pPlayer != nullptr) && (strcmp(pPlayer->getNowThrowItemUId(), str) == 0)) {
                return true;
            }
            return false;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void sGUIExt::requestOpenServerUI(u32 uiid) {
    if (mpServerUIControl == nullptr) {
        return;
    }
    if (mpServerUIControl->mState == 0) {
        mpServerUIControl->openServerUI(uiid);
    }
}

bool sGUIExt::isActiveServerUI() {
    if (mpServerUIControl != nullptr) {
        if (mpServerUIControl->mState == 0) {
            return mpServerUIControl->mServerUIList.mLength != 0;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

void sGUIExt::catchServerUINtc(nUserSession::CPacket_S2C_OPEN_UI_NTC* packet) {
    if (mpServerUIControl == nullptr) {
        return;
    }
    mpServerUIControl->catchServerUINtc(packet);
}

inline sGUIExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::MyDTI sGUIExt::DTI("sGUIExt", &::sGUI::DTI, 39264ul, 0u, 0u);

alignas(4) unsigned char sGUIExt_FONT_COLOR_DEFAULT_bytes[4] __asm__("_ZN7sGUIExt18FONT_COLOR_DEFAULTE") = {0xc8, 0xc8, 0xc8, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_FOCUS_bytes[4] __asm__("_ZN7sGUIExt16FONT_COLOR_FOCUSE") = {0xe6, 0xe6, 0xe6, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_UNFOCUS_bytes[4] __asm__("_ZN7sGUIExt18FONT_COLOR_UNFOCUSE") = {0x96, 0x96, 0x96, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_TITLE_bytes[4] __asm__("_ZN7sGUIExt16FONT_COLOR_TITLEE") = {0x4b, 0x46, 0x28, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_SELECT_bytes[4] __asm__("_ZN7sGUIExt17FONT_COLOR_SELECTE") = {0xa0, 0x78, 0x00, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_DISABLE_bytes[4] __asm__("_ZN7sGUIExt18FONT_COLOR_DISABLEE") = {0x64, 0x64, 0x64, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_ERROR_bytes[4] __asm__("_ZN7sGUIExt16FONT_COLOR_ERRORE") = {0xaa, 0x14, 0x14, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_ERROR_DIALOG_bytes[4] __asm__("_ZN7sGUIExt23FONT_COLOR_ERROR_DIALOGE") = {0xf0, 0xe6, 0xb0, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_STATUS_UP_bytes[4] __asm__("_ZN7sGUIExt20FONT_COLOR_STATUS_UPE") = {0x6e, 0xb4, 0xff, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_STATUS_DOWN_bytes[4] __asm__("_ZN7sGUIExt22FONT_COLOR_STATUS_DOWNE") = {0x78, 0x32, 0x32, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_RECOVERY_bytes[4] __asm__("_ZN7sGUIExt19FONT_COLOR_RECOVERYE") = {0x82, 0xb4, 0xb4, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_TOLERANCE_bytes[4] __asm__("_ZN7sGUIExt20FONT_COLOR_TOLERANCEE") = {0x82, 0xb4, 0xb4, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_CHARGE_bytes[4] __asm__("_ZN7sGUIExt17FONT_COLOR_CHARGEE") = {0x82, 0xb4, 0xb4, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_DEFAULT_BLACK_bytes[4] __asm__("_ZN7sGUIExt24FONT_COLOR_DEFAULT_BLACKE") = {0x0a, 0x0a, 0x0a, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_MULTI_SELECT_bytes[4] __asm__("_ZN7sGUIExt23FONT_COLOR_MULTI_SELECTE") = {0x96, 0xff, 0x00, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_ITEM_MAX_bytes[4] __asm__("_ZN7sGUIExt19FONT_COLOR_ITEM_MAXE") = {0xaa, 0x14, 0x14, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_QST_M_bytes[4] __asm__("_ZN7sGUIExt16FONT_COLOR_QST_ME") = {0xe6, 0x77, 0x73, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_QST_S_bytes[4] __asm__("_ZN7sGUIExt16FONT_COLOR_QST_SE") = {0x73, 0xca, 0xe6, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_QST_L_bytes[4] __asm__("_ZN7sGUIExt16FONT_COLOR_QST_LE") = {0xa5, 0xe6, 0x73, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_GAIN_UP_bytes[4] __asm__("_ZN7sGUIExt18FONT_COLOR_GAIN_UPE") = {0x00, 0x5a, 0xb4, 0x00};

alignas(4) unsigned char sGUIExt_FONT_COLOR_GAIN_DOWN_bytes[4] __asm__("_ZN7sGUIExt20FONT_COLOR_GAIN_DOWNE") = {0xb4, 0x00, 0x0a, 0x00};

alignas(4) unsigned char sGUIExt_FONT_COLOR_GAIN_BO_bytes[4] __asm__("_ZN7sGUIExt18FONT_COLOR_GAIN_BOE") = {0x64, 0x32, 0x96, 0x00};

alignas(4) unsigned char sGUIExt_FONT_COLOR_GAIN_PP_bytes[4] __asm__("_ZN7sGUIExt18FONT_COLOR_GAIN_PPE") = {0x50, 0xb4, 0x50, 0x00};

alignas(4) unsigned char sGUIExt_FONT_COLOR_GAUGE_FACILITY_bytes[4] __asm__("_ZN7sGUIExt25FONT_COLOR_GAUGE_FACILITYE") = {0x96, 0x0a, 0x50, 0x00};

alignas(4) unsigned char sGUIExt_FONT_COLOR_GAUGE_PC_bytes[4] __asm__("_ZN7sGUIExt19FONT_COLOR_GAUGE_PCE") = {0x00, 0x46, 0x32, 0x00};

alignas(4) unsigned char sGUIExt_FONT_COLOR_GAUGE_PT_MEMBER_bytes[4] __asm__("_ZN7sGUIExt26FONT_COLOR_GAUGE_PT_MEMBERE") = {0x32, 0xc8, 0xfa, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_CHARGE_COURSE_bytes[4] __asm__("_ZN7sGUIExt24FONT_COLOR_CHARGE_COURSEE") = {0xd7, 0xb4, 0x50, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_ITEM_INFO_UP_bytes[4] __asm__("_ZN7sGUIExt23FONT_COLOR_ITEM_INFO_UPE") = {0x6e, 0xb4, 0xff, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_ITEM_INFO_DOWN_bytes[4] __asm__("_ZN7sGUIExt25FONT_COLOR_ITEM_INFO_DOWNE") = {0xaf, 0x41, 0x41, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_ITEM_INFO_RECOVERY_bytes[4] __asm__("_ZN7sGUIExt29FONT_COLOR_ITEM_INFO_RECOVERYE") = {0x82, 0xa0, 0x5a, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_ITEM_INFO_TOLERANCE_bytes[4] __asm__("_ZN7sGUIExt30FONT_COLOR_ITEM_INFO_TOLERANCEE") = {0x98, 0x76, 0xa6, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_ITEM_INFO_CHARGE_bytes[4] __asm__("_ZN7sGUIExt27FONT_COLOR_ITEM_INFO_CHARGEE") = {0xc2, 0x91, 0xaa, 0xff};

alignas(4) unsigned char sGUIExt_FONT_COLOR_ITEM_INFO_VSEM_bytes[4] __asm__("_ZN7sGUIExt25FONT_COLOR_ITEM_INFO_VSEME") = {0xc8, 0xaa, 0x8c, 0xff};

alignas(4) unsigned char sGUIExt_CRAFT_COLOR_DEFAULT_bytes[4] __asm__("_ZN7sGUIExt19CRAFT_COLOR_DEFAULTE") = {0xb4, 0xb4, 0xb4, 0xff};

alignas(4) unsigned char sGUIExt_CRAFT_COLOR_RED_bytes[4] __asm__("_ZN7sGUIExt15CRAFT_COLOR_REDE") = {0xc8, 0x64, 0x64, 0xff};

alignas(4) unsigned char sGUIExt_CRAFT_COLOR_GREEN_bytes[4] __asm__("_ZN7sGUIExt17CRAFT_COLOR_GREENE") = {0x96, 0xc8, 0x96, 0xff};

alignas(4) unsigned char sGUIExt_CRAFT_COLOR_BLUE_bytes[4] __asm__("_ZN7sGUIExt16CRAFT_COLOR_BLUEE") = {0x8c, 0xb4, 0xdc, 0xff};

alignas(4) unsigned char sGUIExt_CRAFT_COLOR_YELLOW_bytes[4] __asm__("_ZN7sGUIExt18CRAFT_COLOR_YELLOWE") = {0xf0, 0xf0, 0x78, 0xff};

alignas(4) unsigned char sGUIExt_CRAFT_COLOR_PINK_bytes[4] __asm__("_ZN7sGUIExt16CRAFT_COLOR_PINKE") = {0xc8, 0x96, 0xc8, 0xff};

alignas(4) unsigned char sGUIExt_CRAFT_COLOR_BLACK_bytes[4] __asm__("_ZN7sGUIExt17CRAFT_COLOR_BLACKE") = {0x50, 0x50, 0x50, 0xff};

alignas(16) unsigned char sGUIExt_NPC_QUEST_INFO_POS_bytes[16] __asm__("_ZN7sGUIExt18NPC_QUEST_INFO_POSE") = {0x00, 0x00, 0xc2, 0x42, 0x00, 0x00, 0xe4, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

MtObject* sGUIExt::MyDTI::newInstance() const {
    return new (16u) sGUIExt;
}

const MtDTI& sGUIExt::cMousePointer::getDTI() const {
    return sGUIExt::cMousePointer::DTI;
}

sGUIExt::cMousePointer::~cMousePointer() {
}

void sGUIExt::cMousePointer::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPosOld", &mPosOld, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPosDrag", &mPosDrag, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMove", &mMove, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMsg", &mMsg, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMsgDragRev", &mMsgDragRev, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTimeDisable", &mTimeDisable, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTimeDblClick", &mTimeDblClick, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAnmTypeReq", &mAnmTypeReq, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAnmTypeReqPrio", &mAnmTypeReqPrio, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsMouseMode", &mIsMouseMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsActiveMouse", &mIsActiveMouse, 0u, 0u);
}

__attribute__((weak)) void sGUIExt::cMousePointer::move() {
    DDON_STUB("sGUIExt::cMousePointer::move")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cMousePointer::createGUI() {
    if (mpGUI != nullptr) {
        mpGUI->kill();
        mpGUI = nullptr;
    }
    mpGUI = new (16u) uGUIMousePointer();
    if (mpGUI != nullptr) {
        sUnit::getInstance()->addBottom(LINE_17, mpGUI, sUnitExt::GPT_UI_NOSTOP);
    }
    
    if (mpGUIMOC != nullptr) {
        mpGUIMOC->kill();
        mpGUIMOC = nullptr;
    }
    mpGUIMOC = new (16u) uGUIMouseOverCursor();
    if (mpGUIMOC != nullptr) {
        sUnit::getInstance()->addBottom(LINE_17, mpGUIMOC, sUnitExt::GPT_UI_NOSTOP);
    }
}

__attribute__((weak)) s32 sGUIExt::cMousePointer::getAxisZ() {
    DDON_STUB("sGUIExt::cMousePointer::getAxisZ")
    return {};
}

void sGUIExt::cMousePointer::setAnmTypeReq(u32 uAnmType, u32 uPrio) {
    if (uPrio >= mAnmTypeReqPrio) {
        mAnmTypeReqPrio = uPrio;
        mAnmTypeReq = uAnmType;
    }
}

__attribute__((weak)) void sGUIExt::cMousePointer::reqMouseOverCursor(MtRect rect, u32 uType) {
    DDON_STUB("sGUIExt::cMousePointer::reqMouseOverCursor")
    /* stub */
}

inline sGUIExt::cMousePointer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cMousePointer::MyDTI sGUIExt::cMousePointer::DTI("sGUIExt::cMousePointer", &::MtObject::DTI, 128ul, 0u, 0u);

MtObject* sGUIExt::cMousePointer::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sGUIExt::cMousePointer;
}

const MtDTI& sGUIExt::cPrioHandle::getDTI() const {
    return sGUIExt::cPrioHandle::DTI;
}

sGUIExt::cPrioHandle::~cPrioHandle() {
}

void sGUIExt::cPrioHandle::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mPrio", &mPrio, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDistCam", &mDistCam, 0u, 0u);
}

inline sGUIExt::cPrioHandle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cPrioHandle::MyDTI sGUIExt::cPrioHandle::DTI("sGUIExt::cPrioHandle", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sGUIExt::cPrioHandle::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cPrioHandle;
}

const MtDTI& sGUIExt::cRatingEmoteInfo::getDTI() const {
    return sGUIExt::cRatingEmoteInfo::DTI;
}

inline sGUIExt::cRatingEmoteInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cRatingEmoteInfo::MyDTI sGUIExt::cRatingEmoteInfo::DTI("sGUIExt::cRatingEmoteInfo", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sGUIExt::cRatingEmoteInfo::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cRatingEmoteInfo;
}

const MtDTI& sGUIExt::cChat::getDTI() const {
    return sGUIExt::cChat::DTI;
}

sGUIExt::cChat::~cChat() {
}

__attribute__((weak)) void sGUIExt::cChat::bootup() {
    DDON_STUB("sGUIExt::cChat::bootup")
    /* stub */
}

void sGUIExt::cChat::setChatArea(s32 chatArea) {
    mChatArea = chatArea;
    sChat::getInstance()->mChatArea = mChatArea;
}

sGUIExt::cChat::stChannel& sGUIExt::cChat::getCh(u32 uIdx) {
    if (uIdx > 3u) {
        return mCh[0];
    } else {
        return mCh[uIdx];
    }
}

__attribute__((weak)) void sGUIExt::cChat::deleteCh(u32 uIdx) {
    DDON_STUB("sGUIExt::cChat::deleteCh")
    /* stub */
}

void sGUIExt::cChat::setCustomChToCharData() {
    sGame* t0 = sGame::getInstance();
    snprintf(&t0->mCharData.mCharData.mChatCstmCh[0].mName[0], 16ul, "%s", &mCh[2].mName[0]);
    t0->mCharData.mCharData.mChatCstmCh[0].mBit = mCh[2].mFilterBit;
    sGame* t2 = sGame::getInstance();
    snprintf(&t2->mCharData.mCharData.mChatCstmCh[1].mName[0], 16ul, "%s", &mCh[3].mName[0]);
    t2->mCharData.mCharData.mChatCstmCh[1].mBit = mCh[3].mFilterBit;
}

__attribute__((weak)) u32 sGUIExt::cChat::getEnableChNum() {
    DDON_STUB("sGUIExt::cChat::getEnableChNum")
    return {};
}

__attribute__((weak)) u32 sGUIExt::cChat::getChFilterSEId(u32 uType) {
    DDON_STUB("sGUIExt::cChat::getChFilterSEId")
    return {};
}

__attribute__((weak)) MtVector4 sGUIExt::cChat::getLogColorScale(s32 sFilterType) {
    DDON_STUB("sGUIExt::cChat::getLogColorScale")
    __builtin_unreachable();
}

__attribute__((weak)) u32 sGUIExt::cChat::getSEIdFromCFG(s32 sFilterType) {
    DDON_STUB("sGUIExt::cChat::getSEIdFromCFG")
    return {};
}

inline sGUIExt::cChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cChat::MyDTI sGUIExt::cChat::DTI("sGUIExt::cChat", &::MtObject::DTI, 120ul, 0u, 0u);

__attribute__((weak)) MtObject* sGUIExt::cChat::MyDTI::newInstance() const {
    DDON_STUB("sGUIExt::cChat::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sGUIExt::cSEPlayer::getDTI() const {
    return sGUIExt::cSEPlayer::DTI;
}

sGUIExt::cSEPlayer::~cSEPlayer() {
    if (mpRes == nullptr) {
        return;
    }
    mpRes->release();
    mpRes = nullptr;
}

void sGUIExt::cSEPlayer::play(u32 id) {
    // Approximate from the ELF
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpRes, id, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

inline sGUIExt::cSEPlayer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cSEPlayer::MyDTI sGUIExt::cSEPlayer::DTI("sGUIExt::cSEPlayer", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sGUIExt::cSEPlayer::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cSEPlayer;
}

__attribute__((weak)) void sGUIExt::stInfomation::reset() {
    DDON_STUB("sGUIExt::stInfomation::reset")
    /* stub */
}

const MtDTI& sGUIExt::cDivItemIcon::getDTI() const {
    return sGUIExt::cDivItemIcon::DTI;
}

sGUIExt::cDivItemIcon::~cDivItemIcon() {
    DDON_STUB("sGUIExt::cDivItemIcon::~cDivItemIcon")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cDivItemIcon::move() {
    DDON_STUB("sGUIExt::cDivItemIcon::move")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cDivItemIcon::clear() {
    DDON_STUB("sGUIExt::cDivItemIcon::clear")
    /* stub */
}

__attribute__((weak)) rTexture* sGUIExt::cDivItemIcon::getItemIconTex(u32 uIconNo, u32& uIdx) {
    DDON_STUB("sGUIExt::cDivItemIcon::getItemIconTex")
    return nullptr;
}

void sGUIExt::cDivItemIcon::releaseItemIconTex(u32 uIconNo, u32& uIdx) {
    if ((uIdx) <= 127u) {
        if (mItemIcon[uIdx].mEnable) {
            if (mItemIcon[uIdx].mIconNo == uIconNo) {
                if (mItemIcon[uIdx].mRefCount != 0) {
                    mItemIcon[uIdx].mRefCount = static_cast<unsigned char>(mItemIcon[uIdx].mRefCount + 255);
                }
            }
        }
    }
    uIdx = 128;
}

inline sGUIExt::cDivItemIcon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cDivItemIcon::MyDTI sGUIExt::cDivItemIcon::DTI("sGUIExt::cDivItemIcon", &::MtObject::DTI, 4152ul, 0u, 0u);

__attribute__((weak)) MtObject* sGUIExt::cDivItemIcon::MyDTI::newInstance() const {
    DDON_STUB("sGUIExt::cDivItemIcon::MyDTI::newInstance")
    return nullptr;
}

sGUIExt::cDivItemIcon::cItemIcon::~cItemIcon() {
}

__attribute__((weak)) void sGUIExt::cDivItemIcon::cItemIcon::loadArchive(u32 uIconNo) {
    DDON_STUB("sGUIExt::cDivItemIcon::cItemIcon::loadArchive")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cDivItemIcon::cItemIcon::loadTexture() {
    DDON_STUB("sGUIExt::cDivItemIcon::cItemIcon::loadTexture")
    /* stub */
}

const MtDTI& sGUIExt::cMap::getDTI() const {
    return sGUIExt::cMap::DTI;
}

sGUIExt::cMap::~cMap() {
    deleteMapGrid();
    if (mpMSData != nullptr) {
        mpMSData->release();
        mpMSData = nullptr;
    }
    if (mpFloorManager == nullptr) {
        return;
    }
    delete mpFloorManager;
    mpFloorManager = nullptr;
}

void sGUIExt::cMap::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mMapGrid", static_cast<MtObject*>(&mMapGrid), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMarkerSaveArray", static_cast<MtObject*>(&mMarkerSaveArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPosCenter", &mPosCenter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPosFocus", &mPosFocus, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos2Center", &mPos2Center, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos2CenterOfs", &mPos2CenterOfs, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos2LoadCenter", &mPos2LoadCenter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos2CenterMenuOfs", &mPos2CenterMenuOfs, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos2CenterMenuOfsReq", &mPos2CenterMenuOfsReq, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos2CenterLimit", &mPos2CenterLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos2CenterStay", &mPos2CenterStay, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMapLimit", &mMapLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMapWndwSize", &mMapWndwSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMapWndwPos", &mMapWndwPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSizeS", &mSizeS, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSizeL", &mSizeL, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSizeMenu", &mSizeMenu, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReducedScale", &mReducedScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDistLimit", &mDistLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRateDistLimit", &mRateDistLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMapType", &mMapType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReloadDist", &mReloadDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsReloadForce", &mIsReloadForce, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGridType", &mGridType, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetStage", &mTargetStage, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetStageOld", &mTargetStageOld, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mModeMini", &mModeMini, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTypeIconFilter", &mTypeIconFilter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFloorIdOld", &mFloorIdOld, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSdlIdQstFocus", &mSdlIdQstFocus, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSdlIdQstFocusAreaMaster", &mSdlIdQstFocusAreaMaster, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpType", &mSpType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVisibleMask", &mVisibleMask, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlpha", &mAlpha, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsTexReleaseWait", &mIsTexReleaseWait, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsWorldOfsUpd", &mIsWorldOfsUpd, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsWorldOfs", &mIsWorldOfs, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsCtrlMap", &mIsCtrlMap, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsReqSendFreeMarker", &mIsReqSendFreeMarker, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSendReservFreeMarker", &mIsSendReservFreeMarker[0], 32u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsKeepPosFocus", &mIsKeepPosFocus, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsPosFocus", &mIsPosFocus, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpFloorManager", reinterpret_cast<MtObject* *>(&mpFloorManager), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "isFieldMap", reinterpret_cast<MT_MFUNC>(&::sGUIExt::cMap::isFieldMap), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void sGUIExt::cMap::move() {
    DDON_STUB("sGUIExt::cMap::move")
    /* stub */
}

void sGUIExt::cMap::updateQuestMarkerList() {
    // Approximate from the ELF
    if (mMapType == 3) {
        if (!sMarker::getInstance()->isLoadFieldAreaResource(static_cast<s32>(mTargetStage))) {
            sMarker::getInstance()->changeFieldAreaResourceFromStageNo(static_cast<s32>(mTargetStage));
        }
    } else {
        if (mMapType == 0) {
            if (!static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                if ((mMapType - 1u) <= 1u) {
                    u32 t0 = sMarker::getInstance()->getDispFieldAreaIdFromLandId(static_cast<u32>(mMapLandType));
                    if (t0 != 0) {
                        if (t0 != static_cast<unsigned int>(sMarker::getInstance()->getLoadFieldAreaId())) {
                            sMarker::getInstance()->changeFieldAreaResource(static_cast<s32>(t0));
                        }
                    }
                } else {
                    if (mMapType == 3) {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() != nullptr) {
                            if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->isField(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage())) {
                                u32 t0 = sMarker::getInstance()->getDispFieldAreaIdFromLandId(static_cast<u32>(mMapLandType));
                                if (t0 != 0) {
                                    if (t0 != static_cast<unsigned int>(sMarker::getInstance()->getLoadFieldAreaId())) {
                                        sMarker::getInstance()->changeFieldAreaResource(static_cast<s32>(t0));
                                    }
                                }
                            } else {
                                u32 t1 = sMarker::getInstance()->getDispLandFieldAreaId();
                                if (t1 != 0) {
                                    if (t1 != static_cast<unsigned int>(sMarker::getInstance()->getLoadFieldAreaId())) {
                                        sMarker::getInstance()->changeFieldAreaResource(static_cast<s32>(t1));
                                    }
                                }
                            }
                        } else {
                            u32 t1 = sMarker::getInstance()->getDispLandFieldAreaId();
                            if (t1 != 0) {
                                if (t1 != static_cast<unsigned int>(sMarker::getInstance()->getLoadFieldAreaId())) {
                                    sMarker::getInstance()->changeFieldAreaResource(static_cast<s32>(t1));
                                }
                            }
                        }
                    } else {
                        u32 t1 = sMarker::getInstance()->getDispLandFieldAreaId();
                        if (t1 != 0) {
                            if (t1 != static_cast<unsigned int>(sMarker::getInstance()->getLoadFieldAreaId())) {
                                sMarker::getInstance()->changeFieldAreaResource(static_cast<s32>(t1));
                            }
                        }
                    }
                }
            } else {
                u32 t0 = sMarker::getInstance()->getDispFieldAreaIdFromLandId(static_cast<u32>(mMapLandType));
                if (t0 != 0) {
                    if (t0 != static_cast<unsigned int>(sMarker::getInstance()->getLoadFieldAreaId())) {
                        sMarker::getInstance()->changeFieldAreaResource(static_cast<s32>(t0));
                    }
                }
            }
        } else {
            if ((mMapType - 1u) <= 1u) {
                u32 t0 = sMarker::getInstance()->getDispFieldAreaIdFromLandId(static_cast<u32>(mMapLandType));
                if (t0 != 0) {
                    if (t0 != static_cast<unsigned int>(sMarker::getInstance()->getLoadFieldAreaId())) {
                        sMarker::getInstance()->changeFieldAreaResource(static_cast<s32>(t0));
                    }
                }
            } else {
                u32 t1 = sMarker::getInstance()->getDispLandFieldAreaId();
                if (t1 != 0) {
                    if (t1 != static_cast<unsigned int>(sMarker::getInstance()->getLoadFieldAreaId())) {
                        sMarker::getInstance()->changeFieldAreaResource(static_cast<s32>(t1));
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void sGUIExt::cMap::updateMapDispPosition() {
    DDON_STUB("sGUIExt::cMap::updateMapDispPosition")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cMap::updateMapData() {
    DDON_STUB("sGUIExt::cMap::updateMapData")
    /* stub */
}

void sGUIExt::cMap::finalGame() {
    if (mpFloorManager != nullptr) {
        mpFloorManager->release();
    }
    deleteMapGrid();
    if (mpMSData == nullptr) {
        return;
    }
    mpMSData->release();
    mpMSData = nullptr;
}

__attribute__((weak)) MtVector2 sGUIExt::cMap::getMapPos(const MtVector3& vPos, f32 fScale, f32 fRot, bool notCast) {
    DDON_STUB("sGUIExt::cMap::getMapPos")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 sGUIExt::cMap::getRealPos(const MtVector2& vPos, f32 fScale, f32 fRot) {
    DDON_STUB("sGUIExt::cMap::getRealPos")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector2 sGUIExt::cMap::getPos2SetQuestHintDiscoveredOfs(u32 uSdlId, bool bField) {
    DDON_STUB("sGUIExt::cMap::getPos2SetQuestHintDiscoveredOfs")
    __builtin_unreachable();
}

u32 sGUIExt::cMap::getGridIdx(u32 uRows, u32 uCols, s32 sFloor) {
    // Approximate from the ELF
    if (mMapGrid.mLength != 0) {
        u32 i = 0;
        do {
            if (mMapGrid.mpArray[i] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMapGrid.mpArray[i]) + 28)) == uRows) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMapGrid.mpArray[i]) + 32)) == uCols) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMapGrid.mpArray[i]) + 44)) == static_cast<unsigned int>(sFloor)) {
                            return i;
                        }
                    }
                }
            }
            i += 1u;
        } while (i < mMapGrid.mLength);
    }
    return 0xFFFFFFFF;
}

rTexture* sGUIExt::cMap::getGridTexture(u32 uIdx) {
    if (uIdx != 0xFFFFFFFFu) {
        if (uIdx < mMapGrid.mLength) {
            if (uIdx <= 8191u) {
                return static_cast<cMapGrid*>(mMapGrid.mpArray[uIdx])->mpTexture;
            }
        }
    }
    return nullptr;
}

sGUIExt::cMap::cMapGrid* sGUIExt::cMap::getGrid(u32 uIdx) {
    if (uIdx < mMapGrid.mLength) {
        if (uIdx <= 8191u) {
            return static_cast<cMapGrid*>(mMapGrid.mpArray[uIdx]);
        }
    }
    return nullptr;
}

bool sGUIExt::cMap::isFieldMap() {
    if (mMapType == 0) {
        if (!static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
            if ((mMapType - 1u) > 1u) {
                if (mMapType == 3) {
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() != nullptr) {
                        return static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->isField(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage());
                    }
                }
                return false;
            }
        }
    } else {
        if ((mMapType - 1u) > 1u) {
            if (mMapType == 3) {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() != nullptr) {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->isField(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage());
                }
            }
            return false;
        }
    }
    return true;
}

bool sGUIExt::cMap::isFieldMapOnCurrent() {
    if (mMapType != 0) {
        return false;
    } else {
        return static_cast<sAreaExt*>(sArea::getInstance())->isField();
    }
}

s32 sGUIExt::cMap::getStageNoDisplayedMap() {
    // Approximate from the ELF
    sGUI* t0 = sGUI::getInstance();
    if ((static_cast<sGUIExt*>(t0)->mMap.mMapType == 0) && static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
        const rFieldAreaList::cFieldAreaInfo* pFieldAreaInfo = sMarker::getInstance()->getFieldAreaInfo(static_cast<u32>(mMapLandType));
        if (pFieldAreaInfo != nullptr) {
            if (pFieldAreaInfo->mStageNoList.mLength != 0) {
                return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*pFieldAreaInfo->mStageNoList.mpArray) + 8));
            }
        }
        return 0;
    }
    if ((static_cast<sGUIExt*>(t0)->mMap.mMapType - 1u) > 1u) {
        if (static_cast<sGUIExt*>(t0)->mMap.mMapType == 3) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() != nullptr) {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->isField(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage())) {
                    const rFieldAreaList::cFieldAreaInfo* pFieldAreaInfo = sMarker::getInstance()->getFieldAreaInfo(static_cast<u32>(mMapLandType));
                    if (pFieldAreaInfo != nullptr) {
                        if (pFieldAreaInfo->mStageNoList.mLength != 0) {
                            return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*pFieldAreaInfo->mStageNoList.mpArray) + 8));
                        }
                    }
                    return 0;
                }
            }
        }
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage() == 0) {
            if (sArea::getInstance()->mpArea[2] != nullptr) {
                return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageNo();
            } else {
                return 0;
            }
        } else {
            return static_cast<s32>(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage());
        }
    } else {
        const rFieldAreaList::cFieldAreaInfo* pFieldAreaInfo = sMarker::getInstance()->getFieldAreaInfo(static_cast<u32>(mMapLandType));
        if (pFieldAreaInfo != nullptr) {
            if (pFieldAreaInfo->mStageNoList.mLength != 0) {
                return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*pFieldAreaInfo->mStageNoList.mpArray) + 8));
            }
        }
        return 0;
    }
}

void sGUIExt::cMap::reqSendReservFreeMarkerAll() {
    // Approximate from the ELF
    mIsSendReservFreeMarker[2] = true;
    mIsSendReservFreeMarker[0] = true;
    mIsSendReservFreeMarker[1] = true;
}

void sGUIExt::cMap::clearSendReservFreeMarkerIdx() {
    // Approximate from the ELF
    mIsSendReservFreeMarker[2] = false;
    mIsSendReservFreeMarker[0] = false;
    mIsSendReservFreeMarker[1] = false;
}

u32 sGUIExt::cMap::getSendReservFreeMarkerNum() {
    return static_cast<u32>((mIsSendReservFreeMarker[0] + mIsSendReservFreeMarker[1]) + mIsSendReservFreeMarker[2]);
}

__attribute__((weak)) s32 sGUIExt::cMap::getFloorId() {
    DDON_STUB("sGUIExt::cMap::getFloorId")
    return {};
}

__attribute__((weak)) s32 sGUIExt::cMap::getFloorIdFromPos(const MtVector3& vPos, s32& groupNo) {
    DDON_STUB("sGUIExt::cMap::getFloorIdFromPos")
    return {};
}

s32 sGUIExt::cMap::getFloorIdTgtstg(s32 floorId) {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mMapType == 3) {
        u32 target = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage();
        u32 fieldId = sMarker::getInstance()->getFieldAreaIdFromStageList(static_cast<s32>(target));
        u32 stageNo = sMarker::getInstance()->getStageNoFromFieldAreaId(fieldId, 0u);
        if (stageNo == 418) {
            return 1;
        } else {
            if (stageNo == 410) {
                return 0;
            } else {
                return floorId;
            }
        }
    } else {
        return floorId;
    }
}

__attribute__((weak)) s32 sGUIExt::cMap::getQuestMarkerIndexFromSdlId(u32 sdlId) {
    DDON_STUB("sGUIExt::cMap::getQuestMarkerIndexFromSdlId")
    return {};
}

void sGUIExt::cMap::setQuestFocus(u32 uSdlId, bool bKeep) {
    mSdlIdQstFocus = uSdlId;
    mSdlIdQstFocusAreaMaster = uSdlId;
    mIsKeepPosFocus = bKeep;
}

bool sGUIExt::cMap::isReloadGridMapTex(bool erase) {
    bool t0 = mIsReloadGridMapTex;
    if (erase) {
        mIsReloadGridMapTex = false;
    }
    return t0;
}

bool sGUIExt::cMap::isLoadingFloor() {
    return this->mRno0 <= 2;
}

MtVector3 sGUIExt::cMap::getPosPLFreeMarker(u32 idx) {
    return mPosPLFreeMarker[(idx <= 2u) ? idx : 0u];
}

void sGUIExt::cMap::setPosPLFreeMarker(const MtVector3& vPos, u32 idx) {
    mPosPLFreeMarker[(idx <= 2u) ? idx : 0u] = vPos;
}

s32 sGUIExt::cMap::getStageNoPLFreeMarker(u32 idx) {
    return mStageNoPLFreeMarker[(idx <= 2u) ? idx : 0u];
}

void sGUIExt::cMap::setStageNoPLFreeMarker(s32 sStageNo, u32 idx) {
    mStageNoPLFreeMarker[(idx <= 2u) ? idx : 0u] = sStageNo;
}

s32 sGUIExt::cMap::getGroupNoPLFreeMarker(u32 idx) {
    return mGroupNoPLFreeMarker[(idx <= 2u) ? idx : 0u];
}

void sGUIExt::cMap::setGroupNoPLFreeMarker(s32 sGroupNo, u32 idx) {
    mGroupNoPLFreeMarker[(idx <= 2u) ? idx : 0u] = sGroupNo;
}

void sGUIExt::cMap::setIsThereLeader(bool flg, u32 idx) {
    mIsThereLeader[(idx <= 2u) ? idx : 0u] = flg;
}

bool sGUIExt::cMap::isThereLeader(u32 idx) {
    return mIsThereLeader[idx];
}

__attribute__((weak)) bool sGUIExt::cMap::isQuestHintIcon(u32 scheduleId, s32 questStageNo) {
    if (sQuestManagerExt::getInstance()->getQuestType(nQuest::SCHEDULE_ID(scheduleId)) == nQuest::QUEST_TYPE_SET) {
        if (!sQuestManagerExt::getInstance()->isOrderQuest(nQuest::SCHEDULE_ID(scheduleId))) {
            if (!sQuestManagerExt::getInstance()->isClearedQuest(nQuest::SCHEDULE_ID(scheduleId))) {
                if (sQuestManagerExt::getInstance()->buysHint(nQuest::SCHEDULE_ID(scheduleId))) {
                    if (!sQuestManagerExt::getInstance()->isDiscoverdQuest(nQuest::SCHEDULE_ID(scheduleId))) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool sGUIExt::cMap::isEnableQuestHintIcon(u32 scheduleId, s32 questStageNo) {
    DDON_STUB("sGUIExt::cMap::isEnableQuestHintIcon")
    return {};
}

bool sGUIExt::cMap::addMarkerSave(sGUIExt::cMap::cMarkerSave* addMarker) {
    // Approximate from the ELF
    if (addMarker != nullptr) {
        u32 t0 = mMarkerSaveArray.mLength;
        u32 t1 = mMarkerSaveArray.mBufsiz;
        if (t0 < t1) {
            mMarkerSaveArray.mLength = t0 + 1u;
            mMarkerSaveArray.mpArray[t0] = static_cast<MtObject*>(addMarker);
            return true;
        } else {
            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
            memcpy(t2, static_cast<const void*>(mMarkerSaveArray.mpArray), static_cast<size_t>(mMarkerSaveArray.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMarkerSaveArray.mpArray));
            mMarkerSaveArray.mpArray = static_cast<MtObject* *>(t2);
            mMarkerSaveArray.mBufsiz = t1 + 32u;
            u32 t3 = mMarkerSaveArray.mLength;
            mMarkerSaveArray.mLength = t3 + 1u;
            mMarkerSaveArray.mpArray[t3] = static_cast<MtObject*>(addMarker);
            return true;
        }
    } else {
        return false;
    }
}

void sGUIExt::cMap::actionMarkerSaveByIndex(u32 Idx) {
    if (Idx < mMarkerSaveArray.mLength) {
        if (static_cast<cMarkerSave*>(mMarkerSaveArray.mpArray[Idx])->mMode == 0) {
            static_cast<cMarkerSave*>(mMarkerSaveArray.mpArray[Idx])->mMode = 1;
            if (static_cast<cMarkerSave*>(mMarkerSaveArray.mpArray[Idx])->mSE_ID > 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, static_cast<u32>(static_cast<cMarkerSave*>(mMarkerSaveArray.mpArray[Idx])->mSE_ID));
            }
        }
    }
}

const sGUIExt::cMap::cMarkerSave* sGUIExt::cMap::getMarkerSaveFromIdx(u32 Idx) {
    if (Idx < mMarkerSaveArray.mLength) {
        return static_cast<const cMarkerSave*>(mMarkerSaveArray.mpArray[Idx]);
    } else {
        return nullptr;
    }
}

s32 sGUIExt::cMap::getMarkerSaveIndex(u32 uID, s32 type) {
    // Approximate from the ELF
    if (mMarkerSaveArray.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMarkerSaveArray.mpArray[i]) + 48)) == uID) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMarkerSaveArray.mpArray[i]) + 60)) == static_cast<unsigned int>(type)) {
                    return static_cast<s32>(i);
                }
            }
            i += 1u;
        } while (i < mMarkerSaveArray.mLength);
    }
    return -1;
}

__attribute__((weak)) void sGUIExt::cMap::deleteMapGrid() {
    // Approximate from the ELF
    if (mMapGrid.mLength == 0) {
        if (mMapGrid.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMapGrid.mpArray));
        }
        mMapGrid.mpArray = nullptr;
        mMapGrid.mBufsiz = 0;
        mMapGrid.mLength = 0;
        return;
    } else {
        cArcLoaderBase* v0_9 = sArchiveManager::INVALID_TICKET;
        unsigned int i0_3 = 0;
        u32 v2_0;
        for (;;) {
            MtObject* t0 = mMapGrid.mpArray[i0_3];
            if (t0 != nullptr) {
                if (v0_9 != static_cast<cMapGrid*>(t0)->mArcTicketTex) {
                    sArchiveManager::getInstance()->annulmentTicketArchive(static_cast<cMapGrid*>(t0)->mArcTicketTex);
                    if (v0_9 != static_cast<cMapGrid*>(t0)->mArcTicketTex) {
                        sArchiveManager::getInstance()->returnTicket(static_cast<cMapGrid*>(t0)->mArcTicketTex);
                        static_cast<cMapGrid*>(t0)->mArcTicketTex = v0_9;
                    }
                }
                if (static_cast<cMapGrid*>(t0)->mpTexture != nullptr) {
                    static_cast<cMapGrid*>(t0)->mpTexture->release();
                    static_cast<cMapGrid*>(t0)->mpTexture = nullptr;
                }
                if (static_cast<cMapGrid*>(t0)->mpFmd != nullptr) {
                    static_cast<cMapGrid*>(t0)->mpFmd->release();
                    static_cast<cMapGrid*>(t0)->mpFmd = nullptr;
                }
            }
            v2_0 = mMapGrid.mLength;
            if ((i0_3 + 1u) < v2_0) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        if (v2_0 == 0) {
            if (mMapGrid.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMapGrid.mpArray));
            }
            mMapGrid.mpArray = nullptr;
            mMapGrid.mBufsiz = 0;
            mMapGrid.mLength = 0;
            return;
        } else {
            u32 v3_0 = v2_0;
            unsigned int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                if (mMapGrid.mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete mMapGrid.mpArray[i3_3];
                    v4_0 = mMapGrid.mLength;
                }
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
            if (mMapGrid.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMapGrid.mpArray));
            }
            mMapGrid.mpArray = nullptr;
            mMapGrid.mBufsiz = 0;
            mMapGrid.mLength = 0;
            return;
        }
    }
}

__attribute__((weak)) bool sGUIExt::cMap::createFloorNormal() {
    DDON_STUB("sGUIExt::cMap::createFloorNormal")
    return {};
}

__attribute__((weak)) bool sGUIExt::cMap::createFloorParts() {
    DDON_STUB("sGUIExt::cMap::createFloorParts")
    return {};
}

__attribute__((weak)) void sGUIExt::cMap::createGridNormal() {
    DDON_STUB("sGUIExt::cMap::createGridNormal")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cMap::createGridParts() {
    DDON_STUB("sGUIExt::cMap::createGridParts")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cMap::loadTextureNormal() {
    DDON_STUB("sGUIExt::cMap::loadTextureNormal")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cMap::loadTextureParts() {
    DDON_STUB("sGUIExt::cMap::loadTextureParts")
    /* stub */
}

__attribute__((weak)) MtVector3 sGUIExt::cMap::getAdjoinInfoPos(s32 sStageNo) {
    DDON_STUB("sGUIExt::cMap::getAdjoinInfoPos")
    __builtin_unreachable();
}

__attribute__((weak)) bool sGUIExt::cMap::getMapFilePath(MtString& path) {
    DDON_STUB("sGUIExt::cMap::getMapFilePath")
    return {};
}

__attribute__((weak)) void sGUIExt::cMap::updateMSDate() {
    DDON_STUB("sGUIExt::cMap::updateMSDate")
    /* stub */
}

inline sGUIExt::cMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cMap::MyDTI sGUIExt::cMap::DTI("sGUIExt::cMap", &::MtObject::DTI, 976ul, 0u, 0u);

MtObject* sGUIExt::cMap::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cMap;
}

sGUIExt::cMap::cMapGrid::~cMapGrid() {
}

const MtDTI& sGUIExt::cMap::cMarkerSave::getDTI() const {
    return sGUIExt::cMap::cMarkerSave::DTI;
}

void* sGUIExt::cMap::cMarkerSave::operator new(size_t sz, u32 align) {
    return sGUIExt::cMap::cMarkerSave::getAllocator()->memAlloc(sz, align, sGUIExt::cMap::cMarkerSave::DTI.getID());
}

sGUIExt::cMap::cMarkerSave::cMarkerSave() {
    mPos.x = MtVector3::Zero.x;
    mPos.y = MtVector3::Zero.y;
    mPos.z = MtVector3::Zero.z;
    mMode = 0;
    mIcon = 0;
    mHeight = 0.0f;
    mID = 0;
    mEndTime = 0.0f;
    mRange = 0.0f;
    mPos.pad_ = 0.0f;
    mTimeCount = 0.0f;
    mMarkerType = -1;
    mSE_ID = -1;
}

sGUIExt::cMap::cMarkerSave::~cMarkerSave() {
}

inline sGUIExt::cMap::cMarkerSave::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cMap::cMarkerSave::MyDTI sGUIExt::cMap::cMarkerSave::DTI("sGUIExt::cMap::cMarkerSave", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* sGUIExt::cMap::cMarkerSave::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cMap::cMarkerSave;
}

const MtDTI& sGUIExt::cSCM::getDTI() const {
    return sGUIExt::cSCM::DTI;
}

__attribute__((noinline)) sGUIExt::cSCM::~cSCM() {
    // Approximate from the ELF
    if (listSCMSaveToServer.mLength != 0) {
        u32 v0_0 = listSCMSaveToServer.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (listSCMSaveToServer.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete listSCMSaveToServer.mpArray[i0_3];
                v1_0 = listSCMSaveToServer.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (listSCMSaveToServer.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(listSCMSaveToServer.mpArray));
    }
    listSCMSaveToServer.mpArray = nullptr;
    listSCMSaveToServer.mBufsiz = 0;
    listSCMSaveToServer.mLength = 0;
    if (listSCCSaveToServer.mLength != 0) {
        u32 v3_0 = listSCCSaveToServer.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (listSCCSaveToServer.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete listSCCSaveToServer.mpArray[i3_3];
                v4_0 = listSCCSaveToServer.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (listSCCSaveToServer.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(listSCCSaveToServer.mpArray));
    }
    listSCCSaveToServer.mpArray = nullptr;
    listSCCSaveToServer.mBufsiz = 0;
    listSCCSaveToServer.mLength = 0;
}

__attribute__((weak)) void sGUIExt::cSCM::move() {
    DDON_STUB("sGUIExt::cSCM::move")
    /* stub */
}

void sGUIExt::cSCM::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mRno0", &this->mRno0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRno1", &this->mRno1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRno2", &this->mRno2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRno3", &this->mRno3, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMode", &mMode, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSCMCurrentPage", &mSCMCurrentPage, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSCMOldPage", &mSCMOldPage, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSCCCurrentPage", &mSCCCurrentPage, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSCCOldPage", &mSCCOldPage, 1u, 0u);
}

__attribute__((weak)) void sGUIExt::cSCM::setDefault(cCharacterData::SCM::stScmPltArrayList& dataScm, cCharacterData::SCM::stSccPltArrayList& dataScc) {
    DDON_STUB("sGUIExt::cSCM::setDefault")
    /* stub */
}

nKeyCustom::KB_CUSTOM sGUIExt::cSCM::getSCMPadBtnType(u32 uId) {
    static const nKeyCustom::KB_CUSTOM tblBtn[4] = {
        static_cast<const nKeyCustom::KB_CUSTOM>(110),
        static_cast<const nKeyCustom::KB_CUSTOM>(111),
        static_cast<const nKeyCustom::KB_CUSTOM>(112),
        static_cast<const nKeyCustom::KB_CUSTOM>(113),
    };
    if (uId <= 3u) {
        return tblBtn[uId];
    } else {
        return nKeyCustom::KEY_CUSTOM_NOTHING;
    }
}

nKeyCustom::KB_CUSTOM sGUIExt::cSCM::getSCCPadBtnType(u32 uId) {
    static const nKeyCustom::KB_CUSTOM tblBtn[8] = {
        static_cast<const nKeyCustom::KB_CUSTOM>(120),
        static_cast<const nKeyCustom::KB_CUSTOM>(122),
        static_cast<const nKeyCustom::KB_CUSTOM>(123),
        static_cast<const nKeyCustom::KB_CUSTOM>(121),
        static_cast<const nKeyCustom::KB_CUSTOM>(116),
        static_cast<const nKeyCustom::KB_CUSTOM>(118),
        static_cast<const nKeyCustom::KB_CUSTOM>(119),
        static_cast<const nKeyCustom::KB_CUSTOM>(117),
    };
    if (uId <= 7u) {
        return tblBtn[uId];
    } else {
        return nKeyCustom::KEY_CUSTOM_NOTHING;
    }
}

__attribute__((weak)) bool sGUIExt::cSCM::isSCMDataEnable(u8 uType, u32 uMsgId, u32 uU32Data, f32 fF32Data) {
    DDON_STUB("sGUIExt::cSCM::isSCMDataEnable")
    return {};
}

__attribute__((weak)) bool sGUIExt::cSCM::isSCCDataEnable(u8 uType, u8 uCtgr, u32 uId) {
    DDON_STUB("sGUIExt::cSCM::isSCCDataEnable")
    return {};
}

void sGUIExt::cSCM::reqSaveToServerForce() {
    saveSCMEditData();
    saveSCCEditData();
    mIsReqSaveSCMToServer = true;
    mIsReqSaveSCCToServer = true;
    mSecSaveSCMToServer = 20.0f;
    mSecSaveSCCToServer = 20.0f;
}

__attribute__((weak)) void sGUIExt::cSCM::execSaveToServer() {
    DDON_STUB("sGUIExt::cSCM::execSaveToServer")
    /* stub */
}

nKeyCustom::KB_CUSTOM sGUIExt::cSCM::getSCCKB(u32 uIdx) {
    static const nKeyCustom::KB_CUSTOM tblTrgChkKb[8] = {
        static_cast<const nKeyCustom::KB_CUSTOM>(72),
        static_cast<const nKeyCustom::KB_CUSTOM>(74),
        static_cast<const nKeyCustom::KB_CUSTOM>(75),
        static_cast<const nKeyCustom::KB_CUSTOM>(73),
        static_cast<const nKeyCustom::KB_CUSTOM>(68),
        static_cast<const nKeyCustom::KB_CUSTOM>(70),
        static_cast<const nKeyCustom::KB_CUSTOM>(71),
        static_cast<const nKeyCustom::KB_CUSTOM>(69),
    };
    if (uIdx <= 7u) {
        return tblTrgChkKb[uIdx];
    } else {
        return nKeyCustom::KEY_CUSTOM_NOTHING;
    }
}

__attribute__((weak)) void sGUIExt::cSCM::execSCMPlt(u32 uPageIdx, u32 uBtnIdx, u32 uMode, bool bKB) {
    DDON_STUB("sGUIExt::cSCM::execSCMPlt")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cSCM::execSCCPlt(u32 uPageIdx, u32 uBtnIdx, u32 uMode, bool bKB) {
    DDON_STUB("sGUIExt::cSCM::execSCCPlt")
    /* stub */
}

void sGUIExt::cSCM::execSCMPltWithTrgBtn() {
    if (mSCMCurrentPage <= 2u) {
        if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_SC_MULTI_UP, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
            execSCMPlt(mSCMCurrentPage, 0u, mModeEdit, false);
        }
        if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_SC_MULTI_DOWN, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
            execSCMPlt(mSCMCurrentPage, 1u, mModeEdit, false);
        }
        if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_SC_MULTI_LEFT, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
            execSCMPlt(mSCMCurrentPage, 2u, mModeEdit, false);
        }
        if (sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_SC_MULTI_RIGHT, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u) != 0) {
            execSCMPlt(mSCMCurrentPage, 3u, mModeEdit, false);
        }
    }
}

__attribute__((weak)) void sGUIExt::cSCM::execSCMPltWithKB() {
    DDON_STUB("sGUIExt::cSCM::execSCMPltWithKB")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cSCM::execSCCPltWithKB() {
    DDON_STUB("sGUIExt::cSCM::execSCCPltWithKB")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cSCM::setSCMEditDataDefault() {
    DDON_STUB("sGUIExt::cSCM::setSCMEditDataDefault")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cSCM::saveSCMEditData() {
    DDON_STUB("sGUIExt::cSCM::saveSCMEditData")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cSCM::setSCMEditDataCurrent(u32 uPage, u32 uKey, bool bKB) {
    DDON_STUB("sGUIExt::cSCM::setSCMEditDataCurrent")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cSCM::setSCCEditDataDefault() {
    DDON_STUB("sGUIExt::cSCM::setSCCEditDataDefault")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cSCM::saveSCCEditData() {
    DDON_STUB("sGUIExt::cSCM::saveSCCEditData")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cSCM::setSCCEditDataCurrent(u32 uPage, u32 uKey, bool bKB) {
    DDON_STUB("sGUIExt::cSCM::setSCCEditDataCurrent")
    /* stub */
}

inline sGUIExt::cSCM::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cSCM::MyDTI sGUIExt::cSCM::DTI("sGUIExt::cSCM", &::MtObject::DTI, 688ul, 0u, 0u);

MtObject* sGUIExt::cSCM::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cSCM;
}

const MtDTI& sGUIExt::cChatMacro::getDTI() const {
    return sGUIExt::cChatMacro::DTI;
}

__attribute__((noinline)) sGUIExt::cChatMacro::~cChatMacro() {
    mTblData.deleteAll(true);
}

__attribute__((weak)) bool sGUIExt::cChatMacro::exec(MT_CTSTR pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::exec")
    return {};
}

__attribute__((weak)) u32 sGUIExt::cChatMacro::analyzeCmdPart(MT_CHAR* pMsgSrc, MT_CHAR* pMsgArg, u32 uMode) {
    DDON_STUB("sGUIExt::cChatMacro::analyzeCmdPart")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdEMOT(MT_CHAR* pMsgSrc, u32 uIdx) {
    DDON_STUB("sGUIExt::cChatMacro::cmdEMOT")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdNONE(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdNONE")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdHELP(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdHELP")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdLOGOUT(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdLOGOUT")
    return {};
}

bool sGUIExt::cChatMacro::cmdINVITE(MT_CHAR* pMsgSrc) {
    return false;
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdCHAT_AD_SAY(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdCHAT_AD_SAY")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdCHAT_AD_SHOUT(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdCHAT_AD_SHOUT")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdCHAT_AD_PARTY(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdCHAT_AD_PARTY")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdCHAT_AD_TELL(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdCHAT_AD_TELL")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdCHAT_AD_CLAN(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdCHAT_AD_CLAN")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdCHAT_AD_GROUP(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdCHAT_AD_GROUP")
    return {};
}

bool sGUIExt::cChatMacro::cmdEMOT_0000(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 0u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0001(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 1u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0002(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 2u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0003(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 3u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0004(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 4u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0005(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 5u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0006(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 6u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0007(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 7u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0008(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 8u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0009(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 9u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0010(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 10u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0011(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 11u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0012(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 12u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0013(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 13u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0014(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 14u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0015(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 15u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0016(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 16u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0017(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 17u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0018(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 18u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0019(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 19u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0020(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 20u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0021(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 21u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0022(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 22u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0023(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 23u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0024(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 24u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0025(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 25u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0026(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 26u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0027(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 27u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0028(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 28u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0029(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 29u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0030(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 30u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0031(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 31u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0032(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 32u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0033(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 33u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0034(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 34u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0035(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 35u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0036(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 36u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0037(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 37u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0038(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 38u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0039(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 39u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0040(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 40u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0041(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 41u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0042(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 42u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0043(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 43u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0044(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 44u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0045(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 45u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0046(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 46u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0047(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 47u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0048(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 48u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0049(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 49u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0050(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 50u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0051(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 51u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0052(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 52u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0053(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 53u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0054(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 54u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0055(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 55u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0056(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 56u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0057(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 57u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0058(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 58u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0059(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 59u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0060(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 60u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0061(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 61u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0062(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 62u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0063(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 63u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0064(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 64u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0065(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 65u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0066(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 66u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0067(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 67u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0068(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 68u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0069(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 69u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0070(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 70u);
    return false;
}

bool sGUIExt::cChatMacro::cmdEMOT_0071(MT_CHAR* pMsgSrc) {
    cmdEMOT(pMsgSrc, 71u);
    return false;
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdEMOT_0072(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdEMOT_0072")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdEMOT_0073(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdEMOT_0073")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdEMOT_0074(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdEMOT_0074")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdEMOT_0075(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdEMOT_0075")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdEMOT_0076(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdEMOT_0076")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdEMOT_0077(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdEMOT_0077")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdEMOT_0078(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdEMOT_0078")
    return {};
}

__attribute__((weak)) bool sGUIExt::cChatMacro::cmdEMOT_0079(MT_CHAR* pMsgSrc) {
    DDON_STUB("sGUIExt::cChatMacro::cmdEMOT_0079")
    return {};
}

inline sGUIExt::cChatMacro::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cChatMacro::MyDTI sGUIExt::cChatMacro::DTI("sGUIExt::cChatMacro", &::MtObject::DTI, 1920ul, 0u, 0u);

MtObject* sGUIExt::cChatMacro::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cChatMacro;
}

const MtDTI& sGUIExt::cJpegDecode::getDTI() const {
    return sGUIExt::cJpegDecode::DTI;
}

sGUIExt::cJpegDecode::~cJpegDecode() {
    DDON_STUB("sGUIExt::cJpegDecode::~cJpegDecode")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cJpegDecode::move() {
    DDON_STUB("sGUIExt::cJpegDecode::move")
    /* stub */
}

__attribute__((weak)) s32 sGUIExt::cJpegDecode::requestDecode(void* pJpegBuff, u32 buffSize, rTextureJpeg* & jpegTexture, JOBHANDLE& jobHandle) {
    DDON_STUB("sGUIExt::cJpegDecode::requestDecode")
    return {};
}

inline sGUIExt::cJpegDecode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cJpegDecode::MyDTI sGUIExt::cJpegDecode::DTI("sGUIExt::cJpegDecode", &::MtObject::DTI, 272ul, 0u, 0u);

__attribute__((weak)) MtObject* sGUIExt::cJpegDecode::MyDTI::newInstance() const {
    DDON_STUB("sGUIExt::cJpegDecode::MyDTI::newInstance")
    return nullptr;
}

__attribute__((weak)) void sGUIExt::cLifeGaugeWork::update(s32 index) {
    DDON_STUB("sGUIExt::cLifeGaugeWork::update")
    /* stub */
}

const MtDTI& sGUIExt::cWardInfo::getDTI() const {
    return sGUIExt::cWardInfo::DTI;
}

inline sGUIExt::cWardInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cWardInfo::MyDTI sGUIExt::cWardInfo::DTI("sGUIExt::cWardInfo", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* sGUIExt::cWardInfo::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cWardInfo;
}

__attribute__((noinline)) sGUIExt::cSameWardInfo::~cSameWardInfo() {
    // Approximate from the ELF
    if (mSrcWardInfo.mLength != 0) {
        u32 v0_0 = mSrcWardInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSrcWardInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSrcWardInfo.mpArray[i0_3];
                v1_0 = mSrcWardInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSrcWardInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSrcWardInfo.mpArray));
    }
    mSrcWardInfo.mpArray = nullptr;
    mSrcWardInfo.mBufsiz = 0;
    mSrcWardInfo.mLength = 0;
    if (mDstWardInfo.mLength != 0) {
        u32 v3_0 = mDstWardInfo.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mDstWardInfo.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mDstWardInfo.mpArray[i3_3];
                v4_0 = mDstWardInfo.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDstWardInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDstWardInfo.mpArray));
    }
    mDstWardInfo.mpArray = nullptr;
    mDstWardInfo.mBufsiz = 0;
    mDstWardInfo.mLength = 0;
}

const MtDTI& sGUIExt::cSameWardInfo::getDTI() const {
    return sGUIExt::cSameWardInfo::DTI;
}

__attribute__((weak)) void sGUIExt::cSameWardInfo::setWardMap(MT_CTSTR srcStr, MT_CTSTR dstStr) {
    DDON_STUB("sGUIExt::cSameWardInfo::setWardMap")
    /* stub */
}

inline sGUIExt::cSameWardInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cSameWardInfo::MyDTI sGUIExt::cSameWardInfo::DTI("sGUIExt::cSameWardInfo", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* sGUIExt::cSameWardInfo::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) sGUIExt::cSameWardInfo;
}

const MtDTI& sGUIExt::cReplaceWardMap::getDTI() const {
    return sGUIExt::cReplaceWardMap::DTI;
}

inline sGUIExt::cReplaceWardMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cReplaceWardMap::MyDTI sGUIExt::cReplaceWardMap::DTI("sGUIExt::cReplaceWardMap", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* sGUIExt::cReplaceWardMap::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cReplaceWardMap;
}

const MtDTI& sGUIExt::cDlTicket::getDTI() const {
    return sGUIExt::cDlTicket::DTI;
}

inline sGUIExt::cDlTicket::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cDlTicket::MyDTI sGUIExt::cDlTicket::DTI("sGUIExt::cDlTicket", &::MtObject::DTI, 16ul, 0u, 0u);

__attribute__((weak)) MtObject* sGUIExt::cDlTicket::MyDTI::newInstance() const {
    DDON_STUB("sGUIExt::cDlTicket::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sGUIExt::cItemTmp::getDTI() const {
    return sGUIExt::cItemTmp::DTI;
}

inline sGUIExt::cItemTmp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cItemTmp::MyDTI sGUIExt::cItemTmp::DTI("sGUIExt::cItemTmp", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sGUIExt::cItemTmp::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cItemTmp;
}

s32 sGUIExt::cDialog::getDialogPos() {
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
            s32 pos = mpGUISystemMsg->getChoicePos(-1);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
            }
            return pos;
        }
    }
    return -1;
}

template MtTypedArray<cItemParam>::~MtTypedArray();

template MtTypedArray<MtTypedArray<sGUIExt::cWardInfo> >::~MtTypedArray();

template MtTypedArray<cTbl2ChatMacro>::~MtTypedArray();

template MtTypedArray<cTexturePNG>::~MtTypedArray();

template MtTypedArray<sGUIExt::cDivItemIcon::cItemIcon>::~MtTypedArray();

template MtTypedArray<sGUIExt::cDlTicket>::~MtTypedArray();

template MtTypedArray<sGUIExt::cMap::cMapGrid>::~MtTypedArray();

template MtTypedArray<sGUIExt::cMap::cMarkerSave>::~MtTypedArray();

template MtTypedArray<sGUIExt::cRatingEmoteInfo>::~MtTypedArray();

template MtTypedArray<sGUIExt::cReplaceWardMap>::~MtTypedArray();

template MtTypedArray<sGUIExt::cSameWardInfo>::~MtTypedArray();

template MtTypedArray<sGUIExt::cWardInfo>::~MtTypedArray();

