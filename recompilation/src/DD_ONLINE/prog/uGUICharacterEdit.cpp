// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "../../generated/shared/nKeyCustom.h"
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

const MtDTI& uGUICharacterEdit::getDTI() const {
    return uGUICharacterEdit::DTI;
}

void* uGUICharacterEdit::operator new(size_t sz, u32 align) {
    return uGUICharacterEdit::getAllocator()->memAlloc(sz, align, uGUICharacterEdit::DTI.getID());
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
    // Approximate from the ELF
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

__attribute__((weak)) bool uGUICharacterEdit::setProc(uGUICharacterEdit::PR proc, bool force, bool isInitLight) {
    DDON_STUB("uGUICharacterEdit::setProc")
    return {};
}

__attribute__((weak)) s32 uGUICharacterEdit::getVPos(s32 idx) const {
    DDON_STUB("uGUICharacterEdit::getVPos")
    return {};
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

__attribute__((weak)) void uGUICharacterEdit::setFirstName(MT_CTSTR name) {
    DDON_STUB("uGUICharacterEdit::setFirstName")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::setLastName(MT_CTSTR name) {
    DDON_STUB("uGUICharacterEdit::setLastName")
    /* stub */
}

__attribute__((weak)) MT_CTSTR uGUICharacterEdit::getHelpMessage() {
    DDON_STUB("uGUICharacterEdit::getHelpMessage")
    return {};
}

__attribute__((weak)) void uGUICharacterEdit::changeHelpMessage() {
    DDON_STUB("uGUICharacterEdit::changeHelpMessage")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::setLeftTopUserName(MT_CTSTR pFirstName, MT_CTSTR pLastName) {
    DDON_STUB("uGUICharacterEdit::setLeftTopUserName")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::callbackApplyUndoRedo(cUndoData& undoData, bool isUndo) {
    DDON_STUB("uGUICharacterEdit::callbackApplyUndoRedo")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::registUndoRedo(cUndoData& undoData) {
    DDON_STUB("uGUICharacterEdit::registUndoRedo")
    /* stub */
}

void uGUICharacterEdit::callbackResetUndoRedo() {
    resetVoiceIdx();
}

void uGUICharacterEdit::reqestUndoRedo(nCharacterEdit::EDIT_TYPE type) {
    if (mpCharacterEdit == nullptr) {
        return;
    }
    mpCharacterEdit->registerRedoUndo(type);
}

__attribute__((weak)) void uGUICharacterEdit::resetVoiceIdx() {
    DDON_STUB("uGUICharacterEdit::resetVoiceIdx")
    /* stub */
}

s32 uGUICharacterEdit::getEditImageOffset(nCharacterEdit::EDIT_TYPE type, u32 index) const {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUICharacterEdit::updateGpUI() {
    if (mObj.msg_stone_m_number != nullptr) {
        MtString str;
        cGUIUtility::makeNumberString(str, static_cast<s32>(sItemManager::getInstance()->getGp()), false);
        setObjectMessage(mObj.msg_stone_m_number, str.ptr(), 0u, false);
    }
}

__attribute__((weak)) void uGUICharacterEdit::saveEquipIcon() {
    DDON_STUB("uGUICharacterEdit::saveEquipIcon")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::saveStageIcon() {
    DDON_STUB("uGUICharacterEdit::saveStageIcon")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::loadEquipIcon() {
    DDON_STUB("uGUICharacterEdit::loadEquipIcon")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::addUnderHelp(nKeyCustom::KB_CUSTOM type, MT_CTSTR msg, uGUICharacterEdit::HELPER_UI_TYPE helperType) {
    DDON_STUB("uGUICharacterEdit::addUnderHelp")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::updateUnderHelp() {
    DDON_STUB("uGUICharacterEdit::updateUnderHelp")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::updateCameraForbit() {
    DDON_STUB("uGUICharacterEdit::updateCameraForbit")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::updateStageEquipList() {
    DDON_STUB("uGUICharacterEdit::updateStageEquipList")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::updateChargeIcon() {
    DDON_STUB("uGUICharacterEdit::updateChargeIcon")
    /* stub */
}

rSoundRequest* uGUICharacterEdit::getSoundRes() {
    if (mpCharacterEdit != nullptr) {
        return mpCharacterEdit->mpSndReqEdit;
    } else {
        return nullptr;
    }
}

void uGUICharacterEdit::releaseOpenParts() {
    mpOpenParts = nullptr;
}

__attribute__((weak)) void uGUICharacterEdit::updateParts() {
    DDON_STUB("uGUICharacterEdit::updateParts")
    /* stub */
}

__attribute__((weak)) s32 uGUICharacterEdit::updateParts(uGUICharaEditPartsWrap::cPartsBase* pBase, s32 initY, s32 floor) {
    DDON_STUB("uGUICharacterEdit::updateParts")
    return {};
}

__attribute__((weak)) void uGUICharacterEdit::focusParts(uGUICharaEditPartsWrap::cPartsBase* pBase, s32& num, s32 focusNum) {
    DDON_STUB("uGUICharacterEdit::focusParts")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::setPartsVisibleAll(bool b, uGUICharaEditPartsWrap::cPartsBase* pBase) {
    DDON_STUB("uGUICharacterEdit::setPartsVisibleAll")
    /* stub */
}

void uGUICharacterEdit::deleteParts(uGUICharaEditPartsWrap::cPartsBase* pBase, bool first) {
    // Approximate from the ELF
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

s32 uGUICharacterEdit::getPartsOffsetY(uGUICharaEditPartsWrap::cPartsBase* pBase) {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUICharacterEdit::buildParts(nCharacterEdit::CATE category, uGUICharacterEdit::BUILD_MODE buildMode) {
    DDON_STUB("uGUICharacterEdit::buildParts")
    /* stub */
}

__attribute__((weak)) uGUICharaEditPartsWrap::cPartsRadioButton* uGUICharacterEdit::createPartsRadioButtonCore(uGUICharaEditPartsWrap::cPartsBase* pParentParts, s32 editType, u32 bottunNum, s32 addOffset) {
    DDON_STUB("uGUICharacterEdit::createPartsRadioButtonCore")
    return nullptr;
}

__attribute__((weak)) uGUICharaEditPartsWrap::cPartsSlider* uGUICharacterEdit::createPartsSliderLeftString(uGUICharaEditPartsWrap::cPartsBase* pParentParts, s32 editType, MT_CTSTR leftName, s32 div) {
    DDON_STUB("uGUICharacterEdit::createPartsSliderLeftString")
    return nullptr;
}

__attribute__((weak)) uGUICharaEditPartsWrap::cPartsRadioSlider* uGUICharacterEdit::createPartsRadioSlider(uGUICharaEditPartsWrap::cPartsBase* pParentParts, s32 editType, nCharacterEdit::CATE editCategory, s32 idx, nCharacterEdit::CHARGE_TYPE chargeType, bool isSliderLock) {
    DDON_STUB("uGUICharacterEdit::createPartsRadioSlider")
    return nullptr;
}

__attribute__((weak)) uGUICharaEditPartsWrap::cPartsPulldown* uGUICharacterEdit::createPartsPulldown(uGUICharaEditPartsWrap::cPartsBase* pParentParts, MT_CTSTR msg, bool isClose) {
    DDON_STUB("uGUICharacterEdit::createPartsPulldown")
    return nullptr;
}

__attribute__((weak)) void uGUICharacterEdit::createPartsColorCore(uGUICharaEditPartsWrap::cPartsColor* pPartsColor, uGUICharaEditPartsWrap::cPartsBase* pParentParts, s32 editType, rCharacterEditColorDef* pTable) {
    DDON_STUB("uGUICharacterEdit::createPartsColorCore")
    /* stub */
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

s32 uGUICharacterEdit::getSliderPosFromVal(nCharacterEdit::EDIT_TYPE type, u32 div) {
    // Approximate from the ELF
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
    // Approximate from the ELF
    cControl* v0_3 = pCtrlSub;
    if (v0_3 != nullptr) {
        u32 v0_0 = mControls.mLength;
        if (v0_0 != 0) {
            MtObject* * v0_1 = mControls.mpArray;
            unsigned int i0_2 = 0;
            u32 v3_0;
            unsigned int v3_9;
            unsigned int v4_1;
            u32 v4_2;
            unsigned int v4_3;
            for (;;) {
                if (v0_3 == v0_1[i0_2]) {
                    if (!mControls.mAutoDelete) {
                        v3_0 = v0_0;
                    } else {
                        delete v0_3;
                        v3_0 = mControls.mLength;
                    }
                    v3_9 = i0_2 + 1u;
                    if (v3_9 < v3_0) {
                        v4_1 = v3_9;
                        v4_2 = v3_0;
                        v4_3 = i0_2;
                        for (;;) {
                            mControls.mpArray[v4_3] = mControls.mpArray[v4_1];
                            if (v4_2 != (v4_1 + 1u)) {
                                v4_3 = v4_1;
                                v4_1 = v4_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mControls.mLength = v3_0 - 1u;
                    break;
                } else {
                    if ((i0_2 + 1u) < v0_0) {
                        i0_2 = i0_2 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        delete v0_3;
    }
    if ((pCtrlSub = this->uGUIBase::createControl<cControl>(static_cast<s32>(mIndexArray.size()), static_cast<const u32*>(nullptr), 1)) != nullptr) {
        (pCtrlSub)->setFocus(true);
        return;
    }
}

bool uGUICharacterEdit::isOpenParts() const {
    return mpOpenParts != nullptr;
}

rSndPitchLimit* uGUICharacterEdit::getSndPitchLimit() const {
    if (mpCharacterEdit != nullptr) {
        return mpCharacterEdit->mpSndPitchLimit;
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void uGUICharacterEdit::setUpInstObj() {
    DDON_STUB("uGUICharacterEdit::setUpInstObj")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::setUpRegistCtrl() {
    DDON_STUB("uGUICharacterEdit::setUpRegistCtrl")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::setUpEquipStageList() {
    DDON_STUB("uGUICharacterEdit::setUpEquipStageList")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::moveInput() {
    DDON_STUB("uGUICharacterEdit::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::moveEvent() {
    DDON_STUB("uGUICharacterEdit::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::moveInputPad() {
    DDON_STUB("uGUICharacterEdit::moveInputPad")
    /* stub */
}

void uGUICharacterEdit::setInputEventWrap(u32 inputEvent) {
    setInputEvent(inputEvent);
}

void uGUICharacterEdit::updateInit() {
    updateInit2();
}

__attribute__((weak)) void uGUICharacterEdit::updateInit2() {
    DDON_STUB("uGUICharacterEdit::updateInit2")
    /* stub */
}

void uGUICharacterEdit::updateInitLight() {
    updateInitCommon();
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEdit::updateWait);
}

__attribute__((weak)) void uGUICharacterEdit::updateInitCommon() {
    DDON_STUB("uGUICharacterEdit::updateInitCommon")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::updateWait() {
    DDON_STUB("uGUICharacterEdit::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::updateExit() {
    DDON_STUB("uGUICharacterEdit::updateExit")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::moveDialog() {
    DDON_STUB("uGUICharacterEdit::moveDialog")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::moveDialogInit() {
    DDON_STUB("uGUICharacterEdit::moveDialogInit")
    /* stub */
}

__attribute__((weak)) MT_CTSTR uGUICharacterEdit::getDialogExitMsg() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

void uGUICharacterEdit::moveSaveLoad() {
    // Approximate from the ELF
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

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlDecide")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlCancel(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlCancel")
    return {};
}

u32 uGUICharacterEdit::evCtrlMoveV(cControl::Message* msg) {
    // Approximate from the ELF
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

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlMouseClickMain(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlMouseClickMain")
    return {};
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

u32 uGUICharacterEdit::evCtrlMouseOverMain(cControl::Message* msg) {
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

u32 uGUICharacterEdit::evCtrlRedo(cControl::Message* msg) {
    if (static_cast<unsigned int>(mProc) <= 1) {
        setInputEvent(102u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlUndo(cControl::Message* msg) {
    if (static_cast<unsigned int>(mProc) <= 1) {
        setInputEvent(101u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlOpenStageList(cControl::Message* msg) {
    if (mpOpenParts == nullptr) {
        setInputEvent(75u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlCancelStageList(cControl::Message* msg) {
    if (mpOpenParts == nullptr) {
        setInputEvent(78u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlOpenEquipList(cControl::Message* msg) {
    if (mpOpenParts == nullptr) {
        setInputEvent(81u);
    }
    return 0;
}

u32 uGUICharacterEdit::evCtrlCancelEquipList(cControl::Message* msg) {
    if (mpOpenParts == nullptr) {
        setInputEvent(84u);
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

u32 uGUICharacterEdit::evCtrlTop(cControl::Message* msg) {
    // Approximate from the ELF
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

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlPartsDecide(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlPartsDecide")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlPartsCancel(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlPartsCancel")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlPartsMoveH(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlPartsMoveH")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlPartsMoveV(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlPartsMoveV")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlPartsMouseOver(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlPartsMouseOver")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlPartsMouseClickName(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlPartsMouseClickName")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlPartsMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlPartsMouseClick")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlPartsMouseClickInPullDown(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlPartsMouseClickInPullDown")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlPartsMouseClickRadioSlider(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlPartsMouseClickRadioSlider")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlPartsMouseDragSlider(cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlPartsMouseDragSlider")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evCtrlDecideMainCore(s32 vPos, cControl::Message* msg) {
    DDON_STUB("uGUICharacterEdit::evCtrlDecideMainCore")
    return {};
}

__attribute__((weak)) u32 uGUICharacterEdit::evParts(uGUICharaEditPartsWrap::cPartsBase* pBase, nCharacterEdit::PARTS_EVENT ev, bool isRegistRedoUndo) {
    DDON_STUB("uGUICharacterEdit::evParts")
    return {};
}

void uGUICharacterEdit::changePersonal(uGUICharaEditPartsWrap::cPartsBase* pBase, nCharacterEdit::PARTS_EVENT ev) {
    // Approximate from the ELF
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
                            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pBase) + 440)) != 0) {
                                unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pBase) + 440)) + 3096);
                                mpCharacterEdit->getEditParam()->mPersonality = static_cast<s32>(t2 + 1u);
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

__attribute__((weak)) void uGUICharacterEdit::evInputTopSubChild() {
    DDON_STUB("uGUICharacterEdit::evInputTopSubChild")
    /* stub */
}

void uGUICharacterEdit::evInputEditDefault() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUICharacterEdit::evInputOpenStageList() {
    DDON_STUB("uGUICharacterEdit::evInputOpenStageList")
    /* stub */
}

void uGUICharacterEdit::evInputCloseStageList(bool isCancel) {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUICharacterEdit::evInputOpenEquipList() {
    DDON_STUB("uGUICharacterEdit::evInputOpenEquipList")
    /* stub */
}

void uGUICharacterEdit::evInputCloseEquipList(bool isCancel) {
    // Approximate from the ELF
    u32 t0 = mListEquipArray.mLength;
    if (t0 != 0) {
        cControl* v0_9 = mpBottunCtrl_EquipSub;
        for (unsigned int i0_3 = 0;;) {
            MtObject* * t1 = mListEquipArray.getBuffer();
            MtObject* t2 = t1[static_cast<int>(i0_3)];
            if (t2 != nullptr) {
                bool t3 = static_cast<cListEquip*>(t2)->mIsNonLeft;
                if (!t3) {
                    v0_9->eraseMouseTouchListPosVol(static_cast<s32>(i0_3), 0);
                    v0_9->eraseMouseTouchListPosVol(static_cast<s32>(i0_3), 1);
                }
            }
            if (t0 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    uCharacterEdit* t7 = mpCharacterEdit;
    if (t7 != nullptr) {
        cVerticalListEx* pCtrlV = mVCtrlPtrArray.elems[7];
        if (pCtrlV != nullptr) {
            if (isCancel) {
                unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pCtrlV) + 0);
                s32 t9 = mLastEquipPos;
                pCtrlV->setCurrentPos(t9, false);
                s32 t11 = mLastEquipPos;
                MtObject* * t12 = mListEquipArray.getBuffer();
                MtObject* t13 = t12[t11];
                if (t13 != nullptr) {
                    bool t14 = mLastEquipIsLeft;
                    static_cast<cListEquip*>(t13)->mIsLeft = t14;
                }
                sGUI* t15 = sGUI::getInstance();
                static_cast<sGUIExt*>(t15)->requestSE(0u, 11u);
            } else {
                s32 t16 = pCtrlV->mCurrentPos;
                u32 t17 = mListEquipArray.mLength;
                if (static_cast<unsigned int>(t16) < t17) {
                    MtObject* * t18 = mListEquipArray.getBuffer();
                    MtObject* t19 = t18[t16];
                    if (t19 != nullptr) {
                        u32 t20 = static_cast<cListEquip*>(t19)->mPresetTagID;
                        t7->mNeedCoordinateTagID = t20;
                        MtObject* t21 = t18[t16];
                        unsigned char t22 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t21) + 120);
                        t7->mIsNeedEquipHead = static_cast<bool>(t22);
                        bool t23 = static_cast<cListEquip*>(t19)->mIsOriginal;
                        t7->mIsNeedCoordinateOriginal = t23;
                        t7->changeCoordinate(true);
                        uCharacterEdit* t25 = mpCharacterEdit;
                    }
                }
                u32 t26 = mpCharacterEdit->mCoordinateTagID;
                sGUI* t27 = sGUI::getInstance();
                u32 t28 = mpCharacterEdit->mNeedCoordinateTagID;
                if (t26 == t28) {
                    static_cast<sGUIExt*>(t27)->requestSE(0u, 11u);
                } else {
                    static_cast<sGUIExt*>(t27)->requestSE(0u, 470u);
                }
            }
        }
    }
}

__attribute__((weak)) void uGUICharacterEdit::evInputMoveVSub() {
    DDON_STUB("uGUICharacterEdit::evInputMoveVSub")
    /* stub */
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

__attribute__((weak)) void uGUICharacterEdit::setUnderHelperUI() {
    DDON_STUB("uGUICharacterEdit::setUnderHelperUI")
    /* stub */
}

__attribute__((weak)) void uGUICharacterEdit::updateMainListFocus(bool isUpdate) {
    DDON_STUB("uGUICharacterEdit::updateMainListFocus")
    /* stub */
}

bool uGUICharacterEdit::isOffline() {
    // Approximate from the ELF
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

inline uGUICharacterEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::MyDTI uGUICharacterEdit::DTI("uGUICharacterEdit", &::uGUIsMenuBase::DTI, 11344ul, 0u, 0u);

MtObject* uGUICharacterEdit::MyDTI::newInstance() const {
    return new (16u) uGUICharacterEdit;
}

const MtDTI& uGUICharacterEdit::cListStage::getDTI() const {
    return uGUICharacterEdit::cListStage::DTI;
}

inline uGUICharacterEdit::cListStage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cListStage::MyDTI uGUICharacterEdit::cListStage::DTI("uGUICharacterEdit::cListStage", &::MtObject::DTI, 128ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICharacterEdit::cListStage::MyDTI::newInstance() const {
    DDON_STUB("uGUICharacterEdit::cListStage::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICharacterEdit::cListEquip::getDTI() const {
    return uGUICharacterEdit::cListEquip::DTI;
}

inline uGUICharacterEdit::cListEquip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cListEquip::MyDTI uGUICharacterEdit::cListEquip::DTI("uGUICharacterEdit::cListEquip", &::MtObject::DTI, 136ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICharacterEdit::cListEquip::MyDTI::newInstance() const {
    DDON_STUB("uGUICharacterEdit::cListEquip::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICharacterEdit::cIndex::getDTI() const {
    return uGUICharacterEdit::cIndex::DTI;
}

inline uGUICharacterEdit::cIndex::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cIndex::MyDTI uGUICharacterEdit::cIndex::DTI("uGUICharacterEdit::cIndex", &::MtObject::DTI, 16ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICharacterEdit::cIndex::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cIndex::DTI)->memAlloc(sizeof(cIndex), 16u, cIndex::DTI.getID())) cIndex;
}

const MtDTI& uGUICharacterEdit::cGUIUnderHelpMsg::getDTI() const {
    return uGUICharacterEdit::cGUIUnderHelpMsg::DTI;
}

inline uGUICharacterEdit::cGUIUnderHelpMsg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cGUIUnderHelpMsg::MyDTI uGUICharacterEdit::cGUIUnderHelpMsg::DTI("uGUICharacterEdit::cGUIUnderHelpMsg", &::MtObject::DTI, 72ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICharacterEdit::cGUIUnderHelpMsg::MyDTI::newInstance() const {
    DDON_STUB("uGUICharacterEdit::cGUIUnderHelpMsg::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICharacterEdit::cList::getDTI() const {
    return uGUICharacterEdit::cList::DTI;
}

inline uGUICharacterEdit::cList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cList::MyDTI uGUICharacterEdit::cList::DTI("uGUICharacterEdit::cList", &::MtObject::DTI, 88ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICharacterEdit::cList::MyDTI::newInstance() const {
    DDON_STUB("uGUICharacterEdit::cList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICharacterEdit::cVerticalListEx::getDTI() const {
    return uGUICharacterEdit::cVerticalListEx::DTI;
}

void uGUICharacterEdit::cVerticalListEx::reqPresetSE(cControl::Message* pMsg) {
    // Approximate from the ELF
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

void uGUICharacterEdit::cVerticalListEx::reqPresetSE(nGUIExt::MSG_REASON reason) {
    this->cControl::reqPresetSE(reason);
}

inline uGUICharacterEdit::cVerticalListEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEdit::cVerticalListEx::MyDTI uGUICharacterEdit::cVerticalListEx::DTI("uGUICharacterEdit::cVerticalListEx", &::uGUIBase::cVerticalList::DTI, 3168ul, 0u, 1u);

MtObject* uGUICharacterEdit::cVerticalListEx::MyDTI::newInstance() const {
    return nullptr;
}

template MtTypedArray<uGUICharaEditPartsWrap::cPartsBase>::~MtTypedArray();

template MtTypedArray<uGUICharacterEdit::cGUIUnderHelpMsg>::~MtTypedArray();

template MtTypedArray<uGUICharacterEdit::cIndex>::~MtTypedArray();

template MtTypedArray<uGUICharacterEdit::cList>::~MtTypedArray();

template MtTypedArray<uGUICharacterEdit::cListEquip>::~MtTypedArray();

template MtTypedArray<uGUICharacterEdit::cListStage>::~MtTypedArray();

