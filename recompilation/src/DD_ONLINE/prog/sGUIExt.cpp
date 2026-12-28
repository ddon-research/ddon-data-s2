// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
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
#include "cPRTManager.h"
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIHudJob10.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nInputText.h"
#include "../../generated/shared/nKeyCustom.h"
#include "nMarker.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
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
#include "rNamedParam.h"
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
#include "uGUIPick01.h"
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

extern const MtColor elf_DummyClanEmblemColorTable_259ba60[2] __asm__("_ZL25DummyClanEmblemColorTable") __attribute__((visibility("hidden")));
using u32 = unsigned int;
extern const u32 elf_tblEmotId_1bf3e00[72] __asm__("_ZZN7sGUIExt12getEmotionIdEjE9tblEmotId") __attribute__((visibility("hidden")));
extern "C" int snj_browser_system_is_load_finish();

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

void* sGUIExt::operator new(size_t sz, u32 align) {
    return sGUIExt::getAllocator()->memAlloc(sz, align, sGUIExt::DTI.getID());
}

MtObject* sGUIExt::cPrioHandle::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cPrioHandle;
}

MtObject* sGUIExt::cItemTmp::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cItemTmp;
}

MtObject* sGUIExt::cMousePointer::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cMousePointer;
}

MtObject* sGUIExt::cSCM::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cSCM;
}

MtObject* sGUIExt::cChat::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cChat;
}

MtObject* sGUIExt::cMap::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cMap;
}

MtObject* sGUIExt::cMap::cMarkerSave::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cMap::cMarkerSave;
}

void* sGUIExt::cMap::cMarkerSave::operator new(size_t sz, u32 align) {
    return sGUIExt::cMap::cMarkerSave::getAllocator()->memAlloc(sz, align, sGUIExt::cMap::cMarkerSave::DTI.getID());
}

MtObject* sGUIExt::cDivItemIcon::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cDivItemIcon;
}

MtObject* sGUIExt::cChatMacro::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cChatMacro;
}

MtObject* sGUIExt::cJpegDecode::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cJpegDecode;
}

MtObject* sGUIExt::cReplaceWardMap::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cReplaceWardMap;
}

MtObject* sGUIExt::cSameWardInfo::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cSameWardInfo;
}

MtObject* sGUIExt::cWardInfo::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cWardInfo;
}

MtObject* sGUIExt::cDlTicket::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cDlTicket(99999);
}

MtObject* sGUIExt::cRatingEmoteInfo::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cRatingEmoteInfo;
}

__attribute__((noinline)) sGUIExt::~sGUIExt() {
    DDON_STUB("sGUIExt::~sGUIExt")
    /* stub */
}

void sGUIExt::clearJobOrbTreeInfo() {
    for (u32 i = 0; i < 10; i++) {
        memset(&mJobOrbTreeInfoList[i].m_ucJobID, 0, 8);
    }
}

void sGUIExt::createProperty(MtPropertyList& s) {
    this->sGUI::createProperty(s);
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

void sGUIExt::begin() {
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

void sGUIExt::updatePtr() {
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

void sGUIExt::cDivItemIcon::move() {
    if (sItemManager::getInstance() == nullptr || sArchiveManager::getInstance() == nullptr) {
        return;
    }
    
    switch (mRno) {
        case RNO_INIT:
        default: {
            for (u32 i = 0; i < 128; i++) {
                mItemIcon[i].reset(false);
            }
            mRno = RNO_MOVE;
            break;
        }
        case RNO_LOAD_ITEMBAG: {
            sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
            if (pItemBag == nullptr) {
                break;
            }
            for (u32 i = 0; i < pItemBag->getItemBagNum(); i++) {
                cItemParam* pItemParam = pItemBag->getItemParam(i);
                if (pItemParam == nullptr) {
                    continue;
                }
                rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pItemParam->getItemNo());
                if (pParam == nullptr) {
                    continue;
                }
                u16 uIconNo = pParam->getIconNo();
                bool isLoadAlready = false;
                for (u32 j = 0; j < 128; j++) {
                    cItemIcon& icon = mItemIcon[j];
                    if (icon.mEnable && icon.mRefCount != 0 && icon.mIconNo == uIconNo) {
                        isLoadAlready = true;
                        break;
                    }
                }
                if (!isLoadAlready) {
                    for (u32 j = 0; j < 128; j++) {
                        cItemIcon& icon = mItemIcon[j];
                        if (!icon.mEnable) {
                            icon.loadArchive(uIconNo);
                            mLoadingItemIcon.add(&icon);
                            break;
                        }
                    }
                }
            }
            mRno = RNO_MOVE;
            break;
        }
        case RNO_MOVE: {
            if (mLoadingItemIcon.length() > 0) {
                for (s32 i = mLoadingItemIcon.length() - 1; i >= 0; i--) {
                    mLoadingItemIcon[i]->loadTexture();
                    if (!mLoadingItemIcon[i]->mIsLoading) {
                        mLoadingItemIcon.erase(i);
                    }
                }
            }
            break;
        }
    }
}

__attribute__((weak)) void sGUIExt::cMousePointer::move() {
    DDON_STUB("sGUIExt::cMousePointer::move")
    /* stub */
}

void sGUIExt::moveAnnounce() {
    if (isBlackOut()) {
        return;
    }
    if (mpGUIAnnounce != nullptr) {
        return;
    }
    if (mpAnnounceListHead == nullptr) {
        return;
    }
    mpGUIAnnounce = new (16u) uGUIAnnounce();
    if (mpGUIAnnounce != nullptr) {
        mpGUIAnnounce->setType(0u);
        mpGUIAnnounce->start(mpAnnounceListHead->mMsg, mpAnnounceListHead->mColorType, mpAnnounceListHead->mIsAnalyze, 90);
        mpGUIAnnounce->setMsgAnalyzerAutoClear(false);
        for (u32 i = 0; i < 2; ++i) {
            if (mpAnnounceListHead->mAnalyzerMsg[i].length() != 0) {
                mpGUIAnnounce->setMsgAnalyzerWork(i, mpAnnounceListHead->mAnalyzerMsg[i].ptr());
            } else {
                mpGUIAnnounce->setMsgAnalyzerWork(i, static_cast<s32>(mpAnnounceListHead->mAnalyzerNum[i]));
            }
        }
        sUnit::getInstance()->addBottom(LINE_17, mpGUIAnnounce, sUnitExt::GPT_UI_MAIN);
    }
    cAnnounceQueue* pNext = mpAnnounceListHead->mpNext;
    mpAnnounceListHead->clear();
    mpAnnounceListHead = pNext;
}

void sGUIExt::moveInfomation() {
    if (isBlackOut()) {
        return;
    }
    if (sFlag::getInstance()->mSystemFixFlag.toArrayPtr()[0] & 0x60) {
        return;
    }
    if (mpGUIInfo && mpGUIInfo->isEnableAnnounce()) {
        if (mpInfomationListHead) {
            mpGUIInfo->beginAnnounce(mpInfomationListHead->mFlag,
                mpInfomationListHead->mMsg,
                mpInfomationListHead->mAnalyzerMsg[0].ptr(),
                mpInfomationListHead->mAnalyzerMsg[1].ptr(),
                mpInfomationListHead->mIsAnalyze);
            mpInfomationListHead->mIsUse = false;
            mpInfomationListHead = mpInfomationListHead->mpNext;
        }
    }
}

void sGUIExt::moveQueueAnnounce() {
    if (!mIsQueueAnnouceMove) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu()) {
        return;
    }
    if (isBlackOut()) {
        return;
    }
    if (sFlag::getInstance()->mSystemFixFlag.toArrayPtr()[0] & 0x60) {
        return;
    }
    if (sTalkManager::getInstance()->isTalkNow()) {
        return;
    }
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer && pPlayer->isDead()) {
        return;
    }
    if (mpGUIQueueAnnounce) {
        if (mpGUIQueueAnnounce->getResult() == uGUIBase::RESULT_EXIT) {
            mpGUIQueueAnnounce->kill();
            mpGUIQueueAnnounce = nullptr;
        }
        return;
    }
    for (u32 i = 0; i < QUEUEANNOUNCE_MAX; i++) {
        stQueueAnnounce& quest_announce_queue = mQueueAnnounce[i];
        if (!quest_announce_queue.mEnable) {
            continue;
        }
        quest_announce_queue.mEnable = false;
        if (quest_announce_queue.mState < uGUIQueueAnnounce::STATE_NUM) {
            uGUIQueueAnnounce* pQueueAnnounce = nullptr;
            switch (quest_announce_queue.mState) {
            case uGUIQueueAnnounce::STATE_CAUTION:
            case uGUIQueueAnnounce::STATE_CLEAR_CAUTION:
            case uGUIQueueAnnounce::STATE_WARNING:
            case uGUIQueueAnnounce::STATE_CLEAR_WARNING:
                pQueueAnnounce = new (16u) uGUIQueueAnnounceCaution;
                break;
            case uGUIQueueAnnounce::STATE_PAWN_RESCUE_START:
            case uGUIQueueAnnounce::STATE_PAWN_RESURRECTION:
            case uGUIQueueAnnounce::STATE_PAWN_RESCUE_CLEAR:
            case uGUIQueueAnnounce::STATE_PAWN_RESCUE_FAILED:
            case uGUIQueueAnnounce::STATE_PAWN_LOST:
            case uGUIQueueAnnounce::STATE_STAGE_START:
            case uGUIQueueAnnounce::STATE_STAGE_CLEAR:
            case uGUIQueueAnnounce::STATE_NEXT_STAGE:
                pQueueAnnounce = new (16u) uGUIQueueAnnouncePawn;
                break;
            case uGUIQueueAnnounce::STATE_JOB_LVUP:
            case uGUIQueueAnnounce::STATE_CRAFT_LVUP:
                pQueueAnnounce = new (16u) uGUIQueueAnnounceLvUp;
                break;
            default:
                if (quest_announce_queue.mType < uGUIQueueAnnounce::TYPE_NUM) {
                    pQueueAnnounce = new (16u) uGUIQueueAnnounceQuest;
                    static_cast<uGUIQueueAnnounceQuest*>(pQueueAnnounce)->setQueueAnnoucneData(&quest_announce_queue);
                }
                break;
            }
            if (pQueueAnnounce) {
                pQueueAnnounce->setType(quest_announce_queue.mType);
                pQueueAnnounce->setState(quest_announce_queue.mState);
                pQueueAnnounce->setName(quest_announce_queue.mName);
                pQueueAnnounce->setInfo(quest_announce_queue.mInfo);
                pQueueAnnounce->setNumber(quest_announce_queue.mNumber);
                sUnit::getInstance()->addBottom(LINE_17, pQueueAnnounce, sUnitExt::GPT_UI_MAIN);
                mpGUIQueueAnnounce = pQueueAnnounce;
            }
            switch (quest_announce_queue.mState) {
            case uGUIQueueAnnounce::STATE_CLEAR:
                sAIPawnTalkMgr::getInstance()->setPawnTalkSituationQuest(true);
                break;
            case uGUIQueueAnnounce::STATE_FAILED:
                sAIPawnTalkMgr::getInstance()->setPawnTalkSituationQuest(false);
                break;
            }
        }
        for (u32 j = i + 1; j < QUEUEANNOUNCE_MAX; j++) {
            mQueueAnnounce[j - 1] = mQueueAnnounce[j];
        }
        mQueueAnnounce[QUEUEANNOUNCE_MAX - 1].clear();
        break;
    }
    if (!mpGUIQueueAnnounce) {
        u32 i = 0;
        u32 state = uGUIQueueAnnounce::STATE_NUM;
        uGUIQueueAnnounce* pQueueAnnounce = nullptr;
        for (; i < QUEUEANNOUNCE_MAX; i++) {
            stQueueAnnounce& quest_announce_queue = mQueueAnnounceMulti[i];
            if (!quest_announce_queue.mEnable) {
                continue;
            }
            quest_announce_queue.mEnable = false;
            if (quest_announce_queue.mState < uGUIQueueAnnounce::STATE_NUM) {
                state = quest_announce_queue.mState;
                switch (state) {
                case uGUIQueueAnnounce::STATE_ALL_CLEAR:
                    pQueueAnnounce = new (16u) uGUIQueueAnnounceQuestAllClear;
                    static_cast<uGUIQueueAnnounceQuestAllClear*>(pQueueAnnounce)->setQueueAnnoucneData(&quest_announce_queue);
                    break;
                }
                break;
            }
        }
        if (pQueueAnnounce) {
            for (; i < QUEUEANNOUNCE_MAX; i++) {
                stQueueAnnounce& quest_announce_queue = mQueueAnnounceMulti[i];
                if (!quest_announce_queue.mEnable) {
                    continue;
                }
                quest_announce_queue.mEnable = false;
                if (quest_announce_queue.mState == state) {
                    switch (state) {
                    case uGUIQueueAnnounce::STATE_ALL_CLEAR:
                        static_cast<uGUIQueueAnnounceQuestAllClear*>(pQueueAnnounce)->setQueueAnnoucneData(&quest_announce_queue);
                        break;
                    }
                }
            }
            mpGUIQueueAnnounce = pQueueAnnounce;
            sUnit::getInstance()->addBottom(LINE_17, pQueueAnnounce, sUnitExt::GPT_UI_MAIN);
        }
    }
}

void sGUIExt::moveGainInfoQueue() {
    for (u32 i = 0; i < 8; i++) {
        if (mpGUIGainInfo[i] == nullptr) {
            continue;
        }
        if (!mpGUIGainInfo[i]->isEndLoadResource()) {
            continue;
        }
        if (!mpGUIGainInfo[i]->isSleep()) {
            if (mpGUIGainInfo[i]->isEndAnimation()) {
                mpGUIGainInfo[i]->setSleep(true);
            }
            continue;
        }
        if (isBlackOut()) {
            continue;
        }
        for (u32 j = 0; j < GAININFOQUEUE_MAX; j++) {
            if (!mGainInfoQueue[i][j].mEnable) {
                continue;
            }
            mGainInfoQueue[i][j].mEnable = false;
            mpGUIGainInfo[i]->setType(mGainInfoQueue[i][j].mType);
            mpGUIGainInfo[i]->setData0(mGainInfoQueue[i][j].mData0);
            mpGUIGainInfo[i]->setData1(mGainInfoQueue[i][j].mData1);
            mpGUIGainInfo[i]->setSleep(false);
            for (u32 k = j; k < GAININFOQUEUE_MAX - 1; k++) {
                mGainInfoQueue[i][k] = mGainInfoQueue[i][k + 1];
            }
            memset(&mGainInfoQueue[i][GAININFOQUEUE_MAX - 1], 0, sizeof(stGainInfoQueue));
            break;
        }
    }
}

__attribute__((weak)) void sGUIExt::cSCM::move() {
    DDON_STUB("sGUIExt::cSCM::move")
    /* stub */
}

void sGUIExt::cMap::move() {
    nDDOUtility::updateUnitPtr<uGUIMap>(&mpGUIMap);
    updateAllMarkerSave();
    if (sArea::getInstance() == nullptr || sGame::getInstance() == nullptr || sQuestManagerExt::getInstance() == nullptr) {
        return;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setMapModeMini(MODEMINI_S);
        return;
    }
    if (getGUIMap() != nullptr) {
        mMapLandType = getGUIMap()->getLandType();
    }
    if (mIsReloadFloor || mMapTypeOld != mMapType || (mMapTypeOld == MAPTYPE_TGTSTG && mTargetStageOld != mTargetStage) || mMapLandTypeOld != mMapLandType) {
        mIsReloadFloor = false;
        mRno0 = RNO0_REQLOADFLOOR;
    }
    mTargetStageOld = mTargetStage;
    updateQuestMarkerList();
    updateFreeMarker();
    updateMapDispPosition();
    updateMapData();
    updateMSDate();
    mIsCtrlMap = false;
    uGUIMap* pGUIMap = static_cast<sGUIExt*>(sGUI::getInstance())->getFocusMap();
    if (pGUIMap != nullptr) {
        switch (pGUIMap->getCtrlType()) {
        case uGUIMap::CTRLTYPE_MENU:
        case uGUIMap::CTRLTYPE_QUESTLOG:
        case uGUIMap::CTRLTYPE_AREAMASTER_LARGE:
            mIsCtrlMap = true;
            break;
        case uGUIMap::CTRLTYPE_MINI:
            setMapType(MAPTYPE_CURRENT);
            if (mModeMini == MODEMINI_L && (pGUIMap->isOnSCM() || pGUIMap->isOnTab())) {
                mIsCtrlMap = true;
            }
            break;
        case uGUIMap::CTRLTYPE_AREAMASTER:
            mIsCtrlMap = false;
            break;
        }
    }
    mMapTypeOld = mMapType;
    mMapLandTypeOld = mMapLandType;
}

__attribute__((weak)) void sGUIExt::cJpegDecode::move() {
    DDON_STUB("sGUIExt::cJpegDecode::move")
    /* stub */
}

void sGUIExt::moveMenuUIF() {
    mIsEnableMenuUI = false;
    mMenuUIF = MENUIF_NONE;
    if (mSCM.getRno0() != sGUIExt::cSCM::RNO0_WATCH) {
        setMenuUIF(MENUIF_SCM);
    }
    if (mpGUIGameMenu != nullptr && mpGUIGameMenu->mResult == uGUIBase::RESULT_NONE) {
        setMenuUIF(MENUIF_GAMEMENU);
    }
    if (isChatMenuUI()) {
        setMenuUIF(MENUIF_CHATACTIVE);
    }
    if (sTalkManager::getInstance()->isTalkNow()) {
        setMenuUIF(MENUIF_NPCTALK);
    }
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr && sPlayerManager::getInstance()->getMyPlayer()->isDead()) {
        setMenuUIF(MENUIF_DEAD);
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPhotoMode()) {
        setMenuUIF(MENUIF_PHOTO);
    }
    if (isSystemMsg() && mpGUISystemMsg->getErrType() != uGUISystemMsg::ERRTYPE_NONE) {
        setMenuUIF(MENUIF_ERRDIALOG);
    }
    if (sQuestManagerExt::getInstance()->isCycleContentsPlayNowResult()) {
        setMenuUIF(MENUIF_RESULT);
    }
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && sArea::getInstance()->getArea(sAreaExt::LV_STAGE) != nullptr) {
        if (static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->mPlDeadFlow.isMovePwanReviveMenu()) {
            setMenuUIF(MENUIF_PAWNREVIVE);
        }
        if (static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->isExecuteMenuJump()) {
            setMenuUIF(MENUIF_RIMWARP);
        }
    }
    if (sFlag::getInstance()->chkFlag_Status(11)) {
        setMenuUIF(MENUIF_ANYMENU);
    }
    if (sFlag::getInstance()->chkFlag_Status(8)) {
        setMenuUIF(MENUIF_LOADING);
    }
    if (isActiveNumBox()) {
        setMenuUIF(MENUIF_NUMBOX_EDIT);
    }
    bool bGameArea = false;
    for (u32 i = 0; i < sArea::getInstance()->getAreaCount(); i++) {
        cArea* pArea = sArea::getInstance()->getArea(i);
        if (pArea != nullptr) {
            if (pArea->isKindOf(aGame::DTI)) {
                bGameArea = true;
                break;
            }
        }
    }
    if (static_cast<sAreaExt*>(sArea::getInstance())->getCurrentArea() != nullptr &&
        static_cast<sAreaExt*>(sArea::getInstance())->getCurrentArea()->isKindOf(aCharacterEditGame::DTI)) {
        bGameArea = false;
    }
    if (!bGameArea) {
        setMenuUIF(MENUIF_OUTOFGAME);
    }
    if (mpSingletonMenu != nullptr && mpSingletonMenu->isEnable()) {
        setMenuUIF(MENUIF_ANYMENU);
        clearMenuUIF(MENUIF_SCM);
    }
    if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 1) {
        if (mpSingletonMenu == nullptr || !mpSingletonMenu->isEnable()) {
            if (getFocusMap() != nullptr && getFocusMap()->isOnTab()) {
                setMenuUIF(MENUIF_MAP_L);
            }
        }
    }
    if (mMenuUIF != MENUIF_NONE) {
        mIsEnableMenuUI = true;
    }
}

void sGUIExt::movePointer() {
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

__attribute__((weak)) void sGUIExt::mgrWindowActive() {
    DDON_STUB("sGUIExt::mgrWindowActive")
    /* stub */
}

void sGUIExt::movePlayerIdlingEmotion() {
    if (sGame::getInstance() == nullptr) {
        return;
    }
    if (sPlayerManager::getInstance() == nullptr) {
        return;
    }
    cCharacterData::stCharacterData* pData = &sGame::getInstance()->mCharData.mCharData;
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer != nullptr && pPlayer->getActMgrPtr() != nullptr && pPlayer->getActionRequestPtr() != nullptr && pData->mOption.mPlayerIdlingEmotionTime != 0 && !isEnableMenuUI()) {
        f32 tblPlayerIdlingEmotionTime[5] = { 9999.0f, 15.0f, 30.0f, 60.0f, 120.0f };
        f32 fCntChk = pData->mOption.mPlayerIdlingEmotionTime < 5 ? tblPlayerIdlingEmotionTime[pData->mOption.mPlayerIdlingEmotionTime] : 9999.0f;
        if (mPlayerIdling.mCnt < fCntChk) {
            if (pPlayer->isCanSetEmotion() && pPlayer->isFootWork() && !pPlayer->isNowErosion()) {
                f32 fFps = sMain::getInstance()->getFps();
                if (fFps == 0.0f) {
                    return;
                }
                u32 uEmotIdx = pData->mOption.mPlayerIdlingEmotion;
                mPlayerIdling.mCnt += sMain::getInstance()->getDeltaTime() / fFps;
                if (mPlayerIdling.mCnt >= fCntChk) {
                    pPlayer->getActionRequestPtr()->requestAction(getEmotionId(uEmotIdx));
                }
                return;
            }
        } else {
            if ((pPlayer->getActMgrPtr()->getActionNo() >= nHuman::ACT_EMOTION_START && pPlayer->getActMgrPtr()->getActionNo() < nHuman::ACT_EMOTION_END) || pPlayer->isFootWork()) {
                return;
            }
        }
    }
    mPlayerIdling.mCnt = 0.0f;
}

__attribute__((weak)) void sGUIExt::moveOnlineStatusAFK() {
    DDON_STUB("sGUIExt::moveOnlineStatusAFK")
    /* stub */
}

void sGUIExt::moveServerOption() {
    if (mServerOption.mTimer > 0.0f) {
        mServerOption.mTimer -= sMain::getInstance()->getDeltaTime() / sMain::getInstance()->mFps;
        return;
    }
    if (!mServerOption.mIsStart) {
        return;
    }
    if (!sItemManager::getInstance()) {
        return;
    }
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
    if (!pBag) {
        return;
    }
    sItemManager::cHideEquip* pHeDataPlHead = static_cast<sGUIExt*>(sGUI::getInstance())->getHideEquipData(HIDE_EQUIP_TYPE_PL_HEAD);
    sItemManager::cHideEquip* pHeDataPawnHead = static_cast<sGUIExt*>(sGUI::getInstance())->getHideEquipData(HIDE_EQUIP_TYPE_PAWN_HEAD);
    sItemManager::cHideEquip* pHeDataPlLantern = static_cast<sGUIExt*>(sGUI::getInstance())->getHideEquipData(HIDE_EQUIP_TYPE_PL_LANTERN);
    sItemManager::cHideEquip* pHeDataPawnLantern = static_cast<sGUIExt*>(sGUI::getInstance())->getHideEquipData(HIDE_EQUIP_TYPE_PAWN_LANTERN);
    if (!sGame::getInstance()) {
        return;
    }
    bool bSend = false;
    if (mServerOption.mIsDispHeadArmorPl != sGame::getInstance()->mCharData.mCharData.mOption.mIsDispHeadArmorPl) {
        mServerOption.mIsDispHeadArmorPl = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispHeadArmorPl;
        pHeDataPlHead->mPlType = sItemManager::cHideEquip::PL_TYPE_MY_PLAYER;
        pHeDataPlHead->mEquipType = sItemManager::cHideEquip::EQUIP_TYPE_HEAD;
        pHeDataPlHead->mIsHideOff = !mServerOption.mIsDispHeadArmorPl;
        pBag->updateHideEquipReq(pHeDataPlHead, &sItemManager::callbackItemResult, sItemManager::getInstance());
        bSend = true;
    }
    if (mServerOption.mIsDispHeadArmorPawn != sGame::getInstance()->mCharData.mCharData.mOption.mIsDispHeadArmorPawn) {
        mServerOption.mIsDispHeadArmorPawn = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispHeadArmorPawn;
        pHeDataPawnHead->mPlType = sItemManager::cHideEquip::PL_TYPE_MY_PAWN;
        pHeDataPawnHead->mEquipType = sItemManager::cHideEquip::EQUIP_TYPE_HEAD;
        pHeDataPawnHead->mIsHideOff = !mServerOption.mIsDispHeadArmorPawn;
        pBag->updateHideEquipReq(pHeDataPawnHead, &sItemManager::callbackItemResult, sItemManager::getInstance());
        bSend = true;
    }
    if (mServerOption.mIsDispLanternPl != sGame::getInstance()->mCharData.mCharData.mOption.mIsDispLanternPl) {
        mServerOption.mIsDispLanternPl = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispLanternPl;
        pHeDataPlLantern->mPlType = sItemManager::cHideEquip::PL_TYPE_MY_PLAYER;
        pHeDataPlLantern->mEquipType = sItemManager::cHideEquip::EQUIP_TYPE_LANTERN;
        pHeDataPlLantern->mIsHideOff = !mServerOption.mIsDispLanternPl;
        pBag->updateHideEquipReq(pHeDataPlLantern, &sItemManager::callbackItemResult, sItemManager::getInstance());
        bSend = true;
    }
    if (mServerOption.mIsDispLanternPawn != sGame::getInstance()->mCharData.mCharData.mOption.mIsDispLanternPawn) {
        mServerOption.mIsDispLanternPawn = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispLanternPawn;
        pHeDataPawnLantern->mPlType = sItemManager::cHideEquip::PL_TYPE_MY_PAWN;
        pHeDataPawnLantern->mEquipType = sItemManager::cHideEquip::EQUIP_TYPE_LANTERN;
        pHeDataPawnLantern->mIsHideOff = !mServerOption.mIsDispLanternPawn;
        pBag->updateHideEquipReq(pHeDataPawnLantern, &sItemManager::callbackItemResult, sItemManager::getInstance());
        bSend = true;
    }
    if (mServerOption.mIsClanNtc != sGame::getInstance()->mCharData.isClanNtc()) {
        mServerOption.mIsClanNtc = sGame::getInstance()->mCharData.isClanNtc();
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateClanSetting(mServerOption.mIsClanNtc);
        bSend = true;
    }
    if (bSend) {
        mServerOption.mTimer = 5.0f;
    }
    mServerOption.mIsStart = false;
}

void sGUIExt::moveChargeInfo() {
    if (sGame::getInstance() == nullptr) {
        return;
    }
    if (sArea::getInstance() == nullptr || !static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return;
    }
    
    MtTime currentTime;
    for (u32 i = 0; i < sGame::getInstance()->mChargeCourseParam.length(); i++) {
        sGame::chargeCourseParam* pCourseParam = sGame::getInstance()->getChargeCourseIndex(i);
        if (pCourseParam == nullptr) {
            continue;
        }
        if (!pCourseParam->mIsEnable || pCourseParam->mAnnounce == sGame::ANNOUNCE_ALREADY_END) {
            continue;
        }
        sGame::ANNOUNCE_TIME announce = sGame::getInstance()->checkChargeAnnounceTime(pCourseParam->mEndTime);
        if (announce <= pCourseParam->mAnnounce) {
            continue;
        }
        pCourseParam->mAnnounce = announce;
    
        MtStringEx<128> message;
        message.format("%s", cGUIUtility::GetChargeCourseName(pCourseParam->mCourseId));
    
        s32 ana_msgId;
        s32 sys_msgId;
        if (pCourseParam->mAnnounce == sGame::ANNOUNCE_LAST_24H) {
            ana_msgId = 233;
            sys_msgId = 157;
        } else {
            ana_msgId = 232;
            sys_msgId = 156;
        }
    
        sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
        pGUI->requestAnnounce(
            pGUI->getMsgFromIdxInfo(pGUI->getMsgCommonDialog(), ana_msgId),
            1,
            message.ptr(),
            nullptr,
            0,
            0,
            true);
        sChat::getInstance()->addMessage(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(),
                sys_msgId),
            sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM,
            nullptr,
            true,
            message.ptr(),
            nullptr,
            0,
            0,
            0,
            0,
            nullptr,
            nullptr,
            nullptr,
            0);
    }
}

void sGUIExt::moveTutorialPopFromTA() {
    if (mIsTutorialPopFromTA) {
        if (mpSingletonMenu == nullptr || !(mpSingletonMenu->getDTI() == uGUITutorialPop::DTI)) {
            return;
        }
        if (mpSingletonMenu->mResult == uGUIBase::RESULT_EXIT) {
            lock();
            if (mpSingletonMenu != nullptr) {
                mpSingletonMenu->kill();
                mpSingletonMenu = nullptr;
            }
            unlock();
            mIsTutorialPopFromTA = false;
        }
    }
}

void sGUIExt::moveReqTutorialAnnounce() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyInvitedAnnounce()) {
        setReqTutorialAnnounce(ANNOUNCE_TYPE_INVITE, true);
    } else if (getReqTutorialAnnounceType() == ANNOUNCE_TYPE_INVITE) {
        setReqTutorialAnnounce(ANNOUNCE_TYPE_INVITE, false);
    }
    
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isJoinPartyWaitAnnounce()) {
        setReqTutorialAnnounce(ANNOUNCE_TYPE_INVITE_MEMBER, true);
    } else if (getReqTutorialAnnounceType() == ANNOUNCE_TYPE_INVITE_MEMBER) {
        setReqTutorialAnnounce(ANNOUNCE_TYPE_INVITE_MEMBER, false);
    }
    
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryBoardReadyWaitAnnounce()) {
        setReqTutorialAnnounce(ANNOUNCE_TYPE_ENTRY_BOARD, true);
    } else if (getReqTutorialAnnounceType() == ANNOUNCE_TYPE_ENTRY_BOARD) {
        setReqTutorialAnnounce(ANNOUNCE_TYPE_ENTRY_BOARD, false);
    }
    
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isQuickMatchReadyWaitAnnounce()) {
        setReqTutorialAnnounce(ANNOUNCE_TYPE_QUICK_PARTY, true);
    } else if (getReqTutorialAnnounceType() == ANNOUNCE_TYPE_QUICK_PARTY) {
        setReqTutorialAnnounce(ANNOUNCE_TYPE_QUICK_PARTY, false);
    }
    
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryInviteAnnounce()) {
        setReqTutorialAnnounce(ANNOUNCE_TYPE_INVITE_ENTRY, true);
    } else if (getReqTutorialAnnounceType() == ANNOUNCE_TYPE_INVITE_ENTRY) {
        setReqTutorialAnnounce(ANNOUNCE_TYPE_INVITE_ENTRY, false);
    }
}

void sGUIExt::moveDlTicket() {
    if (mDlTicketArray.length() == 0) {
        return;
    }
    if (mDlState != NOW_STANDBY) {
        if (mDestructionCounter-- == 0) {
            mDlState = NOW_STANDBY;
            mDlTicketArray.erase(0u);
            mDestructionCounter = 300;
        }
    } else {
        if (mDlTicketArray.at(0u)->mTicket == mSaveTicketNo) {
            if (mEraseCounter-- == 0) {
                mSaveTicketNo = 100;
                mEraseCounter = 5;
                mDlTicketArray.erase(0u);
            }
        } else {
            mSaveTicketNo = mDlTicketArray.at(0u)->mTicket;
        }
        mDestructionCounter = 300;
    }
}

bool sGUIExt::callbackInvalidCharacter(cGUIMessageAnalyzer* pAnalyzer, rGUIFont* pFont, u32 code) {
    const rGUIFont::CHAR* const font_char = pFont->getChar(9633u);
    if (font_char != nullptr) {
        pAnalyzer->analyzeMessage(nUnicode::ALTERNATE_UTF8, 3u);
        return true;
    }
    return false;
}

