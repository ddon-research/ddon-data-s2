// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIActionPalette.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtString.h"
#include "cAction.h"
#include "cCharacterData.h"
#include "cComponentManager.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cHumanAction.h"
#include "../../XFramework/cResource.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "cpJob02.h"
#include "cpJob09.h"
#include "cpKeyCommand.h"
#include "cpOcdCtrl.h"
#include "cpOmComponent.h"
#include "cpStateManager.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "nGUIActionPalette.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uGUIGameMenu.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const GuideButtonParam elf_GuideButtonParams_1bf5b90[9] __asm__("_ZL17GuideButtonParams") __attribute__((visibility("hidden")));

inline uGUIActionPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIActionPalette::MyDTI uGUIActionPalette::DTI("uGUIActionPalette", &::uGUIBase::DTI, 10432ul, 0u, 0u);

MtObject* uGUIActionPalette::MyDTI::newInstance() const {
    return new (16u) uGUIActionPalette;
}

void* uGUIActionPalette::operator new(size_t sz, u32 align) {
    return uGUIActionPalette::getAllocator()->memAlloc(sz, align, uGUIActionPalette::DTI.getID());
}

uGUIActionPalette::uGUIActionPalette() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mpInstNullAll = nullptr;
    mpInstNullGuideRoot = nullptr;
    mpInstNullSCMRoot = nullptr;
    mpInstNullSCCRoot = nullptr;
    mpInstNullGuide = nullptr;
    mpInstNullSCM = nullptr;
    mpInstNullSCC = nullptr;
    mpInstNullCommuRight = nullptr;
    mpInstNullCommuCenter = nullptr;
    mpInst_msg_multi = nullptr;
    mpInst_msg_commu = nullptr;
    mpInst_msg_command = nullptr;
    mpInst_Null_listall = nullptr;
    mpInstIconDcd = nullptr;
    mpObjKeyIconSCC = nullptr;
    mpObjKeyIconSCM = nullptr;
    mPosGuideInit = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mPosGuideTarget = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mPosSCMInit = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mPosSCMTarget = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mPosSCMEditInit = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mPosSCCInit = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mPosSCCTarget = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    for (u32 i = 0; i < 3; i++) {
        mTblPosSCMCurrentPage[i] = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    }
    mAlphaGuideTarget = 0.0f;
    mAlphaSCMTarget = 0.0f;
    mAlphaSCCTarget = 0.0f;
    mFrmGuideToSCM = 0.0f;
    mMoveYSCMEdit = 0.0f;
    mMoveYSCCEdit = 0.0f;
    mWidthSCMIcon = 0.0f;
    memset(mGuideBtn, 0, sizeof(mGuideBtn));
    memset(&mSealRU, 0, sizeof(mSealRU));
    memset(&mSealRL, 0, sizeof(mSealRL));
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 4; j++) {
            stSCMBtn& scm_btn = mSCMBtn[i][j];
            memset(&scm_btn.mMsg, 0, sizeof(scm_btn.mMsg));
            scm_btn.mpInstParent = nullptr;
            scm_btn.mpInstIconDisable = nullptr;
        }
    }
    memset(mSCCBtn, 0, sizeof(mSCCBtn));
    memset(mpTblMsgGuide, 0, sizeof(mpTblMsgGuide));
    mIsVisible = true;
    mIsExecSCM = false;
    mINST_Null_itemall.fill(nullptr);
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIActionPalette"), 0u, false);
}

uGUIActionPalette::~uGUIActionPalette() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIActionPalette::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ACTIONPALETTE_GUI"), 129u, 1471586799l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_BUTTON_GUIDE_GMD", 0u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_SHORTCUT_SETTING_GMD", 1u);
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_BUTTON_GUIDE_GMD", 0u)) {
            return loadGMDarc(getArcTag(0u), "RES_ID_SHORTCUT_SETTING_GMD", 1u);
        }
    }
    return false;
}

