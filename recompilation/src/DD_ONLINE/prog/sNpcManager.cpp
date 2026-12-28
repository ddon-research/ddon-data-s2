// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "sNpcManager.h"
#include "Protocol/PacketData/JobMaster.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCharSet.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cEquipData.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "../../XFramework/cUnit.h"
#include "cpBakeJoint.h"
#include "cpBakeJointHuman.h"
#include "cpEquip.h"
#include "cpObjCollision.h"
#include "nCastUtility.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nNpc.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "rHumanEnemyParam.h"
#include "rJobMasterCtrl.h"
#include "rMsgSet.h"
#include "rNPCEmoMyRoom.h"
#include "rNPCMotMyRoom.h"
#include "rNPCMotionSet.h"
#include "rNpcConstItem.h"
#include "rNpcCustomSkill.h"
#include "rNpcIsNoSetPS3.h"
#include "rNpcIsUseJobParamEx.h"
#include "rNpcLedgerList.h"
#include "rNpcMeetingPlace.h"
#include "rkThinkData.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sClanKyoten.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMyRoom.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uNpc.h"
#include "uStageMyRoom.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nNpc { extern const u32 PAWN_ID_INVALID; }
using u32 = unsigned int;
namespace nNpc { extern const u32 commonVoiceLoadDataNum; }

namespace nNpc {
extern const nNpc::FuncReleaseTable FuncReleaseTbl[1] = {
    {50, 37},
};
}

namespace nNpc {
extern const nNpc::purposeVoiceLoadTbl commonVoiceLoadData[36] = {
    {1, 0},
    {35, 0},
    {36, 0},
    {2, 1},
    {37, 1},
    {38, 1},
    {3, 2},
    {39, 2},
    {40, 2},
    {67, 3},
    {87, 3},
    {88, 3},
    {68, 4},
    {89, 4},
    {90, 4},
    {69, 5},
    {91, 5},
    {92, 5},
    {4, 6},
    {41, 6},
    {42, 6},
    {5, 7},
    {43, 7},
    {44, 7},
    {6, 8},
    {45, 8},
    {46, 8},
    {70, 9},
    {93, 9},
    {94, 9},
    {71, 10},
    {95, 10},
    {96, 10},
    {72, 11},
    {97, 11},
    {98, 11},
};
}

namespace nNpc {
extern const nNpc::voiceLoadTbl voiceCateArcLoadData[12] = {
    {0, "npvt_m_01"},
    {1, "npvt_m_02"},
    {2, "npvt_m_03"},
    {3, "npvt_m_04"},
    {4, "npvt_m_05"},
    {5, "npvt_m_06"},
    {6, "npvt_f_01"},
    {7, "npvt_f_02"},
    {8, "npvt_f_03"},
    {9, "npvt_f_04"},
    {10, "npvt_f_05"},
    {11, "npvt_f_06"},
};
}

sNpcManager* sNpcManager::mpInstance;

inline sNpcManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sNpcManager::MyDTI sNpcManager::DTI("sNpcManager", &::sUnitManager::DTI, 1384ul, 0u, 0u);

MtObject* sNpcManager::MyDTI::newInstance() const {
    return new (16u) sNpcManager;
}

void* sNpcManager::operator new(size_t sz, u32 align) {
    return sNpcManager::getAllocator()->memAlloc(sz, align, sNpcManager::DTI.getID());
}

sNpcManager::sNpcManager() {
    mIsDispNpcId = false;
    mDispLineNpcId = 0;
    memset(static_cast<void*>(&mpLedgerList), 0, 288ul);
    sNpcManager::mpInstance = this;
    mpNPCEmoMyRoom = nullptr;
    mpNPCMotMyRoom = nullptr;
    mReqChangeEquipMyRoom = -1;
    mpChangeEquipNpc = nullptr;
    init();
    mNoraPawnIdNum = 100;
    mpNoraPawnIdList = nullptr;
    mIsRegisterdNoraPawnList = false;
    mExMotTicket = sArchiveManager::INVALID_TICKET;
    mLiteTicket = mExMotTicket;
    mFullTicket = mLiteTicket;
    mFsmTicket = mFullTicket;
    mCommonVoiceTicket[0] = mFsmTicket;
    mCommonVoiceTicket[1] = mCommonVoiceTicket[0];
    mCommonVoiceTicket[2] = mCommonVoiceTicket[1];
    mCommonVoiceTicket[3] = mCommonVoiceTicket[2];
    mCommonVoiceTicket[4] = mCommonVoiceTicket[3];
    mCommonVoiceTicket[5] = mCommonVoiceTicket[4];
    mCommonVoiceTicket[6] = mCommonVoiceTicket[5];
    mCommonVoiceTicket[7] = mCommonVoiceTicket[6];
    mCommonVoiceTicket[8] = mCommonVoiceTicket[7];
    mCommonVoiceTicket[9] = mCommonVoiceTicket[8];
    mCommonVoiceTicket[10] = mCommonVoiceTicket[9];
    mCommonVoiceTicket[11] = mCommonVoiceTicket[10];
    mpNpcMeetingPlace = nullptr;
    mpNpcIsNoSetPS3 = nullptr;
    mpNpcIsUseJobParamEx = nullptr;
}

sNpcManager::~sNpcManager() {
    releaseResource();
    if (mpNpcClassNameMsg != nullptr) {
        mpNpcClassNameMsg->release();
        mpNpcClassNameMsg = nullptr;
    }
    if (mpNpcNameMsg != nullptr) {
        mpNpcNameMsg->release();
        mpNpcNameMsg = nullptr;
    }
    if (mpLedgerList != nullptr) {
        mpLedgerList->release();
        mpLedgerList = nullptr;
    }
    if (mpNpcMeetingPlace != nullptr) {
        mpNpcMeetingPlace->release();
        mpNpcMeetingPlace = nullptr;
    }
    sNpcManager::mpInstance = nullptr;
    MtMemoryAllocator::getAllocator(sNpcManager::DTI)->memFree(static_cast<void*>(mpNoraPawnIdList));
    mpNoraPawnIdList = nullptr;
    mIsRegisterdNoraPawnList = false;
    sArchiveManager::getInstance()->returnTicket(mExMotTicket);
}

void sNpcManager::releaseResource() {
    for (u32 i = 0; i < 9; i++) {
        mPawnTalkData[i].reset();
    }
    releaseExMotArc();
    if (mLiteTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mLiteTicket);
        mLiteTicket = sArchiveManager::INVALID_TICKET;
    }
    if (mFullTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mFullTicket);
        mFullTicket = sArchiveManager::INVALID_TICKET;
    }
    if (mFsmTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mFsmTicket);
        mFsmTicket = sArchiveManager::INVALID_TICKET;
    }
    if (mpNPCMotionSet != nullptr) {
        mpNPCMotionSet->release();
        mpNPCMotionSet = nullptr;
    }
    for (u32 i = 0; i < 10; i++) {
        if (mpThinkData[i] != nullptr) {
            mpThinkData[i]->release();
            mpThinkData[i] = nullptr;
        }
        if (mpJobParam[i] != nullptr) {
            mpJobParam[i]->release();
            mpJobParam[i] = nullptr;
        }
        if (mpJobParamEx[i] != nullptr) {
            mpJobParamEx[i]->release();
            mpJobParamEx[i] = nullptr;
        }
    }
    if (mpNpcCustomSkill != nullptr) {
        mpNpcCustomSkill->release();
        mpNpcCustomSkill = nullptr;
    }
    if (mpNpcConstItem != nullptr) {
        mpNpcConstItem->release();
        mpNpcConstItem = nullptr;
    }
    if (mpNpcMeetingPlace != nullptr) {
        mpNpcMeetingPlace->release();
        mpNpcMeetingPlace = nullptr;
    }
    clearNoraPawnList();
    if (mpNpcIsNoSetPS3 != nullptr) {
        mpNpcIsNoSetPS3->release();
        mpNpcIsNoSetPS3 = nullptr;
    }
    if (mpNpcIsUseJobParamEx != nullptr) {
        mpNpcIsUseJobParamEx->release();
        mpNpcIsUseJobParamEx = nullptr;
    }
}

void sNpcManager::clearNoraPawnList() {
    sNpcManager::getAllocator()->memFree(static_cast<void*>(mpNoraPawnIdList));
    mpNoraPawnIdList = nullptr;
    mIsRegisterdNoraPawnList = false;
}

void sNpcManager::createProperty(MtPropertyList& s) {
    this->sUnitManager::createProperty(s);
}

MtUI* sNpcManager::createUI(MtProperty& prop) {
    return this->sUnitManager::createUI(prop);
}

void sNpcManager::move() {
    if (!mIsRegisterdNoraPawnList && static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_NORA_PAWN_LIST) == sNetworkExt::NET_STAT_SUCCESS) {
        initNoraPawnIdList();
    }
    npcSyncLoad();
    releaseCommonVoiceArc();
    sUnitManager::move();
}

void sNpcManager::initNoraPawnIdList() {
    clearNoraPawnList();
    mNoraPawnIdNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRegisterdPawnList.length();
    if (mNoraPawnIdNum != 0) {
        mpNoraPawnIdList = static_cast<u32*>(getAllocator()->memAlloc(mNoraPawnIdNum * sizeof(u32), 16));
        for (u32 i = 0; i < mNoraPawnIdNum; i++) {
            mpNoraPawnIdList[i] = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRegisterdPawnList[i]->m_nPawnId;
        }
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearRegisterdPawnList();
    }
    mIsRegisterdNoraPawnList = true;
}

