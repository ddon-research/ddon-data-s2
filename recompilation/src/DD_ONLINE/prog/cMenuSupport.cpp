// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cMenuSupport.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cCursor.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cUnit.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMenu.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cMenuDialogFlow::getDTI() const {
    return cMenuDialogFlow::DTI;
}

void* cMenuDialogFlow::operator new(size_t sz, u32 align) {
    return cMenuDialogFlow::getAllocator()->memAlloc(sz, align, cMenuDialogFlow::DTI.getID());
}

cMenuDialogFlow::cMenuDialogFlow() {
    mpGUISystemMsg = nullptr;
    mDialogId = 0;
    mRno = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 24) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 16) = 0;
    mChoice = -1;
    mComId = -1;
    mAttr = 0;
    mNextPointerPriority = 10;
}

cMenuDialogFlow::~cMenuDialogFlow() {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->kill();
    mpGUISystemMsg = nullptr;
}

void cMenuDialogFlow::updatePtr() {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    if (mpGUISystemMsg->isEnable()) {
        return;
    }
    mpGUISystemMsg = nullptr;
}

void cMenuDialogFlow::initialize(u32 attr) {
    mRno = 0;
    mDialogId = 0;
    mChoice = -1;
    mComId = -1;
    mAttr = attr;
    mNextPointerPriority = 10;
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->kill();
    mpGUISystemMsg = nullptr;
}

void cMenuDialogFlow::setDialog(nGUIExt::REQ_DIALOG_TYPE dialogType, MT_CTSTR mainMsg, s32 defPos, MT_CTSTR choice1, MT_CTSTR choice2, MT_CTSTR choice3, MT_CTSTR choice4, bool isCancelOff) {
    // Approximate from the ELF
    uGUISystemMsg* t0 = cGUIUtility::reqDialog(dialogType, mainMsg, defPos, isCancelOff, choice1, choice2, choice3, choice4, static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
    mpGUISystemMsg = t0;
    mChoice = -1;
    mNextPointerPriority = 10;
    if (mpGUISystemMsg != nullptr) {
        t0->mBasePointerPrio = mpParentMenu->getNextBasePointerPrio();
        mNextPointerPriority = mpGUISystemMsg->mBasePointerPrio - mpGUISystemMsg->mPointerPrioRange;
        mpGUISystemMsg->mIsAnalyzeMsg = static_cast<bool>((((mAttr >> 3) * 255u) + 255u) & 1u);
    }
    if (mRno != 2) {
        if (mRno == 1) {
            if ((mAttr & 1u) != 0) {
                if (mComId != -1) {
                    mRno = 2;
                } else {
                    mRno = 4;
                }
            } else {
                mRno = ((~mAttr) & 2u) + 3u;
            }
        } else {
            if (mRno == 0) {
                mRno = 1;
            }
        }
    } else {
        mRno = ((~mAttr) & 2u) + 3u;
    }
}

void cMenuDialogFlow::setDialogNoCancel(nGUIExt::REQ_DIALOG_TYPE dialogType, MT_CTSTR mainMsg, s32 defPos, MT_CTSTR choice1, MT_CTSTR choice2, MT_CTSTR choice3, MT_CTSTR choice4) {
    setDialog(dialogType, mainMsg, defPos, choice1, choice2, choice3, choice4, true);
}

void cMenuDialogFlow::setMsgAnalyzerWork(u32 uIdx, MT_CTSTR pAnalyzeMsg) {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->setMsgAnalyzerWork(uIdx, pAnalyzeMsg);
}

void cMenuDialogFlow::setMsgAnalyzerWork(u32 uIdx, s32 sAnalyzeNum) {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->setMsgAnalyzerWork(uIdx, sAnalyzeNum);
}

void cMenuDialogFlow::setChoiceEnable(u32 idx, bool isEnable, s32 sPage) {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->setChoiceEnable(idx, isEnable, sPage);
}

void cMenuDialogFlow::setChoiceErrorMsg(u32 idx, MT_CTSTR pErrorMsg, s32 sPage) {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->setChoiceErrorMsg(idx, pErrorMsg, sPage);
}

void cMenuDialogFlow::setComWait(s32 comId) {
    mComId = comId;
    if (mRno != 2) {
        if (mRno == 1) {
            if ((mAttr & 1u) != 0) {
                if (comId != -1) {
                    mRno = 2;
                } else {
                    mRno = 4;
                }
            } else {
                mRno = ((~mAttr) & 2u) + 3u;
            }
        } else {
            if (mRno == 0) {
                mRno = 1;
            }
        }
    } else {
        mRno = ((~mAttr) & 2u) + 3u;
    }
}

cMenuDialogFlow::RET cMenuDialogFlow::moveFlow() {
    switch (mRno) {
    case RNO_INIT:
        return RET_DLG_SET_DLG;
    case RNO_SELECT:
        if (mpCloseCallBack != nullptr && (mpParentMenu->*mpCloseCallBack)()) {
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
            }
        }
        if (mpGUISystemMsg != nullptr) {
            if (mpGUISystemMsg->getResult() != uGUIBase::RESULT_EXIT) {
                return RET_DLG_CONTINUE;
            }
            mChoice = mpGUISystemMsg->getChoicePos(-1);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
            }
        }
        return RET_DLG_CHOICE;
    case RNO_WAIT:
        switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(mComId)) {
        case sNetworkExt::NET_STAT_REQ:
            break;
        case sNetworkExt::NET_STAT_ERROR:
            mRno = RNO_ERROR;
            break;
        default:
            return (mAttr & ATTR_RESULT) ? RET_DLG_SET_RESULT : RET_DLG_EXIT;
        }
        break;
    case RNO_RESULT:
        if (mpGUISystemMsg != nullptr) {
            if (mpGUISystemMsg->getResult() != uGUIBase::RESULT_EXIT) {
                return RET_DLG_CONTINUE;
            }
            mChoice = mpGUISystemMsg->getChoicePos(-1);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
            }
        }
        return RET_DLG_EXIT;
    case RNO_ERROR:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            break;
        }
        return (mAttr & ATTR_ERROR_RET) ? RET_DLG_ERROR : RET_DLG_EXIT;
    case RNO_END:
        return RET_DLG_EXIT;
    }
    return RET_DLG_CONTINUE;
}

