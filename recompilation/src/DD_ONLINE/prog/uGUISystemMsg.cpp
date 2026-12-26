// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "../../generated/shared/nSound.constants.h"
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

void uGUISystemMsg::move() {
    uGUIBase::cVerticalList* const ctrl_scroll_list = mScrollList.getCtrl();
    if (mIsReserveSEUpdate && (mpCtrl != nullptr || mpCtrlYoN != nullptr || ctrl_scroll_list != nullptr)) {
        mIsReserveSEUpdate = false;
        for (u32 i = 0; i < 50; i++) {
            if (mReserveSEList[i].seID != 0xffffffff) {
                if (mpCtrl != nullptr) {
                    mpCtrl->setPresetSE(i, 0);
                }
                if (mpCtrlYoN != nullptr) {
                    mpCtrlYoN->setPresetSE(i, 0);
                }
                if (ctrl_scroll_list != nullptr) {
                    ctrl_scroll_list->setPresetSE(i, 0);
                }
            }
        }
    }
    uGUIBase::move();
}

void uGUISystemMsg::moveInput() {
    if ((static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF & sGUIExt::MENUIF_SCM) != 0) {
        return;
    }
    if (mSkipType != 0) {
        return;
    }
    switch (mMode) {
        case 2:
            if (mpCtrlYoN != nullptr) {
                mpCtrlYoN->execute();
            }
            break;
        case 1:
            mScrollList.executeCtrl();
            break;
    }
    if (mpCtrl != nullptr) {
        mpCtrl->execute();
    }
}

__attribute__((weak)) void uGUISystemMsg::moveEvent() {
    DDON_STUB("uGUISystemMsg::moveEvent")
    /* stub */
}

void uGUISystemMsg::setSE(nGUIExt::MSG_REASON reason, u32 seId, rSoundRequest* pRes) {
    mIsReserveSEUpdate = true;
    mIsUserSE = true;
    mReserveSEList.elems[(static_cast<unsigned int>(reason) <= 49) ? reason : nGUIExt::BTN_START].seID = seId;
    if (mReserveSEList.elems[(static_cast<unsigned int>(reason) <= 49) ? reason : nGUIExt::BTN_START].sound.mpRes != nullptr) {
        mReserveSEList.elems[(static_cast<unsigned int>(reason) <= 49) ? reason : nGUIExt::BTN_START].sound.mpRes->release();
        mReserveSEList.elems[(static_cast<unsigned int>(reason) <= 49) ? reason : nGUIExt::BTN_START].sound.mpRes = nullptr;
    }
    mReserveSEList.elems[(static_cast<unsigned int>(reason) <= 49) ? reason : nGUIExt::BTN_START].sound.mpRes = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

void uGUISystemMsg::setText(MT_CTSTR pText, s32 sPage) {
    if (sPage > -1) {
        if (sPage < static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 7536))) {
            cPageInfo* pPage = reinterpret_cast<cPageInfo*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 7552)) + (static_cast<unsigned long>(static_cast<unsigned int>(sPage)) * 8)) + 0));
            if (pPage != nullptr) {
                memset(static_cast<void*>(&pPage->mText[0]), 0, 2048ul);
                if (pText != nullptr) {
                    if ((*pText) != '\0') {
                        if (strlen(pText) <= 0x7FEul) {
                            strncpy(&pPage->mText[0], pText, 2047ul);
                        }
                    }
                }
            }
        }
    } else {
        if (static_cast<int>(mCurrentPage) > -1) {
            if (static_cast<int>(mCurrentPage) < static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 7536))) {
                cPageInfo* pPage = reinterpret_cast<cPageInfo*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((static_cast<unsigned long>(mCurrentPage) * 8) + (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 7552))) + 0));
                if (pPage != nullptr) {
                    memset(static_cast<void*>(&pPage->mText[0]), 0, 2048ul);
                    if (pText != nullptr) {
                        if ((*pText) != '\0') {
                            if (strlen(pText) <= 0x7FEul) {
                                strncpy(&pPage->mText[0], pText, 2047ul);
                            }
                        }
                    }
                }
            }
        }
    }
}

