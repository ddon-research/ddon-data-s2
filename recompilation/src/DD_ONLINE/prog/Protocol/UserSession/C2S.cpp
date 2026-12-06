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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ACHIEVEMENT_GET_PROGRESS_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ACHIEVEMENT_GET_PROGRESS_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ACHIEVEMENT_GET_REWARD_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ACHIEVEMENT_GET_REWARD_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_ACTIVATE_JOB_ORDER_REQ::WritePacket(CPacket* pPacket, u8 in_JobID, u8 in_RewardType, u32 in_RewardNo, u8 in_RewardLv) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(252)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_JobID) != 0) {
                    if (::nPacket::Write(*pPacket, in_RewardType) != 0) {
                        if (::nPacket::Write(*pPacket, in_RewardNo) != 0) {
                            if (::nPacket::Write(*pPacket, in_RewardLv) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ADD_BLACK_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ADD_BLACK_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_APPLY_FRIEND_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_APPLY_FRIEND_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_APPROVE_FRIEND_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_APPROVE_FRIEND_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_AREA_CHANGE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_AREA_CHANGE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_AREA_RANK_UP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_AREA_RANK_UP_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_AREA_WARP_REQ::WritePacket(CPacket* pPacket, u32 in_CurrentAreaID, u32 in_WarpPointID, u32 in_Price) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(168)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CurrentAreaID) != 0) {
                    if (::nPacket::Write(*pPacket, in_WarpPointID) != 0) {
                        if (::nPacket::Write(*pPacket, in_Price) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_CANCEL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_CANCEL_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_BAZAAR_EXHIBIT_REQ::WritePacket(CPacket* pPacket, u8 in_StorageType, const char* in_strItemUID, u32 in_Num, u32 in_Price, u8 in_Flag) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(433)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_StorageType) != 0) {
                    if (::nPacket::Write(*pPacket, in_strItemUID) != 0) {
                        if (::nPacket::Write(*pPacket, in_Num) != 0) {
                            if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                if (::nPacket::Write(*pPacket, in_Flag) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_EXHIBIT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_EXHIBIT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_GET_CHARACTER_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_GET_CHARACTER_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_HISTORY_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_HISTORY_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_INFO_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_ItemIdList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(430)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                u32 v0_9 = in_ItemIdList.mLength;
                if (in_ItemIdList.mBufsiz < v0_9) {
                    b3_11 = 0;
                } else {
                    int t0 = ::nPacket::Write(*pPacket, v0_9);
                    if (t0 > 0) {
                        if (v0_9 != 0) {
                            for (unsigned int i0_10 = 0;;) {
                                if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_ItemIdList.mpArray[i0_10])->m_unvalue) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                }
                                if (v0_9 != (i0_10 + 1u)) {
                                    i0_10 = i0_10 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (t0 == 0) {
                        b3_11 = 0;
                    } else {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                        b3_11 = 1;
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_PRICE_LIMIT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_GET_ITEM_PRICE_LIMIT_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_BAZAAR_PROCEEDS_REQ::WritePacket(CPacket* pPacket, u64 in_BazaarId, u32 in_ItemId, u16 in_Sequence, const MtTypedArray<CDataItemStorageIndicateNum>& in_ItemStorageIndicateNum) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(436)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_BazaarId) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, in_ItemId) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_Sequence) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_11 = in_ItemStorageIndicateNum.mLength;
                            if (in_ItemStorageIndicateNum.mBufsiz < v0_11) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_11);
                                if (t0 > 0) {
                                    if (v0_11 != 0) {
                                        for (unsigned int i0_3 = 0;;) {
                                            MtObject* t1 = in_ItemStorageIndicateNum.mpArray[i0_3];
                                            if (::nPacket::Write(*pPacket, static_cast<CDataItemStorageIndicateNum*>(t1)->m_unItemNum) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataItemStorageIndicateNum*>(t1)->m_ucStorageType) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                }
                                            }
                                            if (v0_11 != (i0_3 + 1u)) {
                                                i0_3 = i0_3 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_PROCEEDS_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_PROCEEDS_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_RECEIVE_PROCEEDS_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_RECEIVE_PROCEEDS_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BAZAAR_RE_EXHIBIT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BAZAAR_RE_EXHIBIT_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_BOX_GACHA_BUY_REQ::WritePacket(CPacket* pPacket, u32 in_Id, u32 in_DrawId, u32 in_SettlementId, u32 in_Price) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(545)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    if (::nPacket::Write(*pPacket, in_DrawId) != 0) {
                        if (::nPacket::Write(*pPacket, in_SettlementId) != 0) {
                            if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BOX_GACHA_DRAW_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BOX_GACHA_DRAW_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BOX_GACHA_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BOX_GACHA_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BOX_GACHA_RESET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BOX_GACHA_RESET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_BUY_AREA_QUEST_HINT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_BUY_AREA_QUEST_HINT_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_BUY_SHOP_GOODS_REQ::WritePacket(CPacket* pPacket, u32 in_GoodsIndex, u32 in_Num, u8 in_StorageType, u32 in_Price) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(228)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_GoodsIndex) != 0) {
                    if (::nPacket::Write(*pPacket, in_Num) != 0) {
                        if (::nPacket::Write(*pPacket, in_StorageType) != 0) {
                            if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CANCEL_CRAFT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CANCEL_CRAFT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CANCEL_FRIEND_APPLICATION_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CANCEL_FRIEND_APPLICATION_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CANCEL_PRIORITY_QUEST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CANCEL_PRIORITY_QUEST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHANGE_CAP_TO_GP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHANGE_CAP_TO_GP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHANGE_CHARACTER_EQUIP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHANGE_CHARACTER_EQUIP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHANGE_CHARACTER_STORAGE_EQUIP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHANGE_CHARACTER_STORAGE_EQUIP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHANGE_JOB_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHANGE_JOB_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, const MtTypedArray<CDataChangeEquipJobItem>& in_ChangeCharacterEquipJobItemList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(314)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_PawnID) == 0) {
                    b3_11 = 0;
                } else {
                    u32 v0_9 = in_ChangeCharacterEquipJobItemList.mLength;
                    if (in_ChangeCharacterEquipJobItemList.mBufsiz < v0_9) {
                        b3_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_9);
                        if (t0 > 0) {
                            if (v0_9 != 0) {
                                for (unsigned int i0_10 = 0;;) {
                                    MtObject* t1 = in_ChangeCharacterEquipJobItemList.mpArray[i0_10];
                                    if (::nPacket::Write(*pPacket, static_cast<CDataChangeEquipJobItem*>(t1)->m_wstrEquipJobItemUID) != 0) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataChangeEquipJobItem*>(t1)->m_ucEquipSlotNo) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        }
                                    }
                                    if (v0_9 != (i0_10 + 1u)) {
                                        i0_10 = i0_10 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 == 0) {
                            b3_11 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            b3_11 = 1;
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHANGE_PAWN_EQUIP_JOB_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHANGE_PAWN_EQUIP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHANGE_PAWN_EQUIP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHANGE_PAWN_JOB_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHANGE_PAWN_JOB_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHANGE_PAWN_STORAGE_EQUIP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHANGE_PAWN_STORAGE_EQUIP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHARACTER_DEAD_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHARACTER_DEAD_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHARACTER_DOWN_CANCEL_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHARACTER_DOWN_CANCEL_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHARACTER_DOWN_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHARACTER_DOWN_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHARACTER_GOLDEN_REVIVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHARACTER_GOLDEN_REVIVE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHARACTER_PENALTY_REVIVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHARACTER_PENALTY_REVIVE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHARACTER_POINT_REVIVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHARACTER_POINT_REVIVE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHARACTER_SEARCH_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHARACTER_SEARCH_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHARACTER_START_BAD_STATUS_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHARACTER_START_BAD_STATUS_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHARGE_REVIVE_POINT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHARGE_REVIVE_POINT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CHECK_QUEST_DISTRIBUTION_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CHECK_QUEST_DISTRIBUTION_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_APPROVE_JOIN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_APPROVE_JOIN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_BASE_GET_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_BASE_GET_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_BASE_RELEASE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_BASE_RELEASE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_CANCEL_JOIN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_CANCEL_JOIN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_CONCIERGE_GET_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_CONCIERGE_GET_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_CONCIERGE_UPDATE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_CONCIERGE_UPDATE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_CREATE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_CREATE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_EXPEL_MEMBER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_EXPEL_MEMBER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_GET_HISTORY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_GET_HISTORY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_GET_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_GET_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_GET_MEMBER_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_GET_MEMBER_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_GET_MEMBER_NUM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_GET_MEMBER_NUM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_GET_MY_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_GET_MY_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_GET_MY_JOIN_REQUEST_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_GET_MY_JOIN_REQUEST_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_GET_MY_MEMBER_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_GET_MY_MEMBER_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_INVITE_ACCEPT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_INVITE_ACCEPT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_INVITE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_INVITE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_LEAVE_MEMBER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_LEAVE_MEMBER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_NEGOTIATE_MASTER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_NEGOTIATE_MASTER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_PARTNER_PAWN_DATA_GET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_PARTNER_PAWN_DATA_GET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_PARTNER_PAWN_LIST_GET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_PARTNER_PAWN_LIST_GET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_REGISTER_JOIN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_REGISTER_JOIN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_INVITE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_INVITE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SEARCH_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SEARCH_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SETTING_UPDATE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SETTING_UPDATE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_CLAN_SET_MEMBER_RANK_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID, u32 in_Rank, u32 in_Permission) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(378)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Rank) != 0) {
                        if (::nPacket::Write(*pPacket, in_Permission) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLAN_UPDATE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLAN_UPDATE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLIENT_CHALLENGE_REQ::WritePacket(CPacket* pPacket, u8 in_CommonKeySrcSize, const u8(&in_CommonKeyEnc)[259], u8 in_PasswordSrcSize, u8 in_PasswordEncSize, const u8(&in_PasswordEnc)[62]) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(485)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CommonKeySrcSize) != 0) {
                    for (u32 t0 = 0; t0 < 259u; ++t0) {
                        if (::nPacket::Write(*pPacket, in_CommonKeyEnc[t0]) == 0) {
                            return 0;
                        }
                    }
                    if (::nPacket::Write(*pPacket, in_PasswordSrcSize) != 0) {
                        if (::nPacket::Write(*pPacket, in_PasswordEncSize) != 0) {
                            for (u32 t1 = 0; t1 < 62u; ++t1) {
                                if (::nPacket::Write(*pPacket, in_PasswordEnc[t1]) == 0) {
                                    return 0;
                                }
                            }
                            *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CLIENT_CHALLENGE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CLIENT_CHALLENGE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_COG_GET_ID_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_COG_GET_ID_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_COG_GET_SESSION_KEY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_COG_GET_SESSION_KEY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_COG_LOGIN_SKIP_DISABLE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_COG_LOGIN_SKIP_DISABLE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_COG_LOGIN_SKIP_FLAG_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_COG_LOGIN_SKIP_FLAG_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CONSUME_STORAGE_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CONSUME_STORAGE_ITEM_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_CRAFT_SKILL_ANALYZE_REQ::WritePacket(CPacket* pPacket, u8 in_CraftType, u32 in_RecipeId, u32 in_ItemId, u32 in_PawnId, const MtTypedArray<CDataCommonU32>& in_AssistPawnIds, u32 in_CreateCount) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(553)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_CraftType) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, in_RecipeId) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_ItemId) == 0) {
                            b3_11 = 0;
                        } else {
                            if (::nPacket::Write(*pPacket, in_PawnId) == 0) {
                                b3_11 = 0;
                            } else {
                                u32 v0_10 = in_AssistPawnIds.mLength;
                                if (in_AssistPawnIds.mBufsiz < v0_10) {
                                    b3_11 = 0;
                                } else {
                                    int t0 = ::nPacket::Write(*pPacket, v0_10);
                                    if (t0 > 0) {
                                        if (v0_10 != 0) {
                                            for (unsigned int i0_9 = 0;;) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_AssistPawnIds.mpArray[i0_9])->m_unvalue) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                }
                                                if (v0_10 != (i0_9 + 1u)) {
                                                    i0_9 = i0_9 + 1u;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if (t0 == 0) {
                                        b3_11 = 0;
                                    } else {
                                        if (::nPacket::Write(*pPacket, in_CreateCount) == 0) {
                                            b3_11 = 0;
                                        } else {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                            b3_11 = 1;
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
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CRAFT_SKILL_ANALYZE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CRAFT_SKILL_ANALYZE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_CRAFT_SKILL_UP_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u32 in_SkillType, u32 in_SkillLevel) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(351)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_SkillType) != 0) {
                        if (::nPacket::Write(*pPacket, in_SkillLevel) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_CRAFT_TIME_SAVE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_ID, u8 in_Num, b8 in_IsInit) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(516)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_ID) != 0) {
                        if (::nPacket::Write(*pPacket, in_Num) != 0) {
                            if (::nPacket::Write(*pPacket, in_IsInit) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CREATE_MYPAWN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CREATE_MYPAWN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CYCLE_CONTENTS_PLAY_END_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CYCLE_CONTENTS_PLAY_END_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_CYCLE_CONTENTS_PLAY_START_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_CYCLE_CONTENTS_PLAY_START_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_ADD_JOB_ORDER_PROGRESS_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_ADD_JOB_ORDER_PROGRESS_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_ENEMY_SET_PRESET_FIX_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_ENEMY_SET_PRESET_FIX_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_GET_QUEST_FLAG_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_GET_QUEST_FLAG_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_GET_QUEST_LAYOUT_FLAG_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_GET_QUEST_LAYOUT_FLAG_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_MAIN_QUEST_JUMP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_MAIN_QUEST_JUMP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_PROB_DROP_CANCEL_SET::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_PROB_DROP_CANCEL_SET::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_DEBUG_QUEST_FORCE_PROGRESS_REQ::WritePacket(CPacket* pPacket, u32 in_ProgressCharacterId, u32 in_QuestScheduleId, u16 in_ProcessNo) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(331)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ProgressCharacterId) != 0) {
                    if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                        if (::nPacket::Write(*pPacket, in_ProcessNo) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_QUEST_LAYOUT_FLAG_SET::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_QUEST_LAYOUT_FLAG_SET::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_QUEST_RESET_ALL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_QUEST_RESET_ALL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_QUEST_RESET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_QUEST_RESET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DEBUG_SET_QUEST_FLAG_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DEBUG_SET_QUEST_FLAG_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DECIDE_CHARACTER_ID_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DECIDE_CHARACTER_ID_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DECIDE_DELIVERY_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DECIDE_DELIVERY_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DELETE_FAVORITE_PAWN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DELETE_FAVORITE_PAWN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DELETE_MYPAWN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DELETE_MYPAWN_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_DELIVER_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_QuestScheduleId, u16 in_ProcessNo, const MtTypedArray<CDataItemUIDList>& in_ItemUIDList) {
    // Approximate from the ELF
    s32 b3_12;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_12 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(328)) == 0) {
            b3_12 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_12 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_QuestScheduleId) == 0) {
                    b3_12 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, in_ProcessNo) == 0) {
                        b3_12 = 0;
                    } else {
                        u32 v0_3 = in_ItemUIDList.mLength;
                        if (in_ItemUIDList.mBufsiz < v0_3) {
                            b3_12 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_3);
                            if (t0 > 0) {
                                if (v0_3 != 0) {
                                    for (unsigned int i0_11 = 0;;) {
                                        MtObject* t1 = in_ItemUIDList.mpArray[i0_11];
                                        if (::nPacket::Write(*pPacket, static_cast<CDataItemUIDList*>(t1)->m_wstrUID) != 0) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataItemUIDList*>(t1)->m_unNum) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                            }
                                        }
                                        if (v0_3 != (i0_11 + 1u)) {
                                            i0_11 = i0_11 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_12 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                b3_12 = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return b3_12;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DELIVER_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DELIVER_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DLC_GET_BOUGHT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DLC_GET_BOUGHT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DLC_GET_HISTORY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DLC_GET_HISTORY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_DLC_USE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_DLC_USE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_END_DISTRIBUTION_QUEST_CANCEL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_END_DISTRIBUTION_QUEST_CANCEL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_END_RETURN_PREPARE_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_END_RETURN_PREPARE_NOTICE::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_ENEMY_BREAK_REGION_NTC::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_SetId, u32 in_RegionNo) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(143)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            if (::nPacket::Write(*pPacket, in_SetId) != 0) {
                                if (::nPacket::Write(*pPacket, in_RegionNo) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

s32 nUserSession::CPacket_C2S_ENEMY_GROUP_ENTRY_NOTICE::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(140)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_ENEMY_GROUP_LEAVE_NOTICE::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(141)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_ENEMY_KILL_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_SetId, u32 in_InnerId, f64 in_DropPosX, f32 in_DropPosY, f64 in_DropPosZ, b8 in_IsNoBattleReword, u32 in_RegionFlag) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(142)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            if (::nPacket::Write(*pPacket, in_SetId) != 0) {
                                if (::nPacket::Write(*pPacket, in_InnerId) != 0) {
                                    if (::nPacket::Write(*pPacket, in_DropPosX) != 0) {
                                        if (::nPacket::Write(*pPacket, in_DropPosY) != 0) {
                                            if (::nPacket::Write(*pPacket, in_DropPosZ) != 0) {
                                                if (::nPacket::Write(*pPacket, in_IsNoBattleReword) != 0) {
                                                    if (::nPacket::Write(*pPacket, in_RegionFlag) != 0) {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_CREATE_REQ::WritePacket(CPacket* pPacket, u64 in_BoardID, const char* in_strPassword, const CEntryItemParam& in_Param) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(406)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BoardID) != 0) {
                    if (::nPacket::Write(*pPacket, in_strPassword) != 0) {
                        if (::nPacket::Write(*pPacket, in_Param) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_CREATE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_CREATE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_ENTRY_REQ::WritePacket(CPacket* pPacket, u64 in_BoardID, u32 in_EntryID, const char* in_strPassword) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(408)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BoardID) != 0) {
                    if (::nPacket::Write(*pPacket, in_EntryID) != 0) {
                        if (::nPacket::Write(*pPacket, in_strPassword) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_ENTRY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_ENTRY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_CHANGE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_CHANGE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_LOCK_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_LOCK_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_MYSELF_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_MYSELF_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INFO_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INVITE_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIds) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(417)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                u32 v0_9 = in_CharacterIds.mLength;
                if (in_CharacterIds.mBufsiz < v0_9) {
                    b3_11 = 0;
                } else {
                    int t0 = ::nPacket::Write(*pPacket, v0_9);
                    if (t0 > 0) {
                        if (v0_9 != 0) {
                            for (unsigned int i0_10 = 0;;) {
                                if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_CharacterIds.mpArray[i0_10])->m_unvalue) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                }
                                if (v0_9 != (i0_10 + 1u)) {
                                    i0_10 = i0_10 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (t0 == 0) {
                        b3_11 = 0;
                    } else {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                        b3_11 = 1;
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INVITE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_INVITE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_LEAVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_LEAVE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, u64 in_ID, u32 in_Offset, u32 in_Num, const CEntryBoardItemSearchParameter& in_SearchParam) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(405)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Offset) != 0) {
                        if (::nPacket::Write(*pPacket, in_Num) != 0) {
                            if (::nPacket::Write(*pPacket, in_SearchParam) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_READY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_READY_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ::WritePacket(CPacket* pPacket, u64 in_BoardID, const char* in_strPassword, const CEntryItemParam& in_Param) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(407)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_BoardID) != 0) {
                    if (::nPacket::Write(*pPacket, in_strPassword) != 0) {
                        if (::nPacket::Write(*pPacket, in_Param) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_EVENT_CODE_INPUT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_EVENT_CODE_INPUT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_EVENT_END_NTC::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_EVENT_END_NTC::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_EVENT_START_NTC::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_EVENT_START_NTC::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_EXCHANGE_DISPEL_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_EXCHANGE_DISPEL_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_EXCHANGE_OM_INSTANT_KEY_VALUE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_EXCHANGE_OM_INSTANT_KEY_VALUE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_FAVORITE_WARP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_FAVORITE_WARP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_FURNITURE_LAYOUT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_FURNITURE_LAYOUT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_FURNITURE_LIST_GET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_FURNITURE_LIST_GET_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GACHA_BUY_REQ::WritePacket(CPacket* pPacket, u32 in_Id, u32 in_DrawGroupId, u32 in_SettlementId, u32 in_Price) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(459)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    if (::nPacket::Write(*pPacket, in_DrawGroupId) != 0) {
                        if (::nPacket::Write(*pPacket, in_SettlementId) != 0) {
                            if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GACHA_BUY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GACHA_BUY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GACHA_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GACHA_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GAME_TIME_GET_BASEINFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GAME_TIME_GET_BASEINFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ABILITY_COST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ABILITY_COST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ACQUIRABLE_ABILITY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ACQUIRABLE_ABILITY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ACQUIRABLE_NORMAL_SKILL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ACQUIRABLE_NORMAL_SKILL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ACQUIRABLE_SKILL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ACQUIRABLE_SKILL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ALL_JOB_ORB_ELEMENT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ALL_JOB_ORB_ELEMENT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ALL_ORB_ELEMENT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ALL_ORB_ELEMENT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_BASE_INFO_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_BASE_INFO_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_BONUS_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_BONUS_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_INFO_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_INFO_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_MASTER_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_MASTER_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_POINT_DEBUG_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_POINT_DEBUG_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_QUEST_HINT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_QUEST_HINT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_RELEASE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_RELEASE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_SUPPLY_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_SUPPLY_INFO_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_AREA_SUPPLY_REQ::WritePacket(CPacket* pPacket, u32 in_AreaID, u8 in_StorageType, const MtTypedArray<CDataSelectItemInfo>& in_SelectItemInfoList) {
    // Approximate from the ELF
    s32 b3_12;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_12 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(241)) == 0) {
            b3_12 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_12 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_AreaID) == 0) {
                    b3_12 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, in_StorageType) == 0) {
                        b3_12 = 0;
                    } else {
                        u32 v0_3 = in_SelectItemInfoList.mLength;
                        if (in_SelectItemInfoList.mBufsiz < v0_3) {
                            b3_12 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_3);
                            if (t0 > 0) {
                                if (v0_3 != 0) {
                                    for (unsigned int i0_11 = 0;;) {
                                        MtObject* t1 = in_SelectItemInfoList.mpArray[i0_11];
                                        if (::nPacket::Write(*pPacket, static_cast<CDataSelectItemInfo*>(t1)->m_unIndex) != 0) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataSelectItemInfo*>(t1)->m_ucNum) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                            }
                                        }
                                        if (v0_3 != (i0_11 + 1u)) {
                                            i0_11 = i0_11 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_12 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                b3_12 = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return b3_12;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_SUPPLY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_SUPPLY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AREA_WARP_POINT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AREA_WARP_POINT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_AVAILABLE_BACKGROUND_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_AVAILABLE_BACKGROUND_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_BLACK_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_BLACK_LIST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ::WritePacket(CPacket* pPacket, const char* in_strfilteringContentId, const MtTypedArray<CDataCommonU32>& in_AchievementId) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(541)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_strfilteringContentId) == 0) {
                    b3_11 = 0;
                } else {
                    u32 v0_9 = in_AchievementId.mLength;
                    if (in_AchievementId.mBufsiz < v0_9) {
                        b3_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_9);
                        if (t0 > 0) {
                            if (v0_9 != 0) {
                                for (unsigned int i0_10 = 0;;) {
                                    if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_AchievementId.mpArray[i0_10])->m_unvalue) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                    }
                                    if (v0_9 != (i0_10 + 1u)) {
                                        i0_10 = i0_10 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 == 0) {
                            b3_11 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            b3_11 = 1;
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CAP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CAP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CAP_TO_GP_CHANGE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CAP_TO_GP_CHANGE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CHARACTER_EQUIP_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CHARACTER_EQUIP_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CHARACTER_PROFILE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CHARACTER_PROFILE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CHEAT_INFO_RES::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CHEAT_INFO_RES::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_COMMUNICATION_SHORTCUT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_COMMUNICATION_SHORTCUT_LIST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_CRAFT_GRADEUP_RECIPE_REQ::WritePacket(CPacket* pPacket, u8 in_Category, u32 in_Offset, s32 in_Num, const MtTypedArray<CDataCommonU32>& in_ItemList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(537)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_Category) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, in_Offset) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_Num) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_10 = in_ItemList.mLength;
                            if (in_ItemList.mBufsiz < v0_10) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_10);
                                if (t0 > 0) {
                                    if (v0_10 != 0) {
                                        for (unsigned int i0_3 = 0;;) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_ItemList.mpArray[i0_3])->m_unvalue) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                            }
                                            if (v0_10 != (i0_3 + 1u)) {
                                                i0_3 = i0_3 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_GRADEUP_RECIPE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_GRADEUP_RECIPE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_IR_COLLECTION_VALUE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_IR_COLLECTION_VALUE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_LOCKED_ELEMENT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_LOCKED_ELEMENT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_PRODUCT_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_PRODUCT_INFO_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_CRAFT_PRODUCT_REQ::WritePacket(CPacket* pPacket, u32 in_CraftMainPawnID, u32 in_StorageType, u8 in_DebugFlag) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(345)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CraftMainPawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_StorageType) != 0) {
                        if (::nPacket::Write(*pPacket, in_DebugFlag) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_PROGRESS_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_PROGRESS_LIST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_DESIGNATE_REQ::WritePacket(CPacket* pPacket, u8 in_Category, const MtTypedArray<CDataCommonU32>& in_ItemList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(536)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_Category) == 0) {
                    b3_11 = 0;
                } else {
                    u32 v0_9 = in_ItemList.mLength;
                    if (in_ItemList.mBufsiz < v0_9) {
                        b3_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_9);
                        if (t0 > 0) {
                            if (v0_9 != 0) {
                                for (unsigned int i0_10 = 0;;) {
                                    if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_ItemList.mpArray[i0_10])->m_unvalue) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                    }
                                    if (v0_9 != (i0_10 + 1u)) {
                                        i0_10 = i0_10 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 == 0) {
                            b3_11 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            b3_11 = 1;
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_DESIGNATE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_DESIGNATE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_CRAFT_RECIPE_REQ::WritePacket(CPacket* pPacket, u8 in_Category, u32 in_Offset, s32 in_Num) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(535)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Category) != 0) {
                    if (::nPacket::Write(*pPacket, in_Offset) != 0) {
                        if (::nPacket::Write(*pPacket, in_Num) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CRAFT_SETTING_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CRAFT_SETTING_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CURRENT_SET_ABILITY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CURRENT_SET_ABILITY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CURRENT_SET_SKILL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CURRENT_SET_SKILL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_NEWS_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_NEWS_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_NOW_POINT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_NOW_POINT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_POINT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_POINT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_REWARD_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_REWARD_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_STATE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_CYCLE_CONTENTS_STATE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_DISPEL_ITEM_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_DISPEL_ITEM_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_DISPEL_ITEM_SETTING_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_DISPEL_ITEM_SETTING_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_DROP_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_Id) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(148)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            if (::nPacket::Write(*pPacket, in_Id) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

s32 nUserSession::CPacket_C2S_GET_DROP_ITEM_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_Id, const MtTypedArray<CDataGatheringItemGetRequest>& in_GatheringItemGetRequestList) {
    // Approximate from the ELF
    s32 b3_12;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_12 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(149)) == 0) {
            b3_12 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_12 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) == 0) {
                    b3_12 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) == 0) {
                        b3_12 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) == 0) {
                            b3_12 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            if (::nPacket::Write(*pPacket, in_Id) == 0) {
                                b3_12 = 0;
                            } else {
                                u32 v0_3 = in_GatheringItemGetRequestList.mLength;
                                if (in_GatheringItemGetRequestList.mBufsiz < v0_3) {
                                    b3_12 = 0;
                                } else {
                                    int t0 = ::nPacket::Write(*pPacket, v0_3);
                                    if (t0 > 0) {
                                        if (v0_3 != 0) {
                                            for (unsigned int i0_11 = 0;;) {
                                                MtObject* t1 = in_GatheringItemGetRequestList.mpArray[i0_11];
                                                if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulID) != 0) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulNum) != 0) {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                    }
                                                }
                                                if (v0_3 != (i0_11 + 1u)) {
                                                    i0_11 = i0_11 + 1u;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if (t0 == 0) {
                                        b3_12 = 0;
                                    } else {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        b3_12 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return b3_12;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_DROP_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_DROP_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_DROP_ITEM_SET_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_DROP_ITEM_SET_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_END_CONTENTS_GROUP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_END_CONTENTS_GROUP_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_ENEMY_SET_LIST_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u8 in_SubGroupId) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(139)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            if (::nPacket::Write(*pPacket, in_SubGroupId) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_EQUIP_PRESET_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_EQUIP_PRESET_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_FAVORITE_PAWN_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_FAVORITE_PAWN_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_FREE_RENTAL_PAWN_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_FREE_RENTAL_PAWN_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_FRIEND_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_FRIEND_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_GAME_SETTING_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_GAME_SETTING_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_GATHERING_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_PosId, const char* in_strGatheringItemUID) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(145)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            if (::nPacket::Write(*pPacket, in_PosId) != 0) {
                                if (::nPacket::Write(*pPacket, in_strGatheringItemUID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_GATHERING_ITEM_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_GATHERING_ITEM_LIST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_GATHERING_ITEM_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_PosId, const MtTypedArray<CDataGatheringItemGetRequest>& in_GatheringItemGetRequestList) {
    // Approximate from the ELF
    s32 b3_12;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_12 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(146)) == 0) {
            b3_12 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_12 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) == 0) {
                    b3_12 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) == 0) {
                        b3_12 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) == 0) {
                            b3_12 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            if (::nPacket::Write(*pPacket, in_PosId) == 0) {
                                b3_12 = 0;
                            } else {
                                u32 v0_3 = in_GatheringItemGetRequestList.mLength;
                                if (in_GatheringItemGetRequestList.mBufsiz < v0_3) {
                                    b3_12 = 0;
                                } else {
                                    int t0 = ::nPacket::Write(*pPacket, v0_3);
                                    if (t0 > 0) {
                                        if (v0_3 != 0) {
                                            for (unsigned int i0_11 = 0;;) {
                                                MtObject* t1 = in_GatheringItemGetRequestList.mpArray[i0_11];
                                                if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulID) != 0) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulNum) != 0) {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                    }
                                                }
                                                if (v0_3 != (i0_11 + 1u)) {
                                                    i0_11 = i0_11 + 1u;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if (t0 == 0) {
                                        b3_12 = 0;
                                    } else {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        b3_12 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return b3_12;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_GATHERING_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_GATHERING_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_GP_DETAIL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_GP_DETAIL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_GP_PERIOD_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_GP_PERIOD_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_GP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_GP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_INSTANT_KEY_VALUE_STR_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_INSTANT_KEY_VALUE_STR_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_INSTANT_KEY_VALUE_UL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_INSTANT_KEY_VALUE_UL_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_ITEM_SET_LIST_REQ::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(144)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_GET_ITEM_SORTDATA_BIN_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_SortList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(506)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                u32 v0_9 = in_SortList.mLength;
                if (in_SortList.mBufsiz < v0_9) {
                    b3_11 = 0;
                } else {
                    int t0 = ::nPacket::Write(*pPacket, v0_9);
                    if (t0 > 0) {
                        if (v0_9 != 0) {
                            for (unsigned int i0_10 = 0;;) {
                                if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_SortList.mpArray[i0_10])->m_unvalue) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                }
                                if (v0_9 != (i0_10 + 1u)) {
                                    i0_10 = i0_10 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (t0 == 0) {
                        b3_11 = 0;
                    } else {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                        b3_11 = 1;
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ITEM_SORTDATA_BIN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ITEM_SORTDATA_BIN_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_ITEM_STORAGE_INFO_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataGameItemStorage>& in_GameItemStorageList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(509)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                u32 v0_9 = in_GameItemStorageList.mLength;
                if (in_GameItemStorageList.mBufsiz < v0_9) {
                    b3_11 = 0;
                } else {
                    int t0 = ::nPacket::Write(*pPacket, v0_9);
                    if (t0 > 0) {
                        if (v0_9 != 0) {
                            for (unsigned int i0_10 = 0;;) {
                                if (::nPacket::Write(*pPacket, static_cast<CDataGameItemStorage*>(in_GameItemStorageList.mpArray[i0_10])->m_ucStorageType) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                }
                                if (v0_9 != (i0_10 + 1u)) {
                                    i0_10 = i0_10 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (t0 == 0) {
                        b3_11 = 0;
                    } else {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                        b3_11 = 1;
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ITEM_STORAGE_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ITEM_STORAGE_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_JOB_CHANGE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_JOB_CHANGE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_JOB_MASTER_ORDER_PROGRESS_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_JOB_MASTER_ORDER_PROGRESS_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_JOB_ORB_TREE_STATUS_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_JOB_ORB_TREE_STATUS_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_LEADER_AREA_RELEASE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_LEADER_AREA_RELEASE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_LEARNED_ABILITY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_LEARNED_ABILITY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_LEARNED_NORMAL_SKILL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_LEARNED_NORMAL_SKILL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_LEARNED_SKILL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_LEARNED_SKILL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_LEGEND_PAWN_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_LEGEND_PAWN_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_LIGHT_QUEST_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_LIGHT_QUEST_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_LOGIN_ANNOUNCEMENT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_LOGIN_ANNOUNCEMENT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_LOST_PAWN_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_LOST_PAWN_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_LOT_QUEST_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_LOT_QUEST_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_MAIN_QUEST_COMPLETE_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_MAIN_QUEST_COMPLETE_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_MAIN_QUEST_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_MAIN_QUEST_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_MATCHING_PROFILE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_MATCHING_PROFILE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_MESSAGE_SET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_MESSAGE_SET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_MYPAWN_DATA_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_MYPAWN_DATA_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_MYPAWN_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_MYPAWN_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_MY_CHARACTER_PROFILE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_MY_CHARACTER_PROFILE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_NORA_PAWN_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_NORA_PAWN_LIST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_ListNo, const MtTypedArray<CDataGetRewardBoxItem>& in_GetRewardBoxItemList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(327)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_ListNo) == 0) {
                    b3_11 = 0;
                } else {
                    u32 v0_9 = in_GetRewardBoxItemList.mLength;
                    if (in_GetRewardBoxItemList.mBufsiz < v0_9) {
                        b3_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_9);
                        if (t0 > 0) {
                            if (v0_9 != 0) {
                                for (unsigned int i0_10 = 0;;) {
                                    if (::nPacket::Write(*pPacket, static_cast<CDataGetRewardBoxItem*>(in_GetRewardBoxItemList.mpArray[i0_10])->m_wstrUID) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                    }
                                    if (v0_9 != (i0_10 + 1u)) {
                                        i0_10 = i0_10 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 == 0) {
                            b3_11 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            b3_11 = 1;
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_OFFICIAL_PAWN_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_OFFICIAL_PAWN_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_ALL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_ALL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_OM_INSTANT_KEY_VALUE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_ORB_GAIN_EXTEND_PARAM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_ORB_GAIN_EXTEND_PARAM_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_PARTY_PAWN_DATA_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterId, u32 in_PawnId, b8 in_IsPawnProfile) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(53)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterId) != 0) {
                    if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                        if (::nPacket::Write(*pPacket, in_IsPawnProfile) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PARTY_QUEST_PROGRESS_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PARTY_QUEST_PROGRESS_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PAWN_ABILITY_COST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PAWN_ABILITY_COST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PAWN_EQUIP_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PAWN_EQUIP_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PAWN_HISTORY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PAWN_HISTORY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PAWN_LEARNED_ABILITY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PAWN_LEARNED_ABILITY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PAWN_LEARNED_SKILL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PAWN_LEARNED_SKILL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PAWN_SET_ABILITY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PAWN_SET_ABILITY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PAWN_SET_SKILL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PAWN_SET_SKILL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PAWN_TOTAL_SCORE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PAWN_TOTAL_SCORE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PLAY_POINT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PLAY_POINT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_POST_ITEM_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_POST_ITEM_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PRESET_ABILITY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PRESET_ABILITY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_PRIORITY_QUEST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_PRIORITY_QUEST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_QUEST_COMPLETE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_QUEST_COMPLETE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_QUEST_DETAIL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_QUEST_DETAIL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_QUEST_LAYOUT_FLAG_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_QUEST_LAYOUT_FLAG_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_QUEST_PARTY_BONUS_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_QUEST_PARTY_BONUS_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_QUEST_SCHEDULE_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_QUEST_SCHEDULE_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REAL_TIME_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REAL_TIME_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_RECENT_CHARACTER_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_RECENT_CHARACTER_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_RECOMMENDED_QUEST_INFO_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_RECOMMENDED_QUEST_INFO_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_DATA_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_DATA_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIdList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(47)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                u32 v0_9 = in_CharacterIdList.mLength;
                if (in_CharacterIdList.mBufsiz < v0_9) {
                    b3_11 = 0;
                } else {
                    int t0 = ::nPacket::Write(*pPacket, v0_9);
                    if (t0 > 0) {
                        if (v0_9 != 0) {
                            for (unsigned int i0_10 = 0;;) {
                                if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_CharacterIdList.mpArray[i0_10])->m_unvalue) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                }
                                if (v0_9 != (i0_10 + 1u)) {
                                    i0_10 = i0_10 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (t0 == 0) {
                        b3_11 = 0;
                    } else {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                        b3_11 = 1;
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REGISTERED_PAWN_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_RELEASE_ABILITY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_RELEASE_ABILITY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_RELEASE_ORB_ELEMENT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_RELEASE_ORB_ELEMENT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_RELEASE_SKILL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_RELEASE_SKILL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_RELEASE_WARP_POINT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_RELEASE_WARP_POINT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_RENTED_PAWN_DATA_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_RENTED_PAWN_DATA_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_RENTED_PAWN_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_RENTED_PAWN_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_RETURN_LOCATION_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_RETURN_LOCATION_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REVIVE_CHARGEABLE_TIME_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REVIVE_CHARGEABLE_TIME_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REVIVE_POINT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REVIVE_POINT_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_REWARD_BOX_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_ListNo, const MtTypedArray<CDataGetRewardBoxItem>& in_GetRewardBoxItemList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(324)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_ListNo) == 0) {
                    b3_11 = 0;
                } else {
                    u32 v0_9 = in_GetRewardBoxItemList.mLength;
                    if (in_GetRewardBoxItemList.mBufsiz < v0_9) {
                        b3_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_9);
                        if (t0 > 0) {
                            if (v0_9 != 0) {
                                for (unsigned int i0_10 = 0;;) {
                                    if (::nPacket::Write(*pPacket, static_cast<CDataGetRewardBoxItem*>(in_GetRewardBoxItemList.mpArray[i0_10])->m_wstrUID) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                    }
                                    if (v0_9 != (i0_10 + 1u)) {
                                        i0_10 = i0_10 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 == 0) {
                            b3_11 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            b3_11 = 1;
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REWARD_BOX_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REWARD_BOX_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REWARD_BOX_LIST_NUM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REWARD_BOX_LIST_NUM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_REWARD_BOX_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_REWARD_BOX_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SCREEN_SHOT_CATEGORY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SCREEN_SHOT_CATEGORY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SERVER_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SERVER_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SET_ABILITY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SET_ABILITY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SET_CONTEXT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SET_CONTEXT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SET_QUEST_INFO_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SET_QUEST_INFO_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SET_QUEST_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SET_QUEST_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SET_QUEST_OPEN_DATE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SET_QUEST_OPEN_DATE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SET_SKILL_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SET_SKILL_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SHOP_GOODS_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SHOP_GOODS_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SHORTCUT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SHORTCUT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_SPOT_INFO_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_SPOT_INFO_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_STAGE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_STAGE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_STAY_PRICE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_STAY_PRICE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_GET_STORAGE_ITEM_LIST_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU8>& in_StorageList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(78)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                u32 v0_9 = in_StorageList.mLength;
                if (in_StorageList.mBufsiz < v0_9) {
                    b3_11 = 0;
                } else {
                    int t0 = ::nPacket::Write(*pPacket, v0_9);
                    if (t0 > 0) {
                        if (v0_9 != 0) {
                            for (unsigned int i0_10 = 0;;) {
                                if (::nPacket::Write(*pPacket, static_cast<CDataCommonU8*>(in_StorageList.mpArray[i0_10])->m_ucvalue) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                }
                                if (v0_9 != (i0_10 + 1u)) {
                                    i0_10 = i0_10 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (t0 == 0) {
                        b3_11 = 0;
                    } else {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                        b3_11 = 1;
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_STORAGE_ITEM_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_STORAGE_ITEM_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_TIME_LIMITED_QUEST_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_TIME_LIMITED_QUEST_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_TUTORIAL_QUEST_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_TUTORIAL_QUEST_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_USER_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_USER_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_WARP_POINT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_WARP_POINT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_WORLD_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_WORLD_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GET_WORLD_MANAGE_QUEST_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GET_WORLD_MANAGE_QUEST_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_COURSE_GET_AVAILABLE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_COURSE_GET_AVAILABLE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_COURSE_GET_VALID_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_COURSE_GET_VALID_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_COURSE_USE_FROM_AVAILABLE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_COURSE_USE_FROM_AVAILABLE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_EDIT_GET_GP_PRICE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_EDIT_GET_GP_PRICE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_EDIT_GET_VOICE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_EDIT_GET_VOICE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_VOICE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_SHOP_CAN_BUY_PAWN_VOICE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_BUY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_BUY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_GET_LINEUP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_GET_LINEUP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_GET_TYPE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_SHOP_DISPLAY_GET_TYPE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_SHOP_GET_BUY_HISTORY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_SHOP_GET_BUY_HISTORY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_SHOP_GET_CAP_CHARGE_URL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_SHOP_GET_CAP_CHARGE_URL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_SHOP_GET_COURSE_LINEUP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_SHOP_GET_COURSE_LINEUP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_SHOP_GET_ITEM_LINEUP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_SHOP_GET_ITEM_LINEUP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GP_SHOP_GET_PAWN_LINEUP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GP_SHOP_GET_PAWN_LINEUP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GROUP_CHAT_INVITE_CHARACTER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GROUP_CHAT_INVITE_CHARACTER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GROUP_CHAT_KICK_CHARACTER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GROUP_CHAT_KICK_CHARACTER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_HP_RECOVERY_CHARACTER_COMPLETE_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_HP_RECOVERY_CHARACTER_COMPLETE_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_HP_RECOVERY_COMPLETE_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_HP_RECOVERY_COMPLETE_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_HP_RECOVERY_PAWN_COMPLETE_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_HP_RECOVERY_PAWN_COMPLETE_NOTICE::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_JOB_VALUE_SHOP_BUY_ITEM_REQ::WritePacket(CPacket* pPacket, u8 in_JobId, u8 in_JobValueType, u32 in_LineupId, u8 in_Num, u8 in_StorageType, u32 in_Price) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(568)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_JobId) != 0) {
                    if (::nPacket::Write(*pPacket, in_JobValueType) != 0) {
                        if (::nPacket::Write(*pPacket, in_LineupId) != 0) {
                            if (::nPacket::Write(*pPacket, in_Num) != 0) {
                                if (::nPacket::Write(*pPacket, in_StorageType) != 0) {
                                    if (::nPacket::Write(*pPacket, in_Price) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_JOB_VALUE_SHOP_GET_LINEUP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_JOB_VALUE_SHOP_GET_LINEUP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_JOIN_PARTY_MYPAWN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_JOIN_PARTY_MYPAWN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_JOIN_PARTY_RENTED_PAWN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_JOIN_PARTY_RENTED_PAWN_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_LEADER_QUEST_PROGRESS_REQUEST_REQ::WritePacket(CPacket* pPacket, u32 in_KeyId, u32 in_QuestScheduleId, u16 in_ProcessNo, u16 in_SequenceNo, u16 in_BlockNo) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(98)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_KeyId) != 0) {
                    if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                        if (::nPacket::Write(*pPacket, in_ProcessNo) != 0) {
                            if (::nPacket::Write(*pPacket, in_SequenceNo) != 0) {
                                if (::nPacket::Write(*pPacket, in_BlockNo) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

s32 nUserSession::CPacket_C2S_LEARN_ABILITY_REQ::WritePacket(CPacket* pPacket, u8 in_Job, u32 in_AbilityID, u8 in_AbilityLv) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(192)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Job) != 0) {
                    if (::nPacket::Write(*pPacket, in_AbilityID) != 0) {
                        if (::nPacket::Write(*pPacket, in_AbilityLv) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LEARN_NORMAL_SKILL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LEARN_NORMAL_SKILL_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_LEARN_PAWN_ABILITY_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u32 in_AbilityID, u8 in_AbilityLv) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(195)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_AbilityID) != 0) {
                        if (::nPacket::Write(*pPacket, in_AbilityLv) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_LEARN_PAWN_NORMAL_SKILL_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u32 in_SkillNo) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(193)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Job) != 0) {
                        if (::nPacket::Write(*pPacket, in_SkillNo) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_LEARN_PAWN_SKILL_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u32 in_SkillID, u8 in_SkillLv) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(194)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Job) != 0) {
                        if (::nPacket::Write(*pPacket, in_SkillID) != 0) {
                            if (::nPacket::Write(*pPacket, in_SkillLv) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

s32 nUserSession::CPacket_C2S_LEARN_SKILL_REQ::WritePacket(CPacket* pPacket, u8 in_Job, u32 in_SkillID, u8 in_SkillLv) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(191)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Job) != 0) {
                    if (::nPacket::Write(*pPacket, in_SkillID) != 0) {
                        if (::nPacket::Write(*pPacket, in_SkillLv) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LIGHT_QUEST_GP_COMPLETE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LIGHT_QUEST_GP_COMPLETE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOADING_GET_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LOADING_GET_INFO_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_LOBBY_CHAT_MSG_REQ::WritePacket(CPacket* pPacket, u8 in_Type, u32 in_TargetID, const char* in_strMessage) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(15)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Type) != 0) {
                    if (::nPacket::Write(*pPacket, in_TargetID) != 0) {
                        if (::nPacket::Write(*pPacket, in_strMessage) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOBBY_CHAT_MSG_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LOBBY_CHAT_MSG_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOBBY_DATA_MSG_REQ::WritePacket(CPacket* pPacket, u8 in_Type, u32 in_CharacterID, const MtMemoryStream& in_Data) {
    s32 size;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(17)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Type) != 0) {
                    if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                        size = const_cast<MtMemoryStream&>(in_Data).getPosition();
                        if (::nPacket::Write(*pPacket, size) != 0) {
                            if (::nPacket::Write(*pPacket, static_cast<const u8*>(const_cast<MtMemoryStream&>(in_Data).getBuffer()), size) != 0) {
                                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOBBY_DATA_MSG_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LOBBY_DATA_MSG_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOBBY_JOIN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LOBBY_JOIN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOBBY_LEAVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LOBBY_LEAVE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_LOGIN_REQ::WritePacket(CPacket* pPacket, const char* in_strSessionKey, u8 in_Platform, u32 in_ClientVersion) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(2)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_strSessionKey) != 0) {
                    if (::nPacket::Write(*pPacket, in_Platform) != 0) {
                        if (::nPacket::Write(*pPacket, in_ClientVersion) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOGIN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LOGIN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOGOUT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LOGOUT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOST_PAWN_GOLDEN_REVIVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LOST_PAWN_GOLDEN_REVIVE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOST_PAWN_POINT_REVIVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LOST_PAWN_POINT_REVIVE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_LOST_PAWN_REVIVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_LOST_PAWN_REVIVE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_LOST_PAWN_WALLET_REVIVE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnId, u8 in_Type, u32 in_ReviveCost) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(66)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    if (::nPacket::Write(*pPacket, in_Type) != 0) {
                        if (::nPacket::Write(*pPacket, in_ReviveCost) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MAIL_DELETE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MAIL_DELETE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MAIL_GET_LIST_DATA_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MAIL_GET_LIST_DATA_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MAIL_GET_LIST_FOOT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MAIL_GET_LIST_FOOT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MAIL_GET_LIST_HEAD_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MAIL_GET_LIST_HEAD_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MAIL_GET_TEXT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MAIL_GET_TEXT_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_MAIL_SEND_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIdList, const char* in_strMailText) {
    // Approximate from the ELF
    s32 b3_10;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_10 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(446)) == 0) {
            b3_10 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_10 = 0;
            } else {
                u32 v0_9 = in_CharacterIdList.mLength;
                if (in_CharacterIdList.mBufsiz < v0_9) {
                    b3_10 = 0;
                } else {
                    int t0 = ::nPacket::Write(*pPacket, v0_9);
                    if (t0 > 0) {
                        if (v0_9 != 0) {
                            for (unsigned int i0_10 = 0;;) {
                                if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_CharacterIdList.mpArray[i0_10])->m_unvalue) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                }
                                if (v0_9 != (i0_10 + 1u)) {
                                    i0_10 = i0_10 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (t0 == 0) {
                        b3_10 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_strMailText) == 0) {
                            b3_10 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            b3_10 = 1;
                        }
                    }
                }
            }
        }
    }
    return b3_10;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MAIL_SEND_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MAIL_SEND_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MASTER_THROW_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MASTER_THROW_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_MOVE_IN_SERVER_REQ::WritePacket(CPacket* pPacket, const char* in_strSessionKey, u8 in_Platform, u32 in_ClientVersion) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(5)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_strSessionKey) != 0) {
                    if (::nPacket::Write(*pPacket, in_Platform) != 0) {
                        if (::nPacket::Write(*pPacket, in_ClientVersion) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MOVE_IN_SERVER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MOVE_IN_SERVER_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_MOVE_ITEM_REQ::WritePacket(CPacket* pPacket, u8 in_SourceGameStorageType, const MtTypedArray<CDataMoveItemUIDFromTo>& in_ItemUIDList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(81)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_SourceGameStorageType) == 0) {
                    b3_11 = 0;
                } else {
                    u32 v0_9 = in_ItemUIDList.mLength;
                    if (in_ItemUIDList.mBufsiz < v0_9) {
                        b3_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_9);
                        if (t0 > 0) {
                            if (v0_9 != 0) {
                                for (unsigned int i0_10 = 0;;) {
                                    MtObject* t1 = in_ItemUIDList.mpArray[i0_10];
                                    if (::nPacket::Write(*pPacket, static_cast<CDataMoveItemUIDFromTo*>(t1)->m_wstrUID) != 0) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataMoveItemUIDFromTo*>(t1)->m_unNum) != 0) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataMoveItemUIDFromTo*>(t1)->m_ucSrcStorageType) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataMoveItemUIDFromTo*>(t1)->m_ucDstStorageType) != 0) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataMoveItemUIDFromTo*>(t1)->m_usSlotNo) != 0) {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    if (v0_9 != (i0_10 + 1u)) {
                                        i0_10 = i0_10 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 == 0) {
                            b3_11 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            b3_11 = 1;
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MOVE_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MOVE_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MOVE_OUT_SERVER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MOVE_OUT_SERVER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MY_ROOM_BGM_UPDATE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MY_ROOM_BGM_UPDATE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_MY_ROOM_RELEASE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_MY_ROOM_RELEASE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_NG_WORD_GET_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_NG_WORD_GET_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTNER_PAWN_SET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTNER_PAWN_SET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_BREAKUP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_BREAKUP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_CHANGE_LEADER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_CHANGE_LEADER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_CREATE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_CREATE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_GET_CONTENT_NUMBER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_GET_CONTENT_NUMBER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_INVITE_CANCEL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_INVITE_CANCEL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_INVITE_CHARACTER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_INVITE_CHARACTER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_INVITE_ENTRY_CANCEL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_INVITE_ENTRY_CANCEL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_INVITE_ENTRY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_INVITE_ENTRY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_INVITE_REFUSE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_INVITE_REFUSE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_PARTY_INVITE_REQ::WritePacket(CPacket* pPacket, u16 in_ServerId, u32 in_PartyId, u32 in_Sequence, u8 in_PartyJoinNum) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(22)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ServerId) != 0) {
                    if (::nPacket::Write(*pPacket, in_PartyId) != 0) {
                        if (::nPacket::Write(*pPacket, in_Sequence) != 0) {
                            if (::nPacket::Write(*pPacket, in_PartyJoinNum) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_INVITE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_INVITE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_JOIN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_JOIN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_LEAVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_LEAVE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_MEMBER_KICK_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_MEMBER_KICK_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_MEMBER_SET_VALUE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_MEMBER_SET_VALUE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_PARTY_SEARCH_REQ::WritePacket(CPacket* pPacket, const CPartySearchParameter& in_SearchParam) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(35)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SearchParam.m_unObjectiveType1) != 0) {
                    if (::nPacket::Write(*pPacket, in_SearchParam.m_unPlayStyle) != 0) {
                        if (::nPacket::Write(*pPacket, in_SearchParam.m_CharacterParam) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_SEARCH_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_SEARCH_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PARTY_WARP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PARTY_WARP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_DEAD_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_DEAD_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_DOWN_CANCEL_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_DOWN_CANCEL_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_DOWN_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_DOWN_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_CANCEL_SALLY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_CANCEL_SALLY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_MY_SALLY_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_MY_SALLY_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ::WritePacket(CPacket* pPacket, u32 in_PawnRewardBoxId, const MtTypedArray<CDataGatheringItemGetRequest>& in_GatheringItemGetRequestList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(563)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_PawnRewardBoxId) == 0) {
                    b3_11 = 0;
                } else {
                    u32 v0_9 = in_GatheringItemGetRequestList.mLength;
                    if (in_GatheringItemGetRequestList.mBufsiz < v0_9) {
                        b3_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_9);
                        if (t0 > 0) {
                            if (v0_9 != 0) {
                                for (unsigned int i0_10 = 0;;) {
                                    MtObject* t1 = in_GatheringItemGetRequestList.mpArray[i0_10];
                                    if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulID) != 0) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataGatheringItemGetRequest*>(t1)->m_ulNum) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        }
                                    }
                                    if (v0_9 != (i0_10 + 1u)) {
                                        i0_10 = i0_10 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 == 0) {
                            b3_11 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            b3_11 = 1;
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_REWARD_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_GET_SALLY_REWARD_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_EXPEDITION_SALLY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_EXPEDITION_SALLY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_GOLDEN_REVIVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_GOLDEN_REVIVE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_LIKABILITY_REWARD_GET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_LIKABILITY_REWARD_GET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_LIKABILITY_REWARD_LIST_GET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_LIKABILITY_REWARD_LIST_GET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_LOST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_LOST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_POINT_REVIVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_POINT_REVIVE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PAWN_START_BAD_STATUS_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PAWN_START_BAD_STATUS_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PHOTO_GET_AUTH_ADDRESS_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PHOTO_GET_AUTH_ADDRESS_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PHOTO_TAKE_NTC::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PHOTO_TAKE_NTC::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PING_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PING_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PLAY_END_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PLAY_END_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PLAY_ENTRY_CANCEL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PLAY_ENTRY_CANCEL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PLAY_ENTRY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PLAY_ENTRY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PLAY_INTERRUPT_ANSWER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PLAY_INTERRUPT_ANSWER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PLAY_INTERRUPT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PLAY_INTERRUPT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PLAY_START_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PLAY_START_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PLAY_START_TIMER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PLAY_START_TIMER_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_PL_TOUCH_OM_NOTICE::WritePacket(CPacket* pPacket, const CStageLayoutID& in_LayoutId, u32 in_PosId) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(150)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_LayoutId.m_unStageID) != 0) {
                    if (::nPacket::Write(*pPacket, in_LayoutId.m_ucLayerNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_LayoutId.m_unGroupID) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            if (::nPacket::Write(*pPacket, in_PosId) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PRESENT_FOR_PARTNER_PAWN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PRESENT_FOR_PARTNER_PAWN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_PRT_READY_SET_RETURN_SESSION::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_PRT_READY_SET_RETURN_SESSION::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_QUEST_CANCEL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_QUEST_CANCEL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_QUEST_LOG_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_QUEST_LOG_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_QUEST_ORDER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_QUEST_ORDER_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_QUEST_PROGRESS_REQ::WritePacket(CPacket* pPacket, u32 in_KeyId, u32 in_ProgressCharacterId, u32 in_QuestScheduleId, u16 in_ProcessNo) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(97)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_KeyId) != 0) {
                    if (::nPacket::Write(*pPacket, in_ProgressCharacterId) != 0) {
                        if (::nPacket::Write(*pPacket, in_QuestScheduleId) != 0) {
                            if (::nPacket::Write(*pPacket, in_ProcessNo) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_QUICK_PARTY_CANCEL_NTC::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_QUICK_PARTY_CANCEL_NTC::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_QUICK_PARTY_ENTRY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_QUICK_PARTY_ENTRY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_QUICK_PARTY_REFUSE_NTC::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_QUICK_PARTY_REFUSE_NTC::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_QUICK_PARTY_REGISTER_QUEST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_QUICK_PARTY_REGISTER_QUEST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_QUICK_PARTY_REGISTER_REQ::WritePacket(CPacket* pPacket, u32 in_ContentType, u32 in_Num, const CQuickPartyMatching& in_QuickPartyMatching) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(37)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_ContentType) != 0) {
                    if (::nPacket::Write(*pPacket, in_Num) != 0) {
                        if (::nPacket::Write(*pPacket, in_QuickPartyMatching.m_unParam1) != 0) {
                            if (::nPacket::Write(*pPacket, in_QuickPartyMatching.m_unParam2) != 0) {
                                if (::nPacket::Write(*pPacket, in_QuickPartyMatching.m_bIsJobBalance) != 0) {
                                    if (::nPacket::Write(*pPacket, in_QuickPartyMatching.m_bIsLevelBalance) != 0) {
                                        if (::nPacket::Write(*pPacket, in_QuickPartyMatching.m_bIsLeader) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RANKING_BOARD_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RANKING_BOARD_LIST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_RANKING_DATA_CHARACTER_ID_REQ::WritePacket(CPacket* pPacket, u32 in_Id, const MtTypedArray<CDataCommonU32>& in_CharacterIdList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(457)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_Id) == 0) {
                    b3_11 = 0;
                } else {
                    u32 v0_9 = in_CharacterIdList.mLength;
                    if (in_CharacterIdList.mBufsiz < v0_9) {
                        b3_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_9);
                        if (t0 > 0) {
                            if (v0_9 != 0) {
                                for (unsigned int i0_10 = 0;;) {
                                    if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_CharacterIdList.mpArray[i0_10])->m_unvalue) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                    }
                                    if (v0_9 != (i0_10 + 1u)) {
                                        i0_10 = i0_10 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 == 0) {
                            b3_11 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            b3_11 = 1;
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RANKING_DATA_CHARACTER_ID_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RANKING_DATA_CHARACTER_ID_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_REQ::WritePacket(CPacket* pPacket, u32 in_Id, u32 in_Rank, u8 in_Num) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(456)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    if (::nPacket::Write(*pPacket, in_Rank) != 0) {
                        if (::nPacket::Write(*pPacket, in_Num) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_C2S_RANKING_DATA_RANK_REQ::WritePacket(CPacket* pPacket, u32 in_Id, u32 in_Rank, u8 in_Num) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(455)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    if (::nPacket::Write(*pPacket, in_Rank) != 0) {
                        if (::nPacket::Write(*pPacket, in_Num) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_REGISTER_FAVORITE_FRIEND_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_REGISTER_FAVORITE_FRIEND_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_REGISTER_FAVORITE_WARP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_REGISTER_FAVORITE_WARP_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_REGISTER_PRESET_ABILITY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_REGISTER_PRESET_ABILITY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RELEASE_JOB_ORB_ELEMENT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RELEASE_JOB_ORB_ELEMENT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RELEASE_ORB_ELEMENT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RELEASE_ORB_ELEMENT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RELEASE_PAWN_ORB_ELEMENT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RELEASE_PAWN_ORB_ELEMENT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RELEASE_WARP_POINT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RELEASE_WARP_POINT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_REMOVE_BLACK_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_REMOVE_BLACK_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_REMOVE_FRIEND_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_REMOVE_FRIEND_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RENTAL_PAWN_LOST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RENTAL_PAWN_LOST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_RENT_REGISTERED_PAWN_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo, s32 in_RequestPawnId, u64 in_Updated, u32 in_RentalCost) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(49)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_RequestPawnId) != 0) {
                        if (::nPacket::Write(*pPacket, in_Updated) != 0) {
                            if (::nPacket::Write(*pPacket, in_RentalCost) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_REPORT_JOB_ORDER_PROGRESS_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_REPORT_JOB_ORDER_PROGRESS_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_REPORT_SITE_GET_ADDRESS_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_REPORT_SITE_GET_ADDRESS_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_RESERVE_SERVER_REQ::WritePacket(CPacket* pPacket, u16 in_GameServerUniqueID, u8 in_Type, u8 in_RotationServerID, const MtTypedArray<CDataCommonU32>& in_ReserveInfoList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(20)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_GameServerUniqueID) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, in_Type) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_RotationServerID) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_10 = in_ReserveInfoList.mLength;
                            if (in_ReserveInfoList.mBufsiz < v0_10) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_10);
                                if (t0 > 0) {
                                    if (v0_10 != 0) {
                                        for (unsigned int i0_3 = 0;;) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_ReserveInfoList.mpArray[i0_3])->m_unvalue) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                            }
                                            if (v0_10 != (i0_3 + 1u)) {
                                                i0_3 = i0_3 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RESERVE_SERVER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RESERVE_SERVER_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RESET_CRAFTPOINT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RESET_CRAFTPOINT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RESET_JOBPOINT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RESET_JOBPOINT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_RETURN_RENTED_PAWN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_RETURN_RENTED_PAWN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SELL_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SELL_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_BINARY_MSG_ALL_NOTICE::WritePacket(CPacket* pPacket, const MtMemoryStream& in_Data) {
    s32 size;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(129)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                size = const_cast<MtMemoryStream&>(in_Data).getPosition();
                if (::nPacket::Write(*pPacket, size) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<const u8*>(const_cast<MtMemoryStream&>(in_Data).getBuffer()), size) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_BINARY_MSG_ALL_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SEND_BINARY_MSG_ALL_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_BINARY_MSG_NOTICE::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_CharacterIDList, const MtMemoryStream& in_Data) {
    s32 size;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(130)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                u32 t0 = in_CharacterIDList.mLength;
                if (t0 <= in_CharacterIDList.mBufsiz) {
                    s32 t1 = ::nPacket::Write(*pPacket, t0);
                    if (t1 > 0 && t0 != 0) {
                        for (u32 t2 = 0; t2 < t0; ++t2) {
                            if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_CharacterIDList.mpArray[t2])->m_unvalue) != 0) {
                                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                            }
                        }
                    }
                    if (t1 != 0) {
                        size = const_cast<MtMemoryStream&>(in_Data).getPosition();
                        if (::nPacket::Write(*pPacket, size) != 0) {
                            if (::nPacket::Write(*pPacket, static_cast<const u8*>(const_cast<MtMemoryStream&>(in_Data).getBuffer()), size) != 0) {
                                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_BINARY_MSG_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SEND_BINARY_MSG_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SEND_LEADER_WAIT_ORDER_QUEST_LIST_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommonU32>& in_QuestScheduleIdList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(134)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                u32 v0_9 = in_QuestScheduleIdList.mLength;
                if (in_QuestScheduleIdList.mBufsiz < v0_9) {
                    b3_11 = 0;
                } else {
                    int t0 = ::nPacket::Write(*pPacket, v0_9);
                    if (t0 > 0) {
                        if (v0_9 != 0) {
                            for (unsigned int i0_10 = 0;;) {
                                if (::nPacket::Write(*pPacket, static_cast<CDataCommonU32*>(in_QuestScheduleIdList.mpArray[i0_10])->m_unvalue) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                }
                                if (v0_9 != (i0_10 + 1u)) {
                                    i0_10 = i0_10 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (t0 == 0) {
                        b3_11 = 0;
                    } else {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                        b3_11 = 1;
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_LEADER_WAIT_ORDER_QUEST_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SEND_LEADER_WAIT_ORDER_QUEST_LIST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SEND_TELL_MSG_REQ::WritePacket(CPacket* pPacket, const CCommunityCharacterBaseInfo& in_CharacterInfo, const char* in_strMessage) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(16)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterInfo.m_unCharacterID) != 0) {
                    if (::nPacket::Write(*pPacket, in_CharacterInfo.m_CharacterName.m_wstrFirstName) != 0) {
                        if (::nPacket::Write(*pPacket, in_CharacterInfo.m_CharacterName.m_wstrLastName) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            if (::nPacket::Write(*pPacket, in_CharacterInfo.m_wstrClanName) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                if (::nPacket::Write(*pPacket, in_strMessage) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SEND_TELL_MSG_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SEND_TELL_MSG_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SERVER_UI_COMMAND_REQ::WritePacket(CPacket* pPacket, u32 in_Id, u32 in_Command, u32 in_ArgNum1, u32 in_ArgNum2) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(542)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Id) != 0) {
                    if (::nPacket::Write(*pPacket, in_Command) != 0) {
                        if (::nPacket::Write(*pPacket, in_ArgNum1) != 0) {
                            if (::nPacket::Write(*pPacket, in_ArgNum2) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

s32 nUserSession::CPacket_C2S_SET_ABILITY_REQ::WritePacket(CPacket* pPacket, u8 in_Job, u8 in_SlotNo, u32 in_AbilityID, u8 in_AbilityLv) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(203)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Job) != 0) {
                    if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_AbilityID) != 0) {
                            if (::nPacket::Write(*pPacket, in_AbilityLv) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_ARISEN_PROFILE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_ARISEN_PROFILE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_CHARACTER_BIN_SAVEDATA_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_CHARACTER_BIN_SAVEDATA_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SET_COMMUNICATION_SHORTCUT_LIST_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCommunicationShortCut>& in_ShortcutList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(359)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                u32 v0_9 = in_ShortcutList.mLength;
                if (in_ShortcutList.mBufsiz < v0_9) {
                    b3_11 = 0;
                } else {
                    int t0 = ::nPacket::Write(*pPacket, v0_9);
                    if (t0 > 0) {
                        if (v0_9 != 0) {
                            for (unsigned int i0_10 = 0;;) {
                                MtObject* t1 = in_ShortcutList.mpArray[i0_10];
                                if (::nPacket::Write(*pPacket, static_cast<CDataCommunicationShortCut*>(t1)->m_unPageNo) != 0) {
                                    if (::nPacket::Write(*pPacket, static_cast<CDataCommunicationShortCut*>(t1)->m_unButtonNo) != 0) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCommunicationShortCut*>(t1)->m_ucType) != 0) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCommunicationShortCut*>(t1)->m_ucCategory) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataCommunicationShortCut*>(t1)->m_unId) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                }
                                            }
                                        }
                                    }
                                }
                                if (v0_9 != (i0_10 + 1u)) {
                                    i0_10 = i0_10 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (t0 == 0) {
                        b3_11 = 0;
                    } else {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                        b3_11 = 1;
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_COMMUNICATION_SHORTCUT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_COMMUNICATION_SHORTCUT_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_CONTEXT_BASE_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_CONTEXT_BASE_NOTICE::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SET_CONTEXT_NOTICE::WritePacket(CPacket* pPacket, const CContextSetInfo& in_Context) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(427)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Context.m_Base.m_unID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Context.m_Base.m_unUniqueID) != 0) {
                        if (::nPacket::Write(*pPacket, in_Context.m_Base.m_nStageNo) != 0) {
                            if (::nPacket::Write(*pPacket, in_Context.m_Base.m_nEncountArea) != 0) {
                                if (::nPacket::Write(*pPacket, in_Context.m_Base.m_nMasterIndex) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                    if (::nPacket::Write(*pPacket, in_Context.m_Additional) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_CONTEXT_NOTICE::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_CONTEXT_NOTICE::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_FAVORITE_PAWN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_FAVORITE_PAWN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_INSTANT_KEY_VALUE_STR_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_INSTANT_KEY_VALUE_STR_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_INSTANT_KEY_VALUE_UL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_INSTANT_KEY_VALUE_UL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_ITEM_SORTDATA_BIN_REQ::WritePacket(CPacket* pPacket, const CDataItemSort& in_SortData) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(507)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SortData.m_ucStorageType) != 0) {
                    for (u32 t0 = 0; t0 < 1024u; ++t0) {
                        if (::nPacket::Write(*pPacket, in_SortData.m_ucBin[t0]) == 0) {
                            return 0;
                        }
                    }
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_ITEM_SORTDATA_BIN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_ITEM_SORTDATA_BIN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_MATCHING_PROFILE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_MATCHING_PROFILE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_MESSAGE_SET_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataCharacterMsgSet>& in_MessageSetList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(361)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                u32 t0 = in_MessageSetList.mLength;
                if (t0 <= in_MessageSetList.mBufsiz) {
                    s32 t1 = ::nPacket::Write(*pPacket, t0);
                    if (t1 > 0) {
                        for (u32 t2 = 0; t2 < t0; ++t2) {
                            ::nPacket::Write(*pPacket, *static_cast<CDataCharacterMsgSet*>(in_MessageSetList.mpArray[t2]));
                        }
                    }
                    if (t1 != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_MESSAGE_SET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_MESSAGE_SET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_OBJECTIVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_OBJECTIVE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_OFF_ABILITY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_OFF_ABILITY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_OFF_PAWN_ABILITY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_OFF_PAWN_ABILITY_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SET_OFF_PAWN_SKILL_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u8 in_SlotNo) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(208)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Job) != 0) {
                        if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_OFF_SKILL_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_OFF_SKILL_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_OM_INSTANT_KEY_VALUE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_OM_INSTANT_KEY_VALUE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_ONLINE_STATUS_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_ONLINE_STATUS_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SET_PAWN_ABILITY_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u8 in_SlotNo, u32 in_AbilityID, u8 in_AbilityLv) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(205)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Job) != 0) {
                        if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                            if (::nPacket::Write(*pPacket, in_AbilityID) != 0) {
                                if (::nPacket::Write(*pPacket, in_AbilityLv) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_PAWN_PROFILE_COMMENT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_PAWN_PROFILE_COMMENT_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SET_PAWN_PROFILE_REQ::WritePacket(CPacket* pPacket, u32 in_PawnId, const CArisenProfile& in_ProfileInfo, const char* in_strComment) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(265)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnId) != 0) {
                    if (::nPacket::Write(*pPacket, in_ProfileInfo.m_ucBackgroundID) != 0) {
                        if (::nPacket::Write(*pPacket, in_ProfileInfo.m_Title.m_unUid) != 0) {
                            if (::nPacket::Write(*pPacket, in_ProfileInfo.m_Title.m_unIndex) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                if (::nPacket::Write(*pPacket, in_ProfileInfo.m_usMotionID) != 0) {
                                    if (::nPacket::Write(*pPacket, in_ProfileInfo.m_unMotionFrameNo) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        if (::nPacket::Write(*pPacket, in_strComment) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_PAWN_PROFILE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_PAWN_PROFILE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SET_PAWN_SKILL_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, u8 in_Job, u8 in_SlotNo, u32 in_SkillID, u8 in_SkillLv) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(204)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Job) != 0) {
                        if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                            if (::nPacket::Write(*pPacket, in_SkillID) != 0) {
                                if (::nPacket::Write(*pPacket, in_SkillLv) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_PRESET_ABILITY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_PRESET_ABILITY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_PRESET_ABILITY_NAME_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_PRESET_ABILITY_NAME_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_PRIORITY_QUEST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_PRIORITY_QUEST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_RAID_BOSS_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_RAID_BOSS_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_SHORTCUT_LIST_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataShortCut>& in_ShortcutList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(357)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                u32 t0 = in_ShortcutList.mLength;
                if (t0 <= in_ShortcutList.mBufsiz) {
                    s32 t1 = ::nPacket::Write(*pPacket, t0);
                    if (t1 > 0) {
                        for (u32 t2 = 0; t2 < t0; ++t2) {
                            ::nPacket::Write(*pPacket, *static_cast<CDataShortCut*>(in_ShortcutList.mpArray[t2]));
                        }
                    }
                    if (t1 != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_SHORTCUT_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_SHORTCUT_LIST_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SET_SKILL_REQ::WritePacket(CPacket* pPacket, u8 in_Job, u8 in_SlotNo, u32 in_SkillID, u8 in_SkillLv) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(202)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_Job) != 0) {
                    if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                        if (::nPacket::Write(*pPacket, in_SkillID) != 0) {
                            if (::nPacket::Write(*pPacket, in_SkillLv) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SET_WORLD_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SET_WORLD_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_STAMP_BONUS_ADD_TOTAL_NUM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_STAMP_BONUS_ADD_TOTAL_NUM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_STAMP_BONUS_CHECK_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_STAMP_BONUS_CHECK_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_STAMP_BONUS_GET_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_STAMP_BONUS_GET_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_STAMP_BONUS_RECIEVE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_STAMP_BONUS_RECIEVE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_START_ATTACH_ELEMENT_REQ::WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, const MtTypedArray<CDataCraftElement>& in_CraftElementList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    // Approximate from the ELF
    s32 b6_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b6_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(348)) == 0) {
            b6_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b6_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_strEquipItemUID) == 0) {
                    b6_11 = 0;
                } else {
                    u32 v0_11 = in_CraftElementList.mLength;
                    if (in_CraftElementList.mBufsiz < v0_11) {
                        b6_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_11);
                        if (t0 > 0) {
                            if (v0_11 != 0) {
                                for (unsigned int i0_9 = 0;;) {
                                    MtObject* t1 = in_CraftElementList.mpArray[i0_9];
                                    if (::nPacket::Write(*pPacket, static_cast<CDataCraftElement*>(t1)->m_wstrItemUID) != 0) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCraftElement*>(t1)->m_ucSlotNo) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        }
                                    }
                                    if (v0_11 != (i0_9 + 1u)) {
                                        i0_9 = i0_9 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 != 0) {
                            if (::nPacket::Write(*pPacket, in_CraftMainPawnID) == 0) {
                                b6_11 = 0;
                            } else {
                                u32 v3_10 = in_CraftSupportPawnIDList.mLength;
                                if (in_CraftSupportPawnIDList.mBufsiz < v3_10) {
                                    b6_11 = 0;
                                } else {
                                    int t2 = ::nPacket::Write(*pPacket, v3_10);
                                    if (t2 > 0) {
                                        if (v3_10 != 0) {
                                            for (unsigned int i3_9 = 0;;) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataCraftSupportPawnID*>(in_CraftSupportPawnIDList.mpArray[i3_9])->m_unPawnID) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                }
                                                if (v3_10 != (i3_9 + 1u)) {
                                                    i3_9 = i3_9 + 1u;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if (t2 == 0) {
                                        b6_11 = 0;
                                    } else {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        b6_11 = 1;
                                    }
                                }
                            }
                        } else {
                            b6_11 = 0;
                        }
                    }
                }
            }
        }
    }
    return b6_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_ATTACH_ELEMENT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_START_ATTACH_ELEMENT_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_START_CRAFT_REQ::WritePacket(CPacket* pPacket, u32 in_RecipeID, const MtTypedArray<CDataCraftMaterial>& in_CraftMaterialList, const char* in_strToppingUID, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList, u32 in_CreateCount) {
    // Approximate from the ELF
    s32 b6_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b6_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(343)) == 0) {
            b6_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b6_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_RecipeID) == 0) {
                    b6_11 = 0;
                } else {
                    u32 v0_11 = in_CraftMaterialList.mLength;
                    if (in_CraftMaterialList.mBufsiz < v0_11) {
                        b6_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_11);
                        if (t0 > 0) {
                            if (v0_11 != 0) {
                                for (unsigned int i0_9 = 0;;) {
                                    MtObject* t1 = in_CraftMaterialList.mpArray[i0_9];
                                    if (::nPacket::Write(*pPacket, static_cast<CDataCraftMaterial*>(t1)->m_wstrItemUID) != 0) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCraftMaterial*>(t1)->m_unItemNum) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        }
                                    }
                                    if (v0_11 != (i0_9 + 1u)) {
                                        i0_9 = i0_9 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 != 0) {
                            if (::nPacket::Write(*pPacket, in_strToppingUID) == 0) {
                                b6_11 = 0;
                            } else {
                                if (::nPacket::Write(*pPacket, in_CraftMainPawnID) == 0) {
                                    b6_11 = 0;
                                } else {
                                    u32 v3_10 = in_CraftSupportPawnIDList.mLength;
                                    if (in_CraftSupportPawnIDList.mBufsiz < v3_10) {
                                        b6_11 = 0;
                                    } else {
                                        int t2 = ::nPacket::Write(*pPacket, v3_10);
                                        if (t2 > 0) {
                                            if (v3_10 != 0) {
                                                for (unsigned int i3_9 = 0;;) {
                                                    if (::nPacket::Write(*pPacket, static_cast<CDataCraftSupportPawnID*>(in_CraftSupportPawnIDList.mpArray[i3_9])->m_unPawnID) != 0) {
                                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                    }
                                                    if (v3_10 != (i3_9 + 1u)) {
                                                        i3_9 = i3_9 + 1u;
                                                    } else {
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                        if (t2 == 0) {
                                            b6_11 = 0;
                                        } else {
                                            if (::nPacket::Write(*pPacket, in_CreateCount) == 0) {
                                                b6_11 = 0;
                                            } else {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                b6_11 = 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            b6_11 = 0;
                        }
                    }
                }
            }
        }
    }
    return b6_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_CRAFT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_START_CRAFT_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_START_DETACH_ELEMENT_REQ::WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, const MtTypedArray<CDataCraftElement>& in_CraftElementList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    // Approximate from the ELF
    s32 b6_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b6_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(349)) == 0) {
            b6_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b6_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_strEquipItemUID) == 0) {
                    b6_11 = 0;
                } else {
                    u32 v0_11 = in_CraftElementList.mLength;
                    if (in_CraftElementList.mBufsiz < v0_11) {
                        b6_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_11);
                        if (t0 > 0) {
                            if (v0_11 != 0) {
                                for (unsigned int i0_9 = 0;;) {
                                    MtObject* t1 = in_CraftElementList.mpArray[i0_9];
                                    if (::nPacket::Write(*pPacket, static_cast<CDataCraftElement*>(t1)->m_wstrItemUID) != 0) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCraftElement*>(t1)->m_ucSlotNo) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        }
                                    }
                                    if (v0_11 != (i0_9 + 1u)) {
                                        i0_9 = i0_9 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 != 0) {
                            if (::nPacket::Write(*pPacket, in_CraftMainPawnID) == 0) {
                                b6_11 = 0;
                            } else {
                                u32 v3_10 = in_CraftSupportPawnIDList.mLength;
                                if (in_CraftSupportPawnIDList.mBufsiz < v3_10) {
                                    b6_11 = 0;
                                } else {
                                    int t2 = ::nPacket::Write(*pPacket, v3_10);
                                    if (t2 > 0) {
                                        if (v3_10 != 0) {
                                            for (unsigned int i3_9 = 0;;) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataCraftSupportPawnID*>(in_CraftSupportPawnIDList.mpArray[i3_9])->m_unPawnID) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                }
                                                if (v3_10 != (i3_9 + 1u)) {
                                                    i3_9 = i3_9 + 1u;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if (t2 == 0) {
                                        b6_11 = 0;
                                    } else {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        b6_11 = 1;
                                    }
                                }
                            }
                        } else {
                            b6_11 = 0;
                        }
                    }
                }
            }
        }
    }
    return b6_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_DETACH_ELEMENT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_START_DETACH_ELEMENT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_EQUIP_COLOR_CHANGE_REQ::WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, u8 in_Color, const MtTypedArray<CDataCraftColorant>& in_CraftColorantList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(350)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_strEquipItemUID) != 0) {
                    if (::nPacket::Write(*pPacket, in_Color) != 0) {
                        u32 t0 = in_CraftColorantList.mLength;
                        if (t0 <= in_CraftColorantList.mBufsiz) {
                            s32 t1 = ::nPacket::Write(*pPacket, t0);
                            if (t1 > 0 && t0 != 0) {
                                for (u32 t2 = 0; t2 < t0; ++t2) {
                                    CDataCraftColorant* t3 = static_cast<CDataCraftColorant*>(in_CraftColorantList.mpArray[t2]);
                                    if (::nPacket::Write(*pPacket, t3->m_wstrItemUID) != 0) {
                                        if (::nPacket::Write(*pPacket, t3->m_ucItemNum) != 0) {
                                            *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                        }
                                    }
                                }
                            }
                            if (t1 == 0) {
                                return 0;
                            }
                            if (::nPacket::Write(*pPacket, in_CraftMainPawnID) != 0) {
                                u32 t4 = in_CraftSupportPawnIDList.mLength;
                                if (t4 <= in_CraftSupportPawnIDList.mBufsiz) {
                                    s32 t5 = ::nPacket::Write(*pPacket, t4);
                                    if (t5 > 0 && t4 != 0) {
                                        for (u32 t6 = 0; t6 < t4; ++t6) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataCraftSupportPawnID*>(in_CraftSupportPawnIDList.mpArray[t6])->m_unPawnID) != 0) {
                                                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                                            }
                                        }
                                    }
                                    if (t5 != 0) {
                                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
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
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_EQUIP_COLOR_CHANGE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_START_EQUIP_COLOR_CHANGE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_START_EQUIP_GRADE_UP_REQ::WritePacket(CPacket* pPacket, const char* in_strEquipItemUID, const MtTypedArray<CDataCraftMaterial>& in_CraftMaterialList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    // Approximate from the ELF
    s32 b6_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b6_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(347)) == 0) {
            b6_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b6_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_strEquipItemUID) == 0) {
                    b6_11 = 0;
                } else {
                    u32 v0_11 = in_CraftMaterialList.mLength;
                    if (in_CraftMaterialList.mBufsiz < v0_11) {
                        b6_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_11);
                        if (t0 > 0) {
                            if (v0_11 != 0) {
                                for (unsigned int i0_9 = 0;;) {
                                    MtObject* t1 = in_CraftMaterialList.mpArray[i0_9];
                                    if (::nPacket::Write(*pPacket, static_cast<CDataCraftMaterial*>(t1)->m_wstrItemUID) != 0) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataCraftMaterial*>(t1)->m_unItemNum) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        }
                                    }
                                    if (v0_11 != (i0_9 + 1u)) {
                                        i0_9 = i0_9 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 != 0) {
                            if (::nPacket::Write(*pPacket, in_CraftMainPawnID) == 0) {
                                b6_11 = 0;
                            } else {
                                u32 v3_10 = in_CraftSupportPawnIDList.mLength;
                                if (in_CraftSupportPawnIDList.mBufsiz < v3_10) {
                                    b6_11 = 0;
                                } else {
                                    int t2 = ::nPacket::Write(*pPacket, v3_10);
                                    if (t2 > 0) {
                                        if (v3_10 != 0) {
                                            for (unsigned int i3_9 = 0;;) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataCraftSupportPawnID*>(in_CraftSupportPawnIDList.mpArray[i3_9])->m_unPawnID) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                }
                                                if (v3_10 != (i3_9 + 1u)) {
                                                    i3_9 = i3_9 + 1u;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    if (t2 == 0) {
                                        b6_11 = 0;
                                    } else {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        b6_11 = 1;
                                    }
                                }
                            }
                        } else {
                            b6_11 = 0;
                        }
                    }
                }
            }
        }
    }
    return b6_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_START_EQUIP_GRADE_UP_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_START_EQUIP_GRADE_UP_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_STAY_INN_REQ::WritePacket(CPacket* pPacket, u32 in_InnID, u32 in_Price, u32 in_HpMax, const MtTypedArray<CDataPawnHp>& in_PawnHpMaxList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(231)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_InnID) == 0) {
                    b3_11 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, in_Price) == 0) {
                        b3_11 = 0;
                    } else {
                        if (::nPacket::Write(*pPacket, in_HpMax) == 0) {
                            b3_11 = 0;
                        } else {
                            u32 v0_11 = in_PawnHpMaxList.mLength;
                            if (in_PawnHpMaxList.mBufsiz < v0_11) {
                                b3_11 = 0;
                            } else {
                                int t0 = ::nPacket::Write(*pPacket, v0_11);
                                if (t0 > 0) {
                                    if (v0_11 != 0) {
                                        for (unsigned int i0_3 = 0;;) {
                                            MtObject* t1 = in_PawnHpMaxList.mpArray[i0_3];
                                            if (::nPacket::Write(*pPacket, static_cast<CDataPawnHp*>(t1)->m_unPawnId) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataPawnHp*>(t1)->m_unHp) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                }
                                            }
                                            if (v0_11 != (i0_3 + 1u)) {
                                                i0_3 = i0_3 + 1u;
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                }
                                if (t0 == 0) {
                                    b3_11 = 0;
                                } else {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                    b3_11 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_STAY_INN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_STAY_INN_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_STAY_PENALTY_HEAL_INN_REQ::WritePacket(CPacket* pPacket, u32 in_Price, u32 in_HpMax, const MtTypedArray<CDataPawnHp>& in_PawnHpMaxList) {
    // Approximate from the ELF
    s32 b3_12;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_12 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(236)) == 0) {
            b3_12 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_12 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_Price) == 0) {
                    b3_12 = 0;
                } else {
                    if (::nPacket::Write(*pPacket, in_HpMax) == 0) {
                        b3_12 = 0;
                    } else {
                        u32 v0_3 = in_PawnHpMaxList.mLength;
                        if (in_PawnHpMaxList.mBufsiz < v0_3) {
                            b3_12 = 0;
                        } else {
                            int t0 = ::nPacket::Write(*pPacket, v0_3);
                            if (t0 > 0) {
                                if (v0_3 != 0) {
                                    for (unsigned int i0_11 = 0;;) {
                                        MtObject* t1 = in_PawnHpMaxList.mpArray[i0_11];
                                        if (::nPacket::Write(*pPacket, static_cast<CDataPawnHp*>(t1)->m_unPawnId) != 0) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataPawnHp*>(t1)->m_unHp) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                            }
                                        }
                                        if (v0_3 != (i0_11 + 1u)) {
                                            i0_11 = i0_11 + 1u;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                            if (t0 == 0) {
                                b3_12 = 0;
                            } else {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                b3_12 = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return b3_12;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_STAY_PENALTY_HEAL_INN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_STAY_PENALTY_HEAL_INN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SUPPORT_POINT_GET_RATE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SUPPORT_POINT_GET_RATE_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_SUPPORT_POINT_USE_REQ::WritePacket(CPacket* pPacket, const MtTypedArray<CDataUseSupportPoint>& in_UsePointList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(505)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                u32 v0_9 = in_UsePointList.mLength;
                if (in_UsePointList.mBufsiz < v0_9) {
                    b3_11 = 0;
                } else {
                    int t0 = ::nPacket::Write(*pPacket, v0_9);
                    if (t0 > 0) {
                        if (v0_9 != 0) {
                            for (unsigned int i0_10 = 0;;) {
                                MtObject* t1 = in_UsePointList.mpArray[i0_10];
                                if (::nPacket::Write(*pPacket, static_cast<CDataUseSupportPoint*>(t1)->m_ucStatusType) != 0) {
                                    if (::nPacket::Write(*pPacket, static_cast<CDataUseSupportPoint*>(t1)->m_ucCharType) != 0) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataUseSupportPoint*>(t1)->m_ucJobType) != 0) {
                                            if (::nPacket::Write(*pPacket, static_cast<CDataUseSupportPoint*>(t1)->m_unUsePoint) != 0) {
                                                if (::nPacket::Write(*pPacket, static_cast<CDataUseSupportPoint*>(t1)->m_unCharID) != 0) {
                                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                                }
                                            }
                                        }
                                    }
                                }
                                if (v0_9 != (i0_10 + 1u)) {
                                    i0_10 = i0_10 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    if (t0 == 0) {
                        b3_11 = 0;
                    } else {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                        b3_11 = 1;
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SUPPORT_POINT_USE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SUPPORT_POINT_USE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_DELETE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SYSTEM_MAIL_DELETE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_TEXT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_SYSTEM_MAIL_GET_TEXT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_TRANING_ROOM_GET_ENEMY_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_TRANING_ROOM_GET_ENEMY_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_TRANING_ROOM_SET_ENEMY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_TRANING_ROOM_SET_ENEMY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_CHARACTER_EDIT_PARAM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_CHARACTER_EDIT_PARAM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_EQUIP_PRESET_NAME_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_EQUIP_PRESET_NAME_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_UPDATE_EQUIP_PRESET_REQ::WritePacket(CPacket* pPacket, u32 in_PresetNo, u32 in_PawnID, u32 in_Type, const char* in_strPresetName) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(320)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_PresetNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_PawnID) != 0) {
                        if (::nPacket::Write(*pPacket, in_Type) != 0) {
                            if (::nPacket::Write(*pPacket, in_strPresetName) != 0) {
                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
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

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_EQUIP_PRESET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_EQUIP_PRESET_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_EXP_MODE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_EXP_MODE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_HIDE_CHARACTER_LANTERN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_HIDE_CHARACTER_LANTERN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_HIDE_PAWN_HEAD_ARMOR_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_HIDE_PAWN_HEAD_ARMOR_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_HIDE_PAWN_LANTERN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_HIDE_PAWN_LANTERN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_LAST_BASE_NTC::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_LAST_BASE_NTC::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_UPDATE_PAWN_EDIT_PARAM_REQ::WritePacket(CPacket* pPacket, u8 in_SlotNo, u8 in_UpdateType, const CEditInfo& in_EditInfo) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(481)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_SlotNo) != 0) {
                    if (::nPacket::Write(*pPacket, in_UpdateType) != 0) {
                        if (::nPacket::Write(*pPacket, in_EditInfo) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_PAWN_EDIT_PARAM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_PAWN_EDIT_PARAM_REQ::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_UPDATE_PAWN_REACTION_LIST_REQ::WritePacket(CPacket* pPacket, u32 in_PawnID, const MtTypedArray<CDataPawnReaction>& in_PawnReactionList) {
    // Approximate from the ELF
    s32 b3_11;
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
        b3_11 = 0;
    } else {
        if (::nPacket::Write(*pPacket, static_cast<u16>(68)) == 0) {
            b3_11 = 0;
        } else {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) == 0) {
                b3_11 = 0;
            } else {
                if (::nPacket::Write(*pPacket, in_PawnID) == 0) {
                    b3_11 = 0;
                } else {
                    u32 v0_9 = in_PawnReactionList.mLength;
                    if (in_PawnReactionList.mBufsiz < v0_9) {
                        b3_11 = 0;
                    } else {
                        int t0 = ::nPacket::Write(*pPacket, v0_9);
                        if (t0 > 0) {
                            if (v0_9 != 0) {
                                for (unsigned int i0_10 = 0;;) {
                                    MtObject* t1 = in_PawnReactionList.mpArray[i0_10];
                                    if (::nPacket::Write(*pPacket, static_cast<CDataPawnReaction*>(t1)->m_ucReactionType) != 0) {
                                        if (::nPacket::Write(*pPacket, static_cast<CDataPawnReaction*>(t1)->m_unMotionNo) != 0) {
                                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                                        }
                                    }
                                    if (v0_9 != (i0_10 + 1u)) {
                                        i0_10 = i0_10 + 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                        if (t0 == 0) {
                            b3_11 = 0;
                        } else {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            b3_11 = 1;
                        }
                    }
                }
            }
        }
    }
    return b3_11;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_PAWN_REACTION_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_PAWN_REACTION_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_UPDATE_PAWN_SHARE_RANGE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_UPDATE_PAWN_SHARE_RANGE_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_URL_GET_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_URL_GET_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_USER_LIST_MAX_NUM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_USER_LIST_MAX_NUM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_USE_BAG_ITEM_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_USE_BAG_ITEM_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_USE_JOB_ITEMS_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_USE_JOB_ITEMS_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_WARP_END_NTC::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_WARP_END_NTC::ReadPacket")
    return {};
}

s32 nUserSession::CPacket_C2S_WARP_REQ::WritePacket(CPacket* pPacket, u32 in_CurrentPointID, u32 in_DestPointID, u32 in_Price) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(162)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CurrentPointID) != 0) {
                    if (::nPacket::Write(*pPacket, in_DestPointID) != 0) {
                        if (::nPacket::Write(*pPacket, in_Price) != 0) {
                            [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->m_pWriter - pPacket->m_pReader)), &(*pPacket->m_pReader));
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 nUserSession::CPacket_C2S_WEATHER_FORECAST_GET_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nUserSession::CPacket_C2S_WEATHER_FORECAST_GET_REQ::ReadPacket")
    return {};
}

