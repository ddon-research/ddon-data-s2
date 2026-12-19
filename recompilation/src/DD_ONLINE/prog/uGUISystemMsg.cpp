// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "uGUISystemMsg.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nHuman.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUISystemMsg::getDTI() const {
    return uGUISystemMsg::DTI;
}

void* uGUISystemMsg::operator new(size_t sz, u32 align) {
    return uGUISystemMsg::getAllocator()->memAlloc(sz, align, uGUISystemMsg::DTI.getID());
}

__attribute__((noinline)) uGUISystemMsg::~uGUISystemMsg() {
    DDON_STUB("uGUISystemMsg::~uGUISystemMsg")
    /* stub */
}

bool uGUISystemMsg::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SYSTEM_WINDOW01_GUI"), 129u, 1456915208l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUISystemMsg::setup() {
    DDON_STUB("uGUISystemMsg::setup")
    /* stub */
}

void uGUISystemMsg::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

__attribute__((weak)) void uGUISystemMsg::move() {
    DDON_STUB("uGUISystemMsg::move")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::moveInput() {
    DDON_STUB("uGUISystemMsg::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::moveEvent() {
    DDON_STUB("uGUISystemMsg::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::setSE(nGUIExt::MSG_REASON reason, u32 seId, rSoundRequest* pRes) {
    DDON_STUB("uGUISystemMsg::setSE")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::setText(MT_CTSTR pText, s32 sPage) {
    DDON_STUB("uGUISystemMsg::setText")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::setTextReal(MT_CTSTR pText, s32 sPage) {
    DDON_STUB("uGUISystemMsg::setTextReal")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::addText(MT_CTSTR pText, s32 sPage) {
    DDON_STUB("uGUISystemMsg::addText")
    /* stub */
}

__attribute__((weak)) MT_CTSTR uGUISystemMsg::getText(s32 sPage) {
    DDON_STUB("uGUISystemMsg::getText")
    return {};
}

__attribute__((weak)) void uGUISystemMsg::addPageInfo(MT_CTSTR msg) {
    DDON_STUB("uGUISystemMsg::addPageInfo")
    /* stub */
}

u32 uGUISystemMsg::getFinalPageIdx() {
    return (mArrayPageInfo.mLength == 0) ? mArrayPageInfo.mLength : (mArrayPageInfo.mLength - 1u);
}

__attribute__((weak)) void uGUISystemMsg::setChoiceTitle(MT_CTSTR msg, s32 sPage) {
    DDON_STUB("uGUISystemMsg::setChoiceTitle")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::addChoiceInfo(MT_CTSTR msg, u32 uScheduleId, nHuman::JOB_ENUM job, s32 sPage, bool isDispLv) {
    DDON_STUB("uGUISystemMsg::addChoiceInfo")
    /* stub */
}

void uGUISystemMsg::setChoiceEnable(u32 idx, bool isEnable, s32 sPage) {
    // Approximate from the ELF
    if (sPage > -1) {
        if (sPage < static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 7536))) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 7552)) + (static_cast<unsigned long>(static_cast<unsigned int>(sPage)) * 8)) + 0)) != 0) {
                if (idx < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 7552)) + (static_cast<unsigned long>(static_cast<unsigned int>(sPage)) * 8)) + 0)) + 2320))) {
                    if (static_cast<unsigned int>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 7552)) + (static_cast<unsigned long>(static_cast<unsigned int>(sPage)) * 8)) + 0)) + 2336)) + (static_cast<long>(static_cast<int>(idx)) * 8)) + 0)) + 16)) != static_cast<unsigned int>(isEnable)) {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 7552)) + (static_cast<unsigned long>(static_cast<unsigned int>(sPage)) * 8)) + 0)) + 2336)) + (static_cast<long>(static_cast<int>(idx)) * 8)) + 0)) + 16) = static_cast<unsigned char>(isEnable);
                        mReqUpdateDisp = true;
                    }
                }
            }
        }
    } else {
        if (static_cast<int>(mCurrentPage) > -1) {
            if (static_cast<int>(mCurrentPage) < static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 7536))) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((static_cast<unsigned long>(mCurrentPage) * 8) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 7552))) + 0)) != 0) {
                    if (idx < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((static_cast<unsigned long>(mCurrentPage) * 8) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 7552))) + 0)) + 2320))) {
                        if (static_cast<unsigned int>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((static_cast<unsigned long>(mCurrentPage) * 8) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 7552))) + 0)) + 2336)) + (static_cast<long>(static_cast<int>(idx)) * 8)) + 0)) + 16)) != static_cast<unsigned int>(isEnable)) {
                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((static_cast<unsigned long>(mCurrentPage) * 8) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 7552))) + 0)) + 2336)) + (static_cast<long>(static_cast<int>(idx)) * 8)) + 0)) + 16) = static_cast<unsigned char>(isEnable);
                            mReqUpdateDisp = true;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUISystemMsg::setChoiceErrorMsg(u32 idx, MT_CTSTR pErrorMsg, s32 sPage) {
    DDON_STUB("uGUISystemMsg::setChoiceErrorMsg")
    /* stub */
}

