// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIPopTopSel.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIEntryBoardInfo.h"
#include "uGUIPopBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 flow_id_table[20] = {
    3,
    19,
    5,
    6,
    12,
    12,
    7,
    13,
    13,
    10,
    16,
    17,
    5,
    11,
    11,
    25,
    15,
    18,
    23,
    21,
};

static const u32 clan_button_msg_id_table[12] = {
    60,
    53,
    59,
    58,
    64,
    65,
    57,
    56,
    82,
    29,
    28,
    52,
};

const MtDTI& uGUIPopTopSel::getDTI() const {
    return uGUIPopTopSel::DTI;
}

void* uGUIPopTopSel::operator new(size_t sz, u32 align) {
    return uGUIPopTopSel::getAllocator()->memAlloc(sz, align, uGUIPopTopSel::DTI.getID());
}

u32 uGUIPopTopSel::GetClanMode() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
        return static_cast<u32>(static_cast<unsigned long>(static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanLeader()) | 4);
    } else {
        return 3;
    }
}

uGUIPopTopSel::uGUIPopTopSel(bool exitFuncOn, u32 initFlags) : uGUIPopBase(initFlags, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpInstNull(nullptr), mPawnId(0), mMode(MODE_SKILL_1), mSelectResult(SELECT_NONE), mDefaultPos(0u), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mpOBJ_msg_txt00_m_txt(nullptr), mpOBJ_msg_txt00_m_num(nullptr), mpInstAnimNumberIcon(nullptr), mpInstAnimExamIcon(nullptr), mpObjTexBazaarIcon00(nullptr), mpObjTexBazaarIcon01(nullptr), mpInstAnimBtn02_flash(nullptr), mpListCtrl(nullptr), mpSelectorCtrl(nullptr), mpSelectorLRCtrl(nullptr), mIsVisibleExamIcon(false), mIsBegin(false), mIsInitialized(false), mIsInitOnce(false), mIsInitFirst(false), mIsCallOpenSe(true), mIsExecuteCtrl(true), mIsOpenMenuEntry(false), mIsFromNewsPaper(false), mIsFromGameMenu(false), mCmnDenominatorNum(0u), mCmnNumeratorNum(0u), mBazaarIcon00(0u), mBazaarIcon01(0u), mStayCursorPos(0), mButtonH(BUTTON_00) {
    for (u32 i = 0; i < PTS_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_EXIT);
    if (exitFuncOn) {
        setCheckExitGUIFunc(&uGUIPopTopSel::isExitEntryBoard);
    }
    setArcTag(rArchiveListArray::convTagId("uGUIPopTopSel"), 0u, false);
}

uGUIPopTopSel::~uGUIPopTopSel() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUIPopTopSel::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIPopTopSel::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_TOPSEL_GUI"), 129u, 1476264485l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIPopTopSel::setup() {
    DDON_STUB("uGUIPopTopSel::setup")
    /* stub */
}

void uGUIPopTopSel::begin() {
    mSelectResult = 0;
    mIsBegin = true;
    mIsInitOnce = false;
    setWindowActive(true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopTopSel::updateInit);
}

void uGUIPopTopSel::hide() {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->setFocus(false);
    }
    if (mpSelectorCtrl != nullptr) {
        mpSelectorCtrl->setFocus(false);
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->setFocus(false);
    }
    mIsBegin = false;
    mIsInitialized = false;
    setWindowActive(false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopTopSel::updateWait);
}

void uGUIPopTopSel::stay() {
    if (mpListCtrl != nullptr) {
        mpListCtrl->setFocus(false);
    }
    if (mpSelectorCtrl != nullptr) {
        mpSelectorCtrl->setFocus(false);
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->setFocus(false);
    }
    mIsBegin = false;
    mIsInitialized = false;
    mStayCursorPos = mpListCtrl->getCurrentPos();
    setWindowActive(false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopTopSel::updateWait);
}

void uGUIPopTopSel::setEnable(u32 index, bool isEnable) {
    if (index <= 5u) {
        mEnable[index].mIsEnable = isEnable;
    }
}

