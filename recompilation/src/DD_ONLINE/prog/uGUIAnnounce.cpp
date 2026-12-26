// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIAnnounce.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cPlDeadFlow.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sQuestManagerExt.h"
#include "sWorkRate.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIAnnounce::getDTI() const {
    return uGUIAnnounce::DTI;
}

void* uGUIAnnounce::operator new(size_t sz, u32 align) {
    return uGUIAnnounce::getAllocator()->memAlloc(sz, align, uGUIAnnounce::DTI.getID());
}

uGUIAnnounce::uGUIAnnounce() : uGUIBase(0u, false), mpObjColAdjText(static_cast<cGUIObjColorAdjust*>(nullptr)), mpObjColAdjWindow(static_cast<cGUIObjColorAdjust*>(nullptr)), mpObjMsg(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnim(static_cast<cGUIInstAnimation*>(nullptr)), mpINST_Null_all(static_cast<cGUIInstNull*>(nullptr)), mpGUIRes(static_cast<rGUI*>(nullptr)) {
    mIsStart = false;
    mFrame = 0.0f;
    mType = 0;
    mColor = 0;
    mIsAnalyze = true;
    mBaseF = mBaseF | 32u;
    mEndType = 0;
    setArcTag(rArchiveListArray::convTagId("uGUIAnnounce"), 0u, false);
}

uGUIAnnounce::~uGUIAnnounce() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIAnnounce::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIAnnounce::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ANOUNCE_GUI"), 129u, 1427764303l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIAnnounce::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPlay(true);
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(12), true);
    setDraw(false);
    getCastInstance(mpINST_Null_all, 5);
    mpInstAnim = static_cast<cGUIInstAnimation*>(getInstance(3, false));
    mpObjMsg = static_cast<cGUIObjMessage*>(getObjectFromId(mpInstAnim, 2));
    mpObjColAdjWindow = static_cast<cGUIObjColorAdjust*>(getObjectFromId(mpInstAnim, 8));
    mpObjColAdjText = static_cast<cGUIObjColorAdjust*>(getObjectFromId(mpInstAnim, 16));
    u32 anounce_msg_anounce_ObjectIdTable[15] = {1, 16, 2, 5, 17, 8, 7, 13, 6, 11, 15, 12, 9, 10, 14};
    mWindowSizeCtrl._setup9(this, mpInstAnim, anounce_msg_anounce_ObjectIdTable, 15, 6);
    setPlayingFlow(getFlow(3), false);
    play(0.0f);
    setNextFunc(&uGUIAnnounce::updateInit);
}

void uGUIAnnounce::callbackAnimationEvent(u32 instanceID, u32 animationID, u32 eventNo) {
    if (instanceID != 3) {
        return;
    }
    if (animationID != 1) {
        return;
    }
    if (eventNo != 0) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) != 18434) {
        return;
    }
    callbackChangeVisibleTrueToFalse();
}

