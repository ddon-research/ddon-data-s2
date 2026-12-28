// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "nLayout.h"
#include "../../MT/MtDTI.h"
#include "Protocol/PacketData/Stage.h"
#include "cNetGameServer.h"
#include "cSetInfoEnemy.h"
#include "cSetInfoGeneralPoint.h"
#include "cSetInfoNpc.h"
#include "cSetInfoOm.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nLayout {
static const MtDTI* SetInfoDtiTable[28] = {
    &cSetInfoOm::DTI,
    &cSetInfoEnemy::DTI,
    &cSetInfoNpc::DTI,
    &cSetInfoGeneralPoint::DTI,
    &cSetInfoOmGather::DTI,
    &cSetInfoOmLadder::DTI,
    &cSetInfoOmWarp::DTI,
    &cSetInfoOmTreasureBox::DTI,
    &cSetInfoOmBoard::DTI,
    &cSetInfoOmCtrl::DTI,
    &cSetInfoOmElfSW::DTI,
    &cSetInfoOmFall::DTI,
    &cSetInfoOmLever::DTI,
    &cSetInfoOmRange::DTI,
    &cSetInfoOmText::DTI,
    &cSetInfoOmWall::DTI,
    &cSetInfoOmHakuryuu::DTI,
    &cSetInfoOmDoor::DTI,
    &cSetInfoOmBowlOfLife::DTI,
    &cSetInfoOmNav::DTI,
    &cSetInfoOmHeal::DTI,
    &cSetInfoOmBadStatus::DTI,
    &cSetInfoOmBlock::DTI,
    &cSetInfoOmEx::DTI,
    &cSetInfoOmOldDoor::DTI,
    &cSetInfoOmOneWay::DTI,
    &cSetInfoOmBreakTarget::DTI,
    nullptr,
};
}

u32 nLayout::createUniqueID(nLayout::U_KIND kind, u32 layoutGroup, u32 layoutId, s32 stageNo) {
    return ((((kind & 7) + ((layoutGroup * 4096u) & 0x1FF000u)) | ((layoutId & 31u) * 0x200000u)) | (static_cast<s32>(static_cast<unsigned int>(static_cast<sAreaExt*>(sArea::getInstance())->convertStageId(stageNo)) * 8) & 0xFF8)) | 0x80000000u;
}

u32 nLayout::createUniqueID(nLayout::U_KIND kind, u32 layoutGroup, u32 layoutId, u32 innerId, s32 stageNo) {
    return (((((kind & 7) + ((layoutGroup * 4096u) & 0x1FF000u)) | (innerId * 0x4000000u)) | ((layoutId & 31u) * 0x200000u)) | (static_cast<s32>(static_cast<unsigned int>(static_cast<sAreaExt*>(sArea::getInstance())->convertStageId(stageNo)) * 8) & 0xFF8)) | 0x80000000u;
}

u32 nLayout::createUniqueIDQuestProcess(u32 q_no, u32 blockNo, s32 stageNo, u8 processNo) {
    return (((((blockNo & 63u) * 0x100000u) + ((q_no * 4096u) & 0xFF000u)) | static_cast<int>(static_cast<unsigned int>(processNo) * 0x4000000)) | (static_cast<s32>(static_cast<unsigned int>(static_cast<sAreaExt*>(sArea::getInstance())->convertStageId(stageNo)) * 8) & 0xFF8)) | 0x80000007u;
}

u32 nLayout::createUniqueIDQuestSet(u32 QuestNo, s32 StageNo, u32 LayoutGroup, u32 LayoutId) {
    struct Source {
        static u32 createUniqueIDQuestSetSeq(u32 QuestSeq, s32 StageNo, u32 LayoutGroup, u32 LayoutId) {
            const s32 stageId = static_cast<sAreaExt*>(sArea::getInstance())->convertStageId(StageNo);
            stUniqueID uniqueid(0);
            uniqueid.mQstKind = U_QUEST;
            uniqueid.mQstStageId = stageId;
            uniqueid.mQstSeq = QuestSeq;
            uniqueid.mQstLayoutGroup = LayoutGroup;
            uniqueid.mQstLayoutId = LayoutId;
            uniqueid.mQstRsrv = 1;
            return uniqueid.mUniqueId;
        }
    };
    return Source::createUniqueIDQuestSetSeq(sQuestManagerExt::getInstance()->getQuestSeq(nQuest::QUEST_ID(QuestNo)), StageNo, LayoutGroup, LayoutId);
}

u32 nLayout::createUniqueIDQuestSetSeq(u32 QuestSeq, s32 StageNo, u32 LayoutGroup, u32 LayoutId) {
    return (((((LayoutGroup & 15u) * 0x800000u) + ((QuestSeq * 4096u) & 0x7FF000u)) | (LayoutId * 0x8000000u)) | (static_cast<s32>(static_cast<unsigned int>(static_cast<sAreaExt*>(sArea::getInstance())->convertStageId(StageNo)) * 8) & 0xFF8)) | 0x80000007u;
}

u32 nLayout::getUniqueIDStageId(u32 uniqueId) {
    return (uniqueId >> 3) & 511u;
}

u32 nLayout::getUniqueIDLayoutGroup(u32 uniqueId) {
    return (uniqueId >> 12) & 511u;
}

u32 nLayout::getUniqueIDLayoutID(u32 uniqueId) {
    return (uniqueId >> 21) & 31u;
}

u32 nLayout::getUniqueIDInnerID(u32 uniqueId) {
    return (uniqueId >> 26) & 31u;
}

u32 nLayout::delInnerIDToUniqueID(u32 uniqueId) {
    return (uniqueId & 0x3FFFFFFu) - 0x80000000u;
}

u32 nLayout::getUniqueIdQstSeq(u32 uniqueId) {
    return (uniqueId >> 12) & 2047u;
}

CDataStageLayoutID nLayout::createStageLayoutId(u32 stageNo, u32 layerNo, u32 groupNo) {
    const u32 stageId = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->convertStageNoToId(stageNo);
    CDataStageLayoutID layoutId;
    layoutId.m_unStageID = stageId;
    layoutId.m_ucLayerNo = static_cast<u8>(layerNo);
    layoutId.m_unGroupID = groupNo;
    return layoutId;
}

const MtDTI* nLayout::getSetInfoDtiFromTable(s32 index) {
    if (index >= 0 && static_cast<u32>(index) < 28u) {
        return SetInfoDtiTable[index];
    }
    return nullptr;
}

