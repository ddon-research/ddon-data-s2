// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICaplinkChat.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContext.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputText.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUICaplinkMenuBase.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkTalk.h"
#include "uGUICaplinkTopMenu.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICaplinkChat::getDTI() const {
    return uGUICaplinkChat::DTI;
}

void* uGUICaplinkChat::operator new(size_t sz, u32 align) {
    return uGUICaplinkChat::getAllocator()->memAlloc(sz, align, uGUICaplinkChat::DTI.getID());
}

uGUICaplinkChat::uGUICaplinkChat() : uGUICaplinkMenuBase(0u), mpGUIRes(nullptr), mFlowId(0u), mIdType(0), mIsInputEnable(false), mIsOpenPad(false), mIsReqForward(false), mTopChatId(0), mBottomChatId(0), mBeginChatId(1), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpFormCtrl(nullptr), mpMenuCtrl(nullptr), mpRequestCtrl(nullptr), mpGUICaplinkTalk(nullptr) {
    setEndType(ENDTYPE_EXIT);
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setArcTag(rArchiveListArray::convTagId("uGUICaplinkChat"), 0u, false);
}

uGUICaplinkChat::~uGUICaplinkChat() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkChat::createProperty(MtPropertyList& s) {
    this->uGUICaplinkMenuBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFlowId", &mFlowId, 0u, 0u);
}

bool uGUICaplinkChat::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_CHAT_GUI"), 129u, 1435920503l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

__attribute__((weak)) void uGUICaplinkChat::setup() {
    DDON_STUB("uGUICaplinkChat::setup")
    /* stub */
}

void uGUICaplinkChat::kill() {
    if (mpGUICaplinkTalk != nullptr) {
        mpGUICaplinkTalk->mEndType = 0;
        mpGUICaplinkTalk->mpCheckExitGUIFunc = &::uGUIBase::forceExitFunc;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUICaplinkTalk) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUICaplinkTalk) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            mpGUICaplinkTalk->callbackChangeVisibleTrueToFalse();
        }
        mpGUICaplinkTalk = nullptr;
        if (sKeyboardInterface::getInstance()->isBusy()) {
            sKeyboardInterface::getInstance()->requestClose(true);
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->setChatForbid(false);
        sCaplinkManager::getInstance()->clearChatList();
        this->uGUICaplinkMenuBase::kill();
    } else {
        mpGUICaplinkTalk = nullptr;
        if (sKeyboardInterface::getInstance()->isBusy()) {
            sKeyboardInterface::getInstance()->requestClose(true);
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->setChatForbid(false);
        sCaplinkManager::getInstance()->clearChatList();
        this->uGUICaplinkMenuBase::kill();
    }
}

void uGUICaplinkChat::move() {
    this->uGUIBase::move();
}

void uGUICaplinkChat::updatePtr() {
    this->uGUICaplinkMenuBase::updatePtr();
    if (mpGUICaplinkTalk == nullptr) {
        return;
    }
    if (mpGUICaplinkTalk->isEnable()) {
        return;
    }
    mpGUICaplinkTalk = nullptr;
}

void uGUICaplinkChat::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

