// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Pawn.h"
#include "CharacterCommon.h"
#include "CharacterEdit.h"
#include "Community.h"
#include "Item.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtMemoryAllocator.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataFreeRentalPawnList::getDTI() const {
    return CDataFreeRentalPawnList::DTI;
}

void* CDataFreeRentalPawnList::operator new(size_t sz, u32 align) {
    return CDataFreeRentalPawnList::getAllocator()->memAlloc(sz, align, CDataFreeRentalPawnList::DTI.getID());
}

__attribute__((weak)) void CDataFreeRentalPawnList::operator delete(void* p_addr) {
    CDataFreeRentalPawnList::getAllocator()->memFree(p_addr);
}

inline CDataFreeRentalPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataFreeRentalPawnList::MyDTI CDataFreeRentalPawnList::DTI("CDataFreeRentalPawnList", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* CDataFreeRentalPawnList::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataFreeRentalPawnList;
}

const MtDTI& CDataLostPawnList::getDTI() const {
    return CDataLostPawnList::DTI;
}

void* CDataLostPawnList::operator new(size_t sz, u32 align) {
    return CDataLostPawnList::getAllocator()->memAlloc(sz, align, CDataLostPawnList::DTI.getID());
}

__attribute__((weak)) void CDataLostPawnList::operator delete(void* p_addr) {
    CDataLostPawnList::getAllocator()->memFree(p_addr);
}

inline CDataLostPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLostPawnList::MyDTI CDataLostPawnList::DTI("CDataLostPawnList", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

MtObject* CDataLostPawnList::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataLostPawnList;
}

const MtDTI& CDataNoraPawnInfo::getDTI() const {
    return CDataNoraPawnInfo::DTI;
}

__attribute__((weak)) void CDataNoraPawnInfo::operator delete(void* p_addr) {
    CDataNoraPawnInfo::getAllocator()->memFree(p_addr);
}

inline CDataNoraPawnInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataNoraPawnInfo::MyDTI CDataNoraPawnInfo::DTI("CDataNoraPawnInfo", &::CPacketDataBase::DTI, 200ul, 0u, 0u);

MtObject* CDataNoraPawnInfo::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataNoraPawnInfo;
}

const MtDTI& CDataPartnerPawnData::getDTI() const {
    return CDataPartnerPawnData::DTI;
}

__attribute__((weak)) void CDataPartnerPawnData::operator delete(void* p_addr) {
    CDataPartnerPawnData::getAllocator()->memFree(p_addr);
}

