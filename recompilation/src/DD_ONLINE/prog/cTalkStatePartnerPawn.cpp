// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cTalkStatePartnerPawn.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cItemParam.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cPawnQuestManager.h"
#include "cQuestMarkerManager.h"
#include "cQuestTask.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "cTalkState.h"
#include "cpComponent.h"
#include "cpPartnerPawn.h"
#include "cpRootComponent.h"
#include "cpTalk.h"
#include "cpTalkPartnerPawn.h"
#include "cpTalkPawn.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "nTalk.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "rWaypoint.h"
#include "rWaypoint2.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sChat.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sReward.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sTalkManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uNpc.h"
#include "uPlayer.h"
#include "uStageMyRoom.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkStatePartnerPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkStatePartnerPawn::MyDTI cTalkStatePartnerPawn::DTI("cTalkStatePartnerPawn", &::cTalkState::DTI, 48ul, 0u, 0u);

MtObject* cTalkStatePartnerPawn::MyDTI::newInstance() const {
    return new (16u) cTalkStatePartnerPawn;
}

void* cTalkStatePartnerPawn::operator new(size_t sz, u32 align) {
    return cTalkStatePartnerPawn::getAllocator()->memAlloc(sz, align, cTalkStatePartnerPawn::DTI.getID());
}

nTalk::TALK_STATE cTalkStatePartnerPawn::getState() const {
    return nTalk::TALK_STATE_PARTNER_PAWN;
}

void cTalkStatePartnerPawn::initialize() {
    this->cTalkState::initialize();
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("MyRoom");
    mpMessage = static_cast<rGUIMessage*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_MYROOM_GMD"), 129u, false));
    sArchiveManager* t2 = sArchiveManager::getInstance();
    ARC_TAGID t3 = rArchiveListArray::convTagId("MyRoom");
    mpSndReq = static_cast<rSoundRequest*>(t2->createRes(t3, rArchiveListArray::convSearchId("RES_ID_ROOM_SNDREQ"), 129u, false));
    if (!sReward::getInstance()->isAvailableReward()) {
        return;
    }
    setRno0(static_cast<u8>(8), static_cast<u8>(0));
}

void cTalkStatePartnerPawn::finalize() {
    this->cTalkState::finalize();
    if (mpMessage != nullptr) {
        mpMessage->release();
        mpMessage = nullptr;
    }
    if (mpSndReq == nullptr) {
        return;
    }
    mpSndReq->release();
    mpSndReq = nullptr;
}

void cTalkStatePartnerPawn::update() {
    this->cTalkState::update();
    u8 t0 = getRno0();
    switch (t0) {
        case 0:
        {
            routineMenu();
            break;
        }
        case 1:
        {
            routineSelect();
            break;
        }
        case 2:
        {
            uDDOModel* t1 = (sTalkManager::mpInstance)->sTalkManager::getTalkTarget();
            if (t1 != nullptr) {
                cpComponent* t2 = t1->mComponentMgr.getRootComponent()->find(cpPartnerPawn::DTI, true, true);
                if (t2 != nullptr) {
                    requestMessageStage(static_cast<cpPartnerPawn*>(t2)->getTalkMessage());
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                } else {
                    requestMessageStage(0u);
                    setRno0(static_cast<u8>(7), static_cast<u8>(0));
                }
            }
            break;
        }
        case 3:
        {
            routinePawn();
            break;
        }
        case 4:
        {
            routineRoom();
            break;
        }
        case 5:
        {
            routinePresent();
            break;
        }
        case 6:
        {
            routineDismissal();
            break;
        }
        case 7:
        {
            if (static_cast<sGUIExt*>(sGUI::mpInstance)->isNpcWindowEnd()) {
                talkEnd();
            }
            break;
        }
        case 8:
        {
            routineReward();
            break;
        }
        case 9:
        {
            routineGetReward();
            break;
        }
        case 10:
        {
            routineGetRewardEdit();
            break;
        }
        case 11:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::mpInstance)->isDispErrorDialog()) {
                talkEnd();
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) void cTalkStatePartnerPawn::routineMenu() {
    DDON_STUB("cTalkStatePartnerPawn::routineMenu")
    /* stub */
}