bool uGUIAnnounce::checkSameMsg(MT_CTSTR pMsg, MT_CTSTR pAnalyze0, MT_CTSTR pAnalyze1, u32 analyzeNum1, u32 analyzeNum2) {
    if (pMsg != (&mText.mStr[0])) {
        if (pMsg != nullptr) {
            if (strcmp(&mText.mStr[0], pMsg) == 0) {
                if (pAnalyze0 != nullptr) {
                    if (mMsgAnalyzerWork[0].mAnalyzeMsg.value != nullptr) {
                        if (strcmp(pAnalyze0, reinterpret_cast<const char*>(mMsgAnalyzerWork[0].mAnalyzeMsg.value->str)) == 0) {
                            if (mMsgAnalyzerWork[0].mAnalyzeNum == static_cast<int>(analyzeNum1)) {
                                if (pAnalyze1 != nullptr) {
                                    if (mMsgAnalyzerWork[1].mAnalyzeMsg.value != nullptr) {
                                        if (strcmp(pAnalyze1, reinterpret_cast<const char*>(mMsgAnalyzerWork[1].mAnalyzeMsg.value->str)) != 0) {
                                            return false;
                                        }
                                    } else {
                                        if ((*pAnalyze1) != '\0') {
                                            return false;
                                        }
                                    }
                                }
                                return mMsgAnalyzerWork[1].mAnalyzeNum == static_cast<int>(analyzeNum2);
                            }
                        }
                    } else {
                        if ((*pAnalyze0) == '\0') {
                            if (mMsgAnalyzerWork[0].mAnalyzeNum == static_cast<int>(analyzeNum1)) {
                                if (pAnalyze1 != nullptr) {
                                    if (mMsgAnalyzerWork[1].mAnalyzeMsg.value != nullptr) {
                                        if (strcmp(pAnalyze1, reinterpret_cast<const char*>(mMsgAnalyzerWork[1].mAnalyzeMsg.value->str)) != 0) {
                                            return false;
                                        }
                                    } else {
                                        if ((*pAnalyze1) != '\0') {
                                            return false;
                                        }
                                    }
                                }
                                return mMsgAnalyzerWork[1].mAnalyzeNum == static_cast<int>(analyzeNum2);
                            }
                        }
                    }
                } else {
                    if (mMsgAnalyzerWork[0].mAnalyzeNum == static_cast<int>(analyzeNum1)) {
                        if (pAnalyze1 != nullptr) {
                            if (mMsgAnalyzerWork[1].mAnalyzeMsg.value != nullptr) {
                                if (strcmp(pAnalyze1, reinterpret_cast<const char*>(mMsgAnalyzerWork[1].mAnalyzeMsg.value->str)) != 0) {
                                    return false;
                                }
                            } else {
                                if ((*pAnalyze1) != '\0') {
                                    return false;
                                }
                            }
                        }
                        return mMsgAnalyzerWork[1].mAnalyzeNum == static_cast<int>(analyzeNum2);
                    }
                }
            }
        } else {
            if (mText.mLength == 0) {
                if (pAnalyze0 != nullptr) {
                    if (mMsgAnalyzerWork[0].mAnalyzeMsg.value != nullptr) {
                        if (strcmp(pAnalyze0, reinterpret_cast<const char*>(mMsgAnalyzerWork[0].mAnalyzeMsg.value->str)) == 0) {
                            if (mMsgAnalyzerWork[0].mAnalyzeNum == static_cast<int>(analyzeNum1)) {
                                if (pAnalyze1 != nullptr) {
                                    if (mMsgAnalyzerWork[1].mAnalyzeMsg.value != nullptr) {
                                        if (strcmp(pAnalyze1, reinterpret_cast<const char*>(mMsgAnalyzerWork[1].mAnalyzeMsg.value->str)) != 0) {
                                            return false;
                                        }
                                    } else {
                                        if ((*pAnalyze1) != '\0') {
                                            return false;
                                        }
                                    }
                                }
                                return mMsgAnalyzerWork[1].mAnalyzeNum == static_cast<int>(analyzeNum2);
                            }
                        }
                    } else {
                        if ((*pAnalyze0) == '\0') {
                            if (mMsgAnalyzerWork[0].mAnalyzeNum == static_cast<int>(analyzeNum1)) {
                                if (pAnalyze1 != nullptr) {
                                    if (mMsgAnalyzerWork[1].mAnalyzeMsg.value != nullptr) {
                                        if (strcmp(pAnalyze1, reinterpret_cast<const char*>(mMsgAnalyzerWork[1].mAnalyzeMsg.value->str)) != 0) {
                                            return false;
                                        }
                                    } else {
                                        if ((*pAnalyze1) != '\0') {
                                            return false;
                                        }
                                    }
                                }
                                return mMsgAnalyzerWork[1].mAnalyzeNum == static_cast<int>(analyzeNum2);
                            }
                        }
                    }
                } else {
                    if (mMsgAnalyzerWork[0].mAnalyzeNum == static_cast<int>(analyzeNum1)) {
                        if (pAnalyze1 != nullptr) {
                            if (mMsgAnalyzerWork[1].mAnalyzeMsg.value != nullptr) {
                                if (strcmp(pAnalyze1, reinterpret_cast<const char*>(mMsgAnalyzerWork[1].mAnalyzeMsg.value->str)) != 0) {
                                    return false;
                                }
                            } else {
                                if ((*pAnalyze1) != '\0') {
                                    return false;
                                }
                            }
                        }
                        return mMsgAnalyzerWork[1].mAnalyzeNum == static_cast<int>(analyzeNum2);
                    }
                }
            }
        }
    } else {
        if (pAnalyze0 != nullptr) {
            if (mMsgAnalyzerWork[0].mAnalyzeMsg.value != nullptr) {
                if (strcmp(pAnalyze0, reinterpret_cast<const char*>(mMsgAnalyzerWork[0].mAnalyzeMsg.value->str)) == 0) {
                    if (mMsgAnalyzerWork[0].mAnalyzeNum == static_cast<int>(analyzeNum1)) {
                        if (pAnalyze1 != nullptr) {
                            if (mMsgAnalyzerWork[1].mAnalyzeMsg.value != nullptr) {
                                if (strcmp(pAnalyze1, reinterpret_cast<const char*>(mMsgAnalyzerWork[1].mAnalyzeMsg.value->str)) != 0) {
                                    return false;
                                }
                            } else {
                                if ((*pAnalyze1) != '\0') {
                                    return false;
                                }
                            }
                        }
                        return mMsgAnalyzerWork[1].mAnalyzeNum == static_cast<int>(analyzeNum2);
                    }
                }
            } else {
                if ((*pAnalyze0) == '\0') {
                    if (mMsgAnalyzerWork[0].mAnalyzeNum == static_cast<int>(analyzeNum1)) {
                        if (pAnalyze1 != nullptr) {
                            if (mMsgAnalyzerWork[1].mAnalyzeMsg.value != nullptr) {
                                if (strcmp(pAnalyze1, reinterpret_cast<const char*>(mMsgAnalyzerWork[1].mAnalyzeMsg.value->str)) != 0) {
                                    return false;
                                }
                            } else {
                                if ((*pAnalyze1) != '\0') {
                                    return false;
                                }
                            }
                        }
                        return mMsgAnalyzerWork[1].mAnalyzeNum == static_cast<int>(analyzeNum2);
                    }
                }
            }
        } else {
            if (mMsgAnalyzerWork[0].mAnalyzeNum == static_cast<int>(analyzeNum1)) {
                if (pAnalyze1 != nullptr) {
                    if (mMsgAnalyzerWork[1].mAnalyzeMsg.value != nullptr) {
                        if (strcmp(pAnalyze1, reinterpret_cast<const char*>(mMsgAnalyzerWork[1].mAnalyzeMsg.value->str)) != 0) {
                            return false;
                        }
                    } else {
                        if ((*pAnalyze1) != '\0') {
                            return false;
                        }
                    }
                }
                return mMsgAnalyzerWork[1].mAnalyzeNum == static_cast<int>(analyzeNum2);
            }
        }
    }
    return false;
}