void uGUIPopTopSel::setEnableMsg(u32 index, MT_CTSTR pMsg, u32 color_type, MT_CTSTR pAnalyzerMsg0, MT_CTSTR pAnalyzerMsg1) {
    if (index <= 5u) {
        mEnable[index].mpMsg = pMsg;
        if (pAnalyzerMsg0 == mEnable[index].mAnalize0.ptr()) {
            if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                if (mEnable[index].mAnalize1.value != nullptr) {
                    if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                        (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                    }
                    mEnable[index].mAnalize1.value = nullptr;
                }
                if (pAnalyzerMsg1 != nullptr) {
                    size_t t2 = strlen(pAnalyzerMsg1);
                    if (static_cast<unsigned int>(t2) != 0) {
                        void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                        mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                        mEnable[index].mAnalize1.value->ref = 1;
                        mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                        strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                    } else {
                        mEnable[index].mAnalize1.value = nullptr;
                    }
                } else {
                    mEnable[index].mAnalize1.value = nullptr;
                }
            }
        } else {
            if (mEnable[index].mAnalize0.value == nullptr) {
                if (pAnalyzerMsg0 == nullptr) {
                    mEnable[index].mAnalize0.value = nullptr;
                    if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                        if (mEnable[index].mAnalize1.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                            }
                            mEnable[index].mAnalize1.value = nullptr;
                        }
                        if (pAnalyzerMsg1 != nullptr) {
                            size_t t2 = strlen(pAnalyzerMsg1);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                mEnable[index].mAnalize1.value->ref = 1;
                                mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        } else {
                            mEnable[index].mAnalize1.value = nullptr;
                        }
                    }
                } else {
                    size_t t0 = strlen(pAnalyzerMsg0);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mEnable[index].mAnalize0.value = static_cast<MtString::STRING*>(t1);
                        mEnable[index].mAnalize0.value->ref = 1;
                        mEnable[index].mAnalize0.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize0.value->str), pAnalyzerMsg0);
                        if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                            if (mEnable[index].mAnalize1.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                                }
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                            if (pAnalyzerMsg1 != nullptr) {
                                size_t t2 = strlen(pAnalyzerMsg1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                    mEnable[index].mAnalize1.value->ref = 1;
                                    mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                                } else {
                                    mEnable[index].mAnalize1.value = nullptr;
                                }
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        }
                    } else {
                        mEnable[index].mAnalize0.value = nullptr;
                        if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                            if (mEnable[index].mAnalize1.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                                }
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                            if (pAnalyzerMsg1 != nullptr) {
                                size_t t2 = strlen(pAnalyzerMsg1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                    mEnable[index].mAnalize1.value->ref = 1;
                                    mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                                } else {
                                    mEnable[index].mAnalize1.value = nullptr;
                                }
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        }
                    }
                }
            } else {
                if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize0.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize0.value));
                }
                mEnable[index].mAnalize0.value = nullptr;
                if (pAnalyzerMsg0 != nullptr) {
                    size_t t0 = strlen(pAnalyzerMsg0);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mEnable[index].mAnalize0.value = static_cast<MtString::STRING*>(t1);
                        mEnable[index].mAnalize0.value->ref = 1;
                        mEnable[index].mAnalize0.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize0.value->str), pAnalyzerMsg0);
                        if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                            if (mEnable[index].mAnalize1.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                                }
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                            if (pAnalyzerMsg1 != nullptr) {
                                size_t t2 = strlen(pAnalyzerMsg1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                    mEnable[index].mAnalize1.value->ref = 1;
                                    mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                                } else {
                                    mEnable[index].mAnalize1.value = nullptr;
                                }
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        }
                    } else {
                        mEnable[index].mAnalize0.value = nullptr;
                        if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                            if (mEnable[index].mAnalize1.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                                }
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                            if (pAnalyzerMsg1 != nullptr) {
                                size_t t2 = strlen(pAnalyzerMsg1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                    mEnable[index].mAnalize1.value->ref = 1;
                                    mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                                } else {
                                    mEnable[index].mAnalize1.value = nullptr;
                                }
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        }
                    }
                } else {
                    mEnable[index].mAnalize0.value = nullptr;
                    if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                        if (mEnable[index].mAnalize1.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                            }
                            mEnable[index].mAnalize1.value = nullptr;
                        }
                        if (pAnalyzerMsg1 != nullptr) {
                            size_t t2 = strlen(pAnalyzerMsg1);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                mEnable[index].mAnalize1.value->ref = 1;
                                mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        } else {
                            mEnable[index].mAnalize1.value = nullptr;
                        }
                    }
                }
            }
        }
    }
}

