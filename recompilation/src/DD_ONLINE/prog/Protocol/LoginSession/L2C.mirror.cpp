// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "L2C.h"
#include "../PacketData/Character.h"
#include "../PacketData/GP.h"
#include "../PacketData/Message.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtMemoryAllocator.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../PacketData/Server.h"
#include "../PacketData/ServerSetting.h"
#include "../../cPacket.h"

s32 nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES::WritePacket(CPacket* pPacket, s32 arg1, u8 arg2, u8 arg3, const u8(&arg4)[62]) {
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

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataGPCourseInfo
#define DDON_MIRROR_ELEMENT_WRITE_CDataGPCourseInfo
template <>
inline int nPacket::Write<CDataGPCourseInfo>(CPacket& packet, const CDataGPCourseInfo& d) {
    if (::nPacket::Write(packet, d.m_unCourseID) != 0) {
        if (::nPacket::Write(packet, d.m_wstrCourseName) != 0) {
            if (::nPacket::Write(packet, d.m_bDoubleCourseTarget) != 0) {
                if (::nPacket::Write(packet, d.m_ucPrioGroup) != 0) {
                    if (::nPacket::Write(packet, d.m_ucPrioSameTime) != 0) {
                        if (::nPacket::Write(packet, d.m_ucAnnounceType) != 0) {
                            if (::nPacket::Write(packet, d.m_EffectUIDList) != 0) {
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
inline int nPacket::Write<CDataGPCourseInfo>(CPacket& packet, const MtTypedArray<CDataGPCourseInfo>& mtar) {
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

#ifndef DDON_MIRROR_ELEMENT_WRITE_CDataGPCourseEffectParam
#define DDON_MIRROR_ELEMENT_WRITE_CDataGPCourseEffectParam
template <>
inline int nPacket::Write<CDataGPCourseEffectParam>(CPacket& packet, const CDataGPCourseEffectParam& d) {
    if (::nPacket::Write(packet, d.m_unEffectUID) != 0) {
        if (::nPacket::Write(packet, d.m_unEffectID) != 0) {
            if (::nPacket::Write(packet, d.m_unParam0) != 0) {
                if (::nPacket::Write(packet, d.m_unParam1) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
template <>
inline int nPacket::Write<CDataGPCourseEffectParam>(CPacket& packet, const MtTypedArray<CDataGPCourseEffectParam>& mtar) {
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

s32 nLoginSession::CPacket_L2C_GP_COURSE_GET_INFO_RES::WritePacket(CPacket* pPacket, u32 arg1, const MtTypedArray<CDataGPCourseInfo>& arg2, const MtTypedArray<CDataGPCourseEffectParam>& arg3, u32 arg4) {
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

s32 nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::WritePacket(CPacket* pPacket, const u8(&arg1)[256], const u8(&arg2)[16], const u32(&arg3)[5]) {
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
