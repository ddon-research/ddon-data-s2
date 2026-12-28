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
#include "aStage.h"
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
#include "nNet.h"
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

inline uGUIAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIAnnounce::MyDTI uGUIAnnounce::DTI("uGUIAnnounce", &::uGUIBase::DTI, 2736ul, 0u, 0u);

MtObject* uGUIAnnounce::MyDTI::newInstance() const {
    return new (16u) uGUIAnnounce;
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

void uGUIAnnounce::updateInit() {
    if (!mIsStart) {
        return;
    }
    cGUIUtility::setAnalyzeTag(mpObjMsg, mIsAnalyze);
    setObjectMessage(mpObjMsg, mText.ptr(), 0, false);
    setSequenceId(mpInstAnim, 2, true);
    adjustWindowSize();
    adjustWindowColor();
    setDraw(true);
    switch (mType) {
    case TYPE_NO_LEADER:
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2)) != nullptr && static_cast<aStage*>(sArea::getInstance()->getArea(2))->mPlDeadFlow.isMovePlDeadFlow()) {
            setDraw(false);
        }
    case TYPE_ENTRYBOARD_READY:
    case TYPE_ENTRYBOARD_DEPART:
    case TYPE_ENTRYBOARD_REENTRY:
    case TYPE_DISABLE_CONTENTS:
    case TYPE_NO_SITUATION:
        if (mpINST_Null_all != nullptr) {
            const f32 y = mpINST_Null_all->getPositionY() - 64.0f;
            mpINST_Null_all->setPositionY(y);
            replacePriority(sGUIExt::PRIOGRP_VARIABLE);
        }
        break;
    case TYPE_RETRY:
        if (mpINST_Null_all != nullptr) {
            const f32 y = mpINST_Null_all->getPositionY() + 108.0f;
            mpINST_Null_all->setPositionY(y);
        }
        break;
    }
    setNextFunc(&uGUIAnnounce::updateWait);
}

void uGUIAnnounce::updateWait() {
    mFrame -= sWorkRate::getInstance()->getGameDeltaTime();
    if (0.0f >= mFrame) {
        switch (mType) {
        default:
            setSequenceId(mpInstAnim, 3, true);
            adjustWindowSize();
            adjustWindowColor();
            setNextFunc<uGUIAnnounce>(&uGUIAnnounce::updateEndWait);
            break;
        case TYPE_ANY_KEY:
            setNextFunc<uGUIAnnounce>(&uGUIAnnounce::updateKeyWait);
            break;
        case TYPE_INFINIT:
        case TYPE_RETRY:
            setNextFunc<uGUIAnnounce>(&uGUIAnnounce::updateInfinit);
            break;
        case TYPE_NO_LEADER:
            setNextFunc<uGUIAnnounce>(&uGUIAnnounce::updateNoLeader);
            break;
        case TYPE_ENTRYBOARD_READY:
            setNextFunc<uGUIAnnounce>(&uGUIAnnounce::updateEntryBoardReady);
            break;
        case TYPE_ENTRYBOARD_DEPART:
            setNextFunc<uGUIAnnounce>(&uGUIAnnounce::updateEntryBoardDepart);
            break;
        case TYPE_ENTRYBOARD_REENTRY:
            setNextFunc<uGUIAnnounce>(&uGUIAnnounce::updateEntryBoardReentry);
            break;
        case TYPE_DISABLE_CONTENTS:
            setNextFunc<uGUIAnnounce>(&uGUIAnnounce::updateDisableContents);
            break;
        case TYPE_NO_SITUATION:
            setNextFunc<uGUIAnnounce>(&uGUIAnnounce::updateNoSituation);
            break;
        }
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

void uGUIAnnounce::updateKeyWait() {
    if (static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getBtnInfoOn()) {
        mType = 0;
        mFrame = 90.0f;
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIAnnounce::updateWait);
    }
}

void uGUIAnnounce::updateInfinit() {
}

void uGUIAnnounce::updateNoLeader() {
    u32 changeSeq = 0;
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && static_cast<aStage*>(sArea::getInstance()->getArea(2)) != nullptr && static_cast<aStage*>(sArea::getInstance()->getArea(2))->mPlDeadFlow.isMovePlDeadFlow()) {
        if (mpInstAnim != nullptr && mpInstAnim->getSequenceId() == 2) {
            changeSeq = mpInstAnim->isAnimationEnd() ? 3 : 0;
        }
    } else if (isDraw()) {
        if (mpInstAnim != nullptr && mpInstAnim->getSequenceId() == 3) {
            changeSeq = mpInstAnim->isAnimationEnd() ? 2 : 0;
        }
    } else {
        setDraw(true);
        changeSeq = 2;
    }
    if (mpInstAnim != nullptr && changeSeq != 0) {
        setSequenceId(mpInstAnim, changeSeq, true);
        adjustWindowSize();
        adjustWindowColor();
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLeaderMemberIndex() != -1 || !sGame::getInstance()->isParty() || (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true) && (!sQuestManagerExt::getInstance()->isEnableEntryBoard() || !sQuestManagerExt::getInstance()->isDistributionSituation(nQuest::SCHEDULE_ID(sQuestManagerExt::getInstance()->getNowCallEntryBoardScheduleID()))))) {
        mType = 0;
        mFrame = 0.0f;
        setNextFunc(&uGUIAnnounce::updateWait);
    }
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
    nNet::stEntryBoardItemInfo& info = static_cast<sNetworkExt*>(sNetwork::getInstance())->mMyBoardInfo;
    s32 minMember = info.memberNumMin;
    s32 joinMember = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionMemberNum(true);
    nQuest::SCHEDULE_ID scid(sQuestManagerExt::getInstance()->getNowCallEntryBoardScheduleID());
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true) && !(minMember == 0 || joinMember < minMember || joinMember == 0)) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLeaderMemberIndex() != -1) {
            if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->mGuardData.mJmpStatus == 0) {
                if (!static_cast<sGUIExt*>(sGUI::getInstance())->mIsEntryDepart) {
                    if (sQuestManagerExt::getInstance()->isEnableEntryBoard()) {
                        if (sQuestManagerExt::getInstance()->isDistributionSituation(scid) && !sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
                            return;
                        }
                    }
                }
            }
        }
    }
    mType = TYPE_AUTO_END;
    mFrame = 0.0f;
    setNextFunc(&uGUIAnnounce::updateWait);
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

void uGUIAnnounce::updateExit() {
    end();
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

const MtDTI& uGUIAnnounce::getDTI() const {
    return uGUIAnnounce::DTI;
}

