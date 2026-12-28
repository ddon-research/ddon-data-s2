// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICharacterEdit.h"
#include "Protocol/PacketData/Character.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cComponentManager.h"
#include "cControl.h"
#include "cEditChargeInfoUpdator.h"
#include "cEditParam.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetLoginServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "nCharacterData.h"
#include "nCharacterEdit.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "rCharacterEditColorDef.h"
#include "rCharacterEditVoicePalette.h"
#include "rEquipPresetPalette.h"
#include "../../XFramework/rGUI.h"
#include "rSndPitchLimit.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPadExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "uCharacterEdit.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEditSaveLoadFlow.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICharaEditPartsWrap.h"
#include "uGUIGPShop.h"
#include "uGUISystemMsg.h"
#include "uGUIsMenuBase.h"
#include "uMockUpModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nGUIExt { using StringKeyCustomIconTag = MtStringEx<128>; }
namespace nCharacterEdit { using GuideIconTag = nGUIExt::StringKeyCustomIconTag; }
namespace nCharacterEdit { void getGuideIconTag(nCharacterEdit::GuideIconTag& guideIconTag, nKeyCustom::KB_CUSTOM keyCustom); }

MtObject* uGUICharacterEdit::MyDTI::newInstance() const {
    return new (16u) uGUICharacterEdit;
}

void* uGUICharacterEdit::operator new(size_t sz, u32 align) {
    return uGUICharacterEdit::getAllocator()->memAlloc(sz, align, uGUICharacterEdit::DTI.getID());
}

MtObject* uGUICharacterEdit::cList::MyDTI::newInstance() const {
    return new (16u) uGUICharacterEdit::cList;
}

MtObject* uGUICharacterEdit::cListStage::MyDTI::newInstance() const {
    return new (16u) cListStage;
}

MtObject* uGUICharacterEdit::cListEquip::MyDTI::newInstance() const {
    return new (16u) cListEquip;
}

MtObject* uGUICharacterEdit::cGUIUnderHelpMsg::MyDTI::newInstance() const {
    return new (16u) uGUICharacterEdit::cGUIUnderHelpMsg;
}

MtObject* uGUICharacterEdit::cIndex::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cIndex::DTI)->memAlloc(sizeof(cIndex), 16u, cIndex::DTI.getID())) cIndex;
}

uGUICharacterEdit::uGUICharacterEdit() : uGUIsMenuBase(0u, false) {
    mProc = PR_MAIN;
    mProcOld = PR_MAIN;
    mpGUIRes = nullptr;
    mSubProc = 0u;
    mUndoNum = 0u;
    mVoiceIndex = 0;
    mVoiceSaveIdx = -1;
    mVoiceSavePitch = 0.0f;
    mPersonalitySaveIdx = -1;
    mSubInit = false;
    mBuildMode = BUILD_MODE_CREATE;
    mRegisterCategory = nCharacterEdit::CATE_NAME;
    mBuildAfterFrame = 0;
    mDir = nCharacterEdit::DIR_UP;
    mEdit = nGUIExt::CHARA_EDIT_PLAYER;
    mVoicePitches.fill(1);
    mpPartsArray = nullptr;
    mDebugInfoDraw = false;
    mpCharacterEdit = nullptr;
    memset(&mInst, 0, sizeof(mInst));
    memset(&mObj, 0, sizeof(mObj));
    mSystemMsgTicket = sArchiveManager::INVALID_TICKET;
    mVCtrlPtrArray.fill(nullptr);
    mMainListArray.setAutoDelete(true);
    mListStageArray.setAutoDelete(true);
    mListEquipArray.setAutoDelete(true);
    mIndexArray.setAutoDelete(true);
    mGUIUnderHelpMsgArray.setAutoDelete(true);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUICharacterEdit"), 0u, false);
    mVAR_sw = 8u;
    mVAR_change_flow = 2u;
    mpGUISystemMsg = nullptr;
    mpSaveLoadFlow = nullptr;
    mpFocusParts = nullptr;
    mpOpenParts = nullptr;
    for (u32 i = 0; i < 2; i++) {
        mNameInputed[i] = false;
    }
    mBuildPartsIndex = 0u;
    mpBottunCtrl_Camera = nullptr;
    mpBottunCtrl_EquipSub = nullptr;
    mpBottunCtrl_StageSub = nullptr;
    mpBottunCtrl_PrSub = nullptr;
    mpBottunCtrl_PrMain = nullptr;
    mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_INIT;
    mEditDialogRno = EDIT_DIALOG_INIT;
    mGpShopRno = GP_SHOP_ROUTINE_INIT;
    mIsChangeScr = false;
    mSetFlow = 1u;
    mLastStagePos = 0;
    mLastEquipPos = 0;
    mVarGap = 0;
    mVarMargin = 0;
    mLastStageIsLeft = true;
    mLastEquipIsLeft = true;
    resetNameInput();
    mIsHelperDefaultActive.fill(false);
    mInitWarnType = nCharacterEdit::INIT_WARN_NONE;
    mInitWarnTypeOld = nCharacterEdit::INIT_WARN_NONE;
    mpGUIGoldStonShop = nullptr;
}

__attribute__((noinline)) uGUICharacterEdit::~uGUICharacterEdit() {
    DDON_STUB("uGUICharacterEdit::~uGUICharacterEdit")
    /* stub */
}

void uGUICharacterEdit::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUICharacterEdit::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CHAREDIT_GUI"), 129u, 1454634570l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_GMD", 0u)) {
                if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_HELP_GMD", 1u)) {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_DIALOG_GMD", 2u)) {
                        return loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_VOICECAST_GMD", 3u);
                    }
                }
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_GMD", 0u)) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_HELP_GMD", 1u)) {
                if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_DIALOG_GMD", 2u)) {
                    return loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_VOICECAST_GMD", 3u);
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void uGUICharacterEdit::setup() {
    DDON_STUB("uGUICharacterEdit::setup")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::setUpInstObj() {
    DDON_STUB("uGUICharacterEdit::setUpInstObj")
    /* stub */
}

MT_CTSTR uGUICharacterEdit::getNameFromCategory(nCharacterEdit::CATE cate) {
    switch (cate) {
        case nCharacterEdit::CATE_NAME:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u);
        }
        case nCharacterEdit::CATE_SEX:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 3u);
        }
        case nCharacterEdit::CATE_PRISET:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 4u);
        }
        case nCharacterEdit::CATE_FACE:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 5u);
        }
        case nCharacterEdit::CATE_HAIR:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 6u);
        }
        case nCharacterEdit::CATE_FACE_RINKAKU:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 7u);
        }
        case nCharacterEdit::CATE_EYE:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 8u);
        }
        case nCharacterEdit::CATE_EYEBROW:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 9u);
        }
        case nCharacterEdit::CATE_NOSE:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 10u);
        }
        case nCharacterEdit::CATE_MOUSE:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 11u);
        }
        case nCharacterEdit::CATE_EAR:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 12u);
        }
        case nCharacterEdit::CATE_MAKE:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 13u);
        }
        case nCharacterEdit::CATE_COLOR:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 14u);
        }
        case nCharacterEdit::CATE_BODY:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 15u);
        }
        case nCharacterEdit::CATE_VOICE:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 16u);
        }
        case nCharacterEdit::CATE_PERSONAL:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 17u);
        }
        case nCharacterEdit::CATE_VOICE_FREQUENTLY:
        {
            return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 18u);
        }
        default:
        {
            return nullptr;
        }
    }
}

__attribute__((weak)) void uGUICharacterEdit::setUpEquipStageList() {
    DDON_STUB("uGUICharacterEdit::setUpEquipStageList")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::setUpRegistCtrl() {
    DDON_STUB("uGUICharacterEdit::setUpRegistCtrl")
    /* stub */
}

void uGUICharacterEdit::setLeftTopUserName(MT_CTSTR pFirstName, MT_CTSTR pLastName) {
    if (mObj.msg_name_m_txt == nullptr) {
        return;
    }
    mObj.msg_name_m_txt->mMsgAttr = mObj.msg_name_m_txt->mMsgAttr & 0xFFFFFFF7u;
    MtStringEx<128> tmp;
    tmp.format("%s %s", pFirstName, pLastName);
    setObjectMessage(static_cast<cGUIObject*>(mObj.msg_name_m_txt), &tmp.mStr[0], 0u, false);
}

bool uGUICharacterEdit::setProc(uGUICharacterEdit::PR proc, bool force, bool isInitLight) {
    if (mProc == proc) {
        if (!force) {
            return false;
        }
    }
    mProcOld = mProc;
    mProc = proc;
    mpCurrentFunc = !isInitLight ? static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2) : static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInitLight);
    mSetFlow = 1;
    if (proc <= 8) {
        if (proc != PR_MAIN) {
            if (proc == PR_SUB) {
                if (cGUIUtility::isSalon(mEdit)) {
                    reserveFlow(4u, force);
                    mSetFlow = 40;
                } else {
                    reserveFlow(1u, force);
                    mSetFlow = 29;
                }
            }
        } else {
            if (cGUIUtility::isSalon(mEdit)) {
                reserveFlow(3u, force);
                mSetFlow = 41;
            } else {
                reserveFlow(0u, force);
                mSetFlow = 31;
            }
        }
    } else {
        if (proc == PR_END) {
            if (cGUIUtility::isSalon(mEdit)) {
                reserveFlow(5u, force);
            } else {
                reserveFlow(2u, force);
            }
            mSetFlow = 2;
        } else {
            if (proc == PR_GP_SHOP) {
                if (cGUIUtility::isSalon(mEdit)) {
                    reserveFlow(3u, force);
                    mSetFlow = 41;
                } else {
                    reserveFlow(0u, force);
                    mSetFlow = 31;
                }
            }
        }
    }
    return true;
}

__attribute__((weak)) void uGUICharacterEdit::buildParts(nCharacterEdit::CATE category, uGUICharacterEdit::BUILD_MODE buildMode) {
    DDON_STUB("uGUICharacterEdit::buildParts")
    /* stub */
}

void uGUICharacterEdit::resetVoiceIdx() {
    rCharacterEditVoicePalette* pVoicePallete = findeEditVoicePallete();
    if (pVoicePallete != nullptr) {
        u32 length = pVoicePallete->getDataNum();
        if (length != 0) {
            cCharacterEditVoicePalette* pData = pVoicePallete->getData(0);
            if (pData != nullptr) {
                mVoiceSaveIdx = pData->mUID;
            }
        }
        pVoicePallete->release();
    }
    mPersonalitySaveIdx = 1;
    mVoicePitches.fill(1);
    if (mpCharacterEdit == nullptr) {
        return;
    }
    const cEditParam* pEditParam = mpCharacterEdit->getEditParam();
    if (pEditParam == nullptr) {
        return;
    }
    rCharacterEditVoicePalette* pCharEditPalette = findeEditVoicePallete();
    if (pCharEditPalette == nullptr) {
        return;
    }
    rSndPitchLimit* pPitchRes = getSndPitchLimit();
    if (pPitchRes == nullptr) {
        pCharEditPalette->release();
        return;
    }
    u32 size = pCharEditPalette->getDataNum();
    for (u32 index = 0; index < size; index++) {
        cCharacterEditVoicePalette* pData = pCharEditPalette->getData(index);
        if (pData != nullptr) {
            if (pData->mUID == static_cast<u32>(pEditParam->mVoice)) {
                cSndPitchLimitData* pPitchData = static_cast<sSoundExt*>(sSound::getInstance())->getSndPitchLimit(pPitchRes, pData->mUID, pEditParam->mBodyType);
                if (pPitchData == nullptr) {
                    return;
                }
                f32 max = static_cast<f32>(pPitchData->mLimitUpper);
                f32 min = static_cast<f32>(pPitchData->mLimitDowner);
                f32 value = static_cast<f32>(pEditParam->mVoicePitch);
                s32 sliderPos = rCharacterEdit::toSlider(value, min, max, VOICE_PITCH_DIV_NUM);
                mVoicePitches[index] = sliderPos;
                mVoiceSaveIdx = pData->mUID;
            }
        }
    }
    pCharEditPalette->release();
}

__attribute__((weak)) void uGUICharacterEdit::updateInit2() {
    DDON_STUB("uGUICharacterEdit::updateInit2")
    /* stub */
}

void uGUICharacterEdit::loadEquipIcon() {
    if (mpCharacterEdit == nullptr) {
        return;
    }
    if (!mpCharacterEdit->isSavedStageEquipInfo()) {
        return;
    }
    u32 length = mListEquipArray.length();
    u32 saveIndex = 0;
    for (u32 i = 0; i < length; i++) {
        const nCharacterEdit::stEquipIconCash& cash = mpCharacterEdit->getEquipSaveInfo(i);
        mListEquipArray[i]->mIsLeft = cash.mIsLeft;
        if (mpCharacterEdit->mIsCoordinateOriginal) {
            if (mListEquipArray[i]->mIsOriginal) {
                saveIndex = i;
            }
        } else {
            if (!mListEquipArray[i]->mIsOriginal) {
                if (mListEquipArray[i]->mPresetTagID == mpCharacterEdit->mCoordinateTagID) {
                    saveIndex = i;
                }
            }
        }
    }
    cVerticalListEx* pCtrlV = mVCtrlPtrArray[PR_SELECT_EQUIP];
    if (pCtrlV != nullptr) {
        pCtrlV->setCurrentPos(saveIndex, false);
        changeEquipCoordinate(saveIndex);
    }
}

