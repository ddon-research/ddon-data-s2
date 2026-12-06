// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUICaplinkProfileEdit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContext.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkImageSelect.h"
#include "uGUICaplinkMailNotice.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkTag.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICaplinkProfileEdit::getDTI() const {
    return uGUICaplinkProfileEdit::DTI;
}

void* uGUICaplinkProfileEdit::operator new(size_t sz, u32 align) {
    return uGUICaplinkProfileEdit::getAllocator()->memAlloc(sz, align, uGUICaplinkProfileEdit::DTI.getID());
}

__attribute__((noinline)) uGUICaplinkProfileEdit::~uGUICaplinkProfileEdit() {
    // Approximate from the ELF
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkProfileEdit::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkProfileEdit::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_SETTING_GUI"), 129u, 1430136508l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

__attribute__((weak)) void uGUICaplinkProfileEdit::setup() {
    DDON_STUB("uGUICaplinkProfileEdit::setup")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkProfileEdit::kill() {
    if (uGUIBase* t1 = mpSysMsg) {
        t1->*(&uGUICaplinkProfileEdit::mEndType) = ENDTYPE_KILL;
        *reinterpret_cast<decltype(&uGUIBase::forceExitFunc)*>(reinterpret_cast<u8*>(t1) + 0x6a8) = &uGUIBase::forceExitFunc;
        u32& t2 = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<cUnit*>(t1)) + 0x10);
        const u32 t3 = t2;
        const u32 t4 = t3 & (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | 7u);
        t2 = t3 & ~(cUnit::UATTR_DRAW << 10);
        if (t4 == (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | cUnit::BEFLAG_MOVE)) {
            t1->callbackChangeVisibleTrueToFalse();
        }
    }
    mpSysMsg = nullptr;
    
    if (uGUIBase* t1 = mpImgSlct) {
        t1->*(&uGUICaplinkProfileEdit::mEndType) = ENDTYPE_KILL;
        *reinterpret_cast<decltype(&uGUIBase::forceExitFunc)*>(reinterpret_cast<u8*>(t1) + 0x6a8) = &uGUIBase::forceExitFunc;
        u32& t2 = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<cUnit*>(t1)) + 0x10);
        const u32 t3 = t2;
        const u32 t4 = t3 & (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | 7u);
        t2 = t3 & ~(cUnit::UATTR_DRAW << 10);
        if (t4 == (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | cUnit::BEFLAG_MOVE)) {
            t1->callbackChangeVisibleTrueToFalse();
        }
    }
    mpImgSlct = nullptr;
    
    if (uGUIBase* t1 = mpTagEdit) {
        t1->*(&uGUICaplinkProfileEdit::mEndType) = ENDTYPE_KILL;
        *reinterpret_cast<decltype(&uGUIBase::forceExitFunc)*>(reinterpret_cast<u8*>(t1) + 0x6a8) = &uGUIBase::forceExitFunc;
        u32& t2 = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<cUnit*>(t1)) + 0x10);
        const u32 t3 = t2;
        const u32 t4 = t3 & (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | 7u);
        t2 = t3 & ~(cUnit::UATTR_DRAW << 10);
        if (t4 == (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | cUnit::BEFLAG_MOVE)) {
            t1->callbackChangeVisibleTrueToFalse();
        }
    }
    mpTagEdit = nullptr;
    
    if (uGUIBase* t1 = mpMailNotice) {
        t1->*(&uGUICaplinkProfileEdit::mEndType) = ENDTYPE_KILL;
        *reinterpret_cast<decltype(&uGUIBase::forceExitFunc)*>(reinterpret_cast<u8*>(t1) + 0x6a8) = &uGUIBase::forceExitFunc;
        u32& t2 = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(static_cast<cUnit*>(t1)) + 0x10);
        const u32 t3 = t2;
        const u32 t4 = t3 & (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | 7u);
        t2 = t3 & ~(cUnit::UATTR_DRAW << 10);
        if (t4 == (((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | cUnit::BEFLAG_MOVE)) {
            t1->callbackChangeVisibleTrueToFalse();
        }
    }
    mpMailNotice = nullptr;
    
    uGUIBase::kill();
}

void uGUICaplinkProfileEdit::move() {
    this->uGUIBase::move();
}

void uGUICaplinkProfileEdit::updatePtr() {
    if (mpSysMsg != nullptr) {
        if (!mpSysMsg->isEnable()) {
            mpSysMsg = nullptr;
        }
    }
    if (mpImgSlct != nullptr) {
        if (!mpImgSlct->isEnable()) {
            mpImgSlct = nullptr;
        }
    }
    if (mpTagEdit != nullptr) {
        if (!mpTagEdit->isEnable()) {
            mpTagEdit = nullptr;
        }
    }
    if (mpMailNotice != nullptr) {
        if (!mpMailNotice->isEnable()) {
            mpMailNotice = nullptr;
        }
    }
}