void cTalkStatePartnerPawn::routineSelect() {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        return;
    }
    s32 select = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1);
    const nTalk::cSelectData* pData = sTalkManager::getInstance()->getSelectData(select);
    if (pData == nullptr) {
        talkEnd();
        return;
    }
    switch (pData->getType()) {
    case nTalk::cSelectData::SELECT_TYPE_QUEST_SELECT:
        setRno0(2, 0);
        break;
    case nTalk::cSelectData::SELECT_TYPE_QUEST:
        static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
        setRno0(3, 0);
        break;
    case nTalk::cSelectData::SELECT_TYPE_FUNCTION:
        static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
        setRno0(4, 0);
        break;
    case nTalk::cSelectData::SELECT_TYPE_TALK:
        setRno0(5, 0);
        break;
    case nTalk::cSelectData::SELECT_TYPE_YESNO:
        if (!sQuestManagerExt::getInstance()->isClearedTutorialQuest(nQuest::QUEST_ID(0x3969440))) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0xe3), 1, nullptr, nullptr, 0, 0, true);
            talkEnd();
        } else if (sQuestManagerExt::getInstance()->isOrderPawnQuest()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1e1), 1, nullptr, nullptr, 0, 0, true);
            talkEnd();
        } else {
            cPawnListParam* pPartnerPawnParam = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnListParamMyPawn(sGame::getInstance()->getPartnerPawnId());
            if (pPartnerPawnParam != nullptr && (pPartnerPawnParam->getState() == cPawnListParam::PAWN_STATE_EXPEDITION_SALLY || pPartnerPawnParam->getState() == cPawnListParam::PAWN_STATE_EXPEDITION_RETURN)) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1ed), 1, nullptr, nullptr, 0, 0, true);
                talkEnd();
            } else if (sReward::getInstance()->isAvailableReward()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x1c3), 1, nullptr, nullptr, 0, 0, true);
                talkEnd();
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
                setRno0(6, 0);
            }
        }
        break;
    case nTalk::cSelectData::SELECT_TYPE_COMMON:
        setNextState(nTalk::TALK_STATE_PAWN_QUEST);
        break;
    default:
        talkEnd();
        break;
    }
}

void cTalkStatePartnerPawn::routinePawn() {
    if (getRno1() == 0) {
        uStageMyRoom* pStage = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageMyRoom();
        if (pStage != nullptr) {
            u32 v0_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength;
            if (v0_1 == 0) {
                talkEnd();
                return;
            } else {
                MtObject* * v0_2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray;
                u32 v0_3 = sGame::getInstance()->getPartnerPawnId();
                u32 i = 0;
                MtObject* v1_5;
                for (;;) {
                    v1_5 = v0_2[i];
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_5) + 8)) != v0_3) {
                        if ((i + 1u) >= v0_1) {
                            talkEnd();
                            return;
                        } else {
                            i = i + 1u;
                        }
                    } else {
                        break;
                    }
                }
                if (v1_5 == nullptr) {
                    talkEnd();
                    return;
                } else {
                    (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(4, pStage->getPartnerPawnId(), 2, static_cast<cPawnListParam*>(v1_5), true);
                    setRno1(static_cast<u8>(1));
                }
            }
        } else {
            talkEnd();
            return;
        }
    }
    if (sMenu::getInstance()->mMenuSubMenu.moveSubMenu() != nMenu::MENU_RET_CONTINUE) {
        setRno0(static_cast<u8>(0), static_cast<u8>(0));
    }
}