void cMenuDialogFlow::pushFlow() {
    if (mRno != 2) {
        if (mRno == 1) {
            if ((mAttr & 1u) != 0) {
                if (mComId != -1) {
                    mRno = 2;
                } else {
                    mRno = 4;
                }
            } else {
                mRno = ((~mAttr) & 2u) + 3u;
            }
        } else {
            if (mRno == 0) {
                mRno = 1;
            }
        }
    } else {
        mRno = ((~mAttr) & 2u) + 3u;
    }
}

void cMenuDialogFlow::retryFlow(s32 dialogId) {
    if (mRno != 1) {
        return;
    }
    mRno = 0;
    mDialogId = dialogId;
}

void cMenuDialogFlow::setDialogSE(u32 reason, u32 seId, rSoundRequest* pRes) {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->setSE(static_cast<nGUIExt::MSG_REASON>(reason), seId, pRes);
}

MtObject* cMenuDialogFlow::MyDTI::newInstance() const {
    return new (16u) cMenuDialogFlow;
}

cMenuSupportMenu::~cMenuSupportMenu() {
    MtMemoryAllocator::getAllocator(cMenuSupportMenu::DTI)->memFree(static_cast<void*>(mpMenuList));
    MtMemoryAllocator::getAllocator(cMenuSupportMenu::DTI)->memFree(static_cast<void*>(mpMenuParts));
    mpMenuList = nullptr;
    mpMenuParts = nullptr;
    if (mpParentMenu == nullptr) {
        return;
    }
    mpParentMenu->mpMenuList = nullptr;
}

const MtDTI& cMenuSupport::getDTI() const {
    return cMenuSupport::DTI;
}

MtObject* cMenuSupport::MyDTI::newInstance() const {
    return new (16u) cMenuSupport;
}

const MtDTI& cMenuSupportList::getDTI() const {
    return cMenuSupportList::DTI;
}

void* cMenuSupportList::operator new(size_t sz, u32 align) {
    return cMenuSupportList::getAllocator()->memAlloc(sz, align, cMenuSupportList::DTI.getID());
}

cMenuSupportList::cMenuSupportList() {
    mpMenuList = nullptr;
    mpSortList = nullptr;
    mpAddMenu = nullptr;
    initialize(0u, 0u, 0u);
}

cMenuSupportList::~cMenuSupportList() {
    releaseList();
}