u32 uGUICharacterEdit::evCtrlTop(cControl::Message* msg) {
    if (mProc == PR_SUB) {
        if (mVCtrlPtrArray.elems[0] != nullptr) {
            if (mVCtrlPtrArray.elems[0]->cControl::getCurrentPos() < static_cast<int>(mIndexArray.mLength)) {
                if (static_cast<unsigned int>(static_cast<cIndex*>(mIndexArray.mpArray[static_cast<unsigned int>(mVCtrlPtrArray.elems[0]->cControl::getCurrentPos())])->mCategory - 4) <= 8) {
                    setInputEvent(103u);
                } else {
                    setInputEvent(99u);
                }
            } else {
                setInputEvent(99u);
            }
        } else {
            if (static_cast<int>(mIndexArray.mLength) > 0) {
                if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mIndexArray.mpArray) + 8)) - 4u) <= 8u) {
                    setInputEvent(103u);
                } else {
                    setInputEvent(99u);
                }
            } else {
                setInputEvent(99u);
            }
        }
    } else {
        setInputEvent(100u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlDecide(cControl::Message* msg) {
    if (mProc != PR_SELECT_EQUIP) {
        if (mProc == PR_SELECT_STAGE) {
            setInputEvent(76u);
        } else {
            if (mProc == PR_MAIN) {
                if (mVCtrlPtrArray.elems[0] != nullptr) {
                    if (mVCtrlPtrArray.elems[0]->cControl::getCurrentPos() < static_cast<int>(mIndexArray.mLength)) {
                        evCtrlDecideMainCore(static_cast<s32>(static_cast<cIndex*>(mIndexArray.mpArray[static_cast<unsigned int>(mVCtrlPtrArray.elems[0]->cControl::getCurrentPos())])->mCategory), static_cast<cControl::Message*>(nullptr));
                    } else {
                        evCtrlDecideMainCore(17, static_cast<cControl::Message*>(nullptr));
                    }
                } else {
                    if (static_cast<int>(mIndexArray.mLength) > 0) {
                        evCtrlDecideMainCore(static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mIndexArray.mpArray) + 8)), static_cast<cControl::Message*>(nullptr));
                    } else {
                        evCtrlDecideMainCore(17, static_cast<cControl::Message*>(nullptr));
                    }
                }
            }
        }
    } else {
        setInputEvent(82u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlCancel(cControl::Message* msg) {
    // Approximate from the ELF
    if (mProc != PR_SUB) {
        if (mProc != PR_MAIN) {
            return 0;
        } else {
            if (mEdit == nGUIExt::CHARA_EDIT_PAWN) {
            }
            setInputEvent(71u);
            return 0;
        }
    } else {
        cVerticalListEx* v0_0 = mVCtrlPtrArray.elems[0];
        s32 v0_1;
        if (v0_0 == nullptr) {
            v0_1 = 0;
        } else {
            v0_1 = v0_0->getCurrentPos();
        }
        u32 v1_1 = mIndexArray.size();
        if (v0_1 < static_cast<int>(v1_1)) {
            if (mIndexArray[static_cast<unsigned int>(v0_1)]->mCategory == nCharacterEdit::CATE_VOICE) {
                goto region_a03159;
            }
        }
        s32 v2_2;
        if (v0_0 == nullptr) {
            v2_2 = 0;
        } else {
            v2_2 = v0_0->getCurrentPos();
        }
        if (v2_2 >= static_cast<int>(v1_1)) {
            goto region_a0316a;
        } else {
            if (mIndexArray[static_cast<unsigned int>(v2_2)]->mCategory != nCharacterEdit::CATE_PERSONAL) {
                goto region_a0316a;
            }
        }
        region_a03159:;
        if (mpCharacterEdit != nullptr) {
            mpCharacterEdit->stopVoice();
        }
        region_a0316a:;
        if (mpOpenParts != nullptr) {
            mpOpenParts = nullptr;
        }
        return 0;
    }
}

u32 uGUICharacterEdit::evCtrlOpenStageList(cControl::Message* msg) {
    if (mpOpenParts == nullptr) {
        setInputEvent(75u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlOpenEquipList(cControl::Message* msg) {
    if (mpOpenParts == nullptr) {
        setInputEvent(81u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlStartSaveLoad(cControl::Message* msg) {
    setInputEvent(73u);
    return 0;
}

u32 uGUICharacterEdit::evCtrlEditDefault(cControl::Message* msg) {
    if (mpCharacterEdit != nullptr) {
        if (mpCharacterEdit->mInitWarnCount[4] != 0) {
            setInputEvent(74u);
        } else {
            mpCharacterEdit->addCountInitWarn(nCharacterEdit::INIT_WARN_DEFAULT);
            setInputEvent(70u);
            mInitWarnType = nCharacterEdit::INIT_WARN_DEFAULT;
        }
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlMouseClickMain(cControl::Message* msg) {
    switch (mProc) {
    case PR_MAIN:
        updateMainListFocus(false);
        evCtrlDecideMainCore(getVPos(PR_MAX), nullptr);
        break;
    case PR_SUB:
        setInputEvent(INPUTEVENT_CLOSE_SUB_GUI);
        break;
    default:
        break;
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlMouseOverMain(cControl::Message* msg) {
    return 0;
}

u32 uGUICharacterEdit::evCtrlUndo(cControl::Message* msg) {
    if (static_cast<unsigned int>(mProc) <= 1) {
        setInputEvent(101u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlRedo(cControl::Message* msg) {
    if (static_cast<unsigned int>(mProc) <= 1) {
        setInputEvent(102u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlMoveV(cControl::Message* msg) {
    if (msg != nullptr) {
        mDir = static_cast<nCharacterEdit::DIR>(msg->reason != nGUIExt::BTN_START);
        if (mProc == PR_SUB) {
            if (mpOpenParts != nullptr) {
                if (mVCtrlPtrArray.elems[1] != nullptr) {
                    mVCtrlPtrArray.elems[1]->setCurrentPos(mVCtrlPtrArray.elems[1]->cControl::getOldPos(), false);
                }
            }
            setInputEvent(98u);
        } else {
            setInputEvent(87u);
        }
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlMoveLeft(cControl::Message* msg) {
    if (mProc == PR_SELECT_EQUIP) {
        setInputEvent(85u);
    } else {
        if (mProc == PR_SELECT_STAGE) {
            setInputEvent(79u);
        }
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlMoveRight(cControl::Message* msg) {
    if (mProc == PR_SELECT_EQUIP) {
        setInputEvent(86u);
    } else {
        if (mProc == PR_SELECT_STAGE) {
            setInputEvent(80u);
        }
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlCancelStageList(cControl::Message* msg) {
    if (mpOpenParts == nullptr) {
        setInputEvent(78u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlMouseClickStage(cControl::Message* msg) {
    if (mProc != PR_SELECT_STAGE) {
        if (mProc != PR_SUB) {
            if (mProc == PR_MAIN) {
                if (mpOpenParts == nullptr) {
                    setInputEvent(75u);
                }
            }
        } else {
            if (mpOpenParts == nullptr) {
                setInputEvent(75u);
            }
        }
    } else {
        if (mpOpenParts == nullptr) {
            if (msg->click_vol != 2) {
                if (msg->click_vol == 1) {
                    setInputEvent(80u);
                } else {
                    if (msg->click_vol == 0) {
                        setInputEvent(79u);
                    }
                }
            } else {
                if (mVCtrlPtrArray.elems[6] != nullptr) {
                    if (msg->mouse_hit_id < mVCtrlPtrArray.elems[6]->::cControl::mItemNum) {
                        mVCtrlPtrArray.elems[6]->setCurrentPos(msg->mouse_hit_id, false);
                    }
                }
                setInputEvent(77u);
            }
        }
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlMouseOverStage(cControl::Message* msg) {
    if (mProc == PR_SELECT_STAGE) {
        if (mpOpenParts == nullptr) {
            if (mVCtrlPtrArray.elems[6] != nullptr) {
                if (msg->mouse_hit_id < mVCtrlPtrArray.elems[6]->::cControl::mItemNum) {
                    mVCtrlPtrArray.elems[6]->setCurrentPos(msg->mouse_hit_id, false);
                }
            }
            if (msg->click_vol == 2) {
                setInputEvent(87u);
            }
        }
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlCancelEquipList(cControl::Message* msg) {
    if (mpOpenParts == nullptr) {
        setInputEvent(84u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlMouseClickEquip(cControl::Message* msg) {
    if (mProc != PR_SELECT_EQUIP) {
        if (mProc != PR_SUB) {
            if (mProc == PR_MAIN) {
                if (mpOpenParts == nullptr) {
                    setInputEvent(81u);
                }
            }
        } else {
            if (mpOpenParts == nullptr) {
                setInputEvent(81u);
            }
        }
    } else {
        if (mpOpenParts == nullptr) {
            if (msg->click_vol != 2) {
                if (msg->click_vol == 1) {
                    setInputEvent(86u);
                } else {
                    if (msg->click_vol == 0) {
                        setInputEvent(85u);
                    }
                }
            } else {
                if (mVCtrlPtrArray.elems[7] != nullptr) {
                    if (msg->mouse_hit_id < mVCtrlPtrArray.elems[7]->::cControl::mItemNum) {
                        mVCtrlPtrArray.elems[7]->setCurrentPos(msg->mouse_hit_id, false);
                    }
                }
                setInputEvent(83u);
            }
        }
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlMouseOverEquip(cControl::Message* msg) {
    if (mProc == PR_SELECT_EQUIP) {
        if (mpOpenParts == nullptr) {
            if (mVCtrlPtrArray.elems[7] != nullptr) {
                if (msg->mouse_hit_id < mVCtrlPtrArray.elems[7]->::cControl::mItemNum) {
                    mVCtrlPtrArray.elems[7]->setCurrentPos(msg->mouse_hit_id, false);
                }
            }
            if (msg->click_vol == 2) {
                setInputEvent(87u);
            }
        }
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlMouseOverCamera(cControl::Message* msg) {
    return 0;
}

rSndPitchLimit* uGUICharacterEdit::getSndPitchLimit() const {
    if (mpCharacterEdit != nullptr) {
        return mpCharacterEdit->mpSndPitchLimit;
    } else {
        return nullptr;
    }
}

void uGUICharacterEdit::updateGpUI() {
    if (mObj.msg_stone_m_number != nullptr) {
        MtString str;
        cGUIUtility::makeNumberString(str, static_cast<s32>(sItemManager::getInstance()->getGp()), false);
        setObjectMessage(mObj.msg_stone_m_number, str.ptr(), 0u, false);
    }
}

void uGUICharacterEdit::saveEquipIcon() {
    if (mpCharacterEdit == nullptr) {
        return;
    }
    u32 length = mListEquipArray.length();
    for (u32 i = 0; i < length; i++) {
        nCharacterEdit::stEquipIconCash cash;
        cash.mIsLeft = mListEquipArray[i]->mIsLeft;
        mpCharacterEdit->saveEquipIconInfo(cash, i);
    }
}

void uGUICharacterEdit::saveStageIcon() {
    if (mpCharacterEdit == nullptr) {
        return;
    }
    u32 length = mListStageArray.length();
    for (u32 i = 0; i < length; i++) {
        nCharacterEdit::stStageIconCash cash;
        cash.mIsLeft = mListStageArray[i]->mIsLeft;
        mpCharacterEdit->saveStageIconInfo(cash, i);
    }
}

void uGUICharacterEdit::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpSaveLoadFlow != nullptr) {
        mpSaveLoadFlow->kill();
        mpSaveLoadFlow = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
    }
    mpGUISystemMsg = nullptr;
    if (mpGUIGoldStonShop != nullptr) {
        mpGUIGoldStonShop->mEndType = 0;
        mpGUIGoldStonShop->end();
    }
    mpGUIGoldStonShop = nullptr;
}

void uGUICharacterEdit::move() {
    this->uGUIsMenuBase::move();
    moveInputPad();
    changeHelpMessage();
    updateUnderHelp();
    updateCameraForbit();
}

void uGUICharacterEdit::moveInputPad() {
    if (!manageEnv() || mIsChangeScr) {
        return;
    }
    switch (mProc) {
    case PR_SELECT_STAGE: {
        bool isKeyBordRel = sInputManager::getInstance()->getCustomKeyRelease(nKeyCustom::KEY_CUSTOM_UI_DECIDE, 0) != 0;
        if (!isKeyBordRel) {
            isKeyBordRel = sInputManager::getInstance()->getCustomKeyRelease(nKeyCustom::KEY_CUSTOM_UI_CANCEL, 0) != 0;
        }
        bool isUpdate = false;
        if (sInputManager::getInstance()->getCustomKeyRelease(nKeyCustom::KEY_CUSTOM_UI_RT, 0) || isKeyBordRel) {
            isUpdate = true;
        }
        if (isUpdate) {
            evInputCloseStageList(false);
            setProc(mProcOld, false, false);
        }
        break;
    }
    case PR_SELECT_EQUIP: {
        bool isKeyBordRel = sInputManager::getInstance()->getCustomKeyRelease(nKeyCustom::KEY_CUSTOM_UI_DECIDE, 0) != 0;
        if (!isKeyBordRel) {
            isKeyBordRel = sInputManager::getInstance()->getCustomKeyRelease(nKeyCustom::KEY_CUSTOM_UI_CANCEL, 0) != 0;
        }
        bool isUpdate = false;
        if (sInputManager::getInstance()->getCustomKeyRelease(nKeyCustom::KEY_CUSTOM_UI_LT, 0) || isKeyBordRel) {
            isUpdate = true;
        }
        if (isUpdate) {
            evInputCloseEquipList(false);
            setProc(mProcOld, false, false);
        }
        break;
    }
    default:
        break;
    }
}

void uGUICharacterEdit::changeHelpMessage() {
    MT_CTSTR pStr = getHelpMessage();
    if (pStr != nullptr && mHelpMessage != pStr) {
        mHelpMessage = pStr;
        setObjectMessage(mObj.msg_exp_m_exp, mHelpMessage, 0, false);
    }
}

__attribute__((weak)) void uGUICharacterEdit::updateUnderHelp() {
    DDON_STUB("uGUICharacterEdit::updateUnderHelp")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::updateCameraForbit() {
    DDON_STUB("uGUICharacterEdit::updateCameraForbit")
    /* stub */
}

void uGUICharacterEdit::moveInput() {
    if (!manageEnv() || mIsChangeScr) {
        return;
    }
    switch (mProc) {
    case PR_MAIN:
        getVControl(PR_MAIN)->execute();
        if (mpBottunCtrl_StageSub != nullptr) {
            mpBottunCtrl_StageSub->execute();
        }
        if (mpBottunCtrl_EquipSub != nullptr) {
            mpBottunCtrl_EquipSub->execute();
        }
        break;
    case PR_SUB:
        if (mpOpenParts != nullptr) {
            mpOpenParts->moveInputParts();
            getVControl(PR_MAX)->execute();
        } else {
            moveInputParts();
            getVControl(PR_MAX)->execute();
            if (mpBottunCtrl_PrMain != nullptr) {
                mpBottunCtrl_PrMain->execute();
            }
            if (!mIsNameInput_move) {
                if (mpOpenParts == nullptr) {
                    if (mpBottunCtrl_StageSub != nullptr) {
                        mpBottunCtrl_StageSub->execute();
                    }
                    if (mpBottunCtrl_EquipSub != nullptr) {
                        mpBottunCtrl_EquipSub->execute();
                    }
                }
            }
        }
        break;
    case PR_SELECT_STAGE:
        if (mpOpenParts == nullptr) {
            getVControl(PR_SELECT_STAGE)->execute();
        }
        if (mpBottunCtrl_StageSub != nullptr) {
            mpBottunCtrl_StageSub->execute();
        }
        break;
    case PR_SELECT_EQUIP:
        if (mpOpenParts == nullptr) {
            getVControl(PR_SELECT_EQUIP)->execute();
        }
        if (mpBottunCtrl_EquipSub != nullptr) {
            mpBottunCtrl_EquipSub->execute();
        }
        break;
    default:
        getVControl(PR_MAX)->execute();
        break;
    }
    if (mpBottunCtrl_Camera != nullptr) {
        mpBottunCtrl_Camera->execute();
    }
}

bool uGUICharacterEdit::isOpenParts() const {
    return mpOpenParts != nullptr;
}

void uGUICharacterEdit::evInputCloseStageList(bool isCancel) {
    u32 v0_8 = mListStageArray.mLength;
    if (v0_8 != 0) {
        cControl* v0_9 = mpBottunCtrl_StageSub;
        for (unsigned int i0_3 = 0;;) {
            if (mListStageArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                if (!static_cast<cListStage*>(mListStageArray.getBuffer()[static_cast<int>(i0_3)])->mIsNonRight) {
                    v0_9->eraseMouseTouchListPosVol(static_cast<s32>(i0_3), 0);
                    v0_9->eraseMouseTouchListPosVol(static_cast<s32>(i0_3), 1);
                }
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mpCharacterEdit != nullptr) {
        if (mVCtrlPtrArray.elems[6] != nullptr) {
            if (isCancel) {
                mVCtrlPtrArray.elems[6]->setCurrentPos(mLastStagePos, false);
                if (mListStageArray.getBuffer()[mLastStagePos] != nullptr) {
                    static_cast<cListStage*>(mListStageArray.getBuffer()[mLastStagePos])->mIsLeft = mLastStageIsLeft;
                }
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 11u);
            } else {
                if (static_cast<unsigned int>(mVCtrlPtrArray.elems[6]->cControl::getCurrentPos()) < mListStageArray.mLength) {
                    bool t0 = static_cast<cListStage*>(mListStageArray.getBuffer()[mVCtrlPtrArray.elems[6]->cControl::getCurrentPos()])->mIsLeft;
                    mpCharacterEdit->mNeedStageIdx = mVCtrlPtrArray.elems[6]->cControl::getCurrentPos();
                    mpCharacterEdit->mNeedTimeIdx = static_cast<u32>(!t0);
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 11u);
                }
            }
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 11u);
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 11u);
    }
}

void uGUICharacterEdit::evInputCloseEquipList(bool isCancel) {
    clearMouseOverEquipLR(mpBottunCtrl_EquipSub);
    cVerticalListEx* pCtrlV = mVCtrlPtrArray.elems[7];
    if (mpCharacterEdit != nullptr && pCtrlV != nullptr) {
        if (isCancel) {
            pCtrlV->setCurrentPos(mLastEquipPos, false);
            cListEquip* const list_equip = mListEquipArray[mLastEquipPos];
            if (list_equip != nullptr) {
                list_equip->mIsLeft = mLastEquipIsLeft;
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(11);
        } else {
            s32 vPos = pCtrlV->getCurrentPos();
            changeEquipCoordinate(vPos);
            if (mpCharacterEdit->mCoordinateTagID == mpCharacterEdit->mNeedCoordinateTagID) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(11);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(470);
            }
        }
    }
}

void uGUICharacterEdit::setInputEventWrap(u32 inputEvent) {
    setInputEvent(inputEvent);
}

__attribute__((weak)) void uGUICharacterEdit::moveEvent() {
    DDON_STUB("uGUICharacterEdit::moveEvent")
    /* stub */
}

rSoundRequest* uGUICharacterEdit::getSoundRes() {
    if (mpCharacterEdit != nullptr) {
        return mpCharacterEdit->mpSndReqEdit;
    } else {
        return nullptr;
    }
}

void uGUICharacterEdit::evInputTopSubChild() {
    // Approximate from the ELF
    if (mpPartsArray != nullptr) {
        if (mVCtrlPtrArray.elems[1] != nullptr) {
            if (static_cast<unsigned int>(mVCtrlPtrArray.elems[1]->cControl::getCurrentPos()) < mpPartsArray->mChildArray.mLength) {
                uGUICharaEditPartsWrap::cPartsBase* pChild = mpPartsArray->getChildParts(static_cast<u32>(mVCtrlPtrArray.elems[1]->cControl::getCurrentPos()));
                s32 v0_0;
                if (mVCtrlPtrArray.elems[0] == nullptr) {
                    v0_0 = 0;
                } else {
                    v0_0 = mVCtrlPtrArray.elems[0]->cControl::getCurrentPos();
                }
                if (v0_0 < static_cast<int>(mIndexArray.mLength)) {
                    if (mIndexArray[static_cast<unsigned int>(v0_0)]->mCategory != nCharacterEdit::CATE_PERSONAL) {
                        if (mIndexArray[static_cast<unsigned int>(v0_0)]->mCategory == nCharacterEdit::CATE_VOICE) {
                            f32 t1 = pChild->getSelectIdx(0u, nCharacterEdit::PARTS_EVENT_TOP);
                            mpCharacterEdit->getEditParam()->mVoice = static_cast<int>(t1);
                            mpCharacterEdit->requestVoice();
                            return;
                        }
                    } else {
                        if (pChild != nullptr) {
                            const MtDTI& t0 = pChild->getDTI();
                            MT_CTSTR v1_1 = uGUICharaEditPartsWrap::cPartsRadioButton::DTI.mName;
                            const MtDTI* v1_0 = &t0;
                            unsigned int v4_9;
                            for (;;) {
                                if (v1_1 == v1_0->mName) {
                                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pChild) + 440)) == 0) {
                                        v4_9 = 1;
                                    } else {
                                        v4_9 = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pChild) + 440)) + 3096)) + 1u;
                                    }
                                    mpCharacterEdit->getEditParam()->mPersonality = static_cast<s32>(v4_9);
                                    mpCharacterEdit->requestVoice();
                                    return;
                                }
                                if (v1_0->mpParent != nullptr) {
                                    v1_0 = v1_0->mpParent;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void uGUICharacterEdit::evInputEditDefault() {
    if (mpCharacterEdit != nullptr) {
        mpCharacterEdit->initEdit(false);
        mpCharacterEdit->updatePartsAll();
        resetVoiceIdx();
        cEditParam* t0 = mpCharacterEdit->getEditParam();
        if (t0 != nullptr) {
            mPersonalitySaveIdx = t0->mPersonality;
            uGUICharaEditPartsWrap::cPartsBase* v0_10 = mpPartsArray;
            if (v0_10 != nullptr) {
                u32 v0_11 = v0_10->mChildArray.mLength;
                if (v0_11 != 0) {
                    for (unsigned int i0_3 = 0;;) {
                        if (v0_10->mChildArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                            static_cast<uGUICharaEditPartsWrap::cPartsBase*>(v0_10->mChildArray.getBuffer()[static_cast<int>(i0_3)])->callbackEditDefault();
                        }
                        if (v0_11 != (i0_3 + 1u)) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
            if (mpCharacterEdit != nullptr) {
                mpCharacterEdit->registerRedoUndo(nCharacterEdit::EDIT_TYPE_DEFAULT);
                return;
            }
        }
    }
}

void uGUICharacterEdit::evInputOpenStageList() {
    unfocusMainListArray();
    registMouseOverStageLR(mpBottunCtrl_StageSub);
    const s32 last_stage_pos = mVCtrlPtrArray.elems[6] != nullptr ? mVCtrlPtrArray.elems[6]->getCurrentPos() : 0;
    mLastStagePos = last_stage_pos;
    cListStage *const list_stage = mListStageArray[last_stage_pos];
    if (list_stage != nullptr) {
        mLastStageIsLeft = list_stage->mIsLeft;
    }
}

void uGUICharacterEdit::evInputOpenEquipList() {
    unfocusMainListArray();
    registMouseOverEquipLR(mpBottunCtrl_EquipSub);
    const s32 last_equip_pos = mVCtrlPtrArray[7] != nullptr ? mVCtrlPtrArray[7]->getCurrentPos() : 0;
    mLastEquipPos = last_equip_pos;
    cListEquip *const list_equip = mListEquipArray[last_equip_pos];
    if (list_equip != nullptr) {
        mLastEquipIsLeft = list_equip->mIsLeft;
    }
}

void uGUICharacterEdit::evInputMoveVSub() {
    // Approximate from the ELF
    PR v0_1 = mProc;
    s32 v0_0;
    if (mVCtrlPtrArray.elems[(static_cast<unsigned int>(v0_1) <= 10) ? v0_1 : PR_MAIN] == nullptr) {
        v0_0 = 0;
    } else {
        v0_0 = mVCtrlPtrArray.elems[(static_cast<unsigned int>(v0_1) <= 10) ? v0_1 : PR_MAIN]->cControl::getOldPos();
    }
    unsigned int v1_3;
    if (v0_1 != PR_MAIN) {
        v1_3 = v0_0;
    } else {
        if (v0_0 >= static_cast<int>(mIndexArray.mLength)) {
            v1_3 = 17;
        } else {
            if (mIndexArray.getBuffer()[v0_0] == nullptr) {
                v1_3 = 17;
            } else {
                v1_3 = static_cast<cIndex*>(mIndexArray.getBuffer()[v0_0])->mCategory;
            }
        }
    }
    uGUICharaEditPartsWrap::cPartsBase* v2_0 = mpPartsArray;
    if (v2_0 != nullptr) {
        if (v2_0->mChildArray.mLength != 0) {
            s32 v2_1;
            if (mVCtrlPtrArray.elems[0] == nullptr) {
                v2_1 = 0;
            } else {
                v2_1 = mVCtrlPtrArray.elems[0]->cControl::getCurrentPos();
            }
            unsigned int v4_3;
            if (v2_1 >= static_cast<int>(mIndexArray.mLength)) {
                return;
            } else {
                if (static_cast<unsigned int>(mIndexArray[static_cast<unsigned int>(v2_1)]->mCategory) > 16) {
                    return;
                } else {
                    if (((0x7FF0u >> (mIndexArray[static_cast<unsigned int>(v2_1)]->mCategory & 31)) & 1u) != 0) {
                        v4_3 = v1_3;
                    } else {
                        if (((0x18007u >> (mIndexArray[static_cast<unsigned int>(v2_1)]->mCategory & 31)) & 1u) != 0) {
                            v4_3 = 0;
                        } else {
                            return;
                        }
                    }
                }
            }
            uGUICharaEditPartsWrap::cPartsBase* t0 = v2_0->getChildParts(v4_3);
            if (t0 != nullptr) {
                t0->evInputPartsMoveV();
                return;
            }
        }
    }
}

u32 uGUICharacterEdit::evParts(uGUICharaEditPartsWrap::cPartsBase* pBase, nCharacterEdit::PARTS_EVENT ev, bool isRegistRedoUndo) {
    // Approximate from the ELF
    if (pBase != nullptr) {
        if (mpCharacterEdit != nullptr) {
            u32 typeNum = pBase->getEditActiveTypeNum();
            if (typeNum != 0) {
                u32 v0_9 = -typeNum;
                for (unsigned int i0_11 = 0;;) {
                    nCharacterEdit::EDIT_TYPE editType = static_cast<nCharacterEdit::EDIT_TYPE>(pBase->getEditType(static_cast<s32>(i0_11)));
                    f32 selectIdx = pBase->getSelectIdx(i0_11, ev);
                    mpCharacterEdit->changeShape(editType, selectIdx, static_cast<s32>(ev), static_cast<MtObject*>(pBase), isRegistRedoUndo && ((v0_9 + i0_11) == 0xFFFFFFFFu));
                    if (((v0_9 + i0_11) + 1u) != 0) {
                        i0_11 += 1u;
                    } else {
                        break;
                    }
                }
            }
            s32 v2_0;
            if (mVCtrlPtrArray.elems[0] == nullptr) {
                v2_0 = 0;
            } else {
                v2_0 = mVCtrlPtrArray.elems[0]->cControl::getCurrentPos();
            }
            if (v2_0 >= static_cast<int>(mIndexArray.mLength)) {
                goto region_a059e4;
            } else {
                if (mIndexArray[static_cast<unsigned int>(v2_0)]->mCategory == nCharacterEdit::CATE_VOICE) {
                    if (ev != nCharacterEdit::PARTS_EVENT_DECIDE) {
                        if (ev == nCharacterEdit::PARTS_EVENT_TOP) {
                            f32 t0 = pBase->getSelectIdx(0u, nCharacterEdit::PARTS_EVENT_TOP);
                            mpCharacterEdit->getEditParam()->mVoice = static_cast<int>(t0);
                        } else {
                            goto region_a059e4;
                        }
                    }
                } else {
                    goto region_a059e4;
                }
            }
            mpCharacterEdit->requestVoice();
            region_a059e4:;
            s32 v6_0;
            if (mVCtrlPtrArray.elems[0] == nullptr) {
                v6_0 = 0;
            } else {
                v6_0 = mVCtrlPtrArray.elems[0]->cControl::getCurrentPos();
            }
            if (v6_0 < static_cast<int>(mIndexArray.mLength)) {
                if (mIndexArray[static_cast<unsigned int>(v6_0)]->mCategory == nCharacterEdit::CATE_PERSONAL) {
                    changePersonal(pBase, ev);
                }
            }
        }
    }
    return 0;
}

void uGUICharacterEdit::changePersonal(uGUICharaEditPartsWrap::cPartsBase* pBase, nCharacterEdit::PARTS_EVENT ev) {
    if (ev != nCharacterEdit::PARTS_EVENT_DECIDE) {
        if (ev == nCharacterEdit::PARTS_EVENT_CANCEL) {
            s32 t0 = mPersonalitySaveIdx;
            mpCharacterEdit->getEditParam()->mPersonality = t0;
        } else {
            if (ev == nCharacterEdit::PARTS_EVENT_TOP) {
                if (pBase != nullptr) {
                    const MtDTI& t1 = pBase->getDTI();
                    MT_CTSTR v0_1 = uGUICharaEditPartsWrap::cPartsRadioButton::DTI.mName;
                    for (const MtDTI* v0_0 = &t1;;) {
                        if (v0_1 == v0_0->mName) {
                            uGUICharaEditPartsWrap::cPartsRadioButton* pParsRadioButton = static_cast<uGUICharaEditPartsWrap::cPartsRadioButton*>(pBase);
                            if (pParsRadioButton->mRefRadioButton.mpCtrl != nullptr) {
                                s32 t2 = pParsRadioButton->mRefRadioButton.mpCtrl->getCurrentPos();
                                mpCharacterEdit->getEditParam()->mPersonality = t2 + 1;
                            } else {
                                mpCharacterEdit->getEditParam()->mPersonality = 1;
                            }
                            mpCharacterEdit->requestVoice();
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
            }
        }
    } else {
        mpCharacterEdit->requestVoice();
        mPersonalitySaveIdx = mpCharacterEdit->getEditParam()->mPersonality;
    }
}

void uGUICharacterEdit::reqestUndoRedo(nCharacterEdit::EDIT_TYPE type) {
    if (mpCharacterEdit == nullptr) {
        return;
    }
    mpCharacterEdit->registerRedoUndo(type);
}

void uGUICharacterEdit::evCloseSubChild() {
    if (mpPartsArray != nullptr) {
        cVerticalListEx* pCtrlV = mVCtrlPtrArray.elems[1];
        if (pCtrlV != nullptr) {
            u32 vPos = pCtrlV->getCurrentPos();
            if (vPos < mpPartsArray->mChildArray.mLength) {
                uGUICharaEditPartsWrap::cPartsBase* pChild = mpPartsArray->getChildParts(vPos);
                if (pChild != nullptr) {
                    evParts(pChild, nCharacterEdit::PARTS_EVENT_CANCEL, false);
                }
                if (mProc != PR_MAIN) {
                    mProcOld = mProc;
                    mProc = PR_MAIN;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                    mSetFlow = 1;
                    if (cGUIUtility::isSalon(mEdit)) {
                        reserveFlow(3u, false);
                        mSetFlow = 41;
                    } else {
                        reserveFlow(0u, false);
                        mSetFlow = 31;
                    }
                }
            } else {
                if (mProc != PR_MAIN) {
                    mProcOld = mProc;
                    mProc = PR_MAIN;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                    mSetFlow = 1;
                    if (cGUIUtility::isSalon(mEdit)) {
                        reserveFlow(3u, false);
                        mSetFlow = 41;
                    } else {
                        reserveFlow(0u, false);
                        mSetFlow = 31;
                    }
                }
            }
        } else {
            if (mProc != PR_MAIN) {
                mProcOld = mProc;
                mProc = PR_MAIN;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                mSetFlow = 1;
                if (cGUIUtility::isSalon(mEdit)) {
                    reserveFlow(3u, false);
                    mSetFlow = 41;
                } else {
                    reserveFlow(0u, false);
                    mSetFlow = 31;
                }
            }
        }
    } else {
        if (mProc != PR_MAIN) {
            mProcOld = mProc;
            mProc = PR_MAIN;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
            mSetFlow = 1;
            if (cGUIUtility::isSalon(mEdit)) {
                reserveFlow(3u, false);
                mSetFlow = 41;
            } else {
                reserveFlow(0u, false);
                mSetFlow = 31;
            }
        }
    }
}

s32 uGUICharacterEdit::getVPos(s32 idx) const {
    bool v0_0;
    s32 v0_1;
    if (idx != 11) {
        v0_0 = false;
        v0_1 = idx;
    } else {
        v0_0 = mProc == PR_MAX;
        v0_1 = mProc;
    }
    s32 v2_4;
    if (mVCtrlPtrArray.elems[(static_cast<unsigned int>(v0_1) <= 10) ? static_cast<unsigned int>(v0_1) : 0u] == nullptr) {
        v2_4 = 0;
    } else {
        unsigned int v1_1;
        if (!v0_0) {
            v1_1 = v0_1;
        } else {
            v1_1 = mProc;
        }
        v2_4 = mVCtrlPtrArray.elems[(v1_1 <= 10u) ? v1_1 : 0u]->cControl::getCurrentPos();
    }
    if (v0_1 != 0) {
        return v2_4;
    }
    nCharacterEdit::CATE v4_0;
    if (v2_4 >= static_cast<int>(mIndexArray.mLength)) {
        v4_0 = nCharacterEdit::CATE_MAX;
    } else {
        v4_0 = mIndexArray[static_cast<unsigned int>(v2_4)]->mCategory;
    }
    return static_cast<s32>(v4_0);
}

void uGUICharacterEdit::updatePtr() {
    if (mpCharacterEdit != nullptr) {
        if (!mpCharacterEdit->isEnable()) {
            mpCharacterEdit = nullptr;
        }
    }
    if (mpSaveLoadFlow != nullptr) {
        if (!mpSaveLoadFlow->isEnable()) {
            mpSaveLoadFlow = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUIGoldStonShop != nullptr) {
        if (!mpGUIGoldStonShop->isEnable()) {
            mpGUIGoldStonShop = nullptr;
        }
    }
}

void uGUICharacterEdit::reboot() {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 17) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 17)) | 4;
    setPlayingFlow(getFlow(1u), true);
    mProcOld = mProc;
    mProc = PR_MAIN;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
    mSetFlow = 1;
    if (cGUIUtility::isSalon(mEdit)) {
        reserveFlow(3u, true);
        mSetFlow = 41;
    } else {
        reserveFlow(0u, true);
        mSetFlow = 31;
    }
}

s32 uGUICharacterEdit::getEditImageOffset(nCharacterEdit::EDIT_TYPE type, u32 index) const {
    if (static_cast<int>(type) <= 44) {
        if (static_cast<int>(type) <= 31) {
            if (static_cast<int>(type) <= 19) {
                switch (static_cast<unsigned int>(type - 5)) {
                    case 0:
                    {
                        return 500;
                    }
                    case 2:
                    {
                        return 600;
                    }
                    case 4:
                    {
                        return (index == 0) ? 700 : 601;
                    }
                    case 6:
                    {
                        return 200;
                    }
                    default:
                    {
                        return 0;
                    }
                }
            } else {
                if (type == nCharacterEdit::EDIT_TYPE_EYE) {
                    return 100;
                } else {
                    return 0;
                }
            }
        } else {
            if (type == nCharacterEdit::EDIT_TYPE_NOSE) {
                return 300;
            } else {
                return 0;
            }
        }
    } else {
        if (type == nCharacterEdit::EDIT_TYPE_MOUSE) {
            return 400;
        } else {
            return 0;
        }
    }
}

void uGUICharacterEdit::setFirstName(MT_CTSTR name) {
    mFirstName = name;
    setLeftTopUserName(mFirstName, mLastName);
    if (mpCharacterEdit != nullptr) {
        mpCharacterEdit->setFirstName(name);
    }
}

void uGUICharacterEdit::setLastName(MT_CTSTR name) {
    mLastName = name;
    setLeftTopUserName(mFirstName, mLastName);
    if (mpCharacterEdit != nullptr) {
        mpCharacterEdit->setLastName(name);
    }
}

void uGUICharacterEdit::updateParts() {
    setPartsVisibleAll(false, mpPartsArray);
    s32 num = 0;
    getVisiblePartsNum(mpPartsArray, num);
    if (mVCtrlPtrArray[1] != nullptr) {
        mVCtrlPtrArray[1]->resetItemNum(num > 0 ? num : 1, nullptr, mVCtrlPtrArray[1]->mCurrentPos);
    }
    updateParts(mpPartsArray, 0, 0);
    if (mBuildAfterFrame < 100) {
        mBuildAfterFrame++;
    }
}

void uGUICharacterEdit::setPartsVisibleAll(bool b, uGUICharaEditPartsWrap::cPartsBase* pBase) {
    if (pBase != nullptr) {
        for (s32 i = 0; i < static_cast<s32>(pBase->mChildArray.length()); i++) {
            uGUICharaEditPartsWrap::cPartsBase* p = pBase->mChildArray[i];
            p->mInst.setVisible(b);
            setPartsVisibleAll(b, p);
        }
    }
}

s32 uGUICharacterEdit::updateParts(uGUICharaEditPartsWrap::cPartsBase* pBase, s32 initY, s32 floor) {
    if (pBase == nullptr) {
        return 0;
    }
    s32 nowY = initY;
    s32 nextInitY = 0;
    s32 addAll = 0;
    for (s32 i = 0; i < static_cast<s32>(pBase->mChildArray.length()); ++i) {
        uGUICharaEditPartsWrap::cPartsBase* p = pBase->mChildArray[i];
        if (p == nullptr) {
            continue;
        }
        p->setPos(MtVector2(0.0f, static_cast<f32>(nowY)), mBuildAfterFrame == 0);
        p->mInst.setVisible(true);
        s32 offsetY = getPartsOffsetY(p);
        nowY += offsetY;
        addAll += offsetY;
        p->update();
        if (p->isFocus()) {
            mpFocusParts = p;
        }
        if (!p->mIsClose) {
            if (p->getDTI() == uGUICharaEditPartsWrap::cPartsMask::DTI) {
                uGUICharaEditPartsWrap::cPartsMask* pMask = nullptr;
                uGUIBase::kindCast<uGUICharaEditPartsWrap::cPartsMask>(pMask, p);
                if (pMask != nullptr) {
                    pMask->setMaskSizeY(0);
                }
            }
            nextInitY = offsetY;
            s32 add = updateParts(p, nextInitY, floor + 1);
            if (p->getDTI() == uGUICharaEditPartsWrap::cPartsMask::DTI) {
                uGUICharaEditPartsWrap::cPartsMask* pMask = nullptr;
                uGUIBase::kindCast<uGUICharaEditPartsWrap::cPartsMask>(pMask, p);
                if (pMask != nullptr) {
                    pMask->setMaskSizeY(add);
                }
            }
            addAll += add;
            nowY += add;
        }
    }
    return addAll;
}

s32 uGUICharacterEdit::getPartsOffsetY(uGUICharaEditPartsWrap::cPartsBase* pBase) {
    if (pBase != nullptr) {
        const u32 id = pBase->getDTI().getID();
        if (id == uGUICharaEditPartsWrap::cPartsRadioButton::DTI.mID) {
            s32 t0 = pBase->getNextY();
            return t0 + getVariableInitParamS32FromId(26u);
        } else {
            if (id == uGUICharaEditPartsWrap::cPartsSlider::DTI.mID) {
                return getVariableInitParamS32FromId(25u);
            } else {
                if (id == uGUICharaEditPartsWrap::cPartsPulldown::DTI.mID) {
                    return getVariableInitParamS32FromId(24u);
                } else {
                    if (id != uGUICharaEditPartsWrap::cPartsColor::DTI.mID) {
                        if (id != uGUICharaEditPartsWrap::cPartsColorEye::DTI.mID) {
                            if (id != uGUICharaEditPartsWrap::cPartsColorHairAll::DTI.mID) {
                                if (id == uGUICharaEditPartsWrap::cPartsImage::DTI.mID) {
                                    s32 t1 = pBase->getNextY();
                                    return getVariableInitParamS32FromId(23u) + t1;
                                } else {
                                    if (id == uGUICharaEditPartsWrap::cPartsHList::DTI.mID) {
                                        return getVariableInitParamS32FromId(12u);
                                    } else {
                                        if (id != uGUICharaEditPartsWrap::cPartsRadioSlider::DTI.mID) {
                                            return 0;
                                        } else {
                                            return 43;
                                        }
                                    }
                                }
                            } else {
                                s32 t2 = pBase->getNextY();
                                return getVariableInitParamS32FromId(21u) + t2;
                            }
                        } else {
                            s32 t2 = pBase->getNextY();
                            return getVariableInitParamS32FromId(21u) + t2;
                        }
                    } else {
                        s32 t2 = pBase->getNextY();
                        return getVariableInitParamS32FromId(21u) + t2;
                    }
                }
            }
        }
    } else {
        return 0;
    }
}

void uGUICharacterEdit::focusParts(uGUICharaEditPartsWrap::cPartsBase* pBase, s32& num, s32 focusNum) {
    if (pBase == nullptr) {
        return;
    }
    for (s32 i = 0; i < static_cast<s32>(pBase->mChildArray.length()); i++) {
        uGUICharaEditPartsWrap::cPartsBase* p = pBase->mChildArray[i];
        if (p == nullptr) {
            continue;
        }
        if (p->isCanFocus()) {
            bool focus = (num == focusNum);
            if (mpOpenParts != nullptr) {
                focus = false;
                if (static_cast<s32>(mpOpenParts->mChildArray.length()) > 0) {
                    uGUICharaEditPartsWrap::cPartsBase* pFocusParts = mpOpenParts->mChildArray[0];
                    if (pFocusParts != nullptr && static_cast<s32>(pFocusParts->mChildArray.length()) > 0) {
                        focus = (pFocusParts->mChildArray[0] == p);
                    }
                }
            }
            bool oldFocus = p->isFocus();
            p->setFocus(focus);
            if (focus) {
                if (focus != p->isOldFocus()) {
                    p->evChangeFocus(mDir, true);
                }
            } else {
                if (focus != p->isOldFocus()) {
                    p->evChangeFocus(mDir, false);
                }
            }
            if (focus) {
                if (p->getCtrl() == nullptr && isWindowActive()) {
                    setPointerPosReq(p->getPointerPos(this));
                }
            }
            num++;
        }
        if (!p->mIsClose) {
            focusParts(p, num, focusNum);
        }
    }
}

void uGUICharacterEdit::updateInitLight() {
    updateInitCommon();
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateWait);
}

MT_CTSTR uGUICharacterEdit::getHelpMessage() {
    if (mVCtrlPtrArray.elems[0] != nullptr) {
        if (mVCtrlPtrArray.elems[0]->cControl::getCurrentPos() < static_cast<int>(mIndexArray.mLength)) {
            switch (static_cast<cIndex*>(mIndexArray.mpArray[static_cast<unsigned int>(mVCtrlPtrArray.elems[0]->cControl::getCurrentPos())])->mCategory) {
                case nCharacterEdit::CATE_NAME:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 0u);
                }
                case nCharacterEdit::CATE_SEX:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 1u);
                }
                case nCharacterEdit::CATE_PRISET:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 2u);
                }
                case nCharacterEdit::CATE_FACE:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 3u);
                }
                case nCharacterEdit::CATE_HAIR:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 4u);
                }
                case nCharacterEdit::CATE_FACE_RINKAKU:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 5u);
                }
                case nCharacterEdit::CATE_EYE:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 6u);
                }
                case nCharacterEdit::CATE_EYEBROW:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 7u);
                }
                case nCharacterEdit::CATE_NOSE:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 8u);
                }
                case nCharacterEdit::CATE_MOUSE:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 9u);
                }
                case nCharacterEdit::CATE_EAR:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 10u);
                }
                case nCharacterEdit::CATE_MAKE:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 11u);
                }
                case nCharacterEdit::CATE_COLOR:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 12u);
                }
                case nCharacterEdit::CATE_BODY:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 13u);
                }
                case nCharacterEdit::CATE_VOICE:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 14u);
                }
                case nCharacterEdit::CATE_PERSONAL:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 15u);
                }
                case nCharacterEdit::CATE_VOICE_FREQUENTLY:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 16u);
                }
                default:
                {
                    return "";
                }
            }
        } else {
            return "";
        }
    } else {
        if (static_cast<int>(mIndexArray.mLength) > 0) {
            switch (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*mIndexArray.mpArray) + 8)) {
                case 0:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 0u);
                }
                case 1:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 1u);
                }
                case 2:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 2u);
                }
                case 3:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 3u);
                }
                case 4:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 4u);
                }
                case 5:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 5u);
                }
                case 6:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 6u);
                }
                case 7:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 7u);
                }
                case 8:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 8u);
                }
                case 9:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 9u);
                }
                case 10:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 10u);
                }
                case 11:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 11u);
                }
                case 12:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 12u);
                }
                case 13:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 13u);
                }
                case 14:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 14u);
                }
                case 15:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 15u);
                }
                case 16:
                {
                    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 16u);
                }
                default:
                {
                    return "";
                }
            }
        } else {
            return "";
        }
    }
}