void cTalkStatePartnerPawn::routineRoom() {
    uStageMyRoom* pStage = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageMyRoom();
    if (!pStage) {
        talkEnd();
        return;
    }
    switch (getRno1()) {
    case 0:
        pStage->bootFurnitureMenu();
        pStage->setFadeOutUnit(true);
        setRno1(1);
    case 1:
        if (!pStage->isBootFurnitureMenu()) {
            if (sPlayerManager::getInstance()->getMyPlayer()) {
                sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
                param.setCollisionTarget(1, 0x20872020, 1, true);
                MtSphere sph(MtVector3::Zero, 100.0f);
                sCollision::TriangleInfo CollisionResult;
                MtVector3 pos = sPlayerManager::getInstance()->getMyPlayer()->getWorldPos();
                pos.y += 150.0f;
                if (sCollision::getInstance()->castConvex(pos, pos, sph, &CollisionResult, param)) {
                    rWaypoint* pPoint = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getWaypoint();
                    if (pPoint) {
                        f32 minLength = -1.0f;
                        f32 minLengthCol = -1.0f;
                        u32 idx = 0;
                        u32 idxCol = 0;
                        for (u32 i = 0; i < pPoint->mPointList.length(); i++) {
                            rWaypoint::cPoint* pPt = pPoint->mPointList[i];
                            f32 length = (pPt->mPos - sPlayerManager::getInstance()->getMyPlayer()->getWorldPos()).length();
                            if (minLength < 0.0f || length < minLength) {
                                minLength = length;
                                idx = i;
                            }
                            if (minLengthCol < 0.0f || length < minLengthCol) {
                                sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
                                param.setCollisionTarget(1, 0x20070101, 1, true);
                                MtLineSegment sg;
                                sg.p0 = sPlayerManager::getInstance()->getMyPlayer()->getPos();
                                sg.p0.y += 100.0f;
                                sg.p1 = pPt->mPos;
                                sg.p1.y += 100.0f;
                                if (!sCollision::getInstance()->isIntersect(sg, param)) {
                                    minLengthCol = length;
                                    idxCol = i;
                                }
                            }
                        }
                        u32 newIdx = minLengthCol >= 0.0f ? idxCol : idx;
                        sPlayerManager::getInstance()->getMyPlayer()->setPos(pPoint->mPointList[newIdx]->mPos);
                    }
                }
            }
            pStage->checkRoomWear();
            pStage->setFadeOutUnit(false);
            setRno0(0, 0);
        } else {
            if (pStage->isRoomWearCamera()) {
                pStage->setFadeOutUnit(false);
            } else {
                pStage->setFadeOutUnit(true);
            }
            pStage->checkRoomWearTrial();
        }
        break;
    }
}

__attribute__((weak)) void cTalkStatePartnerPawn::routinePresent() {
    DDON_STUB("cTalkStatePartnerPawn::routinePresent")
    /* stub */
}

void cTalkStatePartnerPawn::routineDismissal() {
    u8 t0 = getRno1();
    if (t0 != 2) {
        if (t0 == 1) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1) == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setPartnerPawn(0u);
                    setRno1(static_cast<u8>(2));
                } else {
                    talkEnd();
                }
            }
        } else {
            if (t0 == 0) {
                requestMessageStage(12u);
                sTalkManager::getInstance()->clearSelectData();
                u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
                MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t1, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                sTalkManager::getInstance()->addSelectData(0u, 0u, 49u);
                MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u);
                static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t2, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
                sTalkManager::getInstance()->addSelectData(1u, 1u, 49u);
                setRno1(static_cast<u8>(1));
            }
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[518] == sNetworkExt::NET_STAT_ERROR) {
            setRno0(static_cast<u8>(11), static_cast<u8>(0));
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[518] == sNetworkExt::NET_STAT_SUCCESS) {
                talkEnd();
            }
        }
    }
}

void cTalkStatePartnerPawn::routineReward() {
    uStageMyRoom* pStage = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageMyRoom();
    if (pStage != nullptr) {
        mRewardType = sReward::getInstance()->getNextRewardType();
        mRewardNo = sReward::getInstance()->getNextRewardNo();
        if (mRewardType == 1) {
            if (pStage->mIsRewardEditOK) {
                setRno0(static_cast<u8>(10), static_cast<u8>(0));
            } else {
                requestMessageStage(11u);
                setRno0(static_cast<u8>(7), static_cast<u8>(0));
            }
        } else {
            setRno0(static_cast<u8>(9), static_cast<u8>(0));
        }
    } else {
        talkEnd();
    }
}

