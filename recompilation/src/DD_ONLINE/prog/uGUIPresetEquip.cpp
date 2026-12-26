// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uGUIPresetEquip.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cEquipData.h"
#include "cGUIExtNetMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopCmd01.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPresetEquip::getDTI() const {
    return uGUIPresetEquip::DTI;
}

void* uGUIPresetEquip::operator new(size_t sz, u32 align) {
    return uGUIPresetEquip::getAllocator()->memAlloc(sz, align, uGUIPresetEquip::DTI.getID());
}

uGUIPresetEquip::uGUIPresetEquip() : uGUIBase(1u, false), mpInstNull(nullptr), mpGUIRes(nullptr), mpGMDRes(nullptr), mpGMDMenuCmn(nullptr), mFlowId(FLOW_NONE), mNextFlowId(FLOW_NONE), mCmdResult(CMD_NONE), mRequestFlag(0u), mPresetResult(PRESET_RESULT_NONE), mPresetNo(0), mPawnId(0), mSex(0u), mHeight(0.0f), mIsMirage(false), mIsChange(false), mIsMoveList(false), mIsLoading(false), mIsDrawMockup(false), mIsInitList(false), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpRenameCtrl(nullptr), mpButtonCtrl(nullptr), mpGUIPopCmd(nullptr), mpContext(nullptr) {
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setBasePointerPriority(9, 2);
    
    mEquipJobItem.setAutoDelete(true);
    
    setArcTag(rArchiveListArray::convTagId("uGUIPresetEquip"), 0, false);
}