void uGUIActionPalette::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7), true);
    setPlay(true);
    setPlayFlow(3);
    setInstNull(static_cast<cGUIInstNull*>(getInstance(2, false)), true);
    mMoveYSCMEdit = getVariableInitParamS32FromId(6);
    mMoveYSCCEdit = getVariableInitParamS32FromId(7);
    mWidthSCMIcon = getVariableInitParamS32FromId(8);
    mpInstNullAll = static_cast<cGUIInstNull*>(getInstance(5, false));
    getCastInstance(mpInstNullGuideRoot, 211);
    getCastInstance(mpInstNullSCMRoot, 212);
    getCastInstance(mpInstNullSCCRoot, 210);
    mpInstNullGuide = static_cast<cGUIInstNull*>(getInstance(50, false));
    if (mpInstNullGuide != nullptr) {
        mPosGuideInit = mpInstNullGuide->getPosition();
        mPosGuideTarget = mPosGuideInit;
        mpInstNullGuide->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 1.0f));
    }
    mpInstNullSCM = static_cast<cGUIInstNull*>(getInstance(51, false));
    if (mpInstNullSCM != nullptr) {
        mPosSCMInit = mpInstNullSCM->getPosition();
        mPosSCMTarget = mPosSCMInit;
        mPosSCMEditInit = MtVector4(0.0f, 104.0f, 0.0f, 0.0f);
        mpInstNullSCM->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 0.0f));
    }
    mpInstNullCommuRight = static_cast<cGUIInstNull*>(getInstance(209, false));
    mpInstNullCommuCenter = static_cast<cGUIInstNull*>(getInstance(208, false));
    mpInstNullSCC = static_cast<cGUIInstNull*>(getInstance(52, false));
    if (mpInstNullSCC != nullptr) {
        mPosSCCInit = mpInstNullSCC->getPosition();
        mpInstNullSCC->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 0.0f));
    }
    static const u32 tblObjBtn[9] = { 91, 93, 94, 92, 19, 26, 16, 4, 101 };
    static const u32 tblObjMsg[9] = { 71, 85, 77, 81, 64, 65, 88, 89, 102 };
    static const u32 tblObjBack[9] = { 75, 87, 79, 83, 67, 68, 34, 35, 103 };
    cGUIInstance* pInstGuide = getInstance(49, false);
    if (pInstGuide != nullptr) {
        for (u32 i = 0; i < 9; i++) {
            const GuideButtonParam& guide_button_param = ::elf_GuideButtonParams_1bf5b90[i];
            stGuideBtn& guide_btn = mGuideBtn[i];
            guide_btn.mpObjMsg = static_cast<cGUIObjMessage*>(getObjectFromId(pInstGuide, tblObjMsg[i]));
            guide_btn.mpObjBtn = static_cast<cGUIObjMessage*>(getObjectFromId(pInstGuide, tblObjBtn[i]));
            setObjectMessage(guide_btn.mpObjBtn, cGUIUtility::getIconRCFromBtn(guide_button_param.mPadBtnType, false), 0, false);
            guide_btn.mpObjChild = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(pInstGuide, tblObjBack[i]));
            if (guide_btn.mpObjChild != nullptr) {
                guide_btn.mpObjChild->setChildSequenceId(guide_button_param.mSeqIds[GuideButtonParam::SEQ_TYPE_OFF]);
                guide_btn.mpObjChild->setChildAnimationCurrentFrame(guide_button_param.mFixFrame);
                guide_btn.mpObjTexBack = static_cast<cGUIObjTexture*>(guide_btn.mpObjChild->getChildAnimationObjectFromId(4));
                guide_btn.mpObjTexBackHead = static_cast<cGUIObjTexture*>(guide_btn.mpObjChild->getChildAnimationObjectFromId(5));
                guide_btn.mpObjTexBackTail = static_cast<cGUIObjTexture*>(guide_btn.mpObjChild->getChildAnimationObjectFromId(3));
            }
            if (i == 6) {
                guide_btn.mpObjTexIconSCM = static_cast<cGUIObjTexture*>(getObjectFromId(pInstGuide, 53));
            } else if (i == 7) {
                guide_btn.mpObjTexIconSCM = static_cast<cGUIObjTexture*>(getObjectFromId(pInstGuide, 54));
            }
        }
        mSealRU.mpObjTexRight = static_cast<cGUIObjTexture*>(getObjectFromId(pInstGuide, 95));
        mSealRU.mpObjTexCenter = static_cast<cGUIObjTexture*>(getObjectFromId(pInstGuide, 96));
        mSealRU.mpObjTexLeft = static_cast<cGUIObjTexture*>(getObjectFromId(pInstGuide, 97));
        mSealRL.mpObjTexRight = static_cast<cGUIObjTexture*>(getObjectFromId(pInstGuide, 98));
        mSealRL.mpObjTexCenter = static_cast<cGUIObjTexture*>(getObjectFromId(pInstGuide, 99));
        mSealRL.mpObjTexLeft = static_cast<cGUIObjTexture*>(getObjectFromId(pInstGuide, 100));
        cGUIUtility::setVisible(mSealRU.mpObjTexRight, false);
        cGUIUtility::setVisible(mSealRL.mpObjTexRight, false);
    }
    setBtnVisible(8, false);
    {
        cGUIInstance* pInstEdit = getInstance(112, false);
        if (pInstEdit != nullptr) {
            setObjectMessageFromId(pInstEdit, 3, cGUIUtility::getIconRCFromBtn(sPadExt::UI_SCM, false), 0, false);
            setObjectMessageFromId(pInstEdit, 6, getGMDMsg(0, 1), 0, false);
            setObjectMessageFromId(pInstEdit, 7, getGMDMsg(1, 1), 0, false);
            mpObjKeyIconSCM = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(pInstEdit, 8));
        }
    }
    mpInst_msg_multi = static_cast<cGUIInstAnimation*>(getInstance(54, false));
    static const u32 tblInstParent[3][4] = {
        { 8, 59, 60, 58 },
        { 72, 74, 75, 73 },
        { 63, 69, 70, 68 },
    };
    {
        static const u32 tblObjMsg[4] = { 64, 93, 94, 95 };
        static const u32 tblObjTexMsg[4][3] = {
            { 8, 7, 9 },
            { 105, 107, 106 },
            { 109, 111, 110 },
            { 101, 103, 102 },
        };
        cGUIInstNull* pInstNullIcon;
        cGUIInstAnimation* pInstIconDisable;
        getCastInstance(pInstNullIcon, 214);
        getCastInstance(pInstIconDisable, 213);
        if (pInstNullIcon != nullptr && pInstIconDisable != nullptr && mpInst_msg_multi != nullptr) {
            pInstNullIcon->setVisible(false);
            pInstIconDisable->setVisible(false);
            for (u32 i = 0; i < 3; i++) {
                for (u32 j = 0; j < 4; j++) {
                    cGUIInstNull* pInstParent = static_cast<cGUIInstNull*>(getInstance(tblInstParent[i][j], false));
                    if (pInstParent == nullptr) {
                        continue;
                    }
                    cGUIInstance* const dupli_null_icon = ManageDuplicate(pInstNullIcon, pInstParent);
                    if (dupli_null_icon == nullptr) {
                        continue;
                    }
                    dupli_null_icon->setVisible(true);
                    stSCMBtn& scm_btn = mSCMBtn[i][j];
                    scm_btn.mpInstParent = pInstParent;
                    scm_btn.mpInstIconDisable = static_cast<cGUIInstAnimation*>(ManageDuplicate(pInstIconDisable, pInstParent));
                    cGUIUtility::setVisible(scm_btn.mpInstIconDisable, false);
                    scm_btn.mIcon.setup(this, dupli_null_icon->getDuplicateInstanceFromId(55), dupli_null_icon->getDuplicateInstanceFromId(56), dupli_null_icon->getDuplicateInstanceFromId(57));
                    scm_btn.mIcon.setVisibleIcon(true);
                    scm_btn.mIcon.setVisibleBG(true);
                    scm_btn.mIcon.setVisibleInfo(true);
                    scm_btn.mIcon.setExecuteTree(true, 3);
                    scm_btn.mIcon.setDispNumZero(true);
                    scm_btn.mMsg.mpObjMsg = static_cast<cGUIObjMessage*>(getObjectFromId(mpInst_msg_multi, tblObjMsg[j]));
                    scm_btn.mMsg.mpObjTexL = static_cast<cGUIObjTexture*>(getObjectFromId(mpInst_msg_multi, tblObjTexMsg[j][0]));
                    scm_btn.mMsg.mpObjTexC = static_cast<cGUIObjTexture*>(getObjectFromId(mpInst_msg_multi, tblObjTexMsg[j][1]));
                    scm_btn.mMsg.mpObjTexR = static_cast<cGUIObjTexture*>(getObjectFromId(mpInst_msg_multi, tblObjTexMsg[j][2]));
                    scm_btn.mIconMenu.setup(this, dupli_null_icon->getDuplicateInstanceFromId(118));
                    scm_btn.mIconMenu.setVisible(false);
                    scm_btn.mIconMenu.setExecuteTree(true);
                }
            }
            setObjectMessage(getObjectFromId(135, 3), cGUIUtility::getIconRCFromBtn(sPadExt::UI_LB, false), 0, false);
            setObjectMessage(getObjectFromId(135, 6), cGUIUtility::getIconRCFromBtn(sPadExt::UI_RB, false), 0, false);
            static const u32 tblObjBtn[4] = { 75, 87, 79, 83 };
            static const u32 tblObjMsgBtn[4] = { 96, 97, 98, 92 };
            static const sPadExt::PAD_BTN_TYPE tblBtnType[4] = { sPadExt::UI_RU, sPadExt::UI_RD, sPadExt::UI_RL, sPadExt::UI_RR };
            for (u32 i = 0; i < 4; i++) {
                cGUIObjChildAnimationRoot* pObjChildAnmRoot = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(mpInst_msg_multi, tblObjBtn[i]));
                if (pObjChildAnmRoot != nullptr) {
                    cGUIObjTexture* pObjTex = static_cast<cGUIObjTexture*>(pObjChildAnmRoot->getChildAnimationObjectFromId(11));
                    if (pObjTex != nullptr) {
                        pObjTex->setVisible(false);
                    }
                }
                setObjectMessage(getObjectFromId(mpInst_msg_multi, tblObjMsgBtn[i]), cGUIUtility::getIconRCFromBtn(tblBtnType[i], false), 0, false);
            }
        }
    }
    mpInstIconDcd = static_cast<cGUIInstAnimation*>(getInstance(152, false));
    if (mpInstIconDcd != nullptr) {
        mpInstIconDcd->setVisible(false);
    }
    {
        cGUIInstNull* pInstNullPage0 = static_cast<cGUIInstNull*>(getInstance(61, false));
        cGUIInstNull* pInstNullPage1 = static_cast<cGUIInstNull*>(getInstance(71, false));
        cGUIInstNull* pInstNullPage2 = static_cast<cGUIInstNull*>(getInstance(62, false));
        if (pInstNullPage0 != nullptr && pInstNullPage1 != nullptr && pInstNullPage2 != nullptr) {
            mTblPosSCMCurrentPage[0] = pInstNullPage0->getPosition();
            mTblPosSCMCurrentPage[1] = pInstNullPage1->getPosition();
            mTblPosSCMCurrentPage[2] = pInstNullPage2->getPosition();
        }
    }
    {
        cGUIInstance* pInstEdit = getInstance(116, false);
        if (pInstEdit != nullptr) {
            setObjectMessageFromId(pInstEdit, 3, cGUIUtility::getIconRCFromBtn(sPadExt::UI_SCC, false), 0, false);
            setObjectMessageFromId(pInstEdit, 6, getGMDMsg(0, 1), 0, false);
            setObjectMessageFromId(pInstEdit, 7, getGMDMsg(1, 1), 0, false);
            mpObjKeyIconSCC = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(pInstEdit, 8));
        }
    }
    mPageDotSCC.setup(this, getInstance(111, false), nullptr, 3, 0xffffffff);
    mpInst_msg_commu = getInstance(78, false);
    if (mpInst_msg_commu != nullptr) {
        cGUIObject* pObjL1 = getObjectFromId(mpInst_msg_commu, 5);
        cGUIObject* pObjR1 = getObjectFromId(mpInst_msg_commu, 9);
        setObjectMessage(pObjL1, cGUIUtility::getIconRCFromBtn(sPadExt::UI_LB, false), 0, false);
        setObjectMessage(pObjR1, cGUIUtility::getIconRCFromBtn(sPadExt::UI_RB, false), 0, false);
    }
    {
        static const u32 tblObjBtn[8] = { 68, 70, 72, 74, 54, 62, 66, 58 };
        static const u32 tblObjMsgBtn[8] = { 90, 90, 90, 90, 90, 92, 93, 94 };
        static const sPadExt::PAD_BTN_TYPE tblBtnType[8] = {
            sPadExt::STG_KEY_UP, sPadExt::STG_KEY_DOWN, sPadExt::STG_KEY_LEFT, sPadExt::STG_KEY_RIGHT,
            sPadExt::UI_RU, sPadExt::UI_RD, sPadExt::UI_RL, sPadExt::UI_RR,
        };
        mpInst_msg_command = getInstance(85, false);
        if (mpInst_msg_command != nullptr) {
            for (u32 i = 0; i < 8; i++) {
                cGUIObjChildAnimationRoot* pObjChildAnmRoot = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(mpInst_msg_command, tblObjBtn[i]));
                if (pObjChildAnmRoot == nullptr) {
                    continue;
                }
                if (i < 4) {
                    cGUIObjTexture* pObjTex = static_cast<cGUIObjTexture*>(pObjChildAnmRoot->getChildAnimationObjectFromId(2));
                    if (pObjTex != nullptr) {
                        pObjTex->setCurrentFrame(1.0f, true);
                    }
                    pObjTex = static_cast<cGUIObjTexture*>(pObjChildAnmRoot->getChildAnimationObjectFromId(11));
                    if (pObjTex != nullptr) {
                        pObjTex->setCurrentFrame(i, true);
                    }
                } else {
                    cGUIObjTexture* pObjTex = static_cast<cGUIObjTexture*>(pObjChildAnmRoot->getChildAnimationObjectFromId(2));
                    if (pObjTex != nullptr) {
                        pObjTex->setCurrentFrame(2.0f, true);
                    }
                    setObjectMessage(getObjectFromId(mpInst_msg_command, tblObjMsgBtn[i]), cGUIUtility::getIconRCFromBtn(tblBtnType[i], false), 0, false);
                }
            }
        }
    }
    mpInst_Null_listall = getInstance(87, false);
    static const u32 tblInstType[8] = { 127, 128, 129, 130, 131, 132, 133, 134 };
    static const u32 tblInstMsg[8] = { 88, 92, 95, 98, 101, 104, 107, 110 };
    for (u32 i = 0; i < 8; i++) {
        mSCCBtn[i].mIconComm.setup(this, getInstance(tblInstType[i], false));
        mSCCBtn[i].mpObjMsg = static_cast<cGUIObjMessage*>(getObjectFromId(tblInstMsg[i], 2));
    }
    for (u32 i = 0; i < 34; i++) {
        mpTblMsgGuide[i] = getGMDMsg(i, 0);
    }
    const u32 inst_null_itemall_ids[3] = { 61, 71, 62 };
    for (u32 i = 0; i < 3; i++) {
        getCastInstance(mINST_Null_itemall[i], inst_null_itemall_ids[i]);
    }
    setupKeyIcon();
    setNextFunc(&uGUIActionPalette::updateInit);
}