uGUIPopTopSel::CLAN_MENU_ID uGUIPopTopSel::getSelectClanMenuId() const {
    if (mpListCtrl != nullptr) {
        if (static_cast<unsigned int>(mpListCtrl->getCurrentPos()) <= 11) {
            return mClanMenuIds.elems[static_cast<unsigned int>((static_cast<unsigned int>(mpListCtrl->getCurrentPos()) <= 11) ? mpListCtrl->getCurrentPos() : 0)];
        } else {
            return CLAN_MENU_ID_INVALID;
        }
    } else {
        return mClanMenuIds.elems[0];
    }
}

void uGUIPopTopSel::setCompleteIcon(bool isVisible, u32 value) {
    mNumberIcons.elems[0].mIsVisible = isVisible;
    mNumberIcons.elems[0].mValue = value;
}

void uGUIPopTopSel::setExamIcon(bool isVisible) {
    mIsVisibleExamIcon = isVisible;
    if (!mIsAttachedResource) {
        return;
    }
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstAnimExamIcon), isVisible);
}

void uGUIPopTopSel::setBazaarIcon(u32 index, u8 type) {
    static const u8 iconType[3] = {
        0,
        1,
        2,
    };
    if (index == 1) {
        mBazaarIcon01 = type;
        if (mpObjTexBazaarIcon01 != nullptr) {
            mpObjTexBazaarIcon01->setCurrentFrame(static_cast<float>(iconType[type]), true);
        }
    } else {
        if (index == 0) {
            mBazaarIcon00 = type;
            if (mpObjTexBazaarIcon00 != nullptr) {
                mpObjTexBazaarIcon00->setCurrentFrame(static_cast<float>(iconType[type]), true);
            }
        }
    }
}

void uGUIPopTopSel::playEntryFlashAnm() {
    if (mpInstAnimBtn02_flash == nullptr) {
        return;
    }
    if ((mMode & 0xFFFFFFFEu) != 16) {
        return;
    }
    setSequenceId(mpInstAnimBtn02_flash, 1u, true);
    if (mpInstAnimBtn02_flash == nullptr) {
        return;
    }
    mpInstAnimBtn02_flash->setVisible(true);
}

void uGUIPopTopSel::moveInput() {
    if (!mIsInitialized) {
        return;
    }
    if (!mIsExecuteCtrl) {
        return;
    }
    mClose.execute();
    if (mpListCtrl != nullptr) {
        mpListCtrl->execute();
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->execute();
    }
    if (mMode <= 1u) {
        if (mpSelectorCtrl != nullptr) {
            mpSelectorCtrl->execute();
        }
    }
}

void uGUIPopTopSel::moveEvent() {
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (getInputEvent() != 2) {
            if (getInputEvent() != 4) {
                if (getInputEvent() == 5) {
                    mSelectResult = 2;
                    if ((mMode & 0xFFFFFFFEu) != 10) {
                        end();
                    }
                }
            } else {
                adjustCursor();
                eventDecide();
            }
        } else {
            adjustCursor();
            eventNotSelect();
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                adjustCursor();
                eventDecide();
                break;
            }
            case 1:
            {
                mSelectResult = 2;
                if ((mMode & 0xFFFFFFFEu) != 10) {
                    end();
                }
                break;
            }
            case 2:
            {
                mSelectResult = 3;
                break;
            }
            case 3:
            {
                mSelectResult = 4;
                break;
            }
            case 4:
            {
                adjustCursor();
                break;
            }
            case 5:
            {
                if (mpSelectorCtrl != nullptr) {
                    s32 t0 = mpSelectorCtrl->getCurrentPos();
                    setupStatus(static_cast<u32>(t0));
                    mSelector.setIndex(static_cast<u32>(t0));
                }
                break;
            }
            case 6:
            {
                if ((mMode - 12u) <= 5u) {
                    if (sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu == nullptr) {
                        if (sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI != nullptr) {
                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI) + 2786) = 1;
                        }
                    } else {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu) + 2786) = 1;
                    }
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

