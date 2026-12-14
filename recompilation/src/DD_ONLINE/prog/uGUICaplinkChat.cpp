// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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

uGUICaplinkChat::~uGUICaplinkChat() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
    mIdType = idType;
    if (id != nullptr) {
        if (id != (&mId.mStr[0])) {
            size_t t0 = strlen(id);
            mId.mLength = (static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u;
            if (((static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u) != 0) {
                memcpy(static_cast<void*>(&mId.mStr[0]), static_cast<const void*>(id), static_cast<size_t>((static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u));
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

__attribute__((weak)) void uGUICaplinkChat::moveInput() {
    DDON_STUB("uGUICaplinkChat::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkChat::moveEvent() {
    DDON_STUB("uGUICaplinkChat::moveEvent")
    /* stub */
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

__attribute__((weak)) void uGUICaplinkChat::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    DDON_STUB("uGUICaplinkChat::hideListItem")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkChat::setupInput() {
    DDON_STUB("uGUICaplinkChat::setupInput")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkChat::updateInput() {
    DDON_STUB("uGUICaplinkChat::updateInput")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkChat::initChatSubMenu() {
    DDON_STUB("uGUICaplinkChat::initChatSubMenu")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkChat::updateMemberList() {
    DDON_STUB("uGUICaplinkChat::updateMemberList")
    /* stub */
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

__attribute__((weak)) u32 uGUICaplinkChat::evCtrlRequest(cControl::Message* msg) {
    DDON_STUB("uGUICaplinkChat::evCtrlRequest")
    return {};
}

u32 uGUICaplinkChat::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(74u);
    return 0;
}

u32 uGUICaplinkChat::evCtrlMouseClick(cControl::Message* msg) {
    // Approximate from the ELF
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

inline uGUICaplinkChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::MyDTI uGUICaplinkChat::DTI("uGUICaplinkChat", &::uGUICaplinkMenuBase::DTI, 7872ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkChat::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkChat::MyDTI::newInstance")
    return nullptr;
}

uGUICaplinkChat::stList::stList() {
    DDON_STUB("uGUICaplinkChat::stList::stList")
    /* stub */
}

const MtDTI& uGUICaplinkChat::cDateItem::getDTI() const {
    return uGUICaplinkChat::cDateItem::DTI;
}

inline uGUICaplinkChat::cDateItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cDateItem::MyDTI uGUICaplinkChat::cDateItem::DTI("uGUICaplinkChat::cDateItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

MtObject* uGUICaplinkChat::cDateItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cDateItem;
}

const MtDTI& uGUICaplinkChat::cSystemItem::getDTI() const {
    return uGUICaplinkChat::cSystemItem::DTI;
}

inline uGUICaplinkChat::cSystemItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cSystemItem::MyDTI uGUICaplinkChat::cSystemItem::DTI("uGUICaplinkChat::cSystemItem", &::uGUIBase::cScrollListItemBase::DTI, 120ul, 0u, 0u);

MtObject* uGUICaplinkChat::cSystemItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cSystemItem;
}

const MtDTI& uGUICaplinkChat::cMessageItem::getDTI() const {
    return uGUICaplinkChat::cMessageItem::DTI;
}

inline uGUICaplinkChat::cMessageItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cMessageItem::MyDTI uGUICaplinkChat::cMessageItem::DTI("uGUICaplinkChat::cMessageItem", &::uGUIBase::cScrollListItemBase::DTI, 224ul, 0u, 0u);

MtObject* uGUICaplinkChat::cMessageItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkChat::cMessageItem;
}

const MtDTI& uGUICaplinkChat::cDateInfo::getDTI() const {
    return uGUICaplinkChat::cDateInfo::DTI;
}

inline uGUICaplinkChat::cDateInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cDateInfo::MyDTI uGUICaplinkChat::cDateInfo::DTI("uGUICaplinkChat::cDateInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkChat::cDateInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkChat::cDateInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICaplinkChat::cSystemInfo::getDTI() const {
    return uGUICaplinkChat::cSystemInfo::DTI;
}

inline uGUICaplinkChat::cSystemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cSystemInfo::MyDTI uGUICaplinkChat::cSystemInfo::DTI("uGUICaplinkChat::cSystemInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkChat::cSystemInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkChat::cSystemInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICaplinkChat::cMessageInfo::getDTI() const {
    return uGUICaplinkChat::cMessageInfo::DTI;
}

inline uGUICaplinkChat::cMessageInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkChat::cMessageInfo::MyDTI uGUICaplinkChat::cMessageInfo::DTI("uGUICaplinkChat::cMessageInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkChat::cMessageInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkChat::cMessageInfo::MyDTI::newInstance")
    return nullptr;
}