void uGUIActionPalette::setupKeyIcon() {
    const bool isSCCLeft = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getPadSetting(sPadExt::UI_SCC) == sPad::LT;
    cGUIUtility::setCurrentFrame(mGuideBtn[BTNID_L2].mpObjTexIconSCM, isSCCLeft ? 0.0f : 1.0f, true);
    cGUIUtility::setCurrentFrame(mGuideBtn[BTNID_R2].mpObjTexIconSCM, isSCCLeft ? 1.0f : 0.0f, true);
    cGUIUtility::setCurrentFrame(mpObjKeyIconSCC, isSCCLeft ? 10.0f : 11.0f);
    cGUIUtility::setCurrentFrame(mpObjKeyIconSCM, isSCCLeft ? 11.0f : 10.0f);
}

void uGUIActionPalette::updateInit() {
    setGuideToSCM(sGUIExt::cSCM::MODE_NONE);
    setNextFunc(&uGUIActionPalette::updateWaitGuide);
    setVariableParamFromId(2, 1, false);
}

void uGUIActionPalette::kill() {
    this->uGUIBase::kill();
}

void uGUIActionPalette::move() {
    if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 1) {
        return;
    }
    uGUIBase::move();
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 4; j++) {
            mSCMBtn[i][j].mIcon.update();
        }
    }
    mIsVisible = true;
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableMenuUI() &&
        !static_cast<sGUIExt*>(sGUI::getInstance())->isMenuUIF(sGUIExt::MENUIF_SCM | sGUIExt::MENUIF_DEAD | sGUIExt::MENUIF_RESULT | sGUIExt::MENUIF_PHOTO)) {
        if (!cmpCurrentFunc(&uGUIActionPalette::updateWaitSCMEdit) && !cmpCurrentFunc(&uGUIActionPalette::updateWaitSCCEdit)) {
            mIsVisible = false;
        }
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPhotoMode()) {
        if (!cmpCurrentFunc(&uGUIActionPalette::updateWaitSCC)) {
            mIsVisible = false;
        }
        if (mpInstNullAll != nullptr) {
            mpInstNullAll->setPosition(MtVector4(0.0f, -23.0f, 0.0f, 0.0f));
        }
    } else {
        if (mpInstNullAll != nullptr) {
            mpInstNullAll->setPosition(MtVector4(0.0f, -2.0f, 0.0f, 0.0f));
        }
    }
}

