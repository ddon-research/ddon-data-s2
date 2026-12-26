// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Stage.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataAdditionalDropItem::getDTI() const {
    return CDataAdditionalDropItem::DTI;
}

MtObject* CDataAdditionalDropItem::MyDTI::newInstance() const {
    return new (16u) CDataAdditionalDropItem;
}

const MtDTI& CDataAdditionalGatheringItem::getDTI() const {
    return CDataAdditionalGatheringItem::DTI;
}

MtObject* CDataAdditionalGatheringItem::MyDTI::newInstance() const {
    return new (16u) CDataAdditionalGatheringItem;
}

const MtDTI& CDataAdditionalSetItemCondition::getDTI() const {
    return CDataAdditionalSetItemCondition::DTI;
}

MtObject* CDataAdditionalSetItemCondition::MyDTI::newInstance() const {
    return new (16u) CDataAdditionalSetItemCondition;
}

const MtDTI& CDataAdditionalSetItemElement::getDTI() const {
    return CDataAdditionalSetItemElement::DTI;
}

MtObject* CDataAdditionalSetItemElement::MyDTI::newInstance() const {
    return new (16u) CDataAdditionalSetItemElement;
}

const MtDTI& CDataAdditionalSetItemEvent::getDTI() const {
    return CDataAdditionalSetItemEvent::DTI;
}

MtObject* CDataAdditionalSetItemEvent::MyDTI::newInstance() const {
    return new (16u) CDataAdditionalSetItemEvent;
}

const MtDTI& CDataDropItemSetInfo::getDTI() const {
    return CDataDropItemSetInfo::DTI;
}

void* CDataDropItemSetInfo::operator new(size_t sz, u32 align) {
    return CDataDropItemSetInfo::getAllocator()->memAlloc(sz, align, CDataDropItemSetInfo::DTI.getID());
}