bool uGUICharacterEdit::isFlowAnimEnd() {
    nGUI::FLOW* pFlow = getPlayingFlow();
    if (pFlow != nullptr) {
        u32 t0 = getProcessEndCondition(pFlow->id);
        return t0 == 3;
    } else {
        return false;
    }
}

void uGUICharacterEdit::updateInit() {
    updateInit2();
}

__attribute__((weak)) void uGUICharacterEdit::updateInitCommon() {
    DDON_STUB("uGUICharacterEdit::updateInitCommon")
    /* stub */
}

void uGUICharacterEdit::updateWait() {
    switch (mProc) {
    case PR_MAIN:
        moveMainList();
        break;
    case PR_SUB:
        moveSub();
        break;
    case PR_WARNING_DECIDE:
        moveDialog();
        break;
    case PR_WARNING_INIT:
        moveDialogInit();
        break;
    case PR_SELECT_SAVE_LOAD:
        moveSaveLoad();
        break;
    case PR_WARNING_EXIT:
        moveDialogExit();
        break;
    case PR_GP_SHOP:
        moveGpShop();
        break;
    default:
        break;
    }
    updateChargeIcon();
    updateStageEquipList();
    cGUIUtility::setPosY(mInst.base_sub, mRefCursor.getPosition().y + getVariableInitParamS32FromId(18u) * 0.5f);
}