void uGUIPopTopSel::updateInit() {
    if (mIsBegin && static_cast<u64>(mMode) <= 19) {
        setFlowAndInit(flow_id_table[mMode], false);
        initialize();
        setVisible(true);
        setDraw(true);
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIPopTopSel::updateMove);
    }
}

__attribute__((weak)) void uGUIPopTopSel::updateMove() {
    DDON_STUB("uGUIPopTopSel::updateMove")
    /* stub */
}

void uGUIPopTopSel::updateWait() {
    if (mMode == 11) {
        MtString rStr;
        rStr.format("%2d/%2d", mCmnNumeratorNum, mCmnDenominatorNum);
        setObjectMessage(mpOBJ_msg_txt00_m_num, rStr.ptr(), 0, false);
    }
}

__attribute__((weak)) void uGUIPopTopSel::initStatus(const cContextInstHm* pContext) {
    DDON_STUB("uGUIPopTopSel::initStatus")
    /* stub */
}

__attribute__((weak)) void uGUIPopTopSel::initialize() {
    DDON_STUB("uGUIPopTopSel::initialize")
    /* stub */
}

void uGUIPopTopSel::setupSelector() {
    const cContextInstHm* pContext;
    
    clearSelector();
    
    u32 index = 0;
    
    pContext = sContextManager::getInstance()->getContextMyPlayer();
    setSelectorMessage(index++, cContextInterface::getFirstName(pContext));
    
    u32 count = 0;
    pContext = sContextManager::getInstance()->getMyPawnPartyContextSequential(count, 1u);
    while (pContext != nullptr) {
        setSelectorMessage(index++, cContextInterface::getFirstName(pContext));
    
        pContext = sContextManager::getInstance()->getMyPawnPartyContextSequential(count, 1u);
    }
}

void uGUIPopTopSel::setupStatus(u32 index) {
    mPawnId = 0;
    if (index != 0) {
        u32 index_count = 1;
        u32 count = 0;
        const cContextInstHm* pContext = sContextManager::getInstance()->getMyPawnPartyContextSequential(count, 1);
        while (pContext != nullptr) {
            if (index_count == index) {
                mPawnId = cContextInterface::getPawnId(pContext);
                initStatus(pContext);
                break;
            }
            index_count++;
            pContext = sContextManager::getInstance()->getMyPawnPartyContextSequential(count, 1);
        }
    }
    if (mPawnId == 0) {
        initStatus(sContextManager::getInstance()->getContextMyPlayer());
    }
}

void uGUIPopTopSel::setPointerPos() {
    const u32 select = getSelectPos();
    
    switch (mMode) {
    case MODE_SKILL_1:
    case MODE_SKILL_2:
        if (select == 0) {
            setPointerPosReq(mSelector.getPointerPos());
        } else {
            const u32 index = select - 1;
            if (index < BUTTON_NUM) {
                const MtVector2 pointer_pos = getObjectScreenPos(mButton[index].mpObjNullPointer, MtVector3::Zero);
                setPointerPosReq(pointer_pos);
            }
        }
        break;
    case MODE_ENTRY_LEADER:
    case MODE_ENTRY_MEMBER:
    case MODE_ENTRY_LEADER_CLAN:
    case MODE_ENTRY_SOLO:
    case MODE_DEPARTURE_LEADER:
    case MODE_DEPARTURE_MEMBER:
        if (isWindowActive()) {
            if (select < BUTTON_NUM) {
                const MtVector2 pointer_pos = getObjectScreenPos(mButton[select].mpObjNullPointer, MtVector3::Zero);
                setPointerPosReq(pointer_pos);
            }
        }
        break;
    default:
        if (select < BUTTON_NUM) {
            const MtVector2 pointer_pos = getObjectScreenPos(mButton[select].mpObjNullPointer, MtVector3::Zero);
            setPointerPosReq(pointer_pos);
        }
        break;
    }
}