void uGUICaplinkChat::setData(s32 idType, MT_CTSTR id) {
    mIdType = idType;
    if (id != nullptr) {
        if (id != (&mId.mStr[0])) {
            size_t t0 = strlen(id);
            mId.mLength = (static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u;
            if (((static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u) != 0) {
                memcpy(static_cast<void*>(&mId.mStr[0]), static_cast<const void*>(id), (static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u);
                mId.mStr[(static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u] = 0;
            } else {
                mId.mStr[0] = 0;
            }
        }
    } else {
        mId.mStr[0] = 0;
        mId.mLength = 0;
    }
}

__attribute__((weak)) void uGUICaplinkChat::setFlowId(u32 flow_id, bool isInit) {
    DDON_STUB("uGUICaplinkChat::setFlowId")
    /* stub */
}

void uGUICaplinkChat::moveInput() {
    if (mFlowId == 5) {
        if (mpFormCtrl != nullptr) {
            mpFormCtrl->execute();
        }
    } else {
        if (mFlowId == 4) {
            mMain.mClose.execute();
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
            if (mpMenuCtrl != nullptr) {
                mpMenuCtrl->execute();
            }
            if (mpRequestCtrl != nullptr) {
                mpRequestCtrl->execute();
            }
            mList.mListCtrl.executeCtrl();
        }
    }
    if (mIsInputEnable) {
        if (mFlowId == 4) {
            if ((sKeyboard::getInstance()->mState[0].trg[0] & 8192u) != 0) {
                if (!sKeyboardInterface::getInstance()->isBusy()) {
                    mIsOpenPad = false;
                    setFlowId(5u, true);
                    return;
                }
            }
        }
    }
}

void uGUICaplinkChat::moveEvent() {
    switch (getInputEvent()) {
        case INPUTEVENT_DECIDE:
            eventDecide();
            break;
        case INPUTEVENT_CANCEL:
            eventCancel();
            break;
        case INPUTEVENT_FORM_DECIDE:
            eventFormDecide();
            break;
        case INPUTEVENT_FORM_CANCEL:
            eventFormCancel();
            break;
        case INPUTEVENT_CLOSE:
            eventClose();
            break;
        case INPUTEVENT_MENU:
            eventMenu();
            break;
        case INPUTEVENT_REQUEST_UP:
            eventRequest(true);
            break;
        case INPUTEVENT_REQUEST_DOWN:
            eventRequest(false);
            break;
        case INPUTEVENT_ADJUST_CURSOR:
            eventAdjustCursor();
            break;
        case INPUTEVENT_SCROLLLIST_UP:
        case INPUTEVENT_SCROLLLIST_DOWN:
        case INPUTEVENT_SCROLLLIST_LEFT:
        case INPUTEVENT_SCROLLLIST_RIGHT:
        case INPUTEVENT_SCROLLLIST_DECIDE_OUTSIDE:
            eventAdjustList();
            break;
    }
}

__attribute__((weak)) void uGUICaplinkChat::updateMove() {
    DDON_STUB("uGUICaplinkChat::updateMove")
    /* stub */
}

void uGUICaplinkChat::updateExit() {
    end();
}

__attribute__((weak)) void uGUICaplinkChat::setupList(bool isAutoScroll) {
    DDON_STUB("uGUICaplinkChat::setupList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkChat::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUICaplinkChat::setupListItem")
    /* stub */
}

void uGUICaplinkChat::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pItemBase->mItemType != 2) {
        if (pItemBase->mItemType == 1) {
            cSystemItem* pItem = static_cast<cSystemItem*>(pItemBase);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTime), "", 0u, false);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgText), "", 0u, false);
        } else {
            if (pItemBase->mItemType == 0) {
                cDateItem* pItem = static_cast<cDateItem*>(pItemBase);
                setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgDate), "", 0u, false);
            }
        }
    } else {
        cMessageItem* pItem = static_cast<cMessageItem*>(pItemBase);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTime), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgText), "", 0u, false);
        pItem->mProfIcon.cCaplinkProfIconLoader::clear();
        if (pItem->mIcon.::uGUIBase::cSupportInstAnim::mpInstance != nullptr) {
            pItem->mIcon.::uGUIBase::cSupportInstAnim::mpInstance->cGUIInstance::setVisible(false);
        }
    }
}

void uGUICaplinkChat::setupInput() {
    sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_JAPANESE, "", "", 128);
    const bool isOpen = mIsOpenPad ? sKeyboardInterface::getInstance()->requestOpenPad(0, nullptr) : sKeyboardInterface::getInstance()->requestOpen(0, nullptr);
    if (!isOpen) {
        setFlowId(FLOW_LIST, true);
        return;
    }
    const f32 icon_width = cGUIUtility::getSize(mMain.mpObjTexInputMode).x;
    static_cast<sGUIExt*>(sGUI::getInstance())->setInputTextProperty(mMain.mpObjMsgInput, getPos(), 1.0f, icon_width, mMain.mpObjPolyInputMask);
}