void uGUICharacterEdit::setUnderHelperUI() {
    switch (mProc) {
    case PR_MAIN:
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_LB, getGMDHelp(18), HELPER_HISTORY_L);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_RB, getGMDHelp(19), HELPER_HISTORY_R);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_X, getGMDHelp(20), HELPER_DEFAULT);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_LSTICK_UP, getGMDHelp(22), HELPER_MODEL_ROTA);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_RSTICK_UP, getGMDHelp(23), HELPER_CAMERA_ROTA);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_Y, getGMDHelp(26), HELPER_PAUSE);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_START, getGMDHelp(21), HELPER_SAVE_LOAD);
        setEquipIconActive(true);
        setStageIconActive(true);
        break;
    case PR_SUB:
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_LB, getGMDHelp(18), HELPER_HISTORY_L);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_RB, getGMDHelp(19), HELPER_HISTORY_R);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_X, getGMDHelp(20), HELPER_DEFAULT);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_LSTICK_UP, getGMDHelp(22), HELPER_MODEL_ROTA);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_RSTICK_UP, getGMDHelp(23), HELPER_CAMERA_ROTA);
        setEquipIconActive(true);
        setStageIconActive(true);
        switch (getVPos(0)) {
        case nCharacterEdit::CATE_NAME:
        case nCharacterEdit::CATE_SEX:
        case nCharacterEdit::CATE_PRISET:
        case nCharacterEdit::CATE_BODY:
        case nCharacterEdit::CATE_VOICE_FREQUENTLY:
            break;
        case nCharacterEdit::CATE_VOICE:
        case nCharacterEdit::CATE_PERSONAL:
            addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_Y, getGMDHelp(28), HELPER_TRIAL_VOICE);
            break;
        default:
            addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_Y, getGMDHelp(27), HELPER_TRIAL_FACE);
            break;
        }
        break;
    case PR_WARNING_DECIDE:
    case PR_WARNING_EXIT:
    case PR_WARNING_INIT:
    case PR_WARNING_CARD:
        addUnderHelp(nKeyCustom::KEY_CUSTOM_LSTICK_UP, getGMDHelp(22), HELPER_MODEL_ROTA);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_RSTICK_UP, getGMDHelp(23), HELPER_CAMERA_ROTA);
    case PR_SELECT_SAVE_LOAD:
    case PR_GP_SHOP:
        setEquipIconActive(false);
        setStageIconActive(false);
        break;
    case PR_SELECT_STAGE:
        addUnderHelp(nKeyCustom::KEY_CUSTOM_LSTICK_UP, getGMDHelp(22), HELPER_MODEL_ROTA);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_RSTICK_UP, getGMDHelp(23), HELPER_CAMERA_ROTA);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_Y, getGMDHelp(26), HELPER_PAUSE);
        setEquipIconActive(false);
        setStageIconActive(true);
        break;
    case PR_SELECT_EQUIP:
        addUnderHelp(nKeyCustom::KEY_CUSTOM_LSTICK_UP, getGMDHelp(22), HELPER_MODEL_ROTA);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_RSTICK_UP, getGMDHelp(23), HELPER_CAMERA_ROTA);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_Y, getGMDHelp(26), HELPER_PAUSE);
        setEquipIconActive(true);
        setStageIconActive(false);
        break;
    default:
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_LB, getGMDHelp(18), HELPER_HISTORY_L);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_RB, getGMDHelp(19), HELPER_HISTORY_R);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_X, getGMDHelp(20), HELPER_DEFAULT);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_LSTICK_UP, getGMDHelp(22), HELPER_MODEL_ROTA);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_RSTICK_UP, getGMDHelp(23), HELPER_CAMERA_ROTA);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_Y, getGMDHelp(26), HELPER_PAUSE);
        addUnderHelp(nKeyCustom::KEY_CUSTOM_UI_START, getGMDHelp(21), HELPER_SAVE_LOAD);
        setEquipIconActive(true);
        setStageIconActive(true);
        break;
    }
}