s32 uGUISystemMsg::getChoicePos(s32 sPage) {
    // Approximate from the ELF
    if (sPage > -1) {
        if (sPage < static_cast<int>(mArrayPageInfo.mLength)) {
            if (mArrayPageInfo.mpArray[static_cast<unsigned int>(sPage)] != nullptr) {
                return static_cast<cPageInfo*>(mArrayPageInfo.mpArray[static_cast<unsigned int>(sPage)])->mChoicePos;
            }
        }
    } else {
        if (static_cast<int>(mCurrentPage) > -1) {
            if (static_cast<int>(mCurrentPage) < static_cast<int>(mArrayPageInfo.mLength)) {
                if (mArrayPageInfo.mpArray[mCurrentPage] != nullptr) {
                    return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mArrayPageInfo.mpArray[mCurrentPage]) + 2344));
                }
            }
        }
    }
    return -3;
}

void uGUISystemMsg::setCancelChoicePos(s32 sCancelChoicePos, s32 sPage) {
    // Approximate from the ELF
    if (sPage > -1) {
        if (sPage < static_cast<int>(mArrayPageInfo.mLength)) {
            if (mArrayPageInfo.mpArray[static_cast<unsigned int>(sPage)] != nullptr) {
                static_cast<cPageInfo*>(mArrayPageInfo.mpArray[static_cast<unsigned int>(sPage)])->mCancelChoicePos = sCancelChoicePos;
            }
        }
    } else {
        if (static_cast<int>(mCurrentPage) > -1) {
            if (static_cast<int>(mCurrentPage) < static_cast<int>(mArrayPageInfo.mLength)) {
                if (mArrayPageInfo.mpArray[mCurrentPage] != nullptr) {
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mArrayPageInfo.mpArray[mCurrentPage]) + 2348) = static_cast<unsigned int>(sCancelChoicePos);
                }
            }
        }
    }
}

void uGUISystemMsg::setDefaultChoicePos(s32 sDefaultChoicePos, s32 sPage) {
    // Approximate from the ELF
    if (sPage > -1) {
        if (sPage < static_cast<int>(mArrayPageInfo.mLength)) {
            if (mArrayPageInfo.mpArray[static_cast<unsigned int>(sPage)] != nullptr) {
                static_cast<cPageInfo*>(mArrayPageInfo.mpArray[static_cast<unsigned int>(sPage)])->mDefaultChoicePos = sDefaultChoicePos;
            }
        }
    } else {
        if (static_cast<int>(mCurrentPage) > -1) {
            if (static_cast<int>(mCurrentPage) < static_cast<int>(mArrayPageInfo.mLength)) {
                if (mArrayPageInfo.mpArray[mCurrentPage] != nullptr) {
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mArrayPageInfo.mpArray[mCurrentPage]) + 2352) = static_cast<unsigned int>(sDefaultChoicePos);
                }
            }
        }
    }
}