void uGUISystemMsg::setTextReal(MT_CTSTR pText, s32 sPage) {
    s32 v2_1;
    if (sPage > -1) {
        if (sPage >= static_cast<int>(mArrayPageInfo.mLength)) {
            mReqUpdateDisp = true;
            return;
        } else {
            v2_1 = sPage;
        }
    } else {
        u32 v1_1 = mCurrentPage;
        if (static_cast<int>(v1_1) <= -1) {
            mReqUpdateDisp = true;
            return;
        } else {
            if (static_cast<int>(v1_1) >= static_cast<int>(mArrayPageInfo.mLength)) {
                mReqUpdateDisp = true;
                return;
            } else {
                v2_1 = v1_1;
            }
        }
    }
    MtObject* t0 = mArrayPageInfo.mpArray[static_cast<unsigned int>(v2_1)];
    if (t0 != nullptr) {
        memset(static_cast<void*>(&static_cast<cPageInfo*>(t0)->mText[0]), 0, 2048ul);
        if (pText != nullptr) {
            if ((*pText) != '\0') {
                if (strlen(pText) <= 0x7FEul) {
                    strncpy(&static_cast<cPageInfo*>(t0)->mText[0], pText, 2047ul);
                }
            }
        }
    }
    mReqUpdateDisp = true;
}

void uGUISystemMsg::addText(MT_CTSTR pText, s32 sPage) {
    s32 v2_1;
    if (sPage > -1) {
        if (sPage >= static_cast<int>(mArrayPageInfo.mLength)) {
            return;
        } else {
            v2_1 = sPage;
        }
    } else {
        u32 v1_1 = mCurrentPage;
        if (static_cast<int>(v1_1) <= -1) {
            return;
        } else {
            if (static_cast<int>(v1_1) >= static_cast<int>(mArrayPageInfo.mLength)) {
                return;
            } else {
                v2_1 = v1_1;
            }
        }
    }
    MtObject* t0 = mArrayPageInfo.mpArray[static_cast<unsigned int>(v2_1)];
    if (t0 == nullptr) {
        return;
    }
    size_t t1 = strlen(pText);
    if (static_cast<unsigned int>(t1) == 0) {
        return;
    }
    cPageInfo* pPage = static_cast<cPageInfo*>(t0);
    if ((strlen(&pPage->mText[0]) + static_cast<unsigned int>(t1)) <= 0x7FEul) {
        strncat(&pPage->mText[0], pText, static_cast<unsigned int>(t1));
        return;
    }
}

MT_CTSTR uGUISystemMsg::getText(s32 sPage) {
    s32 v2_1;
    if (sPage > -1) {
        if (sPage >= static_cast<int>(mArrayPageInfo.mLength)) {
            return nullptr;
        } else {
            v2_1 = sPage;
        }
    } else {
        u32 v1_1 = mCurrentPage;
        if (static_cast<int>(v1_1) <= -1) {
            return nullptr;
        } else {
            if (static_cast<int>(v1_1) >= static_cast<int>(mArrayPageInfo.mLength)) {
                return nullptr;
            } else {
                v2_1 = v1_1;
            }
        }
    }
    return (mArrayPageInfo.mpArray[static_cast<unsigned int>(v2_1)] == nullptr) ? static_cast<char*>(nullptr) : (&static_cast<cPageInfo*>(mArrayPageInfo.mpArray[static_cast<unsigned int>(v2_1)])->mText[0]);
}

__attribute__((weak)) void uGUISystemMsg::addPageInfo(MT_CTSTR msg) {
    DDON_STUB("uGUISystemMsg::addPageInfo")
    /* stub */
}

u32 uGUISystemMsg::getFinalPageIdx() {
    return (mArrayPageInfo.mLength == 0) ? mArrayPageInfo.mLength : (mArrayPageInfo.mLength - 1u);
}