void cMenuSupportList::initialize(u32 listMax, u32 pageElemMax, u32 pageMenuMax) {
    releaseList();
    mListMax = listMax;
    if (pageElemMax == 0) {
        pageElemMax = listMax;
    }
    mPageElemMax = pageElemMax;
    if (pageMenuMax == 0) {
        pageMenuMax = pageElemMax;
    }
    if (pageMenuMax < pageElemMax) {
        pageMenuMax = pageElemMax;
    }
    cMenuSupportMenu::initialize(pageMenuMax);
    mAddMenuNum = mMenuMax - mPageElemMax;
    if (mListMax != 0) {
        mpSortList = static_cast<s32*>(getAllocator()->memAlloc(sizeof(s32) * mListMax, 16u));
        if (mAddMenuNum != 0) {
            mpAddMenu = static_cast<stAddMenu*>(getAllocator()->memAlloc(sizeof(stAddMenu) * mAddMenuNum, 16u));
            clearAddMenu();
        }
    }
    mMenuTopId = 0;
    mListCursor = 0;
    createList(0u);
}

void cMenuSupportList::moveList(u32 listNum) {
    if (mReqRemake) {
        createList(listNum);
    }
    cCursor cursor;
    cursor.setupX(0, getPageNum() - 1, true, false, true, true);
    mpParentMenu->updateCursorX(cursor, mPageNo, -1);
    createMenuList();
    cursor.setupY(0, mMenuNum - 1, true, false, true, true);
    mpParentMenu->updateCursorY(cursor, mListCursor, -1);
}