__attribute__((weak)) void uGUISystemMsg::setMsgAnalyzeWorkText(u32 uIdx, MT_CTSTR pMsg, s32 sPage) {
    DDON_STUB("uGUISystemMsg::setMsgAnalyzeWorkText")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::setMsgAnalyzeWorkText(u32 uIdx, s32 sNum, s32 sPage) {
    DDON_STUB("uGUISystemMsg::setMsgAnalyzeWorkText")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::setMsgAnalyzeWorkChoiceMsg(u32 uIdx, s32 sNum, s32 sChoicePos, s32 sPage) {
    DDON_STUB("uGUISystemMsg::setMsgAnalyzeWorkChoiceMsg")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::setExitFunc(uGUISystemMsg::EXIT_FUNC_TYPE exitFuncType) {
    DDON_STUB("uGUISystemMsg::setExitFunc")
    /* stub */
}

bool uGUISystemMsg::isStop() const {
    return mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUISystemMsg::updateStop);
}

__attribute__((weak)) void uGUISystemMsg::restart() {
    DDON_STUB("uGUISystemMsg::restart")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::updateDisp(bool bInit) {
    DDON_STUB("uGUISystemMsg::updateDisp")
    /* stub */
}

void uGUISystemMsg::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISystemMsg::updateWait);
}

void uGUISystemMsg::updateExit() {
    end();
}

void uGUISystemMsg::updateStop() {
    setFocusForActiveBar(mIsWindowActive);
}

__attribute__((weak)) void uGUISystemMsg::updateWait() {
    DDON_STUB("uGUISystemMsg::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUISystemMsg::createListCtrl() {
    DDON_STUB("uGUISystemMsg::createListCtrl")
    /* stub */
}

u32 uGUISystemMsg::evCtrlListMove(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) u32 uGUISystemMsg::evCtrlListDecide(cControl::Message* msg) {
    DDON_STUB("uGUISystemMsg::evCtrlListDecide")
    return {};
}

u32 uGUISystemMsg::evCtrlListCancel(cControl::Message* msg) {
    if (!mIsCancelChoiseOff) {
        if (mArrayPageInfo.mLength > 1u) {
            if (mMode == 0) {
                return evCtrlListDecide(msg);
            }
        } else {
            if (mIsUserSE) {
                if (msg != nullptr) {
                    msg->changeSE = 0;
                }
                if (mReserveSEList.elems[5].seID != 0xFFFFFFFFu) {
                    if (mReserveSEList.elems[5].sound.mpRes != nullptr) {
                        mReserveSEList.elems[5].sound.play(mReserveSEList.elems[5].seID);
                    } else {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, mReserveSEList.elems[5].seID);
                    }
                }
            }
            setInputEvent(66u);
        }
    }
    return 0;
}

void uGUISystemMsg::setPointerPriority(u32 uPrio) {
    // Approximate from the ELF
    if (uPrio == 11) {
        if ((mErrType - 1u) > 1u) {
            u32 t0 = getBasePointerPriority();
            if (mMode == 2) {
                (&mBtnY)->setPosPointerReqAuto(true, t0);
                (&mBtnN)->setPosPointerReqAuto(true, t0);
            } else {
                if (mMode == 1) {
                    mScrollList.mIsAutoDispPointer = true;
                    mScrollList.mPointerPrio = t0;
                }
            }
        } else {
            if (mMode == 2) {
                (&mBtnY)->setPosPointerReqAuto(true, 0u);
                (&mBtnN)->setPosPointerReqAuto(true, 0u);
            } else {
                if (mMode == 1) {
                    mScrollList.mIsAutoDispPointer = true;
                    mScrollList.mPointerPrio = 0;
                }
            }
        }
    } else {
        if (mMode == 2) {
            (&mBtnY)->setPosPointerReqAuto(true, uPrio);
            (&mBtnN)->setPosPointerReqAuto(true, uPrio);
        } else {
            if (mMode == 1) {
                mScrollList.mIsAutoDispPointer = true;
                mScrollList.mPointerPrio = uPrio;
            }
        }
    }
}

__attribute__((weak)) void uGUISystemMsg::callDecideSe() {
    DDON_STUB("uGUISystemMsg::callDecideSe")
    /* stub */
}

void uGUISystemMsg::setFocusForActiveBar(bool IsActive) {
    if (mActiveBarObjects.elems[0] != nullptr) {
        mActiveBarObjects.elems[0]->cGUIObject::setVisible(IsActive);
    }
    if (mActiveBarObjects.elems[1] != nullptr) {
        mActiveBarObjects.elems[1]->cGUIObject::setVisible(IsActive);
    }
    if (mActiveBarObjects.elems[2] == nullptr) {
        return;
    }
    mActiveBarObjects.elems[2]->cGUIObject::setVisible(IsActive);
}

bool uGUISystemMsg::evCtrlScrollList(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (static_cast<unsigned int>(msg->current) < mScrollList.mInfoArray.mLength) {
                if (mScrollList.mInfoArray.mpArray[msg->current] != nullptr) {
                    if (static_cast<cScrollListInfoBase*>(mScrollList.mInfoArray.mpArray[msg->current])->mIsDisable) {
                        msg->changeSE = 20;
                        setInputEvent(13u);
                        if (msg->pData != nullptr) {
                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(msg->pData) + 656) = 1;
                        }
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

__attribute__((weak)) void uGUISystemMsg::initScrollList() {
    DDON_STUB("uGUISystemMsg::initScrollList")
    /* stub */
}

__attribute__((weak)) u32 uGUISystemMsg::updateScrollList() {
    DDON_STUB("uGUISystemMsg::updateScrollList")
    return {};
}

__attribute__((weak)) void uGUISystemMsg::showScrollListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUISystemMsg::showScrollListItem")
    /* stub */
}

void uGUISystemMsg::hideScrollListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    const u32 disp_index = mScrollList.getDispIndex(pItemBase);
    if (mpInstNullChoice[disp_index] == nullptr) {
        return;
    }
    mpInstNullChoice[disp_index]->cGUIInstance::setVisible(false);
}

inline uGUISystemMsg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISystemMsg::MyDTI uGUISystemMsg::DTI("uGUISystemMsg", &::uGUIBase::DTI, 10608ul, 0u, 0u);

MtObject* uGUISystemMsg::MyDTI::newInstance() const {
    return new (16u) uGUISystemMsg(0u, 0u, false);
}

const MtDTI& uGUISystemMsg::cPageInfo::getDTI() const {
    return uGUISystemMsg::cPageInfo::DTI;
}

__attribute__((noinline)) uGUISystemMsg::cPageInfo::~cPageInfo() {
    DDON_STUB("uGUISystemMsg::cPageInfo::~cPageInfo")
    /* stub */
}

void uGUISystemMsg::cPageInfo::initChoicePos() {
    mChoicePos = -1;
    mCancelChoicePos = -2;
    mDefaultChoicePos = 0;
}

inline uGUISystemMsg::cPageInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISystemMsg::cPageInfo::MyDTI uGUISystemMsg::cPageInfo::DTI("uGUISystemMsg::cPageInfo", &::MtObject::DTI, 2696ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUISystemMsg::cPageInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUISystemMsg::cPageInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUISystemMsg::cChoiceInfo::getDTI() const {
    return uGUISystemMsg::cChoiceInfo::DTI;
}

uGUISystemMsg::cChoiceInfo::~cChoiceInfo() {
    DDON_STUB("uGUISystemMsg::cChoiceInfo::~cChoiceInfo")
    /* stub */
}

inline uGUISystemMsg::cChoiceInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISystemMsg::cChoiceInfo::MyDTI uGUISystemMsg::cChoiceInfo::DTI("uGUISystemMsg::cChoiceInfo", &::MtObject::DTI, 584ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUISystemMsg::cChoiceInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUISystemMsg::cChoiceInfo::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<uGUISystemMsg::cChoiceInfo>::~MtTypedArray();

template MtTypedArray<uGUISystemMsg::cPageInfo>::~MtTypedArray();