void uGUISystemMsg::setChoiceTitle(MT_CTSTR msg, s32 sPage) {
    sPage = getEnablePage(sPage);
    if (sPage < 0) {
        return;
    }
    cPageInfo* const pPage = mArrayPageInfo.at(sPage);
    if (pPage == nullptr) {
        return;
    }
    snprintf(pPage->mChoiceTitle, sizeof(pPage->mChoiceTitle) - 1, msg);
}

__attribute__((weak)) void uGUISystemMsg::addChoiceInfo(MT_CTSTR msg, u32 uScheduleId, nHuman::JOB_ENUM job, s32 sPage, bool isDispLv) {
    DDON_STUB("uGUISystemMsg::addChoiceInfo")
    /* stub */
}

void uGUISystemMsg::setChoiceEnable(u32 idx, bool isEnable, s32 sPage) {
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

void uGUISystemMsg::setChoiceErrorMsg(u32 idx, MT_CTSTR pErrorMsg, s32 sPage) {
    sPage = getEnablePage(sPage);
    if (sPage < 0) {
        return;
    }
    cPageInfo* const pPage = mArrayPageInfo.at(sPage);
    if (pPage == nullptr) {
        return;
    }
    if (idx >= pPage->mArrayChoiceInfo.length()) {
        return;
    }
    pPage->mArrayChoiceInfo[idx]->setErrorMsg(pErrorMsg);
}

s32 uGUISystemMsg::getChoicePos(s32 sPage) {
    if (sPage > -1) {
        if (sPage < static_cast<int>(mArrayPageInfo.mLength)) {
            cPageInfo* pPage = static_cast<cPageInfo*>(mArrayPageInfo.mpArray[static_cast<unsigned int>(sPage)]);
            if (pPage != nullptr) {
                return pPage->mChoicePos;
            } else {
                return -3;
            }
        } else {
            return -3;
        }
    } else {
        if (static_cast<int>(mCurrentPage) > -1) {
            if (static_cast<int>(mCurrentPage) < static_cast<int>(mArrayPageInfo.mLength)) {
                cPageInfo* pPage = static_cast<cPageInfo*>(mArrayPageInfo.mpArray[mCurrentPage]);
                if (pPage != nullptr) {
                    return pPage->mChoicePos;
                } else {
                    return -3;
                }
            } else {
                return -3;
            }
        } else {
            return -3;
        }
    }
}

void uGUISystemMsg::setCancelChoicePos(s32 sCancelChoicePos, s32 sPage) {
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
    if (sPage > -1) {
        if (sPage < static_cast<int>(mArrayPageInfo.mLength)) {
            cPageInfo* pPage = static_cast<cPageInfo*>(mArrayPageInfo.mpArray[static_cast<unsigned int>(sPage)]);
            if (pPage != nullptr) {
                pPage->mDefaultChoicePos = sDefaultChoicePos;
            }
        }
    } else {
        if (static_cast<int>(mCurrentPage) > -1) {
            if (static_cast<int>(mCurrentPage) < static_cast<int>(mArrayPageInfo.mLength)) {
                cPageInfo* pPage = static_cast<cPageInfo*>(mArrayPageInfo.mpArray[mCurrentPage]);
                if (pPage != nullptr) {
                    pPage->mDefaultChoicePos = sDefaultChoicePos;
                }
            }
        }
    }
}

void uGUISystemMsg::setMsgAnalyzeWorkText(u32 uIdx, MT_CTSTR pMsg, s32 sPage) {
    if (sPage > -1) {
        if (sPage < static_cast<int>(mArrayPageInfo.mLength)) {
            cPageInfo* pPage = static_cast<cPageInfo*>(mArrayPageInfo.mpArray[static_cast<unsigned int>(sPage)]);
            if (pPage != nullptr) {
                pPage->mMAWText.setMsgAnalyzerWork(uIdx, pMsg);
            }
        }
    } else {
        if (static_cast<int>(mCurrentPage) > -1) {
            if (static_cast<int>(mCurrentPage) < static_cast<int>(mArrayPageInfo.mLength)) {
                cPageInfo* pPage = static_cast<cPageInfo*>(mArrayPageInfo.mpArray[mCurrentPage]);
                if (pPage != nullptr) {
                    pPage->mMAWText.setMsgAnalyzerWork(uIdx, pMsg);
                }
            }
        }
    }
}

void uGUISystemMsg::setMsgAnalyzeWorkText(u32 uIdx, s32 sNum, s32 sPage) {
    if (sPage > -1) {
        if (sPage < static_cast<int>(mArrayPageInfo.mLength)) {
            cPageInfo* pPage = static_cast<cPageInfo*>(mArrayPageInfo.mpArray[static_cast<unsigned int>(sPage)]);
            if (pPage != nullptr) {
                pPage->mMAWText.setMsgAnalyzerWork(uIdx, sNum);
            }
        }
    } else {
        if (static_cast<int>(mCurrentPage) > -1) {
            if (static_cast<int>(mCurrentPage) < static_cast<int>(mArrayPageInfo.mLength)) {
                cPageInfo* pPage = static_cast<cPageInfo*>(mArrayPageInfo.mpArray[mCurrentPage]);
                if (pPage != nullptr) {
                    pPage->mMAWText.setMsgAnalyzerWork(uIdx, sNum);
                }
            }
        }
    }
}

void uGUISystemMsg::setMsgAnalyzeWorkChoiceMsg(u32 uIdx, s32 sNum, s32 sChoicePos, s32 sPage) {
    sPage = getEnablePage(sPage);
    if (sPage < 0) {
        return;
    }
    cPageInfo* const pPage = mArrayPageInfo.at(sPage);
    if (pPage == nullptr) {
        return;
    }
    if (sChoicePos < 0) {
        sChoicePos = getListCtrl() != nullptr ? getListCtrl()->getCurrentPos() : 0;
    }
    if (sChoicePos < 0) {
        return;
    }
    if (sChoicePos >= static_cast<s32>(pPage->mArrayChoiceInfo.length())) {
        return;
    }
    pPage->mArrayChoiceInfo[sChoicePos]->mMAWMsg.setMsgAnalyzerWork(uIdx, sNum);
}

void uGUISystemMsg::setExitFunc(uGUISystemMsg::EXIT_FUNC_TYPE exitFuncType) {
    mpExitFunc = (exitFuncType == EXIT_FUNC_STOP) ? static_cast<void(uGUIBase::*)()>(&::uGUISystemMsg::updateStop) : static_cast<void(uGUIBase::*)()>(&::uGUISystemMsg::updateExit);
}

bool uGUISystemMsg::isStop() const {
    return mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUISystemMsg::updateStop);
}