__attribute__((weak)) void uGUIAnnounce::updateInit() {
    DDON_STUB("uGUIAnnounce::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIAnnounce::updateWait() {
    DDON_STUB("uGUIAnnounce::updateWait")
    /* stub */
}

void uGUIAnnounce::updateKeyWait() {
    if (static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getBtnInfoOn()) {
        mType = 0;
        mFrame = 90.0f;
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIAnnounce::updateWait);
    }
}

void uGUIAnnounce::updateInfinit() {
}

__attribute__((weak)) void uGUIAnnounce::updateNoLeader() {
    DDON_STUB("uGUIAnnounce::updateNoLeader")
    /* stub */
}

void uGUIAnnounce::updateEntryBoardReady() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryBoardReadyWait()) {
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->mEntryBoardReady) {
            if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
                mType = 0;
                mFrame = 0.0f;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
            }
        } else {
            mType = 0;
            mFrame = 0.0f;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
        }
    } else {
        mType = 0;
        mFrame = 0.0f;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
    }
}

void uGUIAnnounce::updateEntryBoardDepart() {
    // Approximate from the ELF
    u32 t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->mMyBoardInfo.memberNumMin;
    s32 t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionMemberNum(true);
    nQuest::SCHEDULE_ID scid(sQuestManagerExt::getInstance()->getNowCallEntryBoardScheduleID());
    bool t2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true);
    if (t0 != 0) {
        if (!!t2) {
            if (t1 >= static_cast<int>(t0)) {
                if (t1 != 0) {
                    s32 v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLeaderMemberIndex();
                    if (v0_0 != 0) {
                        u32 v0_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.mLength;
                        if (v0_1 != 0) {
                            MtObject* * v0_2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.mpArray;
                            unsigned int i0_4 = 0;
                            MtObject* v1_3;
                            for (;;) {
                                v1_3 = v0_2[static_cast<int>(i0_4)];
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_3) + 24)) == static_cast<unsigned int>(v0_0)) {
                                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v1_3) + 120)) > 3) {
                                        break;
                                    } else {
                                        if (((12ul >> static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v1_3) + 120)) & 15)) & 1ul) == 0) {
                                            break;
                                        }
                                    }
                                }
                                if ((i0_4 + 1u) < v0_1) {
                                    i0_4 += 1u;
                                } else {
                                    mType = 0;
                                    mFrame = 0.0f;
                                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
                                    return;
                                }
                            }
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_3) + 116)) != 0xFFFFFFFFu) {
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 320)) == 0) {
                                    if (!static_cast<sGUIExt*>(sGUI::getInstance())->mIsEntryDepart) {
                                        if (sQuestManagerExt::getInstance()->isEnableEntryBoard()) {
                                            if (sQuestManagerExt::getInstance()->isDistributionSituation(scid)) {
                                                bool t3 = sQuestManagerExt::getInstance()->isCycleContentsPlayNow();
                                                if (!t3) {
                                                    return;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    mType = 0;
    mFrame = 0.0f;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
}

void uGUIAnnounce::updateEntryBoardReentry() {
    s32 minMember = static_cast<sNetworkExt*>(sNetwork::getInstance())->mMyBoardInfo.memberNumMin;
    s32 joinMember = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionMemberNum(true);
    nQuest::SCHEDULE_ID scid(sQuestManagerExt::getInstance()->getNowCallEntryBoardScheduleID());
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        if (joinMember < minMember) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryLeader()) {
                if (sQuestManagerExt::getInstance()->isEnableEntryBoard()) {
                    bool t0 = sQuestManagerExt::getInstance()->isDistributionSituation(scid);
                    if (!t0) {
                        mType = 0;
                        mFrame = 0.0f;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
                    }
                } else {
                    mType = 0;
                    mFrame = 0.0f;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
                }
            } else {
                mType = 0;
                mFrame = 0.0f;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
            }
        } else {
            mType = 0;
            mFrame = 0.0f;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
        }
    } else {
        mType = 0;
        mFrame = 0.0f;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
    }
}

void uGUIAnnounce::updateDisableContents() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
            if (sQuestManagerExt::getInstance()->isEnableEntryBoard()) {
                mType = 0;
                mFrame = 0.0f;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
            }
        } else {
            mType = 0;
            mFrame = 0.0f;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
        }
    } else {
        mType = 0;
        mFrame = 0.0f;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
    }
}

void uGUIAnnounce::updateNoSituation() {
    nQuest::SCHEDULE_ID scid(sQuestManagerExt::getInstance()->getNowCallEntryBoardScheduleID());
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
            bool t0 = sQuestManagerExt::getInstance()->isDistributionSituation(scid);
            if (t0) {
                mType = 0;
                mFrame = 0.0f;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
            }
        } else {
            mType = 0;
            mFrame = 0.0f;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
        }
    } else {
        mType = 0;
        mFrame = 0.0f;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateWait);
    }
}

void uGUIAnnounce::updateEndWait() {
    if (mpInstAnim != nullptr) {
        if (mpInstAnim->isAnimationEnd()) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateExit);
        }
    } else {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIAnnounce::updateExit);
    }
}

void uGUIAnnounce::updateExit() {
    end();
}

inline uGUIAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAnnounce::MyDTI uGUIAnnounce::DTI("uGUIAnnounce", &::uGUIBase::DTI, 2736ul, 0u, 0u);

MtObject* uGUIAnnounce::MyDTI::newInstance() const {
    return new (16u) uGUIAnnounce;
}

