// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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

uGUICaplinkProfileEdit::~uGUICaplinkProfileEdit() {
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

void uGUICaplinkProfileEdit::kill() {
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

void uGUICaplinkProfileEdit::setupContent() {
    mDetail.mScrollList.clear();
    mDetail.mScrollList.clearInfo();
    s32 top = 0;
    s32 listPos = 0;
    setupContentSub(getGMDMsg(53, 0), top, listPos, 0, 0);
    setupContentSub(getGMDMsg(52, 0), top, listPos, 1, 0);
    setupContentSub(getGMDMsg(51, 0), top, listPos, 1, 1);
    top += mDetail.mVarHeadMargin;
    listPos += mDetail.mVarHeadMargin;
    setupContentSub(getGMDMsg(50, 0), top, listPos, 0, 1);
    setupContentSub(getGMDMsg(49, 0), top, listPos, 1, 2);
    setupContentSub(getGMDMsg(48, 0), top, listPos, 1, 3);
    top += mDetail.mVarHeadMargin;
    listPos += mDetail.mVarHeadMargin;
    setupContentSub(getGMDMsg(47, 0), top, listPos, 0, 2);
    setupContentSub(getGMDMsg(46, 0), top, listPos, 2, 0);
    setupContentSub(getGMDMsg(45, 0), top, listPos, 1, 4);
    setupContentSub(getGMDMsg(209, 0), top, listPos, 1, 5);
    setupContentSub("", top, listPos, 2, 1);
    const f32 disp_range = cGUIUtility::getSize(mDetail.mpObjPolyMaskCenter).y;
    const f32 visible_top = -cGUIUtility::getSize(mDetail.mpObjPolyMaskTop).y;
    const f32 visible_bottom = disp_range + cGUIUtility::getSize(mDetail.mpObjPolyMaskBottom).y;
    mDetail.mScrollList.setupList(disp_range, disp_range, visible_top, visible_bottom, 0, 0.0f, true);
    uGUIBase::cVerticalList* pCtrl = mDetail.mScrollList.getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUICaplinkProfileEdit::evCtrlAdjustCursor, nGUIExt::TRG_UP, nullptr);
        pCtrl->setMessageEvent(&uGUICaplinkProfileEdit::evCtrlAdjustCursor, nGUIExt::TRG_DOWN, nullptr);
        pCtrl->setMessageEvent(&uGUICaplinkProfileEdit::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        pCtrl->setScrollList(false);
    }
}

void uGUICaplinkProfileEdit::setupContentSub(MT_CTSTR pName, s32& top_pos, s32& list_pos, u8 kind, u32 kind_index) {
    // Approximate from the ELF
    uGUICaplinkProfileEdit::cListInfo* t0 = new (16u) uGUICaplinkProfileEdit::cListInfo;
    t0->mTopPos = static_cast<float>(top_pos);
    s32 t1 = mDetail.mVarList;
    t0->mBottomPos = static_cast<float>(t1 + (list_pos));
    t0->mpName = pName;
    t0->mKind = static_cast<u32>(kind);
    t0->mKindIndex = kind_index;
    list_pos = t1 + (list_pos);
    if (kind != 2) {
        if (kind != 1) {
            if (kind == 0) {
                if (t0 != nullptr) {
                    u32 t2 = mDetail.mScrollList.mVisualInfoArray.mLength;
                    u32 t3 = mDetail.mScrollList.mVisualInfoArray.mBufsiz;
                    if (t2 < t3) {
                        mDetail.mScrollList.mVisualInfoArray.mLength = t2 + 1u;
                        mDetail.mScrollList.mVisualInfoArray.mpArray[t2] = static_cast<MtObject*>(t0);
                    } else {
                        void* t8 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
                        memset(t8, 0, static_cast<size_t>(t3 + 32u) * 8);
                        memcpy(t8, static_cast<const void*>(mDetail.mScrollList.mVisualInfoArray.mpArray), static_cast<size_t>(mDetail.mScrollList.mVisualInfoArray.mLength) * 8);
                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDetail.mScrollList.mVisualInfoArray.mpArray));
                        mDetail.mScrollList.mVisualInfoArray.mpArray = static_cast<MtObject* *>(t8);
                        mDetail.mScrollList.mVisualInfoArray.mBufsiz = t3 + 32u;
                        u32 t9 = mDetail.mScrollList.mVisualInfoArray.mLength;
                        mDetail.mScrollList.mVisualInfoArray.mLength = t9 + 1u;
                        mDetail.mScrollList.mVisualInfoArray.mpArray[t9] = static_cast<MtObject*>(t0);
                    }
                }
            }
        } else {
            t0->mItemType = static_cast<unsigned char>(kind_index);
            if (t0 != nullptr) {
                u32 t4 = mDetail.mScrollList.mInfoArray.mLength;
                u32 t5 = mDetail.mScrollList.mInfoArray.mBufsiz;
                if (t4 < t5) {
                    mDetail.mScrollList.mInfoArray.mLength = t4 + 1u;
                    mDetail.mScrollList.mInfoArray.mpArray[t4] = static_cast<MtObject*>(t0);
                    top_pos = list_pos;
                } else {
                    void* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t5 + 32u) * 8, 16u);
                    memset(t6, 0, static_cast<size_t>(t5 + 32u) * 8);
                    memcpy(t6, static_cast<const void*>(mDetail.mScrollList.mInfoArray.mpArray), static_cast<size_t>(mDetail.mScrollList.mInfoArray.mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDetail.mScrollList.mInfoArray.mpArray));
                    mDetail.mScrollList.mInfoArray.mpArray = static_cast<MtObject* *>(t6);
                    mDetail.mScrollList.mInfoArray.mBufsiz = t5 + 32u;
                    u32 t7 = mDetail.mScrollList.mInfoArray.mLength;
                    mDetail.mScrollList.mInfoArray.mLength = t7 + 1u;
                    mDetail.mScrollList.mInfoArray.mpArray[t7] = static_cast<MtObject*>(t0);
                    top_pos = list_pos;
                }
            } else {
                top_pos = list_pos;
            }
        }
    } else {
        t0->mItemType = static_cast<unsigned char>(kind_index + 6u);
        if (t0 != nullptr) {
            u32 t4 = mDetail.mScrollList.mInfoArray.mLength;
            u32 t5 = mDetail.mScrollList.mInfoArray.mBufsiz;
            if (t4 < t5) {
                mDetail.mScrollList.mInfoArray.mLength = t4 + 1u;
                mDetail.mScrollList.mInfoArray.mpArray[t4] = static_cast<MtObject*>(t0);
                top_pos = list_pos;
            } else {
                void* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t5 + 32u) * 8, 16u);
                memset(t6, 0, static_cast<size_t>(t5 + 32u) * 8);
                memcpy(t6, static_cast<const void*>(mDetail.mScrollList.mInfoArray.mpArray), static_cast<size_t>(mDetail.mScrollList.mInfoArray.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDetail.mScrollList.mInfoArray.mpArray));
                mDetail.mScrollList.mInfoArray.mpArray = static_cast<MtObject* *>(t6);
                mDetail.mScrollList.mInfoArray.mBufsiz = t5 + 32u;
                u32 t7 = mDetail.mScrollList.mInfoArray.mLength;
                mDetail.mScrollList.mInfoArray.mLength = t7 + 1u;
                mDetail.mScrollList.mInfoArray.mpArray[t7] = static_cast<MtObject*>(t0);
                top_pos = list_pos;
            }
        } else {
            top_pos = list_pos;
        }
    }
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