__attribute__((weak)) void uGUIPopTopSel::btnValidCheck() {
    DDON_STUB("uGUIPopTopSel::btnValidCheck")
    /* stub */
}

bool uGUIPopTopSel::isExitEntryBoard() {
    return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isExecuteMenuJump();
}

__attribute__((weak)) void uGUIPopTopSel::applyClanParam() {
    DDON_STUB("uGUIPopTopSel::applyClanParam")
    /* stub */
}

void uGUIPopTopSel::eventDecide() {
    // Approximate from the ELF
    cVerticalList* v0_1 = mpListCtrl;
    s32 v0_0;
    if (v0_1 == nullptr) {
        v0_0 = 0;
    } else {
        if (static_cast<unsigned int>(v0_1->getCurrentPos()) > 5) {
            return;
        } else {
            v0_0 = v0_1->getCurrentPos();
        }
    }
    if (mEnable[static_cast<unsigned int>(v0_0)].mIsEnable) {
        mSelectResult = 1;
        if (mMode != 11) {
            if (((mMode & 0xFFFFFFFEu) != 16) || (v0_0 != 0)) {
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
                cVerticalList* v1_4;
                if ((t0 & 18439u) != 18434) {
                    v1_4 = v0_1;
                } else {
                    callbackChangeVisibleTrueToFalse();
                    v1_4 = mpListCtrl;
                }
                if (v1_4 != nullptr) {
                    v1_4->setFocus(false);
                }
                if (mpSelectorCtrl != nullptr) {
                    mpSelectorCtrl->setFocus(false);
                }
                if (mpSelectorLRCtrl != nullptr) {
                    mpSelectorLRCtrl->setFocus(false);
                }
                mIsBegin = false;
                mIsInitialized = false;
                setWindowActive(false);
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopTopSel::updateWait);
            }
        }
    }
}

__attribute__((weak)) void uGUIPopTopSel::eventNotSelect() {
    DDON_STUB("uGUIPopTopSel::eventNotSelect")
    /* stub */
}

