#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../PacketData/CharacterParam.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class CDataCharacterInfo;
class CPacket;
class MtString;

// Declarations
namespace nLoginSession { class CPacket_C2L_CLIENT_CHALLENGE_REQ; }
namespace nLoginSession { class CPacket_C2L_CREATE_CHARACTER_DATA_REQ; }
namespace nLoginSession { class CPacket_C2L_DECIDE_CANCEL_CHARACTER_REQ; }
namespace nLoginSession { class CPacket_C2L_DECIDE_CHARACTER_ID_REQ; }
namespace nLoginSession { class CPacket_C2L_DELETE_CHARACTER_INFO_REQ; }
namespace nLoginSession { class CPacket_C2L_GET_CHARACTER_LIST_REQ; }
namespace nLoginSession { class CPacket_C2L_GET_ERROR_MESSAGE_LIST_REQ; }
namespace nLoginSession { class CPacket_C2L_GET_GAME_SERVER_LIST_REQ; }
namespace nLoginSession { class CPacket_C2L_GET_GAME_SESSION_KEY_REQ; }
namespace nLoginSession { class CPacket_C2L_GET_LOGIN_SETTING_REQ; }
namespace nLoginSession { class CPacket_C2L_GP_COURSE_GET_INFO_REQ; }
namespace nLoginSession { class CPacket_C2L_LOGIN_REQ; }
namespace nLoginSession { class CPacket_C2L_LOGOUT_REQ; }
namespace nLoginSession { class CPacket_C2L_PING_REQ; }

// Type aliases from DWARF
using CCharacterInfo = CDataCharacterInfo;
using s32 = int;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

