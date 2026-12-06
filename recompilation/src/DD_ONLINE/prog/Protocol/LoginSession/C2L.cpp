// Reconstructed from the game's DWARF debug information.
#include <new>
#include "C2L.h"
#include "../PacketData/CharacterParam.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_CLIENT_CHALLENGE_REQ::WritePacket(CPacket* pPacket, u8 in_CommonKeySrcSize, const u8(&in_CommonKeyEnc)[259], u8 in_PasswordSrcSize, u8 in_PasswordEncSize, const u8(&in_PasswordEnc)[62]) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(6)) != 0) {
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

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_CLIENT_CHALLENGE_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_CLIENT_CHALLENGE_REQ::ReadPacket")
    return {};
}

s32 nLoginSession::CPacket_C2L_CREATE_CHARACTER_DATA_REQ::WritePacket(CPacket* pPacket, const CCharacterInfo& in_CharacterInfo, u32 in_WaitNum, u8 in_RotationServerID) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(13)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterInfo) != 0) {
                    if (::nPacket::Write(*pPacket, in_WaitNum) != 0) {
                        if (::nPacket::Write(*pPacket, in_RotationServerID) != 0) {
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

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_CREATE_CHARACTER_DATA_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_CREATE_CHARACTER_DATA_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_DECIDE_CANCEL_CHARACTER_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_DECIDE_CANCEL_CHARACTER_REQ::ReadPacket")
    return {};
}

s32 nLoginSession::CPacket_C2L_DECIDE_CHARACTER_ID_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID, u32 in_ClientVersion, u8 in_Type, u8 in_RotationServerID, u32 in_WaitNum, u8 in_Counter) {
    // Approximate from the ELF
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(11)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    if (::nPacket::Write(*pPacket, in_ClientVersion) != 0) {
                        if (::nPacket::Write(*pPacket, in_Type) != 0) {
                            if (::nPacket::Write(*pPacket, in_RotationServerID) != 0) {
                                if (::nPacket::Write(*pPacket, in_WaitNum) != 0) {
                                    if (::nPacket::Write(*pPacket, in_Counter) != 0) {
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

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_DELETE_CHARACTER_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_DELETE_CHARACTER_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_GET_CHARACTER_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_GET_CHARACTER_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_GET_ERROR_MESSAGE_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_GET_ERROR_MESSAGE_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_GET_GAME_SERVER_LIST_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_GET_GAME_SERVER_LIST_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_GET_GAME_SESSION_KEY_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_GET_GAME_SESSION_KEY_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_GET_LOGIN_SETTING_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_GET_LOGIN_SETTING_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_GP_COURSE_GET_INFO_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_GP_COURSE_GET_INFO_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_LOGIN_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_LOGIN_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_LOGOUT_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_LOGOUT_REQ::ReadPacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_PING_REQ::ReadPacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_C2L_PING_REQ::ReadPacket")
    return {};
}