void uGUICharacterEdit::updateExit() {
    static_cast<sCameraExt*>(sCamera::getInstance())->gcfOff(sCameraExt::GCF_NO_CTRL_EDIT);
    if ((mAttr & 1u) == 0) {
        end();
    }
}

void uGUICharacterEdit::moveDialog() {
    switch (mEditDialogRno) {
        case EDIT_DIALOG_INIT:
        {
            if (mpGUISystemMsg == nullptr) {
                if (static_cast<unsigned int>(mEdit - 3) > 1) {
                    if (static_cast<unsigned int>(mEdit - 1) > 1) {
                        if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 23u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) == nullptr) {
                            if (mProc != PR_MAIN) {
                                mProcOld = mProc;
                                mProc = PR_MAIN;
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                mSetFlow = 1;
                                if (cGUIUtility::isSalon(mEdit)) {
                                    reserveFlow(3u, false);
                                    mSetFlow = 41;
                                    mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                                } else {
                                    reserveFlow(0u, false);
                                    mSetFlow = 31;
                                    mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                                }
                            } else {
                                mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                            }
                        } else {
                            mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                        }
                    } else {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->checkEditNameType(mFirstName.ptr(), mLastName.ptr(), mEdit) != nCharacterEdit::NAME_CHECK_OK) {
                            if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 23u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) == nullptr) {
                                if (mProc != PR_MAIN) {
                                    mProcOld = mProc;
                                    mProc = PR_MAIN;
                                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                    mSetFlow = 1;
                                    if (cGUIUtility::isSalon(mEdit)) {
                                        reserveFlow(3u, false);
                                        mSetFlow = 41;
                                        mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                                    } else {
                                        reserveFlow(0u, false);
                                        mSetFlow = 31;
                                        mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                                    }
                                } else {
                                    mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                                }
                            } else {
                                mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                            }
                        } else {
                            MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 12u);
                            MT_CTSTR decideMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 3u);
                            MT_CTSTR cancelMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 6u);
                            if (!cGUIUtility::isSalon(mEdit)) {
                                uGUISystemMsg* t1 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                                if ((mpGUISystemMsg = t1) != nullptr) {
                                    t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                } else {
                                    if (mProc == PR_MAIN) {
                                        t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                    } else {
                                        mProcOld = mProc;
                                        mProc = PR_MAIN;
                                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                        mSetFlow = 1;
                                        if (cGUIUtility::isSalon(mEdit)) {
                                            reserveFlow(3u, false);
                                            mSetFlow = 41;
                                            mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                        } else {
                                            reserveFlow(0u, false);
                                            mSetFlow = 31;
                                            mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                        }
                                    }
                                }
                            } else {
                                uGUISystemMsg* t1 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 12u), 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                                if ((mpGUISystemMsg = t1) != nullptr) {
                                    t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                } else {
                                    if (mProc == PR_MAIN) {
                                        t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                    } else {
                                        mProcOld = mProc;
                                        mProc = PR_MAIN;
                                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                        mSetFlow = 1;
                                        if (cGUIUtility::isSalon(mEdit)) {
                                            reserveFlow(3u, false);
                                            mSetFlow = 41;
                                            mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                        } else {
                                            reserveFlow(0u, false);
                                            mSetFlow = 31;
                                            mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                        }
                                    }
                                }
                            }
                            mEditDialogRno = EDIT_DIALOG_WAIT_EDIT;
                        }
                    }
                } else {
                    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 12u);
                    MT_CTSTR decideMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 3u);
                    MT_CTSTR cancelMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 6u);
                    if (!cGUIUtility::isSalon(mEdit)) {
                        uGUISystemMsg* t1 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        if ((mpGUISystemMsg = t1) != nullptr) {
                            t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                        } else {
                            if (mProc == PR_MAIN) {
                                t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                            } else {
                                mProcOld = mProc;
                                mProc = PR_MAIN;
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                mSetFlow = 1;
                                if (cGUIUtility::isSalon(mEdit)) {
                                    reserveFlow(3u, false);
                                    mSetFlow = 41;
                                    mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                } else {
                                    reserveFlow(0u, false);
                                    mSetFlow = 31;
                                    mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                }
                            }
                        }
                    } else {
                        uGUISystemMsg* t1 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 12u), 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        if ((mpGUISystemMsg = t1) != nullptr) {
                            t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                        } else {
                            if (mProc == PR_MAIN) {
                                t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                            } else {
                                mProcOld = mProc;
                                mProc = PR_MAIN;
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                mSetFlow = 1;
                                if (cGUIUtility::isSalon(mEdit)) {
                                    reserveFlow(3u, false);
                                    mSetFlow = 41;
                                    mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                } else {
                                    reserveFlow(0u, false);
                                    mSetFlow = 31;
                                    mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                }
                            }
                        }
                    }
                    mEditDialogRno = EDIT_DIALOG_WAIT_EDIT;
                }
            } else {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
                if (static_cast<unsigned int>(mEdit - 3) > 1) {
                    if (static_cast<unsigned int>(mEdit - 1) > 1) {
                        if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 23u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) == nullptr) {
                            if (mProc != PR_MAIN) {
                                mProcOld = mProc;
                                mProc = PR_MAIN;
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                mSetFlow = 1;
                                if (cGUIUtility::isSalon(mEdit)) {
                                    reserveFlow(3u, false);
                                    mSetFlow = 41;
                                    mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                                } else {
                                    reserveFlow(0u, false);
                                    mSetFlow = 31;
                                    mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                                }
                            } else {
                                mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                            }
                        } else {
                            mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                        }
                    } else {
                        if (static_cast<sGUIExt*>(sGUI::getInstance())->checkEditNameType(mFirstName.ptr(), mLastName.ptr(), mEdit) != nCharacterEdit::NAME_CHECK_OK) {
                            if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 23u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) == nullptr) {
                                if (mProc != PR_MAIN) {
                                    mProcOld = mProc;
                                    mProc = PR_MAIN;
                                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                    mSetFlow = 1;
                                    if (cGUIUtility::isSalon(mEdit)) {
                                        reserveFlow(3u, false);
                                        mSetFlow = 41;
                                        mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                                    } else {
                                        reserveFlow(0u, false);
                                        mSetFlow = 31;
                                        mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                                    }
                                } else {
                                    mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                                }
                            } else {
                                mEditDialogRno = EDIT_DIALOG_WAIT_NAME;
                            }
                        } else {
                            MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 12u);
                            MT_CTSTR decideMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 3u);
                            MT_CTSTR cancelMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 6u);
                            if (!cGUIUtility::isSalon(mEdit)) {
                                uGUISystemMsg* t1 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                                if ((mpGUISystemMsg = t1) != nullptr) {
                                    t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                } else {
                                    if (mProc == PR_MAIN) {
                                        t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                    } else {
                                        mProcOld = mProc;
                                        mProc = PR_MAIN;
                                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                        mSetFlow = 1;
                                        if (cGUIUtility::isSalon(mEdit)) {
                                            reserveFlow(3u, false);
                                            mSetFlow = 41;
                                            mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                        } else {
                                            reserveFlow(0u, false);
                                            mSetFlow = 31;
                                            mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                        }
                                    }
                                }
                            } else {
                                uGUISystemMsg* t1 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 12u), 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                                if ((mpGUISystemMsg = t1) != nullptr) {
                                    t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                } else {
                                    if (mProc == PR_MAIN) {
                                        t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                    } else {
                                        mProcOld = mProc;
                                        mProc = PR_MAIN;
                                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                        mSetFlow = 1;
                                        if (cGUIUtility::isSalon(mEdit)) {
                                            reserveFlow(3u, false);
                                            mSetFlow = 41;
                                            mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                        } else {
                                            reserveFlow(0u, false);
                                            mSetFlow = 31;
                                            mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                        }
                                    }
                                }
                            }
                            mEditDialogRno = EDIT_DIALOG_WAIT_EDIT;
                        }
                    }
                } else {
                    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 12u);
                    MT_CTSTR decideMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 3u);
                    MT_CTSTR cancelMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 6u);
                    if (!cGUIUtility::isSalon(mEdit)) {
                        uGUISystemMsg* t1 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        if ((mpGUISystemMsg = t1) != nullptr) {
                            t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                        } else {
                            if (mProc == PR_MAIN) {
                                t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                            } else {
                                mProcOld = mProc;
                                mProc = PR_MAIN;
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                mSetFlow = 1;
                                if (cGUIUtility::isSalon(mEdit)) {
                                    reserveFlow(3u, false);
                                    mSetFlow = 41;
                                    mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                } else {
                                    reserveFlow(0u, false);
                                    mSetFlow = 31;
                                    mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                }
                            }
                        }
                    } else {
                        uGUISystemMsg* t1 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 12u), 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        if ((mpGUISystemMsg = t1) != nullptr) {
                            t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                        } else {
                            if (mProc == PR_MAIN) {
                                t1->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                            } else {
                                mProcOld = mProc;
                                mProc = PR_MAIN;
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                mSetFlow = 1;
                                if (cGUIUtility::isSalon(mEdit)) {
                                    reserveFlow(3u, false);
                                    mSetFlow = 41;
                                    mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                } else {
                                    reserveFlow(0u, false);
                                    mSetFlow = 31;
                                    mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 0u, static_cast<rSoundRequest*>(nullptr));
                                }
                            }
                        }
                    }
                    mEditDialogRno = EDIT_DIALOG_WAIT_EDIT;
                }
            }
            break;
        }
        case EDIT_DIALOG_WAIT_NAME:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult == RESULT_EXIT) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                    if (mProc != PR_MAIN) {
                        mProcOld = mProc;
                        mProc = PR_MAIN;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                        mSetFlow = 1;
                        if (cGUIUtility::isSalon(mEdit)) {
                            reserveFlow(3u, false);
                            mSetFlow = 41;
                            mEditDialogRno = EDIT_DIALOG_END;
                        } else {
                            reserveFlow(0u, false);
                            mSetFlow = 31;
                            mEditDialogRno = EDIT_DIALOG_END;
                        }
                    } else {
                        mEditDialogRno = EDIT_DIALOG_END;
                    }
                }
            } else {
                if (mProc != PR_MAIN) {
                    mProcOld = mProc;
                    mProc = PR_MAIN;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                    mSetFlow = 1;
                    if (cGUIUtility::isSalon(mEdit)) {
                        reserveFlow(3u, false);
                        mSetFlow = 41;
                    } else {
                        reserveFlow(0u, false);
                        mSetFlow = 31;
                    }
                }
            }
            break;
        }
        case EDIT_DIALOG_WAIT_EDIT:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult == RESULT_EXIT) {
                    s32 choice = mpGUISystemMsg->getChoicePos(-1);
                    if (choice == 1) {
                        if (mProc == PR_MAIN) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 10u);
                            if (mpGUISystemMsg == nullptr) {
                                mEditDialogRno = EDIT_DIALOG_END;
                            } else {
                                mpGUISystemMsg->kill();
                                mpGUISystemMsg = nullptr;
                                mEditDialogRno = EDIT_DIALOG_END;
                            }
                        } else {
                            mProcOld = mProc;
                            mProc = PR_MAIN;
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                            mSetFlow = 1;
                            if (cGUIUtility::isSalon(mEdit)) {
                                reserveFlow(3u, false);
                                mSetFlow = 41;
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 10u);
                                if (mpGUISystemMsg == nullptr) {
                                    mEditDialogRno = EDIT_DIALOG_END;
                                } else {
                                    mpGUISystemMsg->kill();
                                    mpGUISystemMsg = nullptr;
                                    mEditDialogRno = EDIT_DIALOG_END;
                                }
                            } else {
                                reserveFlow(0u, false);
                                mSetFlow = 31;
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 10u);
                                if (mpGUISystemMsg == nullptr) {
                                    mEditDialogRno = EDIT_DIALOG_END;
                                } else {
                                    mpGUISystemMsg->kill();
                                    mpGUISystemMsg = nullptr;
                                    mEditDialogRno = EDIT_DIALOG_END;
                                }
                            }
                        }
                    } else {
                        if (choice != 0) {
                            if (mProc == PR_MAIN) {
                                if (mpGUISystemMsg == nullptr) {
                                    mEditDialogRno = EDIT_DIALOG_END;
                                } else {
                                    mpGUISystemMsg->kill();
                                    mpGUISystemMsg = nullptr;
                                    mEditDialogRno = EDIT_DIALOG_END;
                                }
                            } else {
                                mProcOld = mProc;
                                mProc = PR_MAIN;
                                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                mSetFlow = 1;
                                if (cGUIUtility::isSalon(mEdit)) {
                                    reserveFlow(3u, false);
                                    mSetFlow = 41;
                                    if (mpGUISystemMsg == nullptr) {
                                        mEditDialogRno = EDIT_DIALOG_END;
                                    } else {
                                        mpGUISystemMsg->kill();
                                        mpGUISystemMsg = nullptr;
                                        mEditDialogRno = EDIT_DIALOG_END;
                                    }
                                } else {
                                    reserveFlow(0u, false);
                                    mSetFlow = 31;
                                    if (mpGUISystemMsg == nullptr) {
                                        mEditDialogRno = EDIT_DIALOG_END;
                                    } else {
                                        mpGUISystemMsg->kill();
                                        mpGUISystemMsg = nullptr;
                                        mEditDialogRno = EDIT_DIALOG_END;
                                    }
                                }
                            }
                        } else {
                            mExitType = EXIT_TYPE_OK;
                            if (mpCharacterEdit == nullptr) {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<rSoundRequest*>(nullptr), 5u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                                if (mProc == PR_END) {
                                    if (mpGUISystemMsg == nullptr) {
                                        mEditDialogRno = EDIT_DIALOG_END;
                                    } else {
                                        mpGUISystemMsg->kill();
                                        mpGUISystemMsg = nullptr;
                                        mEditDialogRno = EDIT_DIALOG_END;
                                    }
                                } else {
                                    mProcOld = mProc;
                                    mProc = PR_END;
                                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                    mSetFlow = 1;
                                    if (cGUIUtility::isSalon(mEdit)) {
                                        reserveFlow(5u, false);
                                        mSetFlow = 2;
                                        if (mpGUISystemMsg == nullptr) {
                                            mEditDialogRno = EDIT_DIALOG_END;
                                        } else {
                                            mpGUISystemMsg->kill();
                                            mpGUISystemMsg = nullptr;
                                            mEditDialogRno = EDIT_DIALOG_END;
                                        }
                                    } else {
                                        reserveFlow(2u, false);
                                        mSetFlow = 2;
                                        if (mpGUISystemMsg == nullptr) {
                                            mEditDialogRno = EDIT_DIALOG_END;
                                        } else {
                                            mpGUISystemMsg->kill();
                                            mpGUISystemMsg = nullptr;
                                            mEditDialogRno = EDIT_DIALOG_END;
                                        }
                                    }
                                }
                            } else {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpCharacterEdit->mpSndReqEdit, 5u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                                if (mProc == PR_END) {
                                    if (mpGUISystemMsg == nullptr) {
                                        mEditDialogRno = EDIT_DIALOG_END;
                                    } else {
                                        mpGUISystemMsg->kill();
                                        mpGUISystemMsg = nullptr;
                                        mEditDialogRno = EDIT_DIALOG_END;
                                    }
                                } else {
                                    mProcOld = mProc;
                                    mProc = PR_END;
                                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                                    mSetFlow = 1;
                                    if (cGUIUtility::isSalon(mEdit)) {
                                        reserveFlow(5u, false);
                                        mSetFlow = 2;
                                        if (mpGUISystemMsg == nullptr) {
                                            mEditDialogRno = EDIT_DIALOG_END;
                                        } else {
                                            mpGUISystemMsg->kill();
                                            mpGUISystemMsg = nullptr;
                                            mEditDialogRno = EDIT_DIALOG_END;
                                        }
                                    } else {
                                        reserveFlow(2u, false);
                                        mSetFlow = 2;
                                        if (mpGUISystemMsg == nullptr) {
                                            mEditDialogRno = EDIT_DIALOG_END;
                                        } else {
                                            mpGUISystemMsg->kill();
                                            mpGUISystemMsg = nullptr;
                                            mEditDialogRno = EDIT_DIALOG_END;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (mProc != PR_MAIN) {
                    mProcOld = mProc;
                    mProc = PR_MAIN;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                    mSetFlow = 1;
                    if (cGUIUtility::isSalon(mEdit)) {
                        reserveFlow(3u, false);
                        mSetFlow = 41;
                    } else {
                        reserveFlow(0u, false);
                        mSetFlow = 31;
                    }
                }
            }
            break;
        }
        case EDIT_DIALOG_END:
        {
            if (mProc != PR_MAIN) {
                mProcOld = mProc;
                mProc = PR_MAIN;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                mSetFlow = 1;
                if (cGUIUtility::isSalon(mEdit)) {
                    reserveFlow(3u, false);
                    mSetFlow = 41;
                } else {
                    reserveFlow(0u, false);
                    mSetFlow = 31;
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) void uGUICharacterEdit::moveDialogInit() {
    DDON_STUB("uGUICharacterEdit::moveDialogInit")
    /* stub */
}

void uGUICharacterEdit::moveSaveLoad() {
    if (mpCharacterEdit != nullptr) {
        mpCharacterEdit->lockCameraMove();
        if (mSaveLoadRno != EDIT_SAVE_LOAD_ROUTINE_END) {
            if (mSaveLoadRno == EDIT_SAVE_LOAD_ROUTINE_WAIT) {
                if (mpSaveLoadFlow != nullptr) {
                    if (!mpSaveLoadFlow->isBusy()) {
                        mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_END;
                        if (mpSaveLoadFlow != nullptr) {
                            mpSaveLoadFlow->kill();
                            mpSaveLoadFlow = nullptr;
                        }
                    }
                } else {
                    if (mProc != PR_MAIN) {
                        mProcOld = mProc;
                        mProc = PR_MAIN;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                        mSetFlow = 1;
                        if (cGUIUtility::isSalon(mEdit)) {
                            reserveFlow(3u, false);
                            mSetFlow = 41;
                        } else {
                            reserveFlow(0u, false);
                            mSetFlow = 31;
                        }
                    }
                    setWindowActive(true);
                }
            } else {
                if (mSaveLoadRno == EDIT_SAVE_LOAD_ROUTINE_INIT) {
                    if (mpSaveLoadFlow != nullptr) {
                        mpSaveLoadFlow->kill();
                        mpSaveLoadFlow = nullptr;
                    }
                    if ((mpSaveLoadFlow = new (16u) uEditSaveLoadFlow) != nullptr) {
                        const cEditParam* pEditParam = mpCharacterEdit->getEditParam();
                        if (pEditParam != nullptr) {
                            mpSaveLoadFlow->setCharacterEdit(mpCharacterEdit);
                            mpSaveLoadFlow->setGmdDialog(mpGUIMsgs.elems[2]);
                            mpSaveLoadFlow->startSaveLoad(nEditSaveLoadFlow::MODE_SELECT);
                            mpSaveLoadFlow->setCharaInfo(pEditParam->mBodyType, mFirstName.ptr(), mLastName.ptr());
                            sUnit* t1 = sUnit::getInstance();
                            t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSaveLoadFlow), getUnitGroup());
                            setWindowActive(false);
                            mSaveLoadRno = EDIT_SAVE_LOAD_ROUTINE_WAIT;
                        }
                    } else {
                        if (mProc != PR_MAIN) {
                            mProcOld = mProc;
                            mProc = PR_MAIN;
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                            mSetFlow = 1;
                            if (cGUIUtility::isSalon(mEdit)) {
                                reserveFlow(3u, false);
                                mSetFlow = 41;
                            } else {
                                reserveFlow(0u, false);
                                mSetFlow = 31;
                            }
                        }
                    }
                }
            }
        } else {
            setWindowActive(true);
            if (mProc != PR_MAIN) {
                mProcOld = mProc;
                mProc = PR_MAIN;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                mSetFlow = 1;
                if (cGUIUtility::isSalon(mEdit)) {
                    reserveFlow(3u, false);
                    mSetFlow = 41;
                } else {
                    reserveFlow(0u, false);
                    mSetFlow = 31;
                }
            }
        }
    } else {
        if (mProc != PR_MAIN) {
            mProcOld = mProc;
            mProc = PR_MAIN;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
            mSetFlow = 1;
            if (cGUIUtility::isSalon(mEdit)) {
                reserveFlow(3u, false);
                mSetFlow = 41;
            } else {
                reserveFlow(0u, false);
                mSetFlow = 31;
            }
        }
    }
}

void uGUICharacterEdit::moveDialogExit() {
    if (mEditDialogRno == EDIT_DIALOG_WAIT_EDIT) {
        if (mpGUISystemMsg != nullptr) {
            if (mpGUISystemMsg->mResult == RESULT_EXIT) {
                s32 choice = mpGUISystemMsg->getChoicePos(-1);
                if (choice != 1) {
                    if (choice == 0) {
                        mExitType = EXIT_TYPE_CANCEL;
                        if (mProc != PR_END) {
                            mProcOld = mProc;
                            mProc = PR_END;
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                            mSetFlow = 1;
                            if (cGUIUtility::isSalon(mEdit)) {
                                reserveFlow(5u, false);
                            } else {
                                reserveFlow(2u, false);
                            }
                            mSetFlow = 2;
                        }
                    } else {
                        if (mProc != PR_MAIN) {
                            mProcOld = mProc;
                            mProc = PR_MAIN;
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                            mSetFlow = 1;
                            if (cGUIUtility::isSalon(mEdit)) {
                                reserveFlow(3u, false);
                                mSetFlow = 41;
                            } else {
                                reserveFlow(0u, false);
                                mSetFlow = 31;
                            }
                        }
                    }
                } else {
                    if (mProc != PR_MAIN) {
                        mProcOld = mProc;
                        mProc = PR_MAIN;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                        mSetFlow = 1;
                        if (cGUIUtility::isSalon(mEdit)) {
                            reserveFlow(3u, false);
                            mSetFlow = 41;
                        } else {
                            reserveFlow(0u, false);
                            mSetFlow = 31;
                        }
                    }
                }
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                }
                mEditDialogRno = EDIT_DIALOG_END;
            }
        } else {
            if (mProc != PR_MAIN) {
                mProcOld = mProc;
                mProc = PR_MAIN;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                mSetFlow = 1;
                if (cGUIUtility::isSalon(mEdit)) {
                    reserveFlow(3u, false);
                    mSetFlow = 41;
                } else {
                    reserveFlow(0u, false);
                    mSetFlow = 31;
                }
            }
        }
    } else {
        if (mEditDialogRno == EDIT_DIALOG_INIT) {
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
                MT_CTSTR mainMsg = getDialogExitMsg();
                MT_CTSTR decideMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 3u);
                MT_CTSTR cancelMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 4u);
                if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mainMsg, 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) == nullptr) {
                    if (mProc != PR_MAIN) {
                        mProcOld = mProc;
                        mProc = PR_MAIN;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                        mSetFlow = 1;
                        if (cGUIUtility::isSalon(mEdit)) {
                            reserveFlow(3u, false);
                            mSetFlow = 41;
                        } else {
                            reserveFlow(0u, false);
                            mSetFlow = 31;
                        }
                    }
                }
                mEditDialogRno = EDIT_DIALOG_WAIT_EDIT;
            } else {
                MT_CTSTR mainMsg = getDialogExitMsg();
                MT_CTSTR decideMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 3u);
                MT_CTSTR cancelMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[2], 4u);
                if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mainMsg, 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) == nullptr) {
                    if (mProc != PR_MAIN) {
                        mProcOld = mProc;
                        mProc = PR_MAIN;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                        mSetFlow = 1;
                        if (cGUIUtility::isSalon(mEdit)) {
                            reserveFlow(3u, false);
                            mSetFlow = 41;
                        } else {
                            reserveFlow(0u, false);
                            mSetFlow = 31;
                        }
                    }
                }
                mEditDialogRno = EDIT_DIALOG_WAIT_EDIT;
            }
        }
    }
}