void cMenuSupportList::createList(u32 listNum) {
    mSortListCount = 0;
    mListNum = listNum;
    mMenuNum = 0;
    mPageNo = 0;
    mReqRemake = false;
    s32* v0_1 = mpSortList;
    if (v0_1 != nullptr) {
        u32 v2_0;
        u32 v2_3;
        if (mListMax != 0) {
            unsigned int i0_2 = 0;
            u32 v1_0;
            for (;;) {
                v0_1[i0_2] = 0;
                v1_0 = mListMax;
                if ((i0_2 + 1u) < v1_0) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
            v2_0 = v1_0;
            v2_3 = mListNum;
        } else {
            v2_0 = 0;
            v2_3 = listNum;
        }
        if (v2_3 != 0) {
            u32 v3_0 = v2_0;
            for (unsigned int i3_3 = 0;;) {
                if (mSortListCount >= v3_0) {
                    break;
                } else {
                    if (mpParentMenu->checkListFilter(i3_3)) {
                        mpSortList[mSortListCount] = static_cast<s32>(i3_3);
                        mSortListCount = mSortListCount + 1u;
                    }
                    if ((i3_3 + 1u) >= mListNum) {
                        break;
                    } else {
                        v3_0 = mListMax;
                        i3_3 += 1u;
                    }
                }
            }
        }
        createMenuList();
        mIsRemakeList = true;
    }
}

void cMenuSupportList::createMenuList() {
    // Approximate from the ELF
    mMenuNum = 0;
    s32* v0_3 = mpMenuList;
    if (v0_3 != nullptr) {
        stAddMenu* v0_4 = mpAddMenu;
        u32 v1_1;
        if (v0_4 == nullptr) {
            v1_1 = 0;
        } else {
            if (mAddMenuNum == 0) {
                v1_1 = 0;
            } else {
                u32 v0_0 = mAddMenuNum;
                u32 v0_1 = 0;
                for (unsigned int i0_2 = 0;;) {
                    ADD_TYPE t0 = v0_4[i0_2].mAddType;
                    if (t0 == ADD_TYPE_ABOVE) {
                        u32 t1 = mMenuMax;
                        if (v0_1 < t1) {
                            s32 t2 = v0_4[i0_2].mMenuId;
                            v0_3[v0_1] = t2;
                            u32 t3 = mMenuNum;
                            mMenuNum = t3 + 1u;
                            if ((i0_2 + 1u) < mAddMenuNum) {
                                v0_0 = mAddMenuNum;
                                v0_1 = t3 + 1u;
                                i0_2 += 1u;
                            } else {
                                v1_1 = t3 + 1u;
                                break;
                            }
                        } else {
                            if ((i0_2 + 1u) < v0_0) {
                                i0_2 += 1u;
                            } else {
                                v1_1 = v0_1;
                                break;
                            }
                        }
                    } else {
                        if ((i0_2 + 1u) < v0_0) {
                            i0_2 += 1u;
                        } else {
                            v1_1 = v0_1;
                            break;
                        }
                    }
                }
            }
        }
        u32 v3_2;
        if (mPageElemMax == 0) {
            v3_2 = v1_1;
        } else {
            u32 v2_0 = mPageElemMax;
            u32 v2_2 = v1_1;
            for (unsigned int i2_3 = 0;;) {
                s32 t4 = mPageNo;
                u32 t5 = mSortListCount;
                if ((i2_3 + (v2_0 * t4)) >= t5) {
                    v3_2 = v2_2;
                    break;
                } else {
                    u32 t6 = mMenuMax;
                    if (v2_2 < t6) {
                        s32 t7 = mMenuTopId;
                        v0_3[v2_2] = static_cast<s32>(i2_3 + t7);
                        u32 t8 = mMenuNum;
                        mMenuNum = t8 + 1u;
                        if ((i2_3 + 1u) < mPageElemMax) {
                            v2_0 = mPageElemMax;
                            v2_2 = t8 + 1u;
                            i2_3 += 1u;
                        } else {
                            v3_2 = t8 + 1u;
                            break;
                        }
                    } else {
                        if ((i2_3 + 1u) < v2_0) {
                            i2_3 += 1u;
                        } else {
                            v3_2 = v2_2;
                            break;
                        }
                    }
                }
            }
        }
        if (v0_4 != nullptr) {
            if (mAddMenuNum != 0) {
                u32 v4_0 = mAddMenuNum;
                u32 v4_2 = v3_2;
                for (unsigned int i4_3 = 0;;) {
                    ADD_TYPE t9 = v0_4[i4_3].mAddType;
                    if (t9 == ADD_TYPE_BELOW) {
                        u32 t10 = mMenuMax;
                        if (v4_2 < t10) {
                            s32 t11 = v0_4[i4_3].mMenuId;
                            v0_3[v4_2] = t11;
                            u32 t12 = mMenuNum;
                            mMenuNum = t12 + 1u;
                            if ((i4_3 + 1u) < mAddMenuNum) {
                                v4_0 = mAddMenuNum;
                                v4_2 = t12 + 1u;
                                i4_3 += 1u;
                            } else {
                                break;
                            }
                        } else {
                            if ((i4_3 + 1u) < v4_0) {
                                i4_3 += 1u;
                            } else {
                                break;
                            }
                        }
                    } else {
                        if ((i4_3 + 1u) < v4_0) {
                            i4_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

s32 cMenuSupportList::getBaseListIndex(u32 sortListIndex) {
    if (sortListIndex < mSortListCount) {
        return mpSortList[sortListIndex];
    } else {
        return -1;
    }
}

s32 cMenuSupportList::getBaseListIndexFromCursor(s32 cursor) {
    if (mpMenuList != nullptr) {
        if (mpMenuList[cursor] >= mMenuTopId) {
            if (mpMenuList[cursor] < static_cast<int>(mMenuTopId + mPageElemMax)) {
                if (((mpMenuList[cursor] - mMenuTopId) + (mPageElemMax * mPageNo)) < mSortListCount) {
                    return mpSortList[(mpMenuList[cursor] - mMenuTopId) + (mPageElemMax * mPageNo)];
                }
            }
        }
    }
    return -1;
}

s32 cMenuSupportList::getBaseListIndexFromMenuId(s32 menuId) {
    if (((menuId - mMenuTopId) + (mPageElemMax * mPageNo)) < mSortListCount) {
        return mpSortList[(menuId - mMenuTopId) + (mPageElemMax * mPageNo)];
    } else {
        return -1;
    }
}

s32 cMenuSupportList::getBaseListIndexNow() {
    if (mpMenuList != nullptr) {
        if (mpMenuList[mListCursor] >= mMenuTopId) {
            if (mpMenuList[mListCursor] < static_cast<int>(mMenuTopId + mPageElemMax)) {
                if (((mpMenuList[mListCursor] - mMenuTopId) + (mPageElemMax * mPageNo)) < mSortListCount) {
                    return mpSortList[(mpMenuList[mListCursor] - mMenuTopId) + (mPageElemMax * mPageNo)];
                }
            }
        }
    }
    return -1;
}

u32 cMenuSupportList::getPageNum() {
    return ((((mPageElemMax + mSortListCount) - 1u) / mPageElemMax) == 0) ? 1u : (((mPageElemMax + mSortListCount) - 1u) / mPageElemMax);
}

void cMenuSupportList::addBelowMenu(s32 menuId) {
    // Approximate from the ELF
    stAddMenu* v0_0 = mpAddMenu;
    if (v0_0 != nullptr) {
        u32 v0_2 = mAddMenuNum;
        if (v0_2 != 0) {
            stAddMenu* p0_1 = v0_0;
            for (unsigned int i0_3 = 0;;) {
                if (p0_1->mAddType != ADD_TYPE_NONE) {
                    if ((i0_3 + 1u) < v0_2) {
                        p0_1 += 1;
                        i0_3 = i0_3 + 1u;
                    } else {
                        break;
                    }
                } else {
                    if ((&v0_0[i0_3]) != nullptr) {
                        v0_0[i0_3].mMenuId = menuId;
                        p0_1->mAddType = ADD_TYPE_BELOW;
                    }
                    return;
                }
            }
        }
    }
}

void cMenuSupportList::releaseList() {
    MtMemoryAllocator::getAllocator(cMenuSupportMenu::DTI)->memFree(static_cast<void*>(mpMenuList));
    MtMemoryAllocator::getAllocator(cMenuSupportMenu::DTI)->memFree(static_cast<void*>(mpMenuParts));
    mpMenuList = nullptr;
    mpMenuParts = nullptr;
    if (mpParentMenu != nullptr) {
        mpParentMenu->mpMenuList = nullptr;
    }
    MtMemoryAllocator::getAllocator(cMenuSupportList::DTI)->memFree(static_cast<void*>(mpSortList));
    MtMemoryAllocator::getAllocator(cMenuSupportList::DTI)->memFree(static_cast<void*>(mpAddMenu));
    mpAddMenu = nullptr;
    mpSortList = nullptr;
}

MtObject* cMenuSupportList::MyDTI::newInstance() const {
    return new (16u) cMenuSupportList;
}

const MtDTI& cMenuSupportMenu::getDTI() const {
    return cMenuSupportMenu::DTI;
}

void* cMenuSupportMenu::operator new(size_t sz, u32 align) {
    return cMenuSupportMenu::getAllocator()->memAlloc(sz, align, cMenuSupportMenu::DTI.getID());
}

cMenuSupportMenu::cMenuSupportMenu() {
    mpMenuList = nullptr;
    mpMenuParts = nullptr;
    mAutoUpdateMenu = true;
    MtMemoryAllocator::getAllocator(cMenuSupportMenu::DTI)->memFree(static_cast<void*>(mpMenuList));
    MtMemoryAllocator::getAllocator(cMenuSupportMenu::DTI)->memFree(static_cast<void*>(mpMenuParts));
    mpMenuList = nullptr;
    mpMenuParts = nullptr;
    if (mpParentMenu != nullptr) {
        mpParentMenu->mpMenuList = nullptr;
    }
    mMenuMax = 0;
    mMenuNum = 0;
    mListCursor = 0;
}

void cMenuSupportMenu::initialize(u32 menuMax) {
    getAllocator()->memFree(mpMenuList);
    getAllocator()->memFree(mpMenuParts);
    mpMenuList = nullptr;
    mpMenuParts = nullptr;
    if (mpParentMenu != nullptr) {
        mpParentMenu->setMenuList(nullptr);
    }
    mMenuMax = menuMax;
    mMenuNum = 0;
    if (mMenuMax != 0) {
        mpMenuList = static_cast<s32*>(getAllocator()->memAlloc(sizeof(s32) * mMenuMax, 16u));
        mpMenuParts = static_cast<nMenu::MENU_PARTS*>(getAllocator()->memAlloc(sizeof(nMenu::MENU_PARTS) * mMenuMax, 16u));
        if (mpMenuParts != nullptr) {
            for (u32 i = 0; i < mMenuMax; i++) {
                mpMenuParts[i] = sMenu::mDefMenuParts;
            }
        }
        if (mpParentMenu != nullptr) {
            mpParentMenu->setMenuList(mpMenuList);
        }
    }
    mListCursor = 0;
}

void cMenuSupportMenu::updateMenu() {
    // Approximate from the ELF
    if (mpParentMenu == nullptr) {
        return;
    }
    if (mpMenuParts == nullptr) {
        return;
    }
    if (mpMenuList == nullptr) {
        return;
    }
    if (mMenuNum == 0) {
        return;
    }
    unsigned int i7 = 1;
    do {
        mpMenuParts[i7 - 1u] = sMenu::mDefMenuParts;
        mpParentMenu->checkMenuPartsParam(this, &mpMenuParts[i7 - 1u], mpMenuList[i7 - 1u]);
        i7 += 1u;
    } while ((i7 - 1u) < mMenuNum);
}

void cMenuSupportMenu::moveMenu(s32 cursorOrderId) {
    cCursor cursor;
    cursor.setupY(0, static_cast<s32>(mMenuNum - 1u), true, false, true, true);
    mpParentMenu->updateCursorY(cursor, mListCursor, cursorOrderId);
}

void cMenuSupportMenu::createMenuListSimple() {
    mMenuNum = mMenuMax;
    if (mMenuMax != 0) {
        s32* v0_0 = mpMenuList;
        for (unsigned int i0_1 = 0;;) {
            v0_0[i0_1] = static_cast<s32>(i0_1);
            if ((i0_1 + 1u) < mMenuNum) {
                i0_1 += 1u;
            } else {
                break;
            }
        }
    }
}

void cMenuSupportMenu::createMenuListTbl(const s32* pTbl, u32 menuNum) {
    u32 t0 = mMenuMax;
    u32 t1 = t0 < menuNum ? t0 : menuNum;
    mMenuNum = t1;
    for (u32 i = 0; i < mMenuNum; i++) {
        mpMenuList[i] = pTbl[i];
    }
}

void cMenuSupportMenu::addMenuList(s32 menuId) {
    if (mMenuNum < mMenuMax) {
        mpMenuList[mMenuNum] = menuId;
        mMenuNum = mMenuNum + 1u;
    }
}

void cMenuSupportMenu::convertMenuId(s32 from, s32 to) {
    if (mMenuNum != 0) {
        s32* v0_1 = mpMenuList;
        unsigned int i0_0 = 0;
        u32 v0_2 = mMenuNum;
        u32 v1_0;
        for (;;) {
            if (v0_1[i0_0] != from) {
                v1_0 = v0_2;
            } else {
                v0_1[i0_0] = to;
                v1_0 = mMenuNum;
            }
            if ((i0_0 + 1u) < v1_0) {
                i0_0 += 1u;
                v0_2 = v1_0;
            } else {
                break;
            }
        }
    }
}

s32 cMenuSupportMenu::getIndexFromMenuId(s32 menuId) {
    if (mMenuNum != 0) {
        u32 i = 0;
        do {
            if (mpMenuList[i] == menuId) {
                return static_cast<s32>(i);
            }
            i += 1u;
        } while (i < mMenuNum);
    }
    return 0;
}

const nMenu::MENU_PARTS& cMenuSupportMenu::getMenuParts(s32 index) {
    if (static_cast<unsigned int>(index) < mMenuNum) {
        if (mpMenuParts != nullptr) {
            return mpMenuParts[index];
        }
    }
    return sMenu::mDefMenuParts;
}

s32 cMenuSupportMenu::getMenuId(s32 index) {
    if (index <= -1) {
        return mpMenuList[getCursor()];
    } else {
        return mpMenuList[index];
    }
}

MtObject* cMenuSupportMenu::MyDTI::newInstance() const {
    return new (16u) cMenuSupportMenu;
}

inline cMenuSupport::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSupport::MyDTI cMenuSupport::DTI("cMenuSupport", &::MtObject::DTI, 16ul, 0u, 0u);

inline cMenuDialogFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuDialogFlow::MyDTI cMenuDialogFlow::DTI("cMenuDialogFlow", &::cMenuSupport::DTI, 64ul, 0u, 0u);

inline cMenuSupportMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSupportMenu::MyDTI cMenuSupportMenu::DTI("cMenuSupportMenu", &::cMenuSupport::DTI, 48ul, 0u, 0u);

inline cMenuSupportList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSupportList::MyDTI cMenuSupportList::DTI("cMenuSupportList", &::cMenuSupportMenu::DTI, 96ul, 0u, 0u);