__attribute__((weak)) void uGUICaplinkChat::updateInput() {
    DDON_STUB("uGUICaplinkChat::updateInput")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkChat::initChatSubMenu() {
    DDON_STUB("uGUICaplinkChat::initChatSubMenu")
    /* stub */
}

void uGUICaplinkChat::updateMemberList() {
    if (mpGUICaplinkTalk == nullptr || mpGUICaplinkTalk->getResult() == RESULT_EXIT) {
        if (mpGUICaplinkTalk != nullptr) {
            mSubResult = mpGUICaplinkTalk->getSubMenuResult();
        }
        if (mpGUICaplinkTalk != nullptr) {
            mpGUICaplinkTalk->requestExit();
        }
        mpGUICaplinkTalk = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        if (mpOwner != nullptr && mpOwner->getChatIdType() != mIdType) {
            mSubResult = SUB_RESULT_CHAT;
        }
        if (mSubResult == SUB_RESULT_CHAT) {
            setFlowId(FLOW_REQ_READ, true);
        } else {
            setFlowId(FLOW_LIST, false);
        }
    }
}

void uGUICaplinkChat::eventMenu() {
    if (mpMenuCtrl != nullptr) {
        mpMenuCtrl->setCurrentPos(1, false);
        if (mpMenuCtrl != nullptr) {
            if (mpMenuCtrl->mCurrentPos != 0) {
                setSequenceId(mMain.mpInstAnimForm, 1u, true);
                setSequenceId(mMain.mpInstAnimMenu, 4u, true);
                mMain.mpObjNullPointer = mMain.mpObjNullMenuPointer;
            } else {
                setSequenceId(mMain.mpInstAnimForm, 4u, true);
                setSequenceId(mMain.mpInstAnimMenu, 1u, true);
                mMain.mpObjNullPointer = mMain.mpObjNullInputPointer;
            }
        } else {
            setSequenceId(mMain.mpInstAnimForm, 4u, true);
            setSequenceId(mMain.mpInstAnimMenu, 1u, true);
            mMain.mpObjNullPointer = mMain.mpObjNullInputPointer;
        }
    } else {
        setSequenceId(mMain.mpInstAnimForm, 4u, true);
        setSequenceId(mMain.mpInstAnimMenu, 1u, true);
        mMain.mpObjNullPointer = mMain.mpObjNullInputPointer;
    }
    setFlowId(6u, true);
}

void uGUICaplinkChat::eventAdjustCursor() {
    if (mFlowId != 4) {
        return;
    }
    if (mpMenuCtrl != nullptr) {
        if (mpMenuCtrl->mCurrentPos != 0) {
            setSequenceId(mMain.mpInstAnimForm, 1u, true);
            setSequenceId(mMain.mpInstAnimMenu, 4u, true);
            mMain.mpObjNullPointer = mMain.mpObjNullMenuPointer;
        } else {
            setSequenceId(mMain.mpInstAnimForm, 4u, true);
            setSequenceId(mMain.mpInstAnimMenu, 1u, true);
            mMain.mpObjNullPointer = mMain.mpObjNullInputPointer;
        }
    } else {
        setSequenceId(mMain.mpInstAnimForm, 4u, true);
        setSequenceId(mMain.mpInstAnimMenu, 1u, true);
        mMain.mpObjNullPointer = mMain.mpObjNullInputPointer;
    }
}

u32 uGUICaplinkChat::evCtrlDecide(cControl::Message* msg) {
    if (mFlowId == 4) {
        if (mpMenuCtrl != nullptr) {
            if (mpMenuCtrl->mCurrentPos != 0) {
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                setInputEvent(71u);
                return 1;
            }
        }
        if (mIsInputEnable && !sKeyboardInterface::getInstance()->isBusy()) {
            if (msg != nullptr) {
                msg->changeSE = 4;
            }
            setInputEvent(66u);
            return 1;
        }
    }
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    return 0;
}

u32 uGUICaplinkChat::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkChat::evCtrlFormDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(68u);
    return 1;
}

u32 uGUICaplinkChat::evCtrlFormCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(69u);
    return 1;
}

u32 uGUICaplinkChat::evCtrlClose(cControl::Message* msg) {
    setInputEvent(70u);
    return 1;
}

u32 uGUICaplinkChat::evCtrlMenu(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(71u);
    return 1;
}

u32 uGUICaplinkChat::evCtrlRequest(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    const s32 select = mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0;
    if (mTopChatId > mBeginChatId && static_cast<s32>(msg->reason) == 0 && select == 0) {
        setInputEvent(72);
        msg->changeSE = 2;
        return 1;
    }
    if (mBottomChatId < sCaplinkManager::getInstance()->mChatList.mLastChatId && static_cast<s32>(msg->reason) == 1 && select + 1 == (mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getItemNum() : 0)) {
        setInputEvent(73);
        msg->changeSE = 2;
        return 1;
    }
    msg->changeSE = 0;
    return 0;
}

u32 uGUICaplinkChat::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(74u);
    return 0;
}

