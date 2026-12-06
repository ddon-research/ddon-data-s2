// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "S2C.h"
#include "../PacketData/Achievement.h"
#include "../PacketData/AreaMaster.h"
#include "../PacketData/Bazaar.h"
#include "../PacketData/BoxGacha.h"
#include "../PacketData/Character.h"
#include "../PacketData/CharacterCommon.h"
#include "../PacketData/CharacterEdit.h"
#include "../PacketData/CharacterItem.h"
#include "../PacketData/CharacterParam.h"
#include "../PacketData/Clan.h"
#include "../PacketData/Common.h"
#include "../PacketData/Community.h"
#include "../PacketData/Context.h"
#include "../PacketData/Craft.h"
#include "../PacketData/DLCLineup.h"
#include "../PacketData/DispelItem.h"
#include "../PacketData/Enemy.h"
#include "../PacketData/EntryBoard.h"
#include "../PacketData/GP.h"
#include "../PacketData/Gacha.h"
#include "../PacketData/Item.h"
#include "../PacketData/ItemSort.h"
#include "../PacketData/JobMaster.h"
#include "../PacketData/JobOrbTree.h"
#include "../PacketData/Loading.h"
#include "../PacketData/Lobby.h"
#include "../PacketData/Mail.h"
#include "../PacketData/Message.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtMemoryAllocator.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtStream.h"
#include "../../../../MT/MtString.h"
#include "../PacketData/Party.h"
#include "../PacketData/Pawn.h"
#include "../PacketData/Quest.h"
#include "../PacketData/RaidBoss.h"
#include "../PacketData/Ranking.h"
#include "../PacketData/ScreenShot.h"
#include "../PacketData/Server.h"
#include "../PacketData/ServerSetting.h"
#include "../PacketData/ServerUI.h"
#include "../PacketData/Shop.h"
#include "../PacketData/Skill.h"
#include "../PacketData/Stage.h"
#include "../PacketData/StampBonus.h"
#include "../PacketData/SupportPoint.h"
#include "../PacketData/Warp.h"
#include "../PacketData/Weather.h"
#include "../../cPacket.h"