void uGUICharacterEdit::moveGpShop() {
    switch (mGpShopRno) {
        case GP_SHOP_ROUTINE_INIT:
        {
            if (mpGUIGoldStonShop != nullptr) {
                mpGUIGoldStonShop->mEndType = 0;
                mpGUIGoldStonShop->end();
                mpGUIGoldStonShop = nullptr;
                uGUIGPShop* t0 = new (16u) uGUIGPShop;
                if ((mpGUIGoldStonShop = t0) != nullptr) {
                    if (mpCharacterEdit != nullptr) {
                        if (mpCharacterEdit->getEditParam() != nullptr) {
                            cEditParam* pEditParam = mpCharacterEdit->getEditParam();
                            if (pEditParam->mBodyType != 0) {
                                mpGUIGoldStonShop->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                                mpGUIGoldStonShop->mPointerPrioRange = 1;
                                mpGUIGoldStonShop->setStartType(uGUIGPShop::SHOPMENU_VOICE_WOMAN);
                                sUnit* t1 = sUnit::getInstance();
                                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIGoldStonShop), getUnitGroup());
                            } else {
                                mpGUIGoldStonShop->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                                mpGUIGoldStonShop->mPointerPrioRange = 1;
                                mpGUIGoldStonShop->setStartType(uGUIGPShop::SHOPMENU_VOICE_MAN);
                                sUnit* t1 = sUnit::getInstance();
                                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIGoldStonShop), getUnitGroup());
                            }
                        } else {
                            mpGUIGoldStonShop->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            mpGUIGoldStonShop->mPointerPrioRange = 1;
                            mpGUIGoldStonShop->setStartType(uGUIGPShop::SHOPMENU_VOICE_MAN);
                            sUnit* t1 = sUnit::getInstance();
                            t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIGoldStonShop), getUnitGroup());
                        }
                    } else {
                        t0->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                        t0->mPointerPrioRange = 1;
                        t0->setStartType(uGUIGPShop::SHOPMENU_VOICE_MAN);
                        sUnit* t1 = sUnit::getInstance();
                        t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIGoldStonShop), getUnitGroup());
                    }
                    mpGUIGoldStonShop->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    mGpShopRno = GP_SHOP_ROUTINE_WAIT;
                } else {
                    mGpShopRno = GP_SHOP_ROUTINE_END;
                    if (mProc != PR_MAIN) {
                        mProcOld = mProc;
                        mProc = PR_MAIN;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                        mSetFlow = 1;
                        if (cGUIUtility::isSalon(mEdit)) {
                            reserveFlow(3u, false);
                            mSetFlow = 41;
                        } else {
                            reserveFlow(0u, false);
                            mSetFlow = 31;
                        }
                    }
                }
            } else {
                mpGUIGoldStonShop = nullptr;
                uGUIGPShop* t0 = new (16u) uGUIGPShop;
                if ((mpGUIGoldStonShop = t0) != nullptr) {
                    if (mpCharacterEdit != nullptr) {
                        if (mpCharacterEdit->getEditParam() != nullptr) {
                            cEditParam* pEditParam = mpCharacterEdit->getEditParam();
                            if (pEditParam->mBodyType != 0) {
                                mpGUIGoldStonShop->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                                mpGUIGoldStonShop->mPointerPrioRange = 1;
                                mpGUIGoldStonShop->setStartType(uGUIGPShop::SHOPMENU_VOICE_WOMAN);
                                sUnit* t1 = sUnit::getInstance();
                                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIGoldStonShop), getUnitGroup());
                            } else {
                                mpGUIGoldStonShop->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                                mpGUIGoldStonShop->mPointerPrioRange = 1;
                                mpGUIGoldStonShop->setStartType(uGUIGPShop::SHOPMENU_VOICE_MAN);
                                sUnit* t1 = sUnit::getInstance();
                                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIGoldStonShop), getUnitGroup());
                            }
                        } else {
                            mpGUIGoldStonShop->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                            mpGUIGoldStonShop->mPointerPrioRange = 1;
                            mpGUIGoldStonShop->setStartType(uGUIGPShop::SHOPMENU_VOICE_MAN);
                            sUnit* t1 = sUnit::getInstance();
                            t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIGoldStonShop), getUnitGroup());
                        }
                    } else {
                        t0->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                        t0->mPointerPrioRange = 1;
                        t0->setStartType(uGUIGPShop::SHOPMENU_VOICE_MAN);
                        sUnit* t1 = sUnit::getInstance();
                        t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUIGoldStonShop), getUnitGroup());
                    }
                    mpGUIGoldStonShop->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    mGpShopRno = GP_SHOP_ROUTINE_WAIT;
                } else {
                    mGpShopRno = GP_SHOP_ROUTINE_END;
                    if (mProc != PR_MAIN) {
                        mProcOld = mProc;
                        mProc = PR_MAIN;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                        mSetFlow = 1;
                        if (cGUIUtility::isSalon(mEdit)) {
                            reserveFlow(3u, false);
                            mSetFlow = 41;
                        } else {
                            reserveFlow(0u, false);
                            mSetFlow = 31;
                        }
                    }
                }
            }
            break;
        }
        case GP_SHOP_ROUTINE_WAIT:
        {
            if (mpGUIGoldStonShop != nullptr) {
                if (mpGUIGoldStonShop->mResult == RESULT_EXIT) {
                    mpGUIGoldStonShop->mEndType = 0;
                    mpGUIGoldStonShop->end();
                    mpGUIGoldStonShop = nullptr;
                    mGpShopRno = GP_SHOP_CHAGE_INFO_INIT;
                }
            } else {
                mGpShopRno = GP_SHOP_ROUTINE_END;
                if (mProc != PR_MAIN) {
                    mProcOld = mProc;
                    mProc = PR_MAIN;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                    mSetFlow = 1;
                    if (cGUIUtility::isSalon(mEdit)) {
                        reserveFlow(3u, false);
                        mSetFlow = 41;
                    } else {
                        reserveFlow(0u, false);
                        mSetFlow = 31;
                    }
                }
            }
            break;
        }
        case GP_SHOP_CHAGE_INFO_INIT:
        {
            mEditChargeInfoUpdator.init();
            mGpShopRno = GP_SHOP_CHAGE_INFO_MOVE;
            break;
        }
        case GP_SHOP_CHAGE_INFO_MOVE:
        {
            mEditChargeInfoUpdator.move();
            if (mEditChargeInfoUpdator.isEnd()) {
                mGpShopRno = GP_SHOP_CHAGE_INFO_FINAL;
            }
            break;
        }
        case GP_SHOP_CHAGE_INFO_FINAL:
        {
            cEditChargeInfoUpdator::RESULT_TYPE result = mEditChargeInfoUpdator.getResultType();
            if (result != cEditChargeInfoUpdator::RESULT_ERROR) {
                if (result == cEditChargeInfoUpdator::RESULT_OK) {
                    mGpShopRno = GP_SHOP_ROUTINE_END;
                    if (mProc != PR_MAIN) {
                        mProcOld = mProc;
                        mProc = PR_MAIN;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                        mSetFlow = 1;
                        if (cGUIUtility::isSalon(mEdit)) {
                            reserveFlow(3u, false);
                            mSetFlow = 41;
                            mEditChargeInfoUpdator.final();
                        } else {
                            reserveFlow(0u, false);
                            mSetFlow = 31;
                            mEditChargeInfoUpdator.final();
                        }
                    } else {
                        mEditChargeInfoUpdator.final();
                    }
                } else {
                    mGpShopRno = GP_SHOP_ROUTINE_ERROR;
                    mEditChargeInfoUpdator.final();
                }
            } else {
                mGpShopRno = GP_SHOP_ROUTINE_ERROR;
                mEditChargeInfoUpdator.final();
            }
            break;
        }
        case GP_SHOP_ROUTINE_ERROR:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                mGpShopRno = GP_SHOP_ROUTINE_END;
                if (mProc != PR_MAIN) {
                    mProcOld = mProc;
                    mProc = PR_MAIN;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateInit2);
                    mSetFlow = 1;
                    if (cGUIUtility::isSalon(mEdit)) {
                        reserveFlow(3u, false);
                        mSetFlow = 41;
                    } else {
                        reserveFlow(0u, false);
                        mSetFlow = 31;
                    }
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUICharacterEdit::updateChargeIcon() {
    const bool isSalon = cGUIUtility::isSalon(mEdit);
    if (isSalon) {
        for (s32 i = 0; i < static_cast<s32>(mMainListArray.size()); i++) {
            EDIT_UPDATE_TYPE updateType = EDIT_UPDATE_NONE;
            if (i < static_cast<s32>(mIndexArray.size())) {
                updateType = checkUpdateCategory(mIndexArray[i]->mCategory);
            }
            switch (updateType) {
            case EDIT_UPDATE_NONE:
                cGUIUtility::setVisible(mMainListArray[i]->mpUpdate, false);
                break;
            case EDIT_UPDATE_FREE:
                cGUIUtility::setVisible(mMainListArray[i]->mpUpdate, true);
                cGUIUtility::setCurrentFrame(mMainListArray[i]->mpUpdate, 1.0f, true);
                break;
            case EDIT_UPDATE_CHARGE:
                cGUIUtility::setVisible(mMainListArray[i]->mpUpdate, true);
                cGUIUtility::setCurrentFrame(mMainListArray[i]->mpUpdate, 0.0f, true);
                break;
            }
        }
    }
}