uGUIPresetEquip::~uGUIPresetEquip() {
    if (mpGMDMenuCmn != nullptr) {
        mpGMDMenuCmn->release();
        mpGMDMenuCmn = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPresetEquip::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIPresetEquip::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_EQ_SET_GUI"), 129u, 1455239999l))) == nullptr)) {
        return false;
    }
    if ((mpGMDMenuCmn == nullptr) && ((mpGMDMenuCmn = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENU_COMMON_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIPresetEquip::setup() {
    DDON_STUB("uGUIPresetEquip::setup")
    /* stub */
}

void uGUIPresetEquip::kill() {
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->kill();
        mpGUIPopCmd = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIPresetEquip::updatePtr() {
    if (mpGUIPopCmd == nullptr) {
        return;
    }
    if (mpGUIPopCmd->isEnable()) {
        return;
    }
    mpGUIPopCmd = nullptr;
}

void uGUIPresetEquip::setData(const cContextInstHm* pContext, u32 pawn_id, u32 sex, f32 height, bool is_mirage) {
    mpContext = pContext;
    mPawnId = static_cast<s32>(pawn_id);
    mSex = sex;
    mHeight = height;
    mIsMirage = is_mirage;
}

void uGUIPresetEquip::setFlowId(u32 flow_id, bool isInit) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpRenameCtrl != nullptr) {
        mpRenameCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mList.mListCtrl.setEnableKey(false);
    mList.mListCtrl.setAutoDispCursorPointer(false);
    cGUIUtility::setVisible(mName.mpInstNull, false);
    mList.mListCtrl.setDecide(false);
    if (FLOW_CMD <= mFlowId && mFlowId <= FLOW_CHANGE_WAIT) {
        mList.mListCtrl.setDecide(true);
    }
    switch (mFlowId) {
    case FLOW_LIST:
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        setupList();
        adjustListCursor();
        break;
    case FLOW_CMD:
        mList.mListCtrl.setAutoDispCursorPointer(true);
        setupCmd();
        break;
    case FLOW_RENAME:
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpRenameCtrl != nullptr) {
            mpRenameCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        cGUIUtility::setVisible(mName.mpInstNull, true);
        if (isInit) {
            initRename();
        }
        setupRename();
        adjustRenameCursor();
        break;
    case FLOW_RENAME_INPUT:
        cGUIUtility::setVisible(mName.mpInstNull, true);
        setupRenameInput();
        break;
    case FLOW_EQUIP_JOB_ITEM_WAIT:
        if (mEquipJobItem.length() == 0) {
            setFlowId(FLOW_CHANGE_COMPLETE, true);
        } else {
            setRequest(REQ_FLAG_SET_EQUIP_JOB_ITEM);
            requestServer(FLOW_CHANGE_COMPLETE);
        }
        break;
    case FLOW_CHANGE_COMPLETE:
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 470u);
        setFlowId(FLOW_LIST, true);
        break;
    case FLOW_END:
        setNextFunc(&uGUIPresetEquip::updateExit);
        break;
    }
}

void uGUIPresetEquip::moveInput() {
    u32 v0_0 = mFlowId;
    if (v0_0 == 5) {
        mName.mTextBox.execute();
        return;
    }
    cControl* v6_4;
    if (v0_0 == 4) {
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->execute();
        }
        if (mpRenameCtrl != nullptr) {
            mpRenameCtrl->execute();
        }
        v6_4 = mpButtonCtrl;
    } else {
        if (v0_0 != 2) {
            return;
        } else {
            mMain.mClose.execute();
            mList.mListCtrl.executeCtrl();
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
            v6_4 = mpCancelCtrl;
        }
    }
    if (v6_4 != nullptr) {
        v6_4->execute();
    }
    return;
}

void uGUIPresetEquip::moveEvent() {
    cScrollList& t1 = mList.mListCtrl;
    if (t1.moveEvent()) {
        t1.setEnableKey(true);
        // workaround
        const u32 t5 = (*reinterpret_cast<uGUIBase**>(&reinterpret_cast<u8*>(&t1)[0xe8]))->getBasePointerPriority();
        // workaround
        reinterpret_cast<cReferenceUIVlCursor*>(&reinterpret_cast<u8*>(&t1)[0x1b0])->setPosPointerReqAuto(true, t5);
    
        const s32 t2 = static_cast<s32>(t1.getListPos());
        if (t1.length() > static_cast<u32>(t2)) {
            // workaround
            cListInfo* t3 = static_cast<cListInfo*>(reinterpret_cast<MtArray*>(&reinterpret_cast<u8*>(&t1)[0x110])->getBuffer()[t2]);
            if (t3 != nullptr) {
                mPresetNo = t3->mPresetNo;
                // workaround
                mIsDrawMockup = reinterpret_cast<cGUIExtNetMgr*>(&reinterpret_cast<u8*>(sGUI::getInstance())[0x6b60])->getPresetEquipInfo(t3->mPresetNo).JobId != 0;
            }
        }
        setupEquipList();
        mIsMoveList = true;
        if (t1.getInputEvent() == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
            switch (mFlowId) {
            case FLOW_LIST:
                setFlowId(FLOW_CMD, true);
                break;
            case FLOW_RENAME:
                if (mpRenameCtrl == nullptr || mpRenameCtrl->getCurrentPos() == 0) {
                    setFlowId(FLOW_RENAME_INPUT, true);
                } else if (mpButtonCtrl == nullptr || mpButtonCtrl->getCurrentPos() == BTN_YES) {
                    mRequestFlag |= 1u << REQ_FLAG_SET_PRESET_NAME;
                    requestServer(FLOW_LIST);
                }
                break;
            }
        }
    } else {
        switch (getInputEvent()) {
        case INPUTEVENT_DECIDE:
            switch (mFlowId) {
            case FLOW_LIST:
                setFlowId(FLOW_CMD, true);
                break;
            case FLOW_RENAME:
                if (mpRenameCtrl == nullptr || mpRenameCtrl->getCurrentPos() == 0) {
                    setFlowId(FLOW_RENAME_INPUT, true);
                } else if (mpButtonCtrl == nullptr || mpButtonCtrl->getCurrentPos() == BTN_YES) {
                    mRequestFlag |= 1u << REQ_FLAG_SET_PRESET_NAME;
                    requestServer(FLOW_LIST);
                }
                break;
            }
            break;
        case INPUTEVENT_CANCEL:
            switch (mFlowId) {
            case FLOW_LIST:
                mPresetResult = !mIsChange ? PRESET_RESULT_NO_CHANGE : PRESET_RESULT_CHANGE;
                setFlowId(FLOW_END, true);
                break;
            case FLOW_RENAME:
                setFlowId(FLOW_LIST, true);
                break;
            }
            break;
        case INPUTEVENT_ADJUST_CURSOR:
            eventAdjustCursor();
            break;
        }
    }
}

void uGUIPresetEquip::updateMove() {
    mMain.mClose.update();
    switch (mFlowId) {
    case FLOW_CMD:
        updateCmd();
        break;
    case FLOW_RENAME:
        mName.mTextBox.update();
        mName.mButton[0].update();
        mName.mButton[1].update();
        break;
    case FLOW_RENAME_INPUT:
        updateRenameInput();
        break;
    case FLOW_CHANGE_WAIT:
        updateChangeWait();
        break;
    }
    if (mFlowId != FLOW_NONE && mFlowId != FLOW_END) {
        for (u32 i = 0; i < 17; i++) {
            mEquip.mItem[i].mIcon.update();
        }
        mList.mListCtrl.update(getDeltaTime());
    }
    if (mIsDrawMockup) {
        cGUIUtility::setVisible(mEquip.mpObjTexMockup, !mIsLoading);
        cGUIUtility::setVisible(mEquip.mpInstAnimLoadIcon, mIsLoading);
    } else {
        cGUIUtility::setVisible(mEquip.mpObjTexMockup, false);
        cGUIUtility::setVisible(mEquip.mpInstAnimLoadIcon, false);
    }
}

void uGUIPresetEquip::updateExit() {
    end();
}

void uGUIPresetEquip::setupList() {
    uGUIBase::cScrollList& list_ctrl = mList.mListCtrl;
    if (!mIsInitList) {
        list_ctrl.clear();
        list_ctrl.clearInfo();
        for (u32 i = 0; i < 10; i++) {
            cListInfo* pInfo = new (16) cListInfo;
            pInfo->mPresetNo = i + 1;
            pInfo->mTopPos = list_ctrl.getInfoNum() * mList.mListOffset;
            pInfo->mBottomPos = pInfo->mTopPos + mList.mListOffset;
            list_ctrl.addInfo(pInfo);
        }
        list_ctrl.setupList(mList.mpInstAnimMask, 2, 3, 4, 0, 0.0f, true);
        mIsInitList = true;
    } else {
        list_ctrl.setupAllItem();
    }
}

__attribute__((weak)) void uGUIPresetEquip::setupEquipList() {
    DDON_STUB("uGUIPresetEquip::setupEquipList")
    /* stub */
}

__attribute__((weak)) void uGUIPresetEquip::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIPresetEquip::setupListItem")
    /* stub */
}

void uGUIPresetEquip::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNum), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
}

