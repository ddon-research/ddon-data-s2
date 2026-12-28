// Reconstructed from the game's DWARF debug information.
#include <new>
#include "CharacterCommon.h"
#include "Achievement.h"
#include "Item.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataStatusInfo::MyDTI::newInstance() const {
    return new (16u) CDataStatusInfo;
}

void CDataStatusInfo::operator delete(void* p_addr) {
    CDataStatusInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterJobData::MyDTI::newInstance() const {
    return new (16u) CDataCharacterJobData;
}

void* CDataCharacterJobData::operator new(size_t sz, u32 align) {
    return CDataCharacterJobData::getAllocator()->memAlloc(sz, align, CDataCharacterJobData::DTI.getID());
}

void CDataCharacterJobData::operator delete(void* p_addr) {
    CDataCharacterJobData::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterEquipData::MyDTI::newInstance() const {
    return new (16u) CDataCharacterEquipData;
}

void* CDataCharacterEquipData::operator new(size_t sz, u32 align) {
    return CDataCharacterEquipData::getAllocator()->memAlloc(sz, align, CDataCharacterEquipData::DTI.getID());
}

void CDataCharacterEquipData::operator delete(void* p_addr) {
    CDataCharacterEquipData::getAllocator()->memFree(p_addr);
}

MtObject* CDataOrbGainExtendParam::MyDTI::newInstance() const {
    return new (16u) CDataOrbGainExtendParam;
}

void CDataOrbGainExtendParam::operator delete(void* p_addr) {
    CDataOrbGainExtendParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataOrbCategoryStatus::MyDTI::newInstance() const {
    return new (16u) CDataOrbCategoryStatus;
}

void* CDataOrbCategoryStatus::operator new(size_t sz, u32 align) {
    return CDataOrbCategoryStatus::getAllocator()->memAlloc(sz, align, CDataOrbCategoryStatus::DTI.getID());
}

void CDataOrbCategoryStatus::operator delete(void* p_addr) {
    CDataOrbCategoryStatus::getAllocator()->memFree(p_addr);
}

MtObject* CDataOrbPageStatus::MyDTI::newInstance() const {
    return new (16u) CDataOrbPageStatus;
}

void* CDataOrbPageStatus::operator new(size_t sz, u32 align) {
    return CDataOrbPageStatus::getAllocator()->memAlloc(sz, align, CDataOrbPageStatus::DTI.getID());
}

void CDataOrbPageStatus::operator delete(void* p_addr) {
    CDataOrbPageStatus::getAllocator()->memFree(p_addr);
}

MtObject* CDataArisenProfile::MyDTI::newInstance() const {
    return new (16u) CDataArisenProfile;
}

void CDataArisenProfile::operator delete(void* p_addr) {
    CDataArisenProfile::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextNormalSkillData::MyDTI::newInstance() const {
    return new (16u) CDataContextNormalSkillData;
}

void* CDataContextNormalSkillData::operator new(size_t sz, u32 align) {
    return CDataContextNormalSkillData::getAllocator()->memAlloc(sz, align, CDataContextNormalSkillData::DTI.getID());
}

void CDataContextNormalSkillData::operator delete(void* p_addr) {
    CDataContextNormalSkillData::getAllocator()->memFree(p_addr);
}

MtObject* CDataContextAcquirementData::MyDTI::newInstance() const {
    return new (16u) CDataContextAcquirementData;
}

void* CDataContextAcquirementData::operator new(size_t sz, u32 align) {
    return CDataContextAcquirementData::getAllocator()->memAlloc(sz, align, CDataContextAcquirementData::DTI.getID());
}

void CDataContextAcquirementData::operator delete(void* p_addr) {
    CDataContextAcquirementData::getAllocator()->memFree(p_addr);
}

MtObject* CDataReleaseOrbElement::MyDTI::newInstance() const {
    return new (16u) CDataReleaseOrbElement;
}

void* CDataReleaseOrbElement::operator new(size_t sz, u32 align) {
    return CDataReleaseOrbElement::getAllocator()->memAlloc(sz, align, CDataReleaseOrbElement::DTI.getID());
}

void CDataReleaseOrbElement::operator delete(void* p_addr) {
    CDataReleaseOrbElement::getAllocator()->memFree(p_addr);
}

MtObject* CDataOrbElement::MyDTI::newInstance() const {
    return new (16u) CDataOrbElement;
}

void* CDataOrbElement::operator new(size_t sz, u32 align) {
    return CDataOrbElement::getAllocator()->memAlloc(sz, align, CDataOrbElement::DTI.getID());
}

void CDataOrbElement::operator delete(void* p_addr) {
    CDataOrbElement::getAllocator()->memFree(p_addr);
}

MtObject* CDataOrbElementGroup::MyDTI::newInstance() const {
    return new (16u) CDataOrbElementGroup;
}

void* CDataOrbElementGroup::operator new(size_t sz, u32 align) {
    return CDataOrbElementGroup::getAllocator()->memAlloc(sz, align, CDataOrbElementGroup::DTI.getID());
}

void CDataOrbElementGroup::operator delete(void* p_addr) {
    CDataOrbElementGroup::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataCharacterEquipData::getDTI() const {
    return CDataCharacterEquipData::DTI;
}

const MtDTI& CDataOrbElementGroup::getDTI() const {
    return CDataOrbElementGroup::DTI;
}

const MtDTI& CDataOrbElement::getDTI() const {
    return CDataOrbElement::DTI;
}

const MtDTI& CDataReleaseOrbElement::getDTI() const {
    return CDataReleaseOrbElement::DTI;
}

const MtDTI& CDataContextAcquirementData::getDTI() const {
    return CDataContextAcquirementData::DTI;
}

const MtDTI& CDataContextNormalSkillData::getDTI() const {
    return CDataContextNormalSkillData::DTI;
}

const MtDTI& CDataArisenProfile::getDTI() const {
    return CDataArisenProfile::DTI;
}

const MtDTI& CDataOrbPageStatus::getDTI() const {
    return CDataOrbPageStatus::DTI;
}

const MtDTI& CDataOrbCategoryStatus::getDTI() const {
    return CDataOrbCategoryStatus::DTI;
}

const MtDTI& CDataOrbGainExtendParam::getDTI() const {
    return CDataOrbGainExtendParam::DTI;
}

const MtDTI& CDataCharacterJobData::getDTI() const {
    return CDataCharacterJobData::DTI;
}

const MtDTI& CDataStatusInfo::getDTI() const {
    return CDataStatusInfo::DTI;
}

inline CDataStatusInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStatusInfo::MyDTI CDataStatusInfo::DTI("CDataStatusInfo", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataCharacterJobData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterJobData::MyDTI CDataCharacterJobData::DTI("CDataCharacterJobData", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

inline CDataCharacterEquipData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterEquipData::MyDTI CDataCharacterEquipData::DTI("CDataCharacterEquipData", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataOrbGainExtendParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataOrbGainExtendParam::MyDTI CDataOrbGainExtendParam::DTI("CDataOrbGainExtendParam", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataOrbCategoryStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataOrbCategoryStatus::MyDTI CDataOrbCategoryStatus::DTI("CDataOrbCategoryStatus", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataOrbPageStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataOrbPageStatus::MyDTI CDataOrbPageStatus::DTI("CDataOrbPageStatus", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataArisenProfile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataArisenProfile::MyDTI CDataArisenProfile::DTI("CDataArisenProfile", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataContextNormalSkillData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextNormalSkillData::MyDTI CDataContextNormalSkillData::DTI("CDataContextNormalSkillData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataContextAcquirementData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataContextAcquirementData::MyDTI CDataContextAcquirementData::DTI("CDataContextAcquirementData", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataReleaseOrbElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataReleaseOrbElement::MyDTI CDataReleaseOrbElement::DTI("CDataReleaseOrbElement", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataOrbElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataOrbElement::MyDTI CDataOrbElement::DTI("CDataOrbElement", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataOrbElementGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataOrbElementGroup::MyDTI CDataOrbElementGroup::DTI("CDataOrbElementGroup", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