__attribute__((weak)) void uGUICharacterEdit::updateStageEquipList() {
    DDON_STUB("uGUICharacterEdit::updateStageEquipList")
    /* stub */
}

void uGUICharacterEdit::deleteParts(uGUICharaEditPartsWrap::cPartsBase* pBase, bool first) {
    if (pBase == nullptr) {
        return;
    }
    if (static_cast<int>(pBase->mChildArray.mLength) <= 0) {
        pBase->deleteInstance(this);
        if (first) {
            if (mpPartsArray != nullptr) {
                delete mpPartsArray;
                mpPartsArray = nullptr;
            }
        }
        return;
    }
    s32 i = 0;
    do {
        deleteParts(static_cast<uGUICharaEditPartsWrap::cPartsBase*>(pBase->mChildArray.getBuffer()[i]), false);
        i += 1;
    } while (i < static_cast<int>(pBase->mChildArray.mLength));
    pBase->deleteInstance(this);
    if (first) {
        if (mpPartsArray != nullptr) {
            delete mpPartsArray;
            mpPartsArray = nullptr;
        }
    }
}

void uGUICharacterEdit::addUnderHelp(nKeyCustom::KB_CUSTOM type, MT_CTSTR msg, uGUICharacterEdit::HELPER_UI_TYPE helperType) {
    u32 length = mGUIUnderHelpMsgArray.length();
    for (u32 i = 0; i < length; i++) {
        cGUIUnderHelpMsg* pMsg = mGUIUnderHelpMsgArray[i];
        if (pMsg->mInst.isVisible()) {
            continue;
        }
        pMsg->mType = helperType;
        pMsg->mInst.setVisible(true);
        pMsg->setActive(true);
        nGUIExt::StringKeyCustomIconTag guide_icon_tag;
        ::nCharacterEdit::getGuideIconTag(guide_icon_tag, type);
        setObjectMessage(pMsg->mpMsgKey, guide_icon_tag.ptr(), 0, false);
        setObjectMessage(pMsg->mpMsg, msg, 0, false);
        cGUIUtility::setPosX(pMsg->mpMsg, cGUIUtility::getMsgWidth(pMsg->mpMsgKey) + mVarMargin);
        if (i > 0) {
            cGUIUnderHelpMsg* pMsgPrev = mGUIUnderHelpMsgArray[i - 1];
            s32 width = cGUIUtility::getMsgWidth(pMsgPrev->mpMsgKey) + cGUIUtility::getMsgWidth(pMsgPrev->mpMsg);
            width += mVarGap;
            pMsg->mInst.setRefPositionX(width + pMsgPrev->mInst.getRefPositionX());
        }
        break;
    }
    mIsHelperDefaultActive[helperType] = true;
}

void uGUICharacterEdit::updateMainListFocus(bool isUpdate) {
    s32 vPos = getVPos(PR_MAIN);
    s32 vPosOld = getOldPos(PR_MAIN);
    s32 select = 0;
    
    u32 length = mMainListArray.length();
    for (u32 i = 0; i < length; i++) {
        const cIndex* pIndex = mIndexArray[i];
        cList* pList = mMainListArray[i];
        if (pIndex != nullptr && pList != nullptr) {
            bool isSelect = (pIndex->mCategory == getNowCategory());
            if (isSelect) {
                MtVector2 pos = getObjectScreenPos(pList->mpObjCategoryPolygon, getPos());
                pos.x += 14.0f;
                pos.y += -3.0f;
                setPointerPosReq(pos);
                select = i;
            }
            setSequenceId(pList->mpInstFixMsgCategory, isSelect ? 4 : 6, false);
            pList->setPatern(i);
        }
    }
    
    bool isNowMax = (vPos == nCharacterEdit::CATE_MAX);
    bool isOldMax = (vPosOld == nCharacterEdit::CATE_MAX);
    
    mRefButton.setFocus(isNowMax);
    mRefCursor.setVisible(!isNowMax);
    
    if (isOffline()) {
        mRefButton.setEnable(false);
    }
    
    if (isNowMax) {
        if (isUpdate) {
            mRefButton.update();
        }
    } else if (isOldMax) {
        mRefCursor.setCtrlPos(select, true);
    } else {
        if (vPos != vPosOld) {
            mRefCursor.setCtrlPos(select, false);
        }
        if (isUpdate) {
            mRefCursor.update();
        }
    }
}

bool uGUICharacterEdit::isOffline() {
    nGUIExt::CHARA_EDIT t0 = mEdit;
    if (cGUIUtility::isSalon(t0)) {
        sNetwork* t2 = sNetwork::getInstance();
        cNetGameServer* t5 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        bool t6 = t5->isLogin();
        return !t6;
    } else {
        sNetwork* t3 = sNetwork::getInstance();
        nGUIExt::CHARA_EDIT t4 = mEdit;
        if (t4 == nGUIExt::CHARA_EDIT_PAWN) {
            cNetGameServer* t5 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
            bool t6 = t5->isLogin();
            return !t6;
        } else {
            cNetLoginServer* t8 = static_cast<sNetworkExt*>(t3)->getLoginServer();
            bool t9 = t8->isLogin();
            return !t9;
        }
    }
}

MT_CTSTR uGUICharacterEdit::getDialogExitMsg() {
    sGUI* t0 = sGUI::getInstance();
    rGUIMessage* t1 = mpGUIMsgs.elems[2];
    MT_CTSTR mainMsg = static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(t1, 11u);
    nGUIExt::CHARA_EDIT t3 = mEdit;
    if (cGUIUtility::isSalon(t3)) {
        sNetwork* t5 = sNetwork::getInstance();
        cNetGameServer* t8 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        if (t8->isLogin()) {
            nGUIExt::CHARA_EDIT t12 = mEdit;
            if (cGUIUtility::isSalon(t12)) {
                sGUI* t14 = sGUI::getInstance();
                rGUIMessage* t15 = mpGUIMsgs.elems[2];
                return static_cast<sGUIExt*>(t14)->getMsgFromIdxInfo(t15, 13u);
            } else {
                return mainMsg;
            }
        } else {
            sNetwork* t16 = sNetwork::getInstance();
            bool t17 = static_cast<sNetworkExt*>(t16)->isToLauncher();
            sGUI* t18 = sGUI::getInstance();
            rGUIMessage* t19 = mpGUIMsgs.elems[2];
            if (t17) {
                return static_cast<sGUIExt*>(t18)->getMsgFromIdxInfo(t19, 55u);
            } else {
                return static_cast<sGUIExt*>(t18)->getMsgFromIdxInfo(t19, 54u);
            }
        }
    } else {
        sNetwork* t6 = sNetwork::getInstance();
        nGUIExt::CHARA_EDIT t7 = mEdit;
        if (t7 == nGUIExt::CHARA_EDIT_PAWN) {
            cNetGameServer* t8 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
            if (t8->isLogin()) {
                nGUIExt::CHARA_EDIT t12 = mEdit;
                if (cGUIUtility::isSalon(t12)) {
                    sGUI* t14 = sGUI::getInstance();
                    rGUIMessage* t15 = mpGUIMsgs.elems[2];
                    return static_cast<sGUIExt*>(t14)->getMsgFromIdxInfo(t15, 13u);
                } else {
                    return mainMsg;
                }
            } else {
                sNetwork* t16 = sNetwork::getInstance();
                bool t17 = static_cast<sNetworkExt*>(t16)->isToLauncher();
                sGUI* t18 = sGUI::getInstance();
                rGUIMessage* t19 = mpGUIMsgs.elems[2];
                if (t17) {
                    return static_cast<sGUIExt*>(t18)->getMsgFromIdxInfo(t19, 55u);
                } else {
                    return static_cast<sGUIExt*>(t18)->getMsgFromIdxInfo(t19, 54u);
                }
            }
        } else {
            cNetLoginServer* t10 = static_cast<sNetworkExt*>(t6)->getLoginServer();
            if (t10->isLogin()) {
                nGUIExt::CHARA_EDIT t12 = mEdit;
                if (cGUIUtility::isSalon(t12)) {
                    sGUI* t14 = sGUI::getInstance();
                    rGUIMessage* t15 = mpGUIMsgs.elems[2];
                    return static_cast<sGUIExt*>(t14)->getMsgFromIdxInfo(t15, 13u);
                } else {
                    return mainMsg;
                }
            } else {
                sNetwork* t16 = sNetwork::getInstance();
                bool t17 = static_cast<sNetworkExt*>(t16)->isToLauncher();
                sGUI* t18 = sGUI::getInstance();
                rGUIMessage* t19 = mpGUIMsgs.elems[2];
                if (t17) {
                    return static_cast<sGUIExt*>(t18)->getMsgFromIdxInfo(t19, 55u);
                } else {
                    return static_cast<sGUIExt*>(t18)->getMsgFromIdxInfo(t19, 54u);
                }
            }
        }
    }
}

uGUICharaEditPartsWrap::cPartsRadioButton* uGUICharacterEdit::createPartsRadioButtonCore(uGUICharaEditPartsWrap::cPartsBase* pParentParts, s32 editType, u32 bottunNum, s32 addOffset) {
    if (mBuildMode == BUILD_MODE_REGIST) {
        registerCategoryParamList(mRegisterCategory, editType);
        return nullptr;
    }
    
    uGUICharaEditPartsWrap::cPartsRadioButton* p = nullptr;
    createParts(pParentParts, editType, p);
    if (p == nullptr) {
        return nullptr;
    }
    
    p->setAddRetIdx(static_cast<f32>(addOffset));
    MtVector2 move(0.0f, static_cast<f32>(getVariableInitParamS32FromId(12)));
    p->mRefRadioButton.setup(this, p->mInst.getInstance(500), bottunNum, 0, move);
    if (p->mRefRadioButton.getCtrl() != nullptr) {
        uGUIBase::cVerticalList* pCtrl = p->mRefRadioButton.getCtrl();
        pCtrl->setUsePresetSE(false);
        pCtrl->setMessageEvent(&uGUICharacterEdit::evCtrlPartsMoveV, nGUIExt::TRG_UP, nullptr);
        pCtrl->setMessageEvent(&uGUICharacterEdit::evCtrlPartsMoveV, nGUIExt::TRG_DOWN, nullptr);
        pCtrl->setMessageEvent(&uGUICharacterEdit::evCtrlPartsDecide, nGUIExt::TRG_DECIDE, p);
        pCtrl->setMessageEvent(&uGUICharacterEdit::evCtrlPartsCancel, nGUIExt::TRG_CANCEL, p);
        pCtrl->setMessageEvent(&uGUICharacterEdit::evCtrlPartsMouseClick, nGUIExt::MOUSE_LCLICK, p);
        p->mRefRadioButton.addMouseTouchList(p->mRefRadioButton.getCtrl(), 0, -1, true);
    }
    
    if (mpCharacterEdit != nullptr && mpCharacterEdit->getEditParameter(static_cast<nCharacterEdit::EDIT_TYPE>(editType), mpCharacterEdit->getEditParam()) != DISABLE_IDX) {
        p->mRefRadioButton.setSelect(mpCharacterEdit->getEditParameter(static_cast<nCharacterEdit::EDIT_TYPE>(editType), mpCharacterEdit->getEditParam()) - addOffset, true);
    }
    
    return p;
}