__attribute__((weak)) void uGUIPresetEquip::setupCmd() {
    DDON_STUB("uGUIPresetEquip::setupCmd")
    /* stub */
}

void uGUIPresetEquip::initRename() {
    sGUI* t1 = sGUI::getInstance();
    const u32 t2 = mPresetNo;
    // workaround
    const cGUIExtNetMgr::PresetEquipInfo& info =
        reinterpret_cast<cGUIExtNetMgr*>(&reinterpret_cast<u8*>(t1)[0x6b60])->getPresetEquipInfo(t2);
    mPresetName = info.Name;
    mName.mTextBox.setMessage(mPresetName.ptr());
    
    if (mpRenameCtrl != nullptr) {
        mpRenameCtrl->setCurrentPos(0, false);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->setCurrentPos(0, false);
    }
}

void uGUIPresetEquip::updateRenameInput() {
    // Approximate from the ELF
    mName.mTextBox.uGUIBase::cReferenceUITextBox::update();
    if (!mName.mTextBox.isEndKeyboard()) {
        return;
    }
    if (mPresetName.value != nullptr) {
        if (strcmp(mName.mTextBox.mMsg.ptr(), reinterpret_cast<const char*>(mPresetName.value->str)) != 0) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
            MtString::STRING* t0 = mName.mTextBox.mMsg.value;
            if (mName.mTextBox.mMsg.ptr() != mPresetName.ptr()) {
                if (mPresetName.value != nullptr) {
                    if (sceAtomicAdd32Relaxed(&mPresetName.value->ref, -1) == 1) {
                        (MtString::mpAllocator)->memFree(static_cast<void*>(mPresetName.value));
                        mPresetName.value = nullptr;
                        size_t t1 = strlen(mName.mTextBox.mMsg.ptr());
                        if (static_cast<unsigned int>(t1) != 0) {
                            void* t2 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t1)) + 12, 16u);
                            mPresetName.value = static_cast<MtString::STRING*>(t2);
                            mPresetName.value->ref = 1;
                            mPresetName.value->length = static_cast<unsigned int>(t1);
                            strcpy(reinterpret_cast<char*>(mPresetName.value->str), mName.mTextBox.mMsg.ptr());
                            mName.mTextBox.closeKeyboard(true);
                            setFlowId(4u, false);
                        } else {
                            mPresetName.value = nullptr;
                            mName.mTextBox.closeKeyboard(true);
                            setFlowId(4u, false);
                        }
                    } else {
                        mPresetName.value = nullptr;
                        size_t t1 = strlen(mName.mTextBox.mMsg.ptr());
                        if (static_cast<unsigned int>(t1) != 0) {
                            void* t2 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t1)) + 12, 16u);
                            mPresetName.value = static_cast<MtString::STRING*>(t2);
                            mPresetName.value->ref = 1;
                            mPresetName.value->length = static_cast<unsigned int>(t1);
                            strcpy(reinterpret_cast<char*>(mPresetName.value->str), mName.mTextBox.mMsg.ptr());
                            mName.mTextBox.closeKeyboard(true);
                            setFlowId(4u, false);
                        } else {
                            mPresetName.value = nullptr;
                            mName.mTextBox.closeKeyboard(true);
                            setFlowId(4u, false);
                        }
                    }
                } else {
                    size_t t1 = strlen(mName.mTextBox.mMsg.ptr());
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t1)) + 12, 16u);
                        mPresetName.value = static_cast<MtString::STRING*>(t2);
                        mPresetName.value->ref = 1;
                        mPresetName.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mPresetName.value->str), mName.mTextBox.mMsg.ptr());
                        mName.mTextBox.closeKeyboard(true);
                        setFlowId(4u, false);
                    } else {
                        mPresetName.value = nullptr;
                        mName.mTextBox.closeKeyboard(true);
                        setFlowId(4u, false);
                    }
                }
            } else {
                mName.mTextBox.closeKeyboard(true);
                setFlowId(4u, false);
            }
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
            mName.mTextBox.closeKeyboard(true);
            setFlowId(4u, false);
        }
    } else {
        if ((*mName.mTextBox.mMsg.ptr()) != 0) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
            MtString::STRING* t0 = mName.mTextBox.mMsg.value;
            if (mName.mTextBox.mMsg.ptr() != mPresetName.ptr()) {
                if (mPresetName.value != nullptr) {
                    if (sceAtomicAdd32Relaxed(&mPresetName.value->ref, -1) == 1) {
                        (MtString::mpAllocator)->memFree(static_cast<void*>(mPresetName.value));
                        mPresetName.value = nullptr;
                        size_t t1 = strlen(mName.mTextBox.mMsg.ptr());
                        if (static_cast<unsigned int>(t1) != 0) {
                            void* t2 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t1)) + 12, 16u);
                            mPresetName.value = static_cast<MtString::STRING*>(t2);
                            mPresetName.value->ref = 1;
                            mPresetName.value->length = static_cast<unsigned int>(t1);
                            strcpy(reinterpret_cast<char*>(mPresetName.value->str), mName.mTextBox.mMsg.ptr());
                            mName.mTextBox.closeKeyboard(true);
                            setFlowId(4u, false);
                        } else {
                            mPresetName.value = nullptr;
                            mName.mTextBox.closeKeyboard(true);
                            setFlowId(4u, false);
                        }
                    } else {
                        mPresetName.value = nullptr;
                        size_t t1 = strlen(mName.mTextBox.mMsg.ptr());
                        if (static_cast<unsigned int>(t1) != 0) {
                            void* t2 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t1)) + 12, 16u);
                            mPresetName.value = static_cast<MtString::STRING*>(t2);
                            mPresetName.value->ref = 1;
                            mPresetName.value->length = static_cast<unsigned int>(t1);
                            strcpy(reinterpret_cast<char*>(mPresetName.value->str), mName.mTextBox.mMsg.ptr());
                            mName.mTextBox.closeKeyboard(true);
                            setFlowId(4u, false);
                        } else {
                            mPresetName.value = nullptr;
                            mName.mTextBox.closeKeyboard(true);
                            setFlowId(4u, false);
                        }
                    }
                } else {
                    size_t t1 = strlen(mName.mTextBox.mMsg.ptr());
                    if (static_cast<unsigned int>(t1) != 0) {
                        void* t2 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t1)) + 12, 16u);
                        mPresetName.value = static_cast<MtString::STRING*>(t2);
                        mPresetName.value->ref = 1;
                        mPresetName.value->length = static_cast<unsigned int>(t1);
                        strcpy(reinterpret_cast<char*>(mPresetName.value->str), mName.mTextBox.mMsg.ptr());
                        mName.mTextBox.closeKeyboard(true);
                        setFlowId(4u, false);
                    } else {
                        mPresetName.value = nullptr;
                        mName.mTextBox.closeKeyboard(true);
                        setFlowId(4u, false);
                    }
                }
            } else {
                mName.mTextBox.closeKeyboard(true);
                setFlowId(4u, false);
            }
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
            mName.mTextBox.closeKeyboard(true);
            setFlowId(4u, false);
        }
    }
}