u32 uGUICaplinkChat::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender != mpMenuCtrl) {
                msg->changeSE = 0;
                setInputEvent(0u);
            } else {
                if (mpMenuCtrl != nullptr) {
                    if (mpMenuCtrl->mCurrentPos != 0) {
                        setSequenceId(mMain.mpInstAnimForm, 1u, true);
                        setSequenceId(mMain.mpInstAnimMenu, 4u, true);
                        mMain.mpObjNullPointer = mMain.mpObjNullMenuPointer;
                    } else {
                        setSequenceId(mMain.mpInstAnimForm, 4u, true);
                        setSequenceId(mMain.mpInstAnimMenu, 1u, true);
                        mMain.mpObjNullPointer = mMain.mpObjNullInputPointer;
                    }
                } else {
                    setSequenceId(mMain.mpInstAnimForm, 4u, true);
                    setSequenceId(mMain.mpInstAnimMenu, 1u, true);
                    mMain.mpObjNullPointer = mMain.mpObjNullInputPointer;
                }
                if (mFlowId == 4) {
                    if (mpMenuCtrl != nullptr) {
                        if (mpMenuCtrl->mCurrentPos != 0) {
                            msg->changeSE = 4;
                            setInputEvent(71u);
                            return 1;
                        }
                    }
                    if (mIsInputEnable && !sKeyboardInterface::getInstance()->isBusy()) {
                        msg->changeSE = 4;
                        setInputEvent(66u);
                        return 1;
                    }
                }
                msg->changeSE = 0;
            }
        } else {
            msg->changeSE = 0;
            setInputEvent(0u);
        }
    } else {
        setInputEvent(0u);
    }
    return 0;
}

MtObject* uGUICaplinkChat::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat;
}

uGUICaplinkChat::stList::stList() {
    DDON_STUB("uGUICaplinkChat::stList::stList")
    /* stub */
}

const MtDTI& uGUICaplinkChat::cDateItem::getDTI() const {
    return uGUICaplinkChat::cDateItem::DTI;
}

MtObject* uGUICaplinkChat::cDateItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cDateItem;
}

const MtDTI& uGUICaplinkChat::cSystemItem::getDTI() const {
    return uGUICaplinkChat::cSystemItem::DTI;
}

MtObject* uGUICaplinkChat::cSystemItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cSystemItem;
}

const MtDTI& uGUICaplinkChat::cMessageItem::getDTI() const {
    return uGUICaplinkChat::cMessageItem::DTI;
}

MtObject* uGUICaplinkChat::cMessageItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cMessageItem;
}

const MtDTI& uGUICaplinkChat::cDateInfo::getDTI() const {
    return uGUICaplinkChat::cDateInfo::DTI;
}

MtObject* uGUICaplinkChat::cDateInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cDateInfo;
}

const MtDTI& uGUICaplinkChat::cSystemInfo::getDTI() const {
    return uGUICaplinkChat::cSystemInfo::DTI;
}

MtObject* uGUICaplinkChat::cSystemInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cSystemInfo;
}

const MtDTI& uGUICaplinkChat::cMessageInfo::getDTI() const {
    return uGUICaplinkChat::cMessageInfo::DTI;
}

MtObject* uGUICaplinkChat::cMessageInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cMessageInfo;
}

inline uGUICaplinkChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::MyDTI uGUICaplinkChat::DTI("uGUICaplinkChat", &::uGUICaplinkMenuBase::DTI, 7872ul, 0u, 0u);

inline uGUICaplinkChat::cDateInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cDateInfo::MyDTI uGUICaplinkChat::cDateInfo::DTI("uGUICaplinkChat::cDateInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUICaplinkChat::cSystemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cSystemInfo::MyDTI uGUICaplinkChat::cSystemInfo::DTI("uGUICaplinkChat::cSystemInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

inline uGUICaplinkChat::cMessageInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cMessageInfo::MyDTI uGUICaplinkChat::cMessageInfo::DTI("uGUICaplinkChat::cMessageInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

inline uGUICaplinkChat::cDateItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cDateItem::MyDTI uGUICaplinkChat::cDateItem::DTI("uGUICaplinkChat::cDateItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

inline uGUICaplinkChat::cSystemItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cSystemItem::MyDTI uGUICaplinkChat::cSystemItem::DTI("uGUICaplinkChat::cSystemItem", &::uGUIBase::cScrollListItemBase::DTI, 120ul, 0u, 0u);

inline uGUICaplinkChat::cMessageItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cMessageItem::MyDTI uGUICaplinkChat::cMessageItem::DTI("uGUICaplinkChat::cMessageItem", &::uGUIBase::cScrollListItemBase::DTI, 224ul, 0u, 0u);

inline void uGUICaplinkChat::eventClose() {
    setFlowId(FLOW_REQ_READ, true);
}