namespace nLoginSession {
    class CPacket_C2L_CLIENT_CHALLENGE_REQ
    {
    public:
        CPacket_C2L_CLIENT_CHALLENGE_REQ();
        s32 WritePacket(CPacket* pPacket, u8 in_CommonKeySrcSize, const u8(&in_CommonKeyEnc)[259], u8 in_PasswordSrcSize, u8 in_PasswordEncSize, const u8(&in_PasswordEnc)[62]) {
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
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u8 CommonKeySrcSize() const;
        auto CommonKeyEnc() -> u8(&)[259];
        u8 PasswordSrcSize() const;
        u8 PasswordEncSize() const;
        auto PasswordEnc() -> u8(&)[62];
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u8 m_ucCommonKeySrcSize;  // offset: 0x2
        u8 m_ucCommonKeyEnc[259];  // offset: 0x3
        u8 m_ucPasswordSrcSize;  // offset: 0x106
        u8 m_ucPasswordEncSize;  // offset: 0x107
        u8 m_ucPasswordEnc[62];  // offset: 0x108
        bool m_bIsReceived;  // offset: 0x146
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_CREATE_CHARACTER_DATA_REQ
    {
    public:
        CPacket_C2L_CREATE_CHARACTER_DATA_REQ();
        s32 WritePacket(CPacket* pPacket, const CCharacterInfo& in_CharacterInfo, u32 in_WaitNum, u8 in_RotationServerID) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(13)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_CharacterInfo) != 0) {
                            if (::nPacket::Write(*pPacket, in_WaitNum) != 0) {
                                if (::nPacket::Write(*pPacket, in_RotationServerID) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
            return 0;
        }
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const CCharacterInfo& CharacterInfo() const;
        CCharacterInfo& CharacterInfo();
        u32 WaitNum() const;
        u8 RotationServerID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        CCharacterInfo m_CharacterInfo;  // offset: 0x8
        u32 m_unWaitNum;  // offset: 0x2d0
        u8 m_ucRotationServerID;  // offset: 0x2d4
        bool m_bIsReceived;  // offset: 0x2d5
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_DECIDE_CANCEL_CHARACTER_REQ
    {
    public:
        CPacket_C2L_DECIDE_CANCEL_CHARACTER_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_DECIDE_CHARACTER_ID_REQ
    {
    public:
        CPacket_C2L_DECIDE_CHARACTER_ID_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID, u32 in_ClientVersion, u8 in_Type, u8 in_RotationServerID, u32 in_WaitNum, u8 in_Counter) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, static_cast<u16>(11)) != 0) {
                    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                        if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                            if (::nPacket::Write(*pPacket, in_ClientVersion) != 0) {
                                if (::nPacket::Write(*pPacket, in_Type) != 0) {
                                    if (::nPacket::Write(*pPacket, in_RotationServerID) != 0) {
                                        if (::nPacket::Write(*pPacket, in_WaitNum) != 0) {
                                            if (::nPacket::Write(*pPacket, in_Counter) != 0) {
                                                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(::__builtin_bswap16(static_cast<unsigned short>(pPacket->::CPacketBase::m_pWriter - pPacket->::CPacketBase::m_pReader)), &(*pPacket->::CPacketBase::m_pReader));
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
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        u32 ClientVersion() const;
        u8 Type() const;
        u8 RotationServerID() const;
        u32 WaitNum() const;
        u8 Counter() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        u32 m_unClientVersion;  // offset: 0x8
        u8 m_ucType;  // offset: 0xc
        u8 m_ucRotationServerID;  // offset: 0xd
        u32 m_unWaitNum;  // offset: 0x10
        u8 m_ucCounter;  // offset: 0x14
        bool m_bIsReceived;  // offset: 0x15
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_DELETE_CHARACTER_INFO_REQ
    {
    public:
        CPacket_C2L_DELETE_CHARACTER_INFO_REQ();
        s32 WritePacket(CPacket* pPacket, u32 in_CharacterID);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        u32 CharacterID() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        u32 m_unCharacterID;  // offset: 0x4
        bool m_bIsReceived;  // offset: 0x8
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_GET_CHARACTER_LIST_REQ
    {
    public:
        CPacket_C2L_GET_CHARACTER_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_GET_ERROR_MESSAGE_LIST_REQ
    {
    public:
        CPacket_C2L_GET_ERROR_MESSAGE_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_GET_GAME_SERVER_LIST_REQ
    {
    public:
        CPacket_C2L_GET_GAME_SERVER_LIST_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_GET_GAME_SESSION_KEY_REQ
    {
    public:
        CPacket_C2L_GET_GAME_SESSION_KEY_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_GET_LOGIN_SETTING_REQ
    {
    public:
        CPacket_C2L_GET_LOGIN_SETTING_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_GP_COURSE_GET_INFO_REQ
    {
    public:
        CPacket_C2L_GP_COURSE_GET_INFO_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_LOGIN_REQ
    {
    public:
        CPacket_C2L_LOGIN_REQ();
        s32 WritePacket(CPacket* pPacket, const char* in_strOnetimeToken, u8 in_Platform);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        const char* OnetimeToken() const;
        u8 Platform() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        MtString m_wstrOnetimeToken;  // offset: 0x8
        u8 m_ucPlatform;  // offset: 0x10
        bool m_bIsReceived;  // offset: 0x11
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_LOGOUT_REQ
    {
    public:
        CPacket_C2L_LOGOUT_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nLoginSession

namespace nLoginSession {
    class CPacket_C2L_PING_REQ
    {
    public:
        CPacket_C2L_PING_REQ();
        s32 WritePacket(CPacket* pPacket);
        s32 ReadPacket(CPacket*);
        u16 Error() const;
        bool isReceived() const;
    private:
        u16 m_usError;  // offset: 0x0
        bool m_bIsReceived;  // offset: 0x2
    };
}  // namespace nLoginSession

inline nLoginSession::CPacket_C2L_DECIDE_CANCEL_CHARACTER_REQ::CPacket_C2L_DECIDE_CANCEL_CHARACTER_REQ() {
}

inline nLoginSession::CPacket_C2L_DELETE_CHARACTER_INFO_REQ::CPacket_C2L_DELETE_CHARACTER_INFO_REQ() {
}

inline nLoginSession::CPacket_C2L_GET_CHARACTER_LIST_REQ::CPacket_C2L_GET_CHARACTER_LIST_REQ() {
}

inline nLoginSession::CPacket_C2L_GET_ERROR_MESSAGE_LIST_REQ::CPacket_C2L_GET_ERROR_MESSAGE_LIST_REQ() {
}

inline nLoginSession::CPacket_C2L_GET_GAME_SERVER_LIST_REQ::CPacket_C2L_GET_GAME_SERVER_LIST_REQ() {
}

inline nLoginSession::CPacket_C2L_GET_GAME_SESSION_KEY_REQ::CPacket_C2L_GET_GAME_SESSION_KEY_REQ() {
}

inline nLoginSession::CPacket_C2L_GET_LOGIN_SETTING_REQ::CPacket_C2L_GET_LOGIN_SETTING_REQ() {
}

inline nLoginSession::CPacket_C2L_GP_COURSE_GET_INFO_REQ::CPacket_C2L_GP_COURSE_GET_INFO_REQ() {
}

inline nLoginSession::CPacket_C2L_LOGOUT_REQ::CPacket_C2L_LOGOUT_REQ() {
}

inline nLoginSession::CPacket_C2L_PING_REQ::CPacket_C2L_PING_REQ() {
}

inline nLoginSession::CPacket_C2L_CLIENT_CHALLENGE_REQ::CPacket_C2L_CLIENT_CHALLENGE_REQ() : m_usError(0), m_ucCommonKeySrcSize(0), m_ucCommonKeyEnc(), m_ucPasswordSrcSize(0), m_ucPasswordEncSize(0), m_ucPasswordEnc(), m_bIsReceived(false) {
}

inline nLoginSession::CPacket_C2L_CREATE_CHARACTER_DATA_REQ::CPacket_C2L_CREATE_CHARACTER_DATA_REQ() : m_usError(0), m_unWaitNum(0), m_ucRotationServerID(0), m_bIsReceived(false) {
}

inline s32 nLoginSession::CPacket_C2L_DECIDE_CANCEL_CHARACTER_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(12)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nLoginSession::CPacket_C2L_DECIDE_CHARACTER_ID_REQ::CPacket_C2L_DECIDE_CHARACTER_ID_REQ() : m_usError(0), m_unCharacterID(0), m_unClientVersion(0), m_ucType(0), m_ucRotationServerID(0), m_unWaitNum(0), m_ucCounter(0), m_bIsReceived(false) {
}

inline s32 nLoginSession::CPacket_C2L_DELETE_CHARACTER_INFO_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(14)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_CharacterID) != 0) {
                    *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

inline s32 nLoginSession::CPacket_C2L_GET_CHARACTER_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(10)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nLoginSession::CPacket_C2L_GET_ERROR_MESSAGE_LIST_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(7)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nLoginSession::CPacket_C2L_GET_GAME_SESSION_KEY_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(5)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nLoginSession::CPacket_C2L_GET_LOGIN_SETTING_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(8)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nLoginSession::CPacket_C2L_GP_COURSE_GET_INFO_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(9)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline nLoginSession::CPacket_C2L_LOGIN_REQ::CPacket_C2L_LOGIN_REQ() {
    // unproven
}

inline s32 nLoginSession::CPacket_C2L_LOGIN_REQ::WritePacket(CPacket* pPacket, const char* in_strOnetimeToken, u8 in_Platform) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(2)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                if (::nPacket::Write(*pPacket, in_strOnetimeToken) != 0) {
                    if (::nPacket::Write(*pPacket, in_Platform) != 0) {
                        *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline s32 nLoginSession::CPacket_C2L_LOGOUT_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(3)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

inline s32 nLoginSession::CPacket_C2L_PING_REQ::WritePacket(CPacket* pPacket) {
    if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
        if (::nPacket::Write(*pPacket, static_cast<u16>(1)) != 0) {
            if (::nPacket::Write(*pPacket, static_cast<u16>(0)) != 0) {
                *reinterpret_cast<u16*>(pPacket->m_pReader) = __builtin_bswap16(static_cast<u16>(pPacket->m_pWriter - pPacket->m_pReader));
                return 1;
            }
        }
    }
    return 0;
}