void sNpcManager::npcSyncLoad() {
    // Approximate from the ELF
    if (mpChangeEquipNpc != nullptr) {
        if (!mpChangeEquipNpc->isEnable()) {
            mpChangeEquipNpc = nullptr;
        }
    }
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isMyRoomStage()) {
            u32 num = getUnitNum();
            if (num != 0) {
                u32 v0_0 = num;
                for (unsigned int i0_3 = 1;;) {
                    if ((i0_3 - 1u) < v0_0) {
                        MtObject* t0 = mRefArray.getBuffer()[static_cast<int>(i0_3 - 1u)];
                        if (t0 != nullptr) {
                            uHuman* pNpc = static_cast<uHuman*>(t0);
                            if (static_cast<uBaseModel*>(t0)->isEnable()) {
                                if (static_cast<uDDOModel*>(t0)->getCtrl()->getNpcId() == 7100) {
                                    cContextInstance* t1 = static_cast<uDDOModel*>(t0)->getCtrl()->getContextInst();
                                    if (t1 != nullptr) {
                                        cPlayerLoadManager& t2 = cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1));
                                        switch (t2.mPlayerLoadStatus) {
                                            case 0:
                                            {
                                                if (t0 == mpChangeEquipNpc) {
                                                    if (mReqChangeEquipMyRoom > -1) {
                                                        cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 1;
                                                        if (cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).isPlLoad(t1)) {
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 1;
                                                            if (pNpc->isBaked()) {
                                                                cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 2;
                                                                if (pNpc->mpBakeJoint != nullptr) {
                                                                    pNpc->mpBakeJoint->releaseBake();
                                                                    return;
                                                                } else {
                                                                    return;
                                                                }
                                                            } else {
                                                                return;
                                                            }
                                                        } else {
                                                            return;
                                                        }
                                                    } else {
                                                        if (cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).isPlLoad(t1)) {
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 1;
                                                            if (pNpc->isBaked()) {
                                                                cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 2;
                                                                if (pNpc->mpBakeJoint != nullptr) {
                                                                    pNpc->mpBakeJoint->releaseBake();
                                                                    return;
                                                                } else {
                                                                    return;
                                                                }
                                                            } else {
                                                                return;
                                                            }
                                                        } else {
                                                            return;
                                                        }
                                                    }
                                                } else {
                                                    if (cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).isPlLoad(t1)) {
                                                        cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 1;
                                                        if (pNpc->isBaked()) {
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 2;
                                                            if (pNpc->mpBakeJoint != nullptr) {
                                                                pNpc->mpBakeJoint->releaseBake();
                                                                return;
                                                            } else {
                                                                return;
                                                            }
                                                        } else {
                                                            return;
                                                        }
                                                    } else {
                                                        return;
                                                    }
                                                }
                                                break;
                                            }
                                            case 1:
                                            {
                                                if (pNpc->isBaked()) {
                                                    cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 2;
                                                    if (pNpc->mpBakeJoint != nullptr) {
                                                        pNpc->mpBakeJoint->releaseBake();
                                                        return;
                                                    } else {
                                                        return;
                                                    }
                                                } else {
                                                    return;
                                                }
                                                break;
                                            }
                                            case 2:
                                            {
                                                if (pNpc->mpBakeJoint->mBakeReleaseReq) {
                                                    return;
                                                } else {
                                                    if (t0 == mpChangeEquipNpc) {
                                                        if (mReqChangeEquipMyRoom > -1) {
                                                            setChangeEquipMyRoom();
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).loadRequest(t1, static_cast<rCharacterEdit*>(nullptr), 1u);
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).condisionReset(t1);
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 3;
                                                            return;
                                                        } else {
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).loadRequest(t1, static_cast<rCharacterEdit*>(nullptr), 1u);
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).condisionReset(t1);
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 3;
                                                            return;
                                                        }
                                                    } else {
                                                        cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).loadRequest(t1, static_cast<rCharacterEdit*>(nullptr), 1u);
                                                        cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).condisionReset(t1);
                                                        cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 3;
                                                        return;
                                                    }
                                                }
                                                break;
                                            }
                                            case 3:
                                            {
                                                if (!cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).isLoadFinish()) {
                                                    return;
                                                } else {
                                                    cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).loadComplete(pNpc, static_cast<cContextInstHm*>(t1));
                                                    cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 4;
                                                    mpChangeEquipNpc = nullptr;
                                                    mReqChangeEquipMyRoom = -1;
                                                    return;
                                                }
                                                break;
                                            }
                                            case 4:
                                            {
                                                if (t0 == mpChangeEquipNpc) {
                                                    if (mReqChangeEquipMyRoom > -1) {
                                                        cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 1;
                                                        if (!cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).isPlLoad(t1)) {
                                                            return;
                                                        } else {
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).killWeapon(pNpc, t1);
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 0;
                                                            return;
                                                        }
                                                    } else {
                                                        if (!cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).isPlLoad(t1)) {
                                                            return;
                                                        } else {
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).killWeapon(pNpc, t1);
                                                            cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 0;
                                                            return;
                                                        }
                                                    }
                                                } else {
                                                    if (!cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).isPlLoad(t1)) {
                                                        return;
                                                    } else {
                                                        cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).killWeapon(pNpc, t1);
                                                        cContextInterface::getPlayerLoadMgr(static_cast<cContextInstHm*>(t1)).mPlayerLoadStatus = 0;
                                                        return;
                                                    }
                                                }
                                                break;
                                            }
                                            default:
                                            {
                                                return;
                                            }
                                        }
                                    } else {
                                        return;
                                    }
                                } else {
                                    if (i0_3 >= num) {
                                        break;
                                    } else {
                                        v0_0 = getUnitNum();
                                        i0_3 += 1u;
                                    }
                                }
                            } else {
                                if (i0_3 >= num) {
                                    break;
                                } else {
                                    v0_0 = getUnitNum();
                                    i0_3 += 1u;
                                }
                            }
                        } else {
                            if (i0_3 >= num) {
                                break;
                            } else {
                                v0_0 = getUnitNum();
                                i0_3 += 1u;
                            }
                        }
                    } else {
                        if (i0_3 >= num) {
                            break;
                        } else {
                            v0_0 = getUnitNum();
                            i0_3 += 1u;
                        }
                    }
                }
            }
        }
    }
}

void sNpcManager::setChangeEquipMyRoom() {
        if (mpChangeEquipNpc == nullptr || !mpChangeEquipNpc->isEnable()) {
            mpChangeEquipNpc = nullptr;
            mReqChangeEquipMyRoom = -1;
            return;
        }
    uStageMyRoom* pStage = nullptr;
        if (sArea::getInstance()->getArea(2) != nullptr) {
            pStage = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageMyRoom();
        }
        if (pStage == nullptr) {
            return;
        }
        cContextInstHm* pContext = static_cast<cContextInstHm*>(mpChangeEquipNpc->getCtrl()->getContextInst());
        for (u32 i = nCharacterData::EQUIP_SLOT_PROTECTOR_TOP; i <= nCharacterData::EQUIP_SLOT_ACCESSORY; i++) {
            u32 idx = i - nCharacterData::EQUIP_SLOT_PROTECTOR_TOP;
            if (mReqChangeEquipMyRoom == 0) {
                cItemParam* pItemParam = &pStage->mItemParam[1][idx];
                cContextInterface::setEquipData(pContext, i, pItemParam, 0);
                cContextInterface::setEquipData(pContext, i, pItemParam, 1);
                cContextInterface::getContextEquip(pContext).setEquipCondition(i, true);
            } else {
                u16 itemNo = sMyRoom::getInstance()->getResRoomWear(mReqChangeEquipMyRoom - 1, i, mpChangeEquipNpc->getSex());
                cItemParam itemParam;
                itemParam.setItemNo(itemNo);
                cContextInterface::setEquipData(pContext, i, &itemParam, 0);
                cContextInterface::setEquipData(pContext, i, &itemParam, 1);
                cContextInterface::getContextEquip(pContext).setEquipCondition(i, true);
            }
        }
        for (u32 i = nCharacterData::EQUIP_SLOT_PROTECTOR_TOP; i <= nCharacterData::EQUIP_SLOT_ACCESSORY; i++) {
            if (cContextInterface::getContextEquip(pContext).getEquipCondition(i)) {
                mpChangeEquipNpc->mpEquip->removeEquip(static_cast<nCharacterData::EQUIP_SLOT_TYPE>(i));
            }
        }
}

void sNpcManager::clearChangeEquipMyRoom() {
    mpChangeEquipNpc = nullptr;
    mReqChangeEquipMyRoom = -1;
}

estUnitType<uDDOModel, void> sNpcManager::createUnit(u32 unique_id, u32 unitID, bool IsCreateLightComp, bool IsPartnerPawn) {
    cUseCompNpc info;
    info.mIsCreateLightComp = IsCreateLightComp;
    info.mIsPartnerPawn = IsPartnerPawn;
    // workaround
    uNpc* pNpc = static_cast<uNpc*>(sUnitManager::createUnit(uNpc::DTI, unique_id, sUnitExt::ML_NPC, sUnitExt::GPT_NPC, ADD_TYPE_BOTTOM, &info).mpUnit);
    return estUnitType<uDDOModel, void>(pNpc);
}

uNpc* sNpcManager::getNpcUnit(u32 npcId) {
    const u32 unitNum = getUnitNum();
    for (u32 i = 0; i < unitNum; i++) {
        uNpc* pNpc = getUnit<uNpc>(i);
        if (pNpc != nullptr) {
            if (pNpc->getNpcId() == npcId) {
                return pNpc;
            }
        }
    }
    return nullptr;
}