__attribute__((weak)) void uGUIPresetEquip::changeEquip() {
    DDON_STUB("uGUIPresetEquip::changeEquip")
    /* stub */
}

u32 uGUIPresetEquip::callbackCmd00(MtObject* pCaller, MtObject* pDummy) {
    mCmdResult = 1;
    return 0;
}

u32 uGUIPresetEquip::callbackCmd01(MtObject* pCaller, MtObject* pDummy) {
    mCmdResult = 2;
    return 0;
}

u32 uGUIPresetEquip::callbackCmd02(MtObject* pCaller, MtObject* pDummy) {
    mCmdResult = 3;
    return 0;
}

__attribute__((weak)) void uGUIPresetEquip::eventAdjustCursor() {
    DDON_STUB("uGUIPresetEquip::eventAdjustCursor")
    /* stub */
}

u32 uGUIPresetEquip::evCtrlDecide(cControl::Message* msg) {
    if (mFlowId != 2) {
        if (mFlowId == 4) {
            if (mpRenameCtrl != nullptr) {
                if (mpRenameCtrl->mCurrentPos != 0) {
                    if ((mpButtonCtrl != nullptr) && (mpButtonCtrl->mCurrentPos != 0)) {
                        if (msg != nullptr) {
                            msg->changeSE = 5;
                        }
                        setInputEvent(67u);
                        return 1;
                    }
                    if (mName.mButton[0].isEnable()) {
                        if (msg != nullptr) {
                            msg->changeSE = 4;
                        }
                        setInputEvent(66u);
                        return 1;
                    } else {
                        if (msg != nullptr) {
                            msg->changeSE = 20;
                        }
                        setInputEvent(2u);
                        return 0;
                    }
                } else {
                    if (msg != nullptr) {
                        msg->changeSE = 4;
                    }
                    setInputEvent(66u);
                    return 1;
                }
            } else {
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                setInputEvent(66u);
                return 1;
            }
        } else {
            if (msg != nullptr) {
                msg->changeSE = 20;
            }
            setInputEvent(2u);
            return 0;
        }
    } else {
        if (msg != nullptr) {
            msg->changeSE = 4;
        }
        setInputEvent(66u);
        return 1;
    }
}

