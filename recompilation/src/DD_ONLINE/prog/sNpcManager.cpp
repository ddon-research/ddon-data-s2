// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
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
#include "cpEquip.h"
#include "cpObjCollision.h"
#include "nCastUtility.h"
#include "nDDOUtility.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nNpc.h"
#include "nQuest.h"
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

namespace nNpc {
extern const nNpc::FuncReleaseTable FuncReleaseTbl[1] = {
    {50, 37},
};
}

namespace nNpc {
extern const u32 commonVoiceLoadDataNum = 36;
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

const MtDTI& sNpcManager::getDTI() const {
    return sNpcManager::DTI;
}

void* sNpcManager::operator new(size_t sz, u32 align) {
    return sNpcManager::getAllocator()->memAlloc(sz, align, sNpcManager::DTI.getID());
}

sNpcManager::sNpcManager() {
    // Approximate from the ELF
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

__attribute__((noinline)) sNpcManager::~sNpcManager() {
    // Approximate from the ELF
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

void sNpcManager::createProperty(MtPropertyList& s) {
    this->sUnitManager::createProperty(s);
}

MtUI* sNpcManager::createUI(MtProperty& prop) {
    return this->sUnitManager::createUI(prop);
}

__attribute__((weak)) void sNpcManager::move() {
    DDON_STUB("sNpcManager::move")
    /* stub */
}

__attribute__((weak)) estUnitType<uDDOModel, void> sNpcManager::createUnit(u32 unique_id, u32 unitID, bool IsCreateLightComp, bool IsPartnerPawn) {
    DDON_STUB("sNpcManager::createUnit")
    __builtin_unreachable();
}

__attribute__((weak)) MT_CTSTR sNpcManager::getNpcName(u32 NpcId) {
    DDON_STUB("sNpcManager::getNpcName")
    return {};
}

MT_CTSTR sNpcManager::getNpcClassName(u32 NpcId) {
    // Approximate from the ELF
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

__attribute__((weak)) void sNpcManager::setUTF8Msg(MtString& dst, MT_CTSTR src_format, ...) {
    DDON_STUB("sNpcManager::setUTF8Msg")
    /* stub */
}

__attribute__((weak)) uNpc* sNpcManager::getNpcUnit(u32 npcId) {
    DDON_STUB("sNpcManager::getNpcUnit")
    return nullptr;
}

__attribute__((weak)) void sNpcManager::createResource() {
    DDON_STUB("sNpcManager::createResource")
    /* stub */
}

__attribute__((weak)) void sNpcManager::releaseResource() {
    DDON_STUB("sNpcManager::releaseResource")
    /* stub */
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

__attribute__((weak)) void sNpcManager::applyNpcInfo(u32 NpcId, cContextInstNpc* pNpc, uControlNpc* pCtrl) {
    DDON_STUB("sNpcManager::applyNpcInfo")
    /* stub */
}

__attribute__((weak)) u32 sNpcManager::getNPCMotion(u8 category, u8 no, s32& index, f32& timer, f32& frame, f32& start, bool& dispItem) {
    DDON_STUB("sNpcManager::getNPCMotion")
    return {};
}

bool sNpcManager::isTransOff(u8 category, u8 no) {
    // Approximate from the ELF
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        return pInfo->isTransOff();
    } else {
        return false;
    }
}

bool sNpcManager::isRandomOn(u8 category, u8 no) {
    // Approximate from the ELF
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        return pInfo->isRandomOn();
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
    // Approximate from the ELF
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        return pInfo->getHeadCtrl();
    } else {
        return 0;
    }
}

u8 sNpcManager::getTurnType(u8 category, u8 no) {
    // Approximate from the ELF
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        return pInfo->getTurnType();
    } else {
        return 0;
    }
}

bool sNpcManager::isDisableCancel(u8 category, u8 no, s32 index) {
    // Approximate from the ELF
    rNPCMotionSet::InfoBinary* pInfo = mpNPCMotionSet->getInfo(static_cast<s32>(category), static_cast<u32>(no));
    if (pInfo != nullptr) {
        return pInfo->getDisableCancel(static_cast<u32>(index));
    } else {
        return false;
    }
}

u32 sNpcManager::getMotionListNum(u8 category, u8 no) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) u32 sNpcManager::getNPCMotMyRoom(u8 no, s32& index, s32& cancel, f32& timer, f32& frame, u16& haveItem, s16& itemMotNo, s16& message, u8 sex, bool isCancel) {
    DDON_STUB("sNpcManager::getNPCMotMyRoom")
    return {};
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sNpcManager::npcSyncLoad() {
    DDON_STUB("sNpcManager::npcSyncLoad")
    /* stub */
}

rkThinkData* sNpcManager::getThinkData(u32 job) const {
    return mpThinkData[job - 1u];
}

__attribute__((weak)) u32 sNpcManager::getJobId(u32 NpcId) {
    DDON_STUB("sNpcManager::getJobId")
    return {};
}

__attribute__((weak)) void sNpcManager::calcJobParam(u32 job, u32 lv, nJobParam::cJobInfo& info, u32& hp, uControlNpc* pCtrlNpc, bool isUseEx) {
    DDON_STUB("sNpcManager::calcJobParam")
    /* stub */
}

__attribute__((weak)) const uControlNpc* sNpcManager::checkPlayNpcMusic(uHuman* pPl) {
    DDON_STUB("sNpcManager::checkPlayNpcMusic")
    return nullptr;
}

cNpcCustomSkill* sNpcManager::getNpcCustomSkill(u16 thinkIndex) const {
    // Approximate from the ELF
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

__attribute__((weak)) bool sNpcManager::isHaveFunction(u32 NpcId, u32 FunctionId) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) bool sNpcManager::isHaveEnableFunction(u32 NpcId) {
    DDON_STUB("sNpcManager::isHaveEnableFunction")
    return {};
}

__attribute__((weak)) u32 sNpcManager::getFunctionId(u32 NpcId, u32 Idx) {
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

__attribute__((weak)) u32 sNpcManager::getFunctionParam(u32 NpcId, u32 FunctionId) {
    DDON_STUB("sNpcManager::getFunctionParam")
    return {};
}

__attribute__((weak)) rNpcLedgerList::cItem::cInstitutionOpenData* sNpcManager::getFunctionOpenData(u32 NpcId, u32 FunctionId, u32 Idx) {
    DDON_STUB("sNpcManager::getFunctionOpenData")
    return nullptr;
}

__attribute__((weak)) u32 sNpcManager::getFunctionOpenDataNum(u32 NpcId, u32 FunctionId) {
    DDON_STUB("sNpcManager::getFunctionOpenDataNum")
    return {};
}

__attribute__((weak)) bool sNpcManager::isEnableFunction(u32 NpcId, u32 FunctionId) {
    DDON_STUB("sNpcManager::isEnableFunction")
    return {};
}

__attribute__((weak)) u32 sNpcManager::getJobMasterState(u32 JobId) {
    DDON_STUB("sNpcManager::getJobMasterState")
    return {};
}

__attribute__((weak)) void sNpcManager::initNoraPawnIdList() {
    DDON_STUB("sNpcManager::initNoraPawnIdList")
    /* stub */
}

__attribute__((weak)) u32 sNpcManager::getNoraPawnId(u32 Idx) {
    DDON_STUB("sNpcManager::getNoraPawnId")
    return {};
}

void sNpcManager::clearNoraPawnList() {
    sNpcManager::getAllocator()->memFree(static_cast<void*>(mpNoraPawnIdList));
    mpNoraPawnIdList = nullptr;
    mIsRegisterdNoraPawnList = false;
}

cTalkMsgData* sNpcManager::getPawnTalkMsgData(const uDDOModel* pModel) {
    // Approximate from the ELF
    if (pModel != nullptr) {
        if (pModel->getCtrl() != nullptr) {
            if (pModel->getCtrl()->mCtrlType == 16) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pModel->getCtrl()) + 746)) <= 19) {
                    if (((0xC3E40ul >> static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pModel->getCtrl()) + 746)) & 63)) & 1ul) != 0) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pModel->getCtrl()) + 746)) == 19) {
                            sClanKyoten* t0 = sClanKyoten::getInstance();
                            return t0->getPawnClanBaseTalkMsgData(cContextInterface::getPawnPersonality(static_cast<const cContextInstHm*>(pModel->getCtrl()->getContextInst())));
                        } else {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pModel->getCtrl()) + 746)) == 18) {
                                sClanKyoten* t1 = sClanKyoten::getInstance();
                                return t1->getPawnExpeditionTalkMsgData(cContextInterface::getPawnPersonality(static_cast<const cContextInstHm*>(pModel->getCtrl()->getContextInst())));
                            } else {
                                return &mPawnTalkData[cContextInterface::getPawnPersonality(static_cast<const cContextInstHm*>(pModel->getCtrl()->getContextInst()))];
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

__attribute__((weak)) void sNpcManager::initPawnTalkMsgDataCore(cTalkMsgData* pTalkData, u32 Personality) {
    DDON_STUB("sNpcManager::initPawnTalkMsgDataCore")
    /* stub */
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

void sNpcManager::releaseExMotArc() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mExMotTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mExMotTicket);
    mExMotTicket = t0;
}

