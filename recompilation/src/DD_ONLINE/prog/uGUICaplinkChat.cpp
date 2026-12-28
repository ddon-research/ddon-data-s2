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

MtObject* uGUICaplinkChat::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat;
}

void* uGUICaplinkChat::operator new(size_t sz, u32 align) {
    return uGUICaplinkChat::getAllocator()->memAlloc(sz, align, uGUICaplinkChat::DTI.getID());
}

MtObject* uGUICaplinkChat::cDateInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cDateInfo;
}

MtObject* uGUICaplinkChat::cSystemInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cSystemInfo;
}

MtObject* uGUICaplinkChat::cMessageInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cMessageInfo;
}

MtObject* uGUICaplinkChat::cDateItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cDateItem;
}

MtObject* uGUICaplinkChat::cSystemItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cSystemItem;
}

MtObject* uGUICaplinkChat::cMessageItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cMessageItem;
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

__attribute__((weak)) void uGUICaplinkChat::setup() {
    DDON_STUB("uGUICaplinkChat::setup")
    /* stub */
}

u32 uGUICaplinkChat::evCtrlClose(cControl::Message* msg) {
    setInputEvent(70u);
    return 1;
}

void uGUICaplinkChat::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    if (pItemBase->mItemType == ITEM_TYPE_DATE) {
        cDateItem* pItem = static_cast<cDateItem*>(pItemBase);
        cDateInfo* pInfo = static_cast<cDateInfo*>(pInfoBase);
        MtStringEx<16> str;
        cDate& date = pInfo->mDate;
        str.format("%04d/%02d/%02d", date.mYear, date.mMonth, date.mDay);
        setObjectMessage(pItem->mpObjMsgDate, str.ptr(), 0, false);
    } else if (pItemBase->mItemType == ITEM_TYPE_SYSTEM) {
        cSystemItem* pItem = static_cast<cSystemItem*>(pItemBase);
        cSystemInfo* pInfo = static_cast<cSystemInfo*>(pInfoBase);
        setObjectMessage(pItem->mpObjMsgText, pInfo->mMessage.ptr(), 0, false);
        setupTimeMessage(pItem->mpObjMsgTime, pInfo->mDate);
        const f32 size = pInfo->mBottomPos - pInfo->mTopPos;
        cGUIUtility::setSizeY(pItem->mpObjPolyBase, size);
    } else if (pItemBase->mItemType == ITEM_TYPE_MESSAGE) {
        cMessageItem* pItem = static_cast<cMessageItem*>(pItemBase);
        cMessageInfo* pInfo = static_cast<cMessageInfo*>(pInfoBase);
        const nCaplink::cUserBaseInfo* pUser = sCaplinkManager::getInstance()->getChatListUserConst(pInfo->mUserIndex);
        if (pUser != nullptr) {
            setObjectMessageFit(pItem->mpObjMsgName, pUser->getNickname(), 81);
            const sCaplinkManager::cGroupChatData* pData = sCaplinkManager::getInstance()->getGroupChatData(mIdType, mId.ptr());
            if (pData != nullptr && strcmp(pUser->getUniqueId(), pData->mOwnerUniqueId) == 0) {
                pItem->mIcon.setStatus(uGUIBase::cReferenceUIIconFriend::OWNER);
                pItem->mIcon.setVisible(true);
            }
        }
        setObjectMessage(pItem->mpObjMsgText, pInfo->mMessage.ptr(), 0, false);
        setupTimeMessage(pItem->mpObjMsgTime, pInfo->mDate);
        pItem->mProfIcon.request(pInfo->mIconIndex);
    }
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

u32 uGUICaplinkChat::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(74u);
    return 0;
}