void cTalkStatePartnerPawn::routineGetReward() {
    u8 t0 = getRno1();
    if (t0 != 2) {
        if (t0 == 1) {
            if (sReward::getInstance()->isFinishReceiveReward()) {
                if (sReward::getInstance()->mStatusReceiveReward == 4) {
                    setRno0(static_cast<u8>(11), static_cast<u8>(0));
                } else {
                    requestMessageStage(3u);
                    setRno1(static_cast<u8>(2));
                }
            }
        } else {
            if (t0 == 0) {
                sReward::getInstance()->requestReceiveReward(false);
                setRno1(static_cast<u8>(1));
            }
        }
    } else {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
            uDDOModel* t1 = (sTalkManager::mpInstance)->sTalkManager::getTalkTarget();
            if (t1 != nullptr) {
                cpComponent* t2 = t1->mComponentMgr.getRootComponent()->find(cpPartnerPawn::DTI, true, true);
                if (t2 != nullptr) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t2) + 217) = 1;
                }
                if (mRewardType != 2) {
                    if (mRewardType == 4) {
                        sGUI* t3 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t3)->requestAnnounce(static_cast<sGUIExt*>(t3)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t3)->getMsgCommonDialog(), 459u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        sChat* t4 = sChat::getInstance();
                        t4->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 459u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        talkEnd();
                    } else {
                        if (mRewardType == 3) {
                            sGUI* t7 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t7)->requestAnnounce(static_cast<sGUIExt*>(t7)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t7)->getMsgCommonDialog(), 460u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            sChat* t8 = sChat::getInstance();
                            t8->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 460u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                            talkEnd();
                        } else {
                            talkEnd();
                        }
                    }
                } else {
                    sGUI* t5 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t5)->requestAnnounce(static_cast<sGUIExt*>(t5)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t5)->getMsgCommonDialog(), 461u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    sChat* t6 = sChat::getInstance();
                    t6->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 461u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                    talkEnd();
                }
            } else {
                if (mRewardType != 2) {
                    if (mRewardType == 4) {
                        sGUI* t3 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t3)->requestAnnounce(static_cast<sGUIExt*>(t3)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t3)->getMsgCommonDialog(), 459u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        sChat* t4 = sChat::getInstance();
                        t4->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 459u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        talkEnd();
                    } else {
                        if (mRewardType == 3) {
                            sGUI* t7 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t7)->requestAnnounce(static_cast<sGUIExt*>(t7)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t7)->getMsgCommonDialog(), 460u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            sChat* t8 = sChat::getInstance();
                            t8->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 460u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                            talkEnd();
                        } else {
                            talkEnd();
                        }
                    }
                } else {
                    sGUI* t5 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t5)->requestAnnounce(static_cast<sGUIExt*>(t5)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t5)->getMsgCommonDialog(), 461u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    sChat* t6 = sChat::getInstance();
                    t6->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 461u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                    talkEnd();
                }
            }
        }
    }
}