void uGUICaplinkProfileEdit::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

__attribute__((weak)) void uGUICaplinkProfileEdit::initContent(cGUIInstance* pNull, const u32 instIdx, const u32 objIdx, uGUICaplinkProfileEdit::cContentItemBase(&Item)[3]) {
    DDON_STUB("uGUICaplinkProfileEdit::initContent")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkProfileEdit::initContent(cGUIInstance* pNull, const u32 instIdx, const u32 objIdx, uGUICaplinkProfileEdit::cBtnContent(&Item)[2]) {
    DDON_STUB("uGUICaplinkProfileEdit::initContent")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkProfileEdit::initContent(cGUIInstance* pNull, const u32 instIdx, const u32 objIdx, uGUICaplinkProfileEdit::cPulldownContent(&Item)[6]) {
    DDON_STUB("uGUICaplinkProfileEdit::initContent")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkProfileEdit::setupContent() {
    DDON_STUB("uGUICaplinkProfileEdit::setupContent")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkProfileEdit::setupContentSub(MT_CTSTR pName, s32& top_pos, s32& list_pos, u8 kind, u32 kind_index) {
    DDON_STUB("uGUICaplinkProfileEdit::setupContentSub")
    /* stub */
}

void uGUICaplinkProfileEdit::updateScrollListDisp(uGUIBase::cScrollListItemBase* pListItem, uGUIBase::cScrollListInfoBase* pListInfo, u32 index) {
    if (pListInfo == nullptr) {
        return;
    }
    cListInfo* pInfo = static_cast<cListInfo*>(pListInfo);
    if (pInfo->mKind != 2) {
        if (pInfo->mKind == 1) {
            if (pListItem != nullptr) {
                cPulldownContent* pItem = static_cast<cPulldownContent*>(pListItem);
                setObjectMessage(static_cast<cGUIObject*>(pItem->::uGUICaplinkProfileEdit::cContentItemBase::mpObjMsg), pInfo->mpName, 0u, false);
                if (pListItem->mpInstBase != nullptr) {
                    pListItem->mpInstBase->setPositionY(pListInfo->mBottomPos - static_cast<float>(mDetail.mVarList));
                }
            }
        } else {
            if (pInfo->mKind == 0) {
                if (pListItem != nullptr) {
                    cContentItemBase* pItem = static_cast<cContentItemBase*>(pListItem);
                    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), pInfo->mpName, 0u, false);
                }
            }
        }
    } else {
        if (pListItem != nullptr) {
            cPulldownContent* pItem = static_cast<cPulldownContent*>(pListItem);
            setObjectMessage(static_cast<cGUIObject*>(pItem->::uGUICaplinkProfileEdit::cContentItemBase::mpObjMsg), pInfo->mpName, 0u, false);
            if (pListItem->mpInstBase != nullptr) {
                pListItem->mpInstBase->setPositionY(pListInfo->mBottomPos - static_cast<float>(mDetail.mVarList));
            }
        }
    }
}

__attribute__((weak)) void uGUICaplinkProfileEdit::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

__attribute__((weak)) void uGUICaplinkProfileEdit::init() {
    DDON_STUB("uGUICaplinkProfileEdit::init")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkProfileEdit::createDlg(u32 type) {
    if (type != DLG_SAVE) {
        return;
    }
    
    if (mpSysMsg != nullptr) {
        mpSysMsg->*&uGUICaplinkProfileEdit::mEndType = ENDTYPE_KILL;
        (mpSysMsg->*&uGUICaplinkProfileEdit::end)();
    }
    mpSysMsg = nullptr;
    
    mpSysMsg = new (16u) uGUISystemMsg(uGUISystemMsg::ERRTYPE_NONE, 0u, false);
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(mpSysMsg) + 0x1d64) = uGUISystemMsg::MODE_YON;
    
    mpSysMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                         // workaround
                         *reinterpret_cast<rGUIMessage* const*>(reinterpret_cast<const u8*>(this) + 0x810),
                         208u), -1);
    
    mpSysMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                               static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u),
                           0u, static_cast<nHuman::JOB_ENUM>(255u), -1, true);
    mpSysMsg->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                               static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u),
                           0u, static_cast<nHuman::JOB_ENUM>(255u), -1, true);
    mpSysMsg->setDefaultChoicePos(uGUISystemMsg::INSTYON_YES, -1);
    mpSysMsg->setCancelChoicePos(uGUISystemMsg::INSTYON_NO, -1);
    
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(getMoveLine()), mpSysMsg, getUnitGroup());
    
    uGUISystemMsg* const t1 = mpSysMsg;
    // workaround
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(t1) + 0x69c) =
        getBasePointerPriority() -
        // workaround
        *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + 0x6a0);
}