MT_CTSTR sNpcManager::getNpcName(u32 NpcId) {
    setUTF8Msg(mNameError, "未登録[No.%04d]", NpcId);
    if (NpcId == 7100) {
        u32 v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength;
        if (v0_0 != 0) {
            u32 v0_1 = sGame::getInstance()->getPartnerPawnId();
            MtObject* * v0_2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray;
            for (unsigned int i0_3 = 0;;) {
                cPawnListParam* pPawnParam = static_cast<cPawnListParam*>(v0_2[static_cast<int>(i0_3)]);
                if (pPawnParam->m_nPawnId == static_cast<int>(v0_1)) {
                    if (pPawnParam != nullptr) {
                        return pPawnParam->m_wstrName.ptr();
                    } else {
                        break;
                    }
                } else {
                    if ((i0_3 + 1u) < v0_0) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    if (mpLedgerList != nullptr) {
        const rNpcLedgerList::cItem* t0 = mpLedgerList->searchNpcInfo(NpcId);
        if (t0 != nullptr) {
            if (mpNpcNameMsg != nullptr) {
                u32 t1 = t0->getNameId();
                rGUIMessage* t2 = mpNpcNameMsg;
                if (t1 < t2->mMessageNum) {
                    return t2->getMessage(t0->getNameId());
                }
            }
        }
    }
    return mNameError.ptr();
}

void sNpcManager::setUTF8Msg(MtString& dst, MT_CTSTR src_format, ...) {
    char src_temp[128];
    va_list marker;
    va_start(marker, src_format);
    vsnprintf(src_temp, sizeof(src_temp), src_format, marker);
    va_end(marker);
    const u32 length = static_cast<u32>(strlen(src_temp));
    if (MtCharset::estimateCharEncoding(src_temp, length) == MtCharset::ET_SJIS) {
        char buf[128];
        MtCharset::convertSJIStoUTF8(src_temp, length, buf, sizeof(buf));
        dst = buf;
    } else {
        dst = src_temp;
    }
}

u32 sNpcManager::getNpcUnitType(u32 NpcId) {
    if (mpLedgerList != nullptr) {
        const rNpcLedgerList::cItem* pNpcInfo = mpLedgerList->searchNpcInfo(NpcId);
        if (pNpcInfo != nullptr) {
            return pNpcInfo->getUnitType();
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 sNpcManager::getNpcVoiceType(u32 NpcId) {
    if (mpLedgerList != nullptr) {
        const rNpcLedgerList::cItem* pNpcInfo = mpLedgerList->searchNpcInfo(NpcId);
        if (pNpcInfo != nullptr) {
            return pNpcInfo->getVoiceType();
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

MT_CTSTR sNpcManager::getNpcClassName(u32 NpcId) {
    if (mpLedgerList != nullptr) {
        const rNpcLedgerList::cItem* pNpcInfo = mpLedgerList->searchNpcInfo(NpcId);
        if (pNpcInfo != nullptr) {
            if (mpNpcClassNameMsg != nullptr) {
                if (pNpcInfo->getClassNameId() != 0) {
                    u32 t0 = pNpcInfo->getClassNameId();
                    rGUIMessage* t1 = mpNpcClassNameMsg;
                    if (t0 < t1->mMessageNum) {
                        return t1->getMessage(pNpcInfo->getClassNameId());
                    } else {
                        return "";
                    }
                } else {
                    return "";
                }
            } else {
                return "";
            }
        } else {
            return "";
        }
    } else {
        return "";
    }
}

void sNpcManager::createResource() {
    rNPCMotionSet* pNPCMotionSet = static_cast<rNPCMotionSet*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_NPC_MOTION_SET", 1, false));
    if (pNPCMotionSet != nullptr) {
        setNPCMotionSetRes(pNPCMotionSet);
        pNPCMotionSet->release();
    }
    for (u32 i = 0; i < 10; i++) {
        u32 job = i + 1;
        MT_CHAR tag[1024];
        snprintf(tag, sizeof(tag), "RES_ID_NPCTHINK%02d", job);
        rkThinkData* pRes = static_cast<rkThinkData*>(sArchiveManager::getInstance()->createRes("npc_common", tag, 1, false));
        if (pRes != nullptr) {
            setThinkData(job, pRes);
            pRes->release();
        }
    }
    for (u32 i = 0; i < 10; i++) {
        u32 job = i + 1;
        MT_CHAR tag[1024];
        snprintf(tag, sizeof(tag), "RES_ID_NPCJOB%02d_HMEPARAM", job);
        rHumanEnemyParam* pRes = static_cast<rHumanEnemyParam*>(sArchiveManager::getInstance()->createRes("npc_common", tag, 1, false));
        if (pRes != nullptr) {
            setJobParam(job, pRes);
            pRes->release();
        }
    }
    for (u32 i = 0; i < 10; i++) {
        u32 job = i + 1;
        MT_CHAR tag[1024];
        snprintf(tag, sizeof(tag), "RES_ID_NPCJOB%02d_HMEPARAM_EX", job);
        rHumanEnemyParam* pRes = static_cast<rHumanEnemyParam*>(sArchiveManager::getInstance()->createRes("npc_common", tag, 1, false));
        if (pRes != nullptr) {
            setJobParamEx(job, pRes);
            pRes->release();
        }
    }
    rNpcCustomSkill* pCustomSkill = static_cast<rNpcCustomSkill*>(sArchiveManager::getInstance()->createRes("npc_common", "RES_ID_CUSTOM_SKILL", 1, false));
    if (pCustomSkill != nullptr) {
        setNpcCustomSkill(pCustomSkill);
        pCustomSkill->release();
    }
    rNpcConstItem* pConstItem = static_cast<rNpcConstItem*>(sArchiveManager::getInstance()->createRes("npc_common", "RES_ID_NPC_CONST_ITEM", 1, false));
    if (pConstItem != nullptr) {
        setNpcConstItem(pConstItem);
        pConstItem->release();
    }
    initPawnTalkMsgData();
    if (mpNpcMeetingPlace != nullptr) {
        mpNpcMeetingPlace->release();
        mpNpcMeetingPlace = nullptr;
    }
    rNpcMeetingPlace* pMeetingPlace = static_cast<rNpcMeetingPlace*>(sArchiveManager::getInstance()->createRes("npc_common", "RES_ID_NPC_MEETING_PLACE", 1, false));
    if (pMeetingPlace != nullptr) {
        mpNpcMeetingPlace = pMeetingPlace;
        mpNpcMeetingPlace->addRef();
        pMeetingPlace->release();
    }
    if (mpNpcIsUseJobParamEx != nullptr) {
        mpNpcIsUseJobParamEx->release();
        mpNpcIsUseJobParamEx = nullptr;
    }
    rNpcIsUseJobParamEx* pUseJobParamEx = static_cast<rNpcIsUseJobParamEx*>(sArchiveManager::getInstance()->createRes("npc_common", "RES_ID_NPC_IS_USE_JOB_PARAM_EX", 1, false));
    if (pUseJobParamEx != nullptr) {
        mpNpcIsUseJobParamEx = pUseJobParamEx;
        mpNpcIsUseJobParamEx->addRef();
        pUseJobParamEx->release();
    }
    if (mpNpcIsNoSetPS3 != nullptr) {
        mpNpcIsNoSetPS3->release();
        mpNpcIsNoSetPS3 = nullptr;
    }
    rNpcIsNoSetPS3* pNoSetPS3 = static_cast<rNpcIsNoSetPS3*>(sArchiveManager::getInstance()->createRes("npc_common", "RES_ID_NPC_IS_NO_SET_PS3", 1, false));
    if (pNoSetPS3 != nullptr) {
        mpNpcIsNoSetPS3 = pNoSetPS3;
        mpNpcIsNoSetPS3->addRef();
        pNoSetPS3->release();
    }
}

void sNpcManager::releaseExMotArc() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mExMotTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mExMotTicket);
    mExMotTicket = t0;
}

void sNpcManager::releaseCoMotionArc() {
    TICKET t0 = mLiteTicket;
    cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
    if (t0 != t1) {
        sArchiveManager::getInstance()->returnTicket(t0);
        mLiteTicket = t1;
        if (mLiteTicket != mFullTicket) {
            sArchiveManager::getInstance()->returnTicket(mFullTicket);
            mFullTicket = t1;
            if (mFullTicket != mFsmTicket) {
                sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                mFsmTicket = t1;
            }
        } else {
            if (mLiteTicket != mFsmTicket) {
                sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                mFsmTicket = t1;
            }
        }
    } else {
        if (t0 != mFullTicket) {
            sArchiveManager::getInstance()->returnTicket(mFullTicket);
            mFullTicket = t0;
            if (mFullTicket != mFsmTicket) {
                sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                mFsmTicket = t0;
            }
        } else {
            if (t0 != mFsmTicket) {
                sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                mFsmTicket = t0;
            }
        }
    }
}

void sNpcManager::createNpcLedgerList() {
    mpLedgerList = static_cast<rNpcLedgerList*>(sArchiveManager::getInstance()->createRes("npc_common", "RES_ID_NPC_NLL", 1u, false));
    mpNpcNameMsg = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("npc_common", "RES_ID_NPC_NAME_GMD", 1u, false));
    mpNpcClassNameMsg = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("npc_common", "RES_ID_NPC_CLASS_NAME_GMD", 1u, false));
}

void sNpcManager::releaseNpcLedgerList() {
    if (mpNpcNameMsg != nullptr) {
        mpNpcNameMsg->release();
        mpNpcNameMsg = nullptr;
    }
    if (mpNpcClassNameMsg != nullptr) {
        mpNpcClassNameMsg->release();
        mpNpcClassNameMsg = nullptr;
    }
    if (mpLedgerList == nullptr) {
        return;
    }
    mpLedgerList->release();
    mpLedgerList = nullptr;
}

u32 sNpcManager::getNPCMotion(u8 category, u8 no, s32& index, f32& timer, f32& frame, f32& start, bool& dispItem) {
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(category, no);
    if (pInfo == nullptr) {
        return 0;
    }
    if (index >= static_cast<s32>(pInfo->getMotListNum())) {
        return 0;
    }
    u32 motionNo = 0;
    u8 randVal;
    s32 newIndex = index;
    bool decision = false;
    while (!decision) {
        randVal = MtRandom::instance.randomU32() % 100;
        if (randVal <= pInfo->getProbability(newIndex)) {
            motionNo = pInfo->getMotionNo(newIndex);
            if (motionNo != 0xffffffff) {
                s16 wait = pInfo->getWait(newIndex);
                timer = wait;
                if (wait > 0) {
                    s16 random = pInfo->getRandomWait(newIndex);
                    if (random > 0) {
                        timer += MtRandom::instance.randomU32() % random;
                    }
                }
                f32 inter = pInfo->getFrame(newIndex);
                if (inter < 0.0f) {
                    inter = 8.0f;
                }
                frame = inter;
                start = pInfo->getStartFrame(newIndex);
                dispItem = pInfo->getDispItem(newIndex);
                decision = true;
            }
            newIndex += pInfo->getNext(newIndex);
        } else {
            newIndex++;
            if (newIndex >= static_cast<s32>(pInfo->getMotListNum())) {
                newIndex = 0;
            }
        }
    }
    if (newIndex < 0) {
        newIndex = 0;
    } else if (newIndex >= pInfo->getMotListNum()) {
        newIndex = pInfo->getMotListNum() - 1;
    }
    index = newIndex;
    return motionNo;
}

bool sNpcManager::isTransOff(u8 category, u8 no) {
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        return pInfo->isTransOff();
    } else {
        return false;
    }
}

s16 sNpcManager::getTalkMot(u8 category, u8 no) {
    if (category <= 8) {
        rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(category, no);
        if (pInfo != nullptr) {
            return pInfo->getTalkMot();
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

s16 sNpcManager::getHeadCtrl(u8 category, u8 no) {
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        return pInfo->getHeadCtrl();
    } else {
        return 0;
    }
}

u8 sNpcManager::getTurnType(u8 category, u8 no) {
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        return pInfo->getTurnType();
    } else {
        return 0;
    }
}

bool sNpcManager::isDisableCancel(u8 category, u8 no, s32 index) {
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        return pInfo->getDisableCancel(static_cast<u32>(index));
    } else {
        return false;
    }
}

bool sNpcManager::isRandomOn(u8 category, u8 no) {
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        return pInfo->isRandomOn();
    } else {
        return false;
    }
}

u32 sNpcManager::getMotionListNum(u8 category, u8 no) {
    rNPCMotionSet* t0 = mpNPCMotionSet;
    rNPCMotionSet::InfoBinary* pInfo = t0->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pInfo) + 0);
        return pInfo->getMotListNum();
    } else {
        return 0;
    }
}

void sNpcManager::setNPCMotMyRoomRes() {
    if (mpNPCMotMyRoom != nullptr) {
        mpNPCMotMyRoom->release();
        mpNPCMotMyRoom = nullptr;
    }
    mpNPCMotMyRoom = static_cast<rNPCMotMyRoom*>(sArchiveManager::getInstance()->createRes("MyRoom", "RES_ID_NPCMOTMYROOM", 1u, false));
}

void sNpcManager::releaseNPCMotMyRoomRes() {
    if (mpNPCMotMyRoom == nullptr) {
        return;
    }
    mpNPCMotMyRoom->release();
    mpNPCMotMyRoom = nullptr;
}

bool sNpcManager::isTransOffMyRoom(u8 no) {
    if (mpNPCMotMyRoom != nullptr) {
        rNPCMotMyRoom::InfoBinary* pInfo = mpNPCMotMyRoom->getInfo(no);
        if (pInfo != nullptr) {
            return pInfo->isTransOff();
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool sNpcManager::isMotionCancelMyRoom(u8 no, s32 index) {
    if (mpNPCMotMyRoom != nullptr) {
        rNPCMotMyRoom::InfoBinary* pInfo = mpNPCMotMyRoom->getInfo(no);
        if (pInfo != nullptr) {
            s8 t0 = pInfo->getCancel(static_cast<u32>(index));
            return t0 != 0;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool sNpcManager::isMotionFinishMyRoom(u8 no, s32 index) {
    if (mpNPCMotMyRoom != nullptr) {
        rNPCMotMyRoom::InfoBinary* pInfo = mpNPCMotMyRoom->getInfo(no);
        if (pInfo != nullptr) {
            u32 t1 = pInfo->getMotListNum();
            return static_cast<unsigned int>(index) >= t1;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

u32 sNpcManager::getNPCMotMyRoom(u8 no, s32& index, s32& cancel, f32& timer, f32& frame, u16& haveItem, s16& itemMotNo, s16& message, u8 sex, bool isCancel) {
    if (mpNPCMotMyRoom == nullptr) {
        return 0;
    }
    
    rNPCMotMyRoom::InfoBinary* pInfo = mpNPCMotMyRoom->getInfo(no);
    if (pInfo == nullptr) {
        return 0;
    }
    
    if (index >= static_cast<s32>(pInfo->getMotListNum())) {
        return 0;
    }
    
    u32 motionNo = 0;
    u8 randVal = 0;
    s32 newIndex = index;
    s32 newCancel = 0;
    bool decision = false;
    
    while (!decision) {
        randVal = MtRandom::getInstance().randomU32() % 100;
        if (randVal <= pInfo->getProbability(newIndex)) {
            motionNo = pInfo->getMotionNo(newIndex, sex);
            if (motionNo != static_cast<u32>(-1)) {
                s16 wait = pInfo->getWait(newIndex);
                timer = static_cast<f32>(wait);
                if (wait > 0) {
                    s16 random = pInfo->getRandomWait(newIndex);
                    if (random > 0) {
                        timer += static_cast<f32>(MtRandom::getInstance().randomU32() % random);
                    }
                }
                f32 inter = static_cast<f32>(pInfo->getFrame(newIndex));
                if (inter < 0.0f) {
                    inter = 8.0f;
                }
                frame = inter;
    
                haveItem = pInfo->getHaveItem(newIndex);
                itemMotNo = pInfo->getItemMotNo(newIndex);
                message = pInfo->getMessage(newIndex);
    
                decision = true;
            } else if (isCancel && pInfo->getCancel(newIndex) != 0) {
                newIndex += pInfo->getCancel(newIndex);
                motionNo = static_cast<u32>(-1);
                newCancel = 0;
                break;
            }
    
            newCancel = 0;
            if (pInfo->getCancel(newIndex) != 0) {
                newCancel = newIndex + pInfo->getCancel(newIndex);
            }
            newIndex += pInfo->getNext(newIndex);
        } else {
            newIndex++;
            if (newIndex >= static_cast<s32>(pInfo->getMotListNum())) {
                newIndex = 0;
            }
        }
    }
    
    if (newIndex < 0) {
        newIndex = 0;
    } else if (newIndex >= pInfo->getMotListNum()) {
        newIndex = pInfo->getMotListNum() - 1;
    }
    
    index = newIndex;
    cancel = newCancel;
    
    return motionNo;
}

void sNpcManager::setNPCEmoMyRoomRes() {
    if (mpNPCEmoMyRoom != nullptr) {
        mpNPCEmoMyRoom->release();
        mpNPCEmoMyRoom = nullptr;
    }
    mpNPCEmoMyRoom = static_cast<rNPCEmoMyRoom*>(sArchiveManager::getInstance()->createRes("MyRoom", "RES_ID_NPCEMOMYROOM", 1u, false));
}

void sNpcManager::releaseNPCEmoMyRoomRes() {
    if (mpNPCEmoMyRoom == nullptr) {
        return;
    }
    mpNPCEmoMyRoom->release();
    mpNPCEmoMyRoom = nullptr;
}

bool sNpcManager::isTransOffEmoMyRoom(u8 no) {
    if (mpNPCEmoMyRoom != nullptr) {
        rNPCEmoMyRoom::InfoBinary* pInfo = mpNPCEmoMyRoom->getInfo(no);
        if (pInfo != nullptr) {
            return pInfo->isTransOff();
        } else {
            return false;
        }
    } else {
        return false;
    }
}

u32 sNpcManager::getIndexFromUIDEmoMyRoom(u32 uid) {
    unsigned int v2_8;
    if (mpNPCEmoMyRoom == nullptr) {
        v2_8 = 0;
    } else {
        if (mpNPCEmoMyRoom->mArrayNum == 0) {
            v2_8 = 0;
        } else {
            unsigned int i0_3 = 0;
            for (rNPCEmoMyRoom* v0_5 = mpNPCEmoMyRoom;;) {
                rNPCEmoMyRoom::InfoBinary* t0 = v0_5->getInfo(i0_3);
                if (t0 == nullptr) {
                    v2_8 = 0;
                    return v2_8;
                } else {
                    if (t0->mUID != uid) {
                        if ((i0_3 + 1u) < mpNPCEmoMyRoom->mArrayNum) {
                            i0_3 += 1u;
                            v0_5 = mpNPCEmoMyRoom;
                        } else {
                            break;
                        }
                    } else {
                        v2_8 = i0_3;
                        return v2_8;
                    }
                }
            }
            v2_8 = 0;
        }
    }
    return v2_8;
}

bool sNpcManager::isMotionCancelEmoMyRoom(u8 no, s32 index) {
    if (mpNPCEmoMyRoom != nullptr) {
        rNPCEmoMyRoom::InfoBinary* pInfo = mpNPCEmoMyRoom->getInfo(no);
        if (pInfo != nullptr) {
            s16 t0 = pInfo->getLoop(static_cast<u32>(index));
            return t0 != 0;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool sNpcManager::isMotionFinishEmoMyRoom(u8 no, s32 index) {
    if (mpNPCEmoMyRoom != nullptr) {
        rNPCEmoMyRoom::InfoBinary* pInfo = mpNPCEmoMyRoom->getInfo(no);
        if (pInfo != nullptr) {
            u32 t1 = pInfo->getMotListNum();
            return static_cast<unsigned int>(index) >= t1;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

u32 sNpcManager::getNPCEmoMyRoom(u8 no, s32& index, s32& cancel, s16& fingerMotNo, s16& loop, u8 sex) {
    if (mpNPCEmoMyRoom != nullptr) {
        rNPCEmoMyRoom::InfoBinary* pInfo = mpNPCEmoMyRoom->getInfo(no);
        if (pInfo != nullptr) {
            s32 t1 = index;
            if (t1 < static_cast<int>(pInfo->getMotListNum())) {
                s32 newIndex = index;
                u32 t2 = pInfo->getMotionNo(static_cast<u32>(newIndex), sex);
                fingerMotNo = pInfo->getFinger(static_cast<u32>(newIndex));
                loop = pInfo->getLoop(static_cast<u32>(newIndex));
                s16 t3 = pInfo->getLoop(static_cast<u32>(newIndex));
                index = static_cast<s32>(((newIndex + 1) <= -1) ? 0u : static_cast<unsigned int>(newIndex + 1));
                cancel = static_cast<s32>((t3 == 0) ? 0u : static_cast<unsigned int>(newIndex + 1));
                return t2;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

rkThinkData* sNpcManager::getThinkData(u32 job) const {
    return mpThinkData[job - 1u];
}

u32 sNpcManager::getJobId(u32 NpcId) {
    u32 b2_8;
    if (mpLedgerList == nullptr) {
        b2_8 = 1;
    } else {
        if (mpLedgerList->getLedgerSize() == 0) {
            b2_8 = 1;
        } else {
            for (unsigned int i0_3 = 0;;) {
                if (NpcId != mpLedgerList->getNpcInfo(i0_3)->getNpcId()) {
                    if ((i0_3 + 1u) < mpLedgerList->getLedgerSize()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                } else {
                    const rNpcLedgerList::cItem* t0 = mpLedgerList->getNpcInfo(i0_3);
                    if (t0 == nullptr) {
                        b2_8 = 1;
                    } else {
                        b2_8 = t0->getJobId();
                    }
                    return b2_8;
                }
            }
            b2_8 = 1;
        }
    }
    return b2_8;
}

__attribute__((weak)) void sNpcManager::calcJobParam(u32 job, u32 lv, nJobParam::cJobInfo& info, u32& hp, uControlNpc* pCtrlNpc, bool isUseEx) {
    DDON_STUB("sNpcManager::calcJobParam")
    /* stub */
}

cNpcCustomSkill* sNpcManager::getNpcCustomSkill(u16 thinkIndex) const {
    cNpcCustomSkill* v2_0;
    if (mpNpcCustomSkill == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 num = mpNpcCustomSkill->getDataNum();
        if (num == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cNpcCustomSkill* t0 = mpNpcCustomSkill->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mThinkId == thinkIndex) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < num) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

cNpcConstItem* sNpcManager::getNpcConstItem(u32 index) const {
    if (mpNpcConstItem != nullptr) {
        return mpNpcConstItem->getData(index);
    } else {
        return nullptr;
    }
}

void sNpcManager::applyNpcInfo(u32 NpcId, cContextInstNpc* pNpc, uControlNpc* pCtrl) {
    if (pCtrl == nullptr) {
        return;
    }
    if (pNpc == nullptr) {
        return;
    }
    if (mpLedgerList != nullptr) {
        const rNpcLedgerList::cItem* pInfo = mpLedgerList->searchNpcInfo(NpcId);
        if (pInfo != nullptr) {
            u8 t0 = pInfo->getJobId();
            if (static_cast<unsigned char>(t0 + 255) <= 9) {
                cContextInterface::setJob(static_cast<cContextInstHm*>(pNpc), t0);
                pCtrl->mJobId = t0;
            } else {
                cContextInterface::setJob(static_cast<cContextInstHm*>(pNpc), static_cast<u8>(1));
                pCtrl->mJobId = 1;
            }
        } else {
            cContextInterface::setJob(static_cast<cContextInstHm*>(pNpc), static_cast<u8>(1));
            pCtrl->mJobId = 1;
        }
    } else {
        cContextInterface::setJob(static_cast<cContextInstHm*>(pNpc), static_cast<u8>(1));
        pCtrl->mJobId = 1;
    }
}

const uControlNpc* sNpcManager::checkPlayNpcMusic(uHuman* pPl) {
    static const u32 music_npc_tbl[3] = {
        1213,
        1622,
        1814,
    };
    for (u32 i = 0; i < sControlManager::getInstance()->getUnitNum(); i++) {
        uControl* pCtrl = sControlManager::getInstance()->getUnitDirect(i);
        if (pCtrl != nullptr && pCtrl->mCtrlType == 16) {
            uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pCtrl);
            for (u32 j = 0; j < 3; j++) {
                if (pCtrlNpc->getNpcId() == music_npc_tbl[j]) {
                    return pCtrlNpc;
                }
            }
        }
    }
    return nullptr;
}

bool sNpcManager::isHaveFunction(u32 NpcId, u32 FunctionId) {
    rNpcLedgerList* t0 = mpLedgerList;
    if (t0 != nullptr) {
        const rNpcLedgerList::cItem* pNpcInfo = t0->searchNpcInfo(NpcId);
        if (pNpcInfo != nullptr) {
            if (FunctionId <= 60u) {
                if (((NpcId - 9000u) <= 9u) && (FunctionId == 37)) {
                    return true;
                }
                const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t2 = pNpcInfo->getInstitutionList();
                if (t2.mLength == 0) {
                    return false;
                } else {
                    for (unsigned int i0_3 = 0;;) {
                        const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t4 = pNpcInfo->getInstitutionList();
                        MtObject* * t6 = t4.mpArray;
                        MtObject* t7 = t6[i0_3];
                        if (t7 != nullptr) {
                            const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t8 = pNpcInfo->getInstitutionList();
                            MtObject* * t10 = t8.mpArray;
                            MtObject* t11 = t10[i0_3];
                            u32 t12 = static_cast<rNpcLedgerList::cItem::cInstitution*>(t11)->mInstitutionId;
                            if (t12 == FunctionId) {
                                return true;
                            }
                        }
                        const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t13 = pNpcInfo->getInstitutionList();
                        if ((i0_3 + 1u) < t13.mLength) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    }
    return false;
}

bool sNpcManager::isHaveFunction(u32 NpcId) {
    if (mpLedgerList != nullptr) {
        const rNpcLedgerList::cItem* pNpcInfo = mpLedgerList->searchNpcInfo(NpcId);
        if (pNpcInfo != nullptr) {
            if (NpcId != 4702) {
                if ((NpcId - 9000u) > 9u) {
                    const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t0 = pNpcInfo->getInstitutionList();
                    return t0.mLength != 0;
                }
            }
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool sNpcManager::isHaveEnableFunction(u32 NpcId, u32 FunctionId) {
    if (isHaveFunction(NpcId, FunctionId)) {
        return isEnableFunction(NpcId, FunctionId);
    } else {
        return false;
    }
}

__attribute__((weak)) bool sNpcManager::isEnableFunction(u32 NpcId, u32 FunctionId) {
    DDON_STUB("sNpcManager::isEnableFunction")
    return {};
}

bool sNpcManager::isHaveEnableFunction(u32 NpcId) {
    if (mpLedgerList == nullptr) {
        return false;
    }
    const rNpcLedgerList::cItem* pNpcInfo = mpLedgerList->searchNpcInfo(NpcId);
    if (pNpcInfo == nullptr) {
        return false;
    }
    if (NpcId == 0x125e || (NpcId >= 9000 && NpcId < 9010)) {
        return true;
    }
    if (pNpcInfo->getInstitutionList().length() != 0) {
        for (u32 i = 0; i < pNpcInfo->getInstitutionList().length(); i++) {
            if (isEnableFunction(NpcId, pNpcInfo->getInstitutionList()[i]->mInstitutionId)) {
                return true;
            }
        }
    }
    return false;
}

u32 sNpcManager::getFunctionId(u32 NpcId, u32 Idx) {
    if (mpLedgerList != nullptr) {
        const rNpcLedgerList::cItem* pNpcInfo = mpLedgerList->searchNpcInfo(NpcId);
        if (pNpcInfo != nullptr) {
            if (Idx < pNpcInfo->getInstitutionList().length()) {
                return pNpcInfo->getInstitutionList()[Idx]->mInstitutionId;
            }
        }
    }
    return 0;
}

u32 sNpcManager::getFunctionParam(u32 NpcId, u32 FunctionId) {
    rNpcLedgerList* t0 = mpLedgerList;
    u32 v3_9;
    if (t0 == nullptr) {
        v3_9 = 0;
    } else {
        const rNpcLedgerList::cItem* pNpcInfo = t0->searchNpcInfo(NpcId);
        if (pNpcInfo == nullptr) {
            v3_9 = 0;
        } else {
            if (FunctionId > 60u) {
                v3_9 = 0;
            } else {
                const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t2 = pNpcInfo->getInstitutionList();
                if (t2.mLength == 0) {
                    v3_9 = 0;
                } else {
                    for (unsigned int i0_3 = 0;;) {
                        const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t4 = pNpcInfo->getInstitutionList();
                        MtObject* * t6 = t4.mpArray;
                        MtObject* t7 = t6[i0_3];
                        if (t7 != nullptr) {
                            const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t8 = pNpcInfo->getInstitutionList();
                            MtObject* * t10 = t8.mpArray;
                            MtObject* t11 = t10[i0_3];
                            u32 t12 = static_cast<rNpcLedgerList::cItem::cInstitution*>(t11)->mInstitutionId;
                            if (t12 == FunctionId) {
                                const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t15 = pNpcInfo->getInstitutionList();
                                v3_9 = static_cast<rNpcLedgerList::cItem::cInstitution*>(t15.mpArray[i0_3])->mInstitutionParam;
                                return v3_9;
                            }
                        }
                        const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t13 = pNpcInfo->getInstitutionList();
                        if ((i0_3 + 1u) < t13.mLength) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                    v3_9 = 0;
                }
            }
        }
    }
    return v3_9;
}

rNpcLedgerList::cItem::cInstitutionOpenData* sNpcManager::getFunctionOpenData(u32 NpcId, u32 FunctionId, u32 Idx) {
    rNpcLedgerList* t0 = mpLedgerList;
    MtObject* v3_8;
    if (t0 == nullptr) {
        v3_8 = nullptr;
    } else {
        const rNpcLedgerList::cItem* pNpcInfo = t0->searchNpcInfo(NpcId);
        if (pNpcInfo == nullptr) {
            v3_8 = nullptr;
        } else {
            if (FunctionId > 60u) {
                v3_8 = nullptr;
            } else {
                const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t2 = pNpcInfo->getInstitutionList();
                if (t2.mLength == 0) {
                    v3_8 = nullptr;
                } else {
                    for (unsigned int i0_3 = 0;;) {
                        const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t4 = pNpcInfo->getInstitutionList();
                        MtObject* * t6 = t4.mpArray;
                        MtObject* t7 = t6[i0_3];
                        if (t7 != nullptr) {
                            const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t8 = pNpcInfo->getInstitutionList();
                            MtObject* * t10 = t8.mpArray;
                            MtObject* t11 = t10[i0_3];
                            u32 t12 = static_cast<rNpcLedgerList::cItem::cInstitution*>(t11)->mInstitutionId;
                            if (t12 == FunctionId) {
                                const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t15 = pNpcInfo->getInstitutionList();
                                MtObject* * t17 = t15.mpArray;
                                MtObject* t18 = t17[i0_3];
                                u32 t19 = static_cast<rNpcLedgerList::cItem::cInstitution*>(t18)->mInstitutionOpenList.mLength;
                                if (Idx >= t19) {
                                    v3_8 = nullptr;
                                } else {
                                    const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t20 = pNpcInfo->getInstitutionList();
                                    v3_8 = static_cast<rNpcLedgerList::cItem::cInstitution*>(t20.mpArray[i0_3])->mInstitutionOpenList.mpArray[static_cast<int>(Idx)];
                                }
                                return static_cast<rNpcLedgerList::cItem::cInstitutionOpenData*>(v3_8);
                            }
                        }
                        const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t13 = pNpcInfo->getInstitutionList();
                        if ((i0_3 + 1u) < t13.mLength) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                    v3_8 = nullptr;
                }
            }
        }
    }
    return static_cast<rNpcLedgerList::cItem::cInstitutionOpenData*>(v3_8);
}

u32 sNpcManager::getFunctionOpenDataNum(u32 NpcId, u32 FunctionId) {
    rNpcLedgerList* t0 = mpLedgerList;
    u32 v3_9;
    if (t0 == nullptr) {
        v3_9 = 0;
    } else {
        const rNpcLedgerList::cItem* pNpcInfo = t0->searchNpcInfo(NpcId);
        if (pNpcInfo == nullptr) {
            v3_9 = 0;
        } else {
            if (FunctionId > 60u) {
                v3_9 = 0;
            } else {
                const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t2 = pNpcInfo->getInstitutionList();
                if (t2.mLength == 0) {
                    v3_9 = 0;
                } else {
                    for (unsigned int i0_3 = 0;;) {
                        const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t4 = pNpcInfo->getInstitutionList();
                        MtObject* * t6 = t4.mpArray;
                        MtObject* t7 = t6[i0_3];
                        if (t7 != nullptr) {
                            const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t8 = pNpcInfo->getInstitutionList();
                            MtObject* * t10 = t8.mpArray;
                            MtObject* t11 = t10[i0_3];
                            u32 t12 = static_cast<rNpcLedgerList::cItem::cInstitution*>(t11)->mInstitutionId;
                            if (t12 == FunctionId) {
                                const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t15 = pNpcInfo->getInstitutionList();
                                v3_9 = static_cast<rNpcLedgerList::cItem::cInstitution*>(t15.mpArray[i0_3])->mInstitutionOpenList.mLength;
                                return v3_9;
                            }
                        }
                        const MtTypedArray<rNpcLedgerList::cItem::cInstitution>& t13 = pNpcInfo->getInstitutionList();
                        if ((i0_3 + 1u) < t13.mLength) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                    v3_9 = 0;
                }
            }
        }
    }
    return v3_9;
}

u32 sNpcManager::getJobMasterState(u32 JobId) {
    cJobMasterCtrl* pData = sQuestManagerExt::getInstance()->getJobMasterCtrlData(JobId);
    if (pData == nullptr) {
        return 0;
    }
    if (pData->mJobMasterTutorialQuestId == 0) {
        return 5;
    }
    if (sQuestManagerExt::getInstance()->isClearedTutorialQuest(nQuest::QUEST_ID(pData->mJobMasterTutorialQuestId))) {
        return 5;
    }
    if (sQuestManagerExt::getInstance()->getAreaMasterRank(pData->mAreaId) < pData->mAreaRank) {
        return 0;
    }
    if (sQuestManagerExt::getInstance()->isOrderQuest(nQuest::QUEST_ID(pData->mJobMasterTutorialQuestId))) {
        return 4;
    }
    cContextInstHm* pInstHm = sContextManager::getInstance()->getContextMyPlayer();
    if (pInstHm != nullptr) {
        if (pData->mStartJobLevel <= cContextInterface::getContextPlayerInfo(pInstHm)->getJobInfo(JobId).getLv()) {
            return 3;
        }
    }
    for (u32 i = 0; i < static_cast<sGUIExt*>(sGUI::getInstance())->getJobChangeList(0).size(); i++) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getJobChangeList(0)[i]->m_ucJobID == pData->mJobId) {
            return 2;
        }
    }
    for (u32 i = 0; i < static_cast<sGUIExt*>(sGUI::getInstance())->getJobReleaseList(0).size(); i++) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getJobReleaseList(0)[i]->m_ucJobID == pData->mJobId) {
            return 0;
        }
    }
    if (sQuestManagerExt::getInstance()->getAreaMasterRank(pData->mAreaId) >= pData->mAreaRank) {
        return 1;
    }
    return 0;
}

u32 sNpcManager::getNoraPawnId(u32 Idx) {
    if (isRegisterdNoraPawnList()) {
        if (Idx < mNoraPawnIdNum) {
            return mpNoraPawnIdList[Idx];
        }
    }
    return nNpc::PAWN_ID_INVALID;
}

cTalkMsgData* sNpcManager::getPawnTalkMsgData(const uDDOModel* pModel) {
    if (pModel != nullptr) {
        uControlNpc* pCtrlNpc = static_cast<uControlNpc*>(pModel->getCtrl());
        if (pCtrlNpc != nullptr) {
            if (pCtrlNpc->mCtrlType == 16) {
                if (pCtrlNpc->mUnitType <= 19) {
                    if (((0xC3E40ul >> (pCtrlNpc->mUnitType & 63)) & 1ul) != 0) {
                        if (pCtrlNpc->mUnitType == 19) {
                            sClanKyoten* t0 = sClanKyoten::getInstance();
                            return t0->getPawnClanBaseTalkMsgData(cContextInterface::getPawnPersonality(static_cast<const cContextInstHm*>(pCtrlNpc->getContextInst())));
                        } else {
                            if (pCtrlNpc->mUnitType == 18) {
                                sClanKyoten* t1 = sClanKyoten::getInstance();
                                return t1->getPawnExpeditionTalkMsgData(cContextInterface::getPawnPersonality(static_cast<const cContextInstHm*>(pCtrlNpc->getContextInst())));
                            } else {
                                return &mPawnTalkData[cContextInterface::getPawnPersonality(static_cast<const cContextInstHm*>(pCtrlNpc->getContextInst()))];
                            }
                        }
                    } else {
                        return nullptr;
                    }
                } else {
                    return nullptr;
                }
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

void sNpcManager::initPawnTalkMsgDataCore(cTalkMsgData* pTalkData, u32 Personality) {
    if (pTalkData == nullptr) {
        return;
    }
    pTalkData->reset();
    MtString strGmd, strMss;
    strGmd.format("RES_ID_NORA_PAWN_TALK_GMD_%02d", Personality);
    strMss.format("RES_ID_NORA_PAWN_TALK_MSS_%02d", Personality);
    rGUIMessage* pMsgData = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("npc_common", strGmd.ptr(), 1, false));
    rMsgSet* pMsgSetData = static_cast<rMsgSet*>(sArchiveManager::getInstance()->createRes("npc_common", strMss.ptr(), 1, false));
    pTalkData->initData(pMsgData, pMsgSetData);
    if (pMsgData != nullptr) {
        pMsgData->release();
    }
    if (pMsgSetData != nullptr) {
        pMsgSetData->release();
    }
}

void sNpcManager::startExMotArcLoad() {
    if (mExMotTicket == (sArchiveManager::INVALID_TICKET)) {
        TICKET t0 = sArchiveManager::getInstance()->IssueTicket();
        mExMotTicket = t0;
        sArchiveManager* t1 = sArchiveManager::getInstance();
        t1->addTagEx(t0, rArchiveListArray::convTagId("npc_ex_mot"));
        sArchiveManager::getInstance()->attestationTicket(mExMotTicket);
    }
}

bool sNpcManager::isFinishExMotArcLoad() {
    if (mExMotTicket != (sArchiveManager::INVALID_TICKET)) {
        return sArchiveManager::getInstance()->isTicketLoadFinish(mExMotTicket);
    } else {
        return false;
    }
}

cNpcMeetingPlace* sNpcManager::getMeetingPlace(u32 NpcId) {
    if (mpNpcMeetingPlace != nullptr) {
        if (mpNpcMeetingPlace->getDataNum() != 0) {
            for (unsigned int i0_3 = 0;;) {
                if (mpNpcMeetingPlace->getData(i0_3)->mNpcId == NpcId) {
                    return mpNpcMeetingPlace->getData(i0_3);
                } else {
                    if ((i0_3 + 1u) < mpNpcMeetingPlace->getDataNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return nullptr;
}

void sNpcManager::initStage() {
    if (static_cast<unsigned int>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[87]) <= 4) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[87] != sNetworkExt::NET_STAT_REQ) {
            if (!mIsRegisterdNoraPawnList) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRegisterdPawnList.mLength == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getNoraPawnList();
                }
            }
        }
    }
}

void sNpcManager::loadCoFullMotionArc() {
    if (mFullTicket == (sArchiveManager::INVALID_TICKET)) {
        TICKET t0 = sArchiveManager::getInstance()->IssueTicket();
        mFullTicket = t0;
        sArchiveManager* t1 = sArchiveManager::getInstance();
        t1->addTagEx(t0, rArchiveListArray::convTagId("npc_co_full"));
        sArchiveManager::getInstance()->attestationTicket(mFullTicket);
    }
}

bool sNpcManager::isFinishLoadCoFullMotionArc() {
    if (mFullTicket != (sArchiveManager::INVALID_TICKET)) {
        return sArchiveManager::getInstance()->isTicketLoadFinish(mFullTicket);
    } else {
        return false;
    }
}

void sNpcManager::releaseCoFullMotionArc() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mFullTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mFullTicket);
    mFullTicket = t0;
}

void sNpcManager::loadCoMotionArc() {
    s32 t0 = sGame::getInstance()->getStageNo();
    if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isPartyLargeStage()) {
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 350)) == 0) {
            if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isRevivalPawnStage()) {
                if (!sGame::getInstance()->isPlayPrologue()) {
                    if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea(t0)) {
                        TICKET t1 = mLiteTicket;
                        if (t1 == (sArchiveManager::INVALID_TICKET)) {
                            if (t1 != mFullTicket) {
                                sArchiveManager::getInstance()->returnTicket(mFullTicket);
                                mFullTicket = t1;
                                if (mFullTicket != mFsmTicket) {
                                    sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                                    mFsmTicket = t1;
                                    TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
                                    mLiteTicket = t2;
                                    sArchiveManager* t3 = sArchiveManager::getInstance();
                                    t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_lite"));
                                    sArchiveManager::getInstance()->attestationTicket(mLiteTicket);
                                } else {
                                    TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
                                    mLiteTicket = t2;
                                    sArchiveManager* t3 = sArchiveManager::getInstance();
                                    t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_lite"));
                                    sArchiveManager::getInstance()->attestationTicket(mLiteTicket);
                                }
                            } else {
                                if (t1 != mFsmTicket) {
                                    sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                                    mFsmTicket = t1;
                                    TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
                                    mLiteTicket = t2;
                                    sArchiveManager* t3 = sArchiveManager::getInstance();
                                    t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_lite"));
                                    sArchiveManager::getInstance()->attestationTicket(mLiteTicket);
                                } else {
                                    TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
                                    mLiteTicket = t2;
                                    sArchiveManager* t3 = sArchiveManager::getInstance();
                                    t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_lite"));
                                    sArchiveManager::getInstance()->attestationTicket(mLiteTicket);
                                }
                            }
                        }
                    } else {
                        TICKET t4 = mFullTicket;
                        if (t4 == (sArchiveManager::INVALID_TICKET)) {
                            if (t4 != mLiteTicket) {
                                sArchiveManager::getInstance()->returnTicket(mLiteTicket);
                                mLiteTicket = t4;
                                if (mLiteTicket != mFsmTicket) {
                                    sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                                    mFsmTicket = t4;
                                    TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                                    mFullTicket = t5;
                                    sArchiveManager* t6 = sArchiveManager::getInstance();
                                    t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                                    sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                                } else {
                                    TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                                    mFullTicket = t5;
                                    sArchiveManager* t6 = sArchiveManager::getInstance();
                                    t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                                    sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                                }
                            } else {
                                if (t4 != mFsmTicket) {
                                    sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                                    mFsmTicket = t4;
                                    TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                                    mFullTicket = t5;
                                    sArchiveManager* t6 = sArchiveManager::getInstance();
                                    t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                                    sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                                } else {
                                    TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                                    mFullTicket = t5;
                                    sArchiveManager* t6 = sArchiveManager::getInstance();
                                    t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                                    sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                                }
                            }
                        }
                    }
                } else {
                    TICKET t4 = mFullTicket;
                    if (t4 == (sArchiveManager::INVALID_TICKET)) {
                        if (t4 != mLiteTicket) {
                            sArchiveManager::getInstance()->returnTicket(mLiteTicket);
                            mLiteTicket = t4;
                            if (mLiteTicket != mFsmTicket) {
                                sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                                mFsmTicket = t4;
                                TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                                mFullTicket = t5;
                                sArchiveManager* t6 = sArchiveManager::getInstance();
                                t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                                sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                            } else {
                                TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                                mFullTicket = t5;
                                sArchiveManager* t6 = sArchiveManager::getInstance();
                                t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                                sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                            }
                        } else {
                            if (t4 != mFsmTicket) {
                                sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                                mFsmTicket = t4;
                                TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                                mFullTicket = t5;
                                sArchiveManager* t6 = sArchiveManager::getInstance();
                                t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                                sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                            } else {
                                TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                                mFullTicket = t5;
                                sArchiveManager* t6 = sArchiveManager::getInstance();
                                t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                                sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                            }
                        }
                    }
                }
            } else {
                TICKET t4 = mFullTicket;
                if (t4 == (sArchiveManager::INVALID_TICKET)) {
                    if (t4 != mLiteTicket) {
                        sArchiveManager::getInstance()->returnTicket(mLiteTicket);
                        mLiteTicket = t4;
                        if (mLiteTicket != mFsmTicket) {
                            sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                            mFsmTicket = t4;
                            TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                            mFullTicket = t5;
                            sArchiveManager* t6 = sArchiveManager::getInstance();
                            t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                            sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                        } else {
                            TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                            mFullTicket = t5;
                            sArchiveManager* t6 = sArchiveManager::getInstance();
                            t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                            sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                        }
                    } else {
                        if (t4 != mFsmTicket) {
                            sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                            mFsmTicket = t4;
                            TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                            mFullTicket = t5;
                            sArchiveManager* t6 = sArchiveManager::getInstance();
                            t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                            sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                        } else {
                            TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                            mFullTicket = t5;
                            sArchiveManager* t6 = sArchiveManager::getInstance();
                            t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                            sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                        }
                    }
                }
            }
        } else {
            TICKET t4 = mFullTicket;
            if (t4 == (sArchiveManager::INVALID_TICKET)) {
                if (t4 != mLiteTicket) {
                    sArchiveManager::getInstance()->returnTicket(mLiteTicket);
                    mLiteTicket = t4;
                    if (mLiteTicket != mFsmTicket) {
                        sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                        mFsmTicket = t4;
                        TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                        mFullTicket = t5;
                        sArchiveManager* t6 = sArchiveManager::getInstance();
                        t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                        sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                    } else {
                        TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                        mFullTicket = t5;
                        sArchiveManager* t6 = sArchiveManager::getInstance();
                        t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                        sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                    }
                } else {
                    if (t4 != mFsmTicket) {
                        sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                        mFsmTicket = t4;
                        TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                        mFullTicket = t5;
                        sArchiveManager* t6 = sArchiveManager::getInstance();
                        t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                        sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                    } else {
                        TICKET t5 = sArchiveManager::getInstance()->IssueTicket();
                        mFullTicket = t5;
                        sArchiveManager* t6 = sArchiveManager::getInstance();
                        t6->addTagEx(t5, rArchiveListArray::convTagId("npc_co_full"));
                        sArchiveManager::getInstance()->attestationTicket(mFullTicket);
                    }
                }
            }
        }
    } else {
        TICKET t1 = mLiteTicket;
        if (t1 == (sArchiveManager::INVALID_TICKET)) {
            if (t1 != mFullTicket) {
                sArchiveManager::getInstance()->returnTicket(mFullTicket);
                mFullTicket = t1;
                if (mFullTicket != mFsmTicket) {
                    sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                    mFsmTicket = t1;
                    TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
                    mLiteTicket = t2;
                    sArchiveManager* t3 = sArchiveManager::getInstance();
                    t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_lite"));
                    sArchiveManager::getInstance()->attestationTicket(mLiteTicket);
                } else {
                    TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
                    mLiteTicket = t2;
                    sArchiveManager* t3 = sArchiveManager::getInstance();
                    t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_lite"));
                    sArchiveManager::getInstance()->attestationTicket(mLiteTicket);
                }
            } else {
                if (t1 != mFsmTicket) {
                    sArchiveManager::getInstance()->returnTicket(mFsmTicket);
                    mFsmTicket = t1;
                    TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
                    mLiteTicket = t2;
                    sArchiveManager* t3 = sArchiveManager::getInstance();
                    t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_lite"));
                    sArchiveManager::getInstance()->attestationTicket(mLiteTicket);
                } else {
                    TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
                    mLiteTicket = t2;
                    sArchiveManager* t3 = sArchiveManager::getInstance();
                    t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_lite"));
                    sArchiveManager::getInstance()->attestationTicket(mLiteTicket);
                }
            }
        }
    }
}

bool sNpcManager::isUseLiteMotionStage(u32 StageNo) {
    sGame* t0 = sGame::getInstance();
    s32 t1 = t0->mStageNo;
    sArea* t2 = sArea::getInstance();
    cArea* t3 = t2->mpArea[2];
    bool t4 = static_cast<aStage*>(t3)->isPartyLargeStage();
    if (!t4) {
        sArea* t6 = sArea::getInstance();
        cArea* t7 = t6->mpArea[2];
        unsigned char t8 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t7) + 350);
        if (t8 != 0) {
            return false;
        } else {
            if (static_cast<aStage*>(t7)->isRevivalPawnStage()) {
                return false;
            } else {
                sGame* t10 = sGame::getInstance();
                if (t10->isPlayPrologue()) {
                    return false;
                } else {
                    sArea* t12 = sArea::getInstance();
                    bool t13 = static_cast<sAreaExt*>(t12)->isJobActArea(static_cast<s32>((StageNo == 0) ? t1 : StageNo));
                    return t13;
                }
            }
        }
    } else {
        return true;
    }
}

bool sNpcManager::isFinishLoadCoMotionArc() {
    s32 t0 = sGame::getInstance()->getStageNo();
    if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isPartyLargeStage()) {
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 350)) == 0) {
            if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isRevivalPawnStage()) {
                if (!sGame::getInstance()->isPlayPrologue()) {
                    if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea(t0)) {
                        if (mLiteTicket == (sArchiveManager::INVALID_TICKET)) {
                            return false;
                        } else {
                            return sArchiveManager::getInstance()->isTicketLoadFinish(mLiteTicket);
                        }
                    } else {
                        if (mFullTicket != (sArchiveManager::INVALID_TICKET)) {
                            return sArchiveManager::getInstance()->isTicketLoadFinish(mFullTicket);
                        } else {
                            return false;
                        }
                    }
                } else {
                    if (mFullTicket != (sArchiveManager::INVALID_TICKET)) {
                        return sArchiveManager::getInstance()->isTicketLoadFinish(mFullTicket);
                    } else {
                        return false;
                    }
                }
            } else {
                if (mFullTicket != (sArchiveManager::INVALID_TICKET)) {
                    return sArchiveManager::getInstance()->isTicketLoadFinish(mFullTicket);
                } else {
                    return false;
                }
            }
        } else {
            if (mFullTicket != (sArchiveManager::INVALID_TICKET)) {
                return sArchiveManager::getInstance()->isTicketLoadFinish(mFullTicket);
            } else {
                return false;
            }
        }
    } else {
        if (mLiteTicket == (sArchiveManager::INVALID_TICKET)) {
            return false;
        } else {
            return sArchiveManager::getInstance()->isTicketLoadFinish(mLiteTicket);
        }
    }
}

bool sNpcManager::isUseLiteMotion() {
    if (mFullTicket == (sArchiveManager::INVALID_TICKET)) {
        if (mFullTicket == mFsmTicket) {
            if (mFullTicket != mLiteTicket) {
                return sArchiveManager::getInstance()->isTicketLoadFinish(mLiteTicket);
            }
        }
    }
    return false;
}

void sNpcManager::loadFsmMotionArc() {
    TICKET t0 = mLiteTicket;
    cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
    if (t0 != t1) {
        sArchiveManager::getInstance()->returnTicket(t0);
        mLiteTicket = t1;
        if (mLiteTicket != mFullTicket) {
            sArchiveManager::getInstance()->returnTicket(mFullTicket);
            mFullTicket = t1;
            TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
            mFsmTicket = t2;
            sArchiveManager* t3 = sArchiveManager::getInstance();
            t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_fsm"));
            sArchiveManager::getInstance()->attestationTicket(mFsmTicket);
        } else {
            TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
            mFsmTicket = t2;
            sArchiveManager* t3 = sArchiveManager::getInstance();
            t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_fsm"));
            sArchiveManager::getInstance()->attestationTicket(mFsmTicket);
        }
    } else {
        if (t0 != mFullTicket) {
            sArchiveManager::getInstance()->returnTicket(mFullTicket);
            mFullTicket = t0;
            TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
            mFsmTicket = t2;
            sArchiveManager* t3 = sArchiveManager::getInstance();
            t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_fsm"));
            sArchiveManager::getInstance()->attestationTicket(mFsmTicket);
        } else {
            TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
            mFsmTicket = t2;
            sArchiveManager* t3 = sArchiveManager::getInstance();
            t3->addTagEx(t2, rArchiveListArray::convTagId("npc_co_fsm"));
            sArchiveManager::getInstance()->attestationTicket(mFsmTicket);
        }
    }
}

bool sNpcManager::isFinishLoadFsmMotionArc() {
    return sArchiveManager::getInstance()->isTicketLoadFinish(mFsmTicket);
}

bool sNpcManager::isExistNpc(u32 NpcId) {
    if (mpLedgerList != nullptr) {
        return mpLedgerList->searchNpcInfo(NpcId) != nullptr;
    } else {
        return false;
    }
}

void sNpcManager::checkCheckCollision() {
    if (sControlManager::getInstance()->mRefArray.mLength != 0) {
        sControlManager* v0_0 = sControlManager::getInstance();
        for (unsigned int i0_3 = 0;;) {
            if (v0_0->mRefArray.getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                if (static_cast<uControl*>(v0_0->mRefArray.getBuffer()[static_cast<int>(i0_3)])->mCtrlType == 16) {
                    uDDOModel* t0 = static_cast<uControl*>(v0_0->mRefArray.getBuffer()[static_cast<int>(i0_3)])->getObjModel();
                    if (t0 != nullptr) {
                        if (static_cast<uControl*>(v0_0->mRefArray.getBuffer()[static_cast<int>(i0_3)])->isMaster()) {
                            t0->getObjCollisionPtr()->createNodeFromIndex(15u, 0, false, 0xFFFFFFFFu);
                        } else {
                            t0->getObjCollisionPtr()->killNode(15u, 0u);
                        }
                    }
                }
            }
            if ((i0_3 + 1u) < sControlManager::getInstance()->mRefArray.mLength) {
                v0_0 = sControlManager::getInstance();
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void sNpcManager::reqChangeEquipMyRoom(uNpc* pNpc, s32 req) {
    mpChangeEquipNpc = pNpc;
    mReqChangeEquipMyRoom = req;
}

bool sNpcManager::isReqChangeEquipMyRoom() {
    return mReqChangeEquipMyRoom > -1;
}

bool sNpcManager::isNpcUseJobParamEx(u16 stageNo, u16 groupNo, u8 unitNo, u32 questId) {
    if (mpNpcIsUseJobParamEx != nullptr) {
        const u32 noOfNpcs = mpNpcIsUseJobParamEx->getDataNum();
        for (u32 i = 0; i < noOfNpcs; i++) {
            const cNpcIsUseJobParamEx* pNpcData = mpNpcIsUseJobParamEx->getData(i);
            if (pNpcData != nullptr && pNpcData->hasSameAttributes(stageNo, groupNo, unitNo, questId)) {
                return true;
            }
        }
    }
    return false;
}

bool sNpcManager::isNpcNoSetPS3(u16 stageNo, u16 groupNo, u8 unitNo, u32 questId) {
    if (mpNpcIsNoSetPS3 != nullptr) {
        const u32 noOfNpcs = mpNpcIsNoSetPS3->getDataNum();
        if (noOfNpcs != 0) {
            for (unsigned int i0_3 = 0;;) {
                mpNpcIsNoSetPS3->getData(i0_3);
                if (noOfNpcs != (i0_3 + 1u)) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

bool sNpcManager::isCommonVoiceCategory(u32 voiceType) {
    u32 idx = 0;
    if ((nNpc::commonVoiceLoadDataNum) != 0) {
        do {
            if (nNpc::commonVoiceLoadData[idx].Type == voiceType) {
                return true;
            }
            idx += 1u;
        } while (idx < (nNpc::commonVoiceLoadDataNum));
    }
    return false;
}

u32 sNpcManager::getCommonVoiceCategory(u32 voiceType) {
    u32 idx = 0;
    if ((nNpc::commonVoiceLoadDataNum) != 0) {
        do {
            if (nNpc::commonVoiceLoadData[idx].Type == voiceType) {
                return nNpc::commonVoiceLoadData[idx].Category;
            }
            idx += 1u;
        } while (idx < (nNpc::commonVoiceLoadDataNum));
    }
    return 0;
}

MT_CTSTR sNpcManager::getCommonVoiceArcName(u32 voiceCategory) {
    for (u32 idx = 0; idx < 12; idx++) {
        if (::nNpc::voiceCateArcLoadData[idx].Type == voiceCategory) {
            return ::nNpc::voiceCateArcLoadData[idx].Tag;
        }
    }
    return "";
}

bool sNpcManager::isInvalidCommonVoiceArc(u32 voiceCategory) {
    if (voiceCategory <= 11u) {
        return mCommonVoiceTicket[voiceCategory] == (sArchiveManager::INVALID_TICKET);
    } else {
        return true;
    }
}

__attribute__((weak)) void sNpcManager::loadCommonVoiceArc(u32 voiceType) {
    DDON_STUB("sNpcManager::loadCommonVoiceArc")
    /* stub */
}

bool sNpcManager::isFinishLoadCommonVoiceArc(u32 voiceType) {
    u32 v0_1 = nNpc::commonVoiceLoadDataNum;
    bool v4_0;
    if (v0_1 == 0) {
        v4_0 = false;
    } else {
        unsigned int i0_0 = 0;
        unsigned int i2_2;
        u32 v3_3;
        for (;;) {
            if (nNpc::commonVoiceLoadData[i0_0].Type != voiceType) {
                if ((i0_0 + 1u) < v0_1) {
                    i0_0 = i0_0 + 1u;
                } else {
                    v4_0 = false;
                    break;
                }
            } else {
                i2_2 = 0;
                for (;;) {
                    if (nNpc::commonVoiceLoadData[i2_2].Type != voiceType) {
                        if ((i2_2 + 1u) < v0_1) {
                            i2_2 = i2_2 + 1u;
                        } else {
                            v3_3 = 0;
                            break;
                        }
                    } else {
                        v3_3 = nNpc::commonVoiceLoadData[i2_2].Category;
                        break;
                    }
                }
                v4_0 = sArchiveManager::getInstance()->isTicketLoadFinish(mCommonVoiceTicket[v3_3]);
                break;
            }
        }
    }
    return v4_0;
}

bool sNpcManager::isUseCommonVoiceArc(u32 voiceCategory) {
    bool isUse = false;
    const u32 length = sControlManager::getInstance()->getUnitNum();
    for (u32 idx = 0; idx < length; idx++) {
        uControl* pCtrl = sControlManager::getInstance()->getUnitDirect(idx);
        if (pCtrl == nullptr || !pCtrl->isNpc()) {
            continue;
        }
        u32 voiceType = sNpcManager::getInstance()->getNpcVoiceType(pCtrl->getNpcId());
        if (!isCommonVoiceCategory(voiceType)) {
            continue;
        }
        u32 tmpCategory = getCommonVoiceCategory(voiceType);
        if (tmpCategory != voiceCategory) {
            continue;
        }
        if (pCtrl->mIsDisp || pCtrl->mpModel != nullptr) {
            isUse = true;
            break;
        }
    }
    return isUse;
}

const MtDTI& sNpcManager::getDTI() const {
    return sNpcManager::DTI;
}