cNpcMeetingPlace* sNpcManager::getMeetingPlace(u32 NpcId) {
    // Approximate from the ELF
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
    // Approximate from the ELF
    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()) + 356)) <= 4u) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()) + 356)) != 1) {
            if (!mIsRegisterdNoraPawnList) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRegisterdPawnList.mLength == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getNoraPawnList();
                }
            }
        }
    }
}

void sNpcManager::loadCoMotionArc() {
    // Approximate from the ELF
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

bool sNpcManager::isFinishLoadCoMotionArc() {
    // Approximate from the ELF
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

bool sNpcManager::isUseLiteMotionStage(u32 StageNo) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

void sNpcManager::releaseCoMotionArc() {
    // Approximate from the ELF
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

bool sNpcManager::isExistNpc(u32 NpcId) {
    if (mpLedgerList != nullptr) {
        return mpLedgerList->searchNpcInfo(NpcId) != nullptr;
    } else {
        return false;
    }
}

void sNpcManager::checkCheckCollision() {
    // Approximate from the ELF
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

__attribute__((weak)) void sNpcManager::setChangeEquipMyRoom() {
    DDON_STUB("sNpcManager::setChangeEquipMyRoom")
    /* stub */
}

void sNpcManager::clearChangeEquipMyRoom() {
    mpChangeEquipNpc = nullptr;
    mReqChangeEquipMyRoom = -1;
}

bool sNpcManager::isReqChangeEquipMyRoom() {
    return mReqChangeEquipMyRoom > -1;
}

__attribute__((weak)) bool sNpcManager::isNpcUseJobParamEx(u16 stageNo, u16 groupNo, u8 unitNo, u32 questId) {
    DDON_STUB("sNpcManager::isNpcUseJobParamEx")
    return {};
}

bool sNpcManager::isNpcNoSetPS3(u16 stageNo, u16 groupNo, u8 unitNo, u32 questId) {
    // Approximate from the ELF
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

__attribute__((weak)) bool sNpcManager::isCommonVoiceCategory(u32 voiceType) {
    DDON_STUB("sNpcManager::isCommonVoiceCategory")
    return {};
}

__attribute__((weak)) u32 sNpcManager::getCommonVoiceCategory(u32 voiceType) {
    DDON_STUB("sNpcManager::getCommonVoiceCategory")
    return {};
}

MT_CTSTR sNpcManager::getCommonVoiceArcName(u32 voiceCategory) {
    // Approximate from the ELF
    u32 idx = 0;
    const nNpc::voiceLoadTbl* p1 = nNpc::voiceCateArcLoadData;
    do {
        if (p1->Type == voiceCategory) {
            return nNpc::voiceCateArcLoadData[idx].Tag;
        }
        idx += 1u;
        p1 += static_cast<int>(1);
    } while (idx <= 11u);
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

__attribute__((weak)) bool sNpcManager::isFinishLoadCommonVoiceArc(u32 voiceType) {
    DDON_STUB("sNpcManager::isFinishLoadCommonVoiceArc")
    return {};
}

__attribute__((weak)) bool sNpcManager::isUseCommonVoiceArc(u32 voiceCategory) {
    DDON_STUB("sNpcManager::isUseCommonVoiceArc")
    return {};
}

sNpcManager* sNpcManager::mpInstance;

inline sNpcManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sNpcManager::MyDTI sNpcManager::DTI("sNpcManager", &::sUnitManager::DTI, 1384ul, 0u, 0u);

MtObject* sNpcManager::MyDTI::newInstance() const {
    return new (16u) sNpcManager;
}

