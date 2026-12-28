// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Achievement.h"
#include "Mail.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataAchievementIdentifier::MyDTI::newInstance() const {
    return new (16u) CDataAchievementIdentifier;
}

void CDataAchievementIdentifier::operator delete(void* p_addr) {
    CDataAchievementIdentifier::getAllocator()->memFree(p_addr);
}

MtObject* CDataAchievementProgress::MyDTI::newInstance() const {
    return new (16u) CDataAchievementProgress;
}

void* CDataAchievementProgress::operator new(size_t sz, u32 align) {
    return CDataAchievementProgress::getAllocator()->memAlloc(sz, align, CDataAchievementProgress::DTI.getID());
}

void CDataAchievementProgress::operator delete(void* p_addr) {
    CDataAchievementProgress::getAllocator()->memFree(p_addr);
}

MtObject* CDataAchievementRewardProgress::MyDTI::newInstance() const {
    return new (16u) CDataAchievementRewardProgress;
}

void* CDataAchievementRewardProgress::operator new(size_t sz, u32 align) {
    return CDataAchievementRewardProgress::getAllocator()->memAlloc(sz, align, CDataAchievementRewardProgress::DTI.getID());
}

void CDataAchievementRewardProgress::operator delete(void* p_addr) {
    CDataAchievementRewardProgress::getAllocator()->memFree(p_addr);
}

MtObject* CDataAchievementFurnitureReward::MyDTI::newInstance() const {
    return new (16u) CDataAchievementFurnitureReward;
}

void* CDataAchievementFurnitureReward::operator new(size_t sz, u32 align) {
    return CDataAchievementFurnitureReward::getAllocator()->memAlloc(sz, align, CDataAchievementFurnitureReward::DTI.getID());
}

void CDataAchievementFurnitureReward::operator delete(void* p_addr) {
    CDataAchievementFurnitureReward::getAllocator()->memFree(p_addr);
}

MtObject* CDataAchieveRewardCommon::MyDTI::newInstance() const {
    return new (16u) CDataAchieveRewardCommon;
}

void* CDataAchieveRewardCommon::operator new(size_t sz, u32 align) {
    return CDataAchieveRewardCommon::getAllocator()->memAlloc(sz, align, CDataAchieveRewardCommon::DTI.getID());
}

void CDataAchieveRewardCommon::operator delete(void* p_addr) {
    CDataAchieveRewardCommon::getAllocator()->memFree(p_addr);
}

MtObject* CDataAchieveRewardStatus::MyDTI::newInstance() const {
    return new (16u) CDataAchieveRewardStatus;
}

MtObject* CDataAchieveCategoryStatus::MyDTI::newInstance() const {
    return new (16u) CDataAchieveCategoryStatus;
}

void* CDataAchieveCategoryStatus::operator new(size_t sz, u32 align) {
    return CDataAchieveCategoryStatus::getAllocator()->memAlloc(sz, align, CDataAchieveCategoryStatus::DTI.getID());
}

void CDataAchieveCategoryStatus::operator delete(void* p_addr) {
    CDataAchieveCategoryStatus::getAllocator()->memFree(p_addr);
}

MtObject* CDataEventAchievementData::MyDTI::newInstance() const {
    return new (16u) CDataEventAchievementData;
}

MtObject* CDataAchievementCategory::MyDTI::newInstance() const {
    return new (16u) CDataAchievementCategory;
}

const MtDTI& CDataAchievementCategory::getDTI() const {
    return CDataAchievementCategory::DTI;
}

const MtDTI& CDataEventAchievementData::getDTI() const {
    return CDataEventAchievementData::DTI;
}

const MtDTI& CDataAchieveCategoryStatus::getDTI() const {
    return CDataAchieveCategoryStatus::DTI;
}

const MtDTI& CDataAchieveRewardStatus::getDTI() const {
    return CDataAchieveRewardStatus::DTI;
}

const MtDTI& CDataAchieveRewardCommon::getDTI() const {
    return CDataAchieveRewardCommon::DTI;
}

const MtDTI& CDataAchievementFurnitureReward::getDTI() const {
    return CDataAchievementFurnitureReward::DTI;
}

const MtDTI& CDataAchievementRewardProgress::getDTI() const {
    return CDataAchievementRewardProgress::DTI;
}

const MtDTI& CDataAchievementProgress::getDTI() const {
    return CDataAchievementProgress::DTI;
}

const MtDTI& CDataAchievementIdentifier::getDTI() const {
    return CDataAchievementIdentifier::DTI;
}

inline CDataAchievementIdentifier::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAchievementIdentifier::MyDTI CDataAchievementIdentifier::DTI("CDataAchievementIdentifier", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataAchievementProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAchievementProgress::MyDTI CDataAchievementProgress::DTI("CDataAchievementProgress", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataAchievementRewardProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAchievementRewardProgress::MyDTI CDataAchievementRewardProgress::DTI("CDataAchievementRewardProgress", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataAchievementFurnitureReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAchievementFurnitureReward::MyDTI CDataAchievementFurnitureReward::DTI("CDataAchievementFurnitureReward", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataAchieveRewardCommon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAchieveRewardCommon::MyDTI CDataAchieveRewardCommon::DTI("CDataAchieveRewardCommon", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataAchieveRewardStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAchieveRewardStatus::MyDTI CDataAchieveRewardStatus::DTI("CDataAchieveRewardStatus", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataAchieveCategoryStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAchieveCategoryStatus::MyDTI CDataAchieveCategoryStatus::DTI("CDataAchieveCategoryStatus", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataEventAchievementData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEventAchievementData::MyDTI CDataEventAchievementData::DTI("CDataEventAchievementData", &::CPacketDataBase::DTI, 224ul, 0u, 0u);

inline CDataAchievementCategory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAchievementCategory::MyDTI CDataAchievementCategory::DTI("CDataAchievementCategory", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

