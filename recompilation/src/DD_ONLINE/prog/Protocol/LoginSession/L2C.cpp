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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES::getAllocator()->memFree(p_addr);
}

s32 nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) == 0) {
        return 0;
    }
    if (::nPacket::Read(*pPacket, m_nResult) == 0) {
        return m_usError != 0;
    }
    if (::nPacket::Read(*pPacket, m_ucPasswordSrcSize) == 0) {
        return m_usError != 0;
    }
    if (::nPacket::Read(*pPacket, m_ucPasswordEncSize) == 0) {
        return m_usError != 0;
    }
    unsigned int i3 = 0;
    do {
        if (::nPacket::Read(*pPacket, m_ucPasswordEnc[i3]) == 0) {
            return m_usError != 0;
        }
        i3 += 1u;
    } while (i3 <= 61u);
    m_bIsReceived = true;
    return 1;
}

inline nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES::MyDTI nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES::DTI("CPacket_L2C_CLIENT_CHALLENGE_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC::getDTI() const {
    return nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC::WritePacket(CPacket*, s32, u32) {
    DDON_STUB("nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC::MyDTI nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC::DTI("CPacket_L2C_CREATE_CHARACTER_DATA_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC;
}

const MtDTI& nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES::WritePacket(CPacket*, s32, u32) {
    DDON_STUB("nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES::MyDTI nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES::DTI("CPacket_L2C_CREATE_CHARACTER_DATA_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES::WritePacket(CPacket*, s32) {
    DDON_STUB("nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES::MyDTI nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES::DTI("CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES::WritePacket(CPacket*, s32, u32, u32) {
    DDON_STUB("nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES::MyDTI nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES::DTI("CPacket_L2C_DECIDE_CHARACTER_ID_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES::WritePacket(CPacket*, s32) {
    DDON_STUB("nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES::MyDTI nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES::DTI("CPacket_L2C_DELETE_CHARACTER_INFO_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_EJECTION_NTC::getDTI() const {
    return nLoginSession::CPacket_L2C_EJECTION_NTC::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_EJECTION_NTC::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_EJECTION_NTC::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_EJECTION_NTC::WritePacket(CPacket*, const char*) {
    DDON_STUB("nLoginSession::CPacket_L2C_EJECTION_NTC::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_EJECTION_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_EJECTION_NTC::MyDTI nLoginSession::CPacket_L2C_EJECTION_NTC::DTI("CPacket_L2C_EJECTION_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_EJECTION_NTC::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_EJECTION_NTC;
}

const MtDTI& nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::DTI;
}

void* nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::getAllocator()->memAlloc(sz, align, ::nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::WritePacket(CPacket*, s32, const MtTypedArray<CDataCharacterListInfo>&) {
    DDON_STUB("nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::MyDTI nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::DTI("CPacket_L2C_GET_CHARACTER_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::getDTI() const {
    return nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::DTI;
}

void* nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::operator new(size_t sz, u32 align) {
    return ::nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::getAllocator()->memAlloc(sz, align, ::nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::DTI.getID());
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::WritePacket(CPacket*, const MtTypedArray<CDataErrorMessage>&) {
    DDON_STUB("nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::MyDTI nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::DTI("CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC;
}

const MtDTI& nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES::WritePacket(CPacket*, s32) {
    DDON_STUB("nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES::MyDTI nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES::DTI("CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::DTI;
}

void* nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::getAllocator()->memAlloc(sz, align, ::nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::WritePacket(CPacket*, s32, const MtTypedArray<CDataGameServerListInfo>&) {
    DDON_STUB("nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::MyDTI nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::DTI("CPacket_L2C_GET_GAME_SERVER_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::WritePacket(CPacket*, s32, const char*, u16) {
    DDON_STUB("nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::MyDTI nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::DTI("CPacket_L2C_GET_GAME_SESSION_KEY_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::MyDTI::newInstance() const {
    DDON_STUB("nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::DTI;
}

void* nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::operator new(size_t sz, u32 align) {
    return ::nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::getAllocator()->memAlloc(sz, align, ::nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::DTI.getID());
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::WritePacket(CPacket*, s32, const CLoginSetting&) {
    DDON_STUB("nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::MyDTI nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::DTI("CPacket_L2C_GET_LOGIN_SETTING_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_GP_COURSE_GET_INFO_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_GP_COURSE_GET_INFO_RES::DTI;
}

s32 nLoginSession::CPacket_L2C_GP_COURSE_GET_INFO_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unResult) != 0) {
            if (::nPacket::Read(*pPacket, m_CourseInfo) != 0) {
                if (::nPacket::Read(*pPacket, m_Effects) != 0) {
                    if (::nPacket::Read(*pPacket, m_unVersion) != 0) {
                        m_bIsReceived = true;
                        return 1;
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nLoginSession::CPacket_L2C_GP_COURSE_GET_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_GP_COURSE_GET_INFO_RES::MyDTI nLoginSession::CPacket_L2C_GP_COURSE_GET_INFO_RES::DTI("CPacket_L2C_GP_COURSE_GET_INFO_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_GP_COURSE_GET_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nLoginSession::CPacket_L2C_GP_COURSE_GET_INFO_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_LOGIN_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_LOGIN_RES::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_LOGIN_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_LOGIN_RES::getAllocator()->memFree(p_addr);
}

inline nLoginSession::CPacket_L2C_LOGIN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_LOGIN_RES::MyDTI nLoginSession::CPacket_L2C_LOGIN_RES::DTI("CPacket_L2C_LOGIN_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_LOGIN_RES::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_LOGIN_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::getDTI() const {
    return nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::getAllocator()->memFree(p_addr);
}

nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE() {
    ::memset(static_cast<void*>(&m_usError), 0, 274ul);
    m_bIsReceived = false;
    m_unOpenHash[4] = 0;
    m_unOpenHash[2] = 0;
    m_unOpenHash[3] = 0;
    m_unOpenHash[0] = 0;
    m_unOpenHash[1] = 0;
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        for (u32 t0 = 0; t0 < 256u; ++t0) {
            if (::nPacket::Read(*pPacket, m_ucOpenModulo[t0]) == 0) {
                return m_usError != 0;
            }
        }
        for (u32 t1 = 0; t1 < 16u; ++t1) {
            if (::nPacket::Read(*pPacket, m_ucOpenExpo[t1]) == 0) {
                return m_usError != 0;
            }
        }
        for (u32 t2 = 0; t2 < 5u; ++t2) {
            if (::nPacket::Read(*pPacket, m_unOpenHash[t2]) == 0) {
                return m_usError != 0;
            }
        }
        m_bIsReceived = true;
        return 1;
    } else {
        return 0;
    }
}

inline nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::MyDTI nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::DTI("CPacket_L2C_LOGIN_SERVER_CERT_NOTICE", &::CPacketDataBase::DTI, 312ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE;
}

const MtDTI& nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC::getDTI() const {
    return nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC::WritePacket(CPacket*, u32) {
    DDON_STUB("nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC::MyDTI nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC::DTI("CPacket_L2C_LOGIN_WAIT_NUM_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC;
}

const MtDTI& nLoginSession::CPacket_L2C_LOGOUT_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_LOGOUT_RES::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_LOGOUT_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_LOGOUT_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_LOGOUT_RES::WritePacket(CPacket*, s32) {
    DDON_STUB("nLoginSession::CPacket_L2C_LOGOUT_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_LOGOUT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_LOGOUT_RES::MyDTI nLoginSession::CPacket_L2C_LOGOUT_RES::DTI("CPacket_L2C_LOGOUT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_LOGOUT_RES::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_LOGOUT_RES;
}

const MtDTI& nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::getDTI() const {
    return nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::DTI;
}

void* nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::operator new(size_t sz, u32 align) {
    return ::nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::getAllocator()->memAlloc(sz, align, ::nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::DTI.getID());
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::WritePacket(CPacket*, s32, const CGameServerListInfo&, u8) {
    DDON_STUB("nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::MyDTI nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::DTI("CPacket_L2C_NEXT_CONNECT_SERVER_NTC", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC;
}

const MtDTI& nLoginSession::CPacket_L2C_NONE::getDTI() const {
    return nLoginSession::CPacket_L2C_NONE::DTI;
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_NONE::WritePacket(CPacket*) {
    DDON_STUB("nLoginSession::CPacket_L2C_NONE::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_NONE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_NONE::MyDTI nLoginSession::CPacket_L2C_NONE::DTI("CPacket_L2C_NONE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_NONE::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_NONE;
}

const MtDTI& nLoginSession::CPacket_L2C_PING_RES::getDTI() const {
    return nLoginSession::CPacket_L2C_PING_RES::DTI;
}

__attribute__((weak)) void nLoginSession::CPacket_L2C_PING_RES::operator delete(void* p_addr) {
    ::nLoginSession::CPacket_L2C_PING_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nLoginSession::CPacket_L2C_PING_RES::WritePacket(CPacket*, s32) {
    DDON_STUB("nLoginSession::CPacket_L2C_PING_RES::WritePacket")
    return {};
}

inline nLoginSession::CPacket_L2C_PING_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nLoginSession::CPacket_L2C_PING_RES::MyDTI nLoginSession::CPacket_L2C_PING_RES::DTI("CPacket_L2C_PING_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nLoginSession::CPacket_L2C_PING_RES::MyDTI::newInstance() const {
    return new (16u) ::nLoginSession::CPacket_L2C_PING_RES;
}