void uGUIActionPalette::updateWaitSCMEdit() {
    if (mIsExecSCM) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 != 2) {
            mFrmGuideToSCM = 2.0f;
            mPosSCMTarget = mPosSCMEditInit;
            if (mpInst_msg_multi != nullptr) {
                mpInst_msg_multi->setVisible(false);
            }
        }
    } else {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == 2) {
            mFrmGuideToSCM = 2.0f;
            mPosSCMTarget = mPosSCMEditInit;
            mPosSCMTarget.y = mMoveYSCMEdit;
            if (mpInst_msg_multi != nullptr) {
                mpInst_msg_multi->setVisible(true);
            }
        }
    }
    mIsExecSCM = static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == 2;
    updateGuideToSCM();
    updateDispSCM();
}

void uGUIActionPalette::updateWaitSCCEdit() {
    if (mIsExecSCM) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 != 2) {
            mFrmGuideToSCM = 2.0f;
            mPosSCCTarget = mPosSCCInit;
            mPageDotSCC.uGUIBase::cReferenceUIPageDot::setVisible(false);
            if (mpInst_msg_commu != nullptr) {
                mpInst_msg_commu->setVisible(false);
            }
            if (mpInst_msg_command != nullptr) {
                mpInst_msg_command->setVisible(false);
            }
            if (mpInst_Null_listall != nullptr) {
                mpInst_Null_listall->setVisible(false);
            }
        }
    } else {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == 2) {
            mFrmGuideToSCM = 2.0f;
            mPosSCCTarget = mPosSCCInit;
            mPosSCCTarget.y = mMoveYSCCEdit;
            mPageDotSCC.uGUIBase::cReferenceUIPageDot::setVisible(true);
            if (mpInst_msg_commu != nullptr) {
                mpInst_msg_commu->setVisible(true);
            }
            if (mpInst_msg_command != nullptr) {
                mpInst_msg_command->setVisible(true);
            }
            if (mpInst_Null_listall != nullptr) {
                mpInst_Null_listall->setVisible(true);
            }
        }
    }
    mIsExecSCM = static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mRno0 == 2;
    updateGuideToSCM();
    updateDispSCC();
}