u32 uGUICharacterEdit::evCtrlPartsMoveV(cControl::Message* msg) {
    if (msg != nullptr) {
        uGUICharaEditPartsWrap::cPartsBase* pParts = static_cast<uGUICharaEditPartsWrap::cPartsBase*>(msg->pData);
        if (pParts != nullptr) {
            return pParts->evCtrlPartsMoveV(msg);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUICharacterEdit::evCtrlPartsDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        uGUICharaEditPartsWrap::cPartsBase* pParts = static_cast<uGUICharaEditPartsWrap::cPartsBase*>(msg->pData);
        if (pParts != nullptr) {
            return pParts->evCtrlPartsDecide(msg);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUICharacterEdit::evCtrlPartsCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        uGUICharaEditPartsWrap::cPartsBase* pParts = static_cast<uGUICharaEditPartsWrap::cPartsBase*>(msg->pData);
        if (pParts != nullptr) {
            return pParts->evCtrlPartsCancel(msg);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUICharacterEdit::evCtrlPartsMouseClick(cControl::Message* msg) {
    if (mProc == PR_SUB && msg != nullptr && msg->pData != nullptr) {
        if (isOpenParts()) {
            setInputEvent(105u);
        } else {
            setVPos(msg->mouse_hit_id, PR_SUB);
            uGUICharaEditPartsWrap::cPartsBase* pParts = static_cast<uGUICharaEditPartsWrap::cPartsBase*>(msg->pData);
            return pParts->evCtrlPartsMouseClick(msg);
        }
    }
    return 0;
}

__attribute__((weak)) uGUICharaEditPartsWrap::cPartsSlider* uGUICharacterEdit::createPartsSliderLeftString(uGUICharaEditPartsWrap::cPartsBase* pParentParts, s32 editType, MT_CTSTR leftName, s32 div) {
    DDON_STUB("uGUICharacterEdit::createPartsSliderLeftString")
    return nullptr;
}

s32 uGUICharacterEdit::getSliderPosFromVal(nCharacterEdit::EDIT_TYPE type, u32 div) {
    uCharacterEdit* t0 = mpCharacterEdit;
    if (t0 != nullptr) {
        if (div != 0) {
            cEditValue* pValue = t0->getEditValueParameter(type, t0->getEditParam());
            if (pValue != nullptr) {
                return static_cast<s32>(rCharacterEdit::toSlider(pValue->getValue(), pValue->mMin, pValue->mMax, div));
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

void uGUICharacterEdit::initBottunCtrl_PrSub(cControl* & pCtrlSub) {
    deleteControl(pCtrlSub);
    pCtrlSub = createControl<cControl>(getCategoryNum(), nullptr, 1);
    if (pCtrlSub == nullptr) {
        return;
    }
    pCtrlSub->setFocus(true);
}

u32 uGUICharacterEdit::evCtrlPartsMouseDragSlider(cControl::Message* msg) {
    if (mProc == PR_SUB && msg != nullptr && msg->pData != nullptr) {
        setVPos(msg->mouse_hit_id, PR_SUB);
        uGUICharaEditPartsWrap::cPartsBase* const pParts = static_cast<uGUICharaEditPartsWrap::cPartsBase*>(msg->pData);
        return pParts->evCtrlPartsMouseClick(msg);
    }
    return 0;
}

__attribute__((weak)) uGUICharaEditPartsWrap::cPartsRadioSlider* uGUICharacterEdit::createPartsRadioSlider(uGUICharaEditPartsWrap::cPartsBase* pParentParts, s32 editType, nCharacterEdit::CATE editCategory, s32 idx, nCharacterEdit::CHARGE_TYPE chargeType, bool isSliderLock) {
    DDON_STUB("uGUICharacterEdit::createPartsRadioSlider")
    return nullptr;
}

u32 uGUICharacterEdit::evCtrlPartsMouseClickRadioSlider(cControl::Message* msg) {
    if (mProc == PR_SUB) {
        if (msg != nullptr) {
            uGUICharaEditPartsWrap::cPartsBase* pParts = static_cast<uGUICharaEditPartsWrap::cPartsBase*>(msg->pData);
            if (pParts != nullptr) {
                if (mVCtrlPtrArray.elems[1] != nullptr) {
                    if (msg->mouse_hit_id < mVCtrlPtrArray.elems[1]->::cControl::mItemNum) {
                        mVCtrlPtrArray.elems[1]->setCurrentPos(msg->mouse_hit_id, false);
                    }
                }
                if (msg->click_vol == 1) {
                    pParts->evCtrlPartsMoveV(msg);
                } else {
                    if (msg->click_vol == 0) {
                        pParts->evCtrlPartsDecide(msg);
                    }
                }
            }
            return 0;
        }
    }
    return 0;
}

uGUICharaEditPartsWrap::cPartsPulldown* uGUICharacterEdit::createPartsPulldown(uGUICharaEditPartsWrap::cPartsBase* pParentParts, MT_CTSTR msg, bool isClose) {
    if (mBuildMode == BUILD_MODE_REGIST) {
        return nullptr;
    }
    
    uGUICharaEditPartsWrap::cPartsPulldown* p = nullptr;
    createParts(pParentParts, 0, p);
    
    if (p != nullptr) {
        p->mRefPulldown.setup(
            this,
            p->mInst.getInstance(541),
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            static_cast<f32>(getVariableInitParamS32FromId(20)),
            7);
    
        p->mRefPulldown.setTitle(msg);
    
        p->setClose(isClose);
    
        p->mpCtrlButton = createControl<cControl>(1, nullptr, 1);
        if (p->mpCtrlButton != nullptr) {
            p->mpCtrlButton->setFocus(true);
            p->mpCtrlButton->setTrgLoop(true);
            p->mpCtrlButton->setMessageEvent(&uGUICharacterEdit::evCtrlPartsDecide, nGUIExt::TRG_DECIDE, p);
            p->mpCtrlButton->setMessageEvent(&uGUICharacterEdit::evCtrlPartsCancel, nGUIExt::TRG_CANCEL, p);
    
            initBottunCtrl_PrSub(p->mpBottunCtrl_PrSub);
            cControl* pCtrl = p->mpBottunCtrl_PrSub;
            if (pCtrl != nullptr) {
                pCtrl->setMessageEvent(&uGUICharacterEdit::evCtrlPartsMouseClick, nGUIExt::MOUSE_LCLICK, p);
                p->mRefPulldown.addMouseTouchList(pCtrl, getBuildPartsNum(), -1, true);
            }
        }
    }
    
    addBuildPartsNum();
    return p;
}

__attribute__((weak)) void uGUICharacterEdit::createPartsColorCore(uGUICharaEditPartsWrap::cPartsColor* pPartsColor, uGUICharaEditPartsWrap::cPartsBase* pParentParts, s32 editType, rCharacterEditColorDef* pTable) {
    DDON_STUB("uGUICharacterEdit::createPartsColorCore")
    /* stub */
}

u32 uGUICharacterEdit::evCtrlPartsMoveH(cControl::Message* msg) {
    if (msg != nullptr) {
        uGUICharaEditPartsWrap::cPartsBase* pParts = static_cast<uGUICharaEditPartsWrap::cPartsBase*>(msg->pData);
        if (pParts != nullptr) {
            return pParts->evCtrlPartsMoveH(msg);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUICharacterEdit::evCtrlPartsMouseOver(cControl::Message* msg) {
    if (mProc == PR_SUB) {
        if (msg != nullptr) {
            uGUICharaEditPartsWrap::cPartsBase* pParts = static_cast<uGUICharaEditPartsWrap::cPartsBase*>(msg->pData);
            if (pParts != nullptr) {
                return pParts->evCtrlPartsMouseOver(msg);
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUICharacterEdit::evCtrlPartsMouseClickInPullDown(cControl::Message* msg) {
    if (mProc == PR_SUB) {
        if (msg != nullptr) {
            uGUICharaEditPartsWrap::cPartsBase* pParts = static_cast<uGUICharaEditPartsWrap::cPartsBase*>(msg->pData);
            if (pParts != nullptr) {
                return pParts->evCtrlPartsMouseClick(msg);
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) uGUICharaEditPartsWrap::cPartsImage* uGUICharacterEdit::createPartsImage(uGUICharaEditPartsWrap::cPartsBase* pParentParts, s32 editType, s32 num, nCharacterEdit::PALETTE pal) {
    DDON_STUB("uGUICharacterEdit::createPartsImage")
    return nullptr;
}

__attribute__((weak)) uGUICharaEditPartsWrap::cPartsMask* uGUICharacterEdit::createPartsMask(uGUICharaEditPartsWrap::cPartsBase* pParentParts) {
    DDON_STUB("uGUICharacterEdit::createPartsMask")
    return nullptr;
}

__attribute__((weak)) uGUICharaEditPartsWrap::cPartsMyName* uGUICharacterEdit::createPartsMyName(uGUICharaEditPartsWrap::cPartsBase* pParentParts) {
    DDON_STUB("uGUICharacterEdit::createPartsMyName")
    return nullptr;
}

u32 uGUICharacterEdit::evCtrlPartsMouseClickName(cControl::Message* msg) {
    if (mProc == PR_SUB) {
        if (msg != nullptr) {
            uGUICharaEditPartsWrap::cPartsBase* pParts = static_cast<uGUICharaEditPartsWrap::cPartsBase*>(msg->pData);
            if (pParts != nullptr) {
                return pParts->evCtrlPartsMouseClick(msg);
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlDecideMainCore(s32 vPos, cControl::Message* msg) {
    if (mProc != PR_MAIN) {
        return 0;
    }
    if (mpCharacterEdit == nullptr) {
        return 0;
    }
    switch (vPos) {
    case nCharacterEdit::CATE_FACE: {
        u32 count = mpCharacterEdit->getCountInitWarn(nCharacterEdit::INIT_WARN_RANDOM);
        if (mEdit == nGUIExt::CHARA_EDIT_PLAYER && count == 0) {
            setInputEvent(INPUTEVENT_DECEIDE_DISP_INIT_WARNING);
            setInitWarnType(nCharacterEdit::INIT_WARN_RANDOM);
            mpCharacterEdit->addCountInitWarn(nCharacterEdit::INIT_WARN_RANDOM);
        } else {
            setInputEvent(INPUTEVENT_DECEIDE_MAIN_RANDOM_FACE);
        }
        break;
    }
    case nCharacterEdit::CATE_SEX:
    case nCharacterEdit::CATE_PRISET: {
        nCharacterEdit::EDIT_WARN_TYPE warnType = convertWarnFromMainCate(static_cast<nCharacterEdit::CATE>(vPos));
        u32 count = mpCharacterEdit->getCountInitWarn(warnType);
        if (mEdit == nGUIExt::CHARA_EDIT_PLAYER && count == 0) {
            setInputEvent(INPUTEVENT_DECEIDE_DISP_INIT_WARNING);
            setInitWarnType(warnType);
            mpCharacterEdit->addCountInitWarn(warnType);
        } else {
            setInputEvent(INPUTEVENT_OPEN_SUB_GUI);
        }
        break;
    }
    case nCharacterEdit::CATE_MAX:
        setInputEvent(INPUTEVENT_DECEIDE_MAIN_DECEIDE);
        break;
    default:
        setInputEvent(INPUTEVENT_OPEN_SUB_GUI);
        break;
    }
    return 0;
}

void uGUICharacterEdit::releaseOpenParts() {
    mpOpenParts = nullptr;
}

void uGUICharacterEdit::callbackApplyUndoRedo(cUndoData& undoData, bool isUndo) {
    mVoicePitches.copy(undoData.mVoicePitches);
    if (undoData.mpEditParam != nullptr) {
        mPersonalitySaveIdx = undoData.mpEditParam->mPersonality;
    }
    if (mpPartsArray != nullptr) {
        MtTypedArray<uGUICharaEditPartsWrap::cPartsBase>& partsArray = mpPartsArray->mChildArray;
        u32 length = partsArray.length();
        for (u32 i = 0; i < length; i++) {
            uGUICharaEditPartsWrap::cPartsBase* pParts = partsArray[i];
            if (pParts != nullptr) {
                pParts->callbackApplyUndoRedo(undoData);
            }
        }
    }
    if (isUndo) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(getSoundRes(), 10, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
    } else {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(getSoundRes(), 11, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
    }
}

void uGUICharacterEdit::callbackResetUndoRedo() {
    resetVoiceIdx();
}

void uGUICharacterEdit::registUndoRedo(cUndoData& undoData) {
    undoData.mVoicePitches.copy(mVoicePitches);
    if (undoData.mpEditParam != nullptr) {
        undoData.mpEditParam->mVoice = mVoiceSaveIdx;
        undoData.mpEditParam->mVoicePitch = static_cast<s32>(mVoiceSavePitch);
    }
}

MtObject* uGUICharacterEdit::cVerticalListEx::MyDTI::newInstance() const {
    return nullptr;
}

void uGUICharacterEdit::cVerticalListEx::reqPresetSE(cControl::Message* pMsg) {
    if (!isCanUsePresetSE(pMsg)) {
        return;
    }
    if (mpUnit == nullptr) {
        return;
    }
    if (static_cast<unsigned int>(pMsg->reason) <= 3) {
        if (mpUnit->mpCharacterEdit != nullptr) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpUnit->mpCharacterEdit->mpSndReqEdit, 1u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
        } else {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<rSoundRequest*>(nullptr), 1u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
        }
    } else {
        this->cControl::reqPresetSE(pMsg);
    }
}

const MtDTI& uGUICharacterEdit::cVerticalListEx::getDTI() const {
    return uGUICharacterEdit::cVerticalListEx::DTI;
}

void uGUICharacterEdit::cVerticalListEx::reqPresetSE(nGUIExt::MSG_REASON reason) {
    this->cControl::reqPresetSE(reason);
}

const MtDTI& uGUICharacterEdit::getDTI() const {
    return uGUICharacterEdit::DTI;
}

const MtDTI& uGUICharacterEdit::cList::getDTI() const {
    return uGUICharacterEdit::cList::DTI;
}

const MtDTI& uGUICharacterEdit::cIndex::getDTI() const {
    return uGUICharacterEdit::cIndex::DTI;
}

const MtDTI& uGUICharacterEdit::cGUIUnderHelpMsg::getDTI() const {
    return uGUICharacterEdit::cGUIUnderHelpMsg::DTI;
}

const MtDTI& uGUICharacterEdit::cListEquip::getDTI() const {
    return uGUICharacterEdit::cListEquip::DTI;
}

const MtDTI& uGUICharacterEdit::cListStage::getDTI() const {
    return uGUICharacterEdit::cListStage::DTI;
}

inline uGUICharacterEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::MyDTI uGUICharacterEdit::DTI("uGUICharacterEdit", &::uGUIsMenuBase::DTI, 11344ul, 0u, 0u);

inline uGUICharacterEdit::cList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cList::MyDTI uGUICharacterEdit::cList::DTI("uGUICharacterEdit::cList", &::MtObject::DTI, 88ul, 0u, 0u);

inline uGUICharacterEdit::cListStage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cListStage::MyDTI uGUICharacterEdit::cListStage::DTI("uGUICharacterEdit::cListStage", &::MtObject::DTI, 128ul, 0u, 0u);

inline uGUICharacterEdit::cListEquip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cListEquip::MyDTI uGUICharacterEdit::cListEquip::DTI("uGUICharacterEdit::cListEquip", &::MtObject::DTI, 136ul, 0u, 0u);

inline uGUICharacterEdit::cGUIUnderHelpMsg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cGUIUnderHelpMsg::MyDTI uGUICharacterEdit::cGUIUnderHelpMsg::DTI("uGUICharacterEdit::cGUIUnderHelpMsg", &::MtObject::DTI, 72ul, 0u, 0u);

inline uGUICharacterEdit::cIndex::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cIndex::MyDTI uGUICharacterEdit::cIndex::DTI("uGUICharacterEdit::cIndex", &::MtObject::DTI, 16ul, 0u, 0u);

inline uGUICharacterEdit::cVerticalListEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cVerticalListEx::MyDTI uGUICharacterEdit::cVerticalListEx::DTI("uGUICharacterEdit::cVerticalListEx", &::uGUIBase::cVerticalList::DTI, 3168ul, 0u, 1u);

template MtTypedArray<uGUICharaEditPartsWrap::cPartsBase>::~MtTypedArray();

template MtTypedArray<uGUICharacterEdit::cList>::~MtTypedArray();

template MtTypedArray<uGUICharacterEdit::cGUIUnderHelpMsg>::~MtTypedArray();

template MtTypedArray<uGUICharacterEdit::cIndex>::~MtTypedArray();

template MtTypedArray<uGUICharacterEdit::cListEquip>::~MtTypedArray();

template MtTypedArray<uGUICharacterEdit::cListStage>::~MtTypedArray();

template uGUICharacterEdit::cVerticalListEx* uGUIBase::createControl<uGUICharacterEdit::cVerticalListEx>(int, const unsigned int*, int);

template uGUICharaEditPartsWrap::cPartsRadioButton* uGUICharacterEdit::createParts<uGUICharaEditPartsWrap::cPartsRadioButton>(uGUICharaEditPartsWrap::cPartsBase*, int, uGUICharaEditPartsWrap::cPartsRadioButton* &);

template uGUICharaEditPartsWrap::cPartsSlider* uGUICharacterEdit::createParts<uGUICharaEditPartsWrap::cPartsSlider>(uGUICharaEditPartsWrap::cPartsBase*, int, uGUICharaEditPartsWrap::cPartsSlider* &);

template uGUICharaEditPartsWrap::cPartsRadioSlider* uGUICharacterEdit::createParts<uGUICharaEditPartsWrap::cPartsRadioSlider>(uGUICharaEditPartsWrap::cPartsBase*, int, uGUICharaEditPartsWrap::cPartsRadioSlider* &);

template uGUICharaEditPartsWrap::cPartsPulldown* uGUICharacterEdit::createParts<uGUICharaEditPartsWrap::cPartsPulldown>(uGUICharaEditPartsWrap::cPartsBase*, int, uGUICharaEditPartsWrap::cPartsPulldown* &);

template uGUICharaEditPartsWrap::cPartsColor* uGUICharacterEdit::createParts<uGUICharaEditPartsWrap::cPartsColor>(uGUICharaEditPartsWrap::cPartsBase*, int, uGUICharaEditPartsWrap::cPartsColor* &);

template uGUICharaEditPartsWrap::cPartsColorEye* uGUICharacterEdit::createParts<uGUICharaEditPartsWrap::cPartsColorEye>(uGUICharaEditPartsWrap::cPartsBase*, int, uGUICharaEditPartsWrap::cPartsColorEye* &);

template uGUICharaEditPartsWrap::cPartsColorHairAll* uGUICharacterEdit::createParts<uGUICharaEditPartsWrap::cPartsColorHairAll>(uGUICharaEditPartsWrap::cPartsBase*, int, uGUICharaEditPartsWrap::cPartsColorHairAll* &);

template uGUICharaEditPartsWrap::cPartsImage* uGUICharacterEdit::createParts<uGUICharaEditPartsWrap::cPartsImage>(uGUICharaEditPartsWrap::cPartsBase*, int, uGUICharaEditPartsWrap::cPartsImage* &);

template uGUICharaEditPartsWrap::cPartsMask* uGUICharacterEdit::createParts<uGUICharaEditPartsWrap::cPartsMask>(uGUICharaEditPartsWrap::cPartsBase*, int, uGUICharaEditPartsWrap::cPartsMask* &);

template uGUICharaEditPartsWrap::cPartsMyName* uGUICharacterEdit::createParts<uGUICharaEditPartsWrap::cPartsMyName>(uGUICharaEditPartsWrap::cPartsBase*, int, uGUICharaEditPartsWrap::cPartsMyName* &);

