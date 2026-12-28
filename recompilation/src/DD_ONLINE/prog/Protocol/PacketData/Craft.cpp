// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Craft.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataCraftMaterial::MyDTI::newInstance() const {
    return new (16u) CDataCraftMaterial;
}

void* CDataCraftMaterial::operator new(size_t sz, u32 align) {
    return CDataCraftMaterial::getAllocator()->memAlloc(sz, align, CDataCraftMaterial::DTI.getID());
}

MtObject* CDataCraftPawnInfo::MyDTI::newInstance() const {
    return new (16u) CDataCraftPawnInfo;
}

void* CDataCraftPawnInfo::operator new(size_t sz, u32 align) {
    return CDataCraftPawnInfo::getAllocator()->memAlloc(sz, align, CDataCraftPawnInfo::DTI.getID());
}

void CDataCraftPawnInfo::operator delete(void* p_addr) {
    CDataCraftPawnInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataCraftSupportPawnID::MyDTI::newInstance() const {
    return new (16u) CDataCraftSupportPawnID;
}

void* CDataCraftSupportPawnID::operator new(size_t sz, u32 align) {
    return CDataCraftSupportPawnID::getAllocator()->memAlloc(sz, align, CDataCraftSupportPawnID::DTI.getID());
}

MtObject* CDataCraftPawnList::MyDTI::newInstance() const {
    return new (16u) CDataCraftPawnList;
}

void* CDataCraftPawnList::operator new(size_t sz, u32 align) {
    return CDataCraftPawnList::getAllocator()->memAlloc(sz, align, CDataCraftPawnList::DTI.getID());
}

void CDataCraftPawnList::operator delete(void* p_addr) {
    CDataCraftPawnList::getAllocator()->memFree(p_addr);
}

MtObject* CDataCraftProgress::MyDTI::newInstance() const {
    return new (16u) CDataCraftProgress;
}

void* CDataCraftProgress::operator new(size_t sz, u32 align) {
    return CDataCraftProgress::getAllocator()->memAlloc(sz, align, CDataCraftProgress::DTI.getID());
}

void CDataCraftProgress::operator delete(void* p_addr) {
    CDataCraftProgress::getAllocator()->memFree(p_addr);
}

MtObject* CDataCraftProductInfo::MyDTI::newInstance() const {
    return new (16u) CDataCraftProductInfo;
}

void CDataCraftProductInfo::operator delete(void* p_addr) {
    CDataCraftProductInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataCraftProduct::MyDTI::newInstance() const {
    return new (16u) CDataCraftProduct;
}

void CDataCraftProduct::operator delete(void* p_addr) {
    CDataCraftProduct::getAllocator()->memFree(p_addr);
}

MtObject* CDataCraftElement::MyDTI::newInstance() const {
    return new (16u) CDataCraftElement;
}

void* CDataCraftElement::operator new(size_t sz, u32 align) {
    return CDataCraftElement::getAllocator()->memAlloc(sz, align, CDataCraftElement::DTI.getID());
}

MtObject* CDataCraftColorant::MyDTI::newInstance() const {
    return new (16u) CDataCraftColorant;
}

void* CDataCraftColorant::operator new(size_t sz, u32 align) {
    return CDataCraftColorant::getAllocator()->memAlloc(sz, align, CDataCraftColorant::DTI.getID());
}

MtObject* CDataCraftRankLimitBreakRecipe::MyDTI::newInstance() const {
    return new (16u) CDataCraftRankLimitBreakRecipe;
}

MtObject* CDataMDataCraftMaterial::MyDTI::newInstance() const {
    return new (16u) CDataMDataCraftMaterial;
}

void* CDataMDataCraftMaterial::operator new(size_t sz, u32 align) {
    return CDataMDataCraftMaterial::getAllocator()->memAlloc(sz, align, CDataMDataCraftMaterial::DTI.getID());
}

void CDataMDataCraftMaterial::operator delete(void* p_addr) {
    CDataMDataCraftMaterial::getAllocator()->memFree(p_addr);
}

MtObject* CDataMDataCraftRecipe::MyDTI::newInstance() const {
    return new (16u) CDataMDataCraftRecipe;
}

void* CDataMDataCraftRecipe::operator new(size_t sz, u32 align) {
    return CDataMDataCraftRecipe::getAllocator()->memAlloc(sz, align, CDataMDataCraftRecipe::DTI.getID());
}

void CDataMDataCraftRecipe::operator delete(void* p_addr) {
    CDataMDataCraftRecipe::getAllocator()->memFree(p_addr);
}

MtObject* CDataMDataCraftGradeupRecipe::MyDTI::newInstance() const {
    return new (16u) CDataMDataCraftGradeupRecipe;
}

void* CDataMDataCraftGradeupRecipe::operator new(size_t sz, u32 align) {
    return CDataMDataCraftGradeupRecipe::getAllocator()->memAlloc(sz, align, CDataMDataCraftGradeupRecipe::DTI.getID());
}

void CDataMDataCraftGradeupRecipe::operator delete(void* p_addr) {
    CDataMDataCraftGradeupRecipe::getAllocator()->memFree(p_addr);
}

MtObject* CDataCraftSkillRate::MyDTI::newInstance() const {
    return new (16u) CDataCraftSkillRate;
}

void* CDataCraftSkillRate::operator new(size_t sz, u32 align) {
    return CDataCraftSkillRate::getAllocator()->memAlloc(sz, align, CDataCraftSkillRate::DTI.getID());
}

void CDataCraftSkillRate::operator delete(void* p_addr) {
    CDataCraftSkillRate::getAllocator()->memFree(p_addr);
}

MtObject* CDataCraftTimeSaveCost::MyDTI::newInstance() const {
    return new (16u) CDataCraftTimeSaveCost;
}

void* CDataCraftTimeSaveCost::operator new(size_t sz, u32 align) {
    return CDataCraftTimeSaveCost::getAllocator()->memAlloc(sz, align, CDataCraftTimeSaveCost::DTI.getID());
}

void CDataCraftTimeSaveCost::operator delete(void* p_addr) {
    CDataCraftTimeSaveCost::getAllocator()->memFree(p_addr);
}

MtObject* CDataCraftSkillAnalyzeResult::MyDTI::newInstance() const {
    return new (16u) CDataCraftSkillAnalyzeResult;
}

void* CDataCraftSkillAnalyzeResult::operator new(size_t sz, u32 align) {
    return CDataCraftSkillAnalyzeResult::getAllocator()->memAlloc(sz, align, CDataCraftSkillAnalyzeResult::DTI.getID());
}

void CDataCraftSkillAnalyzeResult::operator delete(void* p_addr) {
    CDataCraftSkillAnalyzeResult::getAllocator()->memFree(p_addr);
}

MtObject* CDataEquipSlot::MyDTI::newInstance() const {
    return new (16u) CDataEquipSlot;
}

void CDataEquipSlot::operator delete(void* p_addr) {
    CDataEquipSlot::getAllocator()->memFree(p_addr);
}

MtObject* CDataCurrentEquipInfo::MyDTI::newInstance() const {
    return new (16u) CDataCurrentEquipInfo;
}

void CDataCurrentEquipInfo::operator delete(void* p_addr) {
    CDataCurrentEquipInfo::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataCurrentEquipInfo::getDTI() const {
    return CDataCurrentEquipInfo::DTI;
}

const MtDTI& CDataEquipSlot::getDTI() const {
    return CDataEquipSlot::DTI;
}

const MtDTI& CDataCraftSkillAnalyzeResult::getDTI() const {
    return CDataCraftSkillAnalyzeResult::DTI;
}

const MtDTI& CDataCraftTimeSaveCost::getDTI() const {
    return CDataCraftTimeSaveCost::DTI;
}

const MtDTI& CDataCraftSkillRate::getDTI() const {
    return CDataCraftSkillRate::DTI;
}

const MtDTI& CDataMDataCraftGradeupRecipe::getDTI() const {
    return CDataMDataCraftGradeupRecipe::DTI;
}

const MtDTI& CDataMDataCraftRecipe::getDTI() const {
    return CDataMDataCraftRecipe::DTI;
}

const MtDTI& CDataMDataCraftMaterial::getDTI() const {
    return CDataMDataCraftMaterial::DTI;
}

const MtDTI& CDataCraftRankLimitBreakRecipe::getDTI() const {
    return CDataCraftRankLimitBreakRecipe::DTI;
}

const MtDTI& CDataCraftColorant::getDTI() const {
    return CDataCraftColorant::DTI;
}

const MtDTI& CDataCraftElement::getDTI() const {
    return CDataCraftElement::DTI;
}

const MtDTI& CDataCraftProduct::getDTI() const {
    return CDataCraftProduct::DTI;
}

const MtDTI& CDataCraftProductInfo::getDTI() const {
    return CDataCraftProductInfo::DTI;
}

const MtDTI& CDataCraftProgress::getDTI() const {
    return CDataCraftProgress::DTI;
}

const MtDTI& CDataCraftPawnInfo::getDTI() const {
    return CDataCraftPawnInfo::DTI;
}

const MtDTI& CDataCraftPawnList::getDTI() const {
    return CDataCraftPawnList::DTI;
}

const MtDTI& CDataCraftSupportPawnID::getDTI() const {
    return CDataCraftSupportPawnID::DTI;
}

const MtDTI& CDataCraftMaterial::getDTI() const {
    return CDataCraftMaterial::DTI;
}

inline CDataCraftMaterial::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftMaterial::MyDTI CDataCraftMaterial::DTI("CDataCraftMaterial", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCraftPawnInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftPawnInfo::MyDTI CDataCraftPawnInfo::DTI("CDataCraftPawnInfo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCraftSupportPawnID::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftSupportPawnID::MyDTI CDataCraftSupportPawnID::DTI("CDataCraftSupportPawnID", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataCraftPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftPawnList::MyDTI CDataCraftPawnList::DTI("CDataCraftPawnList", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCraftProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftProgress::MyDTI CDataCraftProgress::DTI("CDataCraftProgress", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

inline CDataCraftProductInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftProductInfo::MyDTI CDataCraftProductInfo::DTI("CDataCraftProductInfo", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataCraftProduct::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftProduct::MyDTI CDataCraftProduct::DTI("CDataCraftProduct", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCraftElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftElement::MyDTI CDataCraftElement::DTI("CDataCraftElement", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCraftColorant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftColorant::MyDTI CDataCraftColorant::DTI("CDataCraftColorant", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCraftRankLimitBreakRecipe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftRankLimitBreakRecipe::MyDTI CDataCraftRankLimitBreakRecipe::DTI("CDataCraftRankLimitBreakRecipe", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataMDataCraftMaterial::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMDataCraftMaterial::MyDTI CDataMDataCraftMaterial::DTI("CDataMDataCraftMaterial", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataMDataCraftRecipe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMDataCraftRecipe::MyDTI CDataMDataCraftRecipe::DTI("CDataMDataCraftRecipe", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

inline CDataMDataCraftGradeupRecipe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMDataCraftGradeupRecipe::MyDTI CDataMDataCraftGradeupRecipe::DTI("CDataMDataCraftGradeupRecipe", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataCraftSkillRate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftSkillRate::MyDTI CDataCraftSkillRate::DTI("CDataCraftSkillRate", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataCraftTimeSaveCost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftTimeSaveCost::MyDTI CDataCraftTimeSaveCost::DTI("CDataCraftTimeSaveCost", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCraftSkillAnalyzeResult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCraftSkillAnalyzeResult::MyDTI CDataCraftSkillAnalyzeResult::DTI("CDataCraftSkillAnalyzeResult", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataEquipSlot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEquipSlot::MyDTI CDataEquipSlot::DTI("CDataEquipSlot", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCurrentEquipInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCurrentEquipInfo::MyDTI CDataCurrentEquipInfo::DTI("CDataCurrentEquipInfo", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