void uGUIActionPalette::updateWaitSCC() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getMode() != sGUIExt::cSCM::MODE_SCC) {
        replacePriority(7);
        setGuideToSCM(static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getMode());
        setNextFunc(&uGUIActionPalette::updateWaitGuide);
    } else {
        updateGuideToSCM();
        updateDispSCC();
    }
}

void uGUIActionPalette::draw(cDraw* pDraw) {
    if (!mIsVisible) {
        return;
    }
    if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType != 1) {
        this->uGUIBase::draw(pDraw);
    }
}

void uGUIActionPalette::adjustScale() {
    const f32 scale = getScaleForDefaultResolution(1.0f);
    cGUIInstNull* t0 = mpInstNullGuideRoot;
    if (t0 != nullptr) {
        t0->setScaleX(scale);
        t0->setScaleY(scale);
        t0->setScaleZ(scale);
        cGUIInstNull* t1 = mpInstNullSCMRoot;
        if (t1 != nullptr) {
            t1->setScaleX(scale);
            t1->setScaleY(scale);
            t1->setScaleZ(scale);
            cGUIInstNull* t2 = mpInstNullSCCRoot;
            if (t2 != nullptr) {
                t2->setScaleX(scale);
                t2->setScaleY(scale);
                t2->setScaleZ(scale);
            }
        } else {
            cGUIInstNull* t2 = mpInstNullSCCRoot;
            if (t2 != nullptr) {
                t2->setScaleX(scale);
                t2->setScaleY(scale);
                t2->setScaleZ(scale);
            }
        }
    } else {
        cGUIInstNull* t1 = mpInstNullSCMRoot;
        if (t1 != nullptr) {
            t1->setScaleX(scale);
            t1->setScaleY(scale);
            t1->setScaleZ(scale);
            cGUIInstNull* t2 = mpInstNullSCCRoot;
            if (t2 != nullptr) {
                t2->setScaleX(scale);
                t2->setScaleY(scale);
                t2->setScaleZ(scale);
            }
        } else {
            cGUIInstNull* t2 = mpInstNullSCCRoot;
            if (t2 != nullptr) {
                t2->setScaleX(scale);
                t2->setScaleY(scale);
                t2->setScaleZ(scale);
            }
        }
    }
}

