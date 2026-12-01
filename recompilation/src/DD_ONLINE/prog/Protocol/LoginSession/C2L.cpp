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
    DDON_STUB("nLoginSession::CPacket_C2L_CLIENT_CHALLENGE_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_CREATE_CHARACTER_DATA_REQ::WritePacket(CPacket* pPacket, const CCharacterInfo& in_CharacterInfo, u32 in_WaitNum, u8 in_RotationServerID) {
    DDON_STUB("nLoginSession::CPacket_C2L_CREATE_CHARACTER_DATA_REQ::WritePacket")
    return {};
}

__attribute__((weak)) s32 nLoginSession::CPacket_C2L_DECIDE_CHARACTER_ID_REQ::WritePacket(CPacket* pPacket, u32 in_CharacterID, u32 in_ClientVersion, u8 in_Type, u8 in_RotationServerID, u32 in_WaitNum, u8 in_Counter) {
    DDON_STUB("nLoginSession::CPacket_C2L_DECIDE_CHARACTER_ID_REQ::WritePacket")
    return {};
}