u32 uGUIPresetEquip::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUIPresetEquip::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) u32 uGUIPresetEquip::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUIPresetEquip::evCtrlMouseClick")
    return {};
}

__attribute__((weak)) void uGUIPresetEquip::requestServer(u32 next_flow_id) {
    DDON_STUB("uGUIPresetEquip::requestServer")
    /* stub */
}

bool uGUIPresetEquip::requestSetPresetEquip() {
    sGUI* const t1 = sGUI::getInstance();
    const u32 t2 = static_cast<u32>(mPresetNo);
    const u32 t3 = 0x6b60;
    // workaround
    const cGUIExtNetMgr::PresetEquipInfo& info = reinterpret_cast<cGUIExtNetMgr*>(
        reinterpret_cast<u8*>(t1) + t3)->getPresetEquipInfo(t2);
    if (info.JobId == 0) {
        mPresetName.format("%s%02d", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0x26u), mPresetNo);
    }
    const u8 eq_type = mIsMirage ? 2 : 1;
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateEquipPreset(static_cast<u32>(mPresetNo), static_cast<u32>(mPawnId), eq_type, mPresetName.ptr());
}

void uGUIPresetEquip::callbackSetPresetEquip() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestServer(mNextFlowId);
}

bool uGUIPresetEquip::requestSetPresetName() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->updateEquipPresetName(static_cast<unsigned int>(mPresetNo), mPresetName.ptr());
}