bool uGUIActionPalette::isForceSamplerLinear(cGUIObject* pObj) const {
    if (!this->uGUIBase::isForceSamplerLinear(pObj)) {
        if (mpInstNullGuideRoot != nullptr) {
            if (mpInstNullGuideRoot->mScale.x > 1.0f) {
                return true;
            }
        }
        return false;
    } else {
        return true;
    }
}

__attribute__((weak)) void uGUIActionPalette::setSCMEditMode(u32 uMode) {
    DDON_STUB("uGUIActionPalette::setSCMEditMode")
    /* stub */
}

void uGUIActionPalette::updateWaitGuide() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.isEnable()) {
        switch (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getMode()) {
        case sGUIExt::cSCM::MODE_SCM:
            replacePriority(12);
            setGuideToSCM(static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getMode());
            setNextFunc(&uGUIActionPalette::updateWaitSCM);
            updateWaitSCM();
            return;
        case sGUIExt::cSCM::MODE_SCC:
            replacePriority(12);
            setGuideToSCM(static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getMode());
            setNextFunc(&uGUIActionPalette::updateWaitSCC);
            updateWaitSCC();
            return;
        }
    }
    updateGuideToSCM();
    updateDispGuide();
}

MT_CTSTR uGUIActionPalette::getMsgSCC(const sGUIExt::cSCM::stSCCEditData* pEditData, cCharacterData* pData) {
    if (pEditData == nullptr || pData == nullptr) {
        return "";
    }
    switch (pEditData->mType) {
        case 3:
            if (pEditData->mCtgr < 6) {
                nCharacterData::stMessageSet& MsgSet = pData->getMessageSet(pEditData->mCtgr);
                if (pEditData->mId < 10) {
                    return MsgSet.message[pEditData->mId];
                }
            }
            break;
        case 4:
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgTmpMessage(pEditData->mCtgr, pEditData->mId, pData->getSex() != 0);
        case 5: {
            sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
            return pGUI->getMsgEmotionMessage(pEditData->mCtgr, pGUI->getEmotionResIdxFromEmotionIdx(pEditData->mCtgr, pEditData->mId));
        }
        case 6:
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgPawnOrderMessage(pEditData->mCtgr, pEditData->mId);
        default:
            break;
    }
    return "";
}

