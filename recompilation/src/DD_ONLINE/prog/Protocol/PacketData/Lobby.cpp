// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "Lobby.h"
#include "Community.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline CDataLobbyDataMsg::CDataLobbyDataMsg() {
    memset(static_cast<void*>(&m_ucData[0]), 0, 512ul);
}

MtObject* CDataLobbyInfo::MyDTI::newInstance() const {
    return new (16u) CDataLobbyInfo;
}

void CDataLobbyInfo::operator delete(void* p_addr) {
    CDataLobbyInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataLobbyMemberInfo::MyDTI::newInstance() const {
    return new (16u) CDataLobbyMemberInfo;
}

void* CDataLobbyMemberInfo::operator new(size_t sz, u32 align) {
    return CDataLobbyMemberInfo::getAllocator()->memAlloc(sz, align, CDataLobbyMemberInfo::DTI.getID());
}

void CDataLobbyMemberInfo::operator delete(void* p_addr) {
    CDataLobbyMemberInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataLobbyDataMsg::MyDTI::newInstance() const {
    return new (16u) CDataLobbyDataMsg;
}

const MtDTI& CDataLobbyDataMsg::getDTI() const {
    return CDataLobbyDataMsg::DTI;
}

const MtDTI& CDataLobbyMemberInfo::getDTI() const {
    return CDataLobbyMemberInfo::DTI;
}

const MtDTI& CDataLobbyInfo::getDTI() const {
    return CDataLobbyInfo::DTI;
}

inline CDataLobbyInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLobbyInfo::MyDTI CDataLobbyInfo::DTI("CDataLobbyInfo", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataLobbyMemberInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLobbyMemberInfo::MyDTI CDataLobbyMemberInfo::DTI("CDataLobbyMemberInfo", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataLobbyDataMsg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLobbyDataMsg::MyDTI CDataLobbyDataMsg::DTI("CDataLobbyDataMsg", &::CPacketDataBase::DTI, 520ul, 0u, 0u);