__attribute__((weak)) void sGUIExt::analyzeTagExtend(cGUIMessageAnalyzer* pAnalyzer, u32 tag, MT_CTSTR pParam, bool end, uGUI* pUnit) {
    DDON_STUB("sGUIExt::analyzeTagExtend")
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

MT_CTSTR sGUIExt::getAreaNameFromId(u32 area_id) {
    if (mpMsgAreaName != nullptr) {
        MtStringEx<32> name;
        name.format("AREA_NAME_%d", area_id);
        const rGUIMessage::INDEX* const pIndex = mpMsgAreaName->getIndex(&name.mStr[0]);
        if (pIndex != nullptr) {
            return mpMsgAreaName->getMessage(pIndex->index);
        }
    }
    return "";
}

void sGUIExt::setAnalyzerMsgEx(cGUIMessageAnalyzer* pAnalyzer, uGUI* pUnit, MT_CTSTR format) {
    if (!(pUnit->getDTI() == uGUIBase::DTI)) {
        return;
    }
    uGUIBase* pBase = static_cast<uGUIBase*>(pUnit);
    if (pBase->getMsgAnalyzerCount() >= 10) {
        return;
    }
    const nGUIExt::stMsgAnalyzerWork* pWork = pBase->getMsgAnalyzerWork(pBase->getMsgAnalyzerCount());
    if (!pWork->mEnable) {
        return;
    }
    pBase->incMsgAnalyzerCount();
    if (pWork != nullptr) {
        if (pWork->mAnalyzeMsg.length() != 0) {
            pAnalyzer->analyzeMessage(pWork->mAnalyzeMsg.ptr(), pWork->mAnalyzeMsg.length());
        } else {
            MtString str;
            str.format(format, pWork->mAnalyzeNum);
            pAnalyzer->analyzeMessage(str.ptr(), str.length());
        }
    }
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

MT_CTSTR sGUIExt::getLandNameFromId(u32 land_id) {
    if (mpMsgLandName != nullptr) {
        MtStringEx<256> name;
        name.format("LAND_NAME_%d", land_id);
        const rGUIMessage::INDEX* const pIndex = mpMsgLandName->getIndex(&name.mStr[0]);
        if (pIndex != nullptr) {
            return mpMsgLandName->getMessage(pIndex->index);
        } else {
            return "";
        }
    } else {
        return "";
    }
}

void sGUIExt::analyzeTagKeyCustom(cGUIMessageAnalyzer* pAnalyzer, MT_CTSTR pParam, u8 actPltType) {
    nGUIExt::StringKeyCustomIconTag full_icon_tag;
    if (pParam != nullptr) {
        if (*pParam != '\0') {
            const nKeyCustom::KB_CUSTOM key_custom = sInputManager::getInstance()->getCustomKeyIdFromTagParam(pParam);
            if (key_custom != nKeyCustom::KEY_CUSTOM_NOTHING) {
                switch (actPltType) {
                case 0:
                    cGUIUtility::getPadIconTag(full_icon_tag, key_custom, cGUIUtility::ICON_TAG_OUT_TYPE_ALL, cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS, 0);
                    break;
                case 1:
                    cGUIUtility::getKeyIconTag(full_icon_tag, key_custom, cGUIUtility::ICON_TAG_OUT_TYPE_ALL, cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS, 0);
                    break;
                }
            }
        }
        const u32 full_icon_tag_length = full_icon_tag.length();
        if (full_icon_tag_length != 0) {
            pAnalyzer->analyzeMessage(full_icon_tag, full_icon_tag_length);
            return;
        }
    }
    const MT_CTSTR blank_icon_tag = "<ICON KB_BLANK>";
    pAnalyzer->analyzeMessage(blank_icon_tag, strlen(blank_icon_tag));
}

void sGUIExt::analyzeTagKeyCustomText(cGUIMessageAnalyzer* pAnalyzer, MT_CTSTR pParam, u8 actPltType) {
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

u32 sGUIExt::analyzeTagIcon(MT_CTSTR pParam, nGUI::ICON_INFO* pIconInfo) {
    u32 uAnalyzeId = sGUI::analyzeTagIcon(pParam, pIconInfo);
    if (uAnalyzeId == 0xFFFFFFFF) {
        static const MT_CTSTR tblPadBtnType[sPadExt::PAD_BTN_TYPE_MAX] = {
            "UI_DECIDE",
            "UI_CANCEL",
            "UI_START",
            "UI_SELECT",
            "UI_CHKOUT",
            "UI_RT",
            "UI_LT",
            "UI_RB",
            "UI_LB",
            "UI_X",
            "UI_Y",
            "UI_AL_UP",
            "UI_AL_DOWN",
            "UI_AL_LEFT",
            "UI_AL_RIGHT",
            "UI_AR_UP",
            "UI_AR_DOWN",
            "UI_AR_LEFT",
            "UI_AR_RIGHT",
            "UI_TAB_R",
            "UI_TAB_L",
            "UI_LS_CRAM",
            "UI_RS_CRAM",
            "UI_RU",
            "UI_RD",
            "UI_RL",
            "UI_RR",
            "STG_JUMP",
            "STG_ATTACK_0",
            "STG_ATTACK_1",
            "STG_ATTACK_2",
            "STG_ATTACK_3",
            "STG_TOUCH",
            "STG_MAIN_WEP",
            "STG_SUB_WEP",
            "STG_LOCK_ON",
            "STG_LIFT",
            "STG_THROWING",
            "STG_THROWING_AWAY",
            "STG_DASH",
            "STG_CAM_RESET",
            "STG_STAT_CHANGE",
            "STG_SHOT",
            "STG_CHG_MODE",
            "STG_ORDER_CMC_UP",
            "STG_ORDER_CMC_DOWN",
            "STG_ORDER_CMC_LEFT",
            "STG_ORDER_CMC_RIGHT",
            "STG_KEY_UP",
            "STG_KEY_DOWN",
            "STG_KEY_LEFT",
            "STG_KEY_RIGHT",
            "STG_CS_CHANGE",
            "UI_SCM",
            "UI_SCC",
            "UI_GAMEMENU",
            "UI_CHAT",
        };
        for (u32 uPadBtnType = 0; uPadBtnType < sPadExt::PAD_BTN_TYPE_MAX; uPadBtnType++) {
            if (strcmp(pParam, tblPadBtnType[uPadBtnType]) == 0) {
                u32 uPad = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getPadSetting(static_cast<sPadExt::PAD_BTN_TYPE>(uPadBtnType));
                MT_CTSTR strParam = "";
                if (uPad & sPad::Rup) {
                    strParam = "PAD_RU";
                } else if (uPad & sPad::Rdown) {
                    strParam = "PAD_RD";
                } else if (uPad & sPad::Rleft) {
                    strParam = "PAD_RL";
                } else if (uPad & sPad::Rright) {
                    strParam = "PAD_RR";
                } else if (uPad & sPad::LB) {
                    strParam = "PAD_L1";
                } else if (uPad & sPad::LT) {
                    strParam = "PAD_L2";
                } else if (uPad & sPad::RB) {
                    strParam = "PAD_R1";
                } else if (uPad & sPad::RT) {
                    strParam = "PAD_R2";
                } else if (uPad & sPad::Start) {
                    strParam = "PAD_START";
                } else if (uPad & sPad::Select) {
                    strParam = "PAD_BACK";
                } else if (uPad & sPad::LS) {
                    strParam = "PAD_L3";
                } else if (uPad & sPad::RS) {
                    strParam = "PAD_R3";
                } else if ((uPad & sPad::ALup) || (uPad & sPad::ALdown) || (uPad & sPad::ALleft) || (uPad & sPad::ALright)) {
                    strParam = "PAD_L";
                } else if ((uPad & sPad::ARup) || (uPad & sPad::ARdown) || (uPad & sPad::ARleft) || (uPad & sPad::ARright)) {
                    strParam = "PAD_R";
                } else if ((uPad & sPad::Lup) || (uPad & sPad::Ldown) || (uPad & sPad::Lleft)) {
                    strParam = "PAD_KEY";
                } else if (uPad & sPad::Lright) {
                    strParam = "PAD_KEY";
                }
                return sGUI::analyzeTagIcon(strParam, pIconInfo);
            }
        }
    }
    return uAnalyzeId;
}

void sGUIExt::setupIconFont(u8 uType) {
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

void sGUIExt::loadResidentResource() {
    const ARC_TAGID cmn_arc_tag = rArchiveListArray::convTagId("gui_cmn");
    MtStringEx<64> mSearchId;
    setupIconFont(0);
    rReplaceWardGmdList* pRes = static_cast<rReplaceWardGmdList*>(sArchiveManager::getInstance()->createRes("replaceWard", "RES_ID_SAME_LETTER_LIST_REPGMDLIST", 1, false));
    if (pRes) {
        setSameWordMap(pRes, true);
        pRes->release();
    }
    for (u32 i = 0; i < 10; i++) {
        const u32 job_id = i + 1;
        if (mpMsgNormalSkill[i]) {
            mpMsgNormalSkill[i]->release();
            mpMsgNormalSkill[i] = nullptr;
        }
        mSearchId.format("RES_ID_NORMAL_SKILL_%02d_GMD", job_id);
        mpMsgNormalSkill[i] = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId(mSearchId), 1, false));
    }
    for (u32 i = 0; i < 10; i++) {
        const u32 job_id = i + 1;
        if (mpMsgCustomSkill[i]) {
            mpMsgCustomSkill[i]->release();
            mpMsgCustomSkill[i] = nullptr;
        }
        mSearchId.format("RES_ID_CUSTOM_SKILL_%02d_GMD", job_id);
        mpMsgCustomSkill[i] = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId(mSearchId), 1, false));
    }
    rAcquirement::rAbilityData* pAbilityData = static_cast<rAcquirement::rAbilityData*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_ABILITY_DATA_ABD"), 1, false));
    mNetMgr.setupAbilityParam(pAbilityData);
    if (pAbilityData) {
        pAbilityData->release();
    }
    if (mpMsgAbility) {
        mpMsgAbility->release();
        mpMsgAbility = nullptr;
    }
    mpMsgAbility = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_ABILITY_GMD"), 1, false));
    if (mpMsgStageName) {
        mpMsgStageName->release();
        mpMsgStageName = nullptr;
    }
    mpMsgStageName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_STAGE_LIST_GMD"), 1, false));
    if (mpMsgAreaName) {
        mpMsgAreaName->release();
        mpMsgAreaName = nullptr;
    }
    mpMsgAreaName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_AREA_LIST_GMD"), 1, false));
    if (mpMsgLandName) {
        mpMsgLandName->release();
        mpMsgLandName = nullptr;
    }
    mpMsgLandName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_LAND_NAME_GMD"), 1, false));
    if (mpMsgEnemyName) {
        mpMsgEnemyName->release();
        mpMsgEnemyName = nullptr;
    }
    mpMsgEnemyName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_ENEMY_NAME_GMD"), 1, false));
    if (mpMsgNamedEnemy) {
        mpMsgNamedEnemy->release();
        mpMsgNamedEnemy = nullptr;
    }
    mpMsgNamedEnemy = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_NAMED_PARAM_GMD"), 1, false));
    if (mpMsgTmpMsgCtgr) {
        mpMsgTmpMsgCtgr->release();
        mpMsgTmpMsgCtgr = nullptr;
    }
    mpMsgTmpMsgCtgr = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_SIMPLE_TEXT_CATEGORY_GMD"), 1, false));
    if (mpMsgTmpMsg) {
        mpMsgTmpMsg->release();
        mpMsgTmpMsg = nullptr;
    }
    mpMsgTmpMsg = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_SIMPLE_TEXT_GMD"), 1, false));
    if (mpMsgEmotionCtgr) {
        mpMsgEmotionCtgr->release();
        mpMsgEmotionCtgr = nullptr;
    }
    mpMsgEmotionCtgr = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_EMOTE_TEXT_CATEGORY_GMD"), 1, false));
    if (mpMsgEmotion) {
        mpMsgEmotion->release();
        mpMsgEmotion = nullptr;
    }
    mpMsgEmotion = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_EMOTE_TEXT_GMD"), 1, false));
    if (mpMsgPawnOrderCtgr) {
        mpMsgPawnOrderCtgr->release();
        mpMsgPawnOrderCtgr = nullptr;
    }
    mpMsgPawnOrderCtgr = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_PAWN_COMMAND_CATEGORY_GMD"), 1, false));
    if (mpMsgPawnOrder) {
        mpMsgPawnOrder->release();
        mpMsgPawnOrder = nullptr;
    }
    mpMsgPawnOrder = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_PAWN_COMMAND_GMD"), 1, false));
    if (mpMsgGameMenu) {
        mpMsgGameMenu->release();
        mpMsgGameMenu = nullptr;
    }
    mpMsgGameMenu = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_GAME_MENU_GMD"), 1, false));
    if (mpMsgCommonDialog) {
        mpMsgCommonDialog->release();
        mpMsgCommonDialog = nullptr;
    }
    mpMsgCommonDialog = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_COMMON_DIALOG"), 1, false));
    if (mpMsgCommonMessage) {
        mpMsgCommonMessage->release();
        mpMsgCommonMessage = nullptr;
    }
    mpMsgCommonMessage = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_COMMON_MESSAGE"), 1, false));
    if (mpMsgSystemNetwork) {
        mpMsgSystemNetwork->release();
        mpMsgSystemNetwork = nullptr;
    }
    mpMsgSystemNetwork = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_SYSTEM_NET_MSG"), 1, false));
    if (mpMsgSystemLog) {
        mpMsgSystemLog->release();
        mpMsgSystemLog = nullptr;
    }
    mpMsgSystemLog = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_SYSTEM_LOG"), 1, false));
    if (mpMsgChatFilter) {
        mpMsgChatFilter->release();
        mpMsgChatFilter = nullptr;
    }
    mpMsgChatFilter = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_CHATFILTER_RES_GMD"), 1, false));
    if (mpMsgHud) {
        mpMsgHud->release();
        mpMsgHud = nullptr;
    }
    mpMsgHud = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_HUD_GMD"), 1, false));
    if (mpMsgSpotName) {
        mpMsgSpotName->release();
        mpMsgSpotName = nullptr;
    }
    mpMsgSpotName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_SPOT_NAME_GMD"), 1, false));
    if (mpMsgConditionName) {
        mpMsgConditionName->release();
        mpMsgConditionName = nullptr;
    }
    mpMsgConditionName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_CONDITION_NAME_GMD"), 1, false));
    if (mpMsgFuncClassName) {
        mpMsgFuncClassName->release();
        mpMsgFuncClassName = nullptr;
    }
    mpMsgFuncClassName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_FUNC_CLASS_NAME_GMD"), 1, false));
    if (mpMsgNGWordChat) {
        mpMsgNGWordChat->release();
        mpMsgNGWordChat = nullptr;
    }
    mpMsgNGWordChat = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_NG_WORD_CHAT_GMD"), 1, false));
    setupNgWord(mpMsgNGWordChat, nGUIExt::NG_WORD_CHAT, true);
    if (mpMsgNGWordName) {
        mpMsgNGWordName->release();
        mpMsgNGWordName = nullptr;
    }
    mpMsgNGWordName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_NG_WORD_CHARCTER_GMD"), 1, false));
    setupNgWord(mpMsgNGWordName, nGUIExt::NG_WORD_NAME, true);
    if (mpMsgInfomation) {
        mpMsgInfomation->release();
        mpMsgInfomation = nullptr;
    }
    mpMsgInfomation = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_INFOMATION_RES_GMD"), 1, false));
    if (mpMsgJobName) {
        mpMsgJobName->release();
        mpMsgJobName = nullptr;
    }
    mpMsgJobName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_JOB_NAME_GMD"), 1, false));
    if (mpMsgWeaponCtgrName) {
        mpMsgWeaponCtgrName->release();
        mpMsgWeaponCtgrName = nullptr;
    }
    mpMsgWeaponCtgrName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_WEAPON_CTGR_GMD"), 1, false));
    if (mpMsgShopTitle) {
        mpMsgShopTitle->release();
        mpMsgShopTitle = nullptr;
    }
    mpMsgShopTitle = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_SHOP_TITLE_GMD"), 1, false));
    if (mpMsgChatMacroHelp) {
        mpMsgChatMacroHelp->release();
        mpMsgChatMacroHelp = nullptr;
    }
    mpMsgChatMacroHelp = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_CHAT_MACRO_HELP_GMD"), 1, false));
    if (mpMsgChargesInfo) {
        mpMsgChargesInfo->release();
        mpMsgChargesInfo = nullptr;
    }
    mpMsgChargesInfo = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_SHOPTITLECHARGES_RES_GMD"), 1, false));
    if (mpMsgAchievementName) {
        mpMsgAchievementName->release();
        mpMsgAchievementName = nullptr;
    }
    mpMsgAchievementName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_ACHIEVEMENT_NAME_GMD"), 1, false));
    if (mpMsgReleaseContent) {
        mpMsgReleaseContent->release();
        mpMsgReleaseContent = nullptr;
    }
    mpMsgReleaseContent = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_RELEASE_CONTENT_GMD"), 1, false));
    if (mpMsgPlatformWord) {
        mpMsgPlatformWord->release();
        mpMsgPlatformWord = nullptr;
    }
    mpMsgPlatformWord = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_PLATFORMWORD_GMD"), 1, false));
    if (mpMsgCaplinkError) {
        mpMsgCaplinkError->release();
        mpMsgCaplinkError = nullptr;
    }
    mpMsgCaplinkError = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_CAPLINKERROR_RES_GMD"), 1, false));
    if (mpMsgKeyName) {
        mpMsgKeyName->release();
        mpMsgKeyName = nullptr;
    }
    mpMsgKeyName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_KEY_NAME_GMD"), 1, false));
    if (mpMsgAccountingCourse) {
        mpMsgAccountingCourse->release();
        mpMsgAccountingCourse = nullptr;
    }
    mpMsgAccountingCourse = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_ACCOUNTINGCOURSE_RES_GMD"), 1, false));
    if (mpSndReqCmn) {
        mpSndReqCmn->release();
        mpSndReqCmn = nullptr;
    }
    mpSndReqCmn = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_ID_COM_SRQR"), 1, false));
    if (mpSndReqCmn22) {
        mpSndReqCmn22->release();
        mpSndReqCmn22 = nullptr;
    }
    mpSndReqCmn22 = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes("se_id_com_22", "RES_ID_ID_COM_22_SRQR", 1, false));
    const ARC_TAGID pp_arc_tag = rArchiveListArray::convSearchId("sound_playpoint");
    if (mpSndReqPP) {
        mpSndReqPP->release();
        mpSndReqPP = nullptr;
    }
    mpSndReqPP = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(pp_arc_tag, rArchiveListArray::convSearchId("RES_ID_ID_PP_SRQR"), 1, false));
    if (mpTblMenuCommTmpMessage) {
        mpTblMenuCommTmpMessage->release();
        mpTblMenuCommTmpMessage = nullptr;
    }
    mpTblMenuCommTmpMessage = static_cast<rTblMenuComm*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_SIMPLE_TEXT_TMC"), 1, false));
    if (mpTblMenuCommEmotion) {
        mpTblMenuCommEmotion->release();
        mpTblMenuCommEmotion = nullptr;
    }
    mpTblMenuCommEmotion = static_cast<rTblMenuComm*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_EMOTION_TEXT_TMC"), 1, false));
    if (mpTblMenuCommPawnOrder) {
        mpTblMenuCommPawnOrder->release();
        mpTblMenuCommPawnOrder = nullptr;
    }
    mpTblMenuCommPawnOrder = static_cast<rTblMenuComm*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_PAWN_COMMAND_TEXT_TMC"), 1, false));
    if (mpMSSList) {
        mpMSSList->release();
        mpMSSList = nullptr;
    }
    mpMSSList = static_cast<rMapSpotStageList*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_MSP_SPOT_STAGE_MSL"), 1, false));
    if (mpStartPosAreaField) {
        mpStartPosAreaField->release();
        mpStartPosAreaField = nullptr;
    }
    mpStartPosAreaField = static_cast<rStartPosArea*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_ST0100_STA"), 1, false));
    if (mpStageMap) {
        mpStageMap->release();
        mpStageMap = nullptr;
    }
    mpStageMap = static_cast<rStageMap*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_STAGE_MAP_SMP"), 1, false));
    if (mpWarpLocation) {
        mpWarpLocation->release();
        mpWarpLocation = nullptr;
    }
    mpWarpLocation = static_cast<rWarpLocation*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_WARPLOCATIONLIST_WAL"), 1, false));
    if (mpAchievement) {
        mpAchievement->release();
        mpAchievement = nullptr;
    }
    mpAchievement = static_cast<rAchievement*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_ACHIEVEMENT_ACV"), 1, false));
    rTbl2ChatMacro* pTbl2ChatMacro = static_cast<rTbl2ChatMacro*>(sArchiveManager::getInstance()->createRes(cmn_arc_tag, rArchiveListArray::convSearchId("RES_ID_CHAT_MACRO_TCM"), 1, false));
    if (pTbl2ChatMacro) {
        for (u32 i = 0; i < pTbl2ChatMacro->getDataNum(); i++) {
            cTbl2ChatMacro* pData = new (16u) cTbl2ChatMacro;
            if (pData) {
                mChatMacro.mTblData.add(pData);
                pData->copy(pTbl2ChatMacro->getData(i));
            }
        }
        pTbl2ChatMacro->release();
    }
    setupRatingInfo();
}

void sGUIExt::setSameWordMap(rReplaceWardGmdList* pRes, bool isReset) {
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

void sGUIExt::setupNgWord(rGUIMessage* pRes, nGUIExt::NG_WORD_TYPE type, bool isReset) {
    if (pRes == nullptr) {
        return;
    }
    if (isReset) {
        mNgWordArray[type].deleteAll(true);
    }
    for (u32 i = 0; i < pRes->getMessageNum(); i++) {
        MT_CTSTR pMsgChk = pRes->getMessage(i);
        if (pMsgChk == nullptr) {
            continue;
        }
        u32 strLnegthUTF8 = MtCharset::lengthUTF8(pMsgChk, -1);
        cReplaceWardMap* pMsgMapArray = static_cast<cReplaceWardMap*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(sizeof(cReplaceWardMap) * (strLnegthUTF8 + 1), 16));
        if (pMsgMapArray == nullptr) {
            return;
        }
        for (u32 i = 0; i < strLnegthUTF8; i++) {
            MT_CHAR pGoalChar[8];
            u32 goalCharNum = MtCharset::getCharUTF8(pGoalChar, pMsgChk, i);
            MtString::copy(pMsgMapArray[i].mpSrcChar, pGoalChar, goalCharNum + 1);
            pMsgMapArray[i].mSrcCharLen = goalCharNum;
            MtString::copy(pMsgMapArray[i].mpDstChar, pGoalChar, goalCharNum + 1);
            pMsgMapArray[i].mDstCharLen = goalCharNum;
        }
        replaceSameWord(pMsgMapArray, strLnegthUTF8);
        cNgWard* pNgWard = new (16u) cNgWard;
        if (pNgWard == nullptr) {
            continue;
        }
        pNgWard->setAutoDelete(true);
        for (u32 i = 0; i < strLnegthUTF8; i++) {
            cWardInfo* pInfo = new (16u) cWardInfo;
            if (pInfo != nullptr) {
                MtString::copy(pInfo->mChar, pMsgMapArray[i].mpDstChar, pMsgMapArray[i].mDstCharLen + 1);
                pInfo->mCharLen = pMsgMapArray[i].mDstCharLen;
                pNgWard->add(pInfo);
            }
        }
        mNgWordArray[type].add(pNgWard);
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pMsgMapArray);
    }
}

void sGUIExt::setupRatingInfo() {
    u32 categorynum = getEmotionCtgrNum();
    for (u32 cid = 0; cid < categorynum; cid++) {
        u32 ratingnum = 0;
        u32 listnum = getEmotionCtgrMsgNum(cid);
        for (u32 lid = 0; lid < listnum; lid++) {
            u32 msgid = mpTblMenuCommEmotion->getMsgId(cid, lid, false);
            bool isRating;
            switch (msgid) {
                case 45:
                case 54:
                    isRating = true;
                    break;
                default:
                    isRating = false;
                    break;
            }
            ratingnum += isRating;
        }
        cRatingEmoteInfo* pinfo = new (16u) cRatingEmoteInfo(ratingnum);
        mRatingEmoteInfoArray.add(pinfo);
    }
}