__attribute__((weak)) void uGUICaplinkProfileEdit::setFlowId(u32 flow_id) {
    DDON_STUB("uGUICaplinkProfileEdit::setFlowId")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkProfileEdit::updateMove() {
    DDON_STUB("uGUICaplinkProfileEdit::updateMove")
    /* stub */
}

void uGUICaplinkProfileEdit::updateExit() {
    end();
}

__attribute__((weak)) void uGUICaplinkProfileEdit::adjustCursor() {
    DDON_STUB("uGUICaplinkProfileEdit::adjustCursor")
    /* stub */
}

void uGUICaplinkProfileEdit::moveInput() {
    switch (mFlowId - 2u) {
        case 0:
        {
            mTop.mClose.execute();
            if (mpCancelCtrl == nullptr) {
                if (mpDecideCtrl == nullptr) {
                    if (mpProfileCtrl == nullptr) {
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    } else {
                        mpProfileCtrl->execute();
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    }
                } else {
                    mpDecideCtrl->execute();
                    if (mpProfileCtrl == nullptr) {
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    } else {
                        mpProfileCtrl->execute();
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    }
                }
            } else {
                mpCancelCtrl->execute();
                if (mpDecideCtrl == nullptr) {
                    if (mpProfileCtrl == nullptr) {
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    } else {
                        mpProfileCtrl->execute();
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    }
                } else {
                    mpDecideCtrl->execute();
                    if (mpProfileCtrl == nullptr) {
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    } else {
                        mpProfileCtrl->execute();
                        if (mpVCtrl == nullptr) {
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        } else {
                            mpVCtrl->execute();
                            if (mpHCtrl == nullptr) {
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            } else {
                                mpHCtrl->execute();
                                if (mpBtnCtrl == nullptr) {
                                    mDetail.mScrollList.executeCtrl();
                                } else {
                                    mpBtnCtrl->execute();
                                    mDetail.mScrollList.executeCtrl();
                                }
                            }
                        }
                    }
                }
            }
            break;
        }
        case 2:
        {
            mProfile.mTxtCapname.execute();
            break;
        }
        case 3:
        {
            mProfile.mTxtComment.execute();
            break;
        }
        case 4:
        {
            if (mDetail.mIdxExePulldown != -1) {
                mDetail.mContentItem.mPullContent[mDetail.mIdxExePulldown].mPullDown.execute();
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUICaplinkProfileEdit::moveEvent() {
    switch (getInputEvent() - 66u) {
        case 0:
        {
            eventDecide();
            break;
        }
        case 1:
        {
            if (mFlowId == 2) {
                setFlowId(15u);
            }
            break;
        }
        case 2:
        {
            adjustCursor();
            break;
        }
        case 3:
        {
            setFlowId(15u);
            break;
        }
        default:
        {
            mDetail.mContentItem.mPullContent[mDetail.mIdxExePulldown].mPullDown.moveEvent();
            break;
        }
    }
}

__attribute__((weak)) void uGUICaplinkProfileEdit::eventDecide() {
    DDON_STUB("uGUICaplinkProfileEdit::eventDecide")
    /* stub */
}

u32 uGUICaplinkProfileEdit::evCtrlDecide(cControl::Message* msg) {
    // Approximate from the ELF
    setInputEvent(0u);
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->mCurrentPos == 0) {
            if (mpHCtrl != nullptr) {
                if (mpHCtrl->mCurrentPos == 1) {
                    if (mDetail.mScrollList.mListPos < mDetail.mScrollList.mInfoArray.mLength) {
                        if (mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)] != nullptr) {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 48)) == 2) {
                                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 8)) != 0) {
                                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 8)) + 500)) != 0) {
                                        if (msg != nullptr) {
                                            msg->changeSE = 4;
                                        }
                                        setInputEvent(66u);
                                    } else {
                                        if (msg != nullptr) {
                                            msg->changeSE = 20;
                                        }
                                        setInputEvent(2u);
                                    }
                                }
                            } else {
                                if (msg != nullptr) {
                                    msg->changeSE = 4;
                                }
                                setInputEvent(66u);
                            }
                        }
                    }
                } else {
                    if (msg != nullptr) {
                        msg->changeSE = 4;
                    }
                    setInputEvent(66u);
                }
            } else {
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                setInputEvent(66u);
            }
        } else {
            if (msg != nullptr) {
                msg->changeSE = 4;
            }
            setInputEvent(66u);
        }
    } else {
        if (mpHCtrl != nullptr) {
            if (mpHCtrl->mCurrentPos == 1) {
                if (mDetail.mScrollList.mListPos < mDetail.mScrollList.mInfoArray.mLength) {
                    if (mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)] != nullptr) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 48)) == 2) {
                            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 8)) != 0) {
                                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 8)) + 500)) != 0) {
                                    if (msg != nullptr) {
                                        msg->changeSE = 4;
                                    }
                                    setInputEvent(66u);
                                } else {
                                    if (msg != nullptr) {
                                        msg->changeSE = 20;
                                    }
                                    setInputEvent(2u);
                                }
                            }
                        } else {
                            if (msg != nullptr) {
                                msg->changeSE = 4;
                            }
                            setInputEvent(66u);
                        }
                    }
                }
            } else {
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                setInputEvent(66u);
            }
        } else {
            if (msg != nullptr) {
                msg->changeSE = 4;
            }
            setInputEvent(66u);
        }
    }
    return 0;
}