__attribute__((weak)) void uGUIPresetEquip::callbackSetPresetname() {
    DDON_STUB("uGUIPresetEquip::callbackSetPresetname")
    /* stub */
}

bool uGUIPresetEquip::requestSetEquipJobItem() {
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changePawnEquipJobItem(static_cast<unsigned int>(mPawnId), mEquipJobItem);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changeCharacterEquipJobItem(mEquipJobItem);
    }
}

void uGUIPresetEquip::callbackSetEquipJobItem() {
    if (mEquipJobItem.mLength != 0) {
        u32 v0_0 = mEquipJobItem.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mEquipJobItem.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mEquipJobItem.mpArray[i0_3];
                v1_0 = mEquipJobItem.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mEquipJobItem.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mEquipJobItem.mpArray));
    }
    mEquipJobItem.mpArray = nullptr;
    mEquipJobItem.mBufsiz = 0;
    mEquipJobItem.mLength = 0;
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestServer(mNextFlowId);
}

bool uGUIPresetEquip::isEnableItem(u32 slot, cItemParam* pParam) {
    // workaround
    if (pParam == nullptr || *reinterpret_cast<const u32*>(&reinterpret_cast<const u8*>(pParam)[0x60]) != 0)
        return false;
    
    rItemList::rItemParam* pItemParam = const_cast<rItemList::rItemParam*>(pParam->getItemParamConst());
    if (pItemParam == nullptr)
        return false;
    
    if (mIsMirage) {
        switch (slot) {
        case nCharacterData::EQUIP_SLOT_JEWELRY1:
        case nCharacterData::EQUIP_SLOT_JEWELRY2:
        case nCharacterData::EQUIP_SLOT_JEWELRY3:
        case nCharacterData::EQUIP_SLOT_JEWELRY4:
        case nCharacterData::EQUIP_SLOT_JEWELRY5:
        case nCharacterData::EQUIP_SLOT_LANTERN:
        case nCharacterData::EQUIP_SLOT_JOB_ITEM_A:
        case nCharacterData::EQUIP_SLOT_JOB_ITEM_B:
            return false;
        }
    }
    
    const bool isJobItem = slot >= nCharacterData::EQUIP_SLOT_JOB_START && slot < nCharacterData::EQUIP_SLOT_JOB_END;
    if (isJobItem) {
        // workaround
        if (static_cast<rItemList::ITEM_CATEGORY>(reinterpret_cast<const u8*>(pItemParam)[0x5e]) != rItemList::CATEGORY_JOB_ITEM)
            return false;
    } else {
        const u32 category = cEquipData::convSlotTypeToEquipCate(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(slot));
        if (pItemParam->getEquipCategory() != category)
            return false;
    }
    
    const cContextInstHm* pContext = getContext();
    if (pContext == nullptr)
        return false;
    
    const u32 job_id = cContextInterface::getJob(pContext);
    if (!pItemParam->getUseJob(job_id))
        return false;
    
    const cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(pContext);
    if (pPlInfo == nullptr)
        return false;
    
    const u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(job_id));
    const nJobParam::cJobInfo& job_info = pPlInfo->mJobInfoList.elems[t1 > 9 ? 0 : static_cast<size_t>(t1)];
    if (!mIsMirage && job_info.mLv_pri < pItemParam->getUseLv())
        return false;
    
    if (!isJobItem && pItemParam->getSex() != rItemList::SEX_TYPE_BOTH) {
        const u32 sex_type = cContextInterface::getSex(pContext) == 0 ? rItemList::SEX_TYPE_MAN : rItemList::SEX_TYPE_WOMAN;
        if (pItemParam->getSex() != sex_type)
            return false;
    }
    
    if (slot >= nCharacterData::EQUIP_SLOT_JEWELRY2 && slot <= nCharacterData::EQUIP_SLOT_JEWELRY5) {
        // workaround
        const u32 jewelry_num = reinterpret_cast<const u8*>(&cContextInterface::getContextEquipConst(pContext))[0x10ce];
        const u32 jewelry_no = slot - nCharacterData::EQUIP_SLOT_JEWELRY1;
        if (jewelry_no >= jewelry_num)
            return false;
    }
    
    return true;
}