s32 nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u8 arg3, u32 arg4, u8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataCommonU32
#define DDON_MIRROR_ELEMENT_WRITE_CDataCommonU32
template <>
inline int nPacket::Write<CDataCommonU32>(CPacket& packet, const CDataCommonU32& d) {
    if (::nPacket::Write(packet, d.m_unvalue) != 0) {
        return 1;
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataCommonU32>(CPacket& packet, const MtTypedArray<CDataCommonU32>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_AREA_CHANGE_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, b8 arg3, const MtTypedArray<CDataCommonU32>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_AREA_POINT_UP_NTC::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, b8 arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_AREA_RANK_UP_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, const MtTypedArray<CDataCommonU32>& arg6, const MtTypedArray<CDataCommonU32>& arg7) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
                                if (::nPacket::Write(*pPacket, arg7) != 0) {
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

s32 nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u16 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE::WritePacket(CPacket* pPacket, u8 arg1, u32 arg2, u32 arg3, u32 arg4, u8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataCharacterLevelParam
#define DDON_MIRROR_ELEMENT_WRITE_CDataCharacterLevelParam
template <>
inline int nPacket::Write<CDataCharacterLevelParam>(CPacket& packet, const CDataCharacterLevelParam& d) {
    if (::nPacket::Write(packet, d.m_usAttack) != 0) {
        if (::nPacket::Write(packet, d.m_usMagAttack) != 0) {
            if (::nPacket::Write(packet, d.m_usDefence) != 0) {
                if (::nPacket::Write(packet, d.m_usMagDefence) != 0) {
                    if (::nPacket::Write(packet, d.m_usStrength) != 0) {
                        if (::nPacket::Write(packet, d.m_usDownPower) != 0) {
                            if (::nPacket::Write(packet, d.m_usShakePower) != 0) {
                                if (::nPacket::Write(packet, d.m_usStunPower) != 0) {
                                    if (::nPacket::Write(packet, d.m_usConstitution) != 0) {
                                        if (::nPacket::Write(packet, d.m_usGuts) != 0) {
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
template <>
inline int nPacket::Write<CDataCharacterLevelParam>(CPacket& packet, const MtTypedArray<CDataCharacterLevelParam>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u8 arg2, u32 arg3, const CCharacterLevelParam& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::WritePacket(CPacket* pPacket, u8 arg1, u32 arg2, u32 arg3, u32 arg4, const CCharacterLevelParam& arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataClanConciergeNpc
#define DDON_MIRROR_ELEMENT_WRITE_CDataClanConciergeNpc
template <>
inline int nPacket::Write<CDataClanConciergeNpc>(CPacket& packet, const CDataClanConciergeNpc& d) {
    if (::nPacket::Write(packet, d.m_unNpcId) != 0) {
        if (::nPacket::Write(packet, d.m_unPrice) != 0) {
            if (::nPacket::Write(packet, d.m_bIsInit) != 0) {
                if (::nPacket::Write(packet, d.m_unSortId) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataClanConciergeNpc>(CPacket& packet, const MtTypedArray<CDataClanConciergeNpc>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataClanShopLineupName
#define DDON_MIRROR_ELEMENT_WRITE_CDataClanShopLineupName
template <>
inline int nPacket::Write<CDataClanShopLineupName>(CPacket& packet, const CDataClanShopLineupName& d) {
    if (::nPacket::Write(packet, d.m_unLineupID) != 0) {
        if (::nPacket::Write(packet, d.m_wstrName) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataClanShopLineupName>(CPacket& packet, const MtTypedArray<CDataClanShopLineupName>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataClanValueInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataClanValueInfo
template <>
inline int nPacket::Write<CDataClanValueInfo>(CPacket& packet, const CDataClanValueInfo& d) {
    if (::nPacket::Write(packet, d.m_ucType) != 0) {
        if (::nPacket::Write(packet, d.m_unValue) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataClanValueInfo>(CPacket& packet, const MtTypedArray<CDataClanValueInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::WritePacket(CPacket* pPacket, s32 arg1, const CClanFunctionInfo& arg2, const CClanDungeonInfo& arg3, const CPawnExpeditionInformation& arg4, const CClanPartnerPawnInfo& arg5, const CClanConciergeInfo& arg6, const MtTypedArray<CDataClanShopLineupName>& arg7, const MtTypedArray<CDataClanValueInfo>& arg8) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2.m_ReleaseIdList) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_ReleaseIdList) != 0) {
                    if (::nPacket::Write(*pPacket, arg4.m_ucSallyStatus) != 0) {
                        if (::nPacket::Write(*pPacket, arg4.m_ucGoldenSallyPrice) != 0) {
                            if (::nPacket::Write(*pPacket, arg4.m_ucChargeSallyPrice) != 0) {
                                if (::nPacket::Write(*pPacket, arg5.m_MyPartnerPawnList) != 0) {
                                    if (::nPacket::Write(*pPacket, arg5.m_MemberPartnerPawnList) != 0) {
                                        if (::nPacket::Write(*pPacket, arg6.m_unNpcId) != 0) {
                                            if (::nPacket::Write(*pPacket, arg6.m_ClanConciergeNpcList) != 0) {
                                                if (::nPacket::Write(*pPacket, arg7) != 0) {
                                                    if (::nPacket::Write(*pPacket, arg8) != 0) {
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

s32 nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataClanShopFunctionInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataClanShopFunctionInfo
template <>
inline int nPacket::Write<CDataClanShopFunctionInfo>(CPacket& packet, const CDataClanShopFunctionInfo& d) {
    if (::nPacket::Write(packet, d.m_unFunctionID) != 0) {
        if (::nPacket::Write(packet, d.m_ucFunctionType) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataClanShopFunctionInfo>(CPacket& packet, const MtTypedArray<CDataClanShopFunctionInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataClanShopFunctionItem
#define DDON_MIRROR_ELEMENT_WRITE_CDataClanShopFunctionItem
template <>
inline int nPacket::Write<CDataClanShopFunctionItem>(CPacket& packet, const CDataClanShopFunctionItem& d) {
    if (::nPacket::Write(packet, d.m_unLineupId) != 0) {
        if (::nPacket::Write(packet, d.m_unRequireClanPoint) != 0) {
            if (::nPacket::Write(packet, d.m_ucRequiredLevel) != 0) {
                if (::nPacket::Write(packet, d.m_unIconID) != 0) {
                    if (::nPacket::Write(packet, d.m_wstrName) != 0) {
                        if (::nPacket::Write(packet, d.m_FunctionInfo) != 0) {
                            if (::nPacket::Write(packet, d.m_RequireLineupId) != 0) {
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
template <>
inline int nPacket::Write<CDataClanShopFunctionItem>(CPacket& packet, const MtTypedArray<CDataClanShopFunctionItem>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataClanShopBuffInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataClanShopBuffInfo
template <>
inline int nPacket::Write<CDataClanShopBuffInfo>(CPacket& packet, const CDataClanShopBuffInfo& d) {
    if (::nPacket::Write(packet, d.m_unBuffID) != 0) {
        if (::nPacket::Write(packet, d.m_ucBuffType) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataClanShopBuffInfo>(CPacket& packet, const MtTypedArray<CDataClanShopBuffInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataClanShopBuffItem
#define DDON_MIRROR_ELEMENT_WRITE_CDataClanShopBuffItem
template <>
inline int nPacket::Write<CDataClanShopBuffItem>(CPacket& packet, const CDataClanShopBuffItem& d) {
    if (::nPacket::Write(packet, d.m_unLineupId) != 0) {
        if (::nPacket::Write(packet, d.m_unRequireClanPoint) != 0) {
            if (::nPacket::Write(packet, d.m_ucRequiredLevel) != 0) {
                if (::nPacket::Write(packet, d.m_unIconID) != 0) {
                    if (::nPacket::Write(packet, d.m_wstrName) != 0) {
                        if (::nPacket::Write(packet, d.m_BuffInfo) != 0) {
                            if (::nPacket::Write(packet, d.m_RequireLineupId) != 0) {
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
template <>
inline int nPacket::Write<CDataClanShopBuffItem>(CPacket& packet, const MtTypedArray<CDataClanShopBuffItem>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataClanShopConciergeItem
#define DDON_MIRROR_ELEMENT_WRITE_CDataClanShopConciergeItem
template <>
inline int nPacket::Write<CDataClanShopConciergeItem>(CPacket& packet, const CDataClanShopConciergeItem& d) {
    if (::nPacket::Write(packet, d.m_unNpcId) != 0) {
        if (::nPacket::Write(packet, d.m_unRequireClanPoint) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataClanShopConciergeItem>(CPacket& packet, const MtTypedArray<CDataClanShopConciergeItem>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC::WritePacket(CPacket* pPacket, const MtTypedArray<CDataClanShopFunctionItem>& arg1, const MtTypedArray<CDataClanShopBuffItem>& arg2, const MtTypedArray<CDataClanShopConciergeItem>& arg3, const CCharacterName& arg4, u32 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4.m_wstrFirstName) != 0) {
                        if (::nPacket::Write(*pPacket, arg4.m_wstrLastName) != 0) {
                            if (::nPacket::Write(*pPacket, arg5) != 0) {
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

s32 nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, const MtTypedArray<CDataClanShopBuffItem>& arg2, u32 arg3, const CClanShopInfo& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4.m_unClanPoint) != 0) {
                        if (::nPacket::Write(*pPacket, arg4.m_CurrentFunctionList) != 0) {
                            if (::nPacket::Write(*pPacket, arg4.m_CurrentBuffList) != 0) {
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

s32 nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, const MtTypedArray<CDataClanShopFunctionItem>& arg2, u32 arg3, const CClanShopInfo& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4.m_unClanPoint) != 0) {
                        if (::nPacket::Write(*pPacket, arg4.m_CurrentFunctionList) != 0) {
                            if (::nPacket::Write(*pPacket, arg4.m_CurrentBuffList) != 0) {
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

s32 nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u8 arg3, const u8(&arg4)[62]) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    for (u32 i = 0; i < 62u; ++i) {
                        if (::nPacket::Write(*pPacket, arg4[i]) == 0) {
                            return 0;
                        }
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE::WritePacket(CPacket* pPacket, const CStageLayoutID& arg1, const CEncounterPawnInfo& arg2) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1.m_unStageID) != 0) {
            if (::nPacket::Write(*pPacket, arg1.m_ucLayerNo) != 0) {
                if (::nPacket::Write(*pPacket, arg1.m_unGroupID) != 0) {
                    if (::nPacket::Write(*pPacket, arg2.m_ulLv) != 0) {
                        if (::nPacket::Write(*pPacket, arg2.m_ulLvBand) != 0) {
                            if (::nPacket::Write(*pPacket, arg2.m_ulThinkID) != 0) {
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

s32 nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC::WritePacket(CPacket* pPacket, const CStageLayoutID& arg1, u32 arg2, u32 arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1.m_unStageID) != 0) {
            if (::nPacket::Write(*pPacket, arg1.m_ucLayerNo) != 0) {
                if (::nPacket::Write(*pPacket, arg1.m_unGroupID) != 0) {
                    if (::nPacket::Write(*pPacket, arg2) != 0) {
                        if (::nPacket::Write(*pPacket, arg3) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const COmData& arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_ulKey) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_ulValue) != 0) {
                        if (::nPacket::Write(*pPacket, arg4) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataFurnitureLayout
#define DDON_MIRROR_ELEMENT_WRITE_CDataFurnitureLayout
template <>
inline int nPacket::Write<CDataFurnitureLayout>(CPacket& packet, const CDataFurnitureLayout& d) {
    if (::nPacket::Write(packet, d.m_unItemID) != 0) {
        if (::nPacket::Write(packet, d.m_unOmID) != 0) {
            if (::nPacket::Write(packet, d.m_ucLayoutID) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataFurnitureLayout>(CPacket& packet, const MtTypedArray<CDataFurnitureLayout>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES::WritePacket(CPacket* pPacket, s32 arg1, const MtTypedArray<CDataFurnitureLayout>& arg2, const CMyRoomOption& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_BgmAcquirementNoList) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_unBgmAcquirementNo) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
                                if (::nPacket::Write(*pPacket, arg7) != 0) {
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

s32 nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
                                if (::nPacket::Write(*pPacket, arg7) != 0) {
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

s32 nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::WritePacket(CPacket* pPacket, const u8(&arg1)[256], const u8(&arg2)[16], const u32(&arg3)[5]) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        for (u32 i = 0; i < 256u; ++i) {
            if (::nPacket::Write(*pPacket, arg1[i]) == 0) {
                return 0;
            }
        }
        for (u32 i = 0; i < 16u; ++i) {
            if (::nPacket::Write(*pPacket, arg2[i]) == 0) {
                return 0;
            }
        }
        for (u32 i = 0; i < 5u; ++i) {
            if (::nPacket::Write(*pPacket, arg3[i]) == 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataGameTimeBaseInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataGameTimeBaseInfo
template <>
inline int nPacket::Write<CDataGameTimeBaseInfo>(CPacket& packet, const CDataGameTimeBaseInfo& d) {
    if (::nPacket::Write(packet, d.m_unGameTimeOneDayMin) != 0) {
        if (::nPacket::Write(packet, d.m_unGameTimeYearMonth) != 0) {
            if (::nPacket::Write(packet, d.m_unGameTimeMonthDay) != 0) {
                if (::nPacket::Write(packet, d.m_unGameTimeDayHour) != 0) {
                    if (::nPacket::Write(packet, d.m_unGameTimeWeekDay) != 0) {
                        if (::nPacket::Write(packet, d.m_unGameTimeMoonAge) != 0) {
                            if (::nPacket::Write(packet, d.m_llOriginalRealTimeSec) != 0) {
                                if (::nPacket::Write(packet, d.m_llOriginalGameTimeSec) != 0) {
                                    if (::nPacket::Write(packet, d.m_unOriginalWeek) != 0) {
                                        if (::nPacket::Write(packet, d.m_unOriginalMoonAge) != 0) {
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
template <>
inline int nPacket::Write<CDataGameTimeBaseInfo>(CPacket& packet, const MtTypedArray<CDataGameTimeBaseInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataWeatherLoop
#define DDON_MIRROR_ELEMENT_WRITE_CDataWeatherLoop
template <>
inline int nPacket::Write<CDataWeatherLoop>(CPacket& packet, const CDataWeatherLoop& d) {
    if (::nPacket::Write(packet, d.m_ucWeatherId) != 0) {
        if (::nPacket::Write(packet, d.m_unTimeSec) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataWeatherLoop>(CPacket& packet, const MtTypedArray<CDataWeatherLoop>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataWeatherSchedule
#define DDON_MIRROR_ELEMENT_WRITE_CDataWeatherSchedule
template <>
inline int nPacket::Write<CDataWeatherSchedule>(CPacket& packet, const CDataWeatherSchedule& d) {
    if (::nPacket::Write(packet, d.m_ucWeatherId) != 0) {
        if (::nPacket::Write(packet, d.m_llBeginTimeSec) != 0) {
            if (::nPacket::Write(packet, d.m_llEndTimeSec) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataWeatherSchedule>(CPacket& packet, const MtTypedArray<CDataWeatherSchedule>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataMoonSchedule
#define DDON_MIRROR_ELEMENT_WRITE_CDataMoonSchedule
template <>
inline int nPacket::Write<CDataMoonSchedule>(CPacket& packet, const CDataMoonSchedule& d) {
    if (::nPacket::Write(packet, d.m_ucMoonAge) != 0) {
        if (::nPacket::Write(packet, d.m_llBeginTimeSec) != 0) {
            if (::nPacket::Write(packet, d.m_llEndTimeSec) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataMoonSchedule>(CPacket& packet, const MtTypedArray<CDataMoonSchedule>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::WritePacket(CPacket* pPacket, s32 arg1, const CGameTimeBaseInfo& arg2, const MtTypedArray<CDataWeatherLoop>& arg3, const MtTypedArray<CDataWeatherSchedule>& arg4, u32 arg5, const MtTypedArray<CDataMoonSchedule>& arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE::WritePacket(CPacket* pPacket, const CStageLayoutID& arg1, u32 arg2, const CStageLayoutID& arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1.m_unStageID) != 0) {
            if (::nPacket::Write(*pPacket, arg1.m_ucLayerNo) != 0) {
                if (::nPacket::Write(*pPacket, arg1.m_unGroupID) != 0) {
                    if (::nPacket::Write(*pPacket, arg2) != 0) {
                        if (::nPacket::Write(*pPacket, arg3.m_unStageID) != 0) {
                            if (::nPacket::Write(*pPacket, arg3.m_ucLayerNo) != 0) {
                                if (::nPacket::Write(*pPacket, arg3.m_unGroupID) != 0) {
                                    if (::nPacket::Write(*pPacket, arg4) != 0) {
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

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataNormalSkillParam
#define DDON_MIRROR_ELEMENT_WRITE_CDataNormalSkillParam
template <>
inline int nPacket::Write<CDataNormalSkillParam>(CPacket& packet, const CDataNormalSkillParam& d) {
    if (::nPacket::Write(packet, d.m_ucJob) != 0) {
        if (::nPacket::Write(packet, d.m_unSkillNo) != 0) {
            if (::nPacket::Write(packet, d.m_unIndex) != 0) {
                if (::nPacket::Write(packet, d.m_unPreSkillNo) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataNormalSkillParam>(CPacket& packet, const MtTypedArray<CDataNormalSkillParam>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataSetAcquirementParam
#define DDON_MIRROR_ELEMENT_WRITE_CDataSetAcquirementParam
template <>
inline int nPacket::Write<CDataSetAcquirementParam>(CPacket& packet, const CDataSetAcquirementParam& d) {
    if (::nPacket::Write(packet, d.m_ucJob) != 0) {
        if (::nPacket::Write(packet, d.m_ucType) != 0) {
            if (::nPacket::Write(packet, d.m_ucSlotNo) != 0) {
                if (::nPacket::Write(packet, d.m_unAcquirementNo) != 0) {
                    if (::nPacket::Write(packet, d.m_ucAcquirementLv) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataSetAcquirementParam>(CPacket& packet, const MtTypedArray<CDataSetAcquirementParam>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC::WritePacket(CPacket* pPacket, u32 arg1, u8 arg2, const MtTypedArray<CDataNormalSkillParam>& arg3, const MtTypedArray<CDataSetAcquirementParam>& arg4, const MtTypedArray<CDataSetAcquirementParam>& arg5, u32 arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataCraftPawnInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataCraftPawnInfo
template <>
inline int nPacket::Write<CDataCraftPawnInfo>(CPacket& packet, const CDataCraftPawnInfo& d) {
    if (::nPacket::Write(packet, d.m_unPawnID) != 0) {
        if (::nPacket::Write(packet, d.m_wstrName) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataCraftPawnInfo>(CPacket& packet, const MtTypedArray<CDataCraftPawnInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataCraftProgress
#define DDON_MIRROR_ELEMENT_WRITE_CDataCraftProgress
template <>
inline int nPacket::Write<CDataCraftProgress>(CPacket& packet, const CDataCraftProgress& d) {
    if (::nPacket::Write(packet, d.m_CraftMainPawnInfo.m_unPawnID) != 0) {
        if (::nPacket::Write(packet, d.m_CraftMainPawnInfo.m_wstrName) != 0) {
            if (::nPacket::Write(packet, d.m_CraftSupportPawnInfoList) != 0) {
                if (::nPacket::Write(packet, d.m_unRecipeID) != 0) {
                    if (::nPacket::Write(packet, d.m_unExp) != 0) {
                        if (::nPacket::Write(packet, d.m_nNpcActionID) != 0) {
                            if (::nPacket::Write(packet, d.m_unItemID) != 0) {
                                if (::nPacket::Write(packet, d.m_unToppingID) != 0) {
                                    if (::nPacket::Write(packet, d.m_unRemainTime) != 0) {
                                        if (::nPacket::Write(packet, d.m_bExpBonus) != 0) {
                                            if (::nPacket::Write(packet, d.m_unCreateCount) != 0) {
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
template <>
inline int nPacket::Write<CDataCraftProgress>(CPacket& packet, const MtTypedArray<CDataCraftProgress>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataCraftPawnList
#define DDON_MIRROR_ELEMENT_WRITE_CDataCraftPawnList
template <>
inline int nPacket::Write<CDataCraftPawnList>(CPacket& packet, const CDataCraftPawnList& d) {
    if (::nPacket::Write(packet, d.m_unPawnID) != 0) {
        if (::nPacket::Write(packet, d.m_unCraftExp) != 0) {
            if (::nPacket::Write(packet, d.m_unCraftPoint) != 0) {
                if (::nPacket::Write(packet, d.m_unCraftRankLimit) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataCraftPawnList>(CPacket& packet, const MtTypedArray<CDataCraftPawnList>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, const MtTypedArray<CDataCraftProgress>& arg2, const MtTypedArray<CDataCraftPawnList>& arg3, const MtTypedArray<CDataCommonU32>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataCraftTimeSaveCost
#define DDON_MIRROR_ELEMENT_WRITE_CDataCraftTimeSaveCost
template <>
inline int nPacket::Write<CDataCraftTimeSaveCost>(CPacket& packet, const CDataCraftTimeSaveCost& d) {
    if (::nPacket::Write(packet, d.m_ucID) != 0) {
        if (::nPacket::Write(packet, d.m_ucType) != 0) {
            if (::nPacket::Write(packet, d.m_unPrice) != 0) {
                if (::nPacket::Write(packet, d.m_unSec) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataCraftTimeSaveCost>(CPacket& packet, const MtTypedArray<CDataCraftTimeSaveCost>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::WritePacket(CPacket* pPacket, s32 arg1, const MtTypedArray<CDataCommonU32>& arg2, const MtTypedArray<CDataCraftTimeSaveCost>& arg3, u32 arg4, u32 arg5, u8 arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, const MtTypedArray<CDataNormalSkillParam>& arg2, const MtTypedArray<CDataSetAcquirementParam>& arg3, const MtTypedArray<CDataSetAcquirementParam>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataQuestPointDetailRecord
#define DDON_MIRROR_ELEMENT_WRITE_CDataQuestPointDetailRecord
template <>
inline int nPacket::Write<CDataQuestPointDetailRecord>(CPacket& packet, const CDataQuestPointDetailRecord& d) {
    if (::nPacket::Write(packet, d.m_unQuestPointRecordId) != 0) {
        if (::nPacket::Write(packet, d.m_unPoint) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataQuestPointDetailRecord>(CPacket& packet, const MtTypedArray<CDataQuestPointDetailRecord>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, const CQuestPointDetail& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_QuestPointList) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_QuestEnemyPointList) != 0) {
                        if (::nPacket::Write(*pPacket, arg3.m_QuestRegionBreakPointList) != 0) {
                            if (::nPacket::Write(*pPacket, arg3.m_QuestDeliveryPointList) != 0) {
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

s32 nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, const CQuestPointDetail& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_QuestPointList) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_QuestEnemyPointList) != 0) {
                        if (::nPacket::Write(*pPacket, arg3.m_QuestRegionBreakPointList) != 0) {
                            if (::nPacket::Write(*pPacket, arg3.m_QuestDeliveryPointList) != 0) {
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

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataGatheringItemElement
#define DDON_MIRROR_ELEMENT_WRITE_CDataGatheringItemElement
template <>
inline int nPacket::Write<CDataGatheringItemElement>(CPacket& packet, const CDataGatheringItemElement& d) {
    if (::nPacket::Write(packet, d.m_ulID) != 0) {
        if (::nPacket::Write(packet, d.m_ulItemId) != 0) {
            if (::nPacket::Write(packet, d.m_ulNum) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataGatheringItemElement>(CPacket& packet, const MtTypedArray<CDataGatheringItemElement>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, const CStageLayoutID& arg2, u32 arg3, const MtTypedArray<CDataGatheringItemElement>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2.m_unStageID) != 0) {
                if (::nPacket::Write(*pPacket, arg2.m_ucLayerNo) != 0) {
                    if (::nPacket::Write(*pPacket, arg2.m_unGroupID) != 0) {
                        if (::nPacket::Write(*pPacket, arg3) != 0) {
                            if (::nPacket::Write(*pPacket, arg4) != 0) {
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

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataGatheringItemGetRequest
#define DDON_MIRROR_ELEMENT_WRITE_CDataGatheringItemGetRequest
template <>
inline int nPacket::Write<CDataGatheringItemGetRequest>(CPacket& packet, const CDataGatheringItemGetRequest& d) {
    if (::nPacket::Write(packet, d.m_ulID) != 0) {
        if (::nPacket::Write(packet, d.m_ulNum) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataGatheringItemGetRequest>(CPacket& packet, const MtTypedArray<CDataGatheringItemGetRequest>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GET_DROP_ITEM_RES::WritePacket(CPacket* pPacket, s32 arg1, const CStageLayoutID& arg2, u32 arg3, const MtTypedArray<CDataGatheringItemGetRequest>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2.m_unStageID) != 0) {
                if (::nPacket::Write(*pPacket, arg2.m_ucLayerNo) != 0) {
                    if (::nPacket::Write(*pPacket, arg2.m_unGroupID) != 0) {
                        if (::nPacket::Write(*pPacket, arg3) != 0) {
                            if (::nPacket::Write(*pPacket, arg4) != 0) {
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

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataLayoutItemData
#define DDON_MIRROR_ELEMENT_WRITE_CDataLayoutItemData
template <>
inline int nPacket::Write<CDataLayoutItemData>(CPacket& packet, const CDataLayoutItemData& d) {
    if (::nPacket::Write(packet, d.m_ucPosID) != 0) {
        if (::nPacket::Write(packet, d.m_bIsEmpty) != 0) {
            if (::nPacket::Write(packet, d.m_bIsGathered) != 0) {
                if (::nPacket::Write(packet, d.m_bIsAppearEnemy) != 0) {
                    if (::nPacket::Write(packet, d.m_bIsTreasurePoint) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataLayoutItemData>(CPacket& packet, const MtTypedArray<CDataLayoutItemData>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, const CStageLayoutID& arg2, const MtTypedArray<CDataLayoutItemData>& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2.m_unStageID) != 0) {
                if (::nPacket::Write(*pPacket, arg2.m_ucLayerNo) != 0) {
                    if (::nPacket::Write(*pPacket, arg2.m_unGroupID) != 0) {
                        if (::nPacket::Write(*pPacket, arg3) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, const CStageLayoutID& arg2, u32 arg3, const char* arg4, b8 arg5, const MtTypedArray<CDataGatheringItemElement>& arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2.m_unStageID) != 0) {
                if (::nPacket::Write(*pPacket, arg2.m_ucLayerNo) != 0) {
                    if (::nPacket::Write(*pPacket, arg2.m_unGroupID) != 0) {
                        if (::nPacket::Write(*pPacket, arg3) != 0) {
                            if (::nPacket::Write(*pPacket, arg4) != 0) {
                                if (::nPacket::Write(*pPacket, arg5) != 0) {
                                    if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES::WritePacket(CPacket* pPacket, s32 arg1, const CStageLayoutID& arg2, u32 arg3, const MtTypedArray<CDataGatheringItemGetRequest>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2.m_unStageID) != 0) {
                if (::nPacket::Write(*pPacket, arg2.m_ucLayerNo) != 0) {
                    if (::nPacket::Write(*pPacket, arg2.m_unGroupID) != 0) {
                        if (::nPacket::Write(*pPacket, arg3) != 0) {
                            if (::nPacket::Write(*pPacket, arg4) != 0) {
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

s32 nUserSession::CPacket_S2C_GET_GP_RES::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, s64 arg3, u64 arg4, u16 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, const CStageLayoutID& arg2, const MtTypedArray<CDataLayoutItemData>& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2.m_unStageID) != 0) {
                if (::nPacket::Write(*pPacket, arg2.m_ucLayerNo) != 0) {
                    if (::nPacket::Write(*pPacket, arg2.m_unGroupID) != 0) {
                        if (::nPacket::Write(*pPacket, arg3) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataPawnCraftSkill
#define DDON_MIRROR_ELEMENT_WRITE_CDataPawnCraftSkill
template <>
inline int nPacket::Write<CDataPawnCraftSkill>(CPacket& packet, const CDataPawnCraftSkill& d) {
    if (::nPacket::Write(packet, d.m_ucType) != 0) {
        if (::nPacket::Write(packet, d.m_unLevel) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataPawnCraftSkill>(CPacket& packet, const MtTypedArray<CDataPawnCraftSkill>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataPawnList
#define DDON_MIRROR_ELEMENT_WRITE_CDataPawnList
template <>
inline int nPacket::Write<CDataPawnList>(CPacket& packet, const CDataPawnList& d) {
    if (::nPacket::Write(packet, d.m_nPawnId) != 0) {
        if (::nPacket::Write(packet, d.m_unSlotNo) != 0) {
            if (::nPacket::Write(packet, d.m_wstrName) != 0) {
                if (::nPacket::Write(packet, d.m_ucSex) != 0) {
                    if (::nPacket::Write(packet, d.m_ucPawnState) != 0) {
                        if (::nPacket::Write(packet, d.m_ucShareRange) != 0) {
                            if (::nPacket::Write(packet, d.m_PawnListData.m_ucJob) != 0) {
                                if (::nPacket::Write(packet, d.m_PawnListData.m_unLevel) != 0) {
                                    if (::nPacket::Write(packet, d.m_PawnListData.m_unCraftRank) != 0) {
                                        if (::nPacket::Write(packet, d.m_PawnListData.m_PawnCraftSkillList) != 0) {
                                            if (::nPacket::Write(packet, d.m_PawnListData.m_unCommentSize) != 0) {
                                                if (::nPacket::Write(packet, d.m_PawnListData.m_ullLatestReturnDate) != 0) {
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
    return 0;
}
template <>
inline int nPacket::Write<CDataPawnList>(CPacket& packet, const MtTypedArray<CDataPawnList>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, const MtTypedArray<CDataPawnList>& arg2, const CPartnerPawnData& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_unPawnId) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_unLikability) != 0) {
                        if (::nPacket::Write(*pPacket, arg3.m_ucPersonality) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const COmData& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_ulKey) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_ulValue) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataS2CCharacterEquipInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataS2CCharacterEquipInfo
template <>
inline int nPacket::Write<CDataS2CCharacterEquipInfo>(CPacket& packet, const CDataS2CCharacterEquipInfo& d) {
    if (::nPacket::Write(packet, d.m_wstrEquipItemUID) != 0) {
        if (::nPacket::Write(packet, d.m_ucEquipCategory) != 0) {
            if (::nPacket::Write(packet, d.m_ucEquipType) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataS2CCharacterEquipInfo>(CPacket& packet, const MtTypedArray<CDataS2CCharacterEquipInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataEquipJobItem
#define DDON_MIRROR_ELEMENT_WRITE_CDataEquipJobItem
template <>
inline int nPacket::Write<CDataEquipJobItem>(CPacket& packet, const CDataEquipJobItem& d) {
    if (::nPacket::Write(packet, d.m_unJobItemID) != 0) {
        if (::nPacket::Write(packet, d.m_ucEquipSlotNo) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataEquipJobItem>(CPacket& packet, const MtTypedArray<CDataEquipJobItem>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, const MtTypedArray<CDataS2CCharacterEquipInfo>& arg3, const MtTypedArray<CDataEquipJobItem>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataPawnFeedback
#define DDON_MIRROR_ELEMENT_WRITE_CDataPawnFeedback
template <>
inline int nPacket::Write<CDataPawnFeedback>(CPacket& packet, const CDataPawnFeedback& d) {
    if (::nPacket::Write(packet, d.m_ucType) != 0) {
        if (::nPacket::Write(packet, d.m_ucValue) != 0) {
            if (::nPacket::Write(packet, d.m_ucCommentNo) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataPawnFeedback>(CPacket& packet, const MtTypedArray<CDataPawnFeedback>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, const CPawnTotalScore& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_unRentalCount) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_unBattleCount) != 0) {
                        if (::nPacket::Write(*pPacket, arg3.m_unCraftCount) != 0) {
                            if (::nPacket::Write(*pPacket, arg3.m_AveragePawnFeedbackList) != 0) {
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

s32 nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const CPawnTotalScore& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_unRentalCount) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_unBattleCount) != 0) {
                        if (::nPacket::Write(*pPacket, arg3.m_unCraftCount) != 0) {
                            if (::nPacket::Write(*pPacket, arg3.m_AveragePawnFeedbackList) != 0) {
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

s32 nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC::WritePacket(CPacket* pPacket, u8 arg1, u32 arg2, u32 arg3, u64 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, const MtTypedArray<CDataCommonU32>& arg3, u32 arg4, const char* arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataCharacterListElement
#define DDON_MIRROR_ELEMENT_WRITE_CDataCharacterListElement
template <>
inline int nPacket::Write<CDataCharacterListElement>(CPacket& packet, const CDataCharacterListElement& d) {
    if (::nPacket::Write(packet, d.m_BaseInfo.m_unCharacterID) != 0) {
        if (::nPacket::Write(packet, d.m_BaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
            if (::nPacket::Write(packet, d.m_BaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                if (::nPacket::Write(packet, d.m_BaseInfo.m_wstrClanName) != 0) {
                    if (::nPacket::Write(packet, d.m_usServerID) != 0) {
                        if (::nPacket::Write(packet, d.m_ucOnlineStatus) != 0) {
                            if (::nPacket::Write(packet, d.m_CurrentJobInfo.m_ucJob) != 0) {
                                if (::nPacket::Write(packet, d.m_CurrentJobInfo.m_ucLv) != 0) {
                                    if (::nPacket::Write(packet, d.m_EntryJobInfo.m_ucJob) != 0) {
                                        if (::nPacket::Write(packet, d.m_EntryJobInfo.m_ucLv) != 0) {
                                            if (::nPacket::Write(packet, d.m_wstrMatchingPlofile) != 0) {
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
template <>
inline int nPacket::Write<CDataCharacterListElement>(CPacket& packet, const MtTypedArray<CDataCharacterListElement>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::WritePacket(CPacket* pPacket, u64 arg1, const CCommunityCharacterBaseInfo& arg2, const CCharacterListElement& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2.m_unCharacterID) != 0) {
                if (::nPacket::Write(*pPacket, arg2.m_CharacterName.m_wstrFirstName) != 0) {
                    if (::nPacket::Write(*pPacket, arg2.m_CharacterName.m_wstrLastName) != 0) {
                        if (::nPacket::Write(*pPacket, arg2.m_wstrClanName) != 0) {
                            if (::nPacket::Write(*pPacket, arg3) != 0) {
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

s32 nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC::WritePacket(CPacket* pPacket, u8 arg1, u8 arg2, u32 arg3, u8 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u8 arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataJobValueShopItem
#define DDON_MIRROR_ELEMENT_WRITE_CDataJobValueShopItem
template <>
inline int nPacket::Write<CDataJobValueShopItem>(CPacket& packet, const CDataJobValueShopItem& d) {
    if (::nPacket::Write(packet, d.m_unLineupId) != 0) {
        if (::nPacket::Write(packet, d.m_unItemId) != 0) {
            if (::nPacket::Write(packet, d.m_unPrice) != 0) {
                if (::nPacket::Write(packet, d.m_bIsCountLimit) != 0) {
                    if (::nPacket::Write(packet, d.m_bCanSelectStorage) != 0) {
                        if (::nPacket::Write(packet, d.m_ucUnableReason) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataJobValueShopItem>(CPacket& packet, const MtTypedArray<CDataJobValueShopItem>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u8 arg3, const MtTypedArray<CDataJobValueShopItem>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u16 arg3, u16 arg4, u16 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u32 arg3, u16 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_LEARN_ABILITY_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u32 arg3, u32 arg4, u8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u32 arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u8 arg3, u32 arg4, u32 arg5, u8 arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u8 arg3, u32 arg4, u32 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u8 arg3, u32 arg4, u32 arg5, u8 arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_LEARN_SKILL_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u32 arg3, u32 arg4, u8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE::WritePacket(CPacket* pPacket, u8 arg1, u32 arg2, const CCommunityCharacterBaseInfo& arg3, const char* arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_unCharacterID) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_CharacterName.m_wstrFirstName) != 0) {
                        if (::nPacket::Write(*pPacket, arg3.m_CharacterName.m_wstrLastName) != 0) {
                            if (::nPacket::Write(*pPacket, arg3.m_wstrClanName) != 0) {
                                if (::nPacket::Write(*pPacket, arg4) != 0) {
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

s32 nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u8 arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataNGWordInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataNGWordInfo
template <>
inline int nPacket::Write<CDataNGWordInfo>(CPacket& packet, const CDataNGWordInfo& d) {
    if (::nPacket::Write(packet, d.m_wstrText) != 0) {
        if (::nPacket::Write(packet, d.m_bIsName) != 0) {
            if (::nPacket::Write(packet, d.m_bIsChat) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataNGWordInfo>(CPacket& packet, const MtTypedArray<CDataNGWordInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataCommonString
#define DDON_MIRROR_ELEMENT_WRITE_CDataCommonString
template <>
inline int nPacket::Write<CDataCommonString>(CPacket& packet, const CDataCommonString& d) {
    if (::nPacket::Write(packet, d.m_wstrValue) != 0) {
        return 1;
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataCommonString>(CPacket& packet, const MtTypedArray<CDataCommonString>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataSameLetterInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataSameLetterInfo
template <>
inline int nPacket::Write<CDataSameLetterInfo>(CPacket& packet, const CDataSameLetterInfo& d) {
    if (::nPacket::Write(packet, d.m_SameLetterList) != 0) {
        return 1;
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataSameLetterInfo>(CPacket& packet, const MtTypedArray<CDataSameLetterInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, u64 arg2, const MtTypedArray<CDataNGWordInfo>& arg3, const MtTypedArray<CDataSameLetterInfo>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataUIListCommand
#define DDON_MIRROR_ELEMENT_WRITE_CDataUIListCommand
template <>
inline int nPacket::Write<CDataUIListCommand>(CPacket& packet, const CDataUIListCommand& d) {
    if (::nPacket::Write(packet, d.m_unCommand) != 0) {
        if (::nPacket::Write(packet, d.m_unCommandResult) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataUIListCommand>(CPacket& packet, const MtTypedArray<CDataUIListCommand>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataUIListElementChild
#define DDON_MIRROR_ELEMENT_WRITE_CDataUIListElementChild
template <>
inline int nPacket::Write<CDataUIListElementChild>(CPacket& packet, const CDataUIListElementChild& d) {
    if (::nPacket::Write(packet, d.m_unArgNum1) != 0) {
        if (::nPacket::Write(packet, d.m_wstrText1) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataUIListElementChild>(CPacket& packet, const MtTypedArray<CDataUIListElementChild>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataUIListElement
#define DDON_MIRROR_ELEMENT_WRITE_CDataUIListElement
template <>
inline int nPacket::Write<CDataUIListElement>(CPacket& packet, const CDataUIListElement& d) {
    if (::nPacket::Write(packet, d.m_wstrText1) != 0) {
        if (::nPacket::Write(packet, d.m_wstrText2) != 0) {
            if (::nPacket::Write(packet, d.m_unArgNum1) != 0) {
                if (::nPacket::Write(packet, d.m_unArgNum2) != 0) {
                    if (::nPacket::Write(packet, d.m_unArgNum3) != 0) {
                        if (::nPacket::Write(packet, d.m_ullTime) != 0) {
                            if (::nPacket::Write(packet, d.m_List) != 0) {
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
template <>
inline int nPacket::Write<CDataUIListElement>(CPacket& packet, const MtTypedArray<CDataUIListElement>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_OPEN_UI_NTC::WritePacket(CPacket* pPacket, u32 arg1, u16 arg2, const char* arg3, const char* arg4, u32 arg5, const MtTypedArray<CDataUIListCommand>& arg6, const MtTypedArray<CDataUIListElement>& arg7) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
                                if (::nPacket::Write(*pPacket, arg7) != 0) {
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

s32 nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC::WritePacket(CPacket* pPacket, u16 arg1, u32 arg2, u32 arg3, u32 arg4, u8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_PARTY_INVITE_RES::WritePacket(CPacket* pPacket, s32 arg1, u16 arg2, u16 arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_PARTY_JOIN_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u64 arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
                                if (::nPacket::Write(*pPacket, arg7) != 0) {
                                    if (::nPacket::Write(*pPacket, arg8) != 0) {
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

s32 nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::WritePacket(CPacket* pPacket, s32 arg1, const CAreaSpotSet& arg2, b8 arg3, u8 arg4, u8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2.m_unAreaId) != 0) {
                if (::nPacket::Write(*pPacket, arg2.m_unSpotId) != 0) {
                    if (::nPacket::Write(*pPacket, arg3) != 0) {
                        if (::nPacket::Write(*pPacket, arg4) != 0) {
                            if (::nPacket::Write(*pPacket, arg5) != 0) {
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

s32 nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const MtTypedArray<CDataGatheringItemGetRequest>& arg3, u8 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataCommonU8
#define DDON_MIRROR_ELEMENT_WRITE_CDataCommonU8
template <>
inline int nPacket::Write<CDataCommonU8>(CPacket& packet, const CDataCommonU8& d) {
    if (::nPacket::Write(packet, d.m_ucvalue) != 0) {
        return 1;
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataCommonU8>(CPacket& packet, const MtTypedArray<CDataCommonU8>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const MtTypedArray<CDataCommonU32>& arg3, const MtTypedArray<CDataCommonU8>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataAreaSpotSet
#define DDON_MIRROR_ELEMENT_WRITE_CDataAreaSpotSet
template <>
inline int nPacket::Write<CDataAreaSpotSet>(CPacket& packet, const CDataAreaSpotSet& d) {
    if (::nPacket::Write(packet, d.m_unAreaId) != 0) {
        if (::nPacket::Write(packet, d.m_unSpotId) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataAreaSpotSet>(CPacket& packet, const MtTypedArray<CDataAreaSpotSet>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataPawnExpeditionClanSallySpotInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataPawnExpeditionClanSallySpotInfo
template <>
inline int nPacket::Write<CDataPawnExpeditionClanSallySpotInfo>(CPacket& packet, const CDataPawnExpeditionClanSallySpotInfo& d) {
    if (::nPacket::Write(packet, d.m_unAreaID) != 0) {
        if (::nPacket::Write(packet, d.m_unSpotID) != 0) {
            if (::nPacket::Write(packet, d.m_unSallyNum) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataPawnExpeditionClanSallySpotInfo>(CPacket& packet, const MtTypedArray<CDataPawnExpeditionClanSallySpotInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, const MtTypedArray<CDataCommonU32>& arg3, const MtTypedArray<CDataAreaSpotSet>& arg4, const MtTypedArray<CDataCommonU32>& arg5, const MtTypedArray<CDataPawnExpeditionClanSallySpotInfo>& arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::WritePacket(CPacket* pPacket, s32 arg1, const CAreaSpotSet& arg2, u8 arg3, const CBattleResultInfo& arg4, b8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2.m_unAreaId) != 0) {
                if (::nPacket::Write(*pPacket, arg2.m_unSpotId) != 0) {
                    if (::nPacket::Write(*pPacket, arg3) != 0) {
                        if (::nPacket::Write(*pPacket, arg4.m_unEnemyId) != 0) {
                            if (::nPacket::Write(*pPacket, arg4.m_unEnemyNum) != 0) {
                                if (::nPacket::Write(*pPacket, arg4.m_unEnemyLevel) != 0) {
                                    if (::nPacket::Write(*pPacket, arg5) != 0) {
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

s32 nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u8 arg2, u32 arg3, u32 arg4, u32 arg5, u8 arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u8 arg3, u32 arg4, const CCharacterLevelParam& arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u8 arg2, u32 arg3, u32 arg4, u32 arg5, const CCharacterLevelParam& arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_PAWN_LOST_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const char* arg3, b8 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE::WritePacket(CPacket* pPacket, const CStageLayoutID& arg1, u32 arg2, u8 arg3, f64 arg4, f32 arg5, f64 arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1.m_unStageID) != 0) {
            if (::nPacket::Write(*pPacket, arg1.m_ucLayerNo) != 0) {
                if (::nPacket::Write(*pPacket, arg1.m_unGroupID) != 0) {
                    if (::nPacket::Write(*pPacket, arg2) != 0) {
                        if (::nPacket::Write(*pPacket, arg3) != 0) {
                            if (::nPacket::Write(*pPacket, arg4) != 0) {
                                if (::nPacket::Write(*pPacket, arg5) != 0) {
                                    if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
                                if (::nPacket::Write(*pPacket, arg7) != 0) {
                                    if (::nPacket::Write(*pPacket, arg8) != 0) {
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

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataRankingData
#define DDON_MIRROR_ELEMENT_WRITE_CDataRankingData
template <>
inline int nPacket::Write<CDataRankingData>(CPacket& packet, const CDataRankingData& d) {
    if (::nPacket::Write(packet, d.m_unRank) != 0) {
        if (::nPacket::Write(packet, d.m_unSerial) != 0) {
            if (::nPacket::Write(packet, d.m_llScore) != 0) {
                if (::nPacket::Write(packet, d.m_CommunityCharacterBaseInfo.m_unCharacterID) != 0) {
                    if (::nPacket::Write(packet, d.m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
                        if (::nPacket::Write(packet, d.m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                            if (::nPacket::Write(packet, d.m_CommunityCharacterBaseInfo.m_wstrClanName) != 0) {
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
template <>
inline int nPacket::Write<CDataRankingData>(CPacket& packet, const MtTypedArray<CDataRankingData>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const MtTypedArray<CDataRankingData>& arg3, s64 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const MtTypedArray<CDataRankingData>& arg3, s64 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u32 arg3, const CJobOrbTreeStatus& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4.m_ucJobID) != 0) {
                        if (::nPacket::Write(*pPacket, arg4.m_bIsReleased) != 0) {
                            if (::nPacket::Write(*pPacket, arg4.m_fRate) != 0) {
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

s32 nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u8 arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u32 arg3, u8 arg4, u32 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const char* arg3, u8 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataReleaseElement
#define DDON_MIRROR_ELEMENT_WRITE_CDataReleaseElement
template <>
inline int nPacket::Write<CDataReleaseElement>(CPacket& packet, const CDataReleaseElement& d) {
    if (::nPacket::Write(packet, d.m_ucReleaseType) != 0) {
        if (::nPacket::Write(packet, d.m_unReleaseID) != 0) {
            if (::nPacket::Write(packet, d.m_ucReleaseLv) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataReleaseElement>(CPacket& packet, const MtTypedArray<CDataReleaseElement>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, const MtTypedArray<CDataReleaseElement>& arg3, const MtTypedArray<CDataCommonU32>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const MtTypedArray<CDataPawnCraftSkill>& arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_SET_ABILITY_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u32 arg3, u8 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u8 arg3, u8 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const COmData& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_ulKey) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_ulValue) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u8 arg3, u32 arg4, u8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u8 arg3, u8 arg4, u32 arg5, u8 arg6) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            if (::nPacket::Write(*pPacket, arg6) != 0) {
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

s32 nUserSession::CPacket_S2C_SET_SKILL_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u8 arg3, u32 arg4, u8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::WritePacket(CPacket* pPacket, s32 arg1, u16 arg2, u8 arg3, u8 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataStampBonus
#define DDON_MIRROR_ELEMENT_WRITE_CDataStampBonus
template <>
inline int nPacket::Write<CDataStampBonus>(CPacket& packet, const CDataStampBonus& d) {
    if (::nPacket::Write(packet, d.m_unBonusType) != 0) {
        if (::nPacket::Write(packet, d.m_unBonusValue) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataStampBonus>(CPacket& packet, const MtTypedArray<CDataStampBonus>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataStampBonusDaily
#define DDON_MIRROR_ELEMENT_WRITE_CDataStampBonusDaily
template <>
inline int nPacket::Write<CDataStampBonusDaily>(CPacket& packet, const CDataStampBonusDaily& d) {
    if (::nPacket::Write(packet, d.m_StampBonus) != 0) {
        if (::nPacket::Write(packet, d.m_usStampNum) != 0) {
            if (::nPacket::Write(packet, d.m_ucRecieveState) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataStampBonusDaily>(CPacket& packet, const MtTypedArray<CDataStampBonusDaily>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataStampBonusTotal
#define DDON_MIRROR_ELEMENT_WRITE_CDataStampBonusTotal
template <>
inline int nPacket::Write<CDataStampBonusTotal>(CPacket& packet, const CDataStampBonusTotal& d) {
    if (::nPacket::Write(packet, d.m_StampBonus) != 0) {
        if (::nPacket::Write(packet, d.m_usStampNum) != 0) {
            if (::nPacket::Write(packet, d.m_ucRecieveState) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataStampBonusTotal>(CPacket& packet, const MtTypedArray<CDataStampBonusTotal>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::WritePacket(CPacket* pPacket, s32 arg1, u16 arg2, const MtTypedArray<CDataStampBonusDaily>& arg3, const MtTypedArray<CDataStampBonusTotal>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataEquipElementParam
#define DDON_MIRROR_ELEMENT_WRITE_CDataEquipElementParam
template <>
inline int nPacket::Write<CDataEquipElementParam>(CPacket& packet, const CDataEquipElementParam& d) {
    if (::nPacket::Write(packet, d.m_ucSlotNo) != 0) {
        if (::nPacket::Write(packet, d.m_unItemID) != 0) {
            return 1;
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataEquipElementParam>(CPacket& packet, const MtTypedArray<CDataEquipElementParam>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const MtTypedArray<CDataEquipElementParam>& arg3, const CCurrentEquipInfo& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4.m_wstrItemUID) != 0) {
                        if (::nPacket::Write(*pPacket, arg4.m_EquipSlot.m_unCharacterId) != 0) {
                            if (::nPacket::Write(*pPacket, arg4.m_EquipSlot.m_unPawnId) != 0) {
                                if (::nPacket::Write(*pPacket, arg4.m_EquipSlot.m_ucEquipType) != 0) {
                                    if (::nPacket::Write(*pPacket, arg4.m_EquipSlot.m_ucEquipSlotNo) != 0) {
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

s32 nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, const MtTypedArray<CDataEquipElementParam>& arg3, const CCurrentEquipInfo& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4.m_wstrItemUID) != 0) {
                        if (::nPacket::Write(*pPacket, arg4.m_EquipSlot.m_unCharacterId) != 0) {
                            if (::nPacket::Write(*pPacket, arg4.m_EquipSlot.m_unPawnId) != 0) {
                                if (::nPacket::Write(*pPacket, arg4.m_EquipSlot.m_ucEquipType) != 0) {
                                    if (::nPacket::Write(*pPacket, arg4.m_EquipSlot.m_ucEquipSlotNo) != 0) {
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

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataMailItemInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataMailItemInfo
template <>
inline int nPacket::Write<CDataMailItemInfo>(CPacket& packet, const CDataMailItemInfo& d) {
    if (::nPacket::Write(packet, d.m_AttachmentInfo.m_ullAttachmentId) != 0) {
        if (::nPacket::Write(packet, d.m_AttachmentInfo.m_bIsReceived) != 0) {
            if (::nPacket::Write(packet, d.m_unItemId) != 0) {
                if (::nPacket::Write(packet, d.m_usNum) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataMailItemInfo>(CPacket& packet, const MtTypedArray<CDataMailItemInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataMailGPInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataMailGPInfo
template <>
inline int nPacket::Write<CDataMailGPInfo>(CPacket& packet, const CDataMailGPInfo& d) {
    if (::nPacket::Write(packet, d.m_AttachmentInfo.m_ullAttachmentId) != 0) {
        if (::nPacket::Write(packet, d.m_AttachmentInfo.m_bIsReceived) != 0) {
            if (::nPacket::Write(packet, d.m_unNum) != 0) {
                if (::nPacket::Write(packet, d.m_unType) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataMailGPInfo>(CPacket& packet, const MtTypedArray<CDataMailGPInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataMailOptionCourseInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataMailOptionCourseInfo
template <>
inline int nPacket::Write<CDataMailOptionCourseInfo>(CPacket& packet, const CDataMailOptionCourseInfo& d) {
    if (::nPacket::Write(packet, d.m_AttachmentInfo.m_ullAttachmentId) != 0) {
        if (::nPacket::Write(packet, d.m_AttachmentInfo.m_bIsReceived) != 0) {
            if (::nPacket::Write(packet, d.m_unOptionCourseId) != 0) {
                if (::nPacket::Write(packet, d.m_unOptionCourseLineupId) != 0) {
                    if (::nPacket::Write(packet, d.m_unTime) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataMailOptionCourseInfo>(CPacket& packet, const MtTypedArray<CDataMailOptionCourseInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataMailLegendPawnInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataMailLegendPawnInfo
template <>
inline int nPacket::Write<CDataMailLegendPawnInfo>(CPacket& packet, const CDataMailLegendPawnInfo& d) {
    if (::nPacket::Write(packet, d.m_AttachmentInfo.m_ullAttachmentId) != 0) {
        if (::nPacket::Write(packet, d.m_AttachmentInfo.m_bIsReceived) != 0) {
            if (::nPacket::Write(packet, d.m_unPawnId) != 0) {
                if (::nPacket::Write(packet, d.m_wstrName) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataMailLegendPawnInfo>(CPacket& packet, const MtTypedArray<CDataMailLegendPawnInfo>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES::WritePacket(CPacket* pPacket, s32 arg1, u64 arg2, const CMailAttachmentList& arg3) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3.m_ItemList) != 0) {
                    if (::nPacket::Write(*pPacket, arg3.m_GPList) != 0) {
                        if (::nPacket::Write(*pPacket, arg3.m_OptionCourseList) != 0) {
                            if (::nPacket::Write(*pPacket, arg3.m_LegendPawnList) != 0) {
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

s32 nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE::WritePacket(CPacket* pPacket, u8 arg1, u32 arg2, u32 arg3, u32 arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u8 arg3, u8 arg4, u8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u8 arg3, u8 arg4, const MtTypedArray<CDataEquipElementParam>& arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u32 arg2, u8 arg3, u8 arg4, u32 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, b8 arg2, b8 arg3, b8 arg4, b8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE::WritePacket(CPacket* pPacket, u32 arg1, u8 arg2, u32 arg3, u32 arg4, u32 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE::WritePacket(CPacket* pPacket, u8 arg1, u32 arg2, u32 arg3, u32 arg4, u8 arg5) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        if (::nPacket::Write(*pPacket, arg5) != 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataWeatherForecast
#define DDON_MIRROR_ELEMENT_WRITE_CDataWeatherForecast
template <>
inline int nPacket::Write<CDataWeatherForecast>(CPacket& packet, const CDataWeatherForecast& d) {
    if (::nPacket::Write(packet, d.m_unWeather) != 0) {
        return 1;
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataWeatherForecast>(CPacket& packet, const MtTypedArray<CDataWeatherForecast>& mtar) {
    u32 num = mtar.size();
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ret = ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
#endif

s32 nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::WritePacket(CPacket* pPacket, s32 arg1, u32 arg2, u32 arg3, const MtTypedArray<CDataWeatherForecast>& arg4) {
    if (::nPacket::Write(*pPacket, m_usError) != 0) {
        if (::nPacket::Write(*pPacket, arg1) != 0) {
            if (::nPacket::Write(*pPacket, arg2) != 0) {
                if (::nPacket::Write(*pPacket, arg3) != 0) {
                    if (::nPacket::Write(*pPacket, arg4) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