void uGUIActionPalette::updateWaitSCM() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getMode() != sGUIExt::cSCM::MODE_SCM) {
        replacePriority(7);
        setGuideToSCM(static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getMode());
        setNextFunc(&uGUIActionPalette::updateWaitGuide);
    } else {
        updateGuideToSCM();
        updateDispSCM();
    }
}

void uGUIActionPalette::updateGuideToSCM() {
    if (mpInstNullGuide == nullptr) {
        return;
    }
    if (mpInstNullSCM == nullptr) {
        return;
    }
    if (mpInstNullSCC == nullptr) {
        return;
    }
    f32 fAddFrm = getDeltaTime();
    mFrmGuideToSCM -= fAddFrm;
    if (mFrmGuideToSCM <= 0.0f) {
        mpInstNullGuide->setPosition(mPosGuideTarget);
        mpInstNullSCM->setPosition(mPosSCMTarget);
        mpInstNullSCC->setPosition(mPosSCCTarget);
        mpInstNullGuide->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlphaGuideTarget));
        mpInstNullSCM->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlphaSCMTarget));
        mpInstNullSCC->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlphaSCCTarget));
    } else {
        f32 fMoveRate = 0.5f;
        MtVector4 v4PosGuide = mpInstNullGuide->getPosition() + (mPosGuideTarget - mpInstNullGuide->getPosition()) * fMoveRate;
        MtVector4 v4PosSCM = mpInstNullSCM->getPosition() + (mPosSCMTarget - mpInstNullSCM->getPosition()) * fMoveRate;
        MtVector4 v4PosSCC = mpInstNullSCC->getPosition() + (mPosSCCTarget - mpInstNullSCC->getPosition()) * fMoveRate;
        mpInstNullGuide->setPosition(v4PosGuide);
        mpInstNullSCM->setPosition(v4PosSCM);
        mpInstNullSCC->setPosition(v4PosSCC);
        f32 fAlphaGuide = (mAlphaGuideTarget - mpInstNullGuide->getColorScale().w) * fMoveRate + mpInstNullGuide->getColorScale().w;
        f32 fAlphaSCM = (mAlphaSCMTarget - mpInstNullSCM->getColorScale().w) * fMoveRate + mpInstNullSCM->getColorScale().w;
        f32 fAlphaSCC = (mAlphaSCCTarget - mpInstNullSCC->getColorScale().w) * fMoveRate + mpInstNullSCC->getColorScale().w;
        mpInstNullGuide->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, fAlphaGuide));
        mpInstNullSCM->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, fAlphaSCM));
        mpInstNullSCC->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, fAlphaSCC));
    }
}

__attribute__((weak)) void uGUIActionPalette::updateDispGuide() {
    DDON_STUB("uGUIActionPalette::updateDispGuide")
    /* stub */
}

__attribute__((weak)) void uGUIActionPalette::updateDispSCM() {
    DDON_STUB("uGUIActionPalette::updateDispSCM")
    /* stub */
}