void CDataDropItemSetInfo::operator delete(void* p_addr) {
    CDataDropItemSetInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataDropItemSetInfo::MyDTI::newInstance() const {
    return new (16u) CDataDropItemSetInfo;
}

const MtDTI& CDataEncounterPawnInfo::getDTI() const {
    return CDataEncounterPawnInfo::DTI;
}

void CDataEncounterPawnInfo::operator delete(void* p_addr) {
    CDataEncounterPawnInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataEncounterPawnInfo::MyDTI::newInstance() const {
    return new (16u) CDataEncounterPawnInfo;
}

const MtDTI& CDataGatheringEnemyLinkData::getDTI() const {
    return CDataGatheringEnemyLinkData::DTI;
}

MtObject* CDataGatheringEnemyLinkData::MyDTI::newInstance() const {
    return new (16u) CDataGatheringEnemyLinkData;
}

const MtDTI& CDataGatheringEnemySetData::getDTI() const {
    return CDataGatheringEnemySetData::DTI;
}

MtObject* CDataGatheringEnemySetData::MyDTI::newInstance() const {
    return new (16u) CDataGatheringEnemySetData;
}

const MtDTI& CDataGatheringItemElement::getDTI() const {
    return CDataGatheringItemElement::DTI;
}

void* CDataGatheringItemElement::operator new(size_t sz, u32 align) {
    return CDataGatheringItemElement::getAllocator()->memAlloc(sz, align, CDataGatheringItemElement::DTI.getID());
}

void CDataGatheringItemElement::operator delete(void* p_addr) {
    CDataGatheringItemElement::getAllocator()->memFree(p_addr);
}

MtObject* CDataGatheringItemElement::MyDTI::newInstance() const {
    return new (16u) CDataGatheringItemElement;
}

const MtDTI& CDataGatheringItemGetRequest::getDTI() const {
    return CDataGatheringItemGetRequest::DTI;
}

void* CDataGatheringItemGetRequest::operator new(size_t sz, u32 align) {
    return CDataGatheringItemGetRequest::getAllocator()->memAlloc(sz, align, CDataGatheringItemGetRequest::DTI.getID());
}

void CDataGatheringItemGetRequest::operator delete(void* p_addr) {
    CDataGatheringItemGetRequest::getAllocator()->memFree(p_addr);
}

MtObject* CDataGatheringItemGetRequest::MyDTI::newInstance() const {
    return new (16u) CDataGatheringItemGetRequest;
}

const MtDTI& CDataLayoutEnemyData::getDTI() const {
    return CDataLayoutEnemyData::DTI;
}

void* CDataLayoutEnemyData::operator new(size_t sz, u32 align) {
    return CDataLayoutEnemyData::getAllocator()->memAlloc(sz, align, CDataLayoutEnemyData::DTI.getID());
}

void CDataLayoutEnemyData::operator delete(void* p_addr) {
    CDataLayoutEnemyData::getAllocator()->memFree(p_addr);
}

MtObject* CDataLayoutEnemyData::MyDTI::newInstance() const {
    return new (16u) CDataLayoutEnemyData;
}

const MtDTI& CDataLayoutItemData::getDTI() const {
    return CDataLayoutItemData::DTI;
}

void* CDataLayoutItemData::operator new(size_t sz, u32 align) {
    return CDataLayoutItemData::getAllocator()->memAlloc(sz, align, CDataLayoutItemData::DTI.getID());
}

void CDataLayoutItemData::operator delete(void* p_addr) {
    CDataLayoutItemData::getAllocator()->memFree(p_addr);
}

MtObject* CDataLayoutItemData::MyDTI::newInstance() const {
    return new (16u) CDataLayoutItemData;
}

const MtDTI& CDataOmData::getDTI() const {
    return CDataOmData::DTI;
}

void* CDataOmData::operator new(size_t sz, u32 align) {
    return CDataOmData::getAllocator()->memAlloc(sz, align, CDataOmData::DTI.getID());
}

void CDataOmData::operator delete(void* p_addr) {
    CDataOmData::getAllocator()->memFree(p_addr);
}

MtObject* CDataOmData::MyDTI::newInstance() const {
    return new (16u) CDataOmData;
}

const MtDTI& CDataRandomStageGroupPreset::getDTI() const {
    return CDataRandomStageGroupPreset::DTI;
}

MtObject* CDataRandomStageGroupPreset::MyDTI::newInstance() const {
    return new (16u) CDataRandomStageGroupPreset;
}

const MtDTI& CDataRandomStageInfo::getDTI() const {
    return CDataRandomStageInfo::DTI;
}

void* CDataRandomStageInfo::operator new(size_t sz, u32 align) {
    return CDataRandomStageInfo::getAllocator()->memAlloc(sz, align, CDataRandomStageInfo::DTI.getID());
}

void CDataRandomStageInfo::operator delete(void* p_addr) {
    CDataRandomStageInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataRandomStageInfo::MyDTI::newInstance() const {
    return new (16u) CDataRandomStageInfo;
}

const MtDTI& CDataRandomStageLayer::getDTI() const {
    return CDataRandomStageLayer::DTI;
}

MtObject* CDataRandomStageLayer::MyDTI::newInstance() const {
    return new (16u) CDataRandomStageLayer;
}

const MtDTI& CDataRandomStageLayerElement::getDTI() const {
    return CDataRandomStageLayerElement::DTI;
}

MtObject* CDataRandomStageLayerElement::MyDTI::newInstance() const {
    return new (16u) CDataRandomStageLayerElement;
}

const MtDTI& CDataRandomStagePart::getDTI() const {
    return CDataRandomStagePart::DTI;
}

MtObject* CDataRandomStagePart::MyDTI::newInstance() const {
    return new (16u) CDataRandomStagePart;
}

const MtDTI& CDataStageAttribute::getDTI() const {
    return CDataStageAttribute::DTI;
}

void CDataStageAttribute::operator delete(void* p_addr) {
    CDataStageAttribute::getAllocator()->memFree(p_addr);
}

MtObject* CDataStageAttribute::MyDTI::newInstance() const {
    return new (16u) CDataStageAttribute;
}

const MtDTI& CDataStageInfo::getDTI() const {
    return CDataStageInfo::DTI;
}

void* CDataStageInfo::operator new(size_t sz, u32 align) {
    return CDataStageInfo::getAllocator()->memAlloc(sz, align, CDataStageInfo::DTI.getID());
}

void CDataStageInfo::operator delete(void* p_addr) {
    CDataStageInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataStageInfo::MyDTI::newInstance() const {
    return new (16u) CDataStageInfo;
}

const MtDTI& CDataStageLayoutEnemyGroup::getDTI() const {
    return CDataStageLayoutEnemyGroup::DTI;
}

MtObject* CDataStageLayoutEnemyGroup::MyDTI::newInstance() const {
    return new (16u) CDataStageLayoutEnemyGroup;
}

const MtDTI& CDataStageLayoutEnemyGroupPreset::getDTI() const {
    return CDataStageLayoutEnemyGroupPreset::DTI;
}

MtObject* CDataStageLayoutEnemyGroupPreset::MyDTI::newInstance() const {
    return new (16u) CDataStageLayoutEnemyGroupPreset;
}

const MtDTI& CDataStageLayoutEnemyPoint::getDTI() const {
    return CDataStageLayoutEnemyPoint::DTI;
}

MtObject* CDataStageLayoutEnemyPoint::MyDTI::newInstance() const {
    return new (16u) CDataStageLayoutEnemyPoint;
}

const MtDTI& CDataStageLayoutEnemyPresetEnemyInfoClient::getDTI() const {
    return CDataStageLayoutEnemyPresetEnemyInfoClient::DTI;
}

void CDataStageLayoutEnemyPresetEnemyInfoClient::operator delete(void* p_addr) {
    CDataStageLayoutEnemyPresetEnemyInfoClient::getAllocator()->memFree(p_addr);
}

MtObject* CDataStageLayoutEnemyPresetEnemyInfoClient::MyDTI::newInstance() const {
    return new (16u) CDataStageLayoutEnemyPresetEnemyInfoClient;
}

const MtDTI& CDataStageLayoutID::getDTI() const {
    return CDataStageLayoutID::DTI;
}

void CDataStageLayoutID::operator delete(void* p_addr) {
    CDataStageLayoutID::getAllocator()->memFree(p_addr);
}

MtObject* CDataStageLayoutID::MyDTI::newInstance() const {
    return new (16u) CDataStageLayoutID;
}

const MtDTI& CDataStageLayoutItemGroup::getDTI() const {
    return CDataStageLayoutItemGroup::DTI;
}

MtObject* CDataStageLayoutItemGroup::MyDTI::newInstance() const {
    return new (16u) CDataStageLayoutItemGroup;
}

const MtDTI& CDataStageLayoutItemPoint::getDTI() const {
    return CDataStageLayoutItemPoint::DTI;
}

MtObject* CDataStageLayoutItemPoint::MyDTI::newInstance() const {
    return new (16u) CDataStageLayoutItemPoint;
}

const MtDTI& CDataStageLayoutItemPreset::getDTI() const {
    return CDataStageLayoutItemPreset::DTI;
}

MtObject* CDataStageLayoutItemPreset::MyDTI::newInstance() const {
    return new (16u) CDataStageLayoutItemPreset;
}

const MtDTI& CDataStageLayoutItemPresetElement::getDTI() const {
    return CDataStageLayoutItemPresetElement::DTI;
}

MtObject* CDataStageLayoutItemPresetElement::MyDTI::newInstance() const {
    return new (16u) CDataStageLayoutItemPresetElement;
}

inline CDataStageAttribute::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageAttribute::MyDTI CDataStageAttribute::DTI("CDataStageAttribute", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataStageInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageInfo::MyDTI CDataStageInfo::DTI("CDataStageInfo", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataStageLayoutID::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageLayoutID::MyDTI CDataStageLayoutID::DTI("CDataStageLayoutID", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataGatheringEnemySetData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGatheringEnemySetData::MyDTI CDataGatheringEnemySetData::DTI("CDataGatheringEnemySetData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataGatheringEnemyLinkData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGatheringEnemyLinkData::MyDTI CDataGatheringEnemyLinkData::DTI("CDataGatheringEnemyLinkData", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataStageLayoutEnemyPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageLayoutEnemyPoint::MyDTI CDataStageLayoutEnemyPoint::DTI("CDataStageLayoutEnemyPoint", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataStageLayoutEnemyGroupPreset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageLayoutEnemyGroupPreset::MyDTI CDataStageLayoutEnemyGroupPreset::DTI("CDataStageLayoutEnemyGroupPreset", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataStageLayoutEnemyGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageLayoutEnemyGroup::MyDTI CDataStageLayoutEnemyGroup::DTI("CDataStageLayoutEnemyGroup", &::CPacketDataBase::DTI, 144ul, 0u, 0u);

inline CDataStageLayoutEnemyPresetEnemyInfoClient::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageLayoutEnemyPresetEnemyInfoClient::MyDTI CDataStageLayoutEnemyPresetEnemyInfoClient::DTI("CDataStageLayoutEnemyPresetEnemyInfoClient", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataEncounterPawnInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEncounterPawnInfo::MyDTI CDataEncounterPawnInfo::DTI("CDataEncounterPawnInfo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataLayoutEnemyData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLayoutEnemyData::MyDTI CDataLayoutEnemyData::DTI("CDataLayoutEnemyData", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataLayoutItemData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataLayoutItemData::MyDTI CDataLayoutItemData::DTI("CDataLayoutItemData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataStageLayoutItemPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageLayoutItemPoint::MyDTI CDataStageLayoutItemPoint::DTI("CDataStageLayoutItemPoint", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataStageLayoutItemGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageLayoutItemGroup::MyDTI CDataStageLayoutItemGroup::DTI("CDataStageLayoutItemGroup", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataStageLayoutItemPresetElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageLayoutItemPresetElement::MyDTI CDataStageLayoutItemPresetElement::DTI("CDataStageLayoutItemPresetElement", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataStageLayoutItemPreset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStageLayoutItemPreset::MyDTI CDataStageLayoutItemPreset::DTI("CDataStageLayoutItemPreset", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataGatheringItemElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGatheringItemElement::MyDTI CDataGatheringItemElement::DTI("CDataGatheringItemElement", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataGatheringItemGetRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGatheringItemGetRequest::MyDTI CDataGatheringItemGetRequest::DTI("CDataGatheringItemGetRequest", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataOmData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataOmData::MyDTI CDataOmData::DTI("CDataOmData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataDropItemSetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDropItemSetInfo::MyDTI CDataDropItemSetInfo::DTI("CDataDropItemSetInfo", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataRandomStageLayer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRandomStageLayer::MyDTI CDataRandomStageLayer::DTI("CDataRandomStageLayer", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataRandomStageLayerElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRandomStageLayerElement::MyDTI CDataRandomStageLayerElement::DTI("CDataRandomStageLayerElement", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataRandomStageGroupPreset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRandomStageGroupPreset::MyDTI CDataRandomStageGroupPreset::DTI("CDataRandomStageGroupPreset", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataRandomStagePart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRandomStagePart::MyDTI CDataRandomStagePart::DTI("CDataRandomStagePart", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataRandomStageInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataRandomStageInfo::MyDTI CDataRandomStageInfo::DTI("CDataRandomStageInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataAdditionalSetItemElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAdditionalSetItemElement::MyDTI CDataAdditionalSetItemElement::DTI("CDataAdditionalSetItemElement", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataAdditionalSetItemCondition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAdditionalSetItemCondition::MyDTI CDataAdditionalSetItemCondition::DTI("CDataAdditionalSetItemCondition", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataAdditionalDropItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAdditionalDropItem::MyDTI CDataAdditionalDropItem::DTI("CDataAdditionalDropItem", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataAdditionalGatheringItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAdditionalGatheringItem::MyDTI CDataAdditionalGatheringItem::DTI("CDataAdditionalGatheringItem", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataAdditionalSetItemEvent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataAdditionalSetItemEvent::MyDTI CDataAdditionalSetItemEvent::DTI("CDataAdditionalSetItemEvent", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