u32 uGUICaplinkChat::evCtrlMenu(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(71u);
    return 1;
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

__attribute__((weak)) void uGUICaplinkChat::setFlowId(u32 flow_id, bool isInit) {
    DDON_STUB("uGUICaplinkChat::setFlowId")
    /* stub */
}

void uGUICaplinkChat::updateMove() {
    cGUIUtility::setVisible(mMain.mpObjNullInputMode, false);
    switch (mFlowId) {
        case FLOW_REQ_SEND:
            switch (sCaplinkManager::getInstance()->mChatSendAns.getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH:
                    setFlowId(FLOW_LIST, true);
                    break;
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    setFlowId(FLOW_END, true);
                    break;
                default:
                    break;
            }
            break;
        case FLOW_UPDATE:
            if (sCaplinkManager::getInstance()->isCompleteRequest()) {
                const sCaplinkManager::cChatList& chat = sCaplinkManager::getInstance()->mChatList;
                mIsInputEnable = (chat.mChatStatus == 1);
                if (mIsReqForward) {
                    setFlowId(FLOW_LIST, true);
                } else {
                    const s32 old_top_chat_id = mTopChatId;
                    setFlowId(FLOW_LIST, true);
                    if (mTopChatId == old_top_chat_id) {
                        mBeginChatId = old_top_chat_id;
                    }
                }
            }
            break;
        case FLOW_LIST:
            mMain.mClose.update();
            mMain.mGuide.update();
            mList.mListCtrl.update(getDeltaTime());
            updateList();
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(this, getObjectScreenPos(mMain.mpObjNullPointer, getPos()), getBasePointerPriority(), getPrioGrp(), nullptr);
            break;
        case FLOW_INPUT:
            mMain.mGuide.update();
            mList.mListCtrl.update(getDeltaTime());
            updateInput();
            updateList();
            break;
        case FLOW_SUB_MENU:
            updateChatSubMenu();
            break;
        case FLOW_MEMBER_LIST:
            updateMemberList();
            break;
        case FLOW_LEAVE:
            if (!updateLeave()) {
                if (mSubResult == SUB_RESULT_TALK_LIST) {
                    setFlowId(FLOW_REQ_READ, true);
                } else {
                    setFlowId(FLOW_LIST, false);
                }
            }
            break;
        case FLOW_RENAME:
            if (!updateRename()) {
                setFlowId(FLOW_LIST, false);
            }
            break;
        case FLOW_RESIGN:
            if (!updateResign()) {
                if (mSubResult == SUB_RESULT_TALK_LIST) {
                    setFlowId(FLOW_REQ_READ, true);
                } else {
                    setFlowId(FLOW_LIST, false);
                }
            }
            break;
        case FLOW_DELETE:
            if (!updateDelete()) {
                if (mSubResult == SUB_RESULT_TALK_LIST) {
                    setFlowId(FLOW_REQ_READ, true);
                } else {
                    setFlowId(FLOW_LIST, false);
                }
            }
            break;
        case FLOW_REQ_READ:
            switch (sCaplinkManager::getInstance()->mChatReadAns.getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH:
                {
                    const sCaplinkManager::cGroupChatData* pData = sCaplinkManager::getInstance()->getGroupChatData(mIdType, mId.ptr());
                    if (pData != nullptr) {
                        sCaplinkManager::cGroupChatData data = *pData;
                        data.mReadChatId = sCaplinkManager::getInstance()->mChatList.mLastChatId;
                        sCaplinkManager::getInstance()->setGroupChatData(data);
                    }
                    setFlowId(FLOW_END, true);
                    break;
                }
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    setFlowId(FLOW_END, true);
                    break;
                default:
                    break;
            }
            break;
    }
    for (u32 i = 0; i < stList::message_num; i++) {
        mList.mMessage[i].mProfIcon.update();
    }
}

void uGUICaplinkChat::updateExit() {
    end();
}

void uGUICaplinkChat::updateInput() {
    if (sKeyboardInterface::getInstance()->mMode == sKeyboardInterface::MODE_CANCELED) {
        setFlowId(FLOW_LIST, true);
    } else if (!sKeyboardInterface::getInstance()->isBusy()) {
        if (mpMenuCtrl != nullptr) {
            mpMenuCtrl->setCurrentPos(0, false);
        }
        mMessage = sKeyboardInterface::getInstance()->getResultText();
        if (sCaplinkManager::getInstance()->isEnableMessage(mMessage.ptr())) {
            setFlowId(FLOW_REQ_SEND, true);
        } else {
            setFlowId(FLOW_LIST, true);
        }
    }
    if (mFlowId != FLOW_INPUT) {
        setObjectMessage(mMain.mpObjMsgInput, nullptr, 0, false);
    }
    cGUIUtility::setVisible(mMain.mpObjNullInputMode, sInputText::GetInstance() != nullptr && sInputText::GetInstance()->isImeOn());
    static_cast<sGUIExt*>(sGUI::getInstance())->setInputTextPosScale(mMain.mpObjMsgInput, getPos(), getScaleForDefaultResolution(1.0f));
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

__attribute__((weak)) void uGUICaplinkChat::setupList(bool isAutoScroll) {
    DDON_STUB("uGUICaplinkChat::setupList")
    /* stub */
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

void uGUICaplinkChat::initChatSubMenu() {
    const sCaplinkManager::cGroupChatData* pData = sCaplinkManager::getInstance()->getGroupChatData(mIdType, mId.ptr());
    if (pData == nullptr) {
        setFlowId(FLOW_LIST, false);
        return;
    }
    const MtVector2 screen_pos = getInstanceScreenPos(mMain.mpInstNullSubMenu, MtVector3::Zero);
    mSubMenuPos = MtVector3(screen_pos, 0.0f);
    if (pData->mStatus == 1) {
        if (pData->mIdType == 1) {
            stSubMenuInfo info_list[2] = {
                { FLOW_MEMBER_LIST, true, getGMDMsg(130, 0) },
                { FLOW_DELETE, true, getGMDMsg(124, 0) },
            };
            initSubMenu(info_list);
        } else {
            const bool isOwner = sCaplinkManager::getInstance()->isMyUniqueId(pData->mOwnerUniqueId);
            stSubMenuInfo info_list[4] = {
                { FLOW_MEMBER_LIST, true, getGMDMsg(130, 0) },
                { FLOW_LEAVE, true, getGMDMsg(133, 0) },
                { FLOW_RENAME, isOwner, getGMDMsg(129, 0) },
                { FLOW_RESIGN, isOwner, getGMDMsg(128, 0) },
            };
            const u32 list_num = 4;
            if (pData->mMemberTotal == 1) {
                const u32 delete_index = 2;
                info_list[delete_index].ret = FLOW_DELETE;
                info_list[delete_index].msg = getGMDMsg(124, 0);
            }
            initSubMenu(info_list);
        }
    } else {
        stSubMenuInfo info_list[1] = {
            { FLOW_DELETE, true, getGMDMsg(124, 0) },
        };
        initSubMenu(info_list);
    }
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

const MtDTI& uGUICaplinkChat::getDTI() const {
    return uGUICaplinkChat::DTI;
}

const MtDTI& uGUICaplinkChat::cMessageItem::getDTI() const {
    return uGUICaplinkChat::cMessageItem::DTI;
}

uGUICaplinkChat::stList::stList() : mpInstNullUnread(nullptr), mpObjMsgUnread(nullptr), mpInstScissorMask(nullptr), mpInstAnimLoading(nullptr) {
}

const MtDTI& uGUICaplinkChat::cSystemItem::getDTI() const {
    return uGUICaplinkChat::cSystemItem::DTI;
}

const MtDTI& uGUICaplinkChat::cDateItem::getDTI() const {
    return uGUICaplinkChat::cDateItem::DTI;
}

const MtDTI& uGUICaplinkChat::cMessageInfo::getDTI() const {
    return uGUICaplinkChat::cMessageInfo::DTI;
}

const MtDTI& uGUICaplinkChat::cSystemInfo::getDTI() const {
    return uGUICaplinkChat::cSystemInfo::DTI;
}

const MtDTI& uGUICaplinkChat::cDateInfo::getDTI() const {
    return uGUICaplinkChat::cDateInfo::DTI;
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