void uGUIActionPalette::updateDispSCC() {
    cCharacterData* pData = sGame::getInstance()->getCharData();
    u32 uCurrentPage = static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getCurrentPage(sGUIExt::cSCM::MODE_SCC);
    if (uCurrentPage >= 3) {
        return;
    }
    mPageDotSCC.setCurrentPos(uCurrentPage);
    if (cmpCurrentFunc(&uGUIActionPalette::updateWaitSCC)) {
        mPageDotSCC.setVisible(true);
        if (mpInst_msg_commu) {
            mpInst_msg_commu->setVisible(true);
        }
        if (mpInst_msg_command) {
            mpInst_msg_command->setVisible(true);
        }
        if (mpInst_Null_listall) {
            mpInst_Null_listall->setVisible(true);
        }
    }
    static const u32 tblFixSCC[7] = {0, 0, 0, 3, 1, 2, 4};
    for (u32 i = 0; i < 8; i++) {
        const sGUIExt::cSCM::stSCCEditData* pSccEditData = &static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.mSCCEditData[uCurrentPage][i];
        if (pSccEditData->mType <= 6) {
            if (pSccEditData->mType == 4) {
                const bool isVoice = static_cast<sGUIExt*>(sGUI::getInstance())->getTmpMessageVoiceId(pSccEditData->mCtgr, pSccEditData->mId) != 0xffffffff;
                u32 frame = isVoice ? uGUIBase::cReferenceUIIconComm::FIXF_VOICE : uGUIBase::cReferenceUIIconComm::FIXF_TMPPHRASE;
                mSCCBtn[i].mIconComm.setCurrentFrame(frame);
            } else {
                mSCCBtn[i].mIconComm.setCurrentFrame(tblFixSCC[pSccEditData->mType]);
            }
            if (mSCCBtn[i].mpObjMsg) {
                mSCCBtn[i].mpObjMsg->setAnalyzeTag(false);
                setObjectMessage(mSCCBtn[i].mpObjMsg, getMsgSCC(pSccEditData, pData), 0, false);
                if (pSccEditData->mState == sGUIExt::cSCM::SCMEDIT_STATE_EDIT) {
                    mSCCBtn[i].mpObjMsg->setColor(sGUIExt::FONT_COLOR_SELECT);
                } else if (pSccEditData->mState == sGUIExt::cSCM::SCMEDIT_STATE_DELETE) {
                    mSCCBtn[i].mpObjMsg->setColor(sGUIExt::FONT_COLOR_ERROR);
                } else {
                    mSCCBtn[i].mpObjMsg->setColor(sGUIExt::FONT_COLOR_DEFAULT);
                }
                if (sInputManager::getInstance()->getCustomKeyOn(static_cast<sGUIExt*>(sGUI::getInstance())->mSCM.getSCCPadBtnType(i), 0)) {
                    mSCCBtn[i].mpObjMsg->setColor(sGUIExt::FONT_COLOR_SELECT);
                }
            }
        }
    }
}

u32 uGUIActionPalette::getBtnIdFromPadBtn(sPadExt::PAD_BTN_TYPE btn, u32 uBitSkip) {
    if (btn >= sPadExt::PAD_BTN_TYPE_MAX) {
        return 9;
    }
    u32 uPad = static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getPadSetting(btn);
    if (uPad & 0x1000) {
        if (uBitSkip == 0) {
            return 0;
        }
        uBitSkip--;
    }
    if (uPad & 0x4000) {
        if (uBitSkip == 0) {
            return 1;
        }
        uBitSkip--;
    }
    if (uPad & 0x8000) {
        if (uBitSkip == 0) {
            return 2;
        }
        uBitSkip--;
    }
    if (uPad & 0x2000) {
        if (uBitSkip == 0) {
            return 3;
        }
        uBitSkip--;
    }
    if (uPad & 0x100) {
        if (uBitSkip == 0) {
            return 4;
        }
        uBitSkip--;
    }
    if (uPad & 0x400) {
        if (uBitSkip == 0) {
            return 6;
        }
        uBitSkip--;
    }
    if (uPad & 0x200) {
        if (uBitSkip == 0) {
            return 5;
        }
        uBitSkip--;
    }
    if (uPad & 0x800) {
        if (uBitSkip == 0) {
            return 7;
        }
        uBitSkip--;
    }
    if (uPad & 4) {
        if (uBitSkip == 0) {
            return 8;
        }
        uBitSkip--;
    }
    return 9;
}

void uGUIActionPalette::setSeal(u32 index, bool isSeal) {
    switch (index) {
    case 0:
    case 2: {
        uGUIActionPalette::stGuideBtn& guide = mGuideBtn[index];
        const bool isRU = index == 0;
        uGUIActionPalette::stSeal& seal = isRU ? mSealRU : mSealRL;
        if (isSeal) {
            const f32 width = guide.mpObjMsg != nullptr ? guide.mpObjMsg->getMessageWidth() : 0.0f;
            if (seal.mpObjTexCenter != nullptr) {
                const f32 t2 = seal.mpObjTexCenter->getSize().y;
                MtFloat2 t1;
                t1.x = width;
                t1.y = t2;
                seal.mpObjTexCenter->setSize(t1);
            }
            if (seal.mpObjTexLeft != nullptr) {
                seal.mpObjTexLeft->setPositionX(-width);
            }
            setObjectMessage(guide.mpObjBtn, "S", 0, false);
            if (seal.mpObjTexRight != nullptr) {
                seal.mpObjTexRight->setVisible(true);
            }
        } else {
            setObjectMessage(guide.mpObjBtn, cGUIUtility::getIconRCFromBtn(isRU ? sPadExt::UI_RU : sPadExt::UI_RL, false), 0, false);
            if (seal.mpObjTexRight != nullptr) {
                seal.mpObjTexRight->setVisible(false);
            }
        }
        break;
    }
    }
}

const MtDTI& uGUIActionPalette::getDTI() const {
    return uGUIActionPalette::DTI;
}