inline uGUIPresetEquip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPresetEquip::MyDTI uGUIPresetEquip::DTI("uGUIPresetEquip", &::uGUIBase::DTI, 12832ul, 0u, 0u);

MtObject* uGUIPresetEquip::MyDTI::newInstance() const {
    return new (16u) uGUIPresetEquip;
}

uGUIPresetEquip::stList::stList() : mpInstAnimMask(static_cast<cGUIInstAnimation*>(nullptr)) {
    mListOffset = 0;
}

const MtDTI& uGUIPresetEquip::cListItem::getDTI() const {
    return uGUIPresetEquip::cListItem::DTI;
}

inline uGUIPresetEquip::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPresetEquip::cListItem::MyDTI uGUIPresetEquip::cListItem::DTI("uGUIPresetEquip::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

MtObject* uGUIPresetEquip::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIPresetEquip::cListItem;
}

uGUIPresetEquip::stEquip::stEquip() : mpInstAnimLoadIcon(nullptr), mpObjMsgTall(nullptr), mpObjMsgWeight(nullptr), mpObjMsgWeightRank(nullptr), mpObjTexMockup(nullptr), mpObjTexSex(nullptr), mpObjPolyGauge(nullptr) {
}

const MtDTI& uGUIPresetEquip::cListInfo::getDTI() const {
    return uGUIPresetEquip::cListInfo::DTI;
}

inline uGUIPresetEquip::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPresetEquip::cListInfo::MyDTI uGUIPresetEquip::cListInfo::DTI("uGUIPresetEquip::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUIPresetEquip::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPresetEquip::cListInfo;
}