void uGUICaplinkProfileEdit::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

__attribute__((weak)) void uGUICaplinkProfileEdit::init() {
    DDON_STUB("uGUICaplinkProfileEdit::init")
    /* stub */
}

void uGUICaplinkProfileEdit::createDlg(u32 type) {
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
    setInputEvent(0u);
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->mCurrentPos == 0) {
            if (mpHCtrl != nullptr) {
                if (mpHCtrl->mCurrentPos == 1) {
                    if (mDetail.mScrollList.mListPos < mDetail.mScrollList.mInfoArray.mLength) {
                        if (mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)] != nullptr) {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 48)) == 2) {
                                cBtnContent* pItem = reinterpret_cast<cBtnContent*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 8));
                                if (pItem != nullptr) {
                                    if (pItem->mButton.mIsEnable) {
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
                            cBtnContent* pItem = reinterpret_cast<cBtnContent*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mDetail.mScrollList.mInfoArray.mpArray[static_cast<int>(mDetail.mScrollList.mListPos)]) + 8));
                            if (pItem != nullptr) {
                                if (pItem->mButton.mIsEnable) {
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

u32 uGUICaplinkProfileEdit::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr && msg->pSender != nullptr) {
        if (msg->pSender == mpProfileCtrl) {
            if (mpHCtrl != nullptr) {
                mpHCtrl->setCurrentPos(0, false);
            }
            if (mpBtnCtrl != nullptr) {
                mpBtnCtrl->setCurrentPos(0, false);
            }
            if (mpVCtrl != nullptr) {
                mpVCtrl->setCurrentPos(0, false);
            }
        } else if (msg->pSender == mDetail.mScrollList.mpVCtrl) {
            if (mpHCtrl != nullptr) {
                mpHCtrl->setCurrentPos(1, false);
            }
            if (mpBtnCtrl != nullptr) {
                mpBtnCtrl->setCurrentPos(1, false);
            }
            if (mpVCtrl != nullptr) {
                mpVCtrl->setCurrentPos(0, false);
            }
        } else if (msg->pSender == mpBtnCtrl) {
            if (mpHCtrl != nullptr) {
                mpHCtrl->setCurrentPos(msg->current, false);
            }
            if (mpVCtrl != nullptr) {
                mpVCtrl->setCurrentPos(1, false);
            }
        }
        adjustCursor();
        evCtrlDecide(msg);
    }
    return 0;
}

inline uGUICaplinkProfileEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfileEdit::MyDTI uGUICaplinkProfileEdit::DTI("uGUICaplinkProfileEdit", &::uGUIBase::DTI, 17536ul, 0u, 0u);

MtObject* uGUICaplinkProfileEdit::MyDTI::newInstance() const {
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

void uGUICaplinkProfileEdit::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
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

MtObject* uGUICaplinkProfileEdit::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfileEdit::cListInfo;
}