void cTalkStatePartnerPawn::routineGetRewardEdit() {
    u8 t0 = getRno1();
    switch (t0) {
        case 0:
        {
            requestMessageStage(4u);
            sTalkManager::getInstance()->clearSelectData();
            u32 uFinalPageIdx = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowFinalPageIdx();
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 6u);
            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t1, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
            sTalkManager::getInstance()->addSelectData(0u, 0u, 49u);
            MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpMessage, 7u);
            static_cast<sGUIExt*>(sGUI::getInstance())->addNpcWindowChoiceInfo(t2, 0u, nHuman::JOB_ID_NONE, static_cast<s32>(uFinalPageIdx), true);
            sTalkManager::getInstance()->addSelectData(1u, 1u, 49u);
            setRno1(static_cast<u8>(1));
            break;
        }
        case 1:
        {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
                sReward::getInstance()->requestReceiveReward(false);
                s32 t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getNpcWindowChoiceSelectedPos(-1);
                if (t3 == 1) {
                    setRno1(static_cast<u8>(3));
                } else {
                    if (t3 == 0) {
                        setRno1(static_cast<u8>(2));
                    } else {
                        talkEnd();
                    }
                }
            }
            break;
        }
        case 2:
        {
            if (sReward::getInstance()->isFinishReceiveReward()) {
                if (sReward::getInstance()->mStatusReceiveReward == 4) {
                    setRno0(static_cast<u8>(11), static_cast<u8>(0));
                } else {
                    uStageMyRoom* pStage = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageMyRoom();
                    if (pStage != nullptr) {
                        pStage->mIsRewardEditOK = false;
                        if (getRno1() == 2) {
                            requestMessageStage(5u);
                            setRno1(static_cast<u8>(4));
                        } else {
                            requestMessageStage(6u);
                            setRno1(static_cast<u8>(4));
                        }
                    } else {
                        if (getRno1() == 2) {
                            requestMessageStage(5u);
                            setRno1(static_cast<u8>(4));
                        } else {
                            requestMessageStage(6u);
                            setRno1(static_cast<u8>(4));
                        }
                    }
                }
            }
            break;
        }
        case 3:
        {
            if (sReward::getInstance()->isFinishReceiveReward()) {
                if (sReward::getInstance()->mStatusReceiveReward == 4) {
                    setRno0(static_cast<u8>(11), static_cast<u8>(0));
                } else {
                    uStageMyRoom* pStage = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageMyRoom();
                    if (pStage != nullptr) {
                        pStage->mIsRewardEditOK = false;
                        if (getRno1() == 2) {
                            requestMessageStage(5u);
                            setRno1(static_cast<u8>(4));
                        } else {
                            requestMessageStage(6u);
                            setRno1(static_cast<u8>(4));
                        }
                    } else {
                        if (getRno1() == 2) {
                            requestMessageStage(5u);
                            setRno1(static_cast<u8>(4));
                        } else {
                            requestMessageStage(6u);
                            setRno1(static_cast<u8>(4));
                        }
                    }
                }
            }
            break;
        }
        case 4:
        {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
                uDDOModel* t4 = (sTalkManager::mpInstance)->sTalkManager::getTalkTarget();
                if (t4 != nullptr) {
                    cpComponent* t5 = t4->mComponentMgr.getRootComponent()->find(cpPartnerPawn::DTI, true, true);
                    if (t5 != nullptr) {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t5) + 217) = 1;
                        sGUI* t6 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t6)->requestAnnounce(static_cast<sGUIExt*>(t6)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t6)->getMsgCommonDialog(), 458u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        sChat* t7 = sChat::getInstance();
                        t7->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 458u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        talkEnd();
                    } else {
                        sGUI* t6 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t6)->requestAnnounce(static_cast<sGUIExt*>(t6)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t6)->getMsgCommonDialog(), 458u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        sChat* t7 = sChat::getInstance();
                        t7->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 458u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        talkEnd();
                    }
                } else {
                    sGUI* t6 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t6)->requestAnnounce(static_cast<sGUIExt*>(t6)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t6)->getMsgCommonDialog(), 458u), 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    sChat* t7 = sChat::getInstance();
                    t7->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 458u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                    talkEnd();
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

void cTalkStatePartnerPawn::requestMessageStage(u32 no) {
    cpTalkPartnerPawn* pTalkCp = static_cast<cpTalkPartnerPawn*>(sTalkManager::getInstance()->getTalkComponent());
    if (pTalkCp == nullptr) {
        return;
    }
    cTalkMsgData& MsgData = pTalkCp->cpTalkPawn::getTalkMsgData(1u);
    MsgData.setDispGrpNo(no);
    static_cast<sGUIExt*>(sGUI::getInstance())->restartNpcWindow();
    sGUI* t0 = sGUI::getInstance();
    MtString::STRING* t1 = pTalkCp->mName.value;
    static_cast<sGUIExt*>(t0)->setNpcWindowInfo(pTalkCp->mName.ptr(), sTalkManager::getInstance()->getNpcSex(), 0u, false);
    sTalkManager::getInstance()->setNpcWindowText(MsgData);
}

cTalkStatePartnerPawn::cTalkStatePartnerPawn() {
    mRewardType = 0;
    mRewardNo = 0;
    mpSndReq = nullptr;
    mpMessage = nullptr;
    mGreetingMesNo = -1;
}

cTalkStatePartnerPawn::~cTalkStatePartnerPawn() {
}

void cTalkStatePartnerPawn::createProperty(MtPropertyList& s) {
}

const MtDTI& cTalkStatePartnerPawn::getDTI() const {
    return cTalkStatePartnerPawn::DTI;
}

template MtTypedArray<CDataItemUIDList>::~MtTypedArray();

