// Reconstructed from the game's DWARF debug information.
#include <new>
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
#include "../../../../MT/MtMemory.h"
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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nUserSession::CPacket_S2C_ABILITY_SET_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_ABILITY_SET_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ABILITY_SET_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ABILITY_SET_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ABILITY_SET_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ABILITY_SET_NTC::MyDTI nUserSession::CPacket_S2C_ABILITY_SET_NTC::DTI("CPacket_S2C_ABILITY_SET_NTC", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ABILITY_SET_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ABILITY_SET_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_ACHIEVEMENT_COMPLETE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_ACHIEVEMENT_COMPLETE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ACHIEVEMENT_COMPLETE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ACHIEVEMENT_COMPLETE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ACHIEVEMENT_COMPLETE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ACHIEVEMENT_COMPLETE_NTC::MyDTI nUserSession::CPacket_S2C_ACHIEVEMENT_COMPLETE_NTC::DTI("CPacket_S2C_ACHIEVEMENT_COMPLETE_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ACHIEVEMENT_COMPLETE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ACHIEVEMENT_COMPLETE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::MyDTI nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::DTI("CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::MyDTI nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::DTI("CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::MyDTI nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::DTI("CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::MyDTI nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::DTI("CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC::MyDTI nUserSession::CPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC::DTI("CPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::DTI;
}

void* nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::MyDTI nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::DTI("CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ACQUIREMENT_LEARN_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_ACQUIREMENT_LEARN_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ACQUIREMENT_LEARN_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ACQUIREMENT_LEARN_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ACQUIREMENT_LEARN_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ACQUIREMENT_LEARN_NTC::MyDTI nUserSession::CPacket_S2C_ACQUIREMENT_LEARN_NTC::DTI("CPacket_S2C_ACQUIREMENT_LEARN_NTC", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ACQUIREMENT_LEARN_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_ACQUIREMENT_LEARN_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJobID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucRewardType) != 0) {
                    if (::nPacket::Read(*pPacket, m_unRewardNo) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucRewardLv) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES::MyDTI nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES::DTI("CPacket_S2C_ACTIVATE_JOB_ORDER_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ACTIVATE_JOB_ORDER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ADD_BLACK_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ADD_BLACK_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ADD_BLACK_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ADD_BLACK_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ADD_BLACK_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ADD_BLACK_LIST_RES::MyDTI nUserSession::CPacket_S2C_ADD_BLACK_LIST_RES::DTI("CPacket_S2C_ADD_BLACK_LIST_RES", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ADD_BLACK_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ADD_BLACK_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_APPLY_FRIEND_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_APPLY_FRIEND_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_APPLY_FRIEND_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_APPLY_FRIEND_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_APPLY_FRIEND_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_APPLY_FRIEND_NOTICE::MyDTI nUserSession::CPacket_S2C_APPLY_FRIEND_NOTICE::DTI("CPacket_S2C_APPLY_FRIEND_NOTICE", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_APPLY_FRIEND_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_APPLY_FRIEND_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_APPLY_FRIEND_RES::getDTI() const {
    return nUserSession::CPacket_S2C_APPLY_FRIEND_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_APPLY_FRIEND_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_APPLY_FRIEND_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_APPLY_FRIEND_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_APPLY_FRIEND_RES::MyDTI nUserSession::CPacket_S2C_APPLY_FRIEND_RES::DTI("CPacket_S2C_APPLY_FRIEND_RES", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_APPLY_FRIEND_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_APPLY_FRIEND_RES;
}

const MtDTI& nUserSession::CPacket_S2C_APPROVE_FRIEND_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_APPROVE_FRIEND_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_APPROVE_FRIEND_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_APPROVE_FRIEND_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_APPROVE_FRIEND_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_APPROVE_FRIEND_NOTICE::MyDTI nUserSession::CPacket_S2C_APPROVE_FRIEND_NOTICE::DTI("CPacket_S2C_APPROVE_FRIEND_NOTICE", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_APPROVE_FRIEND_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_APPROVE_FRIEND_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_APPROVE_FRIEND_RES::getDTI() const {
    return nUserSession::CPacket_S2C_APPROVE_FRIEND_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_APPROVE_FRIEND_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_APPROVE_FRIEND_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_APPROVE_FRIEND_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_APPROVE_FRIEND_RES::MyDTI nUserSession::CPacket_S2C_APPROVE_FRIEND_RES::DTI("CPacket_S2C_APPROVE_FRIEND_RES", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_APPROVE_FRIEND_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_APPROVE_FRIEND_RES;
}

const MtDTI& nUserSession::CPacket_S2C_AREA_CHANGE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_AREA_CHANGE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_AREA_CHANGE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_AREA_CHANGE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_AREA_CHANGE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unStageNo) != 0) {
                if (::nPacket::Read(*pPacket, m_bIsBase) != 0) {
                    if (::nPacket::Read(*pPacket, m_StageFeatureList) != 0) {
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

inline nUserSession::CPacket_S2C_AREA_CHANGE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_AREA_CHANGE_RES::MyDTI nUserSession::CPacket_S2C_AREA_CHANGE_RES::DTI("CPacket_S2C_AREA_CHANGE_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_AREA_CHANGE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_AREA_CHANGE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_AREA_POINT_UP_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_AREA_POINT_UP_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_AREA_POINT_UP_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_AREA_POINT_UP_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_AREA_POINT_UP_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unAreaID) != 0) {
            if (::nPacket::Read(*pPacket, m_unAddPoint) != 0) {
                if (::nPacket::Read(*pPacket, m_unAddPointByCharge) != 0) {
                    if (::nPacket::Read(*pPacket, m_unTotalPoint) != 0) {
                        if (::nPacket::Read(*pPacket, m_unWeekPoint) != 0) {
                            if (::nPacket::Read(*pPacket, m_bCanRankUp) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_AREA_POINT_UP_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_AREA_POINT_UP_NTC::MyDTI nUserSession::CPacket_S2C_AREA_POINT_UP_NTC::DTI("CPacket_S2C_AREA_POINT_UP_NTC", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_AREA_POINT_UP_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_AREA_POINT_UP_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_AREA_RANK_UP_READY_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_AREA_RANK_UP_READY_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_AREA_RANK_UP_READY_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_AREA_RANK_UP_READY_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_AREA_RANK_UP_READY_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_AREA_RANK_UP_READY_NTC::MyDTI nUserSession::CPacket_S2C_AREA_RANK_UP_READY_NTC::DTI("CPacket_S2C_AREA_RANK_UP_READY_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_AREA_RANK_UP_READY_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_AREA_RANK_UP_READY_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_AREA_RANK_UP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_AREA_RANK_UP_RES::DTI;
}

void* nUserSession::CPacket_S2C_AREA_RANK_UP_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_AREA_RANK_UP_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_AREA_RANK_UP_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_AREA_RANK_UP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_AREA_RANK_UP_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_AREA_RANK_UP_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unAreaId) != 0) {
                if (::nPacket::Read(*pPacket, m_unAreaRank) != 0) {
                    if (::nPacket::Read(*pPacket, m_unAreaPoint) != 0) {
                        if (::nPacket::Read(*pPacket, m_unNextAreaPoint) != 0) {
                            if (::nPacket::Read(*pPacket, m_ReleaseList) != 0) {
                                if (::nPacket::Read(*pPacket, m_ReleaseWarpList) != 0) {
                                    m_bIsReceived = true;
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_AREA_RANK_UP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_AREA_RANK_UP_RES::MyDTI nUserSession::CPacket_S2C_AREA_RANK_UP_RES::DTI("CPacket_S2C_AREA_RANK_UP_RES", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_AREA_RANK_UP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_AREA_RANK_UP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_AREA_WARP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_AREA_WARP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_AREA_WARP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_AREA_WARP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_AREA_WARP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_AREA_WARP_RES::MyDTI nUserSession::CPacket_S2C_AREA_WARP_RES::DTI("CPacket_S2C_AREA_WARP_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_AREA_WARP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_AREA_WARP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES::DTI("CPacket_S2C_BAZAAR_CANCEL_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_CANCEL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES::DTI("CPacket_S2C_BAZAAR_EXHIBIT_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_EXHIBIT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES::DTI("CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES::DTI("CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES::DTI("CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES::DTI("CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES::DTI("CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unItemId) != 0) {
                if (::nPacket::Read(*pPacket, m_unLow) != 0) {
                    if (::nPacket::Read(*pPacket, m_unHigh) != 0) {
                        if (::nPacket::Read(*pPacket, m_usNum) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES::DTI("CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_GET_TAX_PRICE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_GET_TAX_PRICE_RES::DTI;
}

inline nUserSession::CPacket_S2C_BAZAAR_GET_TAX_PRICE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_GET_TAX_PRICE_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_GET_TAX_PRICE_RES::DTI("CPacket_S2C_BAZAAR_GET_TAX_PRICE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_GET_TAX_PRICE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_GET_TAX_PRICE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_NTC::MyDTI nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_NTC::DTI("CPacket_S2C_BAZAAR_PROCEEDS_NTC", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES::DTI("CPacket_S2C_BAZAAR_PROCEEDS_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_PROCEEDS_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES::DTI("CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES::MyDTI nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES::DTI("CPacket_S2C_BAZAAR_RE_EXHIBIT_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BAZAAR_RE_EXHIBIT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::DTI;
}

void* nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::MyDTI nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::DTI("CPacket_S2C_BOX_GACHA_BUY_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::MyDTI nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::DTI("CPacket_S2C_BOX_GACHA_DRAW_INFO_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_BOX_GACHA_DRAW_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::MyDTI nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::DTI("CPacket_S2C_BOX_GACHA_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::DTI;
}

void* nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::MyDTI nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::DTI("CPacket_S2C_BOX_GACHA_RESET_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BUY_AREA_QUEST_HINT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BUY_AREA_QUEST_HINT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BUY_AREA_QUEST_HINT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BUY_AREA_QUEST_HINT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BUY_AREA_QUEST_HINT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BUY_AREA_QUEST_HINT_RES::MyDTI nUserSession::CPacket_S2C_BUY_AREA_QUEST_HINT_RES::DTI("CPacket_S2C_BUY_AREA_QUEST_HINT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BUY_AREA_QUEST_HINT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BUY_AREA_QUEST_HINT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_BUY_SHOP_GOODS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_BUY_SHOP_GOODS_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_BUY_SHOP_GOODS_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_BUY_SHOP_GOODS_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_BUY_SHOP_GOODS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_BUY_SHOP_GOODS_RES::MyDTI nUserSession::CPacket_S2C_BUY_SHOP_GOODS_RES::DTI("CPacket_S2C_BUY_SHOP_GOODS_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_BUY_SHOP_GOODS_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_BUY_SHOP_GOODS_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CANCEL_CRAFT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CANCEL_CRAFT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CANCEL_CRAFT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CANCEL_CRAFT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CANCEL_CRAFT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CANCEL_CRAFT_RES::MyDTI nUserSession::CPacket_S2C_CANCEL_CRAFT_RES::DTI("CPacket_S2C_CANCEL_CRAFT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CANCEL_CRAFT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CANCEL_CRAFT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_NTC::DTI;
}

inline nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_NTC::MyDTI nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_NTC::DTI("CPacket_S2C_CANCEL_FRIEND_APPLICATION_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_RES::MyDTI nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_RES::DTI("CPacket_S2C_CANCEL_FRIEND_APPLICATION_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CANCEL_FRIEND_APPLICATION_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::DTI;
}

void* nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::MyDTI nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::DTI("CPacket_S2C_CANCEL_PRIORITY_QUEST_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::DTI;
}

void* nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unChangeListID) != 0) {
                if (::nPacket::Read(*pPacket, m_unGP) != 0) {
                    if (::nPacket::Read(*pPacket, m_unCAP) != 0) {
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

inline nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::MyDTI nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::DTI("CPacket_S2C_CHANGE_CAP_TO_GP_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE::MyDTI nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE::DTI("CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES::MyDTI nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES::DTI("CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_EquipItemList) != 0) {
                    if (::nPacket::Read(*pPacket, m_VisualEquipItemList) != 0) {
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

inline nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE::MyDTI nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE::DTI("CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE::MyDTI nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE::DTI("CPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_RES::MyDTI nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_RES::DTI("CPacket_S2C_CHANGE_CHARACTER_EQUIP_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES::MyDTI nUserSession::CPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES::DTI("CPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE::MyDTI nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE::DTI("CPacket_S2C_CHANGE_JOB_NOTICE", &::CPacketDataBase::DTI, 296ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_JOB_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_JOB_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_JOB_RES::DTI;
}

void* nUserSession::CPacket_S2C_CHANGE_JOB_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CHANGE_JOB_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CHANGE_JOB_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_JOB_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_JOB_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_CHANGE_JOB_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_CHANGE_JOB_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_CHANGE_JOB_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_JOB_RES::MyDTI nUserSession::CPacket_S2C_CHANGE_JOB_RES::DTI("CPacket_S2C_CHANGE_JOB_RES", &::CPacketDataBase::DTI, 408ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_CHANGE_JOB_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_CHANGE_JOB_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE::MyDTI nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE::DTI("CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES::MyDTI nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES::DTI("CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterID) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_EquipItemList) != 0) {
                    if (::nPacket::Read(*pPacket, m_VisualEquipItemList) != 0) {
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

inline nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE::MyDTI nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE::DTI("CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_RES::MyDTI nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_RES::DTI("CPacket_S2C_CHANGE_PAWN_EQUIP_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE::MyDTI nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE::DTI("CPacket_S2C_CHANGE_PAWN_JOB_NOTICE", &::CPacketDataBase::DTI, 304ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::DTI;
}

void* nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::MyDTI nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::DTI("CPacket_S2C_CHANGE_PAWN_JOB_RES", &::CPacketDataBase::DTI, 400ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_CHANGE_PAWN_JOB_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES::MyDTI nUserSession::CPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES::DTI("CPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE::MyDTI nUserSession::CPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE::DTI("CPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE::MyDTI nUserSession::CPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE::DTI("CPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES::MyDTI nUserSession::CPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES::DTI("CPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
            if (::nPacket::Read(*pPacket, m_unAddExp) != 0) {
                if (::nPacket::Read(*pPacket, m_unExtraBonusExp) != 0) {
                    if (::nPacket::Read(*pPacket, m_unTotalExp) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucType) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE::MyDTI nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE::DTI("CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::MyDTI nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::DTI("CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::MyDTI nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::DTI("CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE::MyDTI nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE::DTI("CPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_PENALTY_REVIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_PENALTY_REVIVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_PENALTY_REVIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_PENALTY_REVIVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHARACTER_PENALTY_REVIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_PENALTY_REVIVE_RES::MyDTI nUserSession::CPacket_S2C_CHARACTER_PENALTY_REVIVE_RES::DTI("CPacket_S2C_CHARACTER_PENALTY_REVIVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARACTER_PENALTY_REVIVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHARACTER_PENALTY_REVIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_POINT_REVIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_POINT_REVIVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_POINT_REVIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_POINT_REVIVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHARACTER_POINT_REVIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_POINT_REVIVE_RES::MyDTI nUserSession::CPacket_S2C_CHARACTER_POINT_REVIVE_RES::DTI("CPacket_S2C_CHARACTER_POINT_REVIVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARACTER_POINT_REVIVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHARACTER_POINT_REVIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_REVIVE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_REVIVE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_REVIVE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_REVIVE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHARACTER_REVIVE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_REVIVE_NOTICE::MyDTI nUserSession::CPacket_S2C_CHARACTER_REVIVE_NOTICE::DTI("CPacket_S2C_CHARACTER_REVIVE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARACTER_REVIVE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHARACTER_REVIVE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::DTI;
}

void* nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::MyDTI nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::DTI("CPacket_S2C_CHARACTER_SEARCH_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE::MyDTI nUserSession::CPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE::DTI("CPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_CHARGE_REVIVE_POINT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHARGE_REVIVE_POINT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHARGE_REVIVE_POINT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHARGE_REVIVE_POINT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHARGE_REVIVE_POINT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHARGE_REVIVE_POINT_RES::MyDTI nUserSession::CPacket_S2C_CHARGE_REVIVE_POINT_RES::DTI("CPacket_S2C_CHARGE_REVIVE_POINT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHARGE_REVIVE_POINT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHARGE_REVIVE_POINT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES::MyDTI nUserSession::CPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES::DTI("CPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_APPROVE_JOIN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_APPROVE_JOIN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_APPROVE_JOIN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_APPROVE_JOIN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_APPROVE_JOIN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_APPROVE_JOIN_RES::MyDTI nUserSession::CPacket_S2C_CLAN_APPROVE_JOIN_RES::DTI("CPacket_S2C_CLAN_APPROVE_JOIN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_APPROVE_JOIN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_APPROVE_JOIN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_FunctionInfo.m_ReleaseIdList) != 0) {
                if (::nPacket::Read(*pPacket, m_DungeonInfo.m_ReleaseIdList) != 0) {
                    if (::nPacket::Read(*pPacket, m_PawnExpeditionInfo.m_ucSallyStatus) != 0) {
                        if (::nPacket::Read(*pPacket, m_PawnExpeditionInfo.m_ucGoldenSallyPrice) != 0) {
                            if (::nPacket::Read(*pPacket, m_PawnExpeditionInfo.m_ucChargeSallyPrice) != 0) {
                                if (::nPacket::Read(*pPacket, m_PartnerPawnInfo.m_MyPartnerPawnList) != 0) {
                                    if (::nPacket::Read(*pPacket, m_PartnerPawnInfo.m_MemberPartnerPawnList) != 0) {
                                        if (::nPacket::Read(*pPacket, m_ConciergeInfo.m_unNpcId) != 0) {
                                            if (::nPacket::Read(*pPacket, m_ConciergeInfo.m_ClanConciergeNpcList) != 0) {
                                                if (::nPacket::Read(*pPacket, m_ShopLineupNameList) != 0) {
                                                    if (::nPacket::Read(*pPacket, m_ClanValueInfoList) != 0) {
                                                        m_bIsReceived = true;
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
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::MyDTI nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::DTI("CPacket_S2C_CLAN_BASE_GET_INFO_RES", &::CPacketDataBase::DTI, 304ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_RES::MyDTI nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_RES::DTI("CPacket_S2C_CLAN_BASE_RELEASE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC::DTI("CPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_NTC::DTI("CPacket_S2C_CLAN_CANCEL_JOIN_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_RES::MyDTI nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_RES::DTI("CPacket_S2C_CLAN_CANCEL_JOIN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_CANCEL_JOIN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_CAN_CREATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_CAN_CREATE_RES::DTI;
}

inline nUserSession::CPacket_S2C_CLAN_CAN_CREATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_CAN_CREATE_RES::MyDTI nUserSession::CPacket_S2C_CLAN_CAN_CREATE_RES::DTI("CPacket_S2C_CLAN_CAN_CREATE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_CAN_CREATE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_CAN_CREATE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::MyDTI nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::DTI("CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_CONCIERGE_UPDATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_CONCIERGE_UPDATE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_CONCIERGE_UPDATE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_CONCIERGE_UPDATE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_CONCIERGE_UPDATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_CONCIERGE_UPDATE_RES::MyDTI nUserSession::CPacket_S2C_CLAN_CONCIERGE_UPDATE_RES::DTI("CPacket_S2C_CLAN_CONCIERGE_UPDATE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_CONCIERGE_UPDATE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_CONCIERGE_UPDATE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_CREATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_CREATE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_CREATE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_CREATE_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_CLAN_CREATE_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_CLAN_CREATE_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_CLAN_CREATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_CREATE_RES::MyDTI nUserSession::CPacket_S2C_CLAN_CREATE_RES::DTI("CPacket_S2C_CLAN_CREATE_RES", &::CPacketDataBase::DTI, 320ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_CREATE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_CREATE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_EXPEL_MEMBER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_EXPEL_MEMBER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_EXPEL_MEMBER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_EXPEL_MEMBER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_EXPEL_MEMBER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_EXPEL_MEMBER_RES::MyDTI nUserSession::CPacket_S2C_CLAN_EXPEL_MEMBER_RES::DTI("CPacket_S2C_CLAN_EXPEL_MEMBER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_EXPEL_MEMBER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_EXPEL_MEMBER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::MyDTI nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::DTI("CPacket_S2C_CLAN_GET_HISTORY_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_GET_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_GET_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_GET_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_GET_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_GET_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_GET_INFO_RES::MyDTI nUserSession::CPacket_S2C_CLAN_GET_INFO_RES::DTI("CPacket_S2C_CLAN_GET_INFO_RES", &::CPacketDataBase::DTI, 288ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_CLAN_GET_INFO_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_CLAN_GET_INFO_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::MyDTI nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::DTI("CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::MyDTI nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::DTI("CPacket_S2C_CLAN_GET_MEMBER_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_GET_MEMBER_NUM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_GET_MEMBER_NUM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_GET_MEMBER_NUM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_GET_MEMBER_NUM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_GET_MEMBER_NUM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_GET_MEMBER_NUM_RES::MyDTI nUserSession::CPacket_S2C_CLAN_GET_MEMBER_NUM_RES::DTI("CPacket_S2C_CLAN_GET_MEMBER_NUM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_GET_MEMBER_NUM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_GET_MEMBER_NUM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::MyDTI nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::DTI("CPacket_S2C_CLAN_GET_MY_INFO_RES", &::CPacketDataBase::DTI, 296ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_CLAN_GET_MY_INFO_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::MyDTI nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::DTI("CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES::MyDTI nUserSession::CPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES::DTI("CPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_INVITE_ACCEPT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_INVITE_ACCEPT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_INVITE_ACCEPT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_INVITE_ACCEPT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_INVITE_ACCEPT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_INVITE_ACCEPT_RES::MyDTI nUserSession::CPacket_S2C_CLAN_INVITE_ACCEPT_RES::DTI("CPacket_S2C_CLAN_INVITE_ACCEPT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_INVITE_ACCEPT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_INVITE_ACCEPT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_INVITE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_INVITE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_INVITE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_INVITE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_INVITE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_INVITE_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_INVITE_NTC::DTI("CPacket_S2C_CLAN_INVITE_NTC", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_INVITE_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_INVITE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_INVITE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_INVITE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_INVITE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_INVITE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_INVITE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_INVITE_RES::MyDTI nUserSession::CPacket_S2C_CLAN_INVITE_RES::DTI("CPacket_S2C_CLAN_INVITE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_INVITE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_INVITE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC::DTI("CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_JOIN_MEMBER_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_JOIN_MEMBER_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_JOIN_MEMBER_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_JOIN_MEMBER_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_JOIN_MEMBER_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_JOIN_MEMBER_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_JOIN_MEMBER_NTC::DTI("CPacket_S2C_CLAN_JOIN_MEMBER_NTC", &::CPacketDataBase::DTI, 176ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_JOIN_MEMBER_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_JOIN_MEMBER_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_JOIN_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_JOIN_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_JOIN_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_JOIN_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_JOIN_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_JOIN_NOTICE::MyDTI nUserSession::CPacket_S2C_CLAN_JOIN_NOTICE::DTI("CPacket_S2C_CLAN_JOIN_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_JOIN_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_JOIN_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC::DTI("CPacket_S2C_CLAN_JOIN_SELF_NTC", &::CPacketDataBase::DTI, 472ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_JOIN_SELF_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_NTC::DTI("CPacket_S2C_CLAN_LEAVE_MEMBER_NTC", &::CPacketDataBase::DTI, 128ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_RES::MyDTI nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_RES::DTI("CPacket_S2C_CLAN_LEAVE_MEMBER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_LEAVE_MEMBER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_LEVEL_UP_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_LEVEL_UP_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_LEVEL_UP_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_LEVEL_UP_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_LEVEL_UP_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_LEVEL_UP_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_LEVEL_UP_NTC::DTI("CPacket_S2C_CLAN_LEVEL_UP_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_LEVEL_UP_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_LEVEL_UP_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC::DTI("CPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC", &::CPacketDataBase::DTI, 176ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_RES::MyDTI nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_RES::DTI("CPacket_S2C_CLAN_NEGOTIATE_MASTER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_NEGOTIATE_MASTER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES::MyDTI nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES::DTI("CPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES", &::CPacketDataBase::DTI, 232ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES::MyDTI nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES::DTI("CPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_POINT_ADD_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_POINT_ADD_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_POINT_ADD_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_POINT_ADD_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_POINT_ADD_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_POINT_ADD_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_POINT_ADD_NTC::DTI("CPacket_S2C_CLAN_POINT_ADD_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_POINT_ADD_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_POINT_ADD_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_QUEST_CLEAR_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_QUEST_CLEAR_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_QUEST_CLEAR_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_QUEST_CLEAR_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_QUEST_CLEAR_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_QUEST_CLEAR_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_QUEST_CLEAR_NTC::DTI("CPacket_S2C_CLAN_QUEST_CLEAR_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_QUEST_CLEAR_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_QUEST_CLEAR_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_NTC::DTI("CPacket_S2C_CLAN_REGISTER_JOIN_NTC", &::CPacketDataBase::DTI, 128ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_RES::MyDTI nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_RES::DTI("CPacket_S2C_CLAN_REGISTER_JOIN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_REGISTER_JOIN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::DTI("CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SEARCH_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SEARCH_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_SEARCH_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_SEARCH_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_SEARCH_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SEARCH_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SEARCH_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SEARCH_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SEARCH_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SEARCH_RES::DTI("CPacket_S2C_CLAN_SEARCH_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SEARCH_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SEARCH_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SETTING_UPDATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SETTING_UPDATE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SETTING_UPDATE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SETTING_UPDATE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SETTING_UPDATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SETTING_UPDATE_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SETTING_UPDATE_RES::DTI("CPacket_S2C_CLAN_SETTING_UPDATE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SETTING_UPDATE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SETTING_UPDATE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unClanID) != 0) {
            if (::nPacket::Read(*pPacket, m_unCharacterID) != 0) {
                if (::nPacket::Read(*pPacket, m_unRank) != 0) {
                    if (::nPacket::Read(*pPacket, m_unPermission) != 0) {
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

inline nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC::DTI("CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_RES::DTI("CPacket_S2C_CLAN_SET_MEMBER_RANK_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SET_MEMBER_RANK_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES::DTI("CPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES::DTI("CPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_FunctionList) != 0) {
            if (::nPacket::Read(*pPacket, m_BuffList) != 0) {
                if (::nPacket::Read(*pPacket, m_ConciergeList) != 0) {
                    if (::nPacket::Read(*pPacket, m_BuyerName.m_wstrFirstName) != 0) {
                        if (::nPacket::Read(*pPacket, m_BuyerName.m_wstrLastName) != 0) {
                            if (::nPacket::Read(*pPacket, m_unClanPoint) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC::DTI("CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC", &::CPacketDataBase::DTI, 144ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_BuffItemList) != 0) {
                if (::nPacket::Read(*pPacket, m_unClanPoint) != 0) {
                    if (::nPacket::Read(*pPacket, m_ShopInfo.m_unClanPoint) != 0) {
                        if (::nPacket::Read(*pPacket, m_ShopInfo.m_CurrentFunctionList) != 0) {
                            if (::nPacket::Read(*pPacket, m_ShopInfo.m_CurrentBuffList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::DTI("CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES", &::CPacketDataBase::DTI, 144ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_FunctionItemList) != 0) {
                if (::nPacket::Read(*pPacket, m_unClanPoint) != 0) {
                    if (::nPacket::Read(*pPacket, m_ShopInfo.m_unClanPoint) != 0) {
                        if (::nPacket::Read(*pPacket, m_ShopInfo.m_CurrentFunctionList) != 0) {
                            if (::nPacket::Read(*pPacket, m_ShopInfo.m_CurrentBuffList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::MyDTI nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::DTI("CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES", &::CPacketDataBase::DTI, 144ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_UPDATE_COMMON_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_UPDATE_COMMON_NTC::DTI;
}

inline nUserSession::CPacket_S2C_CLAN_UPDATE_COMMON_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_UPDATE_COMMON_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_UPDATE_COMMON_NTC::DTI("CPacket_S2C_CLAN_UPDATE_COMMON_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_UPDATE_COMMON_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_UPDATE_COMMON_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_UPDATE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_UPDATE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_UPDATE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_UPDATE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_UPDATE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_UPDATE_NTC::MyDTI nUserSession::CPacket_S2C_CLAN_UPDATE_NTC::DTI("CPacket_S2C_CLAN_UPDATE_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_UPDATE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_UPDATE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CLAN_UPDATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLAN_UPDATE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLAN_UPDATE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLAN_UPDATE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CLAN_UPDATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLAN_UPDATE_RES::MyDTI nUserSession::CPacket_S2C_CLAN_UPDATE_RES::DTI("CPacket_S2C_CLAN_UPDATE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLAN_UPDATE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CLAN_UPDATE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES::ReadPacket(CPacket* pPacket) {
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

inline nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES::MyDTI nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES::DTI("CPacket_S2C_CLIENT_CHALLENGE_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CLIENT_CHALLENGE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_COG_GET_ID_RES::getDTI() const {
    return nUserSession::CPacket_S2C_COG_GET_ID_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_COG_GET_ID_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_COG_GET_ID_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_COG_GET_ID_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_COG_GET_ID_RES::MyDTI nUserSession::CPacket_S2C_COG_GET_ID_RES::DTI("CPacket_S2C_COG_GET_ID_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_COG_GET_ID_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_COG_GET_ID_RES;
}

const MtDTI& nUserSession::CPacket_S2C_COG_GET_SESSION_KEY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_COG_GET_SESSION_KEY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_COG_GET_SESSION_KEY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_COG_GET_SESSION_KEY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_COG_GET_SESSION_KEY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_COG_GET_SESSION_KEY_RES::MyDTI nUserSession::CPacket_S2C_COG_GET_SESSION_KEY_RES::DTI("CPacket_S2C_COG_GET_SESSION_KEY_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_COG_GET_SESSION_KEY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_COG_GET_SESSION_KEY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES::MyDTI nUserSession::CPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES::DTI("CPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_COG_LOGIN_SKIP_FLAG_RES::getDTI() const {
    return nUserSession::CPacket_S2C_COG_LOGIN_SKIP_FLAG_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_COG_LOGIN_SKIP_FLAG_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_COG_LOGIN_SKIP_FLAG_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_COG_LOGIN_SKIP_FLAG_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_COG_LOGIN_SKIP_FLAG_RES::MyDTI nUserSession::CPacket_S2C_COG_LOGIN_SKIP_FLAG_RES::DTI("CPacket_S2C_COG_LOGIN_SKIP_FLAG_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_COG_LOGIN_SKIP_FLAG_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_COG_LOGIN_SKIP_FLAG_RES;
}

const MtDTI& nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES::MyDTI nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES::DTI("CPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC::MyDTI nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC::DTI("CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CONSUME_STORAGE_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CONSUME_STORAGE_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CONSUME_STORAGE_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CONSUME_STORAGE_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CONSUME_STORAGE_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CONSUME_STORAGE_ITEM_RES::MyDTI nUserSession::CPacket_S2C_CONSUME_STORAGE_ITEM_RES::DTI("CPacket_S2C_CONSUME_STORAGE_ITEM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CONSUME_STORAGE_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CONSUME_STORAGE_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_unAddExp) != 0) {
                if (::nPacket::Read(*pPacket, m_unExtraBonusExp) != 0) {
                    if (::nPacket::Read(*pPacket, m_unTotalExp) != 0) {
                        if (::nPacket::Read(*pPacket, m_unCraftRankLimit) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE::MyDTI nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE::DTI("CPacket_S2C_CRAFT_EXP_UP_NOTICE", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CRAFT_EXP_UP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_unCraftRank) != 0) {
                if (::nPacket::Read(*pPacket, m_unAddCraftPoint) != 0) {
                    if (::nPacket::Read(*pPacket, m_unTotalCraftPoint) != 0) {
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

inline nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE::MyDTI nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE::DTI("CPacket_S2C_CRAFT_RANK_UP_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CRAFT_RANK_UP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::DTI;
}

void* nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::MyDTI nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::DTI("CPacket_S2C_CRAFT_SKILL_ANALYZE_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_unSkillType) != 0) {
                    if (::nPacket::Read(*pPacket, m_unSkillLevel) != 0) {
                        if (::nPacket::Read(*pPacket, m_unUseCraftPoint) != 0) {
                            if (::nPacket::Read(*pPacket, m_unRemainCraftPoint) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES::MyDTI nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES::DTI("CPacket_S2C_CRAFT_SKILL_UP_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CRAFT_SKILL_UP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CRAFT_TIME_SAVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CRAFT_TIME_SAVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CRAFT_TIME_SAVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CRAFT_TIME_SAVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CRAFT_TIME_SAVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CRAFT_TIME_SAVE_RES::MyDTI nUserSession::CPacket_S2C_CRAFT_TIME_SAVE_RES::DTI("CPacket_S2C_CRAFT_TIME_SAVE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CRAFT_TIME_SAVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CRAFT_TIME_SAVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CREATE_MYPAWN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CREATE_MYPAWN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CREATE_MYPAWN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CREATE_MYPAWN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CREATE_MYPAWN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CREATE_MYPAWN_RES::MyDTI nUserSession::CPacket_S2C_CREATE_MYPAWN_RES::DTI("CPacket_S2C_CREATE_MYPAWN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CREATE_MYPAWN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CREATE_MYPAWN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CRITICAL_ERROR_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CRITICAL_ERROR_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CRITICAL_ERROR_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CRITICAL_ERROR_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CRITICAL_ERROR_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CRITICAL_ERROR_NOTICE::MyDTI nUserSession::CPacket_S2C_CRITICAL_ERROR_NOTICE::DTI("CPacket_S2C_CRITICAL_ERROR_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CRITICAL_ERROR_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CRITICAL_ERROR_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CUSTOM_SKILL_SET_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_CUSTOM_SKILL_SET_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CUSTOM_SKILL_SET_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CUSTOM_SKILL_SET_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CUSTOM_SKILL_SET_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CUSTOM_SKILL_SET_NTC::MyDTI nUserSession::CPacket_S2C_CUSTOM_SKILL_SET_NTC::DTI("CPacket_S2C_CUSTOM_SKILL_SET_NTC", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CUSTOM_SKILL_SET_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CUSTOM_SKILL_SET_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::MyDTI nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::DTI("CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CYCLE_CONTENTS_END_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CYCLE_CONTENTS_END_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CYCLE_CONTENTS_END_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_END_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CYCLE_CONTENTS_END_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CYCLE_CONTENTS_END_NOTICE::MyDTI nUserSession::CPacket_S2C_CYCLE_CONTENTS_END_NOTICE::DTI("CPacket_S2C_CYCLE_CONTENTS_END_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CYCLE_CONTENTS_END_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_END_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::MyDTI nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::DTI("CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE", &::CPacketDataBase::DTI, 304ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES::MyDTI nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES::DTI("CPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES;
}

const MtDTI& nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES::getDTI() const {
    return nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES::MyDTI nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES::DTI("CPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_ADD_JOB_ORDER_PROGRESS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_ADD_JOB_ORDER_PROGRESS_RES::DTI;
}

inline nUserSession::CPacket_S2C_DEBUG_ADD_JOB_ORDER_PROGRESS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_ADD_JOB_ORDER_PROGRESS_RES::MyDTI nUserSession::CPacket_S2C_DEBUG_ADD_JOB_ORDER_PROGRESS_RES::DTI("CPacket_S2C_DEBUG_ADD_JOB_ORDER_PROGRESS_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_ADD_JOB_ORDER_PROGRESS_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_ADD_JOB_ORDER_PROGRESS_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_COMMAND_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_COMMAND_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DEBUG_COMMAND_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DEBUG_COMMAND_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DEBUG_COMMAND_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_COMMAND_RES::MyDTI nUserSession::CPacket_S2C_DEBUG_COMMAND_RES::DTI("CPacket_S2C_DEBUG_COMMAND_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_COMMAND_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_COMMAND_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES::MyDTI nUserSession::CPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES::DTI("CPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES::MyDTI nUserSession::CPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES::DTI("CPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::DTI;
}

void* nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::MyDTI nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::DTI("CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_GET_QUEST_FLAG_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::DTI;
}

void* nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::MyDTI nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::DTI("CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_NOTICE::DTI;
}

inline nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_NOTICE::MyDTI nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_NOTICE::DTI("CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_NOTICE", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES::MyDTI nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES::DTI("CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_QUEST_COMPLETE_NUM_CHANGE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_QUEST_COMPLETE_NUM_CHANGE_NOTICE::DTI;
}

inline nUserSession::CPacket_S2C_DEBUG_QUEST_COMPLETE_NUM_CHANGE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_QUEST_COMPLETE_NUM_CHANGE_NOTICE::MyDTI nUserSession::CPacket_S2C_DEBUG_QUEST_COMPLETE_NUM_CHANGE_NOTICE::DTI("CPacket_S2C_DEBUG_QUEST_COMPLETE_NUM_CHANGE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_QUEST_COMPLETE_NUM_CHANGE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_QUEST_COMPLETE_NUM_CHANGE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_ALL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_ALL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_ALL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_ALL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_ALL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_ALL_RES::MyDTI nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_ALL_RES::DTI("CPacket_S2C_DEBUG_QUEST_RESET_ALL_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_ALL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_ALL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_RES::MyDTI nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_RES::DTI("CPacket_S2C_DEBUG_QUEST_RESET_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_QUEST_RESET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DEBUG_SET_QUEST_FLAG_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DEBUG_SET_QUEST_FLAG_RES::DTI;
}

inline nUserSession::CPacket_S2C_DEBUG_SET_QUEST_FLAG_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DEBUG_SET_QUEST_FLAG_RES::MyDTI nUserSession::CPacket_S2C_DEBUG_SET_QUEST_FLAG_RES::DTI("CPacket_S2C_DEBUG_SET_QUEST_FLAG_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DEBUG_SET_QUEST_FLAG_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DEBUG_SET_QUEST_FLAG_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::MyDTI nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::DTI("CPacket_S2C_DECIDE_CHARACTER_ID_RES", &::CPacketDataBase::DTI, 1768ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_DECIDE_CHARACTER_ID_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::MyDTI nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::DTI("CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_RES::MyDTI nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_RES::DTI("CPacket_S2C_DECIDE_DELIVERY_ITEM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DELETE_FAVORITE_PAWN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DELETE_FAVORITE_PAWN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DELETE_FAVORITE_PAWN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DELETE_FAVORITE_PAWN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DELETE_FAVORITE_PAWN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DELETE_FAVORITE_PAWN_RES::MyDTI nUserSession::CPacket_S2C_DELETE_FAVORITE_PAWN_RES::DTI("CPacket_S2C_DELETE_FAVORITE_PAWN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DELETE_FAVORITE_PAWN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DELETE_FAVORITE_PAWN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DELETE_MYPAWN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DELETE_MYPAWN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DELETE_MYPAWN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DELETE_MYPAWN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DELETE_MYPAWN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DELETE_MYPAWN_RES::MyDTI nUserSession::CPacket_S2C_DELETE_MYPAWN_RES::DTI("CPacket_S2C_DELETE_MYPAWN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DELETE_MYPAWN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DELETE_MYPAWN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DELIVER_ITEM_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_DELIVER_ITEM_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DELIVER_ITEM_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DELIVER_ITEM_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DELIVER_ITEM_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DELIVER_ITEM_NOTICE::MyDTI nUserSession::CPacket_S2C_DELIVER_ITEM_NOTICE::DTI("CPacket_S2C_DELIVER_ITEM_NOTICE", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DELIVER_ITEM_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_DELIVER_ITEM_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_DELIVER_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DELIVER_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DELIVER_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DELIVER_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DELIVER_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DELIVER_ITEM_RES::MyDTI nUserSession::CPacket_S2C_DELIVER_ITEM_RES::DTI("CPacket_S2C_DELIVER_ITEM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DELIVER_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_DELIVER_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DLC_GET_BOUGHT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DLC_GET_BOUGHT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DLC_GET_BOUGHT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DLC_GET_BOUGHT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DLC_GET_BOUGHT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DLC_GET_BOUGHT_RES::MyDTI nUserSession::CPacket_S2C_DLC_GET_BOUGHT_RES::DTI("CPacket_S2C_DLC_GET_BOUGHT_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DLC_GET_BOUGHT_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_DLC_GET_BOUGHT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DLC_GET_HISTORY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DLC_GET_HISTORY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DLC_GET_HISTORY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DLC_GET_HISTORY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DLC_GET_HISTORY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DLC_GET_HISTORY_RES::MyDTI nUserSession::CPacket_S2C_DLC_GET_HISTORY_RES::DTI("CPacket_S2C_DLC_GET_HISTORY_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DLC_GET_HISTORY_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_DLC_GET_HISTORY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_DLC_USE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_DLC_USE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_DLC_USE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_DLC_USE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_DLC_USE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_DLC_USE_RES::MyDTI nUserSession::CPacket_S2C_DLC_USE_RES::DTI("CPacket_S2C_DLC_USE_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_DLC_USE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_DLC_USE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_EJECTION_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_EJECTION_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_EJECTION_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_EJECTION_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_EJECTION_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EJECTION_NTC::MyDTI nUserSession::CPacket_S2C_EJECTION_NTC::DTI("CPacket_S2C_EJECTION_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EJECTION_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_EJECTION_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    if (::nPacket::Read(*pPacket, m_info.m_ulLv) != 0) {
                        if (::nPacket::Read(*pPacket, m_info.m_ulLvBand) != 0) {
                            if (::nPacket::Read(*pPacket, m_info.m_ulThinkID) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE::MyDTI nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE::DTI("CPacket_S2C_ENCOUNTER_PAWN_NOTICE", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::DTI;
}

void* nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::MyDTI nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::DTI("CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    if (::nPacket::Read(*pPacket, m_unSetId) != 0) {
                        if (::nPacket::Read(*pPacket, m_unRegionNo) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC::MyDTI nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC::DTI("CPacket_S2C_ENEMY_BREAK_REGION_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENEMY_BREAK_REGION_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_ENEMY_DIE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_ENEMY_DIE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENEMY_DIE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENEMY_DIE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENEMY_DIE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENEMY_DIE_NTC::MyDTI nUserSession::CPacket_S2C_ENEMY_DIE_NTC::DTI("CPacket_S2C_ENEMY_DIE_NTC", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENEMY_DIE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENEMY_DIE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_ENEMY_GROUP_DESTROY_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_ENEMY_GROUP_DESTROY_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENEMY_GROUP_DESTROY_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENEMY_GROUP_DESTROY_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENEMY_GROUP_DESTROY_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENEMY_GROUP_DESTROY_NTC::MyDTI nUserSession::CPacket_S2C_ENEMY_GROUP_DESTROY_NTC::DTI("CPacket_S2C_ENEMY_GROUP_DESTROY_NTC", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENEMY_GROUP_DESTROY_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENEMY_GROUP_DESTROY_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_ENEMY_GROUP_RESET_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENEMY_GROUP_RESET_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENEMY_GROUP_RESET_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENEMY_GROUP_RESET_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENEMY_GROUP_RESET_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENEMY_GROUP_RESET_NOTICE::MyDTI nUserSession::CPacket_S2C_ENEMY_GROUP_RESET_NOTICE::DTI("CPacket_S2C_ENEMY_GROUP_RESET_NOTICE", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENEMY_GROUP_RESET_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENEMY_GROUP_RESET_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_ENEMY_KILL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENEMY_KILL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENEMY_KILL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENEMY_KILL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENEMY_KILL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENEMY_KILL_RES::MyDTI nUserSession::CPacket_S2C_ENEMY_KILL_RES::DTI("CPacket_S2C_ENEMY_KILL_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENEMY_KILL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENEMY_KILL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE::MyDTI nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE::DTI("CPacket_S2C_ENEMY_REPOP_NOTICE", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENEMY_REPOP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC::MyDTI nUserSession::CPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC::DTI("CPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE::MyDTI nUserSession::CPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE::DTI("CPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE", &::CPacketDataBase::DTI, 144ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_READY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_READY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE::MyDTI nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE::DTI("CPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_EQUIP_BIND_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_EQUIP_BIND_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_EQUIP_BIND_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_EQUIP_BIND_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_EQUIP_BIND_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EQUIP_BIND_NOTICE::MyDTI nUserSession::CPacket_S2C_EQUIP_BIND_NOTICE::DTI("CPacket_S2C_EQUIP_BIND_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EQUIP_BIND_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_EQUIP_BIND_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_CATEGORY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_CATEGORY_LIST_RES::DTI;
}

inline nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_CATEGORY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_CATEGORY_LIST_RES::MyDTI nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_CATEGORY_LIST_RES::DTI("CPacket_S2C_EVENT_ACHIEVEMENT_CATEGORY_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_CATEGORY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_CATEGORY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_LIST_RES::DTI;
}

inline nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_LIST_RES::MyDTI nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_LIST_RES::DTI("CPacket_S2C_EVENT_ACHIEVEMENT_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_EVENT_ACHIEVEMENT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_EVENT_CODE_INPUT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_EVENT_CODE_INPUT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_EVENT_CODE_INPUT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_EVENT_CODE_INPUT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_EVENT_CODE_INPUT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EVENT_CODE_INPUT_RES::MyDTI nUserSession::CPacket_S2C_EVENT_CODE_INPUT_RES::DTI("CPacket_S2C_EVENT_CODE_INPUT_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EVENT_CODE_INPUT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_EVENT_CODE_INPUT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::DTI;
}

void* nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::MyDTI nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::DTI("CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unStageId) != 0) {
                if (::nPacket::Read(*pPacket, m_Value.m_ulKey) != 0) {
                    if (::nPacket::Read(*pPacket, m_Value.m_ulValue) != 0) {
                        if (::nPacket::Read(*pPacket, m_ulValueOld) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES::MyDTI nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES::DTI("CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_EXTEND_EQUIP_SLOT_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_EXTEND_EQUIP_SLOT_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_EXTEND_EQUIP_SLOT_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_EXTEND_EQUIP_SLOT_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_EXTEND_EQUIP_SLOT_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EXTEND_EQUIP_SLOT_NTC::MyDTI nUserSession::CPacket_S2C_EXTEND_EQUIP_SLOT_NTC::DTI("CPacket_S2C_EXTEND_EQUIP_SLOT_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EXTEND_EQUIP_SLOT_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_EXTEND_EQUIP_SLOT_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_EXTEND_ITEM_SLOT_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_EXTEND_ITEM_SLOT_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_EXTEND_ITEM_SLOT_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_EXTEND_ITEM_SLOT_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_EXTEND_ITEM_SLOT_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EXTEND_ITEM_SLOT_NTC::MyDTI nUserSession::CPacket_S2C_EXTEND_ITEM_SLOT_NTC::DTI("CPacket_S2C_EXTEND_ITEM_SLOT_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EXTEND_ITEM_SLOT_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_EXTEND_ITEM_SLOT_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC::MyDTI nUserSession::CPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC::DTI("CPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC::MyDTI nUserSession::CPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC::DTI("CPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_FAVORITE_WARP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_FAVORITE_WARP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FAVORITE_WARP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FAVORITE_WARP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_FAVORITE_WARP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FAVORITE_WARP_RES::MyDTI nUserSession::CPacket_S2C_FAVORITE_WARP_RES::DTI("CPacket_S2C_FAVORITE_WARP_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FAVORITE_WARP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_FAVORITE_WARP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_FINISH_CRAFT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_FINISH_CRAFT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FINISH_CRAFT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FINISH_CRAFT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_FINISH_CRAFT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FINISH_CRAFT_NOTICE::MyDTI nUserSession::CPacket_S2C_FINISH_CRAFT_NOTICE::DTI("CPacket_S2C_FINISH_CRAFT_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FINISH_CRAFT_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_FINISH_CRAFT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_NOTICE::MyDTI nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_NOTICE::DTI("CPacket_S2C_FINISH_DEATH_PENALTY_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE::MyDTI nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE::DTI("CPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_FINISH_LANTERN_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_FINISH_LANTERN_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FINISH_LANTERN_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FINISH_LANTERN_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_FINISH_LANTERN_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FINISH_LANTERN_NOTICE::MyDTI nUserSession::CPacket_S2C_FINISH_LANTERN_NOTICE::DTI("CPacket_S2C_FINISH_LANTERN_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FINISH_LANTERN_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_FINISH_LANTERN_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_FINISH_LANTERN_OTHER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_FINISH_LANTERN_OTHER_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FINISH_LANTERN_OTHER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FINISH_LANTERN_OTHER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_FINISH_LANTERN_OTHER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FINISH_LANTERN_OTHER_NOTICE::MyDTI nUserSession::CPacket_S2C_FINISH_LANTERN_OTHER_NOTICE::DTI("CPacket_S2C_FINISH_LANTERN_OTHER_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FINISH_LANTERN_OTHER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_FINISH_LANTERN_OTHER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::MyDTI nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::DTI("CPacket_S2C_FORT_DEFENSE_NOTICE", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE::MyDTI nUserSession::CPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE::DTI("CPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE", &::CPacketDataBase::DTI, 168ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::MyDTI nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::DTI("CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_FURNITURE_LAYOUT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_FURNITURE_LAYOUT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FURNITURE_LAYOUT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FURNITURE_LAYOUT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_FURNITURE_LAYOUT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FURNITURE_LAYOUT_RES::MyDTI nUserSession::CPacket_S2C_FURNITURE_LAYOUT_RES::DTI("CPacket_S2C_FURNITURE_LAYOUT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FURNITURE_LAYOUT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_FURNITURE_LAYOUT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_FurnitureList) != 0) {
                if (::nPacket::Read(*pPacket, m_MyRoomOption.m_BgmAcquirementNoList) != 0) {
                    if (::nPacket::Read(*pPacket, m_MyRoomOption.m_unBgmAcquirementNo) != 0) {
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

inline nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES::MyDTI nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES::DTI("CPacket_S2C_FURNITURE_LIST_GET_RES", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_FURNITURE_LIST_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GACHA_BUY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GACHA_BUY_RES::DTI;
}

void* nUserSession::CPacket_S2C_GACHA_BUY_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GACHA_BUY_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GACHA_BUY_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GACHA_BUY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GACHA_BUY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GACHA_BUY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GACHA_BUY_RES::MyDTI nUserSession::CPacket_S2C_GACHA_BUY_RES::DTI("CPacket_S2C_GACHA_BUY_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GACHA_BUY_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GACHA_BUY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GACHA_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GACHA_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GACHA_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GACHA_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GACHA_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GACHA_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GACHA_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GACHA_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GACHA_LIST_RES::MyDTI nUserSession::CPacket_S2C_GACHA_LIST_RES::DTI("CPacket_S2C_GACHA_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GACHA_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GACHA_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterId) != 0) {
            if (::nPacket::Read(*pPacket, m_unHpMaxGain) != 0) {
                if (::nPacket::Read(*pPacket, m_unStaminaMaxGain) != 0) {
                    if (::nPacket::Read(*pPacket, m_unAttackGain) != 0) {
                        if (::nPacket::Read(*pPacket, m_unDefenseGain) != 0) {
                            if (::nPacket::Read(*pPacket, m_unMagicAttackGain) != 0) {
                                if (::nPacket::Read(*pPacket, m_unMagicDefenseGain) != 0) {
                                    m_bIsReceived = true;
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC::MyDTI nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC::DTI("CPacket_S2C_GAIN_CHARACTER_PARAM_NTC", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GAIN_CHARACTER_PARAM_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnId) != 0) {
            if (::nPacket::Read(*pPacket, m_unHpMaxGain) != 0) {
                if (::nPacket::Read(*pPacket, m_unStaminaMaxGain) != 0) {
                    if (::nPacket::Read(*pPacket, m_unAttackGain) != 0) {
                        if (::nPacket::Read(*pPacket, m_unDefenseGain) != 0) {
                            if (::nPacket::Read(*pPacket, m_unMagicAttackGain) != 0) {
                                if (::nPacket::Read(*pPacket, m_unMagicDefenseGain) != 0) {
                                    m_bIsReceived = true;
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC::MyDTI nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC::DTI("CPacket_S2C_GAIN_PAWN_PARAM_NTC", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GAIN_PAWN_PARAM_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::MyDTI nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::DTI("CPacket_S2C_GAME_SERVER_CERT_NOTICE", &::CPacketDataBase::DTI, 312ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GAME_SERVER_CERT_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GAME_TIME_BASEINFO_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GAME_TIME_BASEINFO_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GAME_TIME_BASEINFO_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GAME_TIME_BASEINFO_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GAME_TIME_BASEINFO_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GAME_TIME_BASEINFO_NTC::MyDTI nUserSession::CPacket_S2C_GAME_TIME_BASEINFO_NTC::DTI("CPacket_S2C_GAME_TIME_BASEINFO_NTC", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GAME_TIME_BASEINFO_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GAME_TIME_BASEINFO_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::MyDTI nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::DTI("CPacket_S2C_GAME_TIME_GET_BASEINFO_RES", &::CPacketDataBase::DTI, 184ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GAME_TIME_GET_BASEINFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_GatheringLayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_GatheringLayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_GatheringLayoutId.m_unGroupID) != 0) {
                    if (::nPacket::Read(*pPacket, m_unGatheringPosId) != 0) {
                        if (::nPacket::Read(*pPacket, m_EnemyLayoutId.m_unStageID) != 0) {
                            if (::nPacket::Read(*pPacket, m_EnemyLayoutId.m_ucLayerNo) != 0) {
                                if (::nPacket::Read(*pPacket, m_EnemyLayoutId.m_unGroupID) != 0) {
                                    if (::nPacket::Read(*pPacket, m_unEnemyPosId) != 0) {
                                        m_bIsReceived = true;
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE::MyDTI nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE::DTI("CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::MyDTI nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::DTI("CPacket_S2C_GET_ABILITY_COST_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ABILITY_COST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_ABILITY_COST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::DTI("CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::DTI("CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::DTI("CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::DTI("CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_LastElement.m_unElementID) != 0) {
                if (::nPacket::Read(*pPacket, m_LastElement.m_unParamType) != 0) {
                    if (::nPacket::Read(*pPacket, m_LastElement.m_unParamID) != 0) {
                        if (::nPacket::Read(*pPacket, m_LastElement.m_unParamValue) != 0) {
                            if (::nPacket::Read(*pPacket, m_LastElement.m_unRequireOrb) != 0) {
                                if (::nPacket::Read(*pPacket, m_LastElement.m_unIconNo) != 0) {
                                    if (::nPacket::Read(*pPacket, m_TrunkElementList) != 0) {
                                        if (::nPacket::Read(*pPacket, m_ElementGroupList) != 0) {
                                            m_bIsReceived = true;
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
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES::DTI("CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES", &::CPacketDataBase::DTI, 120ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE::MyDTI nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE::DTI("CPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE", &::CPacketDataBase::DTI, 864ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::MyDTI nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::DTI("CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES", &::CPacketDataBase::DTI, 872ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_BASE_INFO_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_BASE_INFO_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AREA_BASE_INFO_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AREA_BASE_INFO_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_AREA_BASE_INFO_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_BASE_INFO_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_BASE_INFO_LIST_RES::DTI("CPacket_S2C_GET_AREA_BASE_INFO_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_BASE_INFO_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_BASE_INFO_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::DTI("CPacket_S2C_GET_AREA_BONUS_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::DTI("CPacket_S2C_GET_AREA_INFO_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unAreaId) != 0) {
                if (::nPacket::Read(*pPacket, m_unRank) != 0) {
                    if (::nPacket::Read(*pPacket, m_unPoint) != 0) {
                        if (::nPacket::Read(*pPacket, m_unWeekPoint) != 0) {
                            if (::nPacket::Read(*pPacket, m_unLastWeekPoint) != 0) {
                                if (::nPacket::Read(*pPacket, m_unToNextPoint) != 0) {
                                    if (::nPacket::Read(*pPacket, m_ReleaseList) != 0) {
                                        if (::nPacket::Read(*pPacket, m_bCanReciveSupply) != 0) {
                                            if (::nPacket::Read(*pPacket, m_bCanRankUp) != 0) {
                                                if (::nPacket::Read(*pPacket, m_SupplyItemInfoList) != 0) {
                                                    if (::nPacket::Read(*pPacket, m_AreaRankUpQuestInfoList) != 0) {
                                                        m_bIsReceived = true;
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
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::DTI("CPacket_S2C_GET_AREA_MASTER_INFO_RES", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_POINT_DEBUG_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_POINT_DEBUG_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AREA_POINT_DEBUG_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AREA_POINT_DEBUG_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_AREA_POINT_DEBUG_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_POINT_DEBUG_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_POINT_DEBUG_RES::DTI("CPacket_S2C_GET_AREA_POINT_DEBUG_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_POINT_DEBUG_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_POINT_DEBUG_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::DTI("CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_RELEASE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_RELEASE_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AREA_RELEASE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AREA_RELEASE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_AREA_RELEASE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_RELEASE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_RELEASE_LIST_RES::DTI("CPacket_S2C_GET_AREA_RELEASE_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_RELEASE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_RELEASE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_REWARD_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_REWARD_INFO_RES::DTI;
}

inline nUserSession::CPacket_S2C_GET_AREA_REWARD_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_REWARD_INFO_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_REWARD_INFO_RES::DTI("CPacket_S2C_GET_AREA_REWARD_INFO_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_REWARD_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_REWARD_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::DTI("CPacket_S2C_GET_AREA_SUPPLY_INFO_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_SUPPLY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_SUPPLY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AREA_SUPPLY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AREA_SUPPLY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_AREA_SUPPLY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_SUPPLY_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_SUPPLY_RES::DTI("CPacket_S2C_GET_AREA_SUPPLY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_SUPPLY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_SUPPLY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::DTI("CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ARISEN_PROFILE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ARISEN_PROFILE_RES::DTI;
}

inline nUserSession::CPacket_S2C_GET_ARISEN_PROFILE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ARISEN_PROFILE_RES::MyDTI nUserSession::CPacket_S2C_GET_ARISEN_PROFILE_RES::DTI("CPacket_S2C_GET_ARISEN_PROFILE_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ARISEN_PROFILE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_ARISEN_PROFILE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::DTI("CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_BLACK_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_BLACK_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_BLACK_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_BLACK_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_BLACK_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_BLACK_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_BLACK_LIST_RES::DTI("CPacket_S2C_GET_BLACK_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_BLACK_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_BLACK_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES::MyDTI nUserSession::CPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES::DTI("CPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CAP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CAP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CAP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CAP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CAP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CAP_RES::MyDTI nUserSession::CPacket_S2C_GET_CAP_RES::DTI("CPacket_S2C_GET_CAP_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CAP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_CAP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::DTI("CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC::MyDTI nUserSession::CPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC::DTI("CPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC::MyDTI nUserSession::CPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC::DTI("CPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC", &::CPacketDataBase::DTI, 536ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES::MyDTI nUserSession::CPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES::DTI("CPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES", &::CPacketDataBase::DTI, 1048ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unResult) != 0) {
            if (::nPacket::Read(*pPacket, m_CharacterEquipList) != 0) {
                if (::nPacket::Read(*pPacket, m_EquipJobItemList) != 0) {
                    if (::nPacket::Read(*pPacket, m_PawnEquipItemList) != 0) {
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

inline nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES::DTI("CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES", &::CPacketDataBase::DTI, 120ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC::MyDTI nUserSession::CPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC::DTI("CPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC::MyDTI nUserSession::CPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC::DTI("CPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::MyDTI nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::DTI("CPacket_S2C_GET_CHARACTER_PROFILE_RES", &::CPacketDataBase::DTI, 472ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_CHARACTER_PROFILE_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJobID) != 0) {
                if (::nPacket::Read(*pPacket, m_NormalSkillList) != 0) {
                    if (::nPacket::Read(*pPacket, m_SetCustomSkillList) != 0) {
                        if (::nPacket::Read(*pPacket, m_SetAbilityList) != 0) {
                            if (::nPacket::Read(*pPacket, m_unAbilityCostMax) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC::MyDTI nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC::DTI("CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC", &::CPacketDataBase::DTI, 128ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC::MyDTI nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC::DTI("CPacket_S2C_GET_CHARACTER_STATUS_NTC", &::CPacketDataBase::DTI, 448ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CHARACTER_STATUS_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CHEAT_INFO_REQ::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CHEAT_INFO_REQ::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CHEAT_INFO_REQ::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CHEAT_INFO_REQ::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CHEAT_INFO_REQ::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CHEAT_INFO_REQ::MyDTI nUserSession::CPacket_S2C_GET_CHEAT_INFO_REQ::DTI("CPacket_S2C_GET_CHEAT_INFO_REQ", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CHEAT_INFO_REQ::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_CHEAT_INFO_REQ;
}

const MtDTI& nUserSession::CPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES::DTI("CPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucCategory) != 0) {
                if (::nPacket::Read(*pPacket, m_RecipeList) != 0) {
                    if (::nPacket::Read(*pPacket, m_UnknownItemList) != 0) {
                        if (::nPacket::Read(*pPacket, m_bIsEnd) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES::MyDTI nUserSession::CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES::DTI("CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES::DTI("CPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::DTI("CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::MyDTI nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::DTI("CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_CraftProduct.m_unItemID) != 0) {
                if (::nPacket::Read(*pPacket, m_CraftProduct.m_unItemNum) != 0) {
                    if (::nPacket::Read(*pPacket, m_CraftProduct.m_ucPlusValue) != 0) {
                        if (::nPacket::Read(*pPacket, m_UpdateItemList) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::MyDTI nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::DTI("CPacket_S2C_GET_CRAFT_PRODUCT_RES", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_CraftProgressList) != 0) {
                if (::nPacket::Read(*pPacket, m_CraftMyPawnList) != 0) {
                    if (::nPacket::Read(*pPacket, m_CreatedReicpeList) != 0) {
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

inline nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::DTI("CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES", &::CPacketDataBase::DTI, 120ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucCategory) != 0) {
                if (::nPacket::Read(*pPacket, m_RecipeList) != 0) {
                    if (::nPacket::Read(*pPacket, m_ItemList) != 0) {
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

inline nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES::MyDTI nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES::DTI("CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucCategory) != 0) {
                if (::nPacket::Read(*pPacket, m_RecipeList) != 0) {
                    if (::nPacket::Read(*pPacket, m_bIsEnd) != 0) {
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

inline nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_RES::MyDTI nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_RES::DTI("CPacket_S2C_GET_CRAFT_RECIPE_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CRAFT_RECIPE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ColorRegulateItemList) != 0) {
                if (::nPacket::Read(*pPacket, m_TimeSaveCostList) != 0) {
                    if (::nPacket::Read(*pPacket, m_unReasonableCraftLv) != 0) {
                        if (::nPacket::Read(*pPacket, m_unCraftItemLv) != 0) {
                            if (::nPacket::Read(*pPacket, m_ucCreateCountMax) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::MyDTI nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::DTI("CPacket_S2C_GET_CRAFT_SETTING_RES", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES::DTI("CPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_NormalSkillList) != 0) {
                if (::nPacket::Read(*pPacket, m_SetCustomSkillList) != 0) {
                    if (::nPacket::Read(*pPacket, m_SetAbilityList) != 0) {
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

inline nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES::DTI("CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES", &::CPacketDataBase::DTI, 120ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::DTI("CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::DTI("CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unCycleContentsScheduleId) != 0) {
                if (::nPacket::Read(*pPacket, m_QuestPointDetail.m_QuestPointList) != 0) {
                    if (::nPacket::Read(*pPacket, m_QuestPointDetail.m_QuestEnemyPointList) != 0) {
                        if (::nPacket::Read(*pPacket, m_QuestPointDetail.m_QuestRegionBreakPointList) != 0) {
                            if (::nPacket::Read(*pPacket, m_QuestPointDetail.m_QuestDeliveryPointList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::DTI("CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES", &::CPacketDataBase::DTI, 168ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unCycleContentsScheduleId) != 0) {
                if (::nPacket::Read(*pPacket, m_QuestPointDetail.m_QuestPointList) != 0) {
                    if (::nPacket::Read(*pPacket, m_QuestPointDetail.m_QuestEnemyPointList) != 0) {
                        if (::nPacket::Read(*pPacket, m_QuestPointDetail.m_QuestRegionBreakPointList) != 0) {
                            if (::nPacket::Read(*pPacket, m_QuestPointDetail.m_QuestDeliveryPointList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::DTI("CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES", &::CPacketDataBase::DTI, 168ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::DTI("CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unCycleContentsScheduleId) != 0) {
                if (::nPacket::Read(*pPacket, m_CycleContentsRewardList) != 0) {
                    if (::nPacket::Read(*pPacket, m_bIsAddRewardBox) != 0) {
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

inline nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::MyDTI nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::DTI("CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES::DTI("CPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES::DTI("CPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::DTI("CPacket_S2C_GET_DISPEL_ITEM_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::MyDTI nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::DTI("CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                        if (::nPacket::Read(*pPacket, m_unId) != 0) {
                            if (::nPacket::Read(*pPacket, m_ItemList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::DTI("CPacket_S2C_GET_DROP_ITEM_LIST_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_DROP_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_DROP_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_DROP_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_DROP_ITEM_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_DROP_ITEM_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                        if (::nPacket::Read(*pPacket, m_unId) != 0) {
                            if (::nPacket::Read(*pPacket, m_GatheringItemGetRequestList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_DROP_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_DROP_ITEM_RES::MyDTI nUserSession::CPacket_S2C_GET_DROP_ITEM_RES::DTI("CPacket_S2C_GET_DROP_ITEM_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_DROP_ITEM_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_DROP_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                        if (::nPacket::Read(*pPacket, m_SetList) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES::DTI("CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_DROP_ITEM_SET_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unGroupID) != 0) {
                if (::nPacket::Read(*pPacket, m_unEndContentsType) != 0) {
                    if (::nPacket::Read(*pPacket, m_EndContentsGroup.m_TimeGainQuestList) != 0) {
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

inline nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::MyDTI nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::DTI("CPacket_S2C_GET_END_CONTENTS_GROUP_RES", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucSubGroupId) != 0) {
                            if (::nPacket::Read(*pPacket, m_unRandomSeed) != 0) {
                                if (::nPacket::Read(*pPacket, m_unQuestId) != 0) {
                                    if (::nPacket::Read(*pPacket, m_EnemyList) != 0) {
                                        if (::nPacket::Read(*pPacket, m_DropItemSetList) != 0) {
                                            if (::nPacket::Read(*pPacket, m_NamedparamList) != 0) {
                                                m_bIsReceived = true;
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
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES::DTI("CPacket_S2C_GET_ENEMY_SET_LIST_RES", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_EQUIP_PRESET_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_EQUIP_PRESET_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_EQUIP_PRESET_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_EQUIP_PRESET_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_EQUIP_PRESET_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_EQUIP_PRESET_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_EQUIP_PRESET_LIST_RES::DTI("CPacket_S2C_GET_EQUIP_PRESET_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_EQUIP_PRESET_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_EQUIP_PRESET_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_EXP_MODE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_EXP_MODE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_EXP_MODE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_EXP_MODE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_EXP_MODE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_EXP_MODE_RES::MyDTI nUserSession::CPacket_S2C_GET_EXP_MODE_RES::DTI("CPacket_S2C_GET_EXP_MODE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_EXP_MODE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_EXP_MODE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_FAVORITE_PAWN_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_FAVORITE_PAWN_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_FAVORITE_PAWN_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_FAVORITE_PAWN_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_FAVORITE_PAWN_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_FAVORITE_PAWN_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_FAVORITE_PAWN_LIST_RES::DTI("CPacket_S2C_GET_FAVORITE_PAWN_LIST_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_FAVORITE_PAWN_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_FAVORITE_PAWN_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::DTI("CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::DTI("CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_FriendInfoList) != 0) {
                if (::nPacket::Read(*pPacket, m_ApplyingCharacterList) != 0) {
                    if (::nPacket::Read(*pPacket, m_ApprovingCharacterList) != 0) {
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

inline nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES::DTI("CPacket_S2C_GET_FRIEND_LIST_RES", &::CPacketDataBase::DTI, 120ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::MyDTI nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::DTI("CPacket_S2C_GET_GAME_SETTING_RES", &::CPacketDataBase::DTI, 344ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_GAME_SETTING_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_GAME_SETTING_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                        if (::nPacket::Read(*pPacket, m_unPosId) != 0) {
                            if (::nPacket::Read(*pPacket, m_wstrGatheringItemUID) != 0) {
                                if (::nPacket::Read(*pPacket, m_bIsGatheringItemBreak) != 0) {
                                    if (::nPacket::Read(*pPacket, m_ItemList) != 0) {
                                        m_bIsReceived = true;
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES::DTI("CPacket_S2C_GET_GATHERING_ITEM_LIST_RES", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_GATHERING_ITEM_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                        if (::nPacket::Read(*pPacket, m_unPosId) != 0) {
                            if (::nPacket::Read(*pPacket, m_GatheringItemGetRequestList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES::MyDTI nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES::DTI("CPacket_S2C_GET_GATHERING_ITEM_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_GATHERING_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::MyDTI nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::DTI("CPacket_S2C_GET_GP_DETAIL_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_GP_DETAIL_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_GP_DETAIL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::MyDTI nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::DTI("CPacket_S2C_GET_GP_PERIOD_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_GP_PERIOD_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_GP_PERIOD_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_GP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_GP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_GP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_GP_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_GP_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unGP) != 0) {
                if (::nPacket::Read(*pPacket, m_llUseLimit) != 0) {
                    if (::nPacket::Read(*pPacket, m_ullRealTime) != 0) {
                        if (::nPacket::Read(*pPacket, m_usMilliseconds) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_GP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_GP_RES::MyDTI nUserSession::CPacket_S2C_GET_GP_RES::DTI("CPacket_S2C_GET_GP_RES", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_GP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_GP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES::MyDTI nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES::DTI("CPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES::MyDTI nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES::DTI("CPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                        if (::nPacket::Read(*pPacket, m_SetList) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES::DTI("CPacket_S2C_GET_ITEM_SET_LIST_RES", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_ITEM_SET_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES::MyDTI nUserSession::CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES::DTI("CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::MyDTI nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::DTI("CPacket_S2C_GET_ITEM_STORAGE_INFO_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_JobChangeInfo) != 0) {
                if (::nPacket::Read(*pPacket, m_JobReleaseInfo) != 0) {
                    if (::nPacket::Read(*pPacket, m_PawnJobChangeInfoList) != 0) {
                        if (::nPacket::Read(*pPacket, m_PlayPointList) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::DTI("CPacket_S2C_GET_JOB_CHANGE_LIST_RES", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES::MyDTI nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES::DTI("CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES::DTI("CPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::DTI("CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::DTI("CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::DTI("CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::DTI("CPacket_S2C_GET_LEARNED_SKILL_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LEGEND_PAWN_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LEGEND_PAWN_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LEGEND_PAWN_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LEGEND_PAWN_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_LEGEND_PAWN_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LEGEND_PAWN_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_LEGEND_PAWN_LIST_RES::DTI("CPacket_S2C_GET_LEGEND_PAWN_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LEGEND_PAWN_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LEGEND_PAWN_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unBaseID) != 0) {
                if (::nPacket::Read(*pPacket, m_LightQuestList) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucNotCompleteQuestNum) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucGpCompletePriceGp) != 0) {
                            if (::nPacket::Read(*pPacket, m_bGpCompleteEnable) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::DTI("CPacket_S2C_GET_LIGHT_QUEST_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LIMIT_BREAK_RECIPE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LIMIT_BREAK_RECIPE_RES::DTI;
}

inline nUserSession::CPacket_S2C_GET_LIMIT_BREAK_RECIPE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LIMIT_BREAK_RECIPE_RES::MyDTI nUserSession::CPacket_S2C_GET_LIMIT_BREAK_RECIPE_RES::DTI("CPacket_S2C_GET_LIMIT_BREAK_RECIPE_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LIMIT_BREAK_RECIPE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LIMIT_BREAK_RECIPE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE::MyDTI nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE::DTI("CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE", &::CPacketDataBase::DTI, 824ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES::MyDTI nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES::DTI("CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES", &::CPacketDataBase::DTI, 832ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES::MyDTI nUserSession::CPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES::DTI("CPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LOST_PAWN_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LOST_PAWN_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LOST_PAWN_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LOST_PAWN_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_LOST_PAWN_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LOST_PAWN_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_LOST_PAWN_LIST_RES::DTI("CPacket_S2C_GET_LOST_PAWN_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LOST_PAWN_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LOST_PAWN_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::DTI("CPacket_S2C_GET_LOT_QUEST_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_LOT_QUEST_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES::MyDTI nUserSession::CPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES::DTI("CPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE::MyDTI nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE::DTI("CPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::MyDTI nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::DTI("CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::DTI("CPacket_S2C_GET_MAIN_QUEST_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::MyDTI nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::DTI("CPacket_S2C_GET_MATCHING_PROFILE_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_MATCHING_PROFILE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_MESSAGE_SET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_MESSAGE_SET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_MESSAGE_SET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_MESSAGE_SET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_MESSAGE_SET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_MESSAGE_SET_RES::MyDTI nUserSession::CPacket_S2C_GET_MESSAGE_SET_RES::DTI("CPacket_S2C_GET_MESSAGE_SET_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_MESSAGE_SET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_MESSAGE_SET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::MyDTI nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::DTI("CPacket_S2C_GET_MYPAWN_DATA_RES", &::CPacketDataBase::DTI, 592ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_MYPAWN_DATA_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_PawnList) != 0) {
                if (::nPacket::Read(*pPacket, m_PartnerInfo.m_unPawnId) != 0) {
                    if (::nPacket::Read(*pPacket, m_PartnerInfo.m_unLikability) != 0) {
                        if (::nPacket::Read(*pPacket, m_PartnerInfo.m_ucPersonality) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES::DTI("CPacket_S2C_GET_MYPAWN_LIST_RES", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_HistoryElementList) != 0) {
                if (::nPacket::Read(*pPacket, m_wstrOnlineId) != 0) {
                    if (::nPacket::Read(*pPacket, m_unAbilityCostMax) != 0) {
                        if (::nPacket::Read(*pPacket, m_AchieveCategoryStatusList) != 0) {
                            if (::nPacket::Read(*pPacket, m_OrbStatusList) != 0) {
                                if (::nPacket::Read(*pPacket, m_JobOrbTreeStatusList) != 0) {
                                    m_bIsReceived = true;
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES::MyDTI nUserSession::CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES::DTI("CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES", &::CPacketDataBase::DTI, 168ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_MY_CHARACTER_PROFILE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_NORA_PAWN_DATA_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_NORA_PAWN_DATA_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_NORA_PAWN_DATA_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_NORA_PAWN_DATA_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_NORA_PAWN_DATA_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_NORA_PAWN_DATA_RES::MyDTI nUserSession::CPacket_S2C_GET_NORA_PAWN_DATA_RES::DTI("CPacket_S2C_GET_NORA_PAWN_DATA_RES", &::CPacketDataBase::DTI, 232ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_NORA_PAWN_DATA_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_NORA_PAWN_DATA_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_NORA_PAWN_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_NORA_PAWN_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_NORA_PAWN_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_NORA_PAWN_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_NORA_PAWN_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_NORA_PAWN_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_NORA_PAWN_LIST_RES::DTI("CPacket_S2C_GET_NORA_PAWN_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_NORA_PAWN_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_NORA_PAWN_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::MyDTI nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::DTI("CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES::MyDTI nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES::DTI("CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::DTI("CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES::DTI("CPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unStageId) != 0) {
                if (::nPacket::Read(*pPacket, m_Value.m_ulKey) != 0) {
                    if (::nPacket::Read(*pPacket, m_Value.m_ulValue) != 0) {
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

inline nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES::MyDTI nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES::DTI("CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES::MyDTI nUserSession::CPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES::DTI("CPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE::MyDTI nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE::DTI("CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE", &::CPacketDataBase::DTI, 904ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES::MyDTI nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES::DTI("CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES", &::CPacketDataBase::DTI, 912ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES::MyDTI nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES::DTI("CPacket_S2C_GET_PARTY_PAWN_DATA_RES", &::CPacketDataBase::DTI, 592ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PARTY_PAWN_DATA_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE::MyDTI nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE::DTI("CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE", &::CPacketDataBase::DTI, 864ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::MyDTI nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::DTI("CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES", &::CPacketDataBase::DTI, 872ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::MyDTI nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::DTI("CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE::MyDTI nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE::DTI("CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE", &::CPacketDataBase::DTI, 904ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES::MyDTI nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES::DTI("CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES", &::CPacketDataBase::DTI, 912ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::DTI("CPacket_S2C_GET_PAWN_ABILITY_COST_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_ABILITY_LIST_RES::DTI;
}

inline nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_ABILITY_LIST_RES::DTI("CPacket_S2C_GET_PAWN_CURRENT_SET_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_SKILL_LIST_RES::DTI;
}

inline nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_SKILL_LIST_RES::DTI("CPacket_S2C_GET_PAWN_CURRENT_SET_SKILL_LIST_RES", &::CPacketDataBase::DTI, 128ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_CURRENT_SET_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_CharacterEquipList) != 0) {
                    if (::nPacket::Read(*pPacket, m_EquipJobItemList) != 0) {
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

inline nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES::DTI("CPacket_S2C_GET_PAWN_EQUIP_LIST_RES", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_HISTORY_INFO_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_HISTORY_INFO_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_HISTORY_INFO_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_HISTORY_INFO_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PAWN_HISTORY_INFO_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_HISTORY_INFO_NTC::MyDTI nUserSession::CPacket_S2C_GET_PAWN_HISTORY_INFO_NTC::DTI("CPacket_S2C_GET_PAWN_HISTORY_INFO_NTC", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_HISTORY_INFO_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_HISTORY_INFO_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_HISTORY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_HISTORY_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_HISTORY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_HISTORY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PAWN_HISTORY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_HISTORY_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_HISTORY_LIST_RES::DTI("CPacket_S2C_GET_PAWN_HISTORY_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_HISTORY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_HISTORY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::DTI("CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::DTI("CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::DTI("CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterId) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnId) != 0) {
                if (::nPacket::Read(*pPacket, m_OrbStatusList) != 0) {
                    if (::nPacket::Read(*pPacket, m_JobOrbStatusList) != 0) {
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

inline nUserSession::CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC::MyDTI nUserSession::CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC::DTI("CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_PROFILE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_PROFILE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_PROFILE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_PROFILE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PAWN_PROFILE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_PROFILE_NOTICE::MyDTI nUserSession::CPacket_S2C_GET_PAWN_PROFILE_NOTICE::DTI("CPacket_S2C_GET_PAWN_PROFILE_NOTICE", &::CPacketDataBase::DTI, 144ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_PROFILE_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_PROFILE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::DTI("CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::DTI("CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::DTI("CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterId) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnId) != 0) {
                if (::nPacket::Read(*pPacket, m_TotalScore.m_unRentalCount) != 0) {
                    if (::nPacket::Read(*pPacket, m_TotalScore.m_unBattleCount) != 0) {
                        if (::nPacket::Read(*pPacket, m_TotalScore.m_unCraftCount) != 0) {
                            if (::nPacket::Read(*pPacket, m_TotalScore.m_AveragePawnFeedbackList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC::MyDTI nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC::DTI("CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_PawnTotalScore.m_unRentalCount) != 0) {
                    if (::nPacket::Read(*pPacket, m_PawnTotalScore.m_unBattleCount) != 0) {
                        if (::nPacket::Read(*pPacket, m_PawnTotalScore.m_unCraftCount) != 0) {
                            if (::nPacket::Read(*pPacket, m_PawnTotalScore.m_AveragePawnFeedbackList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::MyDTI nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::DTI("CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::MyDTI nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::DTI("CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PLAY_POINT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PLAY_POINT_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PLAY_POINT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PLAY_POINT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PLAY_POINT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PLAY_POINT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PLAY_POINT_LIST_RES::DTI("CPacket_S2C_GET_PLAY_POINT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PLAY_POINT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PLAY_POINT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_POST_ITEM_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_POST_ITEM_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_POST_ITEM_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_POST_ITEM_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_POST_ITEM_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_POST_ITEM_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_POST_ITEM_LIST_RES::DTI("CPacket_S2C_GET_POST_ITEM_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_POST_ITEM_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_POST_ITEM_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::DTI("CPacket_S2C_GET_PRESET_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::MyDTI nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::DTI("CPacket_S2C_GET_PRIORITY_QUEST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::DTI("CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_QUEST_DETAIL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_QUEST_DETAIL_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_QUEST_DETAIL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_QUEST_DETAIL_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_QUEST_DETAIL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_QUEST_DETAIL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_QUEST_DETAIL_LIST_RES::DTI("CPacket_S2C_GET_QUEST_DETAIL_LIST_RES", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_QUEST_DETAIL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_QUEST_DETAIL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES::MyDTI nUserSession::CPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES::DTI("CPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::DTI("CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::MyDTI nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::DTI("CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_REAL_TIME_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_REAL_TIME_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_REAL_TIME_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_REAL_TIME_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_REAL_TIME_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_REAL_TIME_RES::MyDTI nUserSession::CPacket_S2C_GET_REAL_TIME_RES::DTI("CPacket_S2C_GET_REAL_TIME_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_REAL_TIME_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_REAL_TIME_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES::DTI("CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::DTI("CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::MyDTI nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::DTI("CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES", &::CPacketDataBase::DTI, 592ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_DATA_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES::MyDTI nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES::DTI("CPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_RES::DTI("CPacket_S2C_GET_REGISTERED_PAWN_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_REGISTERED_PAWN_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::DTI("CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::DTI("CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::DTI("CPacket_S2C_GET_RELEASE_SKILL_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES::DTI("CPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::MyDTI nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::DTI("CPacket_S2C_GET_RENTED_PAWN_DATA_RES", &::CPacketDataBase::DTI, 592ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_RENTED_PAWN_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_RENTED_PAWN_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_RENTED_PAWN_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_RENTED_PAWN_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_RENTED_PAWN_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_RENTED_PAWN_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_RENTED_PAWN_LIST_RES::DTI("CPacket_S2C_GET_RENTED_PAWN_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_RENTED_PAWN_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_RENTED_PAWN_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_RETURN_LOCATION_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_RETURN_LOCATION_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_RETURN_LOCATION_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_RETURN_LOCATION_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_RETURN_LOCATION_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_RETURN_LOCATION_RES::MyDTI nUserSession::CPacket_S2C_GET_RETURN_LOCATION_RES::DTI("CPacket_S2C_GET_RETURN_LOCATION_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_RETURN_LOCATION_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_RETURN_LOCATION_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES::MyDTI nUserSession::CPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES::DTI("CPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_REVIVE_POINT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_REVIVE_POINT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_REVIVE_POINT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_REVIVE_POINT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_REVIVE_POINT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_REVIVE_POINT_RES::MyDTI nUserSession::CPacket_S2C_GET_REVIVE_POINT_RES::DTI("CPacket_S2C_GET_REVIVE_POINT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_REVIVE_POINT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_REVIVE_POINT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::MyDTI nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::DTI("CPacket_S2C_GET_REWARD_BOX_ITEM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_REWARD_BOX_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES::MyDTI nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES::DTI("CPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::DTI("CPacket_S2C_GET_REWARD_BOX_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_REWARD_BOX_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::MyDTI nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::DTI("CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::DTI("CPacket_S2C_GET_SERVER_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SERVER_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SERVER_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::DTI("CPacket_S2C_GET_SET_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SET_CONTEXT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SET_CONTEXT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SET_CONTEXT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SET_CONTEXT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SET_CONTEXT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SET_CONTEXT_RES::MyDTI nUserSession::CPacket_S2C_GET_SET_CONTEXT_RES::DTI("CPacket_S2C_GET_SET_CONTEXT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SET_CONTEXT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_SET_CONTEXT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unDistributeID) != 0) {
                if (::nPacket::Read(*pPacket, m_SetQuestInfoList) != 0) {
                    if (::nPacket::Read(*pPacket, m_usAreaBaseMinLevel) != 0) {
                        if (::nPacket::Read(*pPacket, m_usAreaBaseMaxLevel) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::DTI("CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::MyDTI nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::DTI("CPacket_S2C_GET_SET_QUEST_LIST_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::DTI("CPacket_S2C_GET_SET_QUEST_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::DTI("CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::DTI("CPacket_S2C_GET_SET_SKILL_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::DTI("CPacket_S2C_GET_SHOP_GOODS_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SHORTCUT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SHORTCUT_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SHORTCUT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SHORTCUT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SHORTCUT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SHORTCUT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_SHORTCUT_LIST_RES::DTI("CPacket_S2C_GET_SHORTCUT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SHORTCUT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SHORTCUT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::DTI("CPacket_S2C_GET_SPOT_INFO_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_STAGE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_STAGE_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_STAGE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_STAGE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_STAGE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_STAGE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_STAGE_LIST_RES::DTI("CPacket_S2C_GET_STAGE_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_STAGE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_STAGE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::MyDTI nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::DTI("CPacket_S2C_GET_STAY_PRICE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_STAY_PRICE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GET_STAY_PRICE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_STORAGE_ITEM_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_STORAGE_ITEM_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_STORAGE_ITEM_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_STORAGE_ITEM_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_STORAGE_ITEM_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_STORAGE_ITEM_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_STORAGE_ITEM_LIST_RES::DTI("CPacket_S2C_GET_STORAGE_ITEM_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_STORAGE_ITEM_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_STORAGE_ITEM_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::DTI("CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::DTI("CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES::DTI("CPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES::DTI("CPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_USER_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_USER_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_USER_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_USER_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_USER_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_USER_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_USER_LIST_RES::DTI("CPacket_S2C_GET_USER_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_USER_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_USER_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::DTI("CPacket_S2C_GET_WARP_POINT_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_WORLD_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_WORLD_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_WORLD_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_WORLD_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_WORLD_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_WORLD_INFO_RES::MyDTI nUserSession::CPacket_S2C_GET_WORLD_INFO_RES::DTI("CPacket_S2C_GET_WORLD_INFO_RES", &::CPacketDataBase::DTI, 128ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_WORLD_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_WORLD_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::MyDTI nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::DTI("CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::MyDTI nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::DTI("CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_COURSE_END_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GP_COURSE_END_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_COURSE_END_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_COURSE_END_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_COURSE_END_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_COURSE_END_NTC::MyDTI nUserSession::CPacket_S2C_GP_COURSE_END_NTC::DTI("CPacket_S2C_GP_COURSE_END_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_COURSE_END_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_COURSE_END_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GP_COURSE_END_PARTY_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GP_COURSE_END_PARTY_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_COURSE_END_PARTY_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_COURSE_END_PARTY_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_COURSE_END_PARTY_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_COURSE_END_PARTY_NTC::MyDTI nUserSession::CPacket_S2C_GP_COURSE_END_PARTY_NTC::DTI("CPacket_S2C_GP_COURSE_END_PARTY_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_COURSE_END_PARTY_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_COURSE_END_PARTY_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GP_COURSE_EXTEND_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GP_COURSE_EXTEND_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_COURSE_EXTEND_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_COURSE_EXTEND_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_COURSE_EXTEND_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_COURSE_EXTEND_NTC::MyDTI nUserSession::CPacket_S2C_GP_COURSE_EXTEND_NTC::DTI("CPacket_S2C_GP_COURSE_EXTEND_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_COURSE_EXTEND_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_COURSE_EXTEND_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::DTI("CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::MyDTI nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::DTI("CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_COURSE_GET_VERSION_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_COURSE_GET_VERSION_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_COURSE_GET_VERSION_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_COURSE_GET_VERSION_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_COURSE_GET_VERSION_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_COURSE_GET_VERSION_RES::MyDTI nUserSession::CPacket_S2C_GP_COURSE_GET_VERSION_RES::DTI("CPacket_S2C_GP_COURSE_GET_VERSION_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_COURSE_GET_VERSION_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_COURSE_GET_VERSION_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_COURSE_START_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GP_COURSE_START_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_COURSE_START_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_COURSE_START_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_COURSE_START_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_COURSE_START_NTC::MyDTI nUserSession::CPacket_S2C_GP_COURSE_START_NTC::DTI("CPacket_S2C_GP_COURSE_START_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_COURSE_START_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_COURSE_START_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucMemberIndex) != 0) {
            if (::nPacket::Read(*pPacket, m_unCourseID) != 0) {
                if (::nPacket::Read(*pPacket, m_unannounceType) != 0) {
                    if (::nPacket::Read(*pPacket, m_ullFinishDateTime) != 0) {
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

inline nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC::MyDTI nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC::DTI("CPacket_S2C_GP_COURSE_START_PARTY_NTC", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_COURSE_START_PARTY_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES::MyDTI nUserSession::CPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES::DTI("CPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_EDIT_GET_GP_PRICE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_EDIT_GET_GP_PRICE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_EDIT_GET_GP_PRICE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_EDIT_GET_GP_PRICE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_EDIT_GET_GP_PRICE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_EDIT_GET_GP_PRICE_RES::MyDTI nUserSession::CPacket_S2C_GP_EDIT_GET_GP_PRICE_RES::DTI("CPacket_S2C_GP_EDIT_GET_GP_PRICE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_EDIT_GET_GP_PRICE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_EDIT_GET_GP_PRICE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES::MyDTI nUserSession::CPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES::DTI("CPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES::MyDTI nUserSession::CPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES::DTI("CPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES::DTI("CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES::DTI("CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::DTI;
}

void* nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unLineupId) != 0) {
                if (::nPacket::Read(*pPacket, m_CommonIdList) != 0) {
                    if (::nPacket::Read(*pPacket, m_unBalance) != 0) {
                        if (::nPacket::Read(*pPacket, m_wstrLineupName) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::DTI("CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::DTI;
}

void* nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::DTI("CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::DTI;
}

void* nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::DTI("CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::DTI;
}

void* nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::DTI("CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES::DTI("CPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::DTI;
}

void* nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::DTI("CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES::DTI("CPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES::DTI("CPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_VOICE_LINEUP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_VOICE_LINEUP_RES::DTI;
}

inline nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_VOICE_LINEUP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_VOICE_LINEUP_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_VOICE_LINEUP_RES::DTI("CPacket_S2C_GP_SHOP_GET_PAWN_VOICE_LINEUP_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_VOICE_LINEUP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_GET_PAWN_VOICE_LINEUP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GP_SHOP_GET_PICKUP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GP_SHOP_GET_PICKUP_RES::DTI;
}

inline nUserSession::CPacket_S2C_GP_SHOP_GET_PICKUP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GP_SHOP_GET_PICKUP_RES::MyDTI nUserSession::CPacket_S2C_GP_SHOP_GET_PICKUP_RES::DTI("CPacket_S2C_GP_SHOP_GET_PICKUP_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GP_SHOP_GET_PICKUP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GP_SHOP_GET_PICKUP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC::MyDTI nUserSession::CPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC::DTI("CPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES::MyDTI nUserSession::CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES::DTI("CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::MyDTI nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::DTI("CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC", &::CPacketDataBase::DTI, 184ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES::MyDTI nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES::DTI("CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC::MyDTI nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC::DTI("CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES::MyDTI nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES::DTI("CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC::MyDTI nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC::DTI("CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES::MyDTI nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES::DTI("CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC::DTI;
}

inline nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC::MyDTI nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC::DTI("CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_RES::getDTI() const {
    return nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_RES::DTI;
}

inline nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_RES::MyDTI nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_RES::DTI("CPacket_S2C_GROUP_CHAT_SEND_MSG_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_RES;
}

const MtDTI& nUserSession::CPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES::MyDTI nUserSession::CPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES::DTI("CPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_INSTANCE_AREA_RESET_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_INSTANCE_AREA_RESET_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_INSTANCE_AREA_RESET_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_INSTANCE_AREA_RESET_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_INSTANCE_AREA_RESET_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_INSTANCE_AREA_RESET_NTC::MyDTI nUserSession::CPacket_S2C_INSTANCE_AREA_RESET_NTC::DTI("CPacket_S2C_INSTANCE_AREA_RESET_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_INSTANCE_AREA_RESET_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_INSTANCE_AREA_RESET_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucJobID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucRewardType) != 0) {
                if (::nPacket::Read(*pPacket, m_unRewardNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucRewardLv) != 0) {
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

inline nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC::MyDTI nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC::DTI("CPacket_S2C_JOB_ORDER_COMPLETE_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_JOB_ORDER_COMPLETE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::DTI;
}

void* nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unJobId) != 0) {
                if (::nPacket::Read(*pPacket, m_ucJobValueType) != 0) {
                    if (::nPacket::Read(*pPacket, m_unValue) != 0) {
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

inline nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::MyDTI nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::DTI("CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::DTI;
}

void* nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJobId) != 0) {
                if (::nPacket::Read(*pPacket, m_ucJobValueType) != 0) {
                    if (::nPacket::Read(*pPacket, m_JobValueShopItemList) != 0) {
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

inline nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::MyDTI nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::DTI("CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::MyDTI nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::DTI("CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE", &::CPacketDataBase::DTI, 424ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_JOIN_PARTY_MYPAWN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_JOIN_PARTY_MYPAWN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_JOIN_PARTY_MYPAWN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_JOIN_PARTY_MYPAWN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_JOIN_PARTY_MYPAWN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_JOIN_PARTY_MYPAWN_RES::MyDTI nUserSession::CPacket_S2C_JOIN_PARTY_MYPAWN_RES::DTI("CPacket_S2C_JOIN_PARTY_MYPAWN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_JOIN_PARTY_MYPAWN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_JOIN_PARTY_MYPAWN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_JOIN_PARTY_PAWN_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_JOIN_PARTY_PAWN_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_JOIN_PARTY_PAWN_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_JOIN_PARTY_PAWN_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_JOIN_PARTY_PAWN_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_JOIN_PARTY_PAWN_NOTICE::MyDTI nUserSession::CPacket_S2C_JOIN_PARTY_PAWN_NOTICE::DTI("CPacket_S2C_JOIN_PARTY_PAWN_NOTICE", &::CPacketDataBase::DTI, 168ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_JOIN_PARTY_PAWN_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_JOIN_PARTY_PAWN_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES::MyDTI nUserSession::CPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES::DTI("CPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unRequestCharacterId) != 0) {
            if (::nPacket::Read(*pPacket, m_unQuestScheduleId) != 0) {
                if (::nPacket::Read(*pPacket, m_usProcessNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_usSequenceNo) != 0) {
                        if (::nPacket::Read(*pPacket, m_usBlockNo) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::MyDTI nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::DTI("CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucQuestProgressResult) != 0) {
                if (::nPacket::Read(*pPacket, m_unQuestScheduleId) != 0) {
                    if (::nPacket::Read(*pPacket, m_usProcessNo) != 0) {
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

inline nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES::MyDTI nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES::DTI("CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LEADER_WARP_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_LEADER_WARP_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LEADER_WARP_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LEADER_WARP_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LEADER_WARP_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LEADER_WARP_NTC::MyDTI nUserSession::CPacket_S2C_LEADER_WARP_NTC::DTI("CPacket_S2C_LEADER_WARP_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LEADER_WARP_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LEADER_WARP_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_LEARN_ABILITY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LEARN_ABILITY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LEARN_ABILITY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LEARN_ABILITY_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_LEARN_ABILITY_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_unNewJobPoint) != 0) {
                    if (::nPacket::Read(*pPacket, m_unAbilityID) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucAbilityLv) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_LEARN_ABILITY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LEARN_ABILITY_RES::MyDTI nUserSession::CPacket_S2C_LEARN_ABILITY_RES::DTI("CPacket_S2C_LEARN_ABILITY_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LEARN_ABILITY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LEARN_ABILITY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_unSkillID) != 0) {
                    if (::nPacket::Read(*pPacket, m_unNewJobPoint) != 0) {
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

inline nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES::MyDTI nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES::DTI("CPacket_S2C_LEARN_NORMAL_SKILL_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LEARN_NORMAL_SKILL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                    if (::nPacket::Read(*pPacket, m_unNewJobPoint) != 0) {
                        if (::nPacket::Read(*pPacket, m_unAbilityID) != 0) {
                            if (::nPacket::Read(*pPacket, m_ucAbilityLv) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES::MyDTI nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES::DTI("CPacket_S2C_LEARN_PAWN_ABILITY_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LEARN_PAWN_ABILITY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                    if (::nPacket::Read(*pPacket, m_unSkillID) != 0) {
                        if (::nPacket::Read(*pPacket, m_unNewJobPoint) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES::MyDTI nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES::DTI("CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                    if (::nPacket::Read(*pPacket, m_unNewJobPoint) != 0) {
                        if (::nPacket::Read(*pPacket, m_unSkillID) != 0) {
                            if (::nPacket::Read(*pPacket, m_ucSkillLv) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES::MyDTI nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES::DTI("CPacket_S2C_LEARN_PAWN_SKILL_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LEARN_PAWN_SKILL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LEARN_SKILL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LEARN_SKILL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LEARN_SKILL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LEARN_SKILL_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_LEARN_SKILL_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_unNewJobPoint) != 0) {
                    if (::nPacket::Read(*pPacket, m_unSkillID) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucSkillLv) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_LEARN_SKILL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LEARN_SKILL_RES::MyDTI nUserSession::CPacket_S2C_LEARN_SKILL_RES::DTI("CPacket_S2C_LEARN_SKILL_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LEARN_SKILL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LEARN_SKILL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::DTI;
}

void* nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::MyDTI nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::DTI("CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::MyDTI nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::DTI("CPacket_S2C_LOADING_GET_INFO_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOADING_GET_INFO_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LOADING_GET_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucType) != 0) {
            if (::nPacket::Read(*pPacket, m_unHandleId) != 0) {
                if (::nPacket::Read(*pPacket, m_CharacterBaseInfo.m_unCharacterID) != 0) {
                    if (::nPacket::Read(*pPacket, m_CharacterBaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
                        if (::nPacket::Read(*pPacket, m_CharacterBaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                            if (::nPacket::Read(*pPacket, m_CharacterBaseInfo.m_wstrClanName) != 0) {
                                if (::nPacket::Read(*pPacket, m_wstrMessage) != 0) {
                                    m_bIsReceived = true;
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE::MyDTI nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE::DTI("CPacket_S2C_LOBBY_CHAT_MSG_NOTICE", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_RES::MyDTI nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_RES::DTI("CPacket_S2C_LOBBY_CHAT_MSG_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::MyDTI nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::DTI("CPacket_S2C_LOBBY_DATA_MSG_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_LOBBY_JOIN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LOBBY_JOIN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOBBY_JOIN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOBBY_JOIN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LOBBY_JOIN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOBBY_JOIN_RES::MyDTI nUserSession::CPacket_S2C_LOBBY_JOIN_RES::DTI("CPacket_S2C_LOBBY_JOIN_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOBBY_JOIN_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_LOBBY_JOIN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LOBBY_LEAVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LOBBY_LEAVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOBBY_LEAVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOBBY_LEAVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LOBBY_LEAVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOBBY_LEAVE_RES::MyDTI nUserSession::CPacket_S2C_LOBBY_LEAVE_RES::DTI("CPacket_S2C_LOBBY_LEAVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOBBY_LEAVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LOBBY_LEAVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LOGIN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LOGIN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOGIN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOGIN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LOGIN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOGIN_RES::MyDTI nUserSession::CPacket_S2C_LOGIN_RES::DTI("CPacket_S2C_LOGIN_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOGIN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LOGIN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LOGOUT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LOGOUT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOGOUT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOGOUT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LOGOUT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOGOUT_RES::MyDTI nUserSession::CPacket_S2C_LOGOUT_RES::DTI("CPacket_S2C_LOGOUT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOGOUT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LOGOUT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES::MyDTI nUserSession::CPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES::DTI("CPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LOST_PAWN_POINT_REVIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LOST_PAWN_POINT_REVIVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOST_PAWN_POINT_REVIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOST_PAWN_POINT_REVIVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LOST_PAWN_POINT_REVIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOST_PAWN_POINT_REVIVE_RES::MyDTI nUserSession::CPacket_S2C_LOST_PAWN_POINT_REVIVE_RES::DTI("CPacket_S2C_LOST_PAWN_POINT_REVIVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOST_PAWN_POINT_REVIVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LOST_PAWN_POINT_REVIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LOST_PAWN_REVIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LOST_PAWN_REVIVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOST_PAWN_REVIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOST_PAWN_REVIVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_LOST_PAWN_REVIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOST_PAWN_REVIVE_RES::MyDTI nUserSession::CPacket_S2C_LOST_PAWN_REVIVE_RES::DTI("CPacket_S2C_LOST_PAWN_REVIVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOST_PAWN_REVIVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LOST_PAWN_REVIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnId) != 0) {
                if (::nPacket::Read(*pPacket, m_ucType) != 0) {
                    if (::nPacket::Read(*pPacket, m_unValue) != 0) {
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

inline nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES::MyDTI nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES::DTI("CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MAIL_DELETE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MAIL_DELETE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MAIL_DELETE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MAIL_DELETE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MAIL_DELETE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MAIL_DELETE_RES::MyDTI nUserSession::CPacket_S2C_MAIL_DELETE_RES::DTI("CPacket_S2C_MAIL_DELETE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MAIL_DELETE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_MAIL_DELETE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MAIL_GET_LIST_DATA_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MAIL_GET_LIST_DATA_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MAIL_GET_LIST_DATA_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MAIL_GET_LIST_DATA_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MAIL_GET_LIST_DATA_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MAIL_GET_LIST_DATA_RES::MyDTI nUserSession::CPacket_S2C_MAIL_GET_LIST_DATA_RES::DTI("CPacket_S2C_MAIL_GET_LIST_DATA_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MAIL_GET_LIST_DATA_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_MAIL_GET_LIST_DATA_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MAIL_GET_LIST_FOOT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MAIL_GET_LIST_FOOT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MAIL_GET_LIST_FOOT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MAIL_GET_LIST_FOOT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MAIL_GET_LIST_FOOT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MAIL_GET_LIST_FOOT_RES::MyDTI nUserSession::CPacket_S2C_MAIL_GET_LIST_FOOT_RES::DTI("CPacket_S2C_MAIL_GET_LIST_FOOT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MAIL_GET_LIST_FOOT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_MAIL_GET_LIST_FOOT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MAIL_GET_LIST_HEAD_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MAIL_GET_LIST_HEAD_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MAIL_GET_LIST_HEAD_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MAIL_GET_LIST_HEAD_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MAIL_GET_LIST_HEAD_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MAIL_GET_LIST_HEAD_RES::MyDTI nUserSession::CPacket_S2C_MAIL_GET_LIST_HEAD_RES::DTI("CPacket_S2C_MAIL_GET_LIST_HEAD_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MAIL_GET_LIST_HEAD_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_MAIL_GET_LIST_HEAD_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::DTI;
}

void* nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::MyDTI nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::DTI("CPacket_S2C_MAIL_GET_TEXT_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_MAIL_SEND_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_MAIL_SEND_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MAIL_SEND_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MAIL_SEND_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MAIL_SEND_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MAIL_SEND_NTC::MyDTI nUserSession::CPacket_S2C_MAIL_SEND_NTC::DTI("CPacket_S2C_MAIL_SEND_NTC", &::CPacketDataBase::DTI, 120ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MAIL_SEND_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_MAIL_SEND_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_MAIL_SEND_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MAIL_SEND_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MAIL_SEND_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MAIL_SEND_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MAIL_SEND_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MAIL_SEND_RES::MyDTI nUserSession::CPacket_S2C_MAIL_SEND_RES::DTI("CPacket_S2C_MAIL_SEND_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MAIL_SEND_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_MAIL_SEND_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MASTER_CHANGE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_MASTER_CHANGE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MASTER_CHANGE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MASTER_CHANGE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MASTER_CHANGE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MASTER_CHANGE_NOTICE::MyDTI nUserSession::CPacket_S2C_MASTER_CHANGE_NOTICE::DTI("CPacket_S2C_MASTER_CHANGE_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MASTER_CHANGE_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_MASTER_CHANGE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_MASTER_INFO_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_MASTER_INFO_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MASTER_INFO_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MASTER_INFO_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MASTER_INFO_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MASTER_INFO_NOTICE::MyDTI nUserSession::CPacket_S2C_MASTER_INFO_NOTICE::DTI("CPacket_S2C_MASTER_INFO_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MASTER_INFO_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_MASTER_INFO_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_MASTER_THROW_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_MASTER_THROW_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MASTER_THROW_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MASTER_THROW_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MASTER_THROW_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MASTER_THROW_NOTICE::MyDTI nUserSession::CPacket_S2C_MASTER_THROW_NOTICE::DTI("CPacket_S2C_MASTER_THROW_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MASTER_THROW_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_MASTER_THROW_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_MASTER_THROW_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MASTER_THROW_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MASTER_THROW_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MASTER_THROW_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MASTER_THROW_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MASTER_THROW_RES::MyDTI nUserSession::CPacket_S2C_MASTER_THROW_RES::DTI("CPacket_S2C_MASTER_THROW_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MASTER_THROW_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_MASTER_THROW_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MOON_LOOP_SCHEDULE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_MOON_LOOP_SCHEDULE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MOON_LOOP_SCHEDULE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MOON_LOOP_SCHEDULE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MOON_LOOP_SCHEDULE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MOON_LOOP_SCHEDULE_NTC::MyDTI nUserSession::CPacket_S2C_MOON_LOOP_SCHEDULE_NTC::DTI("CPacket_S2C_MOON_LOOP_SCHEDULE_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MOON_LOOP_SCHEDULE_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_MOON_LOOP_SCHEDULE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_MOVE_IN_SERVER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MOVE_IN_SERVER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MOVE_IN_SERVER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MOVE_IN_SERVER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MOVE_IN_SERVER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MOVE_IN_SERVER_RES::MyDTI nUserSession::CPacket_S2C_MOVE_IN_SERVER_RES::DTI("CPacket_S2C_MOVE_IN_SERVER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MOVE_IN_SERVER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_MOVE_IN_SERVER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MOVE_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MOVE_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MOVE_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MOVE_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MOVE_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MOVE_ITEM_RES::MyDTI nUserSession::CPacket_S2C_MOVE_ITEM_RES::DTI("CPacket_S2C_MOVE_ITEM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MOVE_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_MOVE_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MOVE_OUT_SERVER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MOVE_OUT_SERVER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MOVE_OUT_SERVER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MOVE_OUT_SERVER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MOVE_OUT_SERVER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MOVE_OUT_SERVER_RES::MyDTI nUserSession::CPacket_S2C_MOVE_OUT_SERVER_RES::DTI("CPacket_S2C_MOVE_OUT_SERVER_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MOVE_OUT_SERVER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_MOVE_OUT_SERVER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MY_ROOM_BGM_UPDATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MY_ROOM_BGM_UPDATE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MY_ROOM_BGM_UPDATE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MY_ROOM_BGM_UPDATE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MY_ROOM_BGM_UPDATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MY_ROOM_BGM_UPDATE_RES::MyDTI nUserSession::CPacket_S2C_MY_ROOM_BGM_UPDATE_RES::DTI("CPacket_S2C_MY_ROOM_BGM_UPDATE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MY_ROOM_BGM_UPDATE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_MY_ROOM_BGM_UPDATE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_MY_ROOM_RELEASE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_MY_ROOM_RELEASE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_MY_ROOM_RELEASE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_MY_ROOM_RELEASE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_MY_ROOM_RELEASE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_MY_ROOM_RELEASE_RES::MyDTI nUserSession::CPacket_S2C_MY_ROOM_RELEASE_RES::DTI("CPacket_S2C_MY_ROOM_RELEASE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_MY_ROOM_RELEASE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_MY_ROOM_RELEASE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_NETCAFE_ERROR_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_NETCAFE_ERROR_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_NETCAFE_ERROR_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_NETCAFE_ERROR_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_NETCAFE_ERROR_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_NETCAFE_ERROR_NTC::MyDTI nUserSession::CPacket_S2C_NETCAFE_ERROR_NTC::DTI("CPacket_S2C_NETCAFE_ERROR_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_NETCAFE_ERROR_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_NETCAFE_ERROR_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ullVersionNo) != 0) {
                if (::nPacket::Read(*pPacket, m_NGWordInfoList) != 0) {
                    if (::nPacket::Read(*pPacket, m_SameLetterInfoList) != 0) {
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

inline nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES::MyDTI nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES::DTI("CPacket_S2C_NG_WORD_GET_LIST_RES", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_NG_WORD_GET_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_NONE::getDTI() const {
    return nUserSession::CPacket_S2C_NONE::DTI;
}

inline nUserSession::CPacket_S2C_NONE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_NONE::MyDTI nUserSession::CPacket_S2C_NONE::DTI("CPacket_S2C_NONE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_NONE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_NONE;
}

const MtDTI& nUserSession::CPacket_S2C_NORMAL_SKILL_LEARN_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_NORMAL_SKILL_LEARN_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_NORMAL_SKILL_LEARN_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_NORMAL_SKILL_LEARN_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_NORMAL_SKILL_LEARN_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_NORMAL_SKILL_LEARN_NTC::MyDTI nUserSession::CPacket_S2C_NORMAL_SKILL_LEARN_NTC::DTI("CPacket_S2C_NORMAL_SKILL_LEARN_NTC", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_NORMAL_SKILL_LEARN_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_NORMAL_SKILL_LEARN_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE::MyDTI nUserSession::CPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE::DTI("CPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_OPEN_UI_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_OPEN_UI_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_OPEN_UI_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_OPEN_UI_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_OPEN_UI_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unId) != 0) {
            if (::nPacket::Read(*pPacket, m_usType) != 0) {
                if (::nPacket::Read(*pPacket, m_wstrTitleJP) != 0) {
                    if (::nPacket::Read(*pPacket, m_wstrTitleEN) != 0) {
                        if (::nPacket::Read(*pPacket, m_unArgNum1) != 0) {
                            if (::nPacket::Read(*pPacket, m_Commands) != 0) {
                                if (::nPacket::Read(*pPacket, m_Elements) != 0) {
                                    m_bIsReceived = true;
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_OPEN_UI_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_OPEN_UI_NTC::MyDTI nUserSession::CPacket_S2C_OPEN_UI_NTC::DTI("CPacket_S2C_OPEN_UI_NTC", &::CPacketDataBase::DTI, 120ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_OPEN_UI_NTC::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_OPEN_UI_NTC::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_OTHER_ROOM_LAYOUT_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_OTHER_ROOM_LAYOUT_GET_RES::DTI;
}

inline nUserSession::CPacket_S2C_OTHER_ROOM_LAYOUT_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_OTHER_ROOM_LAYOUT_GET_RES::MyDTI nUserSession::CPacket_S2C_OTHER_ROOM_LAYOUT_GET_RES::DTI("CPacket_S2C_OTHER_ROOM_LAYOUT_GET_RES", &::CPacketDataBase::DTI, 272ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_OTHER_ROOM_LAYOUT_GET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_OTHER_ROOM_LAYOUT_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES::MyDTI nUserSession::CPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES::DTI("CPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTNER_PAWN_SET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTNER_PAWN_SET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTNER_PAWN_SET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTNER_PAWN_SET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTNER_PAWN_SET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTNER_PAWN_SET_RES::MyDTI nUserSession::CPacket_S2C_PARTNER_PAWN_SET_RES::DTI("CPacket_S2C_PARTNER_PAWN_SET_RES", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTNER_PAWN_SET_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTNER_PAWN_SET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_BREAKUP_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_BREAKUP_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_BREAKUP_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_BREAKUP_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_BREAKUP_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_BREAKUP_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_BREAKUP_NTC::DTI("CPacket_S2C_PARTY_BREAKUP_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_BREAKUP_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_BREAKUP_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_BREAKUP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_BREAKUP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_BREAKUP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_BREAKUP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_BREAKUP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_BREAKUP_RES::MyDTI nUserSession::CPacket_S2C_PARTY_BREAKUP_RES::DTI("CPacket_S2C_PARTY_BREAKUP_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_BREAKUP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_BREAKUP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_CHANGE_HOST_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_CHANGE_HOST_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_CHANGE_HOST_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_CHANGE_HOST_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_CHANGE_HOST_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_CHANGE_HOST_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_CHANGE_HOST_NTC::DTI("CPacket_S2C_PARTY_CHANGE_HOST_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_CHANGE_HOST_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_CHANGE_HOST_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::DTI;
}

void* nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::DTI("CPacket_S2C_PARTY_CHANGE_LEADER_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_RES::MyDTI nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_RES::DTI("CPacket_S2C_PARTY_CHANGE_LEADER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_CREATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_CREATE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_CREATE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_CREATE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_CREATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_CREATE_RES::MyDTI nUserSession::CPacket_S2C_PARTY_CREATE_RES::DTI("CPacket_S2C_PARTY_CREATE_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_CREATE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_CREATE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES::MyDTI nUserSession::CPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES::DTI("CPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_usServerId) != 0) {
            if (::nPacket::Read(*pPacket, m_unPartyId) != 0) {
                if (::nPacket::Read(*pPacket, m_unStageId) != 0) {
                    if (::nPacket::Read(*pPacket, m_unPositionId) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucMemberIndex) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC::DTI("CPacket_S2C_PARTY_INVITE_ACCEPT_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_ACCEPT_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_NTC::DTI("CPacket_S2C_PARTY_INVITE_CANCEL_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_RES::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_RES::DTI("CPacket_S2C_PARTY_INVITE_CANCEL_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_CANCEL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_CHARACTER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_CHARACTER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_CHARACTER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_CHARACTER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_CHARACTER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_CHARACTER_RES::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_CHARACTER_RES::DTI("CPacket_S2C_PARTY_INVITE_CHARACTER_RES", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_CHARACTER_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_CHARACTER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC::DTI("CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES::DTI("CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_NTC::DTI("CPacket_S2C_PARTY_INVITE_ENTRY_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_RES::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_RES::DTI("CPacket_S2C_PARTY_INVITE_ENTRY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_ENTRY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_FAIL_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_FAIL_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_FAIL_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_FAIL_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_FAIL_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_FAIL_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_FAIL_NTC::DTI("CPacket_S2C_PARTY_INVITE_FAIL_NTC", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_FAIL_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_FAIL_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::DTI;
}

void* nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::DTI("CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_NTC::DTI("CPacket_S2C_PARTY_INVITE_NTC", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC::DTI("CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES::DTI("CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_REFUSE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_REFUSE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_REFUSE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_REFUSE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_REFUSE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_REFUSE_RES::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_REFUSE_RES::DTI("CPacket_S2C_PARTY_INVITE_REFUSE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_REFUSE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_REFUSE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_INVITE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_INVITE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PARTY_INVITE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_usTimeoutSec) != 0) {
                if (::nPacket::Read(*pPacket, m_usServerId) != 0) {
                    if (::nPacket::Read(*pPacket, m_unPartyId) != 0) {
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

inline nUserSession::CPacket_S2C_PARTY_INVITE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_RES::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_RES::DTI("CPacket_S2C_PARTY_INVITE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_INVITE_SUCCESS_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_INVITE_SUCCESS_NTC::DTI;
}

inline nUserSession::CPacket_S2C_PARTY_INVITE_SUCCESS_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_INVITE_SUCCESS_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_INVITE_SUCCESS_NTC::DTI("CPacket_S2C_PARTY_INVITE_SUCCESS_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_INVITE_SUCCESS_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_INVITE_SUCCESS_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_JOIN_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_JOIN_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_JOIN_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_JOIN_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_JOIN_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_JOIN_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_JOIN_NTC::DTI("CPacket_S2C_PARTY_JOIN_NTC", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_JOIN_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_JOIN_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_JOIN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_JOIN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_JOIN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_JOIN_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PARTY_JOIN_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucMemberIndex) != 0) {
                if (::nPacket::Read(*pPacket, m_ullContentNumber) != 0) {
                    if (::nPacket::Read(*pPacket, m_unPartyId) != 0) {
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

inline nUserSession::CPacket_S2C_PARTY_JOIN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_JOIN_RES::MyDTI nUserSession::CPacket_S2C_PARTY_JOIN_RES::DTI("CPacket_S2C_PARTY_JOIN_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_JOIN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_JOIN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_LEAVE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_LEAVE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_LEAVE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_LEAVE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_LEAVE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_LEAVE_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_LEAVE_NTC::DTI("CPacket_S2C_PARTY_LEAVE_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_LEAVE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_LEAVE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_LEAVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_LEAVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_LEAVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_LEAVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_LEAVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_LEAVE_RES::MyDTI nUserSession::CPacket_S2C_PARTY_LEAVE_RES::DTI("CPacket_S2C_PARTY_LEAVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_LEAVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_LEAVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_NTC::DTI("CPacket_S2C_PARTY_MEMBER_KICK_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_RES::MyDTI nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_RES::DTI("CPacket_S2C_PARTY_MEMBER_KICK_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_MEMBER_LOST_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_MEMBER_LOST_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_MEMBER_LOST_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_MEMBER_LOST_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_MEMBER_LOST_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_MEMBER_LOST_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_MEMBER_LOST_NTC::DTI("CPacket_S2C_PARTY_MEMBER_LOST_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_MEMBER_LOST_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_MEMBER_LOST_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC::DTI("CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC::MyDTI nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC::DTI("CPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_RES::MyDTI nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_RES::DTI("CPacket_S2C_PARTY_MEMBER_SET_VALUE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_MEMBER_SET_VALUE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unQuestScheduleId) != 0) {
            if (::nPacket::Read(*pPacket, m_ucRandomRewardNum) != 0) {
                if (::nPacket::Read(*pPacket, m_ucChargeRewardNum) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucProgressBonusNum) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucIsRepeatReward) != 0) {
                            if (::nPacket::Read(*pPacket, m_ucIsUndiscoverReward) != 0) {
                                if (::nPacket::Read(*pPacket, m_ucIsHelpReward) != 0) {
                                    if (::nPacket::Read(*pPacket, m_ucIsPartyBonus) != 0) {
                                        m_bIsReceived = true;
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::MyDTI nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::DTI("CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::MyDTI nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::DTI("CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_SEARCH_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_SEARCH_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_SEARCH_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_SEARCH_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_SEARCH_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_SEARCH_RES::MyDTI nUserSession::CPacket_S2C_PARTY_SEARCH_RES::DTI("CPacket_S2C_PARTY_SEARCH_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_SEARCH_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_SEARCH_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PARTY_WARP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PARTY_WARP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PARTY_WARP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PARTY_WARP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PARTY_WARP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PARTY_WARP_RES::MyDTI nUserSession::CPacket_S2C_PARTY_WARP_RES::DTI("CPacket_S2C_PARTY_WARP_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PARTY_WARP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PARTY_WARP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_ABILITY_SET_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_ABILITY_SET_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_ABILITY_SET_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_ABILITY_SET_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_ABILITY_SET_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_ABILITY_SET_NTC::MyDTI nUserSession::CPacket_S2C_PAWN_ABILITY_SET_NTC::DTI("CPacket_S2C_PAWN_ABILITY_SET_NTC", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_ABILITY_SET_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_ABILITY_SET_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC::MyDTI nUserSession::CPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC::DTI("CPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_FAIL_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_FAIL_NOTICE::DTI;
}

inline nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_FAIL_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_FAIL_NOTICE::MyDTI nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_FAIL_NOTICE::DTI("CPacket_S2C_PAWN_DUNGEON_BATTLE_FAIL_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_FAIL_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_FAIL_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_SUCCESS_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_SUCCESS_NOTICE::DTI;
}

inline nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_SUCCESS_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_SUCCESS_NOTICE::MyDTI nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_SUCCESS_NOTICE::DTI("CPacket_S2C_PAWN_DUNGEON_BATTLE_SUCCESS_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_SUCCESS_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_DUNGEON_BATTLE_SUCCESS_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_DUNGEON_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_DUNGEON_NOTICE::DTI;
}

inline nUserSession::CPacket_S2C_PAWN_DUNGEON_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_DUNGEON_NOTICE::MyDTI nUserSession::CPacket_S2C_PAWN_DUNGEON_NOTICE::DTI("CPacket_S2C_PAWN_DUNGEON_NOTICE", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_DUNGEON_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_DUNGEON_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_DUNGEON_PLAY_START_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_DUNGEON_PLAY_START_NOTICE::DTI;
}

inline nUserSession::CPacket_S2C_PAWN_DUNGEON_PLAY_START_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_DUNGEON_PLAY_START_NOTICE::MyDTI nUserSession::CPacket_S2C_PAWN_DUNGEON_PLAY_START_NOTICE::DTI("CPacket_S2C_PAWN_DUNGEON_PLAY_START_NOTICE", &::CPacketDataBase::DTI, 168ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_DUNGEON_PLAY_START_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_DUNGEON_PLAY_START_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::MyDTI nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::DTI("CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_SELECT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_SELECT_RES::DTI;
}

inline nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_SELECT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_SELECT_RES::MyDTI nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_SELECT_RES::DTI("CPacket_S2C_PAWN_DUNGEON_REWARD_SELECT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_SELECT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_DUNGEON_REWARD_SELECT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES::MyDTI nUserSession::CPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES::DTI("CPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES::MyDTI nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES::DTI("CPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES::MyDTI nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES::DTI("CPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_SallySpotInfo.m_unAreaId) != 0) {
                if (::nPacket::Read(*pPacket, m_SallySpotInfo.m_unSpotId) != 0) {
                    if (::nPacket::Read(*pPacket, m_bIsHotSpot) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucSallyType) != 0) {
                            if (::nPacket::Read(*pPacket, m_ucSallyCount) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::MyDTI nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::DTI("CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES::MyDTI nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES::DTI("CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnRewardBoxId) != 0) {
                if (::nPacket::Read(*pPacket, m_GatheringItemListAfterRequest) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucPawnExpeditionStatus) != 0) {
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

inline nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES::MyDTI nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES::DTI("CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unRewardDropNum) != 0) {
                if (::nPacket::Read(*pPacket, m_BoxIdVec) != 0) {
                    if (::nPacket::Read(*pPacket, m_MdlTypeVec) != 0) {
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

inline nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES::MyDTI nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES::DTI("CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::DTI;
}

void* nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucSallyCount) != 0) {
                if (::nPacket::Read(*pPacket, m_AreaIdList) != 0) {
                    if (::nPacket::Read(*pPacket, m_HotSpotInfoList) != 0) {
                        if (::nPacket::Read(*pPacket, m_ActiveBuffLineupList) != 0) {
                            if (::nPacket::Read(*pPacket, m_ClanSallySpotInfoList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::MyDTI nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::DTI("CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::DTI;
}

void* nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_SallySpotInfo.m_unAreaId) != 0) {
                if (::nPacket::Read(*pPacket, m_SallySpotInfo.m_unSpotId) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucSearchSpotType) != 0) {
                        if (::nPacket::Read(*pPacket, m_BattleResult.m_unEnemyId) != 0) {
                            if (::nPacket::Read(*pPacket, m_BattleResult.m_unEnemyNum) != 0) {
                                if (::nPacket::Read(*pPacket, m_BattleResult.m_unEnemyLevel) != 0) {
                                    if (::nPacket::Read(*pPacket, m_bIsGoldenSally) != 0) {
                                        m_bIsReceived = true;
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::MyDTI nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::DTI("CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_EXPEDITION_SALLY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_EXPEDITION_SALLY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_EXPEDITION_SALLY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_SALLY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_EXPEDITION_SALLY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_SALLY_RES::MyDTI nUserSession::CPacket_S2C_PAWN_EXPEDITION_SALLY_RES::DTI("CPacket_S2C_PAWN_EXPEDITION_SALLY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_EXPEDITION_SALLY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_EXPEDITION_SALLY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_GOLDEN_REVIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_GOLDEN_REVIVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_GOLDEN_REVIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_GOLDEN_REVIVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_GOLDEN_REVIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_GOLDEN_REVIVE_RES::MyDTI nUserSession::CPacket_S2C_PAWN_GOLDEN_REVIVE_RES::DTI("CPacket_S2C_PAWN_GOLDEN_REVIVE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_GOLDEN_REVIVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_GOLDEN_REVIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_unAddExp) != 0) {
                    if (::nPacket::Read(*pPacket, m_unExtraBonusExp) != 0) {
                        if (::nPacket::Read(*pPacket, m_unTotalExp) != 0) {
                            if (::nPacket::Read(*pPacket, m_ucType) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE::MyDTI nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE::DTI("CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_JOB_EXP_UP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::MyDTI nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::DTI("CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::MyDTI nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::DTI("CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES::MyDTI nUserSession::CPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES::DTI("CPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES::MyDTI nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES::DTI("CPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES::MyDTI nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES::DTI("CPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_LIKABILITY_UP_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_LIKABILITY_UP_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_LIKABILITY_UP_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_LIKABILITY_UP_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_LIKABILITY_UP_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_LIKABILITY_UP_NTC::MyDTI nUserSession::CPacket_S2C_PAWN_LIKABILITY_UP_NTC::DTI("CPacket_S2C_PAWN_LIKABILITY_UP_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_LIKABILITY_UP_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_LIKABILITY_UP_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_LOST_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_LOST_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_LOST_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_LOST_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_LOST_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_LOST_NOTICE::MyDTI nUserSession::CPacket_S2C_PAWN_LOST_NOTICE::DTI("CPacket_S2C_PAWN_LOST_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_PAWN_LOST_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_PAWN_LOST_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_LOST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_LOST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_LOST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_LOST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_PAWN_LOST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_wstrPawnName) != 0) {
                    if (::nPacket::Read(*pPacket, m_bIsLost) != 0) {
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

inline nUserSession::CPacket_S2C_PAWN_LOST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_LOST_RES::MyDTI nUserSession::CPacket_S2C_PAWN_LOST_RES::DTI("CPacket_S2C_PAWN_LOST_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_LOST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_LOST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC::MyDTI nUserSession::CPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC::DTI("CPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_POINT_REVIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_POINT_REVIVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_POINT_REVIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_POINT_REVIVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_POINT_REVIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_POINT_REVIVE_RES::MyDTI nUserSession::CPacket_S2C_PAWN_POINT_REVIVE_RES::DTI("CPacket_S2C_PAWN_POINT_REVIVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_POINT_REVIVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_POINT_REVIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PAWN_REVIVE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PAWN_REVIVE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PAWN_REVIVE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PAWN_REVIVE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PAWN_REVIVE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PAWN_REVIVE_NOTICE::MyDTI nUserSession::CPacket_S2C_PAWN_REVIVE_NOTICE::DTI("CPacket_S2C_PAWN_REVIVE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PAWN_REVIVE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PAWN_REVIVE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES::MyDTI nUserSession::CPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES::DTI("CPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_PING_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PING_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PING_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PING_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PING_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PING_RES::MyDTI nUserSession::CPacket_S2C_PING_RES::DTI("CPacket_S2C_PING_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PING_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PING_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::DTI("CPacket_S2C_PLAY_ADD_TIMER_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_END_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_END_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_PLAY_END_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PLAY_END_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PLAY_END_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_END_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_END_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_END_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_END_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_END_NOTICE::DTI("CPacket_S2C_PLAY_END_NOTICE", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_END_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_END_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_END_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_END_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_END_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_END_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_END_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_END_RES::MyDTI nUserSession::CPacket_S2C_PLAY_END_RES::DTI("CPacket_S2C_PLAY_END_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_END_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_END_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE::DTI("CPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_RES::MyDTI nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_RES::DTI("CPacket_S2C_PLAY_ENTRY_CANCEL_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_ENTRY_CANCEL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_ENTRY_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_ENTRY_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_ENTRY_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_ENTRY_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_ENTRY_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_ENTRY_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_ENTRY_NOTICE::DTI("CPacket_S2C_PLAY_ENTRY_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_ENTRY_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_ENTRY_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_ENTRY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_ENTRY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_ENTRY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_ENTRY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_ENTRY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_ENTRY_RES::MyDTI nUserSession::CPacket_S2C_PLAY_ENTRY_RES::DTI("CPacket_S2C_PLAY_ENTRY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_ENTRY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_ENTRY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE::DTI("CPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_INTERRUPT_ANSWER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_INTERRUPT_ANSWER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_INTERRUPT_ANSWER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_INTERRUPT_ANSWER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_INTERRUPT_ANSWER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_INTERRUPT_ANSWER_RES::MyDTI nUserSession::CPacket_S2C_PLAY_INTERRUPT_ANSWER_RES::DTI("CPacket_S2C_PLAY_INTERRUPT_ANSWER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_INTERRUPT_ANSWER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_INTERRUPT_ANSWER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_INTERRUPT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_INTERRUPT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_INTERRUPT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_INTERRUPT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_INTERRUPT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_INTERRUPT_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_INTERRUPT_NOTICE::DTI("CPacket_S2C_PLAY_INTERRUPT_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_INTERRUPT_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_INTERRUPT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_INTERRUPT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_INTERRUPT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_INTERRUPT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_INTERRUPT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_INTERRUPT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_INTERRUPT_RES::MyDTI nUserSession::CPacket_S2C_PLAY_INTERRUPT_RES::DTI("CPacket_S2C_PLAY_INTERRUPT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_INTERRUPT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_INTERRUPT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE::DTI("CPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::DTI("CPacket_S2C_PLAY_RESTART_TIMER_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_START_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_START_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_START_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_START_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_START_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_START_RES::MyDTI nUserSession::CPacket_S2C_PLAY_START_RES::DTI("CPacket_S2C_PLAY_START_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_START_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_START_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::DTI("CPacket_S2C_PLAY_START_TIMER_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_START_TIMER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_START_TIMER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_START_TIMER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_START_TIMER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_START_TIMER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_START_TIMER_RES::MyDTI nUserSession::CPacket_S2C_PLAY_START_TIMER_RES::DTI("CPacket_S2C_PLAY_START_TIMER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_START_TIMER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_START_TIMER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::DTI("CPacket_S2C_PLAY_STOP_TIMER_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::MyDTI nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::DTI("CPacket_S2C_PLAY_TIMEUP_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_LayoutId.m_unStageID) != 0) {
            if (::nPacket::Read(*pPacket, m_LayoutId.m_ucLayerNo) != 0) {
                if (::nPacket::Read(*pPacket, m_LayoutId.m_unGroupID) != 0) {
                    if (::nPacket::Read(*pPacket, m_unId) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucMdlType) != 0) {
                            if (::nPacket::Read(*pPacket, m_dPosX) != 0) {
                                if (::nPacket::Read(*pPacket, m_fPosY) != 0) {
                                    if (::nPacket::Read(*pPacket, m_dPosZ) != 0) {
                                        m_bIsReceived = true;
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE::MyDTI nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE::DTI("CPacket_S2C_POP_DROP_ITEM_NOTICE", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_POP_DROP_ITEM_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES::MyDTI nUserSession::CPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES::DTI("CPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::MyDTI nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::DTI("CPacket_S2C_QUEST_CANCEL_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_CANCEL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_CANCEL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_CANCEL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_CANCEL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_CANCEL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_CANCEL_RES::MyDTI nUserSession::CPacket_S2C_QUEST_CANCEL_RES::DTI("CPacket_S2C_QUEST_CANCEL_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_CANCEL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_CANCEL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES::MyDTI nUserSession::CPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES::DTI("CPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unQuestScheduleId) != 0) {
            if (::nPacket::Read(*pPacket, m_ucRandomRewardNum) != 0) {
                if (::nPacket::Read(*pPacket, m_ucChargeRewardNum) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucProgressBonusNum) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucIsRepeatReward) != 0) {
                            if (::nPacket::Read(*pPacket, m_ucIsUndiscoverReward) != 0) {
                                if (::nPacket::Read(*pPacket, m_ucIsHelpReward) != 0) {
                                    if (::nPacket::Read(*pPacket, m_ucIsPartyBonus) != 0) {
                                        m_bIsReceived = true;
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::MyDTI nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::DTI("CPacket_S2C_QUEST_COMPLETE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::MyDTI nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::DTI("CPacket_S2C_QUEST_ENABLE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_LOG_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_LOG_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_LOG_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_LOG_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_LOG_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_LOG_INFO_RES::MyDTI nUserSession::CPacket_S2C_QUEST_LOG_INFO_RES::DTI("CPacket_S2C_QUEST_LOG_INFO_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_LOG_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_LOG_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE::MyDTI nUserSession::CPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE::DTI("CPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::MyDTI nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::DTI("CPacket_S2C_QUEST_ORDER_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_ORDER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_ORDER_RES::DTI;
}

void* nUserSession::CPacket_S2C_QUEST_ORDER_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_QUEST_ORDER_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_QUEST_ORDER_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_ORDER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_ORDER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_ORDER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_ORDER_RES::MyDTI nUserSession::CPacket_S2C_QUEST_ORDER_RES::DTI("CPacket_S2C_QUEST_ORDER_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_ORDER_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_ORDER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::MyDTI nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::DTI("CPacket_S2C_QUEST_PHASE_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::MyDTI nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::DTI("CPacket_S2C_QUEST_PROGRESS_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::DTI;
}

void* nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucQuestProgressResult) != 0) {
                if (::nPacket::Read(*pPacket, m_unQuestScheduleId) != 0) {
                    if (::nPacket::Read(*pPacket, m_QuestProcessStateList) != 0) {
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

inline nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::MyDTI nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::DTI("CPacket_S2C_QUEST_PROGRESS_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_PROGRESS_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_PROGRESS_RES;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unQuestScheduleId) != 0) {
            if (::nPacket::Read(*pPacket, m_usProcessNo) != 0) {
                if (::nPacket::Read(*pPacket, m_usSequenceNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_usBlockNo) != 0) {
                        if (::nPacket::Read(*pPacket, m_WorkList) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::MyDTI nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::DTI("CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::MyDTI nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::DTI("CPacket_S2C_QUEST_TIMER_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_QUICK_PARTY_CANCEL_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_QUICK_PARTY_CANCEL_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUICK_PARTY_CANCEL_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUICK_PARTY_CANCEL_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUICK_PARTY_CANCEL_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUICK_PARTY_CANCEL_NTC::MyDTI nUserSession::CPacket_S2C_QUICK_PARTY_CANCEL_NTC::DTI("CPacket_S2C_QUICK_PARTY_CANCEL_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUICK_PARTY_CANCEL_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUICK_PARTY_CANCEL_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_NTC::MyDTI nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_NTC::DTI("CPacket_S2C_QUICK_PARTY_ENTRY_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_RES::MyDTI nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_RES::DTI("CPacket_S2C_QUICK_PARTY_ENTRY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUICK_PARTY_ENTRY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_QUICK_PARTY_READY_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_QUICK_PARTY_READY_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUICK_PARTY_READY_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUICK_PARTY_READY_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUICK_PARTY_READY_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUICK_PARTY_READY_NTC::MyDTI nUserSession::CPacket_S2C_QUICK_PARTY_READY_NTC::DTI("CPacket_S2C_QUICK_PARTY_READY_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUICK_PARTY_READY_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUICK_PARTY_READY_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_NTC::MyDTI nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_NTC::DTI("CPacket_S2C_QUICK_PARTY_REGISTER_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC::MyDTI nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC::DTI("CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES::MyDTI nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES::DTI("CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_RES::MyDTI nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_RES::DTI("CPacket_S2C_QUICK_PARTY_REGISTER_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUICK_PARTY_REGISTER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_QUICK_PARTY_UNREADY_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_QUICK_PARTY_UNREADY_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_QUICK_PARTY_UNREADY_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_QUICK_PARTY_UNREADY_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_QUICK_PARTY_UNREADY_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_QUICK_PARTY_UNREADY_NTC::MyDTI nUserSession::CPacket_S2C_QUICK_PARTY_UNREADY_NTC::DTI("CPacket_S2C_QUICK_PARTY_UNREADY_NTC", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_QUICK_PARTY_UNREADY_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_QUICK_PARTY_UNREADY_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_RAID_BOSS_DAMAGE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_RAID_BOSS_DAMAGE_NOTICE::DTI;
}

inline nUserSession::CPacket_S2C_RAID_BOSS_DAMAGE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RAID_BOSS_DAMAGE_NOTICE::MyDTI nUserSession::CPacket_S2C_RAID_BOSS_DAMAGE_NOTICE::DTI("CPacket_S2C_RAID_BOSS_DAMAGE_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RAID_BOSS_DAMAGE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RAID_BOSS_DAMAGE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_RAID_BOSS_DEAD_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_RAID_BOSS_DEAD_NOTICE::DTI;
}

inline nUserSession::CPacket_S2C_RAID_BOSS_DEAD_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RAID_BOSS_DEAD_NOTICE::MyDTI nUserSession::CPacket_S2C_RAID_BOSS_DEAD_NOTICE::DTI("CPacket_S2C_RAID_BOSS_DEAD_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RAID_BOSS_DEAD_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RAID_BOSS_DEAD_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_RAID_BOSS_INFO_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_RAID_BOSS_INFO_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RAID_BOSS_INFO_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RAID_BOSS_INFO_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RAID_BOSS_INFO_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RAID_BOSS_INFO_NOTICE::MyDTI nUserSession::CPacket_S2C_RAID_BOSS_INFO_NOTICE::DTI("CPacket_S2C_RAID_BOSS_INFO_NOTICE", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RAID_BOSS_INFO_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RAID_BOSS_INFO_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::MyDTI nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::DTI("CPacket_S2C_RAID_BOSS_NOTICE", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RAID_BOSS_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RAID_BOSS_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_RAID_BOSS_PLAY_START_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_RAID_BOSS_PLAY_START_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RAID_BOSS_PLAY_START_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RAID_BOSS_PLAY_START_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RAID_BOSS_PLAY_START_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RAID_BOSS_PLAY_START_NOTICE::MyDTI nUserSession::CPacket_S2C_RAID_BOSS_PLAY_START_NOTICE::DTI("CPacket_S2C_RAID_BOSS_PLAY_START_NOTICE", &::CPacketDataBase::DTI, 272ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_RAID_BOSS_PLAY_START_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_RAID_BOSS_PLAY_START_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::MyDTI nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::DTI("CPacket_S2C_RAID_BOSS_POINT_NOTICE", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES::MyDTI nUserSession::CPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES::DTI("CPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RANDOM_STAGE_GET_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RANDOM_STAGE_GET_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RANDOM_STAGE_GET_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RANDOM_STAGE_GET_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RANDOM_STAGE_GET_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RANDOM_STAGE_GET_INFO_RES::MyDTI nUserSession::CPacket_S2C_RANDOM_STAGE_GET_INFO_RES::DTI("CPacket_S2C_RANDOM_STAGE_GET_INFO_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RANDOM_STAGE_GET_INFO_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RANDOM_STAGE_GET_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::MyDTI nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::DTI("CPacket_S2C_RANKING_BOARD_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::DTI;
}

void* nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::MyDTI nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::DTI("CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::DTI;
}

void* nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unRank) != 0) {
                if (::nPacket::Read(*pPacket, m_RankingData) != 0) {
                    if (::nPacket::Read(*pPacket, m_llModified) != 0) {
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

inline nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::MyDTI nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::DTI("CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::DTI;
}

void* nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unRank) != 0) {
                if (::nPacket::Read(*pPacket, m_RankingData) != 0) {
                    if (::nPacket::Read(*pPacket, m_llModified) != 0) {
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

inline nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::MyDTI nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::DTI("CPacket_S2C_RANKING_DATA_RANK_RES", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::MyDTI nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::DTI("CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) s32 nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::ReadPacket(CPacket* pPacket) {
    DDON_STUB("nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::ReadPacket")
    return {};
}

inline nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::MyDTI nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::DTI("CPacket_S2C_RECV_BINARY_MSG_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_REGISTER_FAVORITE_FRIEND_RES::getDTI() const {
    return nUserSession::CPacket_S2C_REGISTER_FAVORITE_FRIEND_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_REGISTER_FAVORITE_FRIEND_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_REGISTER_FAVORITE_FRIEND_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_REGISTER_FAVORITE_FRIEND_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_REGISTER_FAVORITE_FRIEND_RES::MyDTI nUserSession::CPacket_S2C_REGISTER_FAVORITE_FRIEND_RES::DTI("CPacket_S2C_REGISTER_FAVORITE_FRIEND_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_REGISTER_FAVORITE_FRIEND_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_REGISTER_FAVORITE_FRIEND_RES;
}

const MtDTI& nUserSession::CPacket_S2C_REGISTER_FAVORITE_WARP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_REGISTER_FAVORITE_WARP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_REGISTER_FAVORITE_WARP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_REGISTER_FAVORITE_WARP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_REGISTER_FAVORITE_WARP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_REGISTER_FAVORITE_WARP_RES::MyDTI nUserSession::CPacket_S2C_REGISTER_FAVORITE_WARP_RES::DTI("CPacket_S2C_REGISTER_FAVORITE_WARP_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_REGISTER_FAVORITE_WARP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_REGISTER_FAVORITE_WARP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_REGISTER_PRESET_ABILITY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_REGISTER_PRESET_ABILITY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_REGISTER_PRESET_ABILITY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_REGISTER_PRESET_ABILITY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_REGISTER_PRESET_ABILITY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_REGISTER_PRESET_ABILITY_RES::MyDTI nUserSession::CPacket_S2C_REGISTER_PRESET_ABILITY_RES::DTI("CPacket_S2C_REGISTER_PRESET_ABILITY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_REGISTER_PRESET_ABILITY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_REGISTER_PRESET_ABILITY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES::MyDTI nUserSession::CPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES::DTI("CPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES::MyDTI nUserSession::CPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES::DTI("CPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RELEASED_EMOTION_LIST_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RELEASED_EMOTION_LIST_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RELEASED_EMOTION_LIST_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RELEASED_EMOTION_LIST_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RELEASED_EMOTION_LIST_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RELEASED_EMOTION_LIST_GET_RES::MyDTI nUserSession::CPacket_S2C_RELEASED_EMOTION_LIST_GET_RES::DTI("CPacket_S2C_RELEASED_EMOTION_LIST_GET_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RELEASED_EMOTION_LIST_GET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RELEASED_EMOTION_LIST_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES::MyDTI nUserSession::CPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES::DTI("CPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJobID) != 0) {
                if (::nPacket::Read(*pPacket, m_unRestOrb) != 0) {
                    if (::nPacket::Read(*pPacket, m_TreeStatus.m_ucJobID) != 0) {
                        if (::nPacket::Read(*pPacket, m_TreeStatus.m_bIsReleased) != 0) {
                            if (::nPacket::Read(*pPacket, m_TreeStatus.m_fRate) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES::MyDTI nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES::DTI("CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unRestOrb) != 0) {
                if (::nPacket::Read(*pPacket, m_ucGainParamType) != 0) {
                    if (::nPacket::Read(*pPacket, m_unGainParamValue) != 0) {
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

inline nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES::MyDTI nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES::DTI("CPacket_S2C_RELEASE_ORB_ELEMENT_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RELEASE_ORB_ELEMENT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_unRestOrb) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucGainParamType) != 0) {
                        if (::nPacket::Read(*pPacket, m_unGainParamValue) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES::MyDTI nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES::DTI("CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::MyDTI nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::DTI("CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_RELEASE_WARP_POINT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RELEASE_WARP_POINT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RELEASE_WARP_POINT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RELEASE_WARP_POINT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RELEASE_WARP_POINT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RELEASE_WARP_POINT_RES::MyDTI nUserSession::CPacket_S2C_RELEASE_WARP_POINT_RES::DTI("CPacket_S2C_RELEASE_WARP_POINT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RELEASE_WARP_POINT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RELEASE_WARP_POINT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_REMOVE_BLACK_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_REMOVE_BLACK_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_REMOVE_BLACK_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_REMOVE_BLACK_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_REMOVE_BLACK_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_REMOVE_BLACK_LIST_RES::MyDTI nUserSession::CPacket_S2C_REMOVE_BLACK_LIST_RES::DTI("CPacket_S2C_REMOVE_BLACK_LIST_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_REMOVE_BLACK_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_REMOVE_BLACK_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_REMOVE_FRIEND_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_REMOVE_FRIEND_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_REMOVE_FRIEND_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_REMOVE_FRIEND_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_REMOVE_FRIEND_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_REMOVE_FRIEND_NTC::MyDTI nUserSession::CPacket_S2C_REMOVE_FRIEND_NTC::DTI("CPacket_S2C_REMOVE_FRIEND_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_REMOVE_FRIEND_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_REMOVE_FRIEND_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_REMOVE_FRIEND_RES::getDTI() const {
    return nUserSession::CPacket_S2C_REMOVE_FRIEND_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_REMOVE_FRIEND_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_REMOVE_FRIEND_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_REMOVE_FRIEND_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_REMOVE_FRIEND_RES::MyDTI nUserSession::CPacket_S2C_REMOVE_FRIEND_RES::DTI("CPacket_S2C_REMOVE_FRIEND_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_REMOVE_FRIEND_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_REMOVE_FRIEND_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_NOTICE::MyDTI nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_NOTICE::DTI("CPacket_S2C_RENTAL_PAWN_LOST_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_wstrPawnName) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucAdventureCount) != 0) {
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

inline nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES::MyDTI nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES::DTI("CPacket_S2C_RENTAL_PAWN_LOST_RES", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RENTAL_PAWN_LOST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RENT_REGISTERED_PAWN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RENT_REGISTERED_PAWN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RENT_REGISTERED_PAWN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RENT_REGISTERED_PAWN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RENT_REGISTERED_PAWN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RENT_REGISTERED_PAWN_RES::MyDTI nUserSession::CPacket_S2C_RENT_REGISTERED_PAWN_RES::DTI("CPacket_S2C_RENT_REGISTERED_PAWN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RENT_REGISTERED_PAWN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RENT_REGISTERED_PAWN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::DTI;
}

void* nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJobID) != 0) {
                if (::nPacket::Read(*pPacket, m_ReleaseElementList) != 0) {
                    if (::nPacket::Read(*pPacket, m_NewOrderIdList) != 0) {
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

inline nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::MyDTI nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::DTI("CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES;
}

const MtDTI& nUserSession::CPacket_S2C_REPORT_SITE_GET_ADDRESS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_REPORT_SITE_GET_ADDRESS_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_REPORT_SITE_GET_ADDRESS_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_REPORT_SITE_GET_ADDRESS_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_REPORT_SITE_GET_ADDRESS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_REPORT_SITE_GET_ADDRESS_RES::MyDTI nUserSession::CPacket_S2C_REPORT_SITE_GET_ADDRESS_RES::DTI("CPacket_S2C_REPORT_SITE_GET_ADDRESS_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_REPORT_SITE_GET_ADDRESS_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_REPORT_SITE_GET_ADDRESS_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RESERVE_SERVER_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RESERVE_SERVER_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RESERVE_SERVER_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RESERVE_SERVER_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RESERVE_SERVER_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RESERVE_SERVER_RES::MyDTI nUserSession::CPacket_S2C_RESERVE_SERVER_RES::DTI("CPacket_S2C_RESERVE_SERVER_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RESERVE_SERVER_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RESERVE_SERVER_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_CraftSkillList) != 0) {
                    if (::nPacket::Read(*pPacket, m_unCraftPoint) != 0) {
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

inline nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES::MyDTI nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES::DTI("CPacket_S2C_RESET_CRAFTPOINT_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_RESET_CRAFTPOINT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RESET_JOBPOINT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RESET_JOBPOINT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RESET_JOBPOINT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RESET_JOBPOINT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RESET_JOBPOINT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RESET_JOBPOINT_RES::MyDTI nUserSession::CPacket_S2C_RESET_JOBPOINT_RES::DTI("CPacket_S2C_RESET_JOBPOINT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RESET_JOBPOINT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RESET_JOBPOINT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_RETURN_RENTED_PAWN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_RETURN_RENTED_PAWN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_RETURN_RENTED_PAWN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_RETURN_RENTED_PAWN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_RETURN_RENTED_PAWN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_RETURN_RENTED_PAWN_RES::MyDTI nUserSession::CPacket_S2C_RETURN_RENTED_PAWN_RES::DTI("CPacket_S2C_RETURN_RENTED_PAWN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_RETURN_RENTED_PAWN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_RETURN_RENTED_PAWN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE::MyDTI nUserSession::CPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE::DTI("CPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_SELL_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SELL_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SELL_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SELL_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SELL_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SELL_ITEM_RES::MyDTI nUserSession::CPacket_S2C_SELL_ITEM_RES::DTI("CPacket_S2C_SELL_ITEM_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SELL_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SELL_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::MyDTI nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::DTI("CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES::MyDTI nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES::DTI("CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::MyDTI nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::DTI("CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES::MyDTI nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES::DTI("CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SEND_TELL_MSG_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_SEND_TELL_MSG_NOTICE::DTI;
}

inline nUserSession::CPacket_S2C_SEND_TELL_MSG_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SEND_TELL_MSG_NOTICE::MyDTI nUserSession::CPacket_S2C_SEND_TELL_MSG_NOTICE::DTI("CPacket_S2C_SEND_TELL_MSG_NOTICE", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SEND_TELL_MSG_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SEND_TELL_MSG_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_SEND_TELL_MSG_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SEND_TELL_MSG_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SEND_TELL_MSG_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SEND_TELL_MSG_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SEND_TELL_MSG_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SEND_TELL_MSG_RES::MyDTI nUserSession::CPacket_S2C_SEND_TELL_MSG_RES::DTI("CPacket_S2C_SEND_TELL_MSG_RES", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SEND_TELL_MSG_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SEND_TELL_MSG_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SERVER_UI_COMMAND_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SERVER_UI_COMMAND_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SERVER_UI_COMMAND_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SERVER_UI_COMMAND_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SERVER_UI_COMMAND_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SERVER_UI_COMMAND_RES::MyDTI nUserSession::CPacket_S2C_SERVER_UI_COMMAND_RES::DTI("CPacket_S2C_SERVER_UI_COMMAND_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SERVER_UI_COMMAND_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SERVER_UI_COMMAND_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SESSION_STATUS_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_SESSION_STATUS_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SESSION_STATUS_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SESSION_STATUS_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SESSION_STATUS_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SESSION_STATUS_NTC::MyDTI nUserSession::CPacket_S2C_SESSION_STATUS_NTC::DTI("CPacket_S2C_SESSION_STATUS_NTC", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SESSION_STATUS_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SESSION_STATUS_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_SET_ABILITY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_ABILITY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_ABILITY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_ABILITY_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_SET_ABILITY_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
                if (::nPacket::Read(*pPacket, m_unAbilityID) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucAbilityLv) != 0) {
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

inline nUserSession::CPacket_S2C_SET_ABILITY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_ABILITY_RES::MyDTI nUserSession::CPacket_S2C_SET_ABILITY_RES::DTI("CPacket_S2C_SET_ABILITY_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_ABILITY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_ABILITY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_ARISEN_PROFILE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_ARISEN_PROFILE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_ARISEN_PROFILE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_ARISEN_PROFILE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_ARISEN_PROFILE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_ARISEN_PROFILE_RES::MyDTI nUserSession::CPacket_S2C_SET_ARISEN_PROFILE_RES::DTI("CPacket_S2C_SET_ARISEN_PROFILE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_ARISEN_PROFILE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_ARISEN_PROFILE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC::MyDTI nUserSession::CPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC::DTI("CPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES::MyDTI nUserSession::CPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES::DTI("CPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES::MyDTI nUserSession::CPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES::DTI("CPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_CONTEXT_BASE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_SET_CONTEXT_BASE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_CONTEXT_BASE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_CONTEXT_BASE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_CONTEXT_BASE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_CONTEXT_BASE_NOTICE::MyDTI nUserSession::CPacket_S2C_SET_CONTEXT_BASE_NOTICE::DTI("CPacket_S2C_SET_CONTEXT_BASE_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_CONTEXT_BASE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_CONTEXT_BASE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_SET_CONTEXT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_SET_CONTEXT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_CONTEXT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_CONTEXT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_CONTEXT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_CONTEXT_NOTICE::MyDTI nUserSession::CPacket_S2C_SET_CONTEXT_NOTICE::DTI("CPacket_S2C_SET_CONTEXT_NOTICE", &::CPacketDataBase::DTI, 816ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_CONTEXT_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SET_CONTEXT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_SET_FAVORITE_PAWN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_FAVORITE_PAWN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_FAVORITE_PAWN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_FAVORITE_PAWN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_FAVORITE_PAWN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_FAVORITE_PAWN_RES::MyDTI nUserSession::CPacket_S2C_SET_FAVORITE_PAWN_RES::DTI("CPacket_S2C_SET_FAVORITE_PAWN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_FAVORITE_PAWN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_FAVORITE_PAWN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES::MyDTI nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES::DTI("CPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES::MyDTI nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES::DTI("CPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_ITEM_SORTDATA_BIN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_ITEM_SORTDATA_BIN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_ITEM_SORTDATA_BIN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_ITEM_SORTDATA_BIN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_ITEM_SORTDATA_BIN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_ITEM_SORTDATA_BIN_RES::MyDTI nUserSession::CPacket_S2C_SET_ITEM_SORTDATA_BIN_RES::DTI("CPacket_S2C_SET_ITEM_SORTDATA_BIN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_ITEM_SORTDATA_BIN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_ITEM_SORTDATA_BIN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_MATCHING_PROFILE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_MATCHING_PROFILE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_MATCHING_PROFILE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_MATCHING_PROFILE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_MATCHING_PROFILE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_MATCHING_PROFILE_RES::MyDTI nUserSession::CPacket_S2C_SET_MATCHING_PROFILE_RES::DTI("CPacket_S2C_SET_MATCHING_PROFILE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_MATCHING_PROFILE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_MATCHING_PROFILE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_MESSAGE_SET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_MESSAGE_SET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_MESSAGE_SET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_MESSAGE_SET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_MESSAGE_SET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_MESSAGE_SET_RES::MyDTI nUserSession::CPacket_S2C_SET_MESSAGE_SET_RES::DTI("CPacket_S2C_SET_MESSAGE_SET_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_MESSAGE_SET_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_MESSAGE_SET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_OBJECTIVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_OBJECTIVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_OBJECTIVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_OBJECTIVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_OBJECTIVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_OBJECTIVE_RES::MyDTI nUserSession::CPacket_S2C_SET_OBJECTIVE_RES::DTI("CPacket_S2C_SET_OBJECTIVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_OBJECTIVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_OBJECTIVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_OFF_ABILITY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_OFF_ABILITY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_OFF_ABILITY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_OFF_ABILITY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_OFF_ABILITY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_OFF_ABILITY_RES::MyDTI nUserSession::CPacket_S2C_SET_OFF_ABILITY_RES::DTI("CPacket_S2C_SET_OFF_ABILITY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_OFF_ABILITY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_OFF_ABILITY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_OFF_PAWN_ABILITY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_OFF_PAWN_ABILITY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_OFF_PAWN_ABILITY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_OFF_PAWN_ABILITY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_OFF_PAWN_ABILITY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_OFF_PAWN_ABILITY_RES::MyDTI nUserSession::CPacket_S2C_SET_OFF_PAWN_ABILITY_RES::DTI("CPacket_S2C_SET_OFF_PAWN_ABILITY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_OFF_PAWN_ABILITY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_OFF_PAWN_ABILITY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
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

inline nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES::MyDTI nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES::DTI("CPacket_S2C_SET_OFF_PAWN_SKILL_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_OFF_PAWN_SKILL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_OFF_SKILL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_OFF_SKILL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_OFF_SKILL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_OFF_SKILL_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_OFF_SKILL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_OFF_SKILL_RES::MyDTI nUserSession::CPacket_S2C_SET_OFF_SKILL_RES::DTI("CPacket_S2C_SET_OFF_SKILL_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_OFF_SKILL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_OFF_SKILL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE::MyDTI nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE::DTI("CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unStageId) != 0) {
                if (::nPacket::Read(*pPacket, m_Value.m_ulKey) != 0) {
                    if (::nPacket::Read(*pPacket, m_Value.m_ulValue) != 0) {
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

inline nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES::MyDTI nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES::DTI("CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_ONLINE_STATUS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_ONLINE_STATUS_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_ONLINE_STATUS_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_ONLINE_STATUS_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_ONLINE_STATUS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_ONLINE_STATUS_RES::MyDTI nUserSession::CPacket_S2C_SET_ONLINE_STATUS_RES::DTI("CPacket_S2C_SET_ONLINE_STATUS_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_ONLINE_STATUS_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_ONLINE_STATUS_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_unAbilityID) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucAbilityLv) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES::MyDTI nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES::DTI("CPacket_S2C_SET_PAWN_ABILITY_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_PAWN_ABILITY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES::DTI("CPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES::MyDTI nUserSession::CPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES::DTI("CPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PAWN_PROFILE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PAWN_PROFILE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PAWN_PROFILE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PAWN_PROFILE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_PAWN_PROFILE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PAWN_PROFILE_RES::MyDTI nUserSession::CPacket_S2C_SET_PAWN_PROFILE_RES::DTI("CPacket_S2C_SET_PAWN_PROFILE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PAWN_PROFILE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_PAWN_PROFILE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
                if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
                        if (::nPacket::Read(*pPacket, m_unSkillID) != 0) {
                            if (::nPacket::Read(*pPacket, m_ucSkillLv) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES::MyDTI nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES::DTI("CPacket_S2C_SET_PAWN_SKILL_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_PAWN_SKILL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PRESET_ABILITY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PRESET_ABILITY_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PRESET_ABILITY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PRESET_ABILITY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_PRESET_ABILITY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PRESET_ABILITY_LIST_RES::MyDTI nUserSession::CPacket_S2C_SET_PRESET_ABILITY_LIST_RES::DTI("CPacket_S2C_SET_PRESET_ABILITY_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PRESET_ABILITY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SET_PRESET_ABILITY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NAME_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NAME_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NAME_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NAME_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NAME_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NAME_RES::MyDTI nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NAME_RES::DTI("CPacket_S2C_SET_PRESET_ABILITY_NAME_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NAME_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NAME_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NTC::MyDTI nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NTC::DTI("CPacket_S2C_SET_PRESET_ABILITY_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SET_PRESET_ABILITY_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC::MyDTI nUserSession::CPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC::DTI("CPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_NOTICE::MyDTI nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_NOTICE::DTI("CPacket_S2C_SET_PRIORITY_QUEST_NOTICE", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::DTI;
}

void* nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::MyDTI nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::DTI("CPacket_S2C_SET_PRIORITY_QUEST_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_PRIORITY_QUEST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::DTI;
}

void* nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::MyDTI nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::DTI("CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_SET_RAID_BOSS_INFO_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_RAID_BOSS_INFO_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_RAID_BOSS_INFO_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_RAID_BOSS_INFO_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_RAID_BOSS_INFO_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_RAID_BOSS_INFO_RES::MyDTI nUserSession::CPacket_S2C_SET_RAID_BOSS_INFO_RES::DTI("CPacket_S2C_SET_RAID_BOSS_INFO_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_RAID_BOSS_INFO_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_RAID_BOSS_INFO_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_SHORTCUT_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_SHORTCUT_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_SHORTCUT_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_SHORTCUT_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SET_SHORTCUT_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_SHORTCUT_LIST_RES::MyDTI nUserSession::CPacket_S2C_SET_SHORTCUT_LIST_RES::DTI("CPacket_S2C_SET_SHORTCUT_LIST_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_SHORTCUT_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_SHORTCUT_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SET_SKILL_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SET_SKILL_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SET_SKILL_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SET_SKILL_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_SET_SKILL_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_ucSlotNo) != 0) {
                    if (::nPacket::Read(*pPacket, m_unSkillID) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucSkillLv) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_SET_SKILL_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SET_SKILL_RES::MyDTI nUserSession::CPacket_S2C_SET_SKILL_RES::DTI("CPacket_S2C_SET_SKILL_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SET_SKILL_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SET_SKILL_RES;
}

const MtDTI& nUserSession::CPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES::MyDTI nUserSession::CPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES::DTI("CPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::getDTI() const {
    return nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::DTI;
}

void* nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_usTotalStampNum) != 0) {
                if (::nPacket::Read(*pPacket, m_ucisRecieveBonusDaily) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucisRecieveBonusTotal) != 0) {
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

inline nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::MyDTI nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::DTI("CPacket_S2C_STAMP_BONUS_CHECK_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES;
}

const MtDTI& nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_usTotalStampNum) != 0) {
                if (::nPacket::Read(*pPacket, m_StampBonusDaily) != 0) {
                    if (::nPacket::Read(*pPacket, m_StampBonusTotal) != 0) {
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

inline nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::MyDTI nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::DTI("CPacket_S2C_STAMP_BONUS_GET_LIST_RES", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_STAMP_BONUS_RECIEVE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_STAMP_BONUS_RECIEVE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_STAMP_BONUS_RECIEVE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_STAMP_BONUS_RECIEVE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_STAMP_BONUS_RECIEVE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_STAMP_BONUS_RECIEVE_RES::MyDTI nUserSession::CPacket_S2C_STAMP_BONUS_RECIEVE_RES::DTI("CPacket_S2C_STAMP_BONUS_RECIEVE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_STAMP_BONUS_RECIEVE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_STAMP_BONUS_RECIEVE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unGold) != 0) {
                if (::nPacket::Read(*pPacket, m_EquipElementParamList) != 0) {
                    if (::nPacket::Read(*pPacket, m_CurrentEquip.m_wstrItemUID) != 0) {
                        if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_unCharacterId) != 0) {
                            if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_unPawnId) != 0) {
                                if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_ucEquipType) != 0) {
                                    if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_ucEquipSlotNo) != 0) {
                                        m_bIsReceived = true;
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES::MyDTI nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES::DTI("CPacket_S2C_START_ATTACH_ELEMENT_RES", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_START_ATTACH_ELEMENT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_START_CRAFT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_START_CRAFT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_START_CRAFT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_START_CRAFT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_START_CRAFT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_START_CRAFT_RES::MyDTI nUserSession::CPacket_S2C_START_CRAFT_RES::DTI("CPacket_S2C_START_CRAFT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_START_CRAFT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_START_CRAFT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_START_DEATH_PENALTY_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_START_DEATH_PENALTY_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_START_DEATH_PENALTY_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_START_DEATH_PENALTY_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_START_DEATH_PENALTY_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_START_DEATH_PENALTY_NOTICE::MyDTI nUserSession::CPacket_S2C_START_DEATH_PENALTY_NOTICE::DTI("CPacket_S2C_START_DEATH_PENALTY_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_START_DEATH_PENALTY_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_START_DEATH_PENALTY_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE::MyDTI nUserSession::CPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE::DTI("CPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unGold) != 0) {
                if (::nPacket::Read(*pPacket, m_EquipElementParamList) != 0) {
                    if (::nPacket::Read(*pPacket, m_CurrentEquip.m_wstrItemUID) != 0) {
                        if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_unCharacterId) != 0) {
                            if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_unPawnId) != 0) {
                                if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_ucEquipType) != 0) {
                                    if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_ucEquipSlotNo) != 0) {
                                        m_bIsReceived = true;
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES::MyDTI nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES::DTI("CPacket_S2C_START_DETACH_ELEMENT_RES", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_START_DETACH_ELEMENT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_START_EQUIP_COLOR_CHANGE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_START_EQUIP_COLOR_CHANGE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_START_EQUIP_COLOR_CHANGE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_START_EQUIP_COLOR_CHANGE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_START_EQUIP_COLOR_CHANGE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_START_EQUIP_COLOR_CHANGE_RES::MyDTI nUserSession::CPacket_S2C_START_EQUIP_COLOR_CHANGE_RES::DTI("CPacket_S2C_START_EQUIP_COLOR_CHANGE_RES", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_START_EQUIP_COLOR_CHANGE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_START_EQUIP_COLOR_CHANGE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_wstrGradeUpItemUID) != 0) {
                if (::nPacket::Read(*pPacket, m_unGradeUpItemID) != 0) {
                    if (::nPacket::Read(*pPacket, m_GradeUpItemIDList) != 0) {
                        if (::nPacket::Read(*pPacket, m_unAddEquipPoint) != 0) {
                            if (::nPacket::Read(*pPacket, m_unTotalEquipPoint) != 0) {
                                if (::nPacket::Read(*pPacket, m_unEquipGrade) != 0) {
                                    if (::nPacket::Read(*pPacket, m_unGold) != 0) {
                                        if (::nPacket::Read(*pPacket, m_bIsGreatSuccess) != 0) {
                                            if (::nPacket::Read(*pPacket, m_CurrentEquip.m_wstrItemUID) != 0) {
                                                if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_unCharacterId) != 0) {
                                                    if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_unPawnId) != 0) {
                                                        if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_ucEquipType) != 0) {
                                                            if (::nPacket::Read(*pPacket, m_CurrentEquip.m_EquipSlot.m_ucEquipSlotNo) != 0) {
                                                                if (::nPacket::Read(*pPacket, m_unBeforeItemID) != 0) {
                                                                    m_bIsReceived = true;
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
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES::MyDTI nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES::DTI("CPacket_S2C_START_EQUIP_GRADE_UP_RES", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_START_LANTERN_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_START_LANTERN_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_START_LANTERN_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_START_LANTERN_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_START_LANTERN_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_START_LANTERN_NOTICE::MyDTI nUserSession::CPacket_S2C_START_LANTERN_NOTICE::DTI("CPacket_S2C_START_LANTERN_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_START_LANTERN_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_START_LANTERN_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_START_LANTERN_OTHER_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_START_LANTERN_OTHER_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_START_LANTERN_OTHER_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_START_LANTERN_OTHER_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_START_LANTERN_OTHER_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_START_LANTERN_OTHER_NOTICE::MyDTI nUserSession::CPacket_S2C_START_LANTERN_OTHER_NOTICE::DTI("CPacket_S2C_START_LANTERN_OTHER_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_START_LANTERN_OTHER_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_START_LANTERN_OTHER_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_STAY_INN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_STAY_INN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_STAY_INN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_STAY_INN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_STAY_INN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_STAY_INN_RES::MyDTI nUserSession::CPacket_S2C_STAY_INN_RES::DTI("CPacket_S2C_STAY_INN_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_STAY_INN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_STAY_INN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_STAY_PENALTY_HEAL_INN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_STAY_PENALTY_HEAL_INN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_STAY_PENALTY_HEAL_INN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_STAY_PENALTY_HEAL_INN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_STAY_PENALTY_HEAL_INN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_STAY_PENALTY_HEAL_INN_RES::MyDTI nUserSession::CPacket_S2C_STAY_PENALTY_HEAL_INN_RES::DTI("CPacket_S2C_STAY_PENALTY_HEAL_INN_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_STAY_PENALTY_HEAL_INN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_STAY_PENALTY_HEAL_INN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::DTI;
}

void* nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::MyDTI nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::DTI("CPacket_S2C_SUPPORT_POINT_GET_RATE_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::DTI;
}

void* nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::MyDTI nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::DTI("CPacket_S2C_SUPPORT_POINT_USE_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SWITCH_STORAGE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_SWITCH_STORAGE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SWITCH_STORAGE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SWITCH_STORAGE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SWITCH_STORAGE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SWITCH_STORAGE_NTC::MyDTI nUserSession::CPacket_S2C_SWITCH_STORAGE_NTC::DTI("CPacket_S2C_SWITCH_STORAGE_NTC", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SWITCH_STORAGE_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SWITCH_STORAGE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_SYSTEM_MAIL_DELETE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SYSTEM_MAIL_DELETE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SYSTEM_MAIL_DELETE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SYSTEM_MAIL_DELETE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SYSTEM_MAIL_DELETE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SYSTEM_MAIL_DELETE_RES::MyDTI nUserSession::CPacket_S2C_SYSTEM_MAIL_DELETE_RES::DTI("CPacket_S2C_SYSTEM_MAIL_DELETE_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SYSTEM_MAIL_DELETE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SYSTEM_MAIL_DELETE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_ullId) != 0) {
                if (::nPacket::Read(*pPacket, m_AttachmentList.m_ItemList) != 0) {
                    if (::nPacket::Read(*pPacket, m_AttachmentList.m_GPList) != 0) {
                        if (::nPacket::Read(*pPacket, m_AttachmentList.m_OptionCourseList) != 0) {
                            if (::nPacket::Read(*pPacket, m_AttachmentList.m_LegendPawnList) != 0) {
                                m_bIsReceived = true;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES::MyDTI nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES::DTI("CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES", &::CPacketDataBase::DTI, 168ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES::MyDTI nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES::DTI("CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES::MyDTI nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES::DTI("CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES::MyDTI nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES::DTI("CPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES::MyDTI nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES::DTI("CPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::getDTI() const {
    return nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::DTI;
}

void* nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::MyDTI nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::DTI("CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES", &::CPacketDataBase::DTI, 184ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES;
}

const MtDTI& nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC::MyDTI nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC::DTI("CPacket_S2C_SYSTEM_MAIL_SEND_NTC", &::CPacketDataBase::DTI, 120ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE::MyDTI nUserSession::CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE::DTI("CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE", &::CPacketDataBase::DTI, 192ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_TIME_UPDATE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_TIME_UPDATE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_TIME_UPDATE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_TIME_UPDATE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_TIME_UPDATE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_TIME_UPDATE_NOTICE::MyDTI nUserSession::CPacket_S2C_TIME_UPDATE_NOTICE::DTI("CPacket_S2C_TIME_UPDATE_NOTICE", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_TIME_UPDATE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_TIME_UPDATE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::DTI;
}

void* nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::MyDTI nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::DTI("CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_TRANING_ROOM_SET_ENEMY_RES::getDTI() const {
    return nUserSession::CPacket_S2C_TRANING_ROOM_SET_ENEMY_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_TRANING_ROOM_SET_ENEMY_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_TRANING_ROOM_SET_ENEMY_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_TRANING_ROOM_SET_ENEMY_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_TRANING_ROOM_SET_ENEMY_RES::MyDTI nUserSession::CPacket_S2C_TRANING_ROOM_SET_ENEMY_RES::DTI("CPacket_S2C_TRANING_ROOM_SET_ENEMY_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_TRANING_ROOM_SET_ENEMY_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_TRANING_ROOM_SET_ENEMY_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES::DTI("CPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES::DTI("CPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE::DTI("CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
            if (::nPacket::Read(*pPacket, m_unAddJobPoint) != 0) {
                if (::nPacket::Read(*pPacket, m_unExtraBonusPoint) != 0) {
                    if (::nPacket::Read(*pPacket, m_unTotalJobPoint) != 0) {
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

inline nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE::DTI("CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_EDIT_PARAM_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_EDIT_PARAM_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_EDIT_PARAM_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_EDIT_PARAM_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_EDIT_PARAM_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_EDIT_PARAM_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_EDIT_PARAM_NOTICE::DTI("CPacket_S2C_UPDATE_EDIT_PARAM_NOTICE", &::CPacketDataBase::DTI, 168ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_EDIT_PARAM_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_EDIT_PARAM_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterId) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnId) != 0) {
                if (::nPacket::Read(*pPacket, m_ucEquipType) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucEquipSlot) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucColor) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE::DTI("CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterId) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnId) != 0) {
                if (::nPacket::Read(*pPacket, m_ucEquipType) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucEquipSlot) != 0) {
                        if (::nPacket::Read(*pPacket, m_EquipElementParamList) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE::DTI("CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterId) != 0) {
            if (::nPacket::Read(*pPacket, m_unPawnId) != 0) {
                if (::nPacket::Read(*pPacket, m_ucEquipType) != 0) {
                    if (::nPacket::Read(*pPacket, m_ucEquipSlot) != 0) {
                        if (::nPacket::Read(*pPacket, m_unItemID) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE::DTI("CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unCharacterID) != 0) {
            if (::nPacket::Read(*pPacket, m_bHideHead) != 0) {
                if (::nPacket::Read(*pPacket, m_bHideLantern) != 0) {
                    if (::nPacket::Read(*pPacket, m_bHidePawnHead) != 0) {
                        if (::nPacket::Read(*pPacket, m_bHidePawnLantern) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE::DTI("CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES::DTI("CPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_RES::DTI("CPacket_S2C_UPDATE_EQUIP_PRESET_RES", &::CPacketDataBase::DTI, 120ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_EQUIP_PRESET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_EXP_MODE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_EXP_MODE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_EXP_MODE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_EXP_MODE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_EXP_MODE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_EXP_MODE_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_EXP_MODE_RES::DTI("CPacket_S2C_UPDATE_EXP_MODE_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_EXP_MODE_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_EXP_MODE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES::DTI("CPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES::DTI("CPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES::DTI("CPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES::DTI("CPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE::DTI("CPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES::DTI("CPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_unPawnID) != 0) {
            if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
                if (::nPacket::Read(*pPacket, m_unAddJobPoint) != 0) {
                    if (::nPacket::Read(*pPacket, m_unExtraBonusPoint) != 0) {
                        if (::nPacket::Read(*pPacket, m_unTotalJobPoint) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE::DTI("CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE::DTI("CPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES::DTI("CPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES::MyDTI nUserSession::CPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES::DTI("CPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_ucJob) != 0) {
            if (::nPacket::Read(*pPacket, m_unUpdatePoint) != 0) {
                if (::nPacket::Read(*pPacket, m_unExtraBonusPoint) != 0) {
                    if (::nPacket::Read(*pPacket, m_unTotalPoint) != 0) {
                        if (::nPacket::Read(*pPacket, m_ucType) != 0) {
                            m_bIsReceived = true;
                            return 1;
                        }
                    }
                }
            }
        }
        return m_usError != 0;
    } else {
        return 0;
    }
}

inline nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE::DTI("CPacket_S2C_UPDATE_PLAY_POINT_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_PLAY_POINT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE::DTI("CPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* nUserSession::CPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE::MyDTI::newInstance() const {
    DDON_STUB("nUserSession::CPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& nUserSession::CPacket_S2C_UPDATE_REVIVE_POINT_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_UPDATE_REVIVE_POINT_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_UPDATE_REVIVE_POINT_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_UPDATE_REVIVE_POINT_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_UPDATE_REVIVE_POINT_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_UPDATE_REVIVE_POINT_NOTICE::MyDTI nUserSession::CPacket_S2C_UPDATE_REVIVE_POINT_NOTICE::DTI("CPacket_S2C_UPDATE_REVIVE_POINT_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_UPDATE_REVIVE_POINT_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_UPDATE_REVIVE_POINT_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_URL_GET_LIST_RES::getDTI() const {
    return nUserSession::CPacket_S2C_URL_GET_LIST_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_URL_GET_LIST_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_URL_GET_LIST_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_URL_GET_LIST_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_URL_GET_LIST_RES::MyDTI nUserSession::CPacket_S2C_URL_GET_LIST_RES::DTI("CPacket_S2C_URL_GET_LIST_RES", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_URL_GET_LIST_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_URL_GET_LIST_RES;
}

const MtDTI& nUserSession::CPacket_S2C_USER_LIST_JOIN_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_USER_LIST_JOIN_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_USER_LIST_JOIN_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_USER_LIST_JOIN_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_USER_LIST_JOIN_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_USER_LIST_JOIN_NTC::MyDTI nUserSession::CPacket_S2C_USER_LIST_JOIN_NTC::DTI("CPacket_S2C_USER_LIST_JOIN_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_USER_LIST_JOIN_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_USER_LIST_JOIN_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_USER_LIST_LEAVE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_USER_LIST_LEAVE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_USER_LIST_LEAVE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_USER_LIST_LEAVE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_USER_LIST_LEAVE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_USER_LIST_LEAVE_NTC::MyDTI nUserSession::CPacket_S2C_USER_LIST_LEAVE_NTC::DTI("CPacket_S2C_USER_LIST_LEAVE_NTC", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_USER_LIST_LEAVE_NTC::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_USER_LIST_LEAVE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_USER_LIST_MAX_NUM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_USER_LIST_MAX_NUM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_USER_LIST_MAX_NUM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_USER_LIST_MAX_NUM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_USER_LIST_MAX_NUM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_USER_LIST_MAX_NUM_RES::MyDTI nUserSession::CPacket_S2C_USER_LIST_MAX_NUM_RES::DTI("CPacket_S2C_USER_LIST_MAX_NUM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_USER_LIST_MAX_NUM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_USER_LIST_MAX_NUM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_USE_BAG_ITEM_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_USE_BAG_ITEM_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_USE_BAG_ITEM_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_USE_BAG_ITEM_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_USE_BAG_ITEM_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_USE_BAG_ITEM_NOTICE::MyDTI nUserSession::CPacket_S2C_USE_BAG_ITEM_NOTICE::DTI("CPacket_S2C_USE_BAG_ITEM_NOTICE", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_USE_BAG_ITEM_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_USE_BAG_ITEM_NOTICE;
}

const MtDTI& nUserSession::CPacket_S2C_USE_BAG_ITEM_RES::getDTI() const {
    return nUserSession::CPacket_S2C_USE_BAG_ITEM_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_USE_BAG_ITEM_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_USE_BAG_ITEM_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_USE_BAG_ITEM_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_USE_BAG_ITEM_RES::MyDTI nUserSession::CPacket_S2C_USE_BAG_ITEM_RES::DTI("CPacket_S2C_USE_BAG_ITEM_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_USE_BAG_ITEM_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_USE_BAG_ITEM_RES;
}

const MtDTI& nUserSession::CPacket_S2C_USE_JOB_ITEMS_RES::getDTI() const {
    return nUserSession::CPacket_S2C_USE_JOB_ITEMS_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_USE_JOB_ITEMS_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_USE_JOB_ITEMS_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_USE_JOB_ITEMS_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_USE_JOB_ITEMS_RES::MyDTI nUserSession::CPacket_S2C_USE_JOB_ITEMS_RES::DTI("CPacket_S2C_USE_JOB_ITEMS_RES", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_USE_JOB_ITEMS_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_USE_JOB_ITEMS_RES;
}

const MtDTI& nUserSession::CPacket_S2C_WARP_RES::getDTI() const {
    return nUserSession::CPacket_S2C_WARP_RES::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_WARP_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_WARP_RES::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_WARP_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_WARP_RES::MyDTI nUserSession::CPacket_S2C_WARP_RES::DTI("CPacket_S2C_WARP_RES", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_WARP_RES::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_WARP_RES;
}

const MtDTI& nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::getDTI() const {
    return nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::DTI;
}

void* nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::operator new(size_t sz, u32 align) {
    return ::nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::getAllocator()->memAlloc(sz, align, ::nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::DTI.getID());
}

__attribute__((weak)) void nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::getAllocator()->memFree(p_addr);
}

s32 nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::ReadPacket(CPacket* pPacket) {
    if (::nPacket::Read(*pPacket, m_usError) != 0) {
        if (::nPacket::Read(*pPacket, m_nResult) != 0) {
            if (::nPacket::Read(*pPacket, m_unIntervalGameHour) != 0) {
                if (::nPacket::Read(*pPacket, m_unGameDayToEarthMin) != 0) {
                    if (::nPacket::Read(*pPacket, m_ForecastList) != 0) {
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

inline nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::MyDTI nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::DTI("CPacket_S2C_WEATHER_FORECAST_GET_RES", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES;
}

const MtDTI& nUserSession::CPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC::getDTI() const {
    return nUserSession::CPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC::MyDTI nUserSession::CPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC::DTI("CPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) ::nUserSession::CPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC;
}

const MtDTI& nUserSession::CPacket_S2C_WEATHER_UPDATE_NOTICE::getDTI() const {
    return nUserSession::CPacket_S2C_WEATHER_UPDATE_NOTICE::DTI;
}

__attribute__((weak)) void nUserSession::CPacket_S2C_WEATHER_UPDATE_NOTICE::operator delete(void* p_addr) {
    ::nUserSession::CPacket_S2C_WEATHER_UPDATE_NOTICE::getAllocator()->memFree(p_addr);
}

inline nUserSession::CPacket_S2C_WEATHER_UPDATE_NOTICE::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nUserSession::CPacket_S2C_WEATHER_UPDATE_NOTICE::MyDTI nUserSession::CPacket_S2C_WEATHER_UPDATE_NOTICE::DTI("CPacket_S2C_WEATHER_UPDATE_NOTICE", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* nUserSession::CPacket_S2C_WEATHER_UPDATE_NOTICE::MyDTI::newInstance() const {
    return new (16u) ::nUserSession::CPacket_S2C_WEATHER_UPDATE_NOTICE;
}