void uGUIPopTopSel::adjustCursor() {
    const u32 select = getSelectPos();
    if (mpSelectorCtrl != nullptr) {
        mpSelectorCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    for (u32 i = 0; i < 6; ++i) {
        setFocus(i, false);
    }
    mSelector.setFocus(false);
    switch (mMode) {
    case MODE_SKILL_1:
        if (mpSelectorLRCtrl != nullptr) {
            mpSelectorLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (select == 0) {
            if (mpSelectorCtrl != nullptr) {
                mpSelectorCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            mSelector.setFocus(true);
        } else if (select <= 3) {
            setFocus(select - 1, true);
        }
        break;
    case MODE_SKILL_2:
        if (mpSelectorLRCtrl != nullptr) {
            mpSelectorLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (select == 0) {
            if (mpSelectorCtrl != nullptr) {
                mpSelectorCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            mSelector.setFocus(true);
        } else if (select <= 2) {
            setFocus(select - 1, true);
        }
        break;
    default:
        if (select < 6) {
            setFocus(select, true);
        }
        break;
    }
}

u32 uGUIPopTopSel::evCtrlDecide(cControl::Message* msg) {
    const u32 select = getSelectPos();
    if ((mMode == MODE_SKILL_1 || mMode == MODE_SKILL_2) && select == 0) {
        return 1;
    }
    if (isEnable(select)) {
        if (mMode == MODE_RIM_STONE || mMode == MODE_BAGGAGE) {
            setInputEvent(INPUTEVENT_SMENU_DECIDE);
        } else {
            setInputEvent(INPUTEVENT_START);
        }
    } else {
        setInputEvent(INPUTEVENT_NOT_SELECT);
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlCancel(cControl::Message* msg) {
    if (mMode != 9) {
        if (mMode == 18) {
            setInputEvent(5u);
        } else {
            setInputEvent(67u);
        }
    } else {
        setInputEvent(5u);
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlChkout(cControl::Message* msg) {
    if ((mMode - 12u) <= 5u) {
        if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_CYCLE) {
            setInputEvent(68u);
        }
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlTopbtn(cControl::Message* msg) {
    if ((mMode - 12u) <= 5u) {
        setInputEvent(69u);
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIPopTopSel::evCtrlAdjustSelector(cControl::Message* msg) {
    if (msg != nullptr) {
        switch (msg->reason) {
            case nGUIExt::MOUSE_DECIDE: {
                const s32 item_num = mpSelectorCtrl != nullptr ? mpSelectorCtrl->getItemNum() : 0;
                const s32 pos = mpSelectorCtrl != nullptr ? mpSelectorCtrl->getOldPos() : 0;
                const bool isCenter = msg->click_vol == 0;
                if (mpSelectorCtrl != nullptr) {
                    mpSelectorCtrl->setCurrentPos(pos, false);
                }
                if ((mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0) == msg->mouse_hit_id && (isCenter || item_num < 2)) {
                    msg->changeSE = 0;
                    return 0;
                }
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentPos(msg->mouse_hit_id, false);
                }
                adjustCursor();
                switch (msg->click_vol) {
                    case 1:
                        if (mpSelectorCtrl != nullptr) {
                            mpSelectorCtrl->setCurrentPos((pos + item_num - 1) % item_num, false);
                        }
                        break;
                    case 2:
                        if (mpSelectorCtrl != nullptr) {
                            mpSelectorCtrl->setCurrentPos((pos + 1) % item_num, false);
                        }
                        break;
                }
                break;
            }
            case nGUIExt::TRG_LB:
            case nGUIExt::TRG_RB:
                if (mpSelectorCtrl != nullptr) {
                    mpSelectorCtrl->setCurrentPos(mpSelectorLRCtrl != nullptr ? mpSelectorLRCtrl->getCurrentPos() : 0, false);
                }
                break;
        }
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->setCurrentPos(mpSelectorCtrl != nullptr ? mpSelectorCtrl->getCurrentPos() : 0, false);
    }
    setInputEvent(71);
    return 1;
}

__attribute__((weak)) u32 uGUIPopTopSel::evCtrlClick(cControl::Message* msg) {
    DDON_STUB("uGUIPopTopSel::evCtrlClick")
    return {};
}

s32 uGUIPopTopSel::getSMenuCursorY() {
    if (mpListCtrl != nullptr) {
        return mpListCtrl->getCurrentPos();
    } else {
        return 0;
    }
}

__attribute__((weak)) s32 uGUIPopTopSel::getClanMenuIds(uGUIPopTopSel::ClanMenuIds& clanMenuIds, uGUIPopTopSel::NumberIconIndexs* numberIconIndexs) {
    DDON_STUB("uGUIPopTopSel::getClanMenuIds")
    return {};
}

inline uGUIPopTopSel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopTopSel::MyDTI uGUIPopTopSel::DTI("uGUIPopTopSel", &::uGUIPopBase::DTI, 5056ul, 0u, 0u);

MtObject* uGUIPopTopSel::MyDTI::newInstance() const {
    return new (16u) uGUIPopTopSel(false, 0u);
}

void uGUIPopTopSel::stNumberIcon::update() {
    if (mIsVisible) {
        MtStringEx<16> temp_text;
        temp_text.format("%d", mValue);
        cGUIObjMessage* t0 = mpObjMsg;
        if (t0 != nullptr) {
            t0->setMessage(&temp_text.mStr[0], static_cast<unsigned int>(strlen(&temp_text.mStr[0])));
        }
    }
    if (mpInstAnim == nullptr) {
        return;
    }
    mpInstAnim->setVisible(mIsVisible);
    if (mpInstAnim == nullptr) {
        return;
    }
    mpInstAnim->setExecute(mIsVisible);
}

