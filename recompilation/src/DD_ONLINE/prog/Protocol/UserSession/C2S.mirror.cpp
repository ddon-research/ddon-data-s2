// Reconstructed from the game's DWARF debug information.
#include <new>
#include "C2S.h"
#include "../PacketData/Achievement.h"
#include "../PacketData/AreaMaster.h"
#include "../PacketData/Character.h"
#include "../PacketData/CharacterCommon.h"
#include "../PacketData/CharacterEdit.h"
#include "../PacketData/CharacterParam.h"
#include "../PacketData/Cheat.h"
#include "../PacketData/Clan.h"
#include "../PacketData/Common.h"
#include "../PacketData/Community.h"
#include "../PacketData/Context.h"
#include "../PacketData/Craft.h"
#include "../PacketData/DispelItem.h"
#include "../PacketData/Enemy.h"
#include "../PacketData/EntryBoard.h"
#include "../PacketData/Item.h"
#include "../PacketData/ItemSort.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtStream.h"
#include "../../../../MT/MtString.h"
#include "../PacketData/Pawn.h"
#include "../PacketData/Quest.h"
#include "../PacketData/QuickParty.h"
#include "../PacketData/RaidBoss.h"
#include "../PacketData/Search.h"
#include "../PacketData/Server.h"
#include "../PacketData/Stage.h"
#include "../PacketData/SupportPoint.h"
#include "../../cPacket.h"