u32 uGUICaplinkProfileEdit::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 0;
}

__attribute__((weak)) u32 uGUICaplinkProfileEdit::evCtrlAdjustCursor(cControl::Message* msg) {
    DDON_STUB("uGUICaplinkProfileEdit::evCtrlAdjustCursor")
    return {};
}

u32 uGUICaplinkProfileEdit::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(69u);
    return 0;
}

__attribute__((weak)) u32 uGUICaplinkProfileEdit::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUICaplinkProfileEdit::evCtrlMouseClick")
    return {};
}

inline uGUICaplinkProfileEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::MyDTI uGUICaplinkProfileEdit::DTI("uGUICaplinkProfileEdit", &::uGUIBase::DTI, 17536ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkProfileEdit::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfileEdit;
}

const MtDTI& uGUICaplinkProfileEdit::cContentItemBase::getDTI() const {
    return uGUICaplinkProfileEdit::cContentItemBase::DTI;
}

inline uGUICaplinkProfileEdit::cContentItemBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::cContentItemBase::MyDTI uGUICaplinkProfileEdit::cContentItemBase::DTI("uGUICaplinkProfileEdit::cContentItemBase", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

MtObject* uGUICaplinkProfileEdit::cContentItemBase::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfileEdit::cContentItemBase;
}

const MtDTI& uGUICaplinkProfileEdit::cPulldownContent::getDTI() const {
    return uGUICaplinkProfileEdit::cPulldownContent::DTI;
}

inline uGUICaplinkProfileEdit::cPulldownContent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::cPulldownContent::MyDTI uGUICaplinkProfileEdit::cPulldownContent::DTI("uGUICaplinkProfileEdit::cPulldownContent", &::uGUICaplinkProfileEdit::cContentItemBase::DTI, 1680ul, 0u, 0u);

MtObject* uGUICaplinkProfileEdit::cPulldownContent::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfileEdit::cPulldownContent;
}

const MtDTI& uGUICaplinkProfileEdit::cBtnContent::getDTI() const {
    return uGUICaplinkProfileEdit::cBtnContent::DTI;
}

inline uGUICaplinkProfileEdit::cBtnContent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::cBtnContent::MyDTI uGUICaplinkProfileEdit::cBtnContent::DTI("uGUICaplinkProfileEdit::cBtnContent", &::uGUICaplinkProfileEdit::cContentItemBase::DTI, 512ul, 0u, 0u);

MtObject* uGUICaplinkProfileEdit::cBtnContent::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfileEdit::cBtnContent;
}

const MtDTI& uGUICaplinkProfileEdit::cListInfo::getDTI() const {
    return uGUICaplinkProfileEdit::cListInfo::DTI;
}

__attribute__((weak)) void uGUICaplinkProfileEdit::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (pCtrl == nullptr || mpItem == nullptr) {
        return;
    }
    if (mKind == KIND_PULLDOWN) {
        static_cast<uGUICaplinkProfileEdit::cPulldownContent*>(mpItem)->mPullDown.addMouseTouchList(pCtrl, pos, -1, true);
    } else if (mKind == KIND_BUTTON) {
        static_cast<uGUICaplinkProfileEdit::cBtnContent*>(mpItem)->mButton.addMouseTouchList(pCtrl, pos, -1, true);
    }
}

inline uGUICaplinkProfileEdit::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::cListInfo::MyDTI uGUICaplinkProfileEdit::cListInfo::DTI("uGUICaplinkProfileEdit::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkProfileEdit::cListInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkProfileEdit::cListInfo::MyDTI::newInstance")
    return nullptr;
}