void uGUISystemMsg::restart() {
    if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUISystemMsg::updateStop))) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISystemMsg::updateInit);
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

void uGUISystemMsg::updateWait() {
    setFocusForActiveBar(mIsWindowActive);
    if (mReqUpdateDisp) {
        updateDisp(false);
        mReqUpdateDisp = false;
    }
    (&mBtnY)->update();
    (&mBtnN)->update();
    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
    mScrollList.uGUIBase::cScrollList::update(getDeltaTime());
    if ((mSkipType - 1u) <= 1u) {
        mCntSkip = mCntSkip + (sMain::getInstance()->mDeltaTime / sMain::getInstance()->mFps);
        if (mCntSkipChk >= 0.0f) {
            if (mCntSkip >= mCntSkipChk) {
                if (mCntSkip >= mCntSkipRevChk) {
                    mCntSkip = 0.0f;
                    if (mSkipType == 2) {
                        mSkipType = 0;
                        mReqUpdateDisp = true;
                    } else {
                        callDecideSe();
                        u32 v1_0 = mArrayPageInfo.mLength;
                        u32 v1_1 = mCurrentPage;
                        if (v1_1 < v1_0) {
                            MtObject* v1_5 = mArrayPageInfo.mpArray[v1_1];
                            if (v1_5 != nullptr) {
                                u32 v1_3 = mMode;
                                cControl* v1_4;
                                if (v1_3 == 2) {
                                    v1_4 = mpCtrlYoN;
                                } else {
                                    if (v1_3 == 1) {
                                        v1_4 = mScrollList.getCtrl();
                                    } else {
                                        v1_4 = mpCtrl;
                                    }
                                }
                                s32 v3_2;
                                if (v1_4 == nullptr) {
                                    v3_2 = 0;
                                } else {
                                    cControl* v2_2;
                                    if (v1_3 == 2) {
                                        v2_2 = mpCtrlYoN;
                                    } else {
                                        if (v1_3 == 1) {
                                            v2_2 = mScrollList.getCtrl();
                                        } else {
                                            v2_2 = mpCtrl;
                                        }
                                    }
                                    v3_2 = v2_2->getCurrentPos();
                                }
                                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_5) + 2344) = static_cast<unsigned int>(v3_2);
                            }
                        }
                        mCurrentPage = v1_1 + 1u;
                        if ((v1_1 + 1u) < v1_0) {
                            updateDisp(true);
                            return;
                        }
                        mCurrentPage = v1_0 - 1u;
                        if (mpExitFunc != static_cast<void(uGUIBase::*)()>(0)) {
                            mpCurrentFunc = mpExitFunc;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUISystemMsg::createListCtrl() {
    DDON_STUB("uGUISystemMsg::createListCtrl")
    /* stub */
}

u32 uGUISystemMsg::evCtrlListMove(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUISystemMsg::evCtrlListDecide(cControl::Message* msg) {
    if (mCurrentPage < mArrayPageInfo.length()) {
        cPageInfo* const pPage = mArrayPageInfo.at(mCurrentPage);
        if (pPage != nullptr) {
            cControl* const pControl = getListCtrl();
            const s32 choicePos = pControl != nullptr ? pControl->getCurrentPos() : 0;
            if (static_cast<s32>(pPage->mArrayChoiceInfo.length()) > choicePos) {
                cChoiceInfo* const choice_info = pPage->mArrayChoiceInfo[choicePos];
                if (choice_info == nullptr || !choice_info->mIsEnable) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(choice_info->getErrorMsg(), 1, nullptr, nullptr, 0, 0, true);
                    if (choicePos != (pControl != nullptr ? pControl->getOldPos() : 0)) {
                        setInputEvent(INPUTEVENT_LIST_MOVE);
                        msg->changeSE = 20;
                    }
                    return 0;
                }
            }
        }
        if (msg != nullptr) {
            msg->changeSE = 0;
        }
        callDecideSe();
        setInputEvent(INPUTEVENT_DECIDE);
    }
    return 0;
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

void uGUISystemMsg::callDecideSe() {
    cControl* v0_1;
    if (mMode == 2) {
        v0_1 = mpCtrlYoN;
    } else {
        if (mMode == 1) {
            v0_1 = mScrollList.getCtrl();
        } else {
            v0_1 = mpCtrl;
        }
    }
    s32 v1_0;
    if (v0_1 == nullptr) {
        v1_0 = 0;
    } else {
        v1_0 = v0_1->getCurrentPos();
    }
    MtObject* * v4_2 = mArrayPageInfo.mpArray;
    MtObject* v4_1 = v4_2[mCurrentPage];
    u32 v3_0;
    if (mIsUserSE) {
        if (v4_1 != nullptr) {
            cPageInfo* pPage = static_cast<cPageInfo*>(v4_1);
            if (pPage->mCancelChoicePos == v1_0) {
                if (mReserveSEList.elems[5].seID != 0xFFFFFFFFu) {
                    if (mReserveSEList.elems[5].sound.mpRes != nullptr) {
                        mReserveSEList.elems[5].sound.play(mReserveSEList.elems[5].seID);
                        return;
                    } else {
                        v3_0 = mReserveSEList.elems[5].seID;
                        goto region_c5da29;
                    }
                } else {
                    return;
                }
            }
        }
    } else {
        cControl* pControl = mpCtrl;
        if (pControl != nullptr) {
            if (v4_1 != nullptr) {
                cPageInfo* pPage = static_cast<cPageInfo*>(v4_1);
                if (pPage->mCancelChoicePos == v1_0) {
                    pControl->reqPresetSE(nGUIExt::TRG_CANCEL);
                    return;
                }
            }
            pControl->reqPresetSE(nGUIExt::TRG_DECIDE);
            return;
        } else {
            return;
        }
    }
    if (mReserveSEList.elems[4].seID != 0xFFFFFFFFu) {
        if (mReserveSEList.elems[4].sound.mpRes != nullptr) {
            mReserveSEList.elems[4].sound.play(mReserveSEList.elems[4].seID);
            return;
        } else {
            v3_0 = mReserveSEList.elems[4].seID;
        }
    } else {
        return;
    }
    region_c5da29:;
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, v3_0);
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
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (static_cast<unsigned int>(msg->current) < mScrollList.mInfoArray.mLength) {
                if (mScrollList.mInfoArray.getBuffer()[msg->current] != nullptr) {
                    if (static_cast<cScrollListInfoBase*>(mScrollList.mInfoArray.getBuffer()[msg->current])->mIsDisable) {
                        msg->changeSE = 20;
                        setInputEvent(13u);
                        cScrollList* const scroll_list = static_cast<cScrollList*>(msg->pData);
                        if (scroll_list != nullptr) {
                            scroll_list->mIsInputEvent = true;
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

void uGUISystemMsg::showScrollListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    cPageInfo* const page_info = static_cast<cPageInfo*>(mArrayPageInfo.mpArray[mCurrentPage]);
    if (page_info == nullptr) {
        return;
    }
    MtObject* t0 = page_info->mArrayChoiceInfo.getBuffer()[static_cast<int>(index)];
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = pInfoBase->mTopPos;
    const u32 disp_index = mScrollList.getDispIndex(pItemBase);
    cGUIInstNull* const inst_null = mpInstNullChoice[disp_index];
    if (inst_null != nullptr) {
        inst_null->setPositionY(t1);
        inst_null->setVisible(true);
    }
    static_cast<cChoiceInfo*>(t0)->mMAWMsg.setObjectMessage(static_cast<uGUIBase*>(this), static_cast<cGUIObject*>(mpObjMsgChoiceInfo[disp_index]), &static_cast<cChoiceInfo*>(t0)->mMsg[0], 0u, false);
    cChoiceInfo* const choice_Info = static_cast<cChoiceInfo*>(t0);
    mIconQuest[disp_index].setSdlId(choice_Info->mSdlId, 1u, static_cast<nQuest::cQuestMarker*>(nullptr));
    mIconQuest[disp_index].setSize(uGUIBase::cReferenceUIIconQuest::SIZE_SMALL);
    if (mIconQuest[disp_index].mpInstance == nullptr) {
        return;
    }
    mIconQuest[disp_index].mpInstance->setPositionY(t1 + 12.0f);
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

uGUISystemMsg::cPageInfo::~cPageInfo() {
    mArrayChoiceInfo.deleteAll(true);
}

void uGUISystemMsg::cPageInfo::initChoicePos() {
    mChoicePos = -1;
    mCancelChoicePos = -2;
    mDefaultChoicePos = 0;
}

inline uGUISystemMsg::cPageInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISystemMsg::cPageInfo::MyDTI uGUISystemMsg::cPageInfo::DTI("uGUISystemMsg::cPageInfo", &::MtObject::DTI, 2696ul, 0u, 0u);

MtObject* uGUISystemMsg::cPageInfo::MyDTI::newInstance() const {
    return new (16u) cPageInfo;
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

MtObject* uGUISystemMsg::cChoiceInfo::MyDTI::newInstance() const {
    return new (16u) cChoiceInfo;
}

template MtTypedArray<uGUISystemMsg::cChoiceInfo>::~MtTypedArray();

template MtTypedArray<uGUISystemMsg::cPageInfo>::~MtTypedArray();