inline CDataPartnerPawnData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartnerPawnData::MyDTI CDataPartnerPawnData::DTI("CDataPartnerPawnData", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* CDataPartnerPawnData::MyDTI::newInstance() const {
    return new (16u) CDataPartnerPawnData;
}

const MtDTI& CDataPartnerPawnReward::getDTI() const {
    return CDataPartnerPawnReward::DTI;
}

void* CDataPartnerPawnReward::operator new(size_t sz, u32 align) {
    return CDataPartnerPawnReward::getAllocator()->memAlloc(sz, align, CDataPartnerPawnReward::DTI.getID());
}

__attribute__((weak)) void CDataPartnerPawnReward::operator delete(void* p_addr) {
    CDataPartnerPawnReward::getAllocator()->memFree(p_addr);
}

inline CDataPartnerPawnReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartnerPawnReward::MyDTI CDataPartnerPawnReward::DTI("CDataPartnerPawnReward", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* CDataPartnerPawnReward::MyDTI::newInstance() const {
    return new (16u) CDataPartnerPawnReward;
}

const MtDTI& CDataPartnerPawnRewardParam::getDTI() const {
    return CDataPartnerPawnRewardParam::DTI;
}

__attribute__((weak)) void CDataPartnerPawnRewardParam::operator delete(void* p_addr) {
    CDataPartnerPawnRewardParam::getAllocator()->memFree(p_addr);
}

inline CDataPartnerPawnRewardParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartnerPawnRewardParam::MyDTI CDataPartnerPawnRewardParam::DTI("CDataPartnerPawnRewardParam", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataPartnerPawnRewardParam::MyDTI::newInstance() const {
    return new (16u) CDataPartnerPawnRewardParam;
}

const MtDTI& CDataPawnCraftData::getDTI() const {
    return CDataPawnCraftData::DTI;
}

__attribute__((weak)) void CDataPawnCraftData::operator delete(void* p_addr) {
    CDataPawnCraftData::getAllocator()->memFree(p_addr);
}

inline CDataPawnCraftData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnCraftData::MyDTI CDataPawnCraftData::DTI("CDataPawnCraftData", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* CDataPawnCraftData::MyDTI::newInstance() const {
    DDON_STUB("CDataPawnCraftData::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& CDataPawnCraftSkill::getDTI() const {
    return CDataPawnCraftSkill::DTI;
}

void* CDataPawnCraftSkill::operator new(size_t sz, u32 align) {
    return CDataPawnCraftSkill::getAllocator()->memAlloc(sz, align, CDataPawnCraftSkill::DTI.getID());
}

__attribute__((weak)) void CDataPawnCraftSkill::operator delete(void* p_addr) {
    CDataPawnCraftSkill::getAllocator()->memFree(p_addr);
}

inline CDataPawnCraftSkill::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnCraftSkill::MyDTI CDataPawnCraftSkill::DTI("CDataPawnCraftSkill", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataPawnCraftSkill::MyDTI::newInstance() const {
    return new (16u) CDataPawnCraftSkill;
}

const MtDTI& CDataPawnFeedback::getDTI() const {
    return CDataPawnFeedback::DTI;
}

void* CDataPawnFeedback::operator new(size_t sz, u32 align) {
    return CDataPawnFeedback::getAllocator()->memAlloc(sz, align, CDataPawnFeedback::DTI.getID());
}

__attribute__((weak)) void CDataPawnFeedback::operator delete(void* p_addr) {
    CDataPawnFeedback::getAllocator()->memFree(p_addr);
}

inline CDataPawnFeedback::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnFeedback::MyDTI CDataPawnFeedback::DTI("CDataPawnFeedback", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataPawnFeedback::MyDTI::newInstance() const {
    return new (16u) CDataPawnFeedback;
}

const MtDTI& CDataPawnHistory::getDTI() const {
    return CDataPawnHistory::DTI;
}

void* CDataPawnHistory::operator new(size_t sz, u32 align) {
    return CDataPawnHistory::getAllocator()->memAlloc(sz, align, CDataPawnHistory::DTI.getID());
}

__attribute__((weak)) void CDataPawnHistory::operator delete(void* p_addr) {
    CDataPawnHistory::getAllocator()->memFree(p_addr);
}

inline CDataPawnHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnHistory::MyDTI CDataPawnHistory::DTI("CDataPawnHistory", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

MtObject* CDataPawnHistory::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataPawnHistory;
}

const MtDTI& CDataPawnHp::getDTI() const {
    return CDataPawnHp::DTI;
}

void* CDataPawnHp::operator new(size_t sz, u32 align) {
    return CDataPawnHp::getAllocator()->memAlloc(sz, align, CDataPawnHp::DTI.getID());
}

__attribute__((weak)) void CDataPawnHp::operator delete(void* p_addr) {
    CDataPawnHp::getAllocator()->memFree(p_addr);
}

inline CDataPawnHp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnHp::MyDTI CDataPawnHp::DTI("CDataPawnHp", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataPawnHp::MyDTI::newInstance() const {
    return new (16u) CDataPawnHp;
}

const MtDTI& CDataPawnInfo::getDTI() const {
    return CDataPawnInfo::DTI;
}

__attribute__((weak)) void CDataPawnInfo::operator delete(void* p_addr) {
    CDataPawnInfo::getAllocator()->memFree(p_addr);
}

inline CDataPawnInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnInfo::MyDTI CDataPawnInfo::DTI("CDataPawnInfo", &::CPacketDataBase::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* CDataPawnInfo::MyDTI::newInstance() const {
    DDON_STUB("CDataPawnInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& CDataPawnList::getDTI() const {
    return CDataPawnList::DTI;
}

void* CDataPawnList::operator new(size_t sz, u32 align) {
    return CDataPawnList::getAllocator()->memAlloc(sz, align, CDataPawnList::DTI.getID());
}

__attribute__((weak)) void CDataPawnList::operator delete(void* p_addr) {
    CDataPawnList::getAllocator()->memFree(p_addr);
}

inline CDataPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnList::MyDTI CDataPawnList::DTI("CDataPawnList", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

MtObject* CDataPawnList::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataPawnList;
}

const MtDTI& CDataPawnListData::getDTI() const {
    return CDataPawnListData::DTI;
}

__attribute__((weak)) void CDataPawnListData::operator delete(void* p_addr) {
    CDataPawnListData::getAllocator()->memFree(p_addr);
}

inline CDataPawnListData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnListData::MyDTI CDataPawnListData::DTI("CDataPawnListData", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* CDataPawnListData::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataPawnListData;
}

const MtDTI& CDataPawnName::getDTI() const {
    return CDataPawnName::DTI;
}

__attribute__((weak)) void CDataPawnName::operator delete(void* p_addr) {
    CDataPawnName::getAllocator()->memFree(p_addr);
}

inline CDataPawnName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnName::MyDTI CDataPawnName::DTI("CDataPawnName", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataPawnName::MyDTI::newInstance() const {
    return new (16u) CDataPawnName;
}

const MtDTI& CDataPawnProfile::getDTI() const {
    return CDataPawnProfile::DTI;
}

__attribute__((weak)) void CDataPawnProfile::operator delete(void* p_addr) {
    CDataPawnProfile::getAllocator()->memFree(p_addr);
}

inline CDataPawnProfile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnProfile::MyDTI CDataPawnProfile::DTI("CDataPawnProfile", &::CPacketDataBase::DTI, 112ul, 0u, 0u);

MtObject* CDataPawnProfile::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataPawnProfile;
}

const MtDTI& CDataPawnReaction::getDTI() const {
    return CDataPawnReaction::DTI;
}

void* CDataPawnReaction::operator new(size_t sz, u32 align) {
    return CDataPawnReaction::getAllocator()->memAlloc(sz, align, CDataPawnReaction::DTI.getID());
}

__attribute__((weak)) void CDataPawnReaction::operator delete(void* p_addr) {
    CDataPawnReaction::getAllocator()->memFree(p_addr);
}

inline CDataPawnReaction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnReaction::MyDTI CDataPawnReaction::DTI("CDataPawnReaction", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataPawnReaction::MyDTI::newInstance() const {
    return new (16u) CDataPawnReaction;
}

const MtDTI& CDataPawnTotalScore::getDTI() const {
    return CDataPawnTotalScore::DTI;
}

__attribute__((weak)) void CDataPawnTotalScore::operator delete(void* p_addr) {
    CDataPawnTotalScore::getAllocator()->memFree(p_addr);
}

inline CDataPawnTotalScore::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnTotalScore::MyDTI CDataPawnTotalScore::DTI("CDataPawnTotalScore", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* CDataPawnTotalScore::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataPawnTotalScore;
}

const MtDTI& CDataRegisterdPawnList::getDTI() const {
    return CDataRegisterdPawnList::DTI;
}

void* CDataRegisterdPawnList::operator new(size_t sz, u32 align) {
    return CDataRegisterdPawnList::getAllocator()->memAlloc(sz, align, CDataRegisterdPawnList::DTI.getID());
}

__attribute__((weak)) void CDataRegisterdPawnList::operator delete(void* p_addr) {
    CDataRegisterdPawnList::getAllocator()->memFree(p_addr);
}

inline CDataRegisterdPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRegisterdPawnList::MyDTI CDataRegisterdPawnList::DTI("CDataRegisterdPawnList", &::CPacketDataBase::DTI, 112ul, 0u, 0u);

MtObject* CDataRegisterdPawnList::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataRegisterdPawnList;
}

const MtDTI& CDataRentedPawnList::getDTI() const {
    return CDataRentedPawnList::DTI;
}

void* CDataRentedPawnList::operator new(size_t sz, u32 align) {
    return CDataRentedPawnList::getAllocator()->memAlloc(sz, align, CDataRentedPawnList::DTI.getID());
}

__attribute__((weak)) void CDataRentedPawnList::operator delete(void* p_addr) {
    CDataRentedPawnList::getAllocator()->memFree(p_addr);
}

inline CDataRentedPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRentedPawnList::MyDTI CDataRentedPawnList::DTI("CDataRentedPawnList", &::CPacketDataBase::DTI, 112ul, 0u, 0u);

MtObject* CDataRentedPawnList::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataRentedPawnList;
}

const MtDTI& CDataUnlockPawnTalk::getDTI() const {
    return CDataUnlockPawnTalk::DTI;
}

void* CDataUnlockPawnTalk::operator new(size_t sz, u32 align) {
    return CDataUnlockPawnTalk::getAllocator()->memAlloc(sz, align, CDataUnlockPawnTalk::DTI.getID());
}

__attribute__((weak)) void CDataUnlockPawnTalk::operator delete(void* p_addr) {
    CDataUnlockPawnTalk::getAllocator()->memFree(p_addr);
}

inline CDataUnlockPawnTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataUnlockPawnTalk::MyDTI CDataUnlockPawnTalk::DTI("CDataUnlockPawnTalk", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataUnlockPawnTalk::MyDTI::newInstance() const {
    return new (16u) CDataUnlockPawnTalk;
}