void sGUIExt::setupResidentUnit() {
    mMouse.createGUI();
    if (mpGUIIndicator != nullptr) {
        mpGUIIndicator->kill();
        mpGUIIndicator = nullptr;
    }
    mpGUIIndicator = new (16u) uGUIIndicator;
    if (mpGUIIndicator != nullptr) {
        uGUIIndicator* pUnit = getIndicatorUnit(uGUIIndicator::TYPE_LOAD);
        if (pUnit != nullptr) {
            pUnit->setVisible(false);
        }
        sUnit::getInstance()->addBottom(LINE_17, mpGUIIndicator, sUnitExt::GPT_UI_MAIN);
    }
    if (mpGUINetIndicator != nullptr) {
        mpGUINetIndicator->kill();
        mpGUINetIndicator = nullptr;
    }
    mpGUINetIndicator = new (16u) uGUIIndicator;
    if (mpGUINetIndicator != nullptr) {
        uGUIIndicator* pUnit = getIndicatorUnit(uGUIIndicator::TYPE_NETWORK);
        if (pUnit != nullptr) {
            pUnit->setVisible(false);
        }
        setIndicatorType(uGUIIndicator::TYPE_NETWORK);
        sUnit::getInstance()->addBottom(LINE_17, mpGUINetIndicator, sUnitExt::GPT_UI_MAIN);
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    setupGUICursorPointer();
    if (mpGUILoading != nullptr) {
        mpGUILoading->kill();
        mpGUILoading = nullptr;
    }
    mpGUILoading = new (16u) uGUILoading;
    if (mpGUILoading != nullptr) {
        sUnit::getInstance()->addBottom(LINE_17, mpGUILoading, sUnitExt::GPT_UI_NOSTOP);
    }
    if (mpGUIInfo != nullptr) {
        mpGUIInfo->kill();
        mpGUIInfo = nullptr;
    }
    mpGUIInfo = new (16u) uGUIInfo;
    if (mpGUIInfo != nullptr) {
        sUnit::getInstance()->addBottom(LINE_17, mpGUIInfo, sUnitExt::GPT_UI_MAIN);
    }
    createInputText();
    if (mpGUIBrowserBG != nullptr) {
        mpGUIBrowserBG->kill();
        mpGUIBrowserBG = nullptr;
    }
    mpGUIBrowserBG = new (16u) uGUIBrowserBG;
    if (mpGUIBrowserBG != nullptr) {
        sUnit::getInstance()->addBottom(LINE_17, mpGUIBrowserBG, sUnitExt::GPT_UI_MAIN);
        sBrowser::getInstance()->setJSCallback_jumpSetSizeByType(this, static_cast<sBrowser::JSCallback_jumpSetSizeByType>(&sGUIExt::browserCallBack));
    }
}

void sGUIExt::cMousePointer::createGUI() {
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

void sGUIExt::setIndicatorType(u32 uType) {
    uGUIIndicator* pUnit = getIndicatorUnit(uType);
    if (pUnit != nullptr) {
        pUnit->mType = uType;
    }
}

void sGUIExt::setupGUICursorPointer() {
    if (mpGUIPointer != nullptr) {
        mpGUIPointer->kill();
        mpGUIPointer = nullptr;
    }
    mpGUIPointer = new (16) uGUIPointer;
    if (mpGUIPointer != nullptr) {
        sUnit::getInstance()->addBottom(LINE_17, mpGUIPointer, sUnitExt::GPT_UI_NOSTOP);
    }
}

void sGUIExt::createInputText() {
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

void sGUIExt::browserCallBack(s32& Width, s32& Height, MT_CTSTR TypeName, MT_CTSTR Url) {
    if (mpGUIBrowserBG == nullptr) {
        return;
    }
    mpGUIBrowserBG->setWebSize(static_cast<float>(Width), static_cast<float>(Height));
    mpGUIBrowserBG->restart();
}

void sGUIExt::deleteResidentResource() {
    resetIconFont();
    resetSameWordMap();
    for (u32 i = 0; i < 10; i++) {
        if (mpMsgNormalSkill[i]) {
            mpMsgNormalSkill[i]->release();
            mpMsgNormalSkill[i] = nullptr;
        }
        if (mpMsgCustomSkill[i]) {
            mpMsgCustomSkill[i]->release();
            mpMsgCustomSkill[i] = nullptr;
        }
    }
    if (mpMsgAbility) { mpMsgAbility->release(); mpMsgAbility = nullptr; }
    if (mpMsgStageName) { mpMsgStageName->release(); mpMsgStageName = nullptr; }
    if (mpMsgAreaName) { mpMsgAreaName->release(); mpMsgAreaName = nullptr; }
    if (mpMsgLandName) { mpMsgLandName->release(); mpMsgLandName = nullptr; }
    if (mpMsgEnemyName) { mpMsgEnemyName->release(); mpMsgEnemyName = nullptr; }
    if (mpMsgNamedEnemy) { mpMsgNamedEnemy->release(); mpMsgNamedEnemy = nullptr; }
    if (mpMsgTmpMsgCtgr) { mpMsgTmpMsgCtgr->release(); mpMsgTmpMsgCtgr = nullptr; }
    if (mpMsgTmpMsg) { mpMsgTmpMsg->release(); mpMsgTmpMsg = nullptr; }
    if (mpMsgEmotionCtgr) { mpMsgEmotionCtgr->release(); mpMsgEmotionCtgr = nullptr; }
    if (mpMsgEmotion) { mpMsgEmotion->release(); mpMsgEmotion = nullptr; }
    if (mpMsgPawnOrderCtgr) { mpMsgPawnOrderCtgr->release(); mpMsgPawnOrderCtgr = nullptr; }
    if (mpMsgPawnOrder) { mpMsgPawnOrder->release(); mpMsgPawnOrder = nullptr; }
    if (mpMsgGameMenu) { mpMsgGameMenu->release(); mpMsgGameMenu = nullptr; }
    if (mpMsgCommonDialog) { mpMsgCommonDialog->release(); mpMsgCommonDialog = nullptr; }
    if (mpMsgCommonMessage) { mpMsgCommonMessage->release(); mpMsgCommonMessage = nullptr; }
    if (mpMsgSystemNetwork) { mpMsgSystemNetwork->release(); mpMsgSystemNetwork = nullptr; }
    if (mpMsgSystemLog) { mpMsgSystemLog->release(); mpMsgSystemLog = nullptr; }
    if (mpMsgChatFilter) { mpMsgChatFilter->release(); mpMsgChatFilter = nullptr; }
    if (mpMsgHud) { mpMsgHud->release(); mpMsgHud = nullptr; }
    if (mpMsgSpotName) { mpMsgSpotName->release(); mpMsgSpotName = nullptr; }
    if (mpMsgConditionName) { mpMsgConditionName->release(); mpMsgConditionName = nullptr; }
    if (mpMsgFuncClassName) { mpMsgFuncClassName->release(); mpMsgFuncClassName = nullptr; }
    if (mpMsgNGWordChat) { mpMsgNGWordChat->release(); mpMsgNGWordChat = nullptr; }
    if (mpMsgNGWordName) { mpMsgNGWordName->release(); mpMsgNGWordName = nullptr; }
    if (mpMsgInfomation) { mpMsgInfomation->release(); mpMsgInfomation = nullptr; }
    if (mpMsgJobName) { mpMsgJobName->release(); mpMsgJobName = nullptr; }
    if (mpMsgWeaponCtgrName) { mpMsgWeaponCtgrName->release(); mpMsgWeaponCtgrName = nullptr; }
    if (mpMsgShopTitle) { mpMsgShopTitle->release(); mpMsgShopTitle = nullptr; }
    if (mpMsgChatMacroHelp) { mpMsgChatMacroHelp->release(); mpMsgChatMacroHelp = nullptr; }
    if (mpMsgChargesInfo) { mpMsgChargesInfo->release(); mpMsgChargesInfo = nullptr; }
    if (mpMsgAchievementName) { mpMsgAchievementName->release(); mpMsgAchievementName = nullptr; }
    if (mpMsgReleaseContent) { mpMsgReleaseContent->release(); mpMsgReleaseContent = nullptr; }
    if (mpMsgPlatformWord) { mpMsgPlatformWord->release(); mpMsgPlatformWord = nullptr; }
    if (mpMsgCaplinkError) { mpMsgCaplinkError->release(); mpMsgCaplinkError = nullptr; }
    if (mpMsgKeyName) { mpMsgKeyName->release(); mpMsgKeyName = nullptr; }
    if (mpMsgAccountingCourse) { mpMsgAccountingCourse->release(); mpMsgAccountingCourse = nullptr; }
    if (mpSndReqCmn) { mpSndReqCmn->release(); mpSndReqCmn = nullptr; }
    if (mpSndReqCmn22) { mpSndReqCmn22->release(); mpSndReqCmn22 = nullptr; }
    if (mpSndReqPP) { mpSndReqPP->release(); mpSndReqPP = nullptr; }
    if (mpTblMenuCommTmpMessage) { mpTblMenuCommTmpMessage->release(); mpTblMenuCommTmpMessage = nullptr; }
    if (mpTblMenuCommEmotion) { mpTblMenuCommEmotion->release(); mpTblMenuCommEmotion = nullptr; }
    if (mpTblMenuCommPawnOrder) { mpTblMenuCommPawnOrder->release(); mpTblMenuCommPawnOrder = nullptr; }
    if (mpMSSList) { mpMSSList->release(); mpMSSList = nullptr; }
    if (mpStartPosAreaField) { mpStartPosAreaField->release(); mpStartPosAreaField = nullptr; }
    if (mpStageMap) { mpStageMap->release(); mpStageMap = nullptr; }
    if (mpWarpLocation) { mpWarpLocation->release(); mpWarpLocation = nullptr; }
    if (mpAchievement) { mpAchievement->release(); mpAchievement = nullptr; }
    for (u32 i = 0; i < 7; i++) {
        mNgWardMapArray[i].deleteAll(true);
    }
    if (mMap.getFloorManager()) {
        mMap.getFloorManager()->release();
    }
    mMap.deleteMapGrid();
    mMap.releaseMSData();
}

void sGUIExt::cMap::deleteMapGrid() {
    for (u32 i = 0; i < mMapGrid.length(); i++) {
        cMapGrid* pMapGrid = mMapGrid.at(i);
        if (pMapGrid != nullptr) {
            if (pMapGrid->mArcTicketTex != sArchiveManager::INVALID_TICKET) {
                sArchiveManager::getInstance()->annulmentTicketArchive(pMapGrid->mArcTicketTex);
                if (pMapGrid->mArcTicketTex != sArchiveManager::INVALID_TICKET) {
                    sArchiveManager::getInstance()->returnTicket(pMapGrid->mArcTicketTex);
                    pMapGrid->mArcTicketTex = sArchiveManager::INVALID_TICKET;
                }
            }
            if (pMapGrid->mpTexture != nullptr) {
                pMapGrid->mpTexture->release();
                pMapGrid->mpTexture = nullptr;
            }
            if (pMapGrid->mpFmd != nullptr) {
                pMapGrid->mpFmd->release();
                pMapGrid->mpFmd = nullptr;
            }
        }
    }
    mMapGrid.deleteAll(true);
}

void sGUIExt::killResidentUnit() {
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

MT_CTSTR sGUIExt::getNormalSkillName(u32 job_id, u32 index) {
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

cAcquirement::cNormalSkillData* sGUIExt::getNormalSkillData(u32 job_id) {
    return static_cast<cAcquirement::cNormalSkillData*>(getSkillDataBase(mpNormalSkillData, job_id));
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

MT_CTSTR sGUIExt::getCustomSkillName(u32 job_id, u32 skill_id) {
    const u32 res_index = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(job_id));
    const cAcquirement::cCustomSkillData* pData = static_cast<const cAcquirement::cCustomSkillData*>(getSkillDataBase(mpCustomSkillData, job_id));
    if (pData != nullptr) {
        const u32 msg_index = pData->getNameIndex(skill_id);
        if (res_index <= 9u) {
            if (mpMsgCustomSkill[res_index] != nullptr) {
                if (msg_index < mpMsgCustomSkill[res_index]->mMessageNum) {
                    return mpMsgCustomSkill[res_index]->rGUIMessage::getMessage(msg_index);
                }
            }
        }
        return "";
    } else {
        if (res_index <= 9u) {
            if (mpMsgCustomSkill[res_index] != nullptr) {
                if ((skill_id - 1u) < mpMsgCustomSkill[res_index]->mMessageNum) {
                    return mpMsgCustomSkill[res_index]->rGUIMessage::getMessage(skill_id - 1u);
                }
            }
        }
        return "";
    }
}

cAcquirement::cCustomSkillData* sGUIExt::getCustomSkillData(u32 job_id) {
    return static_cast<cAcquirement::cCustomSkillData*>(getSkillDataBase(mpCustomSkillData, job_id));
}

bool sGUIExt::isCustomSkillMsg(MT_CTSTR str, u32 job_id) {
    u32 v0_10 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(job_id));
    getSkillDataBase(mpCustomSkillData, job_id);
    if (v0_10 <= 9u) {
        if (mpMsgCustomSkill[v0_10] != nullptr) {
            if (mpMsgCustomSkill[v0_10]->mMessageNum == 0) {
                return false;
            } else {
                unsigned int i0_3 = 0;
                for (rGUIMessage* v0_5 = mpMsgCustomSkill[v0_10];;) {
                    if (str == v0_5->getMessage(i0_3)) {
                        return true;
                    } else {
                        if ((i0_3 + 1u) < mpMsgCustomSkill[v0_10]->mMessageNum) {
                            i0_3 += 1u;
                            v0_5 = mpMsgCustomSkill[v0_10];
                        } else {
                            break;
                        }
                    }
                }
            }
        } else {
            return false;
        }
    }
    return false;
}

MT_CTSTR sGUIExt::getAbilityName(u32 ability_id) {
    const cGUIExtNetMgr::BasicAbilityInfo& info = static_cast<sGUIExt*>(sGUI::getInstance())->mNetMgr.getAbilityParam(ability_id);
    if (mpMsgAbility != nullptr) {
        if (info.mMsgIndex < mpMsgAbility->mMessageNum) {
            return mpMsgAbility->getMessage(info.mMsgIndex);
        }
    }
    return "";
}

MT_CTSTR sGUIExt::getAbilityExplain(rGUIMessage* pRes, u32 ability_id) {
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

MT_CTSTR sGUIExt::getJobName(u32 job_id) {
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

void sGUIExt::loadCustomSkillData(u32 job_id) {
    mpNowJobCustomSkillData->load(job_id);
}

cAcquirement::cSkillDataBase* sGUIExt::getSkillDataBase(cAcquirement::cSkillDataBase* (&Array)[3], u32 job_id) {
    if (job_id == 0) {
        return nullptr;
    }
    lock();
    cAcquirement::cSkillDataBase* pData = nullptr;
    bool isFind = false;
    for (u32 i = 0; i < 3; i++) {
        pData = Array[i];
        if (pData != nullptr && pData->getJobId() == job_id) {
            if (i != 0) {
                for (u32 j = i; j > 0; j--) {
                    Array[j] = Array[j - 1];
                }
                Array[0] = pData;
            }
            if (!pData->updateLoad()) {
                pData = nullptr;
            }
            isFind = true;
            break;
        }
    }
    if (!isFind) {
        pData = Array[2];
        for (u32 i = 2; i > 0; i--) {
            Array[i] = Array[i - 1];
        }
        Array[0] = pData;
        if (pData != nullptr) {
            pData->load(job_id);
            if (!pData->isComplete()) {
                pData = nullptr;
            }
        }
    }
    unlock();
    return pData;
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

void sGUIExt::deleteTelop() {
    if (mpGUITelop == nullptr) {
        return;
    }
    mpGUITelop->kill();
    mpGUITelop = nullptr;
}

void sGUIExt::createTelopFSM(MT_CTSTR name, MT_CTSTR msg, f32 fTimer) {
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

u32 sGUIExt::getCharacterEditMode() {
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

u32 sGUIExt::issuePriority(u32 uPrioGrp) {
    if (uPrioGrp >= PRIOGRP_MAX) {
        return 0;
    }
    u32 idx = getPrioGrpTop(uPrioGrp);
    u32 idxmax = idx + getPrioDist(uPrioGrp);
    u32 handleidx = PRIOHANDLE_MAX;
    u32 issueprio = idx;
    lock();
    for (; idx < idxmax; idx++) {
        if (mPrioHandle[idx].mPrio != PRIO_INVALID) {
            if (issueprio <= mPrioHandle[idx].mPrio) {
                issueprio = mPrioHandle[idx].mPrio + 1;
                if (issueprio >= idxmax) {
                    handleidx = PRIOHANDLE_MAX;
                    break;
                }
            }
        } else if (handleidx == PRIOHANDLE_MAX) {
            handleidx = idx;
        }
    }
    if (handleidx < PRIOHANDLE_MAX) {
        mPrioHandle[handleidx].mPrio = issueprio;
        if (mPrioTop[uPrioGrp] == PRIO_INVALID || mPrioTop[uPrioGrp] < issueprio) {
            mPrioTop[uPrioGrp] = issueprio;
        }
    }
    unlock();
    return handleidx;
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

__attribute__((weak)) void sGUIExt::sortPrioHandleDistCam(u32 uPrioGrp) {
    DDON_STUB("sGUIExt::sortPrioHandleDistCam")
    /* stub */
}

void sGUIExt::requestSE(rSoundRequest* pSndReq, u32 uReqNo) {
    if (pSndReq == nullptr) {
        return;
    }
    if (sArea::getInstance() != nullptr) {
        for (u32 i = 0; i < sArea::getInstance()->getAreaCount(); ++i) {
            cArea* pArea = sArea::getInstance()->getArea(i);
            if (pArea != nullptr && pArea->isKindOf(aInit::DTI)) {
                return;
            }
        }
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pSndReq, uReqNo, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
}

void sGUIExt::requestSE(u32 uType, u32 uReqNo) {
    switch (uType) {
    default:
        switch (uReqNo) {
        case 600:
        case 601:
        case 602:
            requestSE(mpSndReqCmn22, uReqNo);
            break;
        default:
            requestSE(mpSndReqCmn, uReqNo);
            break;
        }
        break;
    case SETYPE_CRAFT: {
        rSoundRequest* pRes = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes("uGUICraft", "RES_ID_ID_CRAFT_SRQR", 128, false));
        if (pRes != nullptr) {
            if (pRes->isUsage()) {
                requestSE(pRes, uReqNo);
            }
            pRes->release();
        }
        break;
    }
    case SETYPE_GACHA: {
        rSoundRequest* pRes = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes("uGUIGachaAnnounce", "RES_ID_ID_GACHA_SRQR", 128, false));
        if (pRes != nullptr) {
            if (pRes->isUsage()) {
                requestSE(pRes, uReqNo);
            }
            pRes->release();
        }
        break;
    }
    case SETYPE_PP:
        requestSE(mpSndReqPP, uReqNo);
        break;
    }
}

void sGUIExt::bootupGameUI() {
}

void sGUIExt::finishGameUI() {
    mDivItemIcon.clear();
    setReqTutorialAnnounce(ANNOUNCE_TYPE_NONE, false);
}

void sGUIExt::cDivItemIcon::clear() {
    for (u32 i = 0; i < 128; ++i) {
        mItemIcon[i].release();
    }
    mLoadingItemIcon.clear(true);
}

void sGUIExt::setReqTutorialAnnounce(sGUIExt::ANNOUNCE_TYPE type, bool bReq) {
    switch (type) {
    case ANNOUNCE_TYPE_TUTORIAL:
        if (!sGame::getInstance()->mCharData.mCharData.mOption.mIsTutorialAnnounce) {
            bReq = false;
        }
        break;
    case ANNOUNCE_TYPE_ENTRY_BOARD:
    case ANNOUNCE_TYPE_QUICK_PARTY:
    case ANNOUNCE_TYPE_INVITE:
    case ANNOUNCE_TYPE_INVITE_MEMBER:
    case ANNOUNCE_TYPE_INVITE_ENTRY:
        if (!sGame::getInstance()->mCharData.mCharData.mOption.mIsMatchingAnnounce) {
            bReq = false;
        }
        break;
    default:
        break;
    }
    lock();
    if (mpGUITutorialAnnounce != nullptr && bReq) {
        if (!(mpGUITutorialAnnounce->getAnnounceType() > type || (type == ANNOUNCE_TYPE_TUTORIAL && mpGUITutorialAnnounce->getAnnounceType() == type))) {
            unlock();
            return;
        }
    }
    if (bReq) {
        if (mpGUITutorialAnnounce != nullptr) {
            mpGUITutorialAnnounce->kill();
            mpGUITutorialAnnounce = nullptr;
        }
        mIsReqTutorialAnnouce = bReq;
        mpGUITutorialAnnounce = new (16u) uGUITutorialAnnounce();
        if (mpGUITutorialAnnounce != nullptr) {
            mpGUITutorialAnnounce->mAnnounceType = type;
            sUnit::getInstance()->addBottom(LINE_17, mpGUITutorialAnnounce, sUnitExt::GPT_UI_MAIN);
        }
    } else if (mpGUITutorialAnnounce != nullptr) {
        if (type == ANNOUNCE_TYPE_NONE || mpGUITutorialAnnounce->getAnnounceType() == type) {
            mIsReqTutorialAnnouce = false;
            mpGUITutorialAnnounce->kill();
            mpGUITutorialAnnounce = nullptr;
        }
    }
    unlock();
}

bool sGUIExt::isBlackOut() {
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

void sGUIExt::setSingletonMenu(uGUIBase* p) {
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

void sGUIExt::reqWindowActive(const nGUIExt::stWindowActive& WindowActive) {
    if (WindowActive.isInvalid()) {
        return;
    }
    if (mNowWindowActive.mMgrNo == WindowActive.mMgrNo) {
        return;
    }
    if (mNowWindowActive.getPrio() > WindowActive.getPrio()) {
        lock();
        pushWindowActive(WindowActive);
        unlock();
        return;
    }
    lock();
    if (WindowActive.mMgrNo != mReqWindowActive.mMgrNo) {
        if (!mReqWindowActive.isInvalid()) {
            pushWindowActive(mNowWindowActive);
            mNowWindowActive.clear();
            if (mReqWindowActive.getPrio() > WindowActive.getPrio()) {
                pushWindowActive(WindowActive);
                unlock();
                return;
            }
            pushWindowActive(mReqWindowActive);
        }
        setRequestWindowActive(WindowActive);
    }
    unlock();
}

void sGUIExt::reqWindowActive(uGUIBase* pGUI) {
    if (pGUI == nullptr) {
        return;
    }
    reqWindowActive(pGUI->mWindowActive);
}

bool sGUIExt::isWindowActive(const nGUIExt::stWindowActive& WindowActive) {
    if (WindowActive.mMgrNo > -1) {
        return WindowActive.mMgrNo == mNowWindowActive.mMgrNo;
    } else {
        return false;
    }
}

bool sGUIExt::isWindowActiveEx(const nGUIExt::stWindowActive& WindowActive) {
    if (WindowActive.mMgrNo > -1) {
        if (WindowActive.mMgrNo != mNowWindowActive.mMgrNo) {
            return WindowActive.mMgrNo == mReqWindowActive.mMgrNo;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) s32 sGUIExt::getWindowActiveMgrNo() {
    DDON_STUB("sGUIExt::getWindowActiveMgrNo")
    return {};
}

__attribute__((weak)) void sGUIExt::releaseWindowActiveMgrNo(nGUIExt::stWindowActive& WindowActive) {
    DDON_STUB("sGUIExt::releaseWindowActiveMgrNo")
    /* stub */
}

__attribute__((weak)) void sGUIExt::offWindowActiveCore(const nGUIExt::stWindowActive& WindowActive) {
    DDON_STUB("sGUIExt::offWindowActiveCore")
    /* stub */
}

void sGUIExt::offWindowActive(const nGUIExt::stWindowActive& WindowActive) {
    if (WindowActive.mMgrNo > -1) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        offWindowActiveCore(WindowActive);
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

__attribute__((weak)) void sGUIExt::eraseHistoryWindowActive(const nGUIExt::stWindowActive& WindowActive) {
    DDON_STUB("sGUIExt::eraseHistoryWindowActive")
    /* stub */
}

void sGUIExt::reqUseItemFromUI(sItemManager::cItemBag* pItemBag, MT_CTSTR UID, u32 uNum) {
    if (pItemBag == nullptr) {
        return;
    }
    if (sPlayerManager::getInstance() == nullptr) {
        return;
    }
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer == nullptr) {
        return;
    }
    if (pPlayer->isDeadDying()) {
        return;
    }
    lock();
    pItemBag->useItemReq(UID, uNum, &sGUIExt::callbackUseItemReq, this);
    orItemCBF(ITEMCBF_USE);
    unlock();
}

__attribute__((weak)) void sGUIExt::callbackUseItemReq(void* param) {
    DDON_STUB("sGUIExt::callbackUseItemReq")
    /* stub */
}

void sGUIExt::callbackDeleteItemReq(void* param) {
    if (param != nullptr) {
        s32 err_code = static_cast<sItemManager::stRequest*>(param)->getErrCode();
        if (err_code < 0) {
            requestAnnounce(getMsgFromIdxInfo(getMsgSystemLog(), 142), 1, nullptr, nullptr, 0, 0, true);
            sChat::getInstance()->addMessage(getMsgFromIdxInfo(getMsgSystemLog(), 142), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(SETYPE_CMN, 230);
    }
    clrItemCBF(ITEMCBF_DELETE);
}

sItemManager::stRequest* sGUIExt::reqDeleteItemsFromUI(sItemManager::cItemBag* pItemBag, StorageItemUIDListVec& itemArray) {
    if (pItemBag == nullptr) {
        return nullptr;
    }
    sItemManager::stRequest* pReq = nullptr;
    lock();
    pReq = pItemBag->deleteItemReq(itemArray, &sGUIExt::callbackDeleteItemReq, this);
    orItemCBF(ITEMCBF_DELETE);
    unlock();
    return pReq;
}

sItemManager::stRequest* sGUIExt::reqSellItemsFromUI(sItemManager::cItemBag* pItemBag, StorageItemUIDListVec& itemArray) {
    if (pItemBag == nullptr) {
        return nullptr;
    }
    sItemManager::cShop* pshop = sItemManager::getInstance()->getActiveShop();
    if (pshop == nullptr) {
        return nullptr;
    }
    sItemManager::stRequest* pReq = nullptr;
    lock();
    pReq = pshop->sellItemReq(itemArray, &sGUIExt::callbackSellItemReq, this);
    orItemCBF(ITEMCBF_SELL);
    unlock();
    return pReq;
}

void sGUIExt::callbackSellItemReq(void* param) {
    if (param != nullptr) {
        s32 err_code = static_cast<sItemManager::stRequest*>(param)->getErrCode();
        if (err_code < 0) {
            requestAnnounce(getMsgFromIdxInfo(getMsgSystemLog(), 142), 1, nullptr, nullptr, 0, 0, true);
            sChat::getInstance()->addMessage(getMsgFromIdxInfo(getMsgSystemLog(), 142), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(SETYPE_CMN, 183);
    }
    clrItemCBF(ITEMCBF_SELL);
}

sItemManager::stRequest* sGUIExt::reqExchangeItemFromUI(sItemManager::cItemBag* pItemBag, MoveItemUIDFromToVec& itemArray) {
    if (pItemBag == nullptr) {
        return nullptr;
    }
    sItemManager::stRequest* pReq = nullptr;
    lock();
    pReq = pItemBag->slotControlItemReq(sItemManager::getInstance()->getItemBagGroupeType(static_cast<nCharacterData::ITEM_BAG_TYPE>(pItemBag->getTargetNo())), itemArray, 0, &sGUIExt::callbackExchangeItemReq, this);
    orItemCBF(ITEMCBF_EXCHANGE);
    unlock();
    return pReq;
}

void sGUIExt::callbackExchangeItemReq(void* param) {
    MoveItemUIDFromToVec& list = mSendItemParam.mTmpItemList.getItemList();
    list.deleteAll(true);
    if (param == nullptr) {
        clrItemCBF(ITEMCBF_MOVE);
        return;
    }
    s32 err_code = static_cast<sItemManager::stRequest*>(param)->getErrCode();
    if (err_code < 0) {
        requestAnnounce(getMsgFromIdxInfo(getMsgSystemLog(), 142), 1, nullptr, nullptr, 0, 0, true);
        sChat::getInstance()->addMessage(getMsgFromIdxInfo(getMsgSystemLog(), 142), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(SETYPE_CMN, 231);
    clrItemCBF(ITEMCBF_EXCHANGE);
}

sItemManager::stRequest* sGUIExt::reqMoveItemFromUI(sItemManager::cItemBag* pItemBag, nItem::E_STORAGE_TYPE from, nItem::E_STORAGE_TYPE to, MT_CTSTR UID, u32 uNum, s32 uTargetSlotNo) {
    sItemManager::stRequest* pReq = nullptr;
    if (pItemBag != nullptr) {
        lock();
        mMoveItemVec.deleteAll(18446744073709551615ULL);
        CDataMoveItemUIDFromTo* pObj = new (16u) CDataMoveItemUIDFromTo();
        pObj->m_wstrUID = UID;
        pObj->m_unNum = uNum;
        pObj->m_ucSrcStorageType = static_cast<u8>(from);
        pObj->m_ucDstStorageType = static_cast<u8>(to);
        if (uTargetSlotNo >= 0) {
            pObj->m_usSlotNo = static_cast<u16>(uTargetSlotNo);
        }
        mMoveItemVec.add(pObj);
        pReq = pItemBag->moveItemsReq(
            sItemManager::getInstance()->getItemBagGroupeType(static_cast<nCharacterData::ITEM_BAG_TYPE>(pItemBag->getTargetNo())),
            mMoveItemVec,
            &sGUIExt::callbackMoveItemReq,
            this);
        orItemCBF(ITEMCBF_MOVE);
        unlock();
    }
    return pReq;
}

void sGUIExt::callbackMoveItemReq(void* param) {
    if (param != nullptr) {
        s32 err_code = static_cast<sItemManager::stRequest*>(param)->getErrCode();
        if (err_code < 0) {
            requestAnnounce(getMsgFromIdxInfo(getMsgSystemLog(), 142), 1, nullptr, nullptr, 0, 0, true);
            sChat::getInstance()->addMessage(getMsgFromIdxInfo(getMsgSystemLog(), 142), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(SETYPE_CMN, 231);
    }
    clrItemCBF(ITEMCBF_MOVE);
}

sItemManager::stRequest* sGUIExt::reqMoveItemsFromUI(sItemManager::cItemBag* pItemBag, nItem::E_STORAGE_TYPE uBaseNo, MoveItemUIDFromToVec& itemArray) {
    if (pItemBag == nullptr) {
        return nullptr;
    }
    sItemManager::stRequest* pReq = nullptr;
    lock();
    pReq = pItemBag->moveItemsReq(uBaseNo, itemArray, &sGUIExt::callbackMoveItemReq, this);
    orItemCBF(ITEMCBF_MOVE);
    unlock();
    return pReq;
}

sGUIExt::stGatheringData* sGUIExt::getGatheringData(MtObject* pWho) {
    stGatheringData* ret = nullptr;
    lock();
    for (s32 i = 0; i < 4; i++) {
        stGatheringData& data = mGatheringDataArray[i];
        if (data.mUse && data.mpWho == pWho) {
            ret = &data;
            break;
        }
    }
    if (ret == nullptr) {
        for (s32 i = 0; i < 4; i++) {
            stGatheringData& data = mGatheringDataArray[i];
            if (!data.mUse) {
                data.mUse = true;
                data.mpWho = pWho;
                ret = &data;
                break;
            }
        }
    }
    unlock();
    return ret;
}

void sGUIExt::releaseGatheringData(MtObject* pWho) {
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

sItemManager::stRequest* sGUIExt::reqGetItemFromPickUI(u32 type, sItemManager::cItemBag* pItemBag, sGUIExt::stGatheringData* pData) {
    if (pItemBag == nullptr || pData == nullptr) {
        return nullptr;
    }
    sItemManager::stRequest* pReq = nullptr;
    lock();
    sItemManager::cItemBag::cGatheringItemData& statusData = pData->mGatherData;
    GatheringItemGetRequestVec& list = pData->mOmSendList;
    switch (type) {
    case uGUIPick01::PICK_TYPE_GATHER:
        pReq = pItemBag->addGatheringItemsReq(statusData, list, &sGUIExt::callbackGetItemFromOmReq, this);
        break;
    case uGUIPick01::PICK_TYPE_DROP:
        pReq = pItemBag->addDropItemsReq(statusData, list, &sGUIExt::callbackGetItemFromOmReq, this);
        break;
    case uGUIPick01::PICK_TYPE_PAWN:
        pReq = pItemBag->addPawnExpeditionRewardDropItemsReq(statusData, list, &sGUIExt::callbackGetItemFromOmReq, this);
        break;
    }
    if (pReq != nullptr) {
        orItemCBF(ITEMCBF_GET);
    }
    unlock();
    return pReq;
}

void sGUIExt::callbackGetItemFromOmReq(void* param) {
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

void sGUIExt::useItemReflection(rItemList::rParam* pParam, bool* isBsRecover, bool isPawn) {
    enum {
        CONDITION_NONE = 0,
        CONDITION_GOOD = 1,
        CONDITION_BAD = 2,
    };
    typedef union {
        u32 u32Type;
    } CONDITION_TYPE;
    typedef struct {
        CONDITION_TYPE mConditionType;
        u8 mStatus;
    } ITEM_KIND_TO_CONDITION;
    static const ITEM_KIND_TO_CONDITION condition_tbl[59] = {
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0x1001}, CONDITION_BAD},
        {{0x1002}, CONDITION_BAD},
        {{0x1003}, CONDITION_BAD},
        {{0x1004}, CONDITION_BAD},
        {{0x1005}, CONDITION_BAD},
        {{0x1006}, CONDITION_BAD},
        {{0x1007}, CONDITION_BAD},
        {{0x1009}, CONDITION_BAD},
        {{0x100a}, CONDITION_BAD},
        {{0x100b}, CONDITION_BAD},
        {{0x100c}, CONDITION_BAD},
        {{0x100d}, CONDITION_BAD},
        {{0x1011}, CONDITION_BAD},
        {{0x1012}, CONDITION_BAD},
        {{0x1013}, CONDITION_BAD},
        {{0x1014}, CONDITION_BAD},
        {{0x1015}, CONDITION_BAD},
        {{0x1016}, CONDITION_BAD},
        {{0x1017}, CONDITION_BAD},
        {{0x1018}, CONDITION_BAD},
        {{0x1019}, CONDITION_BAD},
        {{1}, CONDITION_GOOD},
        {{2}, CONDITION_GOOD},
        {{3}, CONDITION_GOOD},
        {{4}, CONDITION_GOOD},
        {{5}, CONDITION_GOOD},
        {{6}, CONDITION_GOOD},
        {{7}, CONDITION_GOOD},
        {{18}, CONDITION_GOOD},
        {{19}, CONDITION_GOOD},
        {{0x1010}, CONDITION_BAD},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0x100e}, CONDITION_BAD},
        {{0}, CONDITION_NONE},
        {{26}, CONDITION_GOOD},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
        {{0}, CONDITION_NONE},
    };
    u32 index = pParam->getKindType();
    if (static_cast<s32>(index) >= rItemList::rParam::GOLD_CHANGE) {
        index -= rItemList::rParam::GOLD_CHANGE - (rItemList::rParam::LANTERN_ON + 1);
    }
    if (index < 59) {
        uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
        switch (condition_tbl[index].mStatus) {
        case CONDITION_BAD:
            if (pPlayer != nullptr && !isPawn) {
                pPlayer->recoverAbnormalCondition(condition_tbl[index].mConditionType.u32Type);
            }
            callbackUseItemReqSubPawnRecoverOCD(condition_tbl[index].mConditionType.u32Type, pParam->getKindType());
            *isBsRecover = true;
            break;
        case CONDITION_GOOD:
            if (pPlayer != nullptr && !isPawn) {
                pPlayer->catchAbnormalCondition(condition_tbl[index].mConditionType.u32Type, pParam->getKindParam(), nObjCondition::OCD_REASON_NONE, -1.0f, true, nObjCondition::IMMUNE_BOOST_LV_INVALID);
            }
            callbackUseItemReqSubPawnCatchOCD(condition_tbl[index].mConditionType.u32Type, pParam->getKindType(), pParam->getKindParam());
            break;
        }
    }
}

void sGUIExt::callbackUseItemReqSubPawnRecoverOCD(u32 ocd, u32 itemKindType) {
    u32 cur = 0;
    uHuman* p_pawn = sPlayerManager::getInstance()->getMyPawn(cur, 0);
    while (p_pawn != nullptr) {
        if (sPlayerManager::getInstance()->isItemSeal(p_pawn)) {
            p_pawn = sPlayerManager::getInstance()->getMyPawn(cur, 0);
            continue;
        }
        bool isNoEffect = false;
        if (ocd == nObjCondition::OCD_BAD_STONE || ocd == nObjCondition::OCD_BAD_GOLD) {
            isNoEffect = p_pawn->isDead();
        }
        if (!isNoEffect) {
            p_pawn->recoverAbnormalCondition(ocd);
        }
        cpPawnThink* p_pt = p_pawn->getPawnThinkPtr();
        if (p_pt != nullptr) {
            p_pt->reqPawnTalkSituationItemUse(itemKindType);
        }
        p_pawn = sPlayerManager::getInstance()->getMyPawn(cur, 0);
    }
}

void sGUIExt::callbackUseItemReqSubPawnCatchOCD(u32 ocd, u32 itemKindType, f32 itemKindParam) {
    u32 cur = 0;
    uHuman* p_pawn = sPlayerManager::getInstance()->getMyPawn(cur, 0);
    while (p_pawn != nullptr) {
        if (sPlayerManager::getInstance()->isItemSeal(p_pawn)) {
            p_pawn = sPlayerManager::getInstance()->getMyPawn(cur, 0);
            continue;
        }
        if (ocd != 0x3003) {
            p_pawn->catchAbnormalCondition(ocd, itemKindParam, nObjCondition::OCD_REASON_NONE, -1.0f, true, nObjCondition::IMMUNE_BOOST_LV_INVALID);
        }
        cpPawnThink* p_pt = p_pawn->getPawnThinkPtr();
        if (p_pt != nullptr) {
            p_pt->reqPawnTalkSituationItemUse(itemKindType);
        }
        p_pawn = sPlayerManager::getInstance()->getMyPawn(cur, 0);
    }
}

void sGUIExt::generateDamageUI(u8 uType, s32 sValue, f32 fRate, u32 uDmgF, const MtVector3* vPos) {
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

void sGUIExt::requestAnnounce(MT_CTSTR pMsg, u32 color_type, MT_CTSTR pAnalyzerMsg0, MT_CTSTR pAnalyzerMsg1, u32 AnalyzerNum0, u32 AnalyzerNum1, bool isAnalyze) {
    if (pMsg == nullptr || pMsg[0] == 0) {
        return;
    }
    
    lock();
    
    bool isAdd = true;
    cAnnounceQueue* pNewAnnounce = nullptr;
    
    if (mpGUIAnnounce != nullptr && mpGUIAnnounce->checkSameMsg(pMsg, pAnalyzerMsg0, pAnalyzerMsg1, AnalyzerNum0, AnalyzerNum1)) {
        isAdd = false;
    }
    if (isAdd) {
        for (u32 i = 0; i < ANNOUNCE_STACK_NUM; i++) {
            if (mAnnounceList[i].mIsUse && mAnnounceList[i].checkSameMsg(pMsg, pAnalyzerMsg0, pAnalyzerMsg1, AnalyzerNum0, AnalyzerNum1)) {
                isAdd = false;
                break;
            }
        }
    }
    
    if (isAdd) {
        for (u32 i = 0; i < ANNOUNCE_STACK_NUM; i++) {
            if (!mAnnounceList[i].mIsUse) {
                pNewAnnounce = &mAnnounceList[i];
                break;
            }
        }
        if (pNewAnnounce == nullptr) {
            pNewAnnounce = mpAnnounceListHead;
            if (pNewAnnounce != nullptr) {
                mpAnnounceListHead = pNewAnnounce->mpNext;
            }
        }
        if (pNewAnnounce != nullptr) {
            pNewAnnounce->mMsg = pMsg;
            pNewAnnounce->mAnalyzerMsg[0] = pAnalyzerMsg0 != nullptr ? pAnalyzerMsg0 : "";
            pNewAnnounce->mAnalyzerMsg[1] = pAnalyzerMsg1 != nullptr ? pAnalyzerMsg1 : "";
            pNewAnnounce->mAnalyzerNum[0] = AnalyzerNum0;
            pNewAnnounce->mAnalyzerNum[1] = AnalyzerNum1;
            pNewAnnounce->mIsUse = true;
            pNewAnnounce->mIsAnalyze = isAnalyze;
            pNewAnnounce->mColorType = color_type;
            pNewAnnounce->mpNext = nullptr;
        }
        if (mpAnnounceListHead != nullptr) {
            cAnnounceQueue* pCurrent = mpAnnounceListHead;
            while (pCurrent->mpNext != nullptr) {
                pCurrent = pCurrent->mpNext;
            }
            pCurrent->mpNext = pNewAnnounce;
        } else {
            mpAnnounceListHead = pNewAnnounce;
        }
    }
    unlock();
}

void sGUIExt::callbackRewardReceive(void* param) {
    if (param != nullptr) {
        sItemManager::stRequest* pParam = static_cast<sItemManager::stRequest*>(param);
        if (pParam->mErrCode <= -1) {
            rGUIMessage* t0 = getMsgSystemLog();
            if (t0 != nullptr) {
                const rGUIMessage::INDEX* t1 = t0->getIndex(142u);
                if (t1 != nullptr) {
                    requestAnnounce(t0->getMessage(t1->index), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                } else {
                    requestAnnounce("", 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                }
            } else {
                requestAnnounce("", 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            }
            sChat* t2 = sChat::getInstance();
            rGUIMessage* t3 = getMsgSystemLog();
            if (t3 != nullptr) {
                const rGUIMessage::INDEX* t4 = t3->getIndex(142u);
                if (t4 != nullptr) {
                    t2->addMessage(t3->getMessage(t4->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                } else {
                    t2->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
            } else {
                t2->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
            }
        }
    }
    mItemCBF = mItemCBF & 0xFFFFFEFFu;
}

void sGUIExt::callbackSuppliesReceive(void* param) {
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

void sGUIExt::setChangeEquipParam(u32 slot, cItemParam* pParam) {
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

void sGUIExt::callbackEquipChange(void* param) {
    sGUIExt* t1 = static_cast<sGUIExt*>(sGUI::getInstance());
    
    if (t1->mpEquipList != nullptr) {
        delete t1->mpEquipList;
        t1->mpEquipList = nullptr;
    }
    
    memset(static_cast<void*>(t1->mChangeEquip), 0, sizeof(t1->mChangeEquip));
}

u32 sGUIExt::getEquipSlotTableIndexFromEquipSlotType(u32 equip_slot_type) {
    switch (equip_slot_type - 1u) {
        case 0:
        {
            return 0;
        }
        case 1:
        {
            return 9;
        }
        case 2:
        {
            return 1;
        }
        case 3:
        {
            return 2;
        }
        case 4:
        {
            return 5;
        }
        case 5:
        {
            return 3;
        }
        case 6:
        {
            return 4;
        }
        case 7:
        {
            return 6;
        }
        case 8:
        {
            return 7;
        }
        case 9:
        {
            return 12;
        }
        case 10:
        {
            return 13;
        }
        case 11:
        {
            return 14;
        }
        case 12:
        {
            return 15;
        }
        case 13:
        {
            return 16;
        }
        case 14:
        {
            return 8;
        }
        case 16:
        {
            return 10;
        }
        case 17:
        {
            return 11;
        }
        default:
        {
            return 17;
        }
    }
}

void sGUIExt::callbackJobChange(void* param) {
    static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF = static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF & 0xFFFFFBFFu;
}

u32 sGUIExt::requestGetJobChangeList(bool isForceUpdate) {
    if (!isForceUpdate) {
        const JobChangeInfoVec& t0 = mNetMgr.getJobChangeList();
        const u32 t2 = t0.mLength;
        if (t2 == 0) {
            bool t3 = mThreadSafe;
            bool t4 = cSystem::mJobSafe;
            if (t3 || t4) {
                if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                    abort();
                }
                bool t6 = mThreadSafe;
                mNetMgr.mReqData[10].IsRequest = true;
                mNetMgr.mIsComplete = false;
                bool t7 = cSystem::mJobSafe;
                if (t6 || t7) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return 10;
            } else {
                mNetMgr.mReqData[10].IsRequest = true;
                mNetMgr.mIsComplete = false;
                bool t7 = cSystem::mJobSafe;
                if (t3 || t7) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return 10;
            }
        } else {
            return 0;
        }
    } else {
        bool t3 = mThreadSafe;
        bool t4 = cSystem::mJobSafe;
        if (t3 || t4) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
            bool t6 = mThreadSafe;
            mNetMgr.mReqData[10].IsRequest = true;
            mNetMgr.mIsComplete = false;
            bool t7 = cSystem::mJobSafe;
            if (t6 || t7) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return 10;
        } else {
            mNetMgr.mReqData[10].IsRequest = true;
            mNetMgr.mIsComplete = false;
            bool t7 = cSystem::mJobSafe;
            if (t3 || t7) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return 10;
        }
    }
}

const JobChangeInfoVec& sGUIExt::getJobChangeList(u32 pawn_id) {
    if (pawn_id != 0) {
        const PawnJobChangeInfoVec& list = mNetMgr.getPawnJobChangeList();
        for (u32 i = 0; i < list.length(); i++) {
            CDataPawnJobChangeInfo* pInfo = list[i];
            if (pInfo != nullptr && pInfo->m_unPawnId == pawn_id) {
                return pInfo->m_JobChangeInfoList;
            }
        }
    }
    return mNetMgr.getJobChangeList();
}

u32 sGUIExt::requestGetCustomSkillParam(u32 job_id, bool isForceUpdate) {
    if (!mNetMgr.isReleasedJob(job_id)) {
        return 0;
    }
    if (!isForceUpdate && isReceiveCustomSkillParam(job_id)) {
        return 0;
    }
    lock();
    mNetMgr.setRequestBit(1, 1u << job_id);
    unlock();
    return 1;
}

u32 sGUIExt::requestGetAbilityParam(u32 job_id, bool isForceUpdate) {
    if (job_id != 0 && !mNetMgr.isReleasedJob(job_id)) {
        return 0;
    }
    if (!isForceUpdate && ((mNetMgr.mData.ReceiveAbilityParam >> (job_id & 31u)) & 1u)) {
        return 0;
    }
    lock();
    if (job_id != 0) {
        mNetMgr.setRequestBit(2, 1u << (job_id & 31u));
        unlock();
    } else {
        mNetMgr.setRequestBit(2, 2048);
        unlock();
    }
    return 2;
}

u32 sGUIExt::requestGetLearnedCustomSkill(bool isForceUpdate) {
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
    if (mNetMgr.isReleasedJob(job_id)) {
        if ((mNetMgr.mData.ReceiveSetCustomSkill & (1u << job_id)) && !isForceUpdate) {
            return 0;
        }
        lock();
        mNetMgr.setRequestBit(6, 1u << job_id);
        unlock();
        return 6;
    }
    return 0;
}

u32 sGUIExt::requestGetSetAbility(bool isForceUpdate) {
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

void sGUIExt::checkPawnSkillReceiveId(u32 pawn_id) {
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

u32 sGUIExt::requestGetPawnLearnedNormalSkill(u32 pawn_id, bool isForceUpdate) {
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
    checkPawnSkillReceiveId(pawn_id);
    if ((mNetMgr.mData.ReceivePawnSetCustomSkill & (1u << job_id)) && !isForceUpdate) {
        return 0;
    }
    lock();
    mNetMgr.setRequestParam(cGUIExtNetMgr::REQ_PAWN_SET_CUSTOM_SKILL, pawn_id);
    mNetMgr.setRequestBit(cGUIExtNetMgr::REQ_PAWN_SET_CUSTOM_SKILL, 1u << job_id);
    unlock();
    return cGUIExtNetMgr::REQ_PAWN_SET_CUSTOM_SKILL;
}

u32 sGUIExt::requestGetPawnSetAbility(u32 pawn_id, bool isForceUpdate) {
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

u32 sGUIExt::requestSaveArisenCardData(const CDataArisenProfile& Profile) {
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

const JobChangeInfoVec& sGUIExt::getJobReleaseList(u32 pawn_id) {
    // workaround
    extern const JobChangeInfoVec dummy_job_change_info_vec __asm__("_ZL25dummy_job_change_info_vec");
    if (pawn_id == 0) {
        return mNetMgr.getJobReleaseList();
    }
    const PawnJobChangeInfoVec& list = mNetMgr.getPawnJobChangeList();
    for (u32 i = 0; i < list.length(); i++) {
        const CDataPawnJobChangeInfo* pInfo = list[i];
        if (pInfo != nullptr && pInfo->m_unPawnId == pawn_id) {
            return pInfo->m_JobReleaseInfoList;
        }
    }
    return dummy_job_change_info_vec;
}

__attribute__((weak)) void sGUIExt::getMargeJobChangeList(u32 pawn_id, JobChangeInfoVec& out) {
    DDON_STUB("sGUIExt::getMargeJobChangeList")
    /* stub */
}

bool sGUIExt::isPawnDisableAbility(u32 abilityId) {
    for (u32 i = 0; i < cGUIExtNetMgr::PawnDisableAbilityMax; i++) {
        if (mNetMgr.mData.PawnDisableAbility[i] == abilityId) {
            return true;
        }
    }
    return false;
}

u32 sGUIExt::requestPawnContext(u32 pawn_id, cContextInstHm* pRecvContext) {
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

void sGUIExt::setRecvPawnData(const cCharacterData::stPawnData& pawn_data) {
    lock();
    if (mPawnContextId != 0 && mpPawnContext != nullptr) {
        sGame::getInstance()->setContextPawn(pawn_data, *mpPawnContext, 1, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), mPawnContextId, true);
        mPawnContextId = 0;
        mpPawnContext = nullptr;
    }
    unlock();
}

void sGUIExt::clearRequestPawnContext() {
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

bool sGUIExt::isLearnedNormalSkill(const NormalSkillParamVec& list, u32 job_id, u32 index) {
    if (list.mLength != 0) {
        u32 i = 0;
        do {
            const CDataNormalSkillParam* pParam = static_cast<const CDataNormalSkillParam*>(list.mpArray[i]);
            if (pParam != nullptr) {
                if (pParam->m_ucJob == job_id) {
                    if (pParam->m_unIndex == index) {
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
    if (lv == 0) {
        return nullptr;
    }
    if (list.mLength == 0) {
        return nullptr;
    }
    u32 i = 0;
    do {
        const CSkillLevelParam* pParam = static_cast<const CSkillLevelParam*>(list.mpArray[i]);
        if (pParam != nullptr) {
            if (pParam->m_bIsRelease) {
                if (pParam->m_ucLv == lv) {
                    return pParam;
                }
            }
        }
        i += 1u;
    } while (i < list.mLength);
    return nullptr;
}

void sGUIExt::initJobOrbTreeInfo(const MtTypedArray<CDataJobOrbTreeStatus>& list) {
    for (u32 i = 0; i < 10; i++) {
        mJobOrbTreeInfoList[i] = CJobOrbTreeStatus();
    }
    for (u32 i = 0; i < list.length() && i < 10; i++) {
        const CDataJobOrbTreeStatus* pList = list[i];
        if (pList != nullptr) {
            mJobOrbTreeInfoList[i] = *pList;
        }
    }
}

const CJobOrbTreeStatus* sGUIExt::getJobOrbTreeInfo(u8 job_id) {
    for (u32 i = 0; i < 10; i++) {
        const CJobOrbTreeStatus& info = mJobOrbTreeInfoList[i];
        if (info.m_ucJobID == job_id) {
            return &info;
        }
    }
    return nullptr;
}

void sGUIExt::setJobOrbTreeInfo(const CJobOrbTreeStatus& in_info) {
    u8 v0_1 = in_info.m_ucJobID;
    unsigned int i0_0 = 0;
    for (u8* v0_3 = &mJobOrbTreeInfoList[0].m_ucJobID; i0_0 <= 9u; i0_0 += 1u, v0_3 += 16) {
        if ((*v0_3) == v0_1) {
            [](unsigned long v, void* p) { typedef unsigned long t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&in_info) + 8), &(*v0_3));
            return;
        }
    }
}

bool sGUIExt::isBattle() {
    return sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE;
}

bool sGUIExt::isPartyLarge() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true);
}

bool sGUIExt::isEnableRimWarp(bool isPermitLargeParty) {
    if (isPermitLargeParty) {
        if (!static_cast<sAreaExt*>(sArea::getInstance())->isLobby() || sGame::getInstance()->getLandId() != 1) {
            isPermitLargeParty = false;
        }
    }
    if (isBattle()) {
        return false;
    }
    if (!isPermitLargeParty && isPartyLarge()) {
        return false;
    }
    if (sFlag::getInstance()->chkFlag_SystemFix(2)) {
        return false;
    }
    return !sQuestManagerExt::getInstance()->getPRTMgr()->getReady();
}

bool sGUIExt::isEnableRimWarpDecide(bool isPermitLargeParty) {
    if (sFlag::getInstance()->chkFlag_SystemFix(9)) {
        return false;
    }
    if (isPermitLargeParty) {
        if (!static_cast<sAreaExt*>(sArea::getInstance())->isLobby() || sGame::getInstance()->getLandId() != 1) {
            isPermitLargeParty = false;
        }
    }
    if (sArea::getInstance()->getArea(2) == nullptr || !static_cast<aStage*>(sArea::getInstance()->getArea(2))->isEnableStageJump(isPermitLargeParty)) {
        return false;
    }
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer == nullptr || !pPlayer->isCanSetEmotion()) {
        return false;
    }
    return true;
}

rTexture* sGUIExt::getCaplinkIcon(u32 index) {
    cAutoCriticalSection(this);
    const sCaplinkManager::cIconUrl* pIconUrl = sCaplinkManager::getInstance()->getIconUrlFromIndex(index);
    if (pIconUrl == nullptr) {
        return nullptr;
    }
    
    bool isFind = true;
    for (u32 i = 0; i < mCaplinkIcon.length(); i++) {
        cTexturePNG* pTex = mCaplinkIcon[i];
        if (pTex != nullptr && pTex->getId() == pIconUrl->mId) {
            if (pTex->getTexture() != nullptr) {
                return pTex->getTexture();
            }
            isFind = false;
            break;
        }
    }
    
    MT_CTSTR url = pIconUrl->getUrl();
    sCaplinkManager::getInstance()->loadProfIcon(pIconUrl->mId, url);
    if (isFind) {
        cTexturePNG* pTex = new (16u) cTexturePNG;
        pTex->setURL(url, pIconUrl->mId);
        mCaplinkIcon.add(pTex);
    }
    return nullptr;
}

void sGUIExt::setCaplinkIcon(void* ppng, size_t size, s32 id) {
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

__attribute__((weak)) void sGUIExt::replaceSameWord(sGUIExt::cReplaceWardMap* pReplaceWardMapArray, u32 arraySize) {
    DDON_STUB("sGUIExt::replaceSameWord")
    /* stub */
}

bool sGUIExt::isHighResolution() {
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

void sGUIExt::resetNgward(nGUIExt::NG_WORD_TYPE type) {
    if (mNgWordArray[type].mLength == 0) {
        if (mNgWordArray[type].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNgWordArray[type].mpArray));
        }
        mNgWordArray[type].mpArray = nullptr;
        mNgWordArray[type].mBufsiz = 0;
        mNgWordArray[type].mLength = 0;
        return;
    } else {
        u32 v0_0 = mNgWordArray[type].mLength;
        unsigned int i0_8 = 0;
        unsigned int v1_0;
        unsigned int i1_7;
        u32 v2_0;
        u32 v4_0;
        for (;;) {
            cNgWard* pNgWard = static_cast<cNgWard*>(mNgWordArray[type].getBuffer()[static_cast<int>(i0_8)]);
            if (pNgWard == nullptr) {
                v4_0 = v0_0;
            } else {
                if (pNgWard->mLength != 0) {
                    v1_0 = pNgWard->mLength;
                    i1_7 = 0;
                    for (;;) {
                        if (pNgWard->mpArray[i1_7] == nullptr) {
                            v2_0 = v1_0;
                        } else {
                            delete pNgWard->mpArray[i1_7];
                            v2_0 = pNgWard->mLength;
                        }
                        if ((i1_7 + 1u) < v2_0) {
                            v1_0 = v2_0;
                            i1_7 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                if (pNgWard->mpArray != nullptr) {
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(pNgWard->mpArray));
                }
                pNgWard->mpArray = nullptr;
                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pNgWard) + 8) = 0;
                v4_0 = mNgWordArray[type].mLength;
            }
            if ((i0_8 + 1u) < v4_0) {
                v0_0 = v4_0;
                i0_8 += 1u;
            } else {
                break;
            }
        }
        if (v4_0 == 0) {
            if (mNgWordArray[type].mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNgWordArray[type].mpArray));
            }
            mNgWordArray[type].mpArray = nullptr;
            mNgWordArray[type].mBufsiz = 0;
            mNgWordArray[type].mLength = 0;
            return;
        } else {
            u32 v6_0 = v4_0;
            unsigned int i6_3 = 0;
            u32 v7_0;
            for (;;) {
                if (mNgWordArray[type].mpArray[i6_3] == nullptr) {
                    v7_0 = v6_0;
                } else {
                    delete mNgWordArray[type].mpArray[i6_3];
                    v7_0 = mNgWordArray[type].mLength;
                }
                if ((i6_3 + 1u) < v7_0) {
                    v6_0 = v7_0;
                    i6_3 += 1u;
                } else {
                    break;
                }
            }
            if (mNgWordArray[type].mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNgWordArray[type].mpArray));
            }
            mNgWordArray[type].mpArray = nullptr;
            mNgWordArray[type].mBufsiz = 0;
            mNgWordArray[type].mLength = 0;
            return;
        }
    }
}

void sGUIExt::setSameWordMap(rGUIMessage* pRes, bool isReset) {
    if (pRes == nullptr) {
        return;
    }
    if (isReset) {
        resetSameWordMap();
    }
    u32 messageNum = pRes->getMessageNum();
    s32 minLengthIndex = -1;
    u32 minLength = 100;
    for (u32 index = 0; index < messageNum; index++) {
        MT_CTSTR pMsgChk = pRes->getMessage(index);
        if (pMsgChk == nullptr) {
            continue;
        }
        u32 msgLenUTF8 = MtCharset::lengthUTF8(pMsgChk, -1);
        if (msgLenUTF8 < minLength) {
            minLength = msgLenUTF8;
            minLengthIndex = index;
        }
    }
    if (minLengthIndex < 0) {
        return;
    }
    for (u32 index = 0; index < messageNum; index++) {
        if (index == minLengthIndex) {
            continue;
        }
        MT_CTSTR srcStr = pRes->getMessage(index);
        MT_CTSTR dstStr = pRes->getMessage(minLengthIndex);
        if (srcStr == nullptr || dstStr == nullptr) {
            continue;
        }
        if (isRegistedReplaceWard2(srcStr)) {
            continue;
        }
        cSameWardInfo* pMap = new (16u) cSameWardInfo();
        if (pMap == nullptr) {
            continue;
        }
        pMap->setWardMap(srcStr, dstStr);
        mSameWardInfoArray.add(pMap);
    }
}

bool sGUIExt::isRegistedReplaceWard2(MT_CTSTR str) const {
    u32 msgLenUTF8 = MtCharset::lengthUTF8(str, -1);
    u32 length = mSameWardInfoArray.length();
    for (u32 i = 0; i < length; ++i) {
        const cSameWardInfo* pSameWardInfo = mSameWardInfoArray[i];
        if (pSameWardInfo == nullptr) {
            continue;
        }
        if (msgLenUTF8 == pSameWardInfo->mSrcLenUTF8) {
            bool isDiff = false;
            for (u32 i = 0; i < msgLenUTF8; ++i) {
                const cWardInfo* pInfo = pSameWardInfo->mSrcWardInfo[i];
                if (pInfo == nullptr) {
                    isDiff = true;
                    continue;
                }
                MT_CHAR tempChar[8];
                MtCharset::getCharUTF8(tempChar, str, i);
                if (MtString::compare(tempChar, pInfo->mChar, pInfo->mCharLen) != 0) {
                    isDiff = true;
                    break;
                }
            }
            if (!isDiff) {
                return true;
            }
        }
        if (msgLenUTF8 == pSameWardInfo->mDstLenUTF8) {
            bool isDiff = false;
            for (u32 i = 0; i < msgLenUTF8; ++i) {
                const cWardInfo* pInfo = pSameWardInfo->mDstWardInfo[i];
                if (pInfo == nullptr) {
                    isDiff = true;
                    continue;
                }
                MT_CHAR tempChar[8];
                MtCharset::getCharUTF8(tempChar, str, i);
                if (MtString::compare(tempChar, pInfo->mChar, pInfo->mCharLen) != 0) {
                    isDiff = true;
                    break;
                }
            }
            if (!isDiff) {
                return true;
            }
        }
    }
    return false;
}

void sGUIExt::cSameWardInfo::setWardMap(MT_CTSTR srcStr, MT_CTSTR dstStr) {
    u32 srcLenUTF8 = MtCharset::lengthUTF8(srcStr, -1);
    u32 dstLenUTF8 = MtCharset::lengthUTF8(dstStr, -1);
    mSrcLenUTF8 = srcLenUTF8;
    mDstLenUTF8 = dstLenUTF8;
    if (dstLenUTF8 <= srcLenUTF8) {
        for (u32 i = 0; i < srcLenUTF8; i++) {
            MT_CHAR srcChar[8];
            u32 srcCharNum = MtCharset::getCharUTF8(srcChar, srcStr, i);
            MT_CHAR dstChar[8];
            u32 dstCharNum = 0;
            if (i < dstLenUTF8) {
                dstCharNum = MtCharset::getCharUTF8(dstChar, dstStr, i);
            } else {
                dstChar[0] = '\0';
            }
            cWardInfo* pSrcWardInfo = new (16u) cWardInfo;
            cWardInfo* pDstWardInfo = new (16u) cWardInfo;
            if (pSrcWardInfo && pDstWardInfo) {
                pSrcWardInfo->mCharLen = srcCharNum;
                pDstWardInfo->mCharLen = dstCharNum;
                MtString::copy(pSrcWardInfo->mChar, srcChar, srcCharNum + 1);
                MtString::copy(pDstWardInfo->mChar, dstChar, dstCharNum + 1);
                mSrcWardInfo.add(pSrcWardInfo);
                mDstWardInfo.add(pDstWardInfo);
            } else {
                delete pSrcWardInfo;
                delete pDstWardInfo;
            }
        }
    }
}

__attribute__((weak)) u32 sGUIExt::checkEditNameFlag(MT_CTSTR Name, nCharacterEdit::EDIT_NAME_TYPE nameType, nGUIExt::CHARA_EDIT editType) const {
    DDON_STUB("sGUIExt::checkEditNameFlag")
    return {};
}

nCharacterEdit::EDIT_NAME_CHECK sGUIExt::checkEditNameType(MT_CTSTR FirstName, MT_CTSTR LastName, nGUIExt::CHARA_EDIT editType) const {
    u32 t0 = static_cast<sGUIExt*>(sGUI::getInstance())->checkEditNameFlag(FirstName, nCharacterEdit::EDIT_NAME_FIRST, editType);
    if (editType == nGUIExt::CHARA_EDIT_PLAYER) {
        u32 t1 = static_cast<sGUIExt*>(sGUI::getInstance())->checkEditNameFlag(LastName, nCharacterEdit::EDIT_NAME_LAST, nGUIExt::CHARA_EDIT_PLAYER);
        if ((t0 & t1) != 1) {
            if (((t0 & t1) & 2u) == 0) {
                if (((t0 | t1) & 2u) == 0) {
                    if (((t0 | t1) & 4u) == 0) {
                        return static_cast<nCharacterEdit::EDIT_NAME_CHECK>(6u - (((t0 | t1) >> 3) & 1u));
                    } else {
                        return nCharacterEdit::NAME_CHECK_FORBIT_LENGTH;
                    }
                } else {
                    return nCharacterEdit::NAME_CHECK_NONE_EACH;
                }
            } else {
                return nCharacterEdit::NAME_CHECK_NONE_BOTH;
            }
        } else {
            return nCharacterEdit::NAME_CHECK_OK;
        }
    } else {
        if (t0 != 1) {
            if ((t0 & 2u) == 0) {
                if ((t0 & 4u) == 0) {
                    return static_cast<nCharacterEdit::EDIT_NAME_CHECK>(6u - ((t0 >> 3) & 1u));
                } else {
                    return nCharacterEdit::NAME_CHECK_FORBIT_LENGTH;
                }
            } else {
                return nCharacterEdit::NAME_CHECK_NONE_BOTH;
            }
        } else {
            return nCharacterEdit::NAME_CHECK_OK;
        }
    }
}

__attribute__((weak)) void sGUIExt::getTargetCursorOffsetFromResource(u32 type, u32 id, s32& out_jointNo, MtVector3& out_offset) {
    DDON_STUB("sGUIExt::getTargetCursorOffsetFromResource")
    /* stub */
}

void sGUIExt::getEnemyName(nGUIExt::StringEnemyName& nameDst, uCharacter* pEnemy) {
    if (pEnemy == nullptr) {
        return;
    }
    if (pEnemy->uDDOModel::mIsEnemy) {
        if (static_cast<uEnemy*>(pEnemy)->isErosionEnemy()) {
            if (pEnemy->isCtrlEnemy()) {
                uControlEnemy* const ctrl_enemy = static_cast<uControlEnemy*>(pEnemy->getCtrl());
                if (ctrl_enemy != nullptr) {
                    u32 t0 = ctrl_enemy->getErosionMode();
                    bool t1 = static_cast<uEnemy*>(pEnemy)->isErosionSmallEnemy();
                    getEnemyName(nameDst, pEnemy->getEnemyID(), pEnemy->getNamedNo(), static_cast<nErosionEnemyBase::EROSION_LEVEL>(t0), t1);
                } else {
                    bool t1 = static_cast<uEnemy*>(pEnemy)->isErosionSmallEnemy();
                    getEnemyName(nameDst, pEnemy->getEnemyID(), pEnemy->getNamedNo(), nErosionEnemyBase::EROSION_LEVEL_NONE, t1);
                }
            } else {
                bool t1 = static_cast<uEnemy*>(pEnemy)->isErosionSmallEnemy();
                getEnemyName(nameDst, pEnemy->getEnemyID(), pEnemy->getNamedNo(), nErosionEnemyBase::EROSION_LEVEL_NONE, t1);
            }
        } else {
            getEnemyName(nameDst, pEnemy->getEnemyID(), pEnemy->getNamedNo(), nErosionEnemyBase::EROSION_LEVEL_NONE, false);
        }
    } else {
        getEnemyName(nameDst, pEnemy->getEnemyID(), pEnemy->getNamedNo(), nErosionEnemyBase::EROSION_LEVEL_NONE, false);
    }
}

__attribute__((weak)) void sGUIExt::getEnemyName(nGUIExt::StringEnemyName& nameDst, u32 uEnemyId, u32 uEnemyNamedId, nErosionEnemyBase::EROSION_LEVEL erosionLevel, bool isErosionSmallEnemy) {
    MT_CTSTR default_name = "";
    rGUIMessage* const pMsgEnemy = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgEnemyName();
    if (pMsgEnemy != nullptr) {
        const s32 sMsgIdEnemyName = sSetManager::getInstance()->getEmNameMsgId(uEnemyId);
        if (sMsgIdEnemyName >= 0) {
            const MT_CTSTR msg = pMsgEnemy->getMessage(sMsgIdEnemyName);
            if (msg != nullptr) {
                default_name = msg;
            }
        }
    }
    getNamedEnemyName(nameDst, default_name, uEnemyNamedId);
    if (erosionLevel != nErosionEnemyBase::EROSION_LEVEL_NONE) {
        if (isErosionSmallEnemy) {
            nameDst += getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 106);
        } else {
            switch (erosionLevel) {
            case nErosionEnemyBase::EROSION_LEVEL_1:
                nameDst += getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 105);
                break;
            case nErosionEnemyBase::EROSION_LEVEL_2:
                nameDst += getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 106);
                break;
            case nErosionEnemyBase::EROSION_LEVEL_3:
                nameDst += getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 107);
                break;
            case nErosionEnemyBase::EROSION_LEVEL_4:
                nameDst += getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 123);
                break;
            }
        }
    }
}

void sGUIExt::getNamedEnemyName(nGUIExt::StringEnemyName& nameDst, MT_CTSTR pDefaultName, u32 uEnemyNamedId) {
    if (pDefaultName == nullptr) {
        return;
    }
    if (nameDst.ptr() == pDefaultName) {
        return;
    }
    MT_CTSTR named_msg = "";
    u32 named_type = cNamedParam::NAMED_TYPE_NONE;
    if (uEnemyNamedId != cNamedParam::NAMED_ID_NONE) {
        u32 named_msg_id = 0;
        if (sSetManager::getInstance()->getNamedMessage(uEnemyNamedId, named_type, named_msg_id) && named_type != cNamedParam::NAMED_TYPE_NONE) {
            rGUIMessage* const pMsgNamedEnemy = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgNamedEnemy();
            if (pMsgNamedEnemy != nullptr) {
                const MT_CTSTR msg = pMsgNamedEnemy->getMessage(named_msg_id);
                if (msg != nullptr) {
                    named_msg = msg;
                }
            }
        }
    }
    switch (named_type) {
    case cNamedParam::NAMED_TYPE_PREFIX:
        nameDst.format("%s%s", named_msg, pDefaultName);
        break;
    case cNamedParam::NAMED_TYPE_SUFFIX:
        nameDst.format("%s%s", pDefaultName, named_msg);
        break;
    case cNamedParam::NAMED_TYPE_REPLACE:
        nameDst = named_msg;
        break;
    default:
        nameDst = pDefaultName;
        break;
    }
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

MT_CTSTR sGUIExt::getMsgEmotionMessage(u32 CategoryId, u32 ResourceIdx) {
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

MT_CTSTR sGUIExt::getMsgProfileEmotionMessageFromIndex(u32 CategoryId, u32 MenuIdx) {
    u32 resid = getEmotionCheckedMsgIdCore(CategoryId, MenuIdx, true);
    if (resid != 0xFFFFFFFFu) {
        return getMsgEmotionMessage(CategoryId, resid);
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

u32 sGUIExt::getEmotionIdFromMenuIndex(u32 uCtgr, u32 uIndex) {
    if (mpTblMenuCommEmotion != nullptr) {
        u32 t0 = getEmotionCheckedMsgIdCore(uCtgr, uIndex, false);
        u32 t1 = mpTblMenuCommEmotion->getVoiceId(uCtgr, t0);
        if (((t1 <= 71u) ? t1 : 0xFFFFFFFFu) != 0xFFFFFFFFu) {
            if (t1 <= 71u) {
                return elf_tblEmotId_1bf3e00[(t1 <= 71u) ? t1 : 0xFFFFFFFFu];
            }
        }
        return 0;
    } else {
        return 0;
    }
}

u32 sGUIExt::getEmotionNo(u32 uCtgr, u32 uId, bool IsMan) {
    u32 uEmotionTblIdx = 0;
    uEmotionTblIdx = getEmotionIdx(uCtgr, uId);
    if (uEmotionTblIdx == 0xFFFFFFFFu) {
        return 0;
    }
    if (uEmotionTblIdx >= 72u) {
        return 0;
    }
    return getEmotionNo(uEmotionTblIdx, IsMan);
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

u32 sGUIExt::getEmotionCtgrMsgNum(u32 CategoryId) {
    return getEmotionCtgrMsgNumCore(CategoryId, false);
}

u32 sGUIExt::getEmotionCtgrMsgNumCore(u32 CategoryId, bool IsCheckRating) {
    if (mpTblMenuCommEmotion == nullptr || sGame::getInstance() == nullptr) {
        return 0;
    }
    u32 max = mpTblMenuCommEmotion->getMsgNum(CategoryId);
    u32 cnt = 0;
    for (u32 idx = 0; idx < max; idx++) {
        u32 voiceid = mpTblMenuCommEmotion->getVoiceId(CategoryId, idx);
        if (checkReleasedEmotionFromVoiceId(voiceid)) {
            cnt++;
        }
    }
    if (IsCheckRating) {
        u32 ratingnum = getRatingEmotionNum(CategoryId);
        if (cnt >= ratingnum) {
            cnt -= ratingnum;
        }
    }
    return cnt;
}

s32 sGUIExt::getProfileEmotionCtgrMsgNum(u32 CategoryId) {
    return static_cast<s32>(getEmotionCtgrMsgNumCore(CategoryId, true));
}

u32 sGUIExt::getEmotionCtgrNum() {
    if (mpTblMenuCommEmotion != nullptr) {
        return mpTblMenuCommEmotion->getCtgrNum();
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 sGUIExt::getEmotionCheckedMsgIdCore(u32 CategoryId, u32 MenuIdx, bool IsCheckRating) {
    DDON_STUB("sGUIExt::getEmotionCheckedMsgIdCore")
    return {};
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

sGUIExt::ANNOUNCE_TYPE sGUIExt::getReqTutorialAnnounceType() const {
    if (mIsReqTutorialAnnouce) {
        if (mpGUITutorialAnnounce != nullptr) {
            return mpGUITutorialAnnounce->getAnnounceType();
        }
    }
    return ANNOUNCE_TYPE_NONE;
}

void sGUIExt::bootupChat() {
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

void sGUIExt::cChat::bootup() {
    snprintf(mCh[0].mName, 16, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 91));
    mCh[0].mFilterBit = 0xFFFFFFFF;
    snprintf(mCh[1].mName, 16, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 92));
    mCh[1].mFilterBit = 0xC0018;
    if (sGame::getInstance() != nullptr) {
        cCharacterData* pData = &sGame::getInstance()->mCharData;
        for (u32 i = 0; i < 2; i++) {
            const nCharacterData::stChatCstmCh& cstmCh = pData->mCharData.mChatCstmCh[i];
            snprintf(mCh[i + 2].mName, 16, "%s", cstmCh.mName);
            mCh[i + 2].mFilterBit = cstmCh.mBit;
        }
    }
    setChatArea(sChat::CHAT_AREA_SAY);
}

void sGUIExt::finishChat() {
    lock();
    if (mChat.mpGUIChat != nullptr) {
        if (mChat.mpGUIChat->isEnable()) {
            mChat.mpGUIChat->finish();
        }
    }
    if (mChat.mpGUIChat != nullptr) {
        mChat.mpGUIChat->kill();
        mChat.mpGUIChat = nullptr;
    }
    unlock();
}

void sGUIExt::noticeChatLogReset() {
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
    if ((!isChatMenuUI() || isChatMenuUISubMenu()) && mChat.mpGUIChat != nullptr && mChat.mpGUIChat->isEnable()) {
        if (sChat::getInstance()->getTellCharacterId() != 0) {
            mChat.mpGUIChat->reqTellState();
            setChatArea(6);
        }
    }
}

void sGUIExt::reqChatNActive(bool bDispOff, bool bForbid) {
    uGUIChat* t0 = mChat.mpGUIChat;
    if (t0 == nullptr) {
        return;
    }
    if (t0->isEnable()) {
        t0->mReqNActive = static_cast<unsigned char>(bDispOff + 1);
        t0->mIsForbid = bForbid;
    }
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

void sGUIExt::setChatAlpha(f32 fAlpha) {
    if (mChat.getGUIChat() == nullptr) {
        return;
    }
    mChat.getGUIChat()->mAlpha = fAlpha;
}

MtRectF sGUIExt::getChatFormSize() const {
    MtRectF rect;
    if (mChat.mpGUIChat != nullptr && mChat.mpGUIChat->isEnable()) {
        rect = mChat.mpGUIChat->getFormSize();
    }
    return rect;
}

MtColor sGUIExt::getChatChFilterColor(u32 uType) {
    const MtVector4 color_scale = getChatChFilterColorScale(uType);
    const f32 t = 1.0f / 2.2f;
    const f32 s = 0.99f;
    const f32 r = pow(color_scale.x, t) * s;
    const f32 g = pow(color_scale.y, t) * s;
    const f32 b = pow(color_scale.z, t) * s;
    MtColorF color(r, g, b, color_scale.w);
    return MtColor(color);
}

bool sGUIExt::isSystemMsg() {
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg->isEnable()) {
            return mpGUISystemMsg->mResult != uGUIBase::RESULT_EXIT;
        }
    }
    return false;
}

bool sGUIExt::isActiveNumBox() {
    return mActiveNumBoxId != nullptr;
}

uGUIMap* sGUIExt::getFocusMap() {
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

void sGUIExt::setServerOption() {
    mServerOption.mIsDispHeadArmorPl = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispHeadArmorPl;
    mServerOption.mIsDispHeadArmorPawn = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispHeadArmorPawn;
    mServerOption.mIsDispLanternPl = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispLanternPl;
    mServerOption.mIsDispLanternPawn = sGame::getInstance()->mCharData.mCharData.mOption.mIsDispLanternPawn;
    mServerOption.mIsClanNtc = sGame::getInstance()->mCharData.isClanNtc();
}

void sGUIExt::createDamage() {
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

void sGUIExt::createShakeStick() {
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

void sGUIExt::requestAnnounceAnalyzeOff(MT_CTSTR pMsg, u32 color_type) {
    requestAnnounce(pMsg, color_type, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, false);
}

void sGUIExt::clearAnnounce() {
    for (u32 i = 0; i < 8; i++) {
        mAnnounceList[i].clear();
    }
    mpAnnounceListHead = nullptr;
    if (mpGUIAnnounce != nullptr) {
        mpGUIAnnounce->kill();
        mpGUIAnnounce = nullptr;
    }
}

__attribute__((weak)) void sGUIExt::requestInfomation(sGUIExt::INFO_FLAG flag, MT_CTSTR pAnalyzeMsg0, MT_CTSTR pAnalyzeMsg1) {
    DDON_STUB("sGUIExt::requestInfomation")
    /* stub */
}

void sGUIExt::createNoLeaderAnnounce(MT_CTSTR msg) {
    if (mpGUINoLeaderAnnounce == nullptr) {
        uGUIAnnounce* const gui_announce = new (16u) uGUIAnnounce;
        if (gui_announce != nullptr) {
            mpGUINoLeaderAnnounce = gui_announce;
            gui_announce->setType(uGUIAnnounce::TYPE_NO_LEADER);
            gui_announce->start(msg, uGUIAnnounce::COLOR_RED, false, 90);
            sUnit::getInstance()->addBottom(LINE_17, gui_announce, sUnitExt::GPT_UI_MAIN);
        }
    }
}

void sGUIExt::createEntryReadyAnnounce(MT_CTSTR msg) {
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

void sGUIExt::createEntryDepartAnnounce(MT_CTSTR msg) {
    if (mpGUIEntryBoardDepartAnnounce == nullptr) {
        uGUIAnnounce* const gui_announce = new (16u) uGUIAnnounce;
        if (gui_announce != nullptr) {
            mpGUIEntryBoardDepartAnnounce = gui_announce;
            gui_announce->setType(uGUIAnnounce::TYPE_ENTRYBOARD_DEPART);
            gui_announce->start(msg, uGUIAnnounce::COLOR_BLUE, false, 90);
            sUnit::getInstance()->addBottom(LINE_17, gui_announce, sUnitExt::GPT_UI_MAIN);
        }
    }
}

void sGUIExt::createEntryReentryAnnounce(MT_CTSTR msg) {
    if (mpGUIEntryBoardReentryAnnounce == nullptr) {
        uGUIAnnounce* const gui_announce = new (16u) uGUIAnnounce;
        if (gui_announce != nullptr) {
            mpGUIEntryBoardReentryAnnounce = gui_announce;
            gui_announce->setType(uGUIAnnounce::TYPE_ENTRYBOARD_REENTRY);
            gui_announce->start(msg, uGUIAnnounce::COLOR_BLUE, false, 90);
            sUnit::getInstance()->addBottom(LINE_17, gui_announce, sUnitExt::GPT_UI_MAIN);
        }
    }
}

void sGUIExt::createDisableContentsAnnounce(MT_CTSTR msg) {
    if (mpGUIDisableContentsAnnounce == nullptr) {
        uGUIAnnounce* const gui_announce = new (16u) uGUIAnnounce;
        if (gui_announce != nullptr) {
            mpGUIDisableContentsAnnounce = gui_announce;
            gui_announce->setType(uGUIAnnounce::TYPE_DISABLE_CONTENTS);
            gui_announce->start(msg, uGUIAnnounce::COLOR_BLUE, false, 90);
            sUnit::getInstance()->addBottom(LINE_17, gui_announce, sUnitExt::GPT_UI_MAIN);
        }
    }
}

void sGUIExt::createNoSituationAnnounce(MT_CTSTR msg) {
    if (mpGUINoSituationAnnounce == nullptr) {
        uGUIAnnounce* const gui_announce = new (16u) uGUIAnnounce;
        if (gui_announce != nullptr) {
            mpGUINoSituationAnnounce = gui_announce;
            gui_announce->setType(uGUIAnnounce::TYPE_NO_SITUATION);
            gui_announce->start(msg, uGUIAnnounce::COLOR_BLUE, false, 90);
            sUnit::getInstance()->addBottom(LINE_17, gui_announce, sUnitExt::GPT_UI_MAIN);
        }
    }
}

void sGUIExt::requestInfomation(sGUIExt::INFO_FLAG flag, MT_CTSTR pMsg, MT_CTSTR pAnalyzerMsg0, MT_CTSTR pAnalyzerMsg1, bool isAnalyze) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->getCurrentArea()->getDTI() == aTitle::DTI) {
        return;
    }
    lock();
    bool isAdd = true;
    stInfomation* pNewInfomation = nullptr;
    if (flag != INFO_FLAG_TUTORIAL) {
        if (mpGUIInfo != nullptr && !mpGUIInfo->isEnableAnnounce()) {
            if (mpGUIInfo->getMsg().compare(pMsg) == 0) {
                isAdd = false;
            }
        }
        if (isAdd) {
            for (u32 i = 0; i < 8; i++) {
                if (mInfomationList[i].mIsUse) {
                    if (mInfomationList[i].mMsg.compare(pMsg) == 0) {
                        isAdd = false;
                        break;
                    }
                }
            }
        }
    }
    if (isAdd) {
        for (u32 i = 0; i < 8; i++) {
            if (!mInfomationList[i].mIsUse) {
                pNewInfomation = &mInfomationList[i];
                break;
            }
        }
        if (pNewInfomation == nullptr) {
            pNewInfomation = mpInfomationListHead;
            if (pNewInfomation != nullptr) {
                mpInfomationListHead = pNewInfomation->mpNext;
            }
        }
        if (pNewInfomation != nullptr) {
            pNewInfomation->mFlag = flag;
            pNewInfomation->mMsg = pMsg;
            if (pAnalyzerMsg0 != nullptr) {
                pNewInfomation->mAnalyzerMsg[0] = pAnalyzerMsg0;
            } else {
                pNewInfomation->mAnalyzerMsg[0] = "";
            }
            if (pAnalyzerMsg1 != nullptr) {
                pNewInfomation->mAnalyzerMsg[1] = pAnalyzerMsg1;
            } else {
                pNewInfomation->mAnalyzerMsg[1] = "";
            }
            pNewInfomation->mIsUse = true;
            pNewInfomation->mIsAnalyze = isAnalyze;
            pNewInfomation->mpNext = nullptr;
        }
        if (mpInfomationListHead != nullptr) {
            stInfomation* pCurrent = mpInfomationListHead;
            while (pCurrent->mpNext != nullptr) {
                pCurrent = pCurrent->mpNext;
            }
            pCurrent->mpNext = pNewInfomation;
        } else {
            mpInfomationListHead = pNewInfomation;
        }
    }
    unlock();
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

void sGUIExt::stInfomation::reset() {
    mIsUse = false;
    mIsAnalyze = true;
    mFlag = sGUIExt::INFO_FLAG_NONE;
    if (mMsg.value != nullptr) {
        if (sceAtomicAdd32Relaxed(&mMsg.value->ref, -1) == 1) {
            (MtString::mpAllocator)->memFree(static_cast<void*>(mMsg.value));
        }
        mMsg.value = nullptr;
    }
    mMsg.value = nullptr;
    if (mAnalyzerMsg[0].value != nullptr) {
        if (sceAtomicAdd32Relaxed(&mAnalyzerMsg[0].value->ref, -1) == 1) {
            (MtString::mpAllocator)->memFree(static_cast<void*>(mAnalyzerMsg[0].value));
        }
        mAnalyzerMsg[0].value = nullptr;
    }
    mAnalyzerMsg[0].value = nullptr;
    if (mAnalyzerMsg[1].value != nullptr) {
        if (sceAtomicAdd32Relaxed(&mAnalyzerMsg[1].value->ref, -1) == 1) {
            (MtString::mpAllocator)->memFree(static_cast<void*>(mAnalyzerMsg[1].value));
        }
        mAnalyzerMsg[1].value = nullptr;
    }
    mAnalyzerMsg[1].value = nullptr;
    mpNext = nullptr;
}

void sGUIExt::createActionPalette() {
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

void sGUIExt::setActionPaletteVisible(bool bVisible) {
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

void sGUIExt::deleteActionPalette() {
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

void sGUIExt::setActionPaletteSCMEditMode(u32 uMode, bool bFKey) {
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

void sGUIExt::createFKeyPalette() {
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

void sGUIExt::setSaveIndicatorVisibleOff(bool bVisible) {
    mDispOffIndicator = bVisible;
}

void sGUIExt::reqDispCommIndicator() {
    if (!mDispCommIndicator) {
        mCommIndicatorTimer = 60.0f;
        mDispCommIndicator = true;
        setIndicatorType(uGUIIndicator::TYPE_NETWORK);
        uGUIIndicator* pUnit = getIndicatorUnit(uGUIIndicator::TYPE_NETWORK);
        if (pUnit != nullptr) {
            pUnit->setVisible(true);
        }
    } else if (0.0f > mCommIndicatorTimer) {
        mCommIndicatorTimer = 0.0f;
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

bool sGUIExt::isGameMenuOpenEnableWithoutUI() {
    if (sGame::getInstance() != nullptr && sGame::getInstance()->isFadeOut()) {
        return false;
    }
    if (sArea::getInstance()->getArea(2) == nullptr || !static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRno0MainRno1Main()) {
        return false;
    }
    if (sFlag::getInstance()->chkFlag_SystemFix(5) || sFlag::getInstance()->chkFlag_SystemFix(6)) {
        return false;
    }
    if (sQuestManagerExt::getInstance() == nullptr || sQuestManagerExt::getInstance()->isContentsPlayNowEndFlow()) {
        return false;
    }
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer == nullptr || !pPlayer->isCanOpenGameMenu() || pPlayer->isDead()) {
        return false;
    }
    if (!mIsTouchActEnableMenu) {
        if (pPlayer->isTouchNow()) {
            return false;
        }
        if (pPlayer->getActMgrPtr() != nullptr && pPlayer->getActMgrPtr()->getActParam() != nullptr) {
            if (pPlayer->getActMgrPtr()->getActParam()->mBitWork & 8) {
                return false;
            }
        }
    }
    if (pPlayer->mBeFlag == 2 && (pPlayer->mUnitAttr & 1) != 0) {
        return sUnit::getInstance()->isGroupMove(pPlayer);
    }
    return false;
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

bool sGUIExt::isLobbyWarpRequest(s32 stage_no) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby() && (sGame::getInstance()->mStageNo == stage_no)) {
        return true;
    }
    return false;
}

void sGUIExt::createQuestActive() {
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

void sGUIExt::addQueueAnnounce(sGUIExt::stQueueAnnounce* pQueue) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->getCurrentArea()->getDTI() == aTitle::DTI) {
        return;
    }
    lock();
    for (u32 i = 0; i < 16; i++) {
        if (!mQueueAnnounce[i].mEnable) {
            mQueueAnnounce[i].mEnable = true;
            mQueueAnnounce[i].mScheduleId = pQueue->mScheduleId;
            mQueueAnnounce[i].mType = pQueue->mType;
            mQueueAnnounce[i].mState = pQueue->mState;
            mQueueAnnounce[i].mName = pQueue->mName;
            mQueueAnnounce[i].mInfo = pQueue->mInfo;
            mQueueAnnounce[i].mNumber = pQueue->mNumber;
            memcpy(mQueueAnnounce[i].mRewardItem, pQueue->mRewardItem, sizeof(mQueueAnnounce[i].mRewardItem));
            mQueueAnnounce[i].mRandRewardNum = pQueue->mRandRewardNum;
            mQueueAnnounce[i].mChargeRewardNum = pQueue->mChargeRewardNum;
            mQueueAnnounce[i].mDeliverItemId = pQueue->mDeliverItemId;
            mQueueAnnounce[i].mDeliverItemNum = pQueue->mDeliverItemNum;
            break;
        }
    }
    unlock();
}

void sGUIExt::addQueueAnnounce(u32 uScheduleId, u32 uType, u32 uState, MT_CTSTR name, MT_CTSTR info, s32 number) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->getCurrentArea()->getDTI() == aTitle::DTI) {
        return;
    }
    if (uState >= uGUIQueueAnnounce::STATE_NUM) {
        return;
    }
    if (uState <= uGUIQueueAnnounce::STATE_END && uType >= uGUIQueueAnnounce::TYPE_NUM) {
        return;
    }
    lock();
    for (u32 i = 0; i < 16; i++) {
        if (!mQueueAnnounce[i].mEnable) {
            mQueueAnnounce[i].mEnable = true;
            mQueueAnnounce[i].mScheduleId = uScheduleId;
            mQueueAnnounce[i].mType = uType;
            mQueueAnnounce[i].mState = uState;
            mQueueAnnounce[i].mName = name;
            mQueueAnnounce[i].mInfo = info;
            mQueueAnnounce[i].mNumber = number;
            memset(mQueueAnnounce[i].mRewardItem, 0, sizeof(mQueueAnnounce[i].mRewardItem));
            mQueueAnnounce[i].mRandRewardNum = 0;
            mQueueAnnounce[i].mChargeRewardNum = 0;
            break;
        }
    }
    unlock();
}

void sGUIExt::addQueueAnnounceMulti(sGUIExt::stQueueAnnounce* pQueue) {
    if (static_cast<sAreaExt*>(sArea::getInstance())->getCurrentArea()->getDTI() == aTitle::DTI) {
        return;
    }
    if (pQueue == nullptr) {
        return;
    }
    lock();
    for (u32 i = 0; i < 16; i++) {
        if (!mQueueAnnounceMulti[i].mEnable) {
            mQueueAnnounceMulti[i].mEnable = true;
            mQueueAnnounceMulti[i].mScheduleId = pQueue->mScheduleId;
            mQueueAnnounceMulti[i].mType = pQueue->mType;
            mQueueAnnounceMulti[i].mState = pQueue->mState;
            mQueueAnnounceMulti[i].mName = pQueue->mName;
            mQueueAnnounceMulti[i].mInfo = pQueue->mInfo;
            mQueueAnnounceMulti[i].mNumber = pQueue->mNumber;
            memcpy(mQueueAnnounceMulti[i].mRewardItem, pQueue->mRewardItem, sizeof(mQueueAnnounceMulti[i].mRewardItem));
            mQueueAnnounceMulti[i].mRandRewardNum = pQueue->mRandRewardNum;
            mQueueAnnounceMulti[i].mChargeRewardNum = pQueue->mChargeRewardNum;
            mQueueAnnounceMulti[i].mDeliverItemId = pQueue->mDeliverItemId;
            mQueueAnnounceMulti[i].mDeliverItemNum = pQueue->mDeliverItemNum;
            break;
        }
    }
    unlock();
}

void sGUIExt::clearQueueAnnounce() {
    for (u32 i = 0; i < 16; i++) {
        mQueueAnnounce[i].clear();
        mQueueAnnounceMulti[i].clear();
    }
    if (mpGUIQueueAnnounce != nullptr) {
        mpGUIQueueAnnounce->kill();
        mpGUIQueueAnnounce = nullptr;
    }
}

void sGUIExt::createGauge() {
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

void sGUIExt::cLifeGaugeWork::update(s32 index) {
    const cContextInstHm* const party_context = sContextManager::getInstance()->getContextPartyPlayerIndex(index, true);
    if (party_context != nullptr) {
        const cContextInstHm* const current_context = party_context;
        const u32 state_live = cContextInterface::getStateLive(current_context, nullptr);
        if (state_live == 0x201) {
            const bool is_init = mStateLive != 0x201;
            if (is_init) {
                const cContextPlayerInfo* const context_player_info = cContextInterface::getContextPlayerInfo(const_cast<cContextInstHm*>(current_context));
                const s32 lost_power = context_player_info->getLostPower();
                f32 slaveHosei = 5.0f;
                uHuman* const human = sPlayerManager::getInstance()->getPlayer(current_context);
                if (human != nullptr && human->isMaster()) {
                    slaveHosei = 0.0f;
                }
                mLostTimerMax = lost_power > 0 ? (lost_power + slaveHosei) * sMain::getInstance()->getFps() : 0.0f;
            }
            if (mLostTimerMax > 0.0f) {
                uHuman* const human = sPlayerManager::getInstance()->getPlayer(current_context);
                if (human != nullptr && human->isMaster()) {
                    mLostTimerLeft = cContextInterface::getLostTimer(current_context, nullptr);
                } else {
                    if (is_init) {
                        mLostTimerLeft = mLostTimerMax;
                    } else {
                        const f32 lost_timer = mLostTimerLeft - sMain::getInstance()->getDeltaTime();
                        mLostTimerLeft = lost_timer < 0.0f ? 0.0f : lost_timer;
                    }
                }
                mLostTimerRate = mLostTimerLeft / mLostTimerMax;
            } else {
                mLostTimerLeft = 0.0f;
                mLostTimerRate = 1.0f;
            }
        } else {
            mLostTimerMax = 0.0f;
            mLostTimerLeft = 0.0f;
            mLostTimerRate = 0.0f;
        }
        mStateLive = state_live;
    } else {
        mStateLive = 0;
        mLostTimerMax = 0.0f;
        mLostTimerLeft = 0.0f;
        mLostTimerRate = 0.0f;
    }
}

const sGUIExt::cLifeGaugeWork* sGUIExt::refLifeGaugeWork(s32 memberIndex) const {
    if (static_cast<unsigned int>(memberIndex) <= 7) {
        return &mLifeGaugeWorks.elems[static_cast<unsigned int>(memberIndex)];
    } else {
        return nullptr;
    }
}

void sGUIExt::createGaugeExp() {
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

void sGUIExt::attachGaugeEnemyBoss(uCharacter* pCharacter, bool isFirstOnly) {
    lock();
    if (pCharacter != nullptr && pCharacter->isEnemy() && static_cast<f32>(pCharacter->getHp(0)) > 0.0f && pCharacter->isBigUI()) {
        if (mpGUIGaugeEnemyBoss != nullptr) {
            if (!isFirstOnly) {
                mpGUIGaugeEnemyBoss->setCharacter(pCharacter);
            }
        } else {
            mpGUIGaugeEnemyBoss = new (16u) uGUIGaugeEnemyBoss();
            if (mpGUIGaugeEnemyBoss != nullptr) {
                mpGUIGaugeEnemyBoss->setCharacter(pCharacter);
                mpGUIGaugeEnemyBoss->setForceUpdate(true);
                sUnit::getInstance()->addBottom(LINE_18, mpGUIGaugeEnemyBoss, sUnitExt::GPT_UI_SUB);
            }
        }
    }
    unlock();
}

void sGUIExt::createGaugeSkill() {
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

void sGUIExt::createGaugeSorcery() {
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

void sGUIExt::createGaugeArts() {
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

void sGUIExt::createGaugeArtsV01_03() {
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

void sGUIExt::createHudJob10Gauge() {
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
    if (jobId == 6 || jobId == 255) {
        static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeSorcery();
    }
    if (jobId == 3 || jobId == 5 || jobId == 255) {
        static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeArts();
    }
    if (jobId == 9 || jobId == 255) {
        static_cast<sGUIExt*>(sGUI::getInstance())->createGaugeArtsV01_03();
    }
}

void sGUIExt::deleteJobHud() {
    sGUIExt* t0 = static_cast<sGUIExt*>(sGUI::getInstance());
    t0->lock();
    if (t0->mpGUIGaugeSorcery != nullptr) {
        t0->mpGUIGaugeSorcery->kill();
        t0->mpGUIGaugeSorcery = nullptr;
    }
    t0->unlock();
    sGUIExt* t1 = static_cast<sGUIExt*>(sGUI::getInstance());
    t1->lock();
    if (t1->mpGUIGaugeArts != nullptr) {
        t1->mpGUIGaugeArts->kill();
        t1->mpGUIGaugeArts = nullptr;
    }
    t1->unlock();
    sGUIExt* t2 = static_cast<sGUIExt*>(sGUI::getInstance());
    t2->lock();
    if (t2->mpGUIGaugeArtsV01_03 != nullptr) {
        t2->mpGUIGaugeArtsV01_03->kill();
        t2->mpGUIGaugeArtsV01_03 = nullptr;
    }
    t2->unlock();
}

void sGUIExt::createTouchTargetSelector() {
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

void sGUIExt::createTextHud() {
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

void sGUIExt::createHudCustomSkillPallet() {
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

void sGUIExt::createShakeEnemy() {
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

void sGUIExt::createEngageInfo() {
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

void sGUIExt::addGainInfoQueue(u32 uType, s32 sData0, s32 sData1) {
    if (uType > 7) {
        return;
    }
    lock();
    for (u32 i = 0; i < 16; i++) {
        if (!mGainInfoQueue[uType][i].mEnable) {
            mGainInfoQueue[uType][i].mEnable = true;
            mGainInfoQueue[uType][i].mType = uType;
            mGainInfoQueue[uType][i].mData0 = sData0;
            mGainInfoQueue[uType][i].mData1 = sData1;
            break;
        }
    }
    unlock();
}

void sGUIExt::clearGainInfoQueue() {
    memset(static_cast<void*>(&mGainInfoQueue[0][0].mEnable), 0, 2048ul);
}

__attribute__((weak)) void sGUIExt::checkCreateDepartReentryAnnounce() {
    DDON_STUB("sGUIExt::checkCreateDepartReentryAnnounce")
    /* stub */
}

void sGUIExt::createSystemMsg(MT_CTSTR msg, u32 errType, u32 baseInitFlags) {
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

void sGUIExt::setSystemMsgWindowInfo(sGUIExt::stSystemMsg Info) {
    lock();
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->setSkipType(Info.mSkipType);
    }
    unlock();
}

void sGUIExt::setSystemMsgMode(u32 uMode) {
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

void sGUIExt::createChargesHUD() {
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

void sGUIExt::createPlaceName() {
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

bool sGUIExt::isInputTextVisible() {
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

const MtRectF sGUIExt::applyInputTextContext(const nInputText::Context& inputTextContext) {
    MtRectF rect;
    cSystem::cAutoCriticalSection(this);
    uGUIInputText* const input_text = mpGUIInputText;
    if (input_text != nullptr) {
        rect = input_text->applyInputTextContext(inputTextContext);
    }
    return rect;
}

void sGUIExt::applyCandidateList(const nInputText::CandidateList& candidateList, const MtRectF& compositionRect, bool isDispCompositionRectSide) {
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

void sGUIExt::startBrowser(MT_CTSTR URL, f32 PosX, f32 PosY, f32 WebSizeW, f32 WebSizeH, bool isMenu, bool isShareNG, u32 browserBuffSize) {
    lock();
    endBrowser();
    if (mpGUIBrowserBG != nullptr) {
        setBrowserPos(PosX, PosY);
        if (WebSizeW != 0.0f && WebSizeH != 0.0f) {
            mpGUIBrowserBG->setWebSize(WebSizeW, WebSizeH);
            sBrowser::getInstance()->setSize(MtSize(static_cast<s32>(WebSizeW), static_cast<s32>(WebSizeH)));
        }
        mpGUIBrowserBG->restart(isMenu, isShareNG);
        sBrowser::getInstance()->setPos(mpGUIBrowserBG->getBrowserPos());
    }
    if (URL != nullptr) {
        sBrowser::getInstance()->setURL(URL);
    }
    openBrowser(browserBuffSize != 0 ? browserBuffSize : 15);
    const u32 bit = 15;
    sBrowser::getInstance()->setFunctionButtonEnable(bit);
    sBrowser::getInstance()->setInputEnable(true);
    unlock();
}

void sGUIExt::endBrowser() {
    mIsEventBannerInit = false;
    mIsBrowserNoBG = false;
    if (mIsOpenBrowser && sBrowser::getInstance()->mBrowserStatus == 1) {
        lock();
        mIsOpenBrowser = false;
        sBrowser::getInstance()->close();
        sBrowser::getInstance()->setCursorPos(MtPoint::Zero);
        if (mpGUIBrowserBG != nullptr) {
            mpGUIBrowserBG->sleep();
        }
        unlock();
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

void sGUIExt::setupBrowserDrawByLoadingState() {
    uGUIBrowserBG* t0 = mpGUIBrowserBG;
    if (t0 == nullptr) {
        return;
    }
    int t1 = snj_browser_system_is_load_finish();
    unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16) = (t1 == 0) ? (t2 & 0xFFFFF7FFu) : (t2 | 2048u);
    if ((t2 & 18439u) != 18434) {
        return;
    }
    if ((((t1 == 0) ? (t2 & 0xFFFFF7FFu) : (t2 | 2048u)) & 18439u) == 18434) {
        return;
    }
    t0->callbackChangeVisibleTrueToFalse();
}

bool sGUIExt::isBrowserInputEnable() {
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

void sGUIExt::startBrowserNoBG(MT_CTSTR URL, f32 PosX, f32 PosY, f32 WebSizeW, f32 WebSizeH) {
    lock();
    endBrowser();
    setBrowserDispPos(PosX, PosY);
    sBrowser::getInstance()->setPos(getBrowserDispPos());
    sBrowser::getInstance()->setSize(MtSize(WebSizeW, WebSizeH));
    if (*URL != '\0') {
        sBrowser::getInstance()->setURL(URL);
    }
    openBrowser(15);
    sBrowser::getInstance()->setInputEnable(false);
    mIsBrowserNoBG = true;
    unlock();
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

bool sGUIExt::isChangeBannerSize(f32 scale, const MtSize& screen_size) {
    if (mBannerDispScale == scale) {
        return screen_size.wh != mBannerDispScreenSize.wh;
    } else {
        return true;
    }
}

bool sGUIExt::initEventBanner() {
    MtString url;
    cGUIUtility::setURL(url, 0x11, nullptr);
    
    if (url.compare("") == 0) {
        exitEventBanner();
        return false;
    }
    
    const f32 scale = cGUIUtility::getScaleForDefaultResolution(1.0f);
    const MtSize screen_size = sRender::getInstance()->getScreenSize();
    const MtSize border_size(1920, 1080);
    const bool is_small = (scale > 1.2f) || (screen_size.w < border_size.w) || (screen_size.h < border_size.h);
    const MtSize banner_size = is_small ? MtSize(370, 140) : MtSize(610, 220);
    const MtPoint offset(97, 191);
    const MtPoint pos(
        screen_size.w - static_cast<s32>(offset.x * scale),
        screen_size.h - static_cast<s32>((banner_size.h + offset.y) * scale));
    
    const u32 browser_buff_size = 15;
    startBrowser(url,
                 static_cast<f32>(pos.x),
                 static_cast<f32>(pos.y),
                 static_cast<f32>(banner_size.w),
                 static_cast<f32>(banner_size.h),
                 false,
                 false,
                 browser_buff_size);
    
    mBannerDispScale = scale;
    mBannerDispScreenSize = screen_size;
    
    const MtPoint margin(100, 157);
    mBannerDispRect = MtRect(
        MtPoint(static_cast<s32>(screen_size.w / scale) - margin.x - banner_size.w,
                static_cast<s32>(screen_size.h / scale) - (banner_size.h + margin.y)),
        banner_size);
    
    mIsEventBannerInit = true;
    
    sleepEventBanner();
    
    if (mpGUIBrowserBG != nullptr) {
        mpGUIBrowserBG->setDraw(false);
    }
    
    return true;
}

void sGUIExt::exitEventBanner() {
    endBrowser();
    mIsEventBannerInit = false;
    mIsActiveEventBanner = false;
}

void sGUIExt::sleepEventBanner() {
    if (!mIsEventBannerInit) {
        return;
    }
    uGUIBrowserBG* t0;
    if (mpGUIBrowserBG != nullptr) {
        mpGUIBrowserBG->setWindowActive(false);
        mpGUIBrowserBG->setKeyOff(true);
        mpGUIBrowserBG->replacePriority(10);
        t0 = mpGUIBrowserBG;
    } else {
        t0 = nullptr;
    }
    mIsBrowserExec = false;
    mIsActiveEventBanner = false;
    sBrowser::getInstance()->setInputEnable(false);
    if (t0 != nullptr) {
        t0->setGUIMove(false);
    }
}

void sGUIExt::wakeupEventBanner() {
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

void sGUIExt::setActiveEventBanner(bool IsActive) {
    if (mpGUIBrowserBG != nullptr) {
        mpGUIBrowserBG->setWindowActive(IsActive);
        mpGUIBrowserBG->setKeyOff(!IsActive);
        mpGUIBrowserBG->replacePriority(IsActive ? 11 : 10);
    }
    mIsBrowserExec = IsActive;
    mIsActiveEventBanner = mIsBrowserExec;
    if (IsActive) {
        sBrowser::getInstance()->setFunctionButtonDisable();
    }
    sBrowser::getInstance()->setInputEnable(IsActive);
}

void sGUIExt::setPointerPos(const MtVector2& pos, bool isMove) {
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

void sGUIExt::setPointerPosReq(uGUIBase* pUnit, const MtVector2& pos, u32 uPrio, u32 uUnitPrioGrp, const MtVector2* pPopTarget) {
    if (pPopTarget == nullptr) {
        pPopTarget = &pos;
    }
    if (pUnit != nullptr && !pUnit->isWindowActive()) {
        lock();
        if (mpGUIPointer != nullptr) {
            mpGUIPointer->setPopTarget(*pPopTarget, uPrio);
        }
        unlock();
        return;
    }
    lock();
    if (mpGUIPointer != nullptr) {
        mpGUIPointer->setPosRequest(pos, uPrio, uUnitPrioGrp, *pPopTarget);
    }
    unlock();
}

void sGUIExt::hidePointer(u32 uPrio) {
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

void sGUIExt::setPointerGuideMsg(MT_CTSTR msg, u32 height_type, bool isForceDraw, nKeyCustom::KB_CUSTOM keyCustom) {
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

void sGUIExt::pointerGuideReq(cUnit* pUnit, u32 Type, u32 Prio, u32 DispPrio, MT_CTSTR str, nKeyCustom::KB_CUSTOM keyCustom) {
    lock();
    if (mRequestPointerGude.mpUnit != nullptr) {
        if (mRequestPointerGude.mPrio >= Prio) {
            mRequestPointerGude.mpUnit = pUnit;
            mRequestPointerGude.mType = Type;
            mRequestPointerGude.mPrio = Prio;
            mRequestPointerGude.mDispPrio = DispPrio;
            mRequestPointerGude.mKeyCustom = keyCustom;
            mRequestPointerGude.mMsg = str;
        }
    } else {
        mRequestPointerGude.mpUnit = pUnit;
        mRequestPointerGude.mType = Type;
        mRequestPointerGude.mPrio = Prio;
        mRequestPointerGude.mDispPrio = DispPrio;
        mRequestPointerGude.mKeyCustom = keyCustom;
        mRequestPointerGude.mMsg = str;
    }
    unlock();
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

void sGUIExt::setFocusMap(uGUIMap* pGUIMap) {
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

void sGUIExt::createMapGrid(u32 uMapType) {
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

void sGUIExt::setMapModeMini(u32 uMode) {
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

void sGUIExt::setLoadingAreaNo(s32 sStageNo, s32 sStartPosNo, bool bCheckLobby) {
    if (mpGUILoading == nullptr) {
        return;
    }
    if (bCheckLobby) {
        if (!static_cast<sAreaExt*>(sArea::getInstance())->isLobby(sStageNo)) {
            return;
        }
    }
    lock();
    u32 uAreaNo = 0;
    if (sArea::getInstance() && static_cast<sAreaExt*>(sArea::getInstance())->isLestaniaStage(sStageNo)) {
        if (mpStartPosAreaField) {
            for (u32 i = 0; i < mpStartPosAreaField->getDataNum(); i++) {
                cStartPosArea* pData = mpStartPosAreaField->getData(i);
                if (pData && pData->mStartPosNo == sStartPosNo) {
                    uAreaNo = pData->mAreaId;
                    break;
                }
            }
        }
    } else {
        uAreaNo = sGame::getInstance()->getArea(sStageNo, nullptr);
        if (sStageNo == 200) {
            uAreaNo = 1;
        }
    }
    mpGUILoading->setAreaNo(uAreaNo);
    mpGUILoading->setStageNo(sStageNo);
    unlock();
}

void sGUIExt::createNpcWindow() {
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

void sGUIExt::setNpcWindowScheduleId(nQuest::SCHEDULE_ID scheduleId) {
    lock();
    if (mpGUINpcWindow != nullptr) {
        mpGUINpcWindow->setMsgAnalyzerScheduleId(scheduleId);
    }
    unlock();
}

void sGUIExt::setNpcWindowAutoColor(bool autoColor) {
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

void sGUIExt::createShopTitle(sGUIExt::SHOPTITLE_TYPE::TitleType Title, sGUIExt::SHOPTITLE_TYPE::Type Type) {
    static const u32 title_id[SHOPTITLE_TYPE::TITLE_TYPE_NUM] = {17, 19, 9, 23, 27, 25, 15, 21, 7, 1, 29, 3, 5, 11, 13, 31, 32, 34, 36, 39, 41, 44, 46, 47, 49};
    static const u32 sub_title_id[SHOPTITLE_TYPE::TITLE_TYPE_NUM] = {18, 20, 10, 24, 28, 26, 16, 22, 8, 2, 30, 4, 6, 12, 14, 0, 33, 35, 37, 38, 40, 45, 46, 48, 49};
    MT_CTSTR title = getMsgFromIdxInfo(getMsgShopTitle(), title_id[Title]);
    MT_CTSTR title_sub = getMsgFromIdxInfo(getMsgShopTitle(), sub_title_id[Title]);
    createShopTitle(title, title_sub, Type);
    lock();
    if (mpGUIShopTitle != nullptr) {
        switch (Title) {
        case SHOPTITLE_TYPE::REVIVAL_RECOVER:
            mpGUIShopTitle->setChargesAttr(0x1);
            break;
        case SHOPTITLE_TYPE::WAREHOUSE:
            mpGUIShopTitle->setChargesAttr(0x2);
            break;
        case SHOPTITLE_TYPE::QUEST_BOARD:
            mpGUIShopTitle->setChargesAttr(0x40);
            break;
        case SHOPTITLE_TYPE::SHOP:
            mpGUIShopTitle->setChargesAttr(0x100);
            break;
        case SHOPTITLE_TYPE::BAZAAR:
            mpGUIShopTitle->setChargesAttr(0x200);
            break;
        case SHOPTITLE_TYPE::AREA_MASTER:
            mpGUIShopTitle->setChargesAttr(0x420);
            break;
        case SHOPTITLE_TYPE::CYCLE_CONTENTS:
            mpGUIShopTitle->setChargesAttr(0x80);
            break;
        case SHOPTITLE_TYPE::END_CONTENTS:
            mpGUIShopTitle->setChargesAttr(0x800000);
            break;
        case SHOPTITLE_TYPE::CRAFT:
            mpGUIShopTitle->setChargesAttr(0x10000);
            break;
        case SHOPTITLE_TYPE::INN:
            mpGUIShopTitle->setChargesAttr(0x40000);
            break;
        case SHOPTITLE_TYPE::RIM_STONE:
            mpGUIShopTitle->setChargesAttr(0x1000000);
            break;
        case SHOPTITLE_TYPE::DEPOSITBOX:
            mpGUIShopTitle->setChargesAttr(0x2000000);
            break;
        default:
            break;
        }
    }
    unlock();
}

void sGUIExt::deleteQuestBoard() {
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

void sGUIExt::deleteShopTitle() {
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

bool sGUIExt::isExecuteQuestBoard() {
    if ((mpGUIQuestBoard != nullptr) && (mpGUIQuestBoard == mpSingletonMenu)) {
        return mpGUIQuestBoard->mResult == uGUIBase::RESULT_NONE;
    }
    return false;
}

void sGUIExt::createClanQuestBoard() {
    static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::CLAN_QUEST_BOARD, sGUIExt::SHOPTITLE_TYPE::NODISP);
    if (mpGUIClanQuestBoard != nullptr) {
        return;
    }
    setSingletonMenu(static_cast<uGUIBase*>((&uGUIQuestBoard::DTI)->newInstance()));
    mpGUIClanQuestBoard = static_cast<uGUIQuestBoard*>(mpSingletonMenu);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpSingletonMenu) + 8364) = 1;
}

void sGUIExt::deleteClanQuestBoard() {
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

void sGUIExt::createQuestInfo(const MtVector3& pos, nQuest::SCHEDULE_ID* pSchedule) {
    if (mpGUIQuestInfo != nullptr || pSchedule == nullptr) {
        return;
    }
    mpGUIQuestInfo = static_cast<uGUIQuestInfo*>(newSingletonMenu(&uGUIQuestInfo::DTI));
    if (mpGUIQuestInfo != nullptr) {
        mpGUIQuestInfo->setDispPos(pos);
        mpGUIQuestInfo->setIndexData(*pSchedule);
        mpGUIQuestInfo->setFocus(true);
    }
}

void sGUIExt::deleteQuestInfo() {
    uGUIQuestInfo* v0_1 = mpGUIQuestInfo;
    if (v0_1 == nullptr) {
        return;
    }
    if (v0_1 != mpSingletonMenu) {
        return;
    }
    uGUIBase* v3_4;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        v3_4 = mpSingletonMenu;
    } else {
        v3_4 = v0_1;
    }
    if (v3_4 != nullptr) {
        v3_4->kill();
        mpSingletonMenu = nullptr;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    mpGUIQuestInfo = nullptr;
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
    if (mpGUIQuestDelivery != nullptr) {
        return;
    }
    setSingletonMenu(static_cast<uGUIBase*>((&uGUIQuestDelivery::DTI)->newInstance()));
    mpGUIQuestDelivery = static_cast<uGUIQuestDelivery*>(mpSingletonMenu);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpSingletonMenu) + 2272) = 1;
}

void sGUIExt::deleteDelivery() {
    uGUIQuestDelivery* v0_1 = mpGUIQuestDelivery;
    if (v0_1 == nullptr) {
        return;
    }
    if (v0_1 != mpSingletonMenu) {
        return;
    }
    uGUIBase* v3_4;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        v3_4 = mpSingletonMenu;
    } else {
        v3_4 = v0_1;
    }
    if (v3_4 != nullptr) {
        v3_4->kill();
        mpSingletonMenu = nullptr;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    mpGUIQuestDelivery = nullptr;
}

bool sGUIExt::isExecuteDelivery() {
    if ((mpGUIQuestDelivery != nullptr) && (mpGUIQuestDelivery == mpSingletonMenu)) {
        return mpGUIQuestDelivery->mResult == uGUIBase::RESULT_NONE;
    }
    return false;
}

void sGUIExt::createDeliveryItem(nQuest::cGUIDeliveryData* pIndexData) {
    if (mpGUIQuestDelivery == nullptr) {
        mpGUIQuestDelivery = static_cast<uGUIQuestDelivery*>(newSingletonMenu(&uGUIQuestDelivery::DTI));
        if (mpGUIQuestDelivery != nullptr) {
            mpGUIQuestDelivery->setIndexData(pIndexData);
            mpGUIQuestDelivery->setMode(2);
        }
    }
}

void sGUIExt::deleteDeliveryItem() {
    uGUIQuestDelivery* v0_1 = mpGUIQuestDelivery;
    if (v0_1 == nullptr) {
        return;
    }
    if (v0_1 != mpSingletonMenu) {
        return;
    }
    uGUIBase* v3_4;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        v3_4 = mpSingletonMenu;
    } else {
        v3_4 = v0_1;
    }
    if (v3_4 != nullptr) {
        v3_4->kill();
        mpSingletonMenu = nullptr;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    mpGUIQuestDelivery = nullptr;
}

bool sGUIExt::isExecuteDeliveryItem() {
    if ((mpGUIQuestDelivery != nullptr) && (mpGUIQuestDelivery == mpSingletonMenu)) {
        return mpGUIQuestDelivery->mResult == uGUIBase::RESULT_NONE;
    }
    return false;
}

void sGUIExt::createShopTitle(MT_CTSTR title, MT_CTSTR sub_title, sGUIExt::SHOPTITLE_TYPE::Type Type) {
    lock();
    if (mpGUIShopTitle == nullptr) {
        mpGUIShopTitle = new (16u) uGUIShopTitle;
        if (mpGUIShopTitle != nullptr) {
            mpGUIShopTitle->setTitle(title, sub_title);
            mpGUIShopTitle->setDrawType(Type);
            sUnit::getInstance()->addBottom(LINE_18, mpGUIShopTitle, sUnitExt::GPT_UI_SUB);
        }
    }
    unlock();
}

void sGUIExt::setOpenCommunityList(uGUICommunityList* pGUICommunityList) {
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

void sGUIExt::createAimUnit() {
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

u32 sGUIExt::dlTicketRequest() {
    bool ticket[100];
    memset(ticket, 0, sizeof(ticket));
    for (u32 i = 0; i < mDlTicketArray.length(); i++) {
        if (mDlTicketArray.at(i)->mTicket < 100) {
            ticket[mDlTicketArray.at(i)->mTicket] = true;
        }
    }
    u32 ticketNo = 99999;
    for (u32 i = 0; i < 100; i++) {
        if (!ticket[i]) {
            ticketNo = i;
            i = 100;
        }
    }
    mDlTicketArray.add(new (16u) cDlTicket(ticketNo));
    return ticketNo;
}

bool sGUIExt::dlTicketWaiting(u32& pRequestNo) {
    u32 index = 100;
    for (u32 i = 0; i < mDlTicketArray.length(); i++) {
        if (static_cast<cDlTicket*>(mDlTicketArray.mpArray[i])->mTicket == pRequestNo) {
            index = i;
            i = mDlTicketArray.length();
        }
    }
    if (index < 100) {
        if (index == 0) {
            mDlState = NOW_DOWNLOAD;
            return true;
        }
        return false;
    }
    pRequestNo = dlTicketRequest();
    return false;
}

void sGUIExt::dlTicketReturn(u32 requestNo) {
    for (u32 i = 0; i < mDlTicketArray.length(); i++) {
        if (mDlTicketArray.at(i)->mTicket == requestNo) {
            if (i == 0) {
                mDlState = NOW_STANDBY;
            }
            mDlTicketArray.erase(i);
        }
    }
}

sGUIExt::cPrioHandle::~cPrioHandle() {
}

void sGUIExt::cPrioHandle::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mPrio", &mPrio, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDistCam", &mDistCam, 0u, 0u);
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

void sGUIExt::resetSendItemParameter(bool isInitItem) {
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

s32 sGUIExt::cMousePointer::getAxisZ() {
    sMouse::TYPE MouseType = static_cast<sMouseExt*>(sMouse::getInstance())->getCurrentType();
    return sMouse::getInstance()->getAxisZ(MouseType);
}

void sGUIExt::cMousePointer::setAnmTypeReq(u32 uAnmType, u32 uPrio) {
    if (uPrio >= mAnmTypeReqPrio) {
        mAnmTypeReqPrio = uPrio;
        mAnmTypeReq = uAnmType;
    }
}

void sGUIExt::cMousePointer::reqMouseOverCursor(MtRect rect, u32 uType) {
    if (mpGUIMOC != nullptr) {
        sGUI::getInstance()->lock();
        mpGUIMOC->reqMouseOverCursor(rect, uType);
        sGUI::getInstance()->unlock();
    }
}

sGUIExt::cSCM::cSCM() {
    mIsReqSaveSCMToServer = false;
    mIsReqSaveSCCToServer = false;
    mEnable = false;
    mEnableSCM = false;
    mEnableSCC = false;
    mIsPlayerCSPlt = false;
    mSCCCurrentPage = 0;
    mSCCOldPage = 0;
    mSCMCurrentPage = 0;
    mSCMOldPage = 0;
    mMode = MODE_NONE;
    mModeEdit = 0;
    mSecSaveSCMToServer = 0.0f;
    mSecSaveSCCToServer = 0.0f;
    mReqMenuIdSCM = 0xffffffffu;
    mDispTypeFKeyPlt = DISPTYPEFKEYPLT_SCM;
    mRno = 0;
    memset(&mCurrentSCMEditData, 0, sizeof(mCurrentSCMEditData));
    memset(mSCMEditData, 0, sizeof(mSCMEditData));
    memset(&mCurrentSCCEditData, 0, sizeof(mCurrentSCCEditData));
    memset(mSCCEditData, 0, sizeof(mSCCEditData));
    for (u32 i = 0; i < SCMEDIT_STATE_MAX; i++) {
        for (u32 j = 0; j < 4; j++) {
            CDataShortCut* pData = new (16u) CDataShortCut;
            if (pData != nullptr) {
                listSCMSaveToServer.add(pData);
            }
        }
    }
    for (u32 i = 0; i < SCMEDIT_STATE_MAX; i++) {
        for (u32 j = 0; j < 8; j++) {
            CDataCommunicationShortCut* pData = new (16u) CDataCommunicationShortCut;
            if (pData != nullptr) {
                listSCCSaveToServer.add(pData);
            }
        }
    }
}

sGUIExt::cSCM::~cSCM() {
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

void sGUIExt::cSCM::setDefault(cCharacterData::SCM::stScmPltArrayList& dataScm, cCharacterData::SCM::stSccPltArrayList& dataScc) {
    for (u32 i = 0; i < 3; ++i) {
        for (u32 j = 0; j < 4; ++j) {
            dataScm[i][j].init();
        }
    }
    for (u32 i = 0; i < 3; ++i) {
        for (u32 j = 0; j < 8; ++j) {
            dataScc[i][j].init();
        }
    }
    setPltDataSCM(dataScm, 0, 0, 1, uGUIGameMenu::getSCMMenuIdFromMsgIdx(0), 0, 0.0f);
    setPltDataSCM(dataScm, 0, 1, 0, -1, 0, 0.0f);
    setPltDataSCM(dataScm, 0, 2, 2, 0, 55, 0.0f);
    setPltDataSCM(dataScm, 0, 3, 2, 0, 34, 0.0f);
    setPltDataSCM(dataScm, 2, 0, 1, uGUIGameMenu::getSCMMenuIdFromMsgIdx(47), 0, 0.0f);
    setPltDataSCM(dataScm, 2, 1, 0, -1, 0, 0.0f);
    setPltDataSCM(dataScm, 2, 2, 1, uGUIGameMenu::getSCMMenuIdFromMsgIdx(13), 0, 0.0f);
    setPltDataSCM(dataScm, 2, 3, 1, uGUIGameMenu::getSCMMenuIdFromMsgIdx(12), 0, 0.0f);
    setPltDataSCM(dataScm, 1, 0, 1, uGUIGameMenu::getSCMMenuIdFromMsgIdx(3), 0, 0.0f);
    setPltDataSCM(dataScm, 1, 1, 0, -1, 0, 0.0f);
    setPltDataSCM(dataScm, 1, 2, 1, uGUIGameMenu::getSCMMenuIdFromMsgIdx(4), 0, 0.0f);
    setPltDataSCM(dataScm, 1, 3, 1, uGUIGameMenu::getSCMMenuIdFromMsgIdx(9), 0, 0.0f);
    setPltDataSCC(dataScc, 0, 4, 4, 0, 0);
    setPltDataSCC(dataScc, 0, 7, 4, 0, 1);
    setPltDataSCC(dataScc, 0, 5, 4, 0, 3);
    setPltDataSCC(dataScc, 0, 6, 4, 0, 16);
    setPltDataSCC(dataScc, 0, 0, 4, 0, 19);
    setPltDataSCC(dataScc, 0, 3, 4, 0, 8);
    setPltDataSCC(dataScc, 0, 1, 4, 0, 9);
    setPltDataSCC(dataScc, 0, 2, 4, 0, 6);
    setPltDataSCC(dataScc, 1, 4, 5, 0, 0);
    setPltDataSCC(dataScc, 1, 7, 5, 0, 1);
    setPltDataSCC(dataScc, 1, 5, 5, 0, 3);
    setPltDataSCC(dataScc, 1, 6, 5, 0, 4);
    setPltDataSCC(dataScc, 1, 0, 5, 0, 5);
    setPltDataSCC(dataScc, 1, 3, 5, 0, 6);
    setPltDataSCC(dataScc, 1, 1, 5, 0, 7);
    setPltDataSCC(dataScc, 1, 2, 5, 0, 8);
    setPltDataSCC(dataScc, 2, 4, 4, 5, 0);
    setPltDataSCC(dataScc, 2, 7, 4, 5, 1);
    setPltDataSCC(dataScc, 2, 5, 4, 5, 2);
    setPltDataSCC(dataScc, 2, 6, 4, 5, 3);
    setPltDataSCC(dataScc, 2, 0, 4, 5, 4);
    setPltDataSCC(dataScc, 2, 3, 4, 5, 5);
    setPltDataSCC(dataScc, 2, 1, 4, 5, 6);
    setPltDataSCC(dataScc, 2, 2, 4, 5, 7);
}

void sGUIExt::cSCM::execSaveToServer() {
    if (mIsReqSaveSCMToServer) {
        mSecSaveSCMToServer += sMain::getInstance()->getDeltaTime() / sMain::getInstance()->mFps;
        if (mSecSaveSCMToServer >= 20.0f) {
            mSecSaveSCMToServer = 0.0f;
            mIsReqSaveSCMToServer = false;
            cCharacterData* const character_data = sGame::getInstance()->getCharData();
            const cCharacterData::SCM::stScmPltArrayList& ScmPltList = character_data->getPltScmWork();
            for (u32 i = 0; i < cCharacterData::SCM::PAGE_MAX; i++) {
                for (u32 j = 0; j < cCharacterData::SCM::PLTBTN_SCM_MAX; j++) {
                    CDataShortCut* const send_data = listSCMSaveToServer.at(i * cCharacterData::SCM::PLTBTN_SCM_MAX + j);
                    if (send_data != nullptr) {
                        send_data->m_unPageNo = i + 1;
                        send_data->m_unButtonNo = j + 1;
                        send_data->m_unShortcutID = ScmPltList[i][j].mMenuId;
                        send_data->m_unU32Data = ScmPltList[i][j].mU32Data;
                        send_data->m_unF32Data = static_cast<u32>(ScmPltList[i][j].mF32Data);
                        send_data->m_ucExexType = ScmPltList[i][j].mExecType;
                    }
                }
            }
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setShortcutList(listSCMSaveToServer);
        }
    }
    if (mIsReqSaveSCCToServer) {
        mSecSaveSCCToServer += sMain::getInstance()->getDeltaTime() / sMain::getInstance()->mFps;
        if (mSecSaveSCCToServer >= 20.0f) {
            mSecSaveSCCToServer = 0.0f;
            mIsReqSaveSCCToServer = false;
            cCharacterData* const character_data = sGame::getInstance()->getCharData();
            const cCharacterData::SCM::stSccPltArrayList& SccPltList = character_data->getPltSccWork();
            for (u32 i = 0; i < cCharacterData::SCM::PAGE_MAX; i++) {
                for (u32 j = 0; j < cCharacterData::SCM::PLTBTN_SCC_MAX; j++) {
                    CDataCommunicationShortCut* const send_data = listSCCSaveToServer.at(i * cCharacterData::SCM::PLTBTN_SCC_MAX + j);
                    if (send_data != nullptr) {
                        send_data->m_unPageNo = i + 1;
                        send_data->m_unButtonNo = j + 1;
                        send_data->m_ucType = SccPltList[i][j].mType;
                        send_data->m_ucCategory = SccPltList[i][j].mCtgr;
                        send_data->m_unId = SccPltList[i][j].mId;
                    }
                }
            }
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setCommShortcutList(listSCCSaveToServer);
        }
    }
}

void sGUIExt::cSCM::setSCMEditDataDefault() {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    cCharacterData::SCM::stScmPltArrayList& ScmPltList = pData->getPltScmWork();
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 4; j++) {
            mSCMEditData[i][j].mType = ScmPltList[i][j].mExecType;
            mSCMEditData[i][j].mMsgId = uGUIGameMenu::getMsgIdxFromSCMMenuId(ScmPltList[i][j].mMenuId);
            mSCMEditData[i][j].mU32Data = ScmPltList[i][j].mU32Data;
            mSCMEditData[i][j].mF32Data = ScmPltList[i][j].mF32Data;
        }
    }
}

void sGUIExt::cSCM::setSCCEditDataDefault() {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    cCharacterData::SCM::stSccPltArrayList& SccPltList = pData->getPltSccWork();
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 8; j++) {
            mSCCEditData[i][j].mType = SccPltList[i][j].mType;
            mSCCEditData[i][j].mCtgr = SccPltList[i][j].mCtgr;
            mSCCEditData[i][j].mId = SccPltList[i][j].mId;
            mSCCEditData[i][j].mState = SCMEDIT_STATE_NONE;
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

void sGUIExt::cSCM::saveSCMEditData() {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    cCharacterData::SCM::stScmPltArrayList& ScmPltList = pData->getPltScmWork();
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 4; j++) {
            ScmPltList[i][j].mExecType = mSCMEditData[i][j].mType;
            ScmPltList[i][j].mMenuId = uGUIGameMenu::getSCMMenuIdFromMsgIdx(mSCMEditData[i][j].mMsgId);
            ScmPltList[i][j].mU32Data = mSCMEditData[i][j].mU32Data;
            ScmPltList[i][j].mF32Data = mSCMEditData[i][j].mF32Data;
            mSCMEditData[i][j].mState = SCMEDIT_STATE_NONE;
        }
    }
    if (mModeEdit != 0) {
        mIsReqSaveSCMToServer = true;
    }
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

void sGUIExt::cSCM::saveSCCEditData() {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    cCharacterData::SCM::stSccPltArrayList& SccPltList = pData->getPltSccWork();
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 8; j++) {
            SccPltList[i][j].mType = mSCCEditData[i][j].mType;
            SccPltList[i][j].mCtgr = mSCCEditData[i][j].mCtgr;
            SccPltList[i][j].mId = mSCCEditData[i][j].mId;
            mSCCEditData[i][j].mState = SCMEDIT_STATE_NONE;
        }
    }
    if (mModeEdit != 0) {
        mIsReqSaveSCCToServer = true;
    }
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

bool sGUIExt::cSCM::isSCMDataEnable(u8 uType, u32 uMsgId, u32 uU32Data, f32 fF32Data) {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    cCharacterData::SCM::stScmPltArrayList& ScmPltList = pData->getPltScmWork();
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 4; j++) {
            if (ScmPltList[i][j].mExecType == uType) {
                switch (ScmPltList[i][j].mExecType) {
                case cCharacterData::SCM::EXECTYPE_MENU:
                    if (uGUIGameMenu::getMsgIdxFromSCMMenuId(ScmPltList[i][j].mMenuId) == uMsgId) {
                        return true;
                    }
                    break;
                case cCharacterData::SCM::EXECTYPE_USEITEM:
                    if (ScmPltList[i][j].mU32Data == uU32Data) {
                        return true;
                    }
                    break;
                }
            }
        }
    }
    return false;
}

bool sGUIExt::cSCM::isSCCDataEnable(u8 uType, u8 uCtgr, u32 uId) {
    cCharacterData* pData = &sGame::getInstance()->mCharData;
    cCharacterData::SCM::stSccPltArrayList& SccPltList = pData->mCharData.mPltSCCWork;
    for (u32 i = 0; i < cCharacterData::SCM::PAGE_MAX; i++) {
        for (u32 j = 0; j < cCharacterData::SCM::PLTBTN_SCC_MAX; j++) {
            if (SccPltList[i][j].mType == uType && SccPltList[i][j].mCtgr == uCtgr && SccPltList[i][j].mId == uId) {
                return true;
            }
        }
    }
    return false;
}

void sGUIExt::cSCM::reqSaveToServerForce() {
    saveSCMEditData();
    saveSCCEditData();
    mIsReqSaveSCMToServer = true;
    mIsReqSaveSCCToServer = true;
    mSecSaveSCMToServer = 20.0f;
    mSecSaveSCCToServer = 20.0f;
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

void sGUIExt::cSCM::execSCMPlt(u32 uPageIdx, u32 uBtnIdx, u32 uMode, bool bKB) {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    cCharacterData::SCM::stScmPltArrayList& ScmPltList = pData->getPltScmWork();
    if (uPageIdx >= 3 || uBtnIdx >= 4) {
        return;
    }
    if (uMode == 0) {
        switch (ScmPltList[uPageIdx][uBtnIdx].mExecType) {
        case cCharacterData::SCM::EXECTYPE_MENU: {
            u32 uMenuId = ScmPltList[uPageIdx][uBtnIdx].mMenuId;
            reqMenuUI(uMenuId);
            break;
        }
        case cCharacterData::SCM::EXECTYPE_USEITEM: {
            if (!sQuestManagerExt::getInstance()->isEnableMenu_Option()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 227), 1, nullptr, nullptr, 0, 0, true);
                return;
            }
            sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(sItemManager::getInstance()->getSwitchStorageType(nItem::STORAGE_TYPE_BAG_USE));
            if (pItemBag == nullptr) {
                return;
            }
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBF(ITEMCBF_USE) && static_cast<sGUIExt*>(sGUI::getInstance())->isItemCBFUpdate(ITEMCBF_USE) != RET_ITEMCBF_OFF) {
                return;
            }
            u32 uItemId = ScmPltList[uPageIdx][uBtnIdx].mU32Data;
            u32 uIdx = 0;
            if (!pItemBag->searchItem(uItemId, &uIdx)) {
                return;
            }
            u32 uNum = pItemBag->getItemNum(uIdx);
            if (uNum == 0) {
                return;
            }
            nGUIItem::cItem Item;
            cItemParam* pItemParam = pItemBag->getItemParam(uIdx);
            if (pItemParam == nullptr) {
                return;
            }
            Item.setItemParam(pItemParam);
            rItemList::rItemParam* prItemParam = pItemParam->getItemParam();
            if (prItemParam == nullptr) {
                return;
            }
            if (sPlayerManager::getInstance()->isItemSealMyPlayer() && cGUIUtility::IsItemEnableSeal(prItemParam)) {
                return;
            }
            Item.setResourceParam(prItemParam);
            if (Item.isThrowItem()) {
                if (!static_cast<sAreaExt*>(sArea::getInstance())->isLobby() && sArea::getInstance()->getArea(2) != nullptr && !static_cast<aStage*>(sArea::getInstance()->getArea(2))->isBase() && !static_cast<sGUIExt*>(sGUI::getInstance())->isPlActThrow(Item.getUID())) {
                    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
                    if (pPlayer != nullptr) {
                        pPlayer->requestThrowItem(Item.getItemNo(), Item.getUID());
                    }
                }
            } else if (Item.isUse()) {
                nItem::E_STORAGE_TYPE eStorage = sItemManager::getInstance()->getItemNetStorageType(static_cast<nCharacterData::ITEM_BAG_TYPE>(pItemBag->getTargetNo()), pItemBag->getStorageCategotyToItemCategory(prItemParam->getItemCategory()));
                Item.setBagType(eStorage);
                Item.use();
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20);
            }
            break;
        }
        }
    } else {
        switch (mCurrentSCMEditData.mType) {
        case cCharacterData::SCM::EXECTYPE_MENU:
            setSCMEditDataCurrent(uPageIdx, uBtnIdx, bKB);
            break;
        case cCharacterData::SCM::EXECTYPE_USEITEM:
            setSCMEditDataCurrent(uPageIdx, uBtnIdx, bKB);
            break;
        }
        if (bKB) {
            saveSCMEditData();
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 17);
    }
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

void sGUIExt::cSCM::setSCMEditDataCurrent(u32 uPage, u32 uKey, bool bKB) {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    cCharacterData::SCM::stScmPltArrayList& ScmPltList = pData->getPltScmWork();
    if (uPage >= 3 || uKey >= 4) {
        return;
    }
    if (!bKB) {
        mSCMEditData[uPage][uKey].mState = (mSCMEditData[uPage][uKey].mState + 1) % SCMEDIT_STATE_MAX;
        if (mSCMEditData[uPage][uKey].mState == SCMEDIT_STATE_DELETE && mSCMEditData[uPage][uKey].mType == 0) {
            mSCMEditData[uPage][uKey].mState = SCMEDIT_STATE_NONE;
        }
        if (mSCMEditData[uPage][uKey].mState == SCMEDIT_STATE_NONE && ScmPltList[uPage][uKey].mExecType == 0) {
            mSCMEditData[uPage][uKey].mState = SCMEDIT_STATE_EDIT;
        }
    } else {
        mSCMEditData[uPage][uKey].mState = SCMEDIT_STATE_EDIT;
        if (mCurrentSCMEditData.mType == mSCMEditData[uPage][uKey].mType && mCurrentSCMEditData.mMsgId == mSCMEditData[uPage][uKey].mMsgId && mCurrentSCMEditData.mU32Data == mSCMEditData[uPage][uKey].mU32Data && mCurrentSCMEditData.mF32Data == mSCMEditData[uPage][uKey].mF32Data) {
            mSCMEditData[uPage][uKey].mState = SCMEDIT_STATE_DELETE;
        }
    }
    switch (mSCMEditData[uPage][uKey].mState) {
    case SCMEDIT_STATE_NONE:
        mSCMEditData[uPage][uKey].mType = ScmPltList[uPage][uKey].mExecType;
        mSCMEditData[uPage][uKey].mMsgId = uGUIGameMenu::getMsgIdxFromSCMMenuId(ScmPltList[uPage][uKey].mMenuId);
        mSCMEditData[uPage][uKey].mU32Data = ScmPltList[uPage][uKey].mU32Data;
        mSCMEditData[uPage][uKey].mF32Data = ScmPltList[uPage][uKey].mF32Data;
        break;
    case SCMEDIT_STATE_EDIT:
        mSCMEditData[uPage][uKey].mType = mCurrentSCMEditData.mType;
        mSCMEditData[uPage][uKey].mMsgId = mCurrentSCMEditData.mMsgId;
        mSCMEditData[uPage][uKey].mU32Data = mCurrentSCMEditData.mU32Data;
        mSCMEditData[uPage][uKey].mF32Data = mCurrentSCMEditData.mF32Data;
        break;
    case SCMEDIT_STATE_DELETE:
        mSCMEditData[uPage][uKey].mType = 0;
        mSCMEditData[uPage][uKey].mMsgId = 0xFFFFFFFF;
        mSCMEditData[uPage][uKey].mU32Data = 0;
        mSCMEditData[uPage][uKey].mF32Data = 0.0f;
        break;
    }
}

__attribute__((weak)) void sGUIExt::cSCM::execSCCPlt(u32 uPageIdx, u32 uBtnIdx, u32 uMode, bool bKB) {
    DDON_STUB("sGUIExt::cSCM::execSCCPlt")
    /* stub */
}

void sGUIExt::cSCM::setSCCEditDataCurrent(u32 uPage, u32 uKey, bool bKB) {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    cCharacterData::SCM::stSccPltArrayList& SccPltList = pData->getPltSccWork();
    if (uPage >= 3 || uKey >= 8) {
        return;
    }
    if (!bKB) {
        mSCCEditData[uPage][uKey].mState = (mSCCEditData[uPage][uKey].mState + 1) % SCMEDIT_STATE_MAX;
        if (mSCCEditData[uPage][uKey].mState == SCMEDIT_STATE_DELETE && mSCCEditData[uPage][uKey].mType == 0) {
            mSCCEditData[uPage][uKey].mState = SCMEDIT_STATE_NONE;
        }
        if (mSCCEditData[uPage][uKey].mState == SCMEDIT_STATE_NONE && SccPltList[uPage][uKey].mType == 0) {
            mSCCEditData[uPage][uKey].mState = SCMEDIT_STATE_EDIT;
        }
    } else {
        mSCCEditData[uPage][uKey].mState = SCMEDIT_STATE_EDIT;
        if (mCurrentSCCEditData.mType == mSCCEditData[uPage][uKey].mType && mCurrentSCCEditData.mCtgr == mSCCEditData[uPage][uKey].mCtgr && mCurrentSCCEditData.mId == mSCCEditData[uPage][uKey].mId) {
            mSCCEditData[uPage][uKey].mState = SCMEDIT_STATE_DELETE;
        }
    }
    switch (mSCCEditData[uPage][uKey].mState) {
    case SCMEDIT_STATE_NONE:
        mSCCEditData[uPage][uKey].mType = SccPltList[uPage][uKey].mType;
        mSCCEditData[uPage][uKey].mCtgr = SccPltList[uPage][uKey].mCtgr;
        mSCCEditData[uPage][uKey].mId = SccPltList[uPage][uKey].mId;
        break;
    case SCMEDIT_STATE_EDIT:
        mSCCEditData[uPage][uKey].mType = mCurrentSCCEditData.mType;
        mSCCEditData[uPage][uKey].mCtgr = mCurrentSCCEditData.mCtgr;
        mSCCEditData[uPage][uKey].mId = mCurrentSCCEditData.mId;
        break;
    case SCMEDIT_STATE_DELETE:
        mSCCEditData[uPage][uKey].mType = 0;
        mSCCEditData[uPage][uKey].mCtgr = 0;
        mSCCEditData[uPage][uKey].mId = 0;
        break;
    }
}

sGUIExt::cChat::~cChat() {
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

void sGUIExt::cChat::deleteCh(u32 uIdx) {
    u32 uChNum = getEnableChNum();
    if (uIdx < CH_CUSTOM0 || uIdx >= uChNum || uIdx >= CH_MAX) {
        return;
    }
    for (u32 i = uIdx; i < uChNum; i++) {
        if (i + 1 < uChNum) {
            memcpy(&mCh[i], &mCh[i + 1], sizeof(stChannel));
        } else {
            memset(mCh[i].mName, 0, sizeof(mCh[i].mName));
            mCh[i].mFilterBit = 0;
        }
    }
    setCustomChToCharData();
}

u32 sGUIExt::cChat::getEnableChNum() {
    u32 uNum = 0;
    for (u32 i = 0; i < CH_MAX; i++) {
        if (mCh[i].mName[0] != '\0' && mCh[i].mFilterBit > 0) {
            uNum++;
        }
    }
    return uNum;
}

void sGUIExt::cChat::setCustomChToCharData() {
    sGame* t0 = sGame::getInstance();
    snprintf(&t0->mCharData.mCharData.mChatCstmCh[0].mName[0], 16ul, "%s", &mCh[2].mName[0]);
    t0->mCharData.mCharData.mChatCstmCh[0].mBit = mCh[2].mFilterBit;
    sGame* t2 = sGame::getInstance();
    snprintf(&t2->mCharData.mCharData.mChatCstmCh[1].mName[0], 16ul, "%s", &mCh[3].mName[0]);
    t2->mCharData.mCharData.mChatCstmCh[1].mBit = mCh[3].mFilterBit;
}

u32 sGUIExt::cChat::getChFilterSEId(u32 uType) {
    u32 tblSEId[] = {0, 431, 432, 433, 434, 435, 436, 437, 438};
    if (uType >= sizeof(tblSEId) / sizeof(tblSEId[0])) {
        return tblSEId[0];
    }
    return tblSEId[uType];
}

__attribute__((weak)) MtVector4 sGUIExt::cChat::getLogColorScale(s32 sFilterType) {
    DDON_STUB("sGUIExt::cChat::getLogColorScale")
    __builtin_unreachable();
}

u32 sGUIExt::cChat::getSEIdFromCFG(s32 sFilterType) {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    return getChFilterSEId(pData->mCharData.mOption.mChatChFilterSE[getCCFFromCFG(sFilterType)]);
}

sGUIExt::cMap::cMap() {
    mMapGrid.setAutoDelete(true);
    mMapGrid.deleteAll(true);
    mMarkerSaveArray.setAutoDelete(true);
    mMarkerSaveArray.deleteAll(true);
    mpMSData = nullptr;
    mpGUIMap = nullptr;
    mPosFocus = MtVector3(0.0f, 0.0f, 0.0f);
    mPosCenter = MtVector3(0.0f, 0.0f, 0.0f);
    for (u32 i = 0; i < 3; i++) {
        mPosPLFreeMarker[i] = MtVector3(0.0f, 0.0f, 0.0f);
        mStageNoPLFreeMarker[i] = 0;
        mGroupNoPLFreeMarker[i] = -1;
        mIsThereLeader[i] = false;
    }
    mReloadDist.x = 0.0f;
    mReloadDist.y = 0.0f;
    mMapWndwPos.x = 0.0f;
    mMapWndwPos.y = 0.0f;
    mMapWndwSize.x = 0.0f;
    mMapWndwSize.y = 0.0f;
    mMapLimit.x = 0.0f;
    mMapLimit.y = 0.0f;
    mPos2CenterStay = MtVector2(0.0f, 0.0f);
    mPos2CenterLimit = MtVector2(0.0f, 0.0f);
    mPos2CenterMenuOfsReq = MtVector2(0.0f, 0.0f);
    mPos2CenterMenuOfs = MtVector2(0.0f, 0.0f);
    mPos2LoadCenter = MtVector2(0.0f, 0.0f);
    mPos2CenterOfs = MtVector2(0.0f, 0.0f);
    mPos2Center = MtVector2(0.0f, 0.0f);
    mSizeS = MtSize(160, 160);
    mSizeL = MtSize(432, 370);
    mSizeMenu = MtSize(1140, 610);
    mMapReducedRate = 2.8444444444444446;
    mFieldReducedRate = 0.8982456140350877;
    mFieldWReducedRate = 0.22456140350877193;
    mPartsReducedRate = 2.8444444444444446;
    mReducedScale = 1.0;
    mDistLimit = 0.0f;
    mRateDistLimit = 0.75f;
    mCntSendFreeMarker = 0.0f;
    mMapZoomRate = 1.0f;
    mMapZoomRateSave = 1.0f;
    mMapType = MAPTYPE_CURRENT;
    mMapTypeOld = MAPTYPE_CURRENT;
    mMapLandType = LAND_RESTANIA;
    mMapLandTypeOld = LAND_RESTANIA;
    mTargetStageOld = 0;
    mModeMini = MODEMINI_S;
    mGridType = GRIDTYPE_NORMAL;
    mTargetStage = 0;
    mMapLMWorldType = 0;
    mMapMSDataStage = 0;
    mFloorIdOld = cGUIFloorManager::DISABLE_FLOOR;
    mSpType = 0;
    mEditFreeMarkerIdx = 0;
    mSdlIdQstFocus = 0;
    mSdlIdQstFocusAreaMaster = 0;
    mVisibleMask = true;
    mIsReloadForce = false;
    mAlpha = 255;
    mArcTicketFloor = sArchiveManager::INVALID_TICKET;
    mArcLoadEnd = true;
    mIsReloadGridMapTex = false;
    mIsBeforeCreateGrid = false;
    mIsUpdateQuestMarker = false;
    mIsReloadFloor = false;
    mIsTexReleaseWait = false;
    mIsWorldOfsUpd = false;
    mIsWorldOfs = false;
    mIsCtrlMap = false;
    mIsReqSendFreeMarker = false;
    mIsKeepPosFocus = false;
    mIsPosFocus = false;
    mIsDragMap = false;
    mArcTicketLMField = sArchiveManager::INVALID_TICKET;
    mArcLMFieldLoadEnd = true;
    mArcTicketMSData = sArchiveManager::INVALID_TICKET;
    mArcMSDataLoadEnd = true;
    mRno = 0;
    mIsUsageStage = false;
    mIsFollowPlPos = true;
    mIsStayPlPos = false;
    for (u32 i = 0; i < 3; i++) {
        mIsSendReservFreeMarker[i] = false;
    }
    mpFloorManager = new (16u) cGUIFloorManager();
    mVisibleTreasureDistance = 1000;
    mVisibleTreasureDistanceField = 3000;
    mUseAlpha = false;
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

void sGUIExt::cMap::updateQuestMarkerList() {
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

__attribute__((weak)) void sGUIExt::cMap::updateMSDate() {
    DDON_STUB("sGUIExt::cMap::updateMSDate")
    /* stub */
}

MtVector3 sGUIExt::cMap::getAdjoinInfoPos(s32 sStageNo) {
    sMarker* t0 = sMarker::getInstance();
    if (t0->hasChangedFieldAreaResource()) {
        sMarker* t2 = sMarker::getInstance();
        sGame* t3 = sGame::getInstance();
        s32 t4 = t3->getStageNo();
        const nMarker::cMarkerInfo* pMarkerInfo = t2->getFieldAreaAdjoinMarkerInfo(t4);
        if (pMarkerInfo != nullptr) {
            const nMarker::cMarkerInfo::Vector3Array& t6 = pMarkerInfo->getPosList();
            const u32 t8 = t6.mLength;
            if (t8 != 0) {
                const nMarker::cMarkerInfo::Vector3Array& t9 = pMarkerInfo->getPosList();
                MtObject* * t11 = t9.mpArray;
                MtObject* t12 = *t11;
                return static_cast<nMarker::cMarkerInfo::cVector3*>(t12)->nMarker::cMarkerInfo::cVector3::operator MtVector3();
            } else {
                return MtVector3::Zero;
            }
        } else {
            return MtVector3::Zero;
        }
    } else {
        return MtVector3::Zero;
    }
}

MtVector2 sGUIExt::cMap::getMapPos(const MtVector3& vPos, f32 fScale, f32 fRot, bool notCast) {
    MtVector2 vPos2D(0.0f, 0.0f);
    MtVector3 vPos3D(vPos);
    switch (mMapType) {
    case 0:
        if (static_cast<sAreaExt*>(sArea::getInstance())->isField() && !notCast) {
            vPos3D = sWorldOffset::getInstance()->getRealPos(vPos);
        }
        break;
    case 1:
        vPos3D = sWorldOffset::getInstance()->getRealPos(vPos);
        break;
    case 2:
        vPos3D = sWorldOffset::getInstance()->getRealPos(vPos);
        break;
    default:
        if (isFieldMap() && !notCast) {
            vPos3D = sWorldOffset::getInstance()->getRealPos(vPos);
        }
        break;
    }
    double scale = static_cast<double>(fScale) * mReducedScale;
    vPos2D.x = vPos3D.x * static_cast<f32>(scale);
    vPos2D.y = vPos3D.z * static_cast<f32>(scale);
    vPos2D += mPos2CenterOfs;
    return vPos2D;
}

s32 sGUIExt::cMap::getQuestMarkerIndexFromSdlId(u32 sdlId) {
    const u32 nowLandId = sGame::getInstance()->getLandIdFromStage(static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo());
    s32 index = -1;
    const MtTypedArray<nQuest::cQuestMarker>& aryQuestMarker = sQuestManagerExt::getInstance()->getQuestMarkerForMap();
    for (u32 i = 0; i < aryQuestMarker.length(); i++) {
        nQuest::SCHEDULE_ID sdlIdSearch = aryQuestMarker[i]->getScheduleId();
        if (static_cast<u32>(sdlIdSearch) == sdlId) {
            if (nowLandId == sGame::getInstance()->getLandIdFromStage(aryQuestMarker[i]->getStageNo())) {
                index = i;
                break;
            }
            if (index == -1) {
                index = i;
            }
        }
    }
    return index;
}

bool sGUIExt::cMap::isEnableQuestHintIcon(u32 scheduleId, s32 questStageNo) {
    if (isQuestHintIcon(scheduleId, questStageNo)) {
        if ((static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapType() - 1u) <= 1u) {
            s32 t0 = mMapLandType;
            if (t0 == static_cast<int>(sGame::getInstance()->getLandIdFromStage(questStageNo))) {
                if (questStageNo == 100) {
                    return true;
                } else {
                    if ((mMapType == 0) && static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                        return true;
                    }
                    if ((mMapType - 1u) <= 1u) {
                        return true;
                    } else {
                        if (mMapType == 3) {
                            if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() != nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->isField(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage())) {
                                    return true;
                                }
                            }
                        }
                        return false;
                    }
                }
            } else {
                return false;
            }
        } else {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapType() == 3) {
                s32 stageNo = mTargetStage;
                if (stageNo == questStageNo) {
                    return true;
                } else {
                    if ((mMapType == 0) && static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                        return true;
                    }
                    if ((mMapType - 1u) <= 1u) {
                        return true;
                    } else {
                        if (mMapType == 3) {
                            if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() != nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->isField(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage())) {
                                    return true;
                                }
                            }
                        }
                        return false;
                    }
                }
            } else {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getMapType() != 0) {
                    if (questStageNo == -1) {
                        return true;
                    } else {
                        if ((mMapType == 0) && static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                            return true;
                        }
                        if ((mMapType - 1u) <= 1u) {
                            return true;
                        } else {
                            if (mMapType == 3) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() != nullptr) {
                                    if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->isField(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage())) {
                                        return true;
                                    }
                                }
                            }
                            return false;
                        }
                    }
                } else {
                    if (sArea::getInstance() == nullptr) {
                        if (questStageNo == 0) {
                            return true;
                        } else {
                            if ((mMapType == 0) && static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                                return true;
                            }
                            if ((mMapType - 1u) <= 1u) {
                                return true;
                            } else {
                                if (mMapType == 3) {
                                    if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() != nullptr) {
                                        if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->isField(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage())) {
                                            return true;
                                        }
                                    }
                                }
                                return false;
                            }
                        }
                    } else {
                        if (sArea::getInstance()->mpArea[2] == nullptr) {
                            if (questStageNo == 0) {
                                return true;
                            }
                        } else {
                            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageNo() == questStageNo) {
                                return true;
                            }
                        }
                        if ((mMapType == 0) && static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                            return true;
                        }
                        if ((mMapType - 1u) <= 1u) {
                            return true;
                        } else {
                            if (mMapType == 3) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() != nullptr) {
                                    if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->isField(static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getTargetStage())) {
                                        return true;
                                    }
                                }
                            }
                            return false;
                        }
                    }
                }
            }
        }
    } else {
        return false;
    }
}

MtVector2 sGUIExt::cMap::getPos2SetQuestHintDiscoveredOfs(u32 uSdlId, bool bField) {
    s32 sDiameter = bField ? 35001 : 15001;
    s32 seedX = bField ? 2754 : 918;
    s32 seedY = bField ? 261 : 87;
    s32 sRadius = static_cast<u32>(sDiameter) / 2;
    f32 fPosX = static_cast<f32>(static_cast<s32>(uSdlId * uSdlId * seedX % sDiameter)) - static_cast<f32>(sRadius);
    f32 fPosY = static_cast<f32>(static_cast<s32>(uSdlId * uSdlId * seedY % sDiameter)) - static_cast<f32>(sRadius);
    return MtVector2(fPosX, fPosY);
}

bool sGUIExt::cMap::createFloorNormal() {
    if (mpFloorManager == nullptr) {
        return false;
    }
    MtString MdlName;
    if (!getMapFilePath(MdlName)) {
        return false;
    }
    if (mArcLoadEnd && mArcTicketFloor == sArchiveManager::INVALID_TICKET) {
        MT_CTSTR pMdlName = MdlName;
        if (!sArchiveManager::getInstance()->isEnableArcTag(rArchiveListArray::convTagId(pMdlName))) {
            return false;
        }
        mArcTicketFloor = sArchiveManager::getInstance()->IssueTicket();
        sArchiveManager::getInstance()->addTagEx(mArcTicketFloor, rArchiveListArray::convTagId(pMdlName));
        sArchiveManager::getInstance()->attestationTicket(mArcTicketFloor);
        mArcLoadEnd = false;
        return false;
    }
    if (!sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicketFloor)) {
        return false;
    }
    MT_CHAR MdlNameBuf[PATHBUF_MAX] = {};
    MT_CTSTR pMdlName = MdlName;
    strncpy(MdlNameBuf, pMdlName, PATHBUF_MAX - 1);
    MtString ResSearchName;
    ResSearchName.format("RES_ID_%s_GMP", cGUIUtility::toUpperString(MdlNameBuf));
    rGUIMapSetting* pRes = static_cast<rGUIMapSetting*>(sArchiveManager::getInstance()->createRes(
        rArchiveListArray::convTagId(pMdlName),
        rArchiveListArray::convSearchId(ResSearchName), 1, false));
    if (pRes != nullptr) {
        mUseAlpha = pRes->getUseIdTex();
    }
    mpFloorManager->add(pRes, -1);
    if (pRes != nullptr) {
        pRes->release();
    }
    if (mArcTicketFloor != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mArcTicketFloor);
        mArcTicketFloor = sArchiveManager::INVALID_TICKET;
    }
    mArcLoadEnd = true;
    return true;
}

bool sGUIExt::cMap::createFloorParts() {
    if (mpFloorManager == nullptr) {
        return false;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() == nullptr) {
        return false;
    }
    u32 uPartsNum;
    if (mMapType == MAPTYPE_CURRENT) {
        uPartsNum = static_cast<sAreaExt*>(sArea::getInstance())->getPartsNum();
    } else if (mMapType == MAPTYPE_TGTSTG) {
        uPartsNum = static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->getPartsNum(mTargetStage);
    } else {
        return false;
    }
    if (mArcLoadEnd && mArcTicketFloor == sArchiveManager::INVALID_TICKET) {
        mArcTicketFloor = sArchiveManager::getInstance()->IssueTicket();
        for (u32 i = 0; i < uPartsNum; i++) {
            MT_CTSTR partsName = nullptr;
            if (mMapType == MAPTYPE_CURRENT) {
                partsName = static_cast<sAreaExt*>(sArea::getInstance())->getPartsFileName(i);
            } else if (mMapType == MAPTYPE_TGTSTG) {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() == nullptr) {
                    return false;
                }
                partsName = static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->getPartsFileName(mTargetStage, i);
            } else {
                return false;
            }
            if (partsName != nullptr) {
                MtString MdlName(partsName);
                if (MdlName.compare("") == 0) {
                    MdlName.format("pd_m_blank");
                }
                if (sArchiveManager::getInstance()->isEnableArcTag(rArchiveListArray::convTagId(MdlName))) {
                    mArcLoader.addTag(rArchiveListArray::convTagId(MdlName));
                }
            }
        }
        mArcLoader.loadReqTag();
        mArcLoadEnd = false;
        return false;
    }
    if (!mArcLoader.isLoadFinish()) {
        return false;
    }
    for (u32 i = 0; i < uPartsNum; i++) {
        MT_CTSTR partsName = nullptr;
        s32 groupNo = cGUIFloorManager::DISABLE_GROUP;
        if (mMapType == MAPTYPE_CURRENT) {
            partsName = static_cast<sAreaExt*>(sArea::getInstance())->getPartsFileName(i);
            groupNo = static_cast<sAreaExt*>(sArea::getInstance())->getPartsGroupNo(i);
        } else if (mMapType == MAPTYPE_TGTSTG) {
            partsName = static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->getPartsFileName(mTargetStage, i);
        } else {
            return false;
        }
        if (partsName != nullptr) {
            MtString MdlName(partsName);
            if (MdlName.compare("") == 0) {
                MdlName.format("pd_m_blank");
            }
            MT_CHAR MdlNameBuf[PATHBUF_MAX] = {};
            strncpy(MdlNameBuf, MdlName, PATHBUF_MAX - 1);
            MtString ResSearchName;
            ResSearchName.format("RES_ID_%s_GMP", cGUIUtility::toUpperString(MdlNameBuf));
            rGUIMapSetting* pRes = static_cast<rGUIMapSetting*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId(MdlName), rArchiveListArray::convSearchId(ResSearchName), 1, false));
            mpFloorManager->add(pRes, groupNo);
            if (pRes != nullptr) {
                pRes->release();
            }
        }
    }
    mpFloorManager->setFloorId(cGUIFloorManager::DISABLE_FLOOR);
    mpFloorManager->setFloorBaseIdOfs(0, 0);
    for (u32 i = 1; i < uPartsNum; i++) {
        MtVector3 vPosConnect(0.0f, 0.0f, 0.0f);
        if (mMapType == MAPTYPE_CURRENT) {
            if (sArea::getInstance()->getArea(2) != nullptr) {
                uStagePartsCtrl* pStagePartsCtrl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStagePartsCtrl();
                if (pStagePartsCtrl != nullptr) {
                    vPosConnect = pStagePartsCtrl->getStartPos(i);
                }
            }
        } else if (mMapType == MAPTYPE_TGTSTG) {
            vPosConnect = static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->getPartsConnectPos(mTargetStage, i);
        }
        u32 uHitPartsIdx = 0;
        u32 uHitIdx = 0;
        s32 sHitGroupNo = cGUIFloorManager::DISABLE_GROUP;
        s32 sFloorId = mpFloorManager->getFloorIdFromPos(vPosConnect, uHitPartsIdx, uHitIdx, sHitGroupNo, i - 1);
        if (sFloorId != cGUIFloorManager::DISABLE_FLOOR) {
            mpFloorManager->setFloorBaseIdOfs(i, sFloorId);
            mpFloorManager->setFloorId(sFloorId);
        }
    }
    if (mArcTicketFloor != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mArcTicketFloor);
        mArcTicketFloor = sArchiveManager::INVALID_TICKET;
    }
    mArcLoadEnd = true;
    return true;
}

__attribute__((weak)) void sGUIExt::cMap::createGridNormal() {
    DDON_STUB("sGUIExt::cMap::createGridNormal")
    /* stub */
}

__attribute__((weak)) void sGUIExt::cMap::createGridParts() {
    DDON_STUB("sGUIExt::cMap::createGridParts")
    /* stub */
}

void sGUIExt::cMap::loadTextureNormal() {
    if (mpFloorManager == nullptr) {
        return;
    }
    MtRect rect(static_cast<s32>(mPos2LoadCenter.x - mMapWndwSize.x / mMapZoomRate * 0.5f - mReloadDist.x),
                static_cast<s32>(mPos2LoadCenter.y - mMapWndwSize.y / mMapZoomRate * 0.5f - mReloadDist.y),
                static_cast<s32>(mPos2LoadCenter.x + mMapWndwSize.x / mMapZoomRate * 0.5f + mReloadDist.x),
                static_cast<s32>(mPos2LoadCenter.y + mMapWndwSize.x / mMapZoomRate * 0.5f + mReloadDist.y));
    s32 fTexSize = TEXSIZE_NORMALD;
    s32 sLPos = rect.l ? rect.l / fTexSize : 0;
    s32 sTPos = rect.t ? rect.t / fTexSize : 0;
    s32 sRPos = rect.r ? rect.r / fTexSize : 0;
    s32 sBPos = rect.b ? rect.b / fTexSize : 0;
    rect.l = sLPos < 0 ? 0 : (sLPos < static_cast<s32>(mpFloorManager->getTextureNumX(0) - 1) ? sLPos : mpFloorManager->getTextureNumX(0) - 1);
    rect.t = sTPos < 0 ? 0 : (sTPos < static_cast<s32>(mpFloorManager->getTextureNumY(0) - 1) ? sTPos : mpFloorManager->getTextureNumY(0) - 1);
    rect.r = sRPos < 0 ? 0 : (sRPos < static_cast<s32>(mpFloorManager->getTextureNumX(0) - 1) ? sRPos : mpFloorManager->getTextureNumX(0) - 1);
    rect.b = sBPos < 0 ? 0 : (sBPos < static_cast<s32>(mpFloorManager->getTextureNumY(0) - 1) ? sBPos : mpFloorManager->getTextureNumY(0) - 1);
    s32 sFloor = mpFloorManager->getFloorId();
    sFloor = getFloorIdTgtstg(sFloor);
    if (sFloor == cGUIFloorManager::DISABLE_FLOOR) {
        sFloor = 0;
    }
    for (u32 i = 0; i < mMapGrid.length(); i++) {
        cMapGrid* pMapGrid = mMapGrid.at(i);
        if (pMapGrid == nullptr) {
            continue;
        }
        if (pMapGrid->mRows >= static_cast<u32>(rect.l) && pMapGrid->mRows <= static_cast<u32>(rect.r) && pMapGrid->mCols >= static_cast<u32>(rect.t) && pMapGrid->mCols <= static_cast<u32>(rect.b) && pMapGrid->mFloorRef == sFloor) {
            if (pMapGrid->mpTexture == nullptr) {
                if (pMapGrid->mArcTicketTex == sArchiveManager::INVALID_TICKET) {
                    if (mArcLoadEnd && sArchiveManager::getInstance()->isEnableArcTag(rArchiveListArray::convTagId(pMapGrid->mArcPath))) {
                        pMapGrid->mArcTicketTex = sArchiveManager::getInstance()->IssueTicket();
                        sArchiveManager::getInstance()->addTagEx(pMapGrid->mArcTicketTex, rArchiveListArray::convTagId(pMapGrid->mArcPath));
                        sArchiveManager::getInstance()->attestationTicket(pMapGrid->mArcTicketTex);
                    }
                } else if (sArchiveManager::getInstance()->isTicketLoadFinish(pMapGrid->mArcTicketTex)) {
                    pMapGrid->mpTexture = static_cast<rTexture*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId(pMapGrid->mArcPath), rArchiveListArray::convSearchId("RES_ID_MAP00_TEX"), 1, false));
                    pMapGrid->mpFmd = static_cast<rFieldMapData*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId(pMapGrid->mArcPath), rArchiveListArray::convSearchId("RES_ID_MAP00_FMD"), 129, false));
                    if (pMapGrid->mpFmd != nullptr) {
                        pMapGrid->mpFmd->setupSpotMsgId();
                    }
                    if (pMapGrid->mArcTicketTex != sArchiveManager::INVALID_TICKET) {
                        sArchiveManager::getInstance()->returnTicket(pMapGrid->mArcTicketTex);
                        pMapGrid->mArcTicketTex = sArchiveManager::INVALID_TICKET;
                    }
                }
            }
        } else {
            if (pMapGrid->mpFmd != nullptr) {
                pMapGrid->mpFmd->release();
                pMapGrid->mpFmd = nullptr;
            }
            if (pMapGrid->mpTexture != nullptr) {
                pMapGrid->mpTexture->release();
                pMapGrid->mpTexture = nullptr;
            } else if (pMapGrid->mArcTicketTex != sArchiveManager::INVALID_TICKET) {
                sArchiveManager::getInstance()->annulmentTicketArchive(pMapGrid->mArcTicketTex);
                if (pMapGrid->mArcTicketTex != sArchiveManager::INVALID_TICKET) {
                    sArchiveManager::getInstance()->returnTicket(pMapGrid->mArcTicketTex);
                    pMapGrid->mArcTicketTex = sArchiveManager::INVALID_TICKET;
                }
            }
        }
    }
    for (u32 i = 0; i < mMapGrid.length(); i++) {
        cMapGrid* pMapGrid = mMapGrid.at(i);
        if (pMapGrid != nullptr && pMapGrid->mArcTicketTex != sArchiveManager::INVALID_TICKET) {
            mArcLoadEnd = false;
            return;
        }
    }
    mArcLoadEnd = true;
}

void sGUIExt::cMap::loadTextureParts() {
    if (mpFloorManager == nullptr) {
        return;
    }
    f32 fTexSize = static_cast<f32>(TEXSIZE_PARTSD);
    f32 fScreenWHelf = static_cast<f32>(TEXSIZE_NORMALD);
    f32 fScreenHHelf = static_cast<f32>(TEXSIZE_NORMALD);
    MtRect rect(
        static_cast<s32>(mPos2Center.x + mPos2CenterMenuOfs.x - fScreenWHelf - fTexSize),
        static_cast<s32>(mPos2Center.y + mPos2CenterMenuOfs.y - fScreenHHelf - fTexSize),
        static_cast<s32>(mPos2Center.x + mPos2CenterMenuOfs.x + fScreenWHelf + fTexSize),
        static_cast<s32>(mPos2Center.y + mPos2CenterMenuOfs.y + fScreenHHelf)
    );
    s32 sFloor = mpFloorManager->getFloorId();
    if (sFloor == cGUIFloorManager::DISABLE_FLOOR) {
        sFloor = 0;
    }
    s32 sGroup = mpFloorManager->getHitFloorGroupNo();
    u32 uTexLoadNum = 0;
    for (u32 i = 0; i < mMapGrid.length(); i++) {
        cMapGrid* pMapGrid = mMapGrid.at(i);
        if (pMapGrid == nullptr) {
            continue;
        }
        if (pMapGrid->mOfs.x + fTexSize >= rect.l &&
            pMapGrid->mOfs.y + fTexSize >= rect.t &&
            rect.r >= pMapGrid->mOfs.x &&
            rect.b >= pMapGrid->mOfs.y &&
            pMapGrid->mFloorRef == sFloor &&
            uTexLoadNum < 16 &&
            (pMapGrid->mFloorGroupNo == cGUIFloorManager::DISABLE_GROUP || pMapGrid->mFloorGroupNo == sGroup)) {
            if (pMapGrid->mpTexture == nullptr) {
                if (pMapGrid->mArcTicketTex == sArchiveManager::INVALID_TICKET) {
                    if (mArcLoadEnd) {
                        if (sArchiveManager::getInstance()->isEnableArcTag(rArchiveListArray::convTagId(pMapGrid->mArcPath))) {
                            pMapGrid->mArcTicketTex = sArchiveManager::getInstance()->IssueTicket();
                            sArchiveManager::getInstance()->addTagEx(pMapGrid->mArcTicketTex, rArchiveListArray::convTagId(pMapGrid->mArcPath));
                            sArchiveManager::getInstance()->attestationTicket(pMapGrid->mArcTicketTex);
                        }
                    }
                } else {
                    if (sArchiveManager::getInstance()->isTicketLoadFinish(pMapGrid->mArcTicketTex)) {
                        pMapGrid->mpTexture = static_cast<rTexture*>(sArchiveManager::getInstance()->createRes(
                            rArchiveListArray::convTagId(pMapGrid->mArcPath),
                            rArchiveListArray::convSearchId("RES_ID_MAP00_TEX"),
                            1,
                            false));
                        if (pMapGrid->mArcTicketTex != sArchiveManager::INVALID_TICKET) {
                            sArchiveManager::getInstance()->returnTicket(pMapGrid->mArcTicketTex);
                            pMapGrid->mArcTicketTex = sArchiveManager::INVALID_TICKET;
                        }
                    }
                }
            }
            uTexLoadNum++;
        } else {
            if (pMapGrid->mpTexture != nullptr) {
                pMapGrid->mpTexture->release();
                pMapGrid->mpTexture = nullptr;
            } else if (pMapGrid->mArcTicketTex != sArchiveManager::INVALID_TICKET) {
                sArchiveManager::getInstance()->annulmentTicketArchive(pMapGrid->mArcTicketTex);
                if (pMapGrid->mArcTicketTex != sArchiveManager::INVALID_TICKET) {
                    sArchiveManager::getInstance()->returnTicket(pMapGrid->mArcTicketTex);
                    pMapGrid->mArcTicketTex = sArchiveManager::INVALID_TICKET;
                }
            }
        }
    }
    for (u32 i = 0; i < mMapGrid.length(); i++) {
        cMapGrid* pMapGrid = mMapGrid.at(i);
        if (pMapGrid == nullptr) {
            continue;
        }
        if (pMapGrid->mArcTicketTex != sArchiveManager::INVALID_TICKET) {
            mArcLoadEnd = false;
            return;
        }
    }
    mArcLoadEnd = true;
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

u32 sGUIExt::cMap::getGridIdx(u32 uRows, u32 uCols, s32 sFloor) {
    if (mMapGrid.mLength != 0) {
        u32 i = 0;
        do {
            cMapGrid* pMapGrid = static_cast<cMapGrid*>(mMapGrid.mpArray[i]);
            if (pMapGrid != nullptr) {
                if (pMapGrid->mRows == uRows) {
                    if (pMapGrid->mCols == uCols) {
                        if (pMapGrid->mFloorRef == sFloor) {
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

bool sGUIExt::cMap::isFieldMapOnCurrent() {
    if (mMapType != 0) {
        return false;
    } else {
        return static_cast<sAreaExt*>(sArea::getInstance())->isField();
    }
}

s32 sGUIExt::cMap::getStageNoDisplayedMap() {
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

s32 sGUIExt::cMap::getFloorId() {
    return mpFloorManager != nullptr ? mpFloorManager->getFloorId() : cGUIFloorManager::DISABLE_FLOOR;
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

s32 sGUIExt::cMap::getFloorIdFromPos(const MtVector3& vPos, s32& groupNo) {
    if (mpFloorManager != nullptr) {
        u32 uHitPartsIdx = cGUIFloorManager::DISABLE_INDEX;
        u32 uHitIdx = cGUIFloorManager::DISABLE_INDEX;
        s32 sHitGroupNo = cGUIFloorManager::DISABLE_GROUP;
        s32 floorId = mpFloorManager->getFloorIdFromPos(vPos, uHitPartsIdx, uHitIdx, sHitGroupNo, -1);
        groupNo = sHitGroupNo;
        return floorId;
    }
    return cGUIFloorManager::DISABLE_FLOOR;
}

MtVector3 sGUIExt::cMap::getRealPos(const MtVector2& vPos, f32 fScale, f32 fRot) {
    MtVector3 vPos3D;
    const f32 t0 = vPos.x;
    const f32 t1 = vPos.y;
    vPos3D.z = 0.0f;
    vPos3D.pad_ = 0.0f;
    vPos3D.x = 0.0f;
    vPos3D.y = 0.0f;
    if (mReducedScale != 0.0) {
        if (fScale != 0.0f) {
            vPos3D.x = static_cast<float>((static_cast<double>(t0) / mReducedScale) / static_cast<double>(fScale));
            vPos3D.z = static_cast<float>((static_cast<double>(t1) / mReducedScale) / static_cast<double>(fScale));
        }
    }
    return vPos3D;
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

bool sGUIExt::cMap::getMapFilePath(MtString& path) {
    switch (mMapType) {
    case MAPTYPE_CURRENT:
        if (sArea::getInstance()->getArea(2) == nullptr) {
            return false;
        }
        if (isFieldMap()) {
            switch (mMapLandType) {
            case LAND_RESTANIA:
                path = "field000_m00";
                break;
            case LAND_ISLAND:
                path = "field003_m00";
                break;
            case LAND_FINDAM:
                path = "field004_m00";
                break;
            }
        } else {
            const rStageInfo* pStageInfo = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageInfo();
            if (pStageInfo == nullptr) {
                return false;
            }
            const rScheduler* pSdl = pStageInfo->getScrScheduler();
            if (pSdl == nullptr) {
                return false;
            }
            MT_CTSTR fileName = pStageInfo->getAnotherMapName();
            if (fileName != nullptr && fileName[0] != '\0') {
                path = pStageInfo->getAnotherMapName();
            } else {
                path = strrchr(pSdl->getPath(), '\\') != nullptr ? strrchr(pSdl->getPath(), '\\') + 1 : pSdl->getPath();
            }
        }
        break;
    case MAPTYPE_FIELD:
        switch (mMapLandType) {
        case LAND_RESTANIA:
            path = "field000_m00";
            break;
        case LAND_ISLAND:
            path = "field003_m00";
            break;
        case LAND_FINDAM:
            path = "field004_m00";
            break;
        }
        break;
    case MAPTYPE_WFIELD:
        switch (mMapLandType) {
        case LAND_RESTANIA:
            path = "sfield000_m00";
            break;
        case LAND_ISLAND:
            path = "sfield003_m00";
            break;
        case LAND_FINDAM:
            path = "sfield004_m00";
            break;
        }
        break;
    case MAPTYPE_TGTSTG: {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap() == nullptr) {
            return false;
        }
        path = static_cast<sGUIExt*>(sGUI::getInstance())->getStageMap()->getPartsFileName(mTargetStage, 0);
        u32 fieldId = sMarker::getInstance()->getFieldAreaIdFromStageList(mTargetStage);
        u32 stageNo = sMarker::getInstance()->getStageNoFromFieldAreaId(fieldId, 0);
        switch (stageNo) {
        case 410:
            path = "field001_m00";
            break;
        case 418:
            path = "field002_m01";
            break;
        }
        break;
    }
    default:
        return false;
    }
    return true;
}

void sGUIExt::cMap::reqSendReservFreeMarkerAll() {
    mIsSendReservFreeMarker[2] = true;
    mIsSendReservFreeMarker[0] = true;
    mIsSendReservFreeMarker[1] = true;
}

void sGUIExt::cMap::clearSendReservFreeMarkerIdx() {
    mIsSendReservFreeMarker[2] = false;
    mIsSendReservFreeMarker[0] = false;
    mIsSendReservFreeMarker[1] = false;
}

u32 sGUIExt::cMap::getSendReservFreeMarkerNum() {
    return static_cast<u32>((mIsSendReservFreeMarker[0] + mIsSendReservFreeMarker[1]) + mIsSendReservFreeMarker[2]);
}

void sGUIExt::cMap::setQuestFocus(u32 uSdlId, bool bKeep) {
    mSdlIdQstFocus = uSdlId;
    mSdlIdQstFocusAreaMaster = uSdlId;
    mIsKeepPosFocus = bKeep;
}

bool sGUIExt::cMap::isQuestHintIcon(u32 scheduleId, s32 questStageNo) {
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

bool sGUIExt::cMap::addMarkerSave(sGUIExt::cMap::cMarkerSave* addMarker) {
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

sGUIExt::cMap::cMapGrid::~cMapGrid() {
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

sGUIExt::cDivItemIcon::~cDivItemIcon() {
    sGUIExt::cDivItemIcon::clear();
}

void sGUIExt::cDivItemIcon::cItemIcon::loadArchive(u32 uIconNo) {
    MtStringEx<64> strArcName;
    strArcName.format("ii%06d", uIconNo);
    sArchiveManager* t0 = sArchiveManager::getInstance();
    if (!t0->isEnableArcTag(rArchiveListArray::convTagId(&strArcName.mStr[0]))) {
        return;
    }
    mEnable = true;
    mIconNo = uIconNo;
    TICKET t1 = sArchiveManager::getInstance()->IssueTicket();
    mArcTicketTex = t1;
    sArchiveManager* t2 = sArchiveManager::getInstance();
    t2->addTagEx(t1, rArchiveListArray::convTagId(&strArcName.mStr[0]));
    sArchiveManager::getInstance()->attestationTicket(mArcTicketTex);
    mIsLoading = true;
}

void sGUIExt::cDivItemIcon::cItemIcon::loadTexture() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicketTex != t0) {
        if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicketTex)) {
            MtStringEx<64> strArcName;
            strArcName.format("ii%06d", mIconNo);
            sArchiveManager* t2 = sArchiveManager::getInstance();
            ARC_TAGID t3 = rArchiveListArray::convTagId(&strArcName.mStr[0]);
            mpTexture = static_cast<rTexture*>(t2->createRes(t3, rArchiveListArray::convSearchId("RES_ID_ITEMICON00_TEX"), 1u, false));
            if (t0 != mArcTicketTex) {
                sArchiveManager::getInstance()->returnTicket(mArcTicketTex);
                mArcTicketTex = t0;
            }
            mIsLoading = false;
        }
    } else {
        mIsLoading = false;
    }
}

rTexture* sGUIExt::cDivItemIcon::getItemIconTex(u32 uIconNo, u32& uIdx) {
    if (mRno != RNO_MOVE) {
        return nullptr;
    }
    cAutoCriticalSection cs(this);
    if (uIdx < 128) {
        cItemIcon& icon = mItemIcon[uIdx];
        if (icon.mEnable && icon.mIconNo == uIconNo) {
            return icon.mpTexture;
        }
    } else {
        for (u32 i = 0; i < 128; i++) {
            cItemIcon& icon = mItemIcon[i];
            if (icon.mEnable && icon.mIconNo == uIconNo) {
                icon.mRefCount++;
                uIdx = i;
                return icon.mpTexture;
            }
        }
    }
    MtStringEx<64> strArcName;
    strArcName.format("ii%06d", uIconNo);
    if (!sArchiveManager::getInstance()->isEnableArcTag(rArchiveListArray::convTagId(strArcName))) {
        return nullptr;
    }
    for (u32 i = 0; i < 128; i++) {
        cItemIcon& icon = mItemIcon[i];
        if (!icon.mEnable) {
            icon.release();
            icon.loadArchive(uIconNo);
            mLoadingItemIcon.add(&icon);
            icon.mRefCount++;
            uIdx = i;
            return nullptr;
        }
    }
    for (u32 i = 0; i < 128; i++) {
        cItemIcon& icon = mItemIcon[i];
        if (icon.mRefCount == 0) {
            icon.release();
            icon.loadArchive(uIconNo);
            mLoadingItemIcon.add(&icon);
            icon.mRefCount++;
            uIdx = i;
            return nullptr;
        }
    }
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

sGUIExt::cDivItemIcon::cItemIcon::~cItemIcon() {
}

sGUIExt::cChatMacro::cChatMacro() {
    mCmdNum = 0;
    mCmdF = 0;
    mpArgStr = nullptr;
    memset(execCmd, 0, sizeof(execCmd));
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdNONE;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdHELP;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdLOGOUT;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdINVITE;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdCHAT_AD_SAY;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdCHAT_AD_SHOUT;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdCHAT_AD_PARTY;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdCHAT_AD_TELL;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdCHAT_AD_CLAN;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdCHAT_AD_GROUP;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0000;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0001;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0002;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0003;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0004;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0005;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0006;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0007;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0008;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0009;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0010;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0011;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0012;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0013;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0014;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0015;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0016;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0017;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0018;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0019;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0020;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0021;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0022;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0023;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0024;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0025;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0026;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0027;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0028;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0029;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0030;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0031;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0032;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0033;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0034;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0035;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0036;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0037;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0038;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0039;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0040;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0041;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0042;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0043;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0044;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0045;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0046;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0047;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0048;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0049;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0050;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0051;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0052;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0053;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0054;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0055;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0056;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0057;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0058;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0059;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0060;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0061;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0062;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0063;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0064;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0065;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0066;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0067;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0068;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0069;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0070;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0071;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0072;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0073;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0074;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0075;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0076;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0077;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0078;
    execCmd[mCmdNum++] = &sGUIExt::cChatMacro::cmdEMOT_0079;
}

bool sGUIExt::cChatMacro::cmdNONE(MT_CHAR* pMsgSrc) {
    sChat* t0 = sChat::getInstance();
    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    if (t1 != nullptr) {
        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
        if (t2 != nullptr) {
            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
        return false;
    } else {
        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        return false;
    }
}

bool sGUIExt::cChatMacro::cmdHELP(MT_CHAR* pMsgSrc) {
    MT_CHAR* pMsgArg;
    u32 uHelpMsgId = analyzeCmdPart(pMsgSrc, pMsgArg, 1);
    rGUIMessage* pHelpMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgChatMacroHelp();
    if (pHelpMsg != nullptr && pHelpMsg->getMessageNum() != 0 && uHelpMsgId < pHelpMsg->getMessageNum()) {
        MT_CTSTR pMsg = pHelpMsg->getMessage(uHelpMsgId);
        sChat::getInstance()->addMessage(pMsg, 0x14, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
    }
    return false;
}

bool sGUIExt::cChatMacro::cmdLOGOUT(MT_CHAR* pMsgSrc) {
    u32 uMenuId = uGUIGameMenu::getSCMMenuIdFromMsgIdx(19);
    bool bGameMenuOpenEnable = static_cast<sGUIExt*>(sGUI::getInstance())->isGameMenuOpenEnable(false);
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableMenuUI()) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF == sGUIExt::MENUIF_CHATACTIVE) {
            bGameMenuOpenEnable = true;
        }
    }
    if (!bGameMenuOpenEnable || uMenuId == static_cast<u32>(-1)) {
        setChatErrorCmd();
        return false;
    }
    orCmdF(CMD_LOGOUT);
    static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.reqMenuUI(uMenuId);
    static_cast<sGUIExt*>(sGUI::getInstance())->reqChatNActive(false, false);
    return false;
}

bool sGUIExt::cChatMacro::cmdINVITE(MT_CHAR* pMsgSrc) {
    return false;
}

bool sGUIExt::cChatMacro::cmdCHAT_AD_SAY(MT_CHAR* pMsgSrc) {
    return cmdCHAT_AD(pMsgSrc, sChat::CHAT_AREA_SAY);
}

bool sGUIExt::cChatMacro::cmdCHAT_AD_SHOUT(MT_CHAR* pMsgSrc) {
    return cmdCHAT_AD(pMsgSrc, sChat::CHAT_AREA_SHOUT);
}

bool sGUIExt::cChatMacro::cmdCHAT_AD_PARTY(MT_CHAR* pMsgSrc) {
    return cmdCHAT_AD(pMsgSrc, sChat::CHAT_AREA_PARTY);
}

bool sGUIExt::cChatMacro::cmdCHAT_AD_TELL(MT_CHAR* pMsgSrc) {
    sChat* t0 = sChat::getInstance();
    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    if (t1 != nullptr) {
        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
        if (t2 != nullptr) {
            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
        return false;
    } else {
        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        return false;
    }
}

bool sGUIExt::cChatMacro::cmdCHAT_AD_CLAN(MT_CHAR* pMsgSrc) {
    return cmdCHAT_AD(pMsgSrc, sChat::CHAT_AREA_CLAN);
}

bool sGUIExt::cChatMacro::cmdCHAT_AD_GROUP(MT_CHAR* pMsgSrc) {
    return cmdCHAT_AD(pMsgSrc, sChat::CHAT_AREA_GROUP_00);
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

bool sGUIExt::cChatMacro::cmdEMOT_0072(MT_CHAR* pMsgSrc) {
    sChat* t0 = sChat::getInstance();
    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    if (t1 != nullptr) {
        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
        if (t2 != nullptr) {
            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
        return false;
    } else {
        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        return false;
    }
}

bool sGUIExt::cChatMacro::cmdEMOT_0073(MT_CHAR* pMsgSrc) {
    sChat* t0 = sChat::getInstance();
    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    if (t1 != nullptr) {
        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
        if (t2 != nullptr) {
            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
        return false;
    } else {
        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        return false;
    }
}

bool sGUIExt::cChatMacro::cmdEMOT_0074(MT_CHAR* pMsgSrc) {
    sChat* t0 = sChat::getInstance();
    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    if (t1 != nullptr) {
        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
        if (t2 != nullptr) {
            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
        return false;
    } else {
        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        return false;
    }
}

bool sGUIExt::cChatMacro::cmdEMOT_0075(MT_CHAR* pMsgSrc) {
    sChat* t0 = sChat::getInstance();
    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    if (t1 != nullptr) {
        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
        if (t2 != nullptr) {
            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
        return false;
    } else {
        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        return false;
    }
}

bool sGUIExt::cChatMacro::cmdEMOT_0076(MT_CHAR* pMsgSrc) {
    sChat* t0 = sChat::getInstance();
    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    if (t1 != nullptr) {
        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
        if (t2 != nullptr) {
            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
        return false;
    } else {
        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        return false;
    }
}

bool sGUIExt::cChatMacro::cmdEMOT_0077(MT_CHAR* pMsgSrc) {
    sChat* t0 = sChat::getInstance();
    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    if (t1 != nullptr) {
        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
        if (t2 != nullptr) {
            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
        return false;
    } else {
        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        return false;
    }
}

bool sGUIExt::cChatMacro::cmdEMOT_0078(MT_CHAR* pMsgSrc) {
    sChat* t0 = sChat::getInstance();
    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    if (t1 != nullptr) {
        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
        if (t2 != nullptr) {
            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
        return false;
    } else {
        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        return false;
    }
}

bool sGUIExt::cChatMacro::cmdEMOT_0079(MT_CHAR* pMsgSrc) {
    sChat* t0 = sChat::getInstance();
    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
    if (t1 != nullptr) {
        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
        if (t2 != nullptr) {
            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
        return false;
    } else {
        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        return false;
    }
}

sGUIExt::cChatMacro::~cChatMacro() {
    mTblData.deleteAll(true);
}

bool sGUIExt::cChatMacro::exec(MT_CTSTR pMsgSrc) {
    if (pMsgSrc != nullptr) {
        mDstStrChatMacro = pMsgSrc;
        memset(mSrcStr, 0, CMDMSG_LEN);
        snprintf(mSrcStr, CMDMSG_LEN, "%s", pMsgSrc);
        u32 uCmdId = analyzeCmdPart(mSrcStr, nullptr, 0);
        if (uCmdId != CMD_NONE) {
            if (uCmdId < mCmdNum && uCmdId < CMDNUM_MAX) {
                return (this->*execCmd[uCmdId])(mpArgStr != nullptr ? (*mpArgStr == ' ' ? mpArgStr + 1 : mpArgStr) : nullptr);
            }
        }
    }
    return true;
}

u32 sGUIExt::cChatMacro::analyzeCmdPart(MT_CHAR* pMsgSrc, MT_CHAR* pMsgArg, u32 uMode) {
    if (pMsgSrc == nullptr) {
        return CMD_NONE;
    }
    mpArgStr = strchr(pMsgSrc, ' ');
    s32 sStrCmdLen = strlen(pMsgSrc) - (mpArgStr != nullptr ? strlen(mpArgStr) : 0);
    if (static_cast<u32>(sStrCmdLen) >= CMDMSG_LEN) {
        return CMD_NONE;
    }
    MT_CHAR strMacroCmd[CMDMSG_LEN + 1] = {};
    snprintf(strMacroCmd, sStrCmdLen + 1, "%s", pMsgSrc);
    for (u32 i = 0; i < mTblData.length(); i++) {
        cTbl2ChatMacro* pData = mTblData.at(i);
        if (pData != nullptr && pData->mMacro.length() > 0) {
            u32 uId = CMDNUM_MAX;
            if (uMode == 0) {
                if (strcmp(strMacroCmd, pData->mMacro) == 0) {
                    uId = pData->mCmdId;
                }
            } else {
                MT_CTSTR pMsgMacro = static_cast<MT_CTSTR>(pData->mMacro) + 1;
                if (strcmp(strMacroCmd, pMsgMacro) == 0) {
                    uId = pData->mHelpMsgId;
                }
            }
            if (uId < mCmdNum && uId < CMDNUM_MAX) {
                return uId;
            }
        }
    }
    return CMDNUM_MAX;
}

bool sGUIExt::cChatMacro::cmdEMOT(MT_CHAR* pMsgSrc, u32 uIdx) {
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer != nullptr) {
        if (pPlayer->mGuardComponent.mpActionRequest != nullptr) {
            if (pPlayer->isCanSetEmotion()) {
                if (uIdx <= 71u) {
                    u32 uEmotionId = elf_tblEmotId_1bf3e00[uIdx];
                    if (pPlayer->isContinuousCallEmotion(uEmotionId)) {
                        pPlayer->getActionRequestPtr()->mRequestActionReq = uEmotionId;
                        return false;
                    } else {
                        sChat* t0 = sChat::getInstance();
                        rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
                        if (t1 != nullptr) {
                            const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
                            if (t2 != nullptr) {
                                t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                            } else {
                                t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                            }
                            return false;
                        } else {
                            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                            return false;
                        }
                    }
                } else {
                    sChat* t0 = sChat::getInstance();
                    rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
                    if (t1 != nullptr) {
                        const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
                        if (t2 != nullptr) {
                            t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        } else {
                            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        }
                        return false;
                    } else {
                        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        return false;
                    }
                }
            } else {
                sChat* t0 = sChat::getInstance();
                rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
                if (t1 != nullptr) {
                    const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
                    if (t2 != nullptr) {
                        t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                    } else {
                        t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                    }
                    return false;
                } else {
                    t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                    return false;
                }
            }
        } else {
            sChat* t0 = sChat::getInstance();
            rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
            if (t1 != nullptr) {
                const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
                if (t2 != nullptr) {
                    t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                } else {
                    t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                }
                return false;
            } else {
                t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                return false;
            }
        }
    } else {
        sChat* t0 = sChat::getInstance();
        rGUIMessage* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog();
        if (t1 != nullptr) {
            const rGUIMessage::INDEX* t2 = t1->getIndex(143u);
            if (t2 != nullptr) {
                t0->addMessage(t1->getMessage(t2->index), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
            } else {
                t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
            }
            return false;
        } else {
            t0->addMessage("", 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
            return false;
        }
    }
}

MtObject* sGUIExt::cSEPlayer::MyDTI::newInstance() const {
    return new (16u) sGUIExt::cSEPlayer;
}

void sGUIExt::cSEPlayer::play(u32 id) {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpRes, id, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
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

s32 sGUIExt::getClanEmblemMarkNum() const {
    return 33;
}

bool sGUIExt::getClanEmblemArcName(sGUIExt::ClanEmblemMarkArcNameString& arcName, s32 markId) const {
    if (static_cast<unsigned int>(markId - 1) <= 32) {
        arcName.format(CLANEMBLEMMARK_ARCNAME_FORMAT, static_cast<unsigned int>(markId - 1), CLANEMBLEMMARK_ARCNAME_FORMAT);
        return true;
    } else {
        if ("" != (&arcName.mStr[0])) {
            arcName.mLength = 0;
            arcName.mStr[0] = 0;
        }
        return false;
    }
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

MtColor sGUIExt::getClanEmblemColor(uGUIBase* pGUI, s32 colorId) const {
    MtColor color;
    color.rgba = MtColor::White.rgba;
    rEmblemColorTable* const table = pGUI->getEmblemColorTableRes();
    if (table != nullptr) {
        const s32 color_num = table->getDataNum();
        if (colorId > 0) {
            if (color_num >= colorId) {
                cEmblemColorTable* const color_data = table->getData(static_cast<u32>(colorId - 1));
                if (color_data != nullptr) {
                    color.rgba = color_data->mColor.rgba;
                }
                return color;
            }
        }
        return color;
    } else {
        if (static_cast<unsigned int>(colorId - 1) <= 1) {
            color.rgba = elf_DummyClanEmblemColorTable_259ba60[colorId - 1].rgba;
        }
        return color;
    }
}

sGUIExt::cSameWardInfo::~cSameWardInfo() {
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

void sGUIExt::setPS4ShareNG(bool IsNG) {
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

bool sGUIExt::isExitSituationForSingletonMenu() {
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

sGUIExt::cJpegDecode::~cJpegDecode() {
    for (u32 i = 0; i < 16; i++) {
        if (mDecodeArray[i].mpTex != nullptr) {
            mDecodeArray[i].mpTex->release();
            mDecodeArray[i].mpTex = nullptr;
        }
    }
}

s32 sGUIExt::cJpegDecode::requestDecode(void* pJpegBuff, u32 buffSize, rTextureJpeg* & jpegTexture, JOBHANDLE& jobHandle) {
    unsigned int v2_7;
    if (pJpegBuff != nullptr) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        for (unsigned int i0_10 = 0; i0_10 <= 15u; i0_10 = i0_10 + 1u) {
            if (mDecodeArray.elems[i0_10].mpTex == nullptr) {
                rTextureJpeg* t0 = rTextureJpeg::createTextureJpeg(pJpegBuff, buffSize, jobHandle);
                if ((jpegTexture = t0) != nullptr) {
                    mDecodeArray.elems[i0_10].mpTex = jpegTexture;
                    t0->addRef();
                    mDecodeArray.elems[i0_10].mJobHandle = jobHandle;
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    v2_7 = i0_10;
                } else {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                    v2_7 = 0xFFFFFFFF;
                }
                return static_cast<s32>(v2_7);
            }
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
        v2_7 = 0xFFFFFFFF;
    } else {
        v2_7 = 0xFFFFFFFF;
    }
    return static_cast<s32>(v2_7);
}

void sGUIExt::saveString(u32 Type, MT_CTSTR pString, u32 Arg) {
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

void sGUIExt::getSaveString(u32 Type, MtString& OutBuff, u32* pArg) {
    lock();
    if (mpKeepString != nullptr) {
        if (mpKeepString->mType == Type) {
            OutBuff.format(mpKeepString->mStr.ptr());
            if (pArg != nullptr) {
                *pArg = mpKeepString->getArg();
            }
        }
    }
    unlock();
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

const MtDTI& sGUIExt::cMousePointer::getDTI() const {
    return sGUIExt::cMousePointer::DTI;
}

const MtDTI& sGUIExt::cPrioHandle::getDTI() const {
    return sGUIExt::cPrioHandle::DTI;
}

const MtDTI& sGUIExt::cChat::getDTI() const {
    return sGUIExt::cChat::DTI;
}

const MtDTI& sGUIExt::cDivItemIcon::getDTI() const {
    return sGUIExt::cDivItemIcon::DTI;
}

const MtDTI& sGUIExt::cMap::getDTI() const {
    return sGUIExt::cMap::DTI;
}

const MtDTI& sGUIExt::cSCM::getDTI() const {
    return sGUIExt::cSCM::DTI;
}

const MtDTI& sGUIExt::cChatMacro::getDTI() const {
    return sGUIExt::cChatMacro::DTI;
}

const MtDTI& sGUIExt::cJpegDecode::getDTI() const {
    return sGUIExt::cJpegDecode::DTI;
}

const MtDTI& sGUIExt::getDTI() const {
    return sGUIExt::DTI;
}

const MtDTI& sGUIExt::cMap::cMarkerSave::getDTI() const {
    return sGUIExt::cMap::cMarkerSave::DTI;
}

const MtDTI& sGUIExt::cSameWardInfo::getDTI() const {
    return sGUIExt::cSameWardInfo::DTI;
}

const MtDTI& sGUIExt::cRatingEmoteInfo::getDTI() const {
    return sGUIExt::cRatingEmoteInfo::DTI;
}

const MtDTI& sGUIExt::cSEPlayer::getDTI() const {
    return sGUIExt::cSEPlayer::DTI;
}

const MtDTI& sGUIExt::cDlTicket::getDTI() const {
    return sGUIExt::cDlTicket::DTI;
}

const MtDTI& sGUIExt::cWardInfo::getDTI() const {
    return sGUIExt::cWardInfo::DTI;
}

const MtDTI& sGUIExt::cReplaceWardMap::getDTI() const {
    return sGUIExt::cReplaceWardMap::DTI;
}

const MtDTI& sGUIExt::cItemTmp::getDTI() const {
    return sGUIExt::cItemTmp::DTI;
}

inline sGUIExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::MyDTI sGUIExt::DTI("sGUIExt", &::sGUI::DTI, 39264ul, 0u, 0u);

inline sGUIExt::cPrioHandle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cPrioHandle::MyDTI sGUIExt::cPrioHandle::DTI("sGUIExt::cPrioHandle", &::MtObject::DTI, 16ul, 0u, 0u);

inline sGUIExt::cItemTmp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cItemTmp::MyDTI sGUIExt::cItemTmp::DTI("sGUIExt::cItemTmp", &::MtObject::DTI, 16ul, 0u, 0u);

inline sGUIExt::cMousePointer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cMousePointer::MyDTI sGUIExt::cMousePointer::DTI("sGUIExt::cMousePointer", &::MtObject::DTI, 128ul, 0u, 0u);

inline sGUIExt::cSCM::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cSCM::MyDTI sGUIExt::cSCM::DTI("sGUIExt::cSCM", &::MtObject::DTI, 688ul, 0u, 0u);

inline sGUIExt::cChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cChat::MyDTI sGUIExt::cChat::DTI("sGUIExt::cChat", &::MtObject::DTI, 120ul, 0u, 0u);

inline sGUIExt::cMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cMap::MyDTI sGUIExt::cMap::DTI("sGUIExt::cMap", &::MtObject::DTI, 976ul, 0u, 0u);

inline sGUIExt::cMap::cMarkerSave::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cMap::cMarkerSave::MyDTI sGUIExt::cMap::cMarkerSave::DTI("sGUIExt::cMap::cMarkerSave", &::MtObject::DTI, 80ul, 0u, 0u);

inline sGUIExt::cDivItemIcon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cDivItemIcon::MyDTI sGUIExt::cDivItemIcon::DTI("sGUIExt::cDivItemIcon", &::MtObject::DTI, 4152ul, 0u, 0u);

inline sGUIExt::cChatMacro::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cChatMacro::MyDTI sGUIExt::cChatMacro::DTI("sGUIExt::cChatMacro", &::MtObject::DTI, 1920ul, 0u, 0u);

inline sGUIExt::cJpegDecode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cJpegDecode::MyDTI sGUIExt::cJpegDecode::DTI("sGUIExt::cJpegDecode", &::MtObject::DTI, 272ul, 0u, 0u);

inline sGUIExt::cReplaceWardMap::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cReplaceWardMap::MyDTI sGUIExt::cReplaceWardMap::DTI("sGUIExt::cReplaceWardMap", &::MtObject::DTI, 32ul, 0u, 0u);

inline sGUIExt::cSameWardInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cSameWardInfo::MyDTI sGUIExt::cSameWardInfo::DTI("sGUIExt::cSameWardInfo", &::MtObject::DTI, 80ul, 0u, 0u);

inline sGUIExt::cWardInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cWardInfo::MyDTI sGUIExt::cWardInfo::DTI("sGUIExt::cWardInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline sGUIExt::cDlTicket::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cDlTicket::MyDTI sGUIExt::cDlTicket::DTI("sGUIExt::cDlTicket", &::MtObject::DTI, 16ul, 0u, 0u);

inline sGUIExt::cRatingEmoteInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cRatingEmoteInfo::MyDTI sGUIExt::cRatingEmoteInfo::DTI("sGUIExt::cRatingEmoteInfo", &::MtObject::DTI, 16ul, 0u, 0u);

inline sGUIExt::cSEPlayer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGUIExt::cSEPlayer::MyDTI sGUIExt::cSEPlayer::DTI("sGUIExt::cSEPlayer", &::MtObject::DTI, 16ul, 0u, 0u);

bool sGUIExt::checkReleasedEmotionFromVoiceId(u32 voice_id) {
    if (voice_id == 0xffffffff) {
        return false;
    }
    for (u32 i = 0; i < 5; i++) {
        if (reward_emotion_voice_id_table[i] == voice_id) {
            const u32 emotion_no = reward_emotion_no_table[i];
            const MtTypedArray<sReward::cReleaseReward>& list = sReward::getInstance()->mReleaseEmote;
            for (u32 j = 0; j < list.length(); j++) {
                const sReward::cReleaseReward* pList = list[j];
                if (pList != nullptr && pList->mRewardNo == emotion_no) {
                    return true;
                }
            }
            return false;
        }
    }
    return true;
}

template MtTypedArray<sGUIExt::cDlTicket>::~MtTypedArray();

template MtTypedArray<sGUIExt::cReplaceWardMap>::~MtTypedArray();

template MtTypedArray<sGUIExt::cSameWardInfo>::~MtTypedArray();

template MtTypedArray<MtTypedArray<sGUIExt::cWardInfo> >::~MtTypedArray();

template MtTypedArray<cTexturePNG>::~MtTypedArray();

template MtTypedArray<sGUIExt::cRatingEmoteInfo>::~MtTypedArray();

template MtTypedArray<cItemParam>::~MtTypedArray();

template MtTypedArray<sGUIExt::cMap::cMarkerSave>::~MtTypedArray();

template MtTypedArray<sGUIExt::cMap::cMapGrid>::~MtTypedArray();

template MtTypedArray<sGUIExt::cDivItemIcon::cItemIcon>::~MtTypedArray();

template MtTypedArray<cTbl2ChatMacro>::~MtTypedArray();

template MtTypedArray<sGUIExt::cWardInfo>::~MtTypedArray();

template sItemManager::stRequest* sItemManager::request<sGUIExt>(bool(MtObject::*)(void*), bool(MtObject::*)(void*), bool(MtObject::*)(bool, s32), void(sGUIExt::*)(void*), void*, void*, MtObject*, MtObject*, MtObject*, MtObject*);

template sItemManager::stRequest* sItemManager::cItemBag::updateHideEquipReq<sItemManager>(sItemManager::cHideEquip*, void(sItemManager::*)(void*), void*);