s32 nUserSession::CPacket_C2S_ACTIVATE_JOB_ORDER_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucJobID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucRewardType) != 0) {
                if (::nPacket::Read(*pPacket, m_unRewardNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucRewardLv) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_AREA_WARP_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCurrentAreaID) != 0) {
            if (::nPacket::Read(*pPacket, m_unWarpPointID) != 0) {
                if (::nPacket::Read(*pPacket, m_unPrice) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_BOX_GACHA_BUY_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unId) != 0) {
            if (::nPacket::Read(*pPacket, m_unDrawId) != 0) {
                if (::nPacket::Read(*pPacket, m_unSettlementId) != 0) {
                    if (::nPacket::Read(*pPacket, m_unPrice) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_BUY_SHOP_GOODS_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unGoodsIndex) != 0) {
            if (::nPacket::Read(*pPacket, m_unNum) != 0) {
                if (::nPacket::Read(*pPacket, m_ucStorageType) != 0) {
                    if (::nPacket::Read(*pPacket, m_unPrice) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_CLAN_SET_MEMBER_RANK_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterID) != 0) {
            if (::nPacket::Read(*pPacket, m_unRank) != 0) {
                if (::nPacket::Read(*pPacket, m_unPermission) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_CRAFT_SKILL_UP_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_unSkillType) != 0) {
                if (::nPacket::Read(*pPacket, m_unSkillLevel) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_CRAFT_TIME_SAVE_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucNum) != 0) {
                    if (::nPacket::Read(*pPacket, m_bIsInit) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_DEBUG_QUEST_FORCE_PROGRESS_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unProgressCharacterId) != 0) {
            if (::nPacket::Read(*pPacket, m_unQuestScheduleId) != 0) {
                if (::nPacket::Read(*pPacket, m_usProcessNo) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_ENEMY_BREAK_REGION_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    if (::nPacket::Read(*pPacket, m_unSetId) != 0) {
                        if (::nPacket::Read(*pPacket, m_unRegionNo) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_ENEMY_GROUP_ENTRY_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_ENEMY_GROUP_LEAVE_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_ENEMY_KILL_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    if (::nPacket::Read(*pPacket, m_unSetId) != 0) {
                        if (::nPacket::Read(*pPacket, m_unInnerId) != 0) {
                            if (::nPacket::Read(*pPacket, m_dDropPosX) != 0) {
                                if (::nPacket::Read(*pPacket, m_fDropPosY) != 0) {
                                    if (::nPacket::Read(*pPacket, m_dDropPosZ) != 0) {
                                        if (::nPacket::Read(*pPacket, m_bIsNoBattleReword) != 0) {
                                            if (::nPacket::Read(*pPacket, m_unRegionFlag) != 0) {
                                                return 1;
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
    return 0;
}

s32 nUserSession::CPacket_C2S_GET_CRAFT_PRODUCT_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCraftMainPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_unStorageType) != 0) {
                if (::nPacket::Read(*pPacket, m_ucDebugFlag) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucCategory) != 0) {
            if (::nPacket::Read(*pPacket, m_unOffset) != 0) {
                if (::nPacket::Read(*pPacket, m_nNum) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_GET_DROP_ITEM_LIST_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    if (::nPacket::Read(*pPacket, m_unId) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_GET_ENEMY_SET_LIST_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucSubGroupId) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_GET_ITEM_SET_LIST_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_GET_PARTY_PAWN_DATA_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterId) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnId) != 0) {
                if (::nPacket::Read(*pPacket, m_bIsPawnProfile) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_JOB_VALUE_SHOP_BUY_ITEM_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucJobId) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJobValueType) != 0) {
                if (::nPacket::Read(*pPacket, m_unLineupId) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucNum) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucStorageType) != 0) {
                            if (::nPacket::Read(*pPacket, m_unPrice) != 0) {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_LEADER_QUEST_PROGRESS_REQUEST_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unKeyId) != 0) {
            if (::nPacket::Read(*pPacket, m_unQuestScheduleId) != 0) {
                if (::nPacket::Read(*pPacket, m_usProcessNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_usSequenceNo) != 0) {
                        if (::nPacket::Read(*pPacket, m_usBlockNo) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_LEARN_ABILITY_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
            if (::nPacket::Read(*pPacket, m_unAbilityID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucAbilityLv) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_LEARN_PAWN_ABILITY_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_unAbilityID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucAbilityLv) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_LEARN_PAWN_NORMAL_SKILL_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_unSkillNo) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_LEARN_PAWN_SKILL_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_unSkillID) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucSkillLv) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_LEARN_SKILL_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
            if (::nPacket::Read(*pPacket, m_unSkillID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucSkillLv) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_LOST_PAWN_WALLET_REVIVE_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnId) != 0) {
            if (::nPacket::Read(*pPacket, m_ucType) != 0) {
                if (::nPacket::Read(*pPacket, m_unReviveCost) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_PL_TOUCH_OM_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    if (::nPacket::Read(*pPacket, m_unPosId) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_QUEST_PROGRESS_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unKeyId) != 0) {
            if (::nPacket::Read(*pPacket, m_unProgressCharacterId) != 0) {
                if (::nPacket::Read(*pPacket, m_unQuestScheduleId) != 0) {
                    if (::nPacket::Read(*pPacket, m_usProcessNo) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_QUICK_PARTY_REGISTER_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unContentType) != 0) {
            if (::nPacket::Read(*pPacket, m_unNum) != 0) {
                if (::nPacket::Read(*pPacket, m_QuickPartyMatching.m_unParam1) != 0) {
                    if (::nPacket::Read(*pPacket, m_QuickPartyMatching.m_unParam2) != 0) {
                        if (::nPacket::Read(*pPacket, m_QuickPartyMatching.m_bIsJobBalance) != 0) {
                            if (::nPacket::Read(*pPacket, m_QuickPartyMatching.m_bIsLevelBalance) != 0) {
                                if (::nPacket::Read(*pPacket, m_QuickPartyMatching.m_bIsLeader) != 0) {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unId) != 0) {
            if (::nPacket::Read(*pPacket, m_unRank) != 0) {
                if (::nPacket::Read(*pPacket, m_ucNum) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_RANKING_DATA_RANK_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unId) != 0) {
            if (::nPacket::Read(*pPacket, m_unRank) != 0) {
                if (::nPacket::Read(*pPacket, m_ucNum) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_RENT_REGISTERED_PAWN_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
            if (::nPacket::Read(*pPacket, m_nRequestPawnId) != 0) {
                if (::nPacket::Read(*pPacket, m_ullUpdated) != 0) {
                    if (::nPacket::Read(*pPacket, m_unRentalCost) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_SERVER_UI_COMMAND_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unId) != 0) {
            if (::nPacket::Read(*pPacket, m_unCommand) != 0) {
                if (::nPacket::Read(*pPacket, m_unArgNum1) != 0) {
                    if (::nPacket::Read(*pPacket, m_unArgNum2) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_SET_ABILITY_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
            if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
                if (::nPacket::Read(*pPacket, m_unAbilityID) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucAbilityLv) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_SET_OFF_PAWN_SKILL_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_SET_PAWN_ABILITY_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_unAbilityID) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucAbilityLv) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_SET_PAWN_SKILL_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_unSkillID) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucSkillLv) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_SET_SKILL_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
            if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
                if (::nPacket::Read(*pPacket, m_unSkillID) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucSkillLv) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_WARP_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCurrentPointID) != 0) {
            if (::nPacket::Read(*pPacket, m_unDestPointID) != 0) {
                if (::nPacket::Read(*pPacket, m_unPrice) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
