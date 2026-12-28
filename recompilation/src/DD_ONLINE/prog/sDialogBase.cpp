// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sDialogBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "aTitle.h"
#include "cNetGameServer.h"
#include "cNetLoginServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cSystem.h"
#include "nDialog.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCommonDialog.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sDialogBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sDialogBase::MyDTI sDialogBase::DTI("sDialogBase", &::cSystem::DTI, 2960ul, 0u, 0u);

sDialogBase* sDialogBase::mpInstance;

alignas(4) unsigned char sDialogBase_convReturnMsgNoTbl_bytes[56] __asm__("_ZN11sDialogBase18convReturnMsgNoTblE") = {0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

MtObject* sDialogBase::MyDTI::newInstance() const {
    return new (16u) sDialogBase;
}

void* sDialogBase::operator new(size_t sz, u32 align) {
    return sDialogBase::getAllocator()->memAlloc(sz, align, sDialogBase::DTI.getID());
}

sDialogBase::sDialogBase() {
    if (sDialogBase::mpInstance == nullptr) {
        sDialogBase::mpInstance = this;
        sDialogBase::reset();
        mIsReqReturnTitle = false;
        mIsReqReturnLauncher = false;
    }
}

sDialogBase::~sDialogBase() {
}

void sDialogBase::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

MtUI* sDialogBase::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

bool sDialogBase::isActiveInfo(const nDialog::stInfo& info) {
    return (info.state != nDialog::STATE_NONE) && (info.state != nDialog::STATE_END);
}

nDialog::stInfo* sDialogBase::pullInfo() {
    lock();
    for (s32 i = 0; i < 8; i++) {
        nDialog::stInfo* pInfo = &mInfo[i];
        if (pInfo->state == nDialog::STATE_NONE) {
            pInfo->state = nDialog::STATE_WAIT;
            unlock();
            return pInfo;
        }
    }
    for (s32 i = 7; i >= 0; i--) {
        if (mInfoOrderTbl[i] >= 0) {
            nDialog::stInfo* pInfo = &mInfo[mInfoOrderTbl[i]];
            if (pInfo->state == nDialog::STATE_END) {
                clearStInfo(*pInfo);
                pInfo->state = nDialog::STATE_WAIT;
                unlock();
                return pInfo;
            }
        }
    }
    unlock();
    return nullptr;
}

void sDialogBase::setOrderInfo(nDialog::stInfo& info) {
    lock();
    for (s32 i = 0; i < 8; ++i) {
        if (mInfoOrderTbl[i] < 0) {
            mInfoOrderTbl[i] = info.id;
            break;
        }
        nDialog::stInfo* pInfo = &mInfo[mInfoOrderTbl[i]];
        if (pInfo->prio < info.prio) {
            if (!isActiveInfo(*pInfo)) {
                if (pInfo->prio == nDialog::DLOG_PRIO_LOW) {
                    if (pInfo->function == nDialog::FUNC_REQ) {
                        setFunction(*pInfo, nDialog::FUNC_END);
                    }
                } else {
                    insertOrder(i, info.id);
                    break;
                }
            }
        }
    }
    unlock();
}

nDialog::stInfo* sDialogBase::getInfo(u32 handle) {
    s32 i = 0;
    nDialog::stInfo* p2 = &mInfo[0];
    do {
        if (p2->state != nDialog::STATE_NONE) {
            if (p2->handle == handle) {
                return p2;
            }
        }
        i += 1;
        p2 += static_cast<int>(1);
    } while ((i + 0) <= 7);
    return nullptr;
}

bool sDialogBase::isDialogExecute() {
    return (mInfoOrderTbl[0] > -1) && ((mInfo[mInfoOrderTbl[0]].state != nDialog::STATE_NONE) && (mInfo[mInfoOrderTbl[0]].state != nDialog::STATE_END));
}

__attribute__((weak)) void sDialogBase::move() {
    DDON_STUB("sDialogBase::move")
    /* stub */
}

u32 sDialogBase::request(nDialog::MSG_NO msgNo, nDialog::DLOG_TYPE type, nDialog::DLOG_ATTR attr, nDialog::DLOG_PRIO prio, const MtNetError* pNetError, void(*pFuncYes)(), void(*pFuncNo)(), void(*pFuncOk)(), void(*pFuncSel0)(), void(*pFuncSel1)(), void(*pFuncSel2)()) {
    lock();
    if (mHandleNo == 0xffffffff) {
        mHandleNo = 0;
    }
    u32 handle = mHandleNo++;
    nDialog::stInfo* pInfo = pullInfo();
    if (pInfo == nullptr) {
        unlock();
        return 0xffffffff;
    }
    setResult(*pInfo, nDialog::RLT_NONE);
    setFunction(*pInfo, nDialog::FUNC_REQ);
    pInfo->handle = handle;
    pInfo->type = type;
    pInfo->attr = attr;
    pInfo->prio = prio;
    pInfo->state = nDialog::STATE_INIT;
    pInfo->msgNo = msgNo;
    if (pNetError != nullptr) {
        pInfo->netError = *pNetError;
    } else {
        pInfo->netError.mCause = 0;
        pInfo->netError.mNative = 0;
        pInfo->netError.mNo = 0;
    }
    pInfo->pFuncYes = pFuncYes;
    pInfo->pFuncNo = pFuncNo;
    pInfo->pFuncOk = pFuncOk;
    pInfo->pFuncSel0 = pFuncSel0;
    pInfo->pFuncSel1 = pFuncSel1;
    pInfo->pFuncSel2 = pFuncSel2;
    setOrderInfo(*pInfo);
    unlock();
    return pInfo->handle;
}

void sDialogBase::setFreeMessage(u32 handle, MT_CTSTR str) {
    for (int i0_0 = 0; i0_0 <= 7; i0_0 = i0_0 + 1) {
        if (mInfo[i0_0].state != nDialog::STATE_NONE) {
            if (mInfo[i0_0].handle == handle) {
                strncpy(&mInfo[i0_0].str[0], str, 255ul);
                return;
            }
        }
    }
}

void sDialogBase::closeDialog(u32 handle) {
    for (int i0_0 = 0; i0_0 <= 7; i0_0 = i0_0 + 1) {
        if (mInfo[i0_0].state != nDialog::STATE_NONE) {
            if (mInfo[i0_0].handle == handle) {
                if (mInfo[i0_0].function == nDialog::FUNC_REQ) {
                    mInfo[i0_0].function = nDialog::FUNC_END;
                }
                return;
            }
        }
    }
}

void sDialogBase::callbackReturnTitle() {
    MtNetError error;
    error.mNo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getErrorCode(1);
    error.mCause = error.mNative = 0;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getListener(1)->onDrop(&error);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->clearAll();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearAll();
    sDialogBase::getInstance()->setReqReturnTitle(true);
    sArea::getInstance()->jump(aTitle::DTI);
}

void sDialogBase::callbackReturnLauncher() {
    extern bool isRunLauncher;
    if (isRunLauncher) {
        return;
    }
    MtNetError error;
    error.mNo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getErrorCode(1);
    error.mCause = error.mNative = 0;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getListener(1)->onDrop(&error);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->clearAll();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearAll();
    sDialogBase::getInstance()->setReqReturnLauncher(true);
    isRunLauncher = true;
    sMain::getInstance()->exit();
}

void sDialogBase::callbackOffline() {
    MtNetError error;
    error.mNo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getErrorCode(1);
    error.mCause = error.mNative = 0;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getListener(1)->onDrop(&error);
}

void sDialogBase::callbackNativeMsgDialog(s32 buttonType, void* data) {
    if (sMain::getInstance() == nullptr || sMain::getInstance()->mExit) {
        return;
    }
    if (sGame::getInstance() == nullptr) {
        return;
    }
    if (sGame::getInstance()->isPlayerEditNow()) {
        callbackOffline();
    } else {
        callbackReturnLauncher();
    }
}

void sDialogBase::callbackCommonDialog(s32 result) {
    callbackNativeMsgDialog(result, nullptr);
}

s32 sDialogBase::reqNativeMsgDialog(nDialog::MSG_NO msgNo) {
    if (msgNo >= nDialog::MSG_NO_MAX) {
        return -1;
    }
    s32 ret = 0;
    if (sGame::getInstance()->isPlayerEditNow()) {
        msgNo = static_cast<nDialog::MSG_NO>(convReturnMsgNo(msgNo));
    }
    if (!sCommonDialog::getInstance()->createUserMsgDialog(getMsg(msgNo), sCommonDialog::BUTTON_TYPE_OK, this, static_cast<sCommonDialog::MSG_DIALOG_CALLBACK>(&sDialogBase::callbackCommonDialog), 0)) {
        ret = -1;
    }
    return ret;
}

s32 sDialogBase::convReturnMsgNo(s32 msgNo) {
    u32 i = 0;
    do {
        if (i != 6) {
            if (sDialogBase::convReturnMsgNoTbl[i].srcMsgNo == msgNo) {
                return sDialogBase::convReturnMsgNoTbl[i].dstMsgNo;
            }
        } else {
            return msgNo;
        }
        i += 1u;
    } while (i <= 6u);
    return msgNo;
}

const MtDTI& sDialogBase::getDTI() const {
    return sDialogBase::DTI;
}

