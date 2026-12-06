// Reconstructed from the game's DWARF debug information.
#include <new>
#include "C2L.h"
#include "../PacketData/CharacterParam.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

s32 nLoginSession::CPacket_C2L_DECIDE_CHARACTER_ID_REQ::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterID) != 0) {
            if (::nPacket::Read(*pPacket, m_unClientVersion) != 0) {
                if (::nPacket::Read(*pPacket, m_ucType) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucRotationServerID) != 0) {
                        if (::nPacket::Read(*pPacket, m_unWaitNum) != 0) {
                            if (::nPacket::Read(*pPacket, m_ucCounter) != 0) {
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
