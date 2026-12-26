// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Item.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataC2SChangeCharacterEquipInfo::getDTI() const {
    return CDataC2SChangeCharacterEquipInfo::DTI;
}

void* CDataC2SChangeCharacterEquipInfo::operator new(size_t sz, u32 align) {
    return CDataC2SChangeCharacterEquipInfo::getAllocator()->memAlloc(sz, align, CDataC2SChangeCharacterEquipInfo::DTI.getID());
}

MtObject* CDataC2SChangeCharacterEquipInfo::MyDTI::newInstance() const {
    return new (16u) CDataC2SChangeCharacterEquipInfo;
}

const MtDTI& CDataChangeEquipJobItem::getDTI() const {
    return CDataChangeEquipJobItem::DTI;
}

void* CDataChangeEquipJobItem::operator new(size_t sz, u32 align) {
    return CDataChangeEquipJobItem::getAllocator()->memAlloc(sz, align, CDataChangeEquipJobItem::DTI.getID());
}

MtObject* CDataChangeEquipJobItem::MyDTI::newInstance() const {
    return new (16u) CDataChangeEquipJobItem;
}

const MtDTI& CDataCharacterItemSlotInfo::getDTI() const {
    return CDataCharacterItemSlotInfo::DTI;
}

void* CDataCharacterItemSlotInfo::operator new(size_t sz, u32 align) {
    return CDataCharacterItemSlotInfo::getAllocator()->memAlloc(sz, align, CDataCharacterItemSlotInfo::DTI.getID());
}

void CDataCharacterItemSlotInfo::operator delete(void* p_addr) {
    CDataCharacterItemSlotInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterItemSlotInfo::MyDTI::newInstance() const {
    return new (16u) CDataCharacterItemSlotInfo;
}

const MtDTI& CDataEquipBindNotice::getDTI() const {
    return CDataEquipBindNotice::DTI;
}

void* CDataEquipBindNotice::operator new(size_t sz, u32 align) {
    return CDataEquipBindNotice::getAllocator()->memAlloc(sz, align, CDataEquipBindNotice::DTI.getID());
}

void CDataEquipBindNotice::operator delete(void* p_addr) {
    CDataEquipBindNotice::getAllocator()->memFree(p_addr);
}

MtObject* CDataEquipBindNotice::MyDTI::newInstance() const {
    return new (16u) CDataEquipBindNotice;
}

const MtDTI& CDataEquipElementParam::getDTI() const {
    return CDataEquipElementParam::DTI;
}

void* CDataEquipElementParam::operator new(size_t sz, u32 align) {
    return CDataEquipElementParam::getAllocator()->memAlloc(sz, align, CDataEquipElementParam::DTI.getID());
}

void CDataEquipElementParam::operator delete(void* p_addr) {
    CDataEquipElementParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataEquipElementParam::MyDTI::newInstance() const {
    return new (16u) CDataEquipElementParam;
}

const MtDTI& CDataEquipItemInfo::getDTI() const {
    return CDataEquipItemInfo::DTI;
}

void* CDataEquipItemInfo::operator new(size_t sz, u32 align) {
    return CDataEquipItemInfo::getAllocator()->memAlloc(sz, align, CDataEquipItemInfo::DTI.getID());
}

void CDataEquipItemInfo::operator delete(void* p_addr) {
    CDataEquipItemInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataEquipItemInfo::MyDTI::newInstance() const {
    return new (16u) CDataEquipItemInfo;
}

const MtDTI& CDataEquipJobItem::getDTI() const {
    return CDataEquipJobItem::DTI;
}

void* CDataEquipJobItem::operator new(size_t sz, u32 align) {
    return CDataEquipJobItem::getAllocator()->memAlloc(sz, align, CDataEquipJobItem::DTI.getID());
}

void CDataEquipJobItem::operator delete(void* p_addr) {
    CDataEquipJobItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataEquipJobItem::MyDTI::newInstance() const {
    return new (16u) CDataEquipJobItem;
}

const MtDTI& CDataEquipPreset::getDTI() const {
    return CDataEquipPreset::DTI;
}

void* CDataEquipPreset::operator new(size_t sz, u32 align) {
    return CDataEquipPreset::getAllocator()->memAlloc(sz, align, CDataEquipPreset::DTI.getID());
}

void CDataEquipPreset::operator delete(void* p_addr) {
    CDataEquipPreset::getAllocator()->memFree(p_addr);
}

MtObject* CDataEquipPreset::MyDTI::newInstance() const {
    return new (16u) CDataEquipPreset;
}

const MtDTI& CDataFurnitureLayout::getDTI() const {
    return CDataFurnitureLayout::DTI;
}

void* CDataFurnitureLayout::operator new(size_t sz, u32 align) {
    return CDataFurnitureLayout::getAllocator()->memAlloc(sz, align, CDataFurnitureLayout::DTI.getID());
}

void CDataFurnitureLayout::operator delete(void* p_addr) {
    CDataFurnitureLayout::getAllocator()->memFree(p_addr);
}

MtObject* CDataFurnitureLayout::MyDTI::newInstance() const {
    return new (16u) CDataFurnitureLayout;
}

const MtDTI& CDataFurnitureLayoutData::getDTI() const {
    return CDataFurnitureLayoutData::DTI;
}

void* CDataFurnitureLayoutData::operator new(size_t sz, u32 align) {
    return CDataFurnitureLayoutData::getAllocator()->memAlloc(sz, align, CDataFurnitureLayoutData::DTI.getID());
}

void CDataFurnitureLayoutData::operator delete(void* p_addr) {
    CDataFurnitureLayoutData::getAllocator()->memFree(p_addr);
}

MtObject* CDataFurnitureLayoutData::MyDTI::newInstance() const {
    return new (16u) CDataFurnitureLayoutData;
}

const MtDTI& CDataFurnitureRecipe::getDTI() const {
    return CDataFurnitureRecipe::DTI;
}

MtObject* CDataFurnitureRecipe::MyDTI::newInstance() const {
    return new (16u) CDataFurnitureRecipe;
}

const MtDTI& CDataGameItemStorage::getDTI() const {
    return CDataGameItemStorage::DTI;
}

void* CDataGameItemStorage::operator new(size_t sz, u32 align) {
    return CDataGameItemStorage::getAllocator()->memAlloc(sz, align, CDataGameItemStorage::DTI.getID());
}

void CDataGameItemStorage::operator delete(void* p_addr) {
    CDataGameItemStorage::getAllocator()->memFree(p_addr);
}

MtObject* CDataGameItemStorage::MyDTI::newInstance() const {
    return new (16u) CDataGameItemStorage;
}

const MtDTI& CDataGameItemStorageInfo::getDTI() const {
    return CDataGameItemStorageInfo::DTI;
}

void* CDataGameItemStorageInfo::operator new(size_t sz, u32 align) {
    return CDataGameItemStorageInfo::getAllocator()->memAlloc(sz, align, CDataGameItemStorageInfo::DTI.getID());
}

void CDataGameItemStorageInfo::operator delete(void* p_addr) {
    CDataGameItemStorageInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataGameItemStorageInfo::MyDTI::newInstance() const {
    return new (16u) CDataGameItemStorageInfo;
}

const MtDTI& CDataItemEquipElement::getDTI() const {
    return CDataItemEquipElement::DTI;
}

void* CDataItemEquipElement::operator new(size_t sz, u32 align) {
    return CDataItemEquipElement::getAllocator()->memAlloc(sz, align, CDataItemEquipElement::DTI.getID());
}

void CDataItemEquipElement::operator delete(void* p_addr) {
    CDataItemEquipElement::getAllocator()->memFree(p_addr);
}

MtObject* CDataItemEquipElement::MyDTI::newInstance() const {
    return new (16u) CDataItemEquipElement;
}

const MtDTI& CDataItemList::getDTI() const {
    return CDataItemList::DTI;
}

void* CDataItemList::operator new(size_t sz, u32 align) {
    return CDataItemList::getAllocator()->memAlloc(sz, align, CDataItemList::DTI.getID());
}

void CDataItemList::operator delete(void* p_addr) {
    CDataItemList::getAllocator()->memFree(p_addr);
}

MtObject* CDataItemList::MyDTI::newInstance() const {
    return new (16u) CDataItemList;
}

const MtDTI& CDataItemUIDList::getDTI() const {
    return CDataItemUIDList::DTI;
}

void* CDataItemUIDList::operator new(size_t sz, u32 align) {
    return CDataItemUIDList::getAllocator()->memAlloc(sz, align, CDataItemUIDList::DTI.getID());
}

void CDataItemUIDList::operator delete(void* p_addr) {
    CDataItemUIDList::getAllocator()->memFree(p_addr);
}

MtObject* CDataItemUIDList::MyDTI::newInstance() const {
    return new (16u) CDataItemUIDList;
}

const MtDTI& CDataItemUpdateResult::getDTI() const {
    return CDataItemUpdateResult::DTI;
}

void* CDataItemUpdateResult::operator new(size_t sz, u32 align) {
    return CDataItemUpdateResult::getAllocator()->memAlloc(sz, align, CDataItemUpdateResult::DTI.getID());
}

void CDataItemUpdateResult::operator delete(void* p_addr) {
    CDataItemUpdateResult::getAllocator()->memFree(p_addr);
}

MtObject* CDataItemUpdateResult::MyDTI::newInstance() const {
    return new (16u) CDataItemUpdateResult;
}

const MtDTI& CDataJewelryEquipLimit::getDTI() const {
    return CDataJewelryEquipLimit::DTI;
}

void* CDataJewelryEquipLimit::operator new(size_t sz, u32 align) {
    return CDataJewelryEquipLimit::getAllocator()->memAlloc(sz, align, CDataJewelryEquipLimit::DTI.getID());
}

void CDataJewelryEquipLimit::operator delete(void* p_addr) {
    CDataJewelryEquipLimit::getAllocator()->memFree(p_addr);
}

MtObject* CDataJewelryEquipLimit::MyDTI::newInstance() const {
    return new (16u) CDataJewelryEquipLimit;
}

const MtDTI& CDataMoveItemUID::getDTI() const {
    return CDataMoveItemUID::DTI;
}

MtObject* CDataMoveItemUID::MyDTI::newInstance() const {
    return new (16u) CDataMoveItemUID;
}

const MtDTI& CDataMoveItemUIDFromTo::getDTI() const {
    return CDataMoveItemUIDFromTo::DTI;
}

void* CDataMoveItemUIDFromTo::operator new(size_t sz, u32 align) {
    return CDataMoveItemUIDFromTo::getAllocator()->memAlloc(sz, align, CDataMoveItemUIDFromTo::DTI.getID());
}

void CDataMoveItemUIDFromTo::operator delete(void* p_addr) {
    CDataMoveItemUIDFromTo::getAllocator()->memFree(p_addr);
}

MtObject* CDataMoveItemUIDFromTo::MyDTI::newInstance() const {
    return new (16u) CDataMoveItemUIDFromTo;
}

const MtDTI& CDataMoveSlotItem::getDTI() const {
    return CDataMoveSlotItem::DTI;
}

MtObject* CDataMoveSlotItem::MyDTI::newInstance() const {
    return new (16u) CDataMoveSlotItem;
}

const MtDTI& CDataMoveSlotItemResult::getDTI() const {
    return CDataMoveSlotItemResult::DTI;
}

MtObject* CDataMoveSlotItemResult::MyDTI::newInstance() const {
    return new (16u) CDataMoveSlotItemResult;
}

const MtDTI& CDataPresetEquipInfo::getDTI() const {
    return CDataPresetEquipInfo::DTI;
}

void* CDataPresetEquipInfo::operator new(size_t sz, u32 align) {
    return CDataPresetEquipInfo::getAllocator()->memAlloc(sz, align, CDataPresetEquipInfo::DTI.getID());
}

void CDataPresetEquipInfo::operator delete(void* p_addr) {
    CDataPresetEquipInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataPresetEquipInfo::MyDTI::newInstance() const {
    return new (16u) CDataPresetEquipInfo;
}

const MtDTI& CDataS2CCharacterEquipInfo::getDTI() const {
    return CDataS2CCharacterEquipInfo::DTI;
}

void* CDataS2CCharacterEquipInfo::operator new(size_t sz, u32 align) {
    return CDataS2CCharacterEquipInfo::getAllocator()->memAlloc(sz, align, CDataS2CCharacterEquipInfo::DTI.getID());
}

void CDataS2CCharacterEquipInfo::operator delete(void* p_addr) {
    CDataS2CCharacterEquipInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataS2CCharacterEquipInfo::MyDTI::newInstance() const {
    return new (16u) CDataS2CCharacterEquipInfo;
}

const MtDTI& CDataS2CPawnEquipInfo::getDTI() const {
    return CDataS2CPawnEquipInfo::DTI;
}

void* CDataS2CPawnEquipInfo::operator new(size_t sz, u32 align) {
    return CDataS2CPawnEquipInfo::getAllocator()->memAlloc(sz, align, CDataS2CPawnEquipInfo::DTI.getID());
}

void CDataS2CPawnEquipInfo::operator delete(void* p_addr) {
    CDataS2CPawnEquipInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataS2CPawnEquipInfo::MyDTI::newInstance() const {
    return new (16u) CDataS2CPawnEquipInfo;
}

const MtDTI& CDataStorageItemUIDList::getDTI() const {
    return CDataStorageItemUIDList::DTI;
}

void* CDataStorageItemUIDList::operator new(size_t sz, u32 align) {
    return CDataStorageItemUIDList::getAllocator()->memAlloc(sz, align, CDataStorageItemUIDList::DTI.getID());
}

void CDataStorageItemUIDList::operator delete(void* p_addr) {
    CDataStorageItemUIDList::getAllocator()->memFree(p_addr);
}

MtObject* CDataStorageItemUIDList::MyDTI::newInstance() const {
    return new (16u) CDataStorageItemUIDList;
}

inline CDataEquipElementParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEquipElementParam::MyDTI CDataEquipElementParam::DTI("CDataEquipElementParam", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataEquipItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEquipItemInfo::MyDTI CDataEquipItemInfo::DTI("CDataEquipItemInfo", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataItemList::MyDTI CDataItemList::DTI("CDataItemList", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

inline CDataItemUpdateResult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataItemUpdateResult::MyDTI CDataItemUpdateResult::DTI("CDataItemUpdateResult", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

inline CDataItemUIDList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataItemUIDList::MyDTI CDataItemUIDList::DTI("CDataItemUIDList", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataMoveItemUID::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMoveItemUID::MyDTI CDataMoveItemUID::DTI("CDataMoveItemUID", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataMoveSlotItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMoveSlotItem::MyDTI CDataMoveSlotItem::DTI("CDataMoveSlotItem", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataMoveItemUIDFromTo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMoveItemUIDFromTo::MyDTI CDataMoveItemUIDFromTo::DTI("CDataMoveItemUIDFromTo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataMoveSlotItemResult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMoveSlotItemResult::MyDTI CDataMoveSlotItemResult::DTI("CDataMoveSlotItemResult", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataStorageItemUIDList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataStorageItemUIDList::MyDTI CDataStorageItemUIDList::DTI("CDataStorageItemUIDList", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataC2SChangeCharacterEquipInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataC2SChangeCharacterEquipInfo::MyDTI CDataC2SChangeCharacterEquipInfo::DTI("CDataC2SChangeCharacterEquipInfo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataChangeEquipJobItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataChangeEquipJobItem::MyDTI CDataChangeEquipJobItem::DTI("CDataChangeEquipJobItem", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataS2CCharacterEquipInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataS2CCharacterEquipInfo::MyDTI CDataS2CCharacterEquipInfo::DTI("CDataS2CCharacterEquipInfo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataEquipJobItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEquipJobItem::MyDTI CDataEquipJobItem::DTI("CDataEquipJobItem", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataS2CPawnEquipInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataS2CPawnEquipInfo::MyDTI CDataS2CPawnEquipInfo::DTI("CDataS2CPawnEquipInfo", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

inline CDataPresetEquipInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPresetEquipInfo::MyDTI CDataPresetEquipInfo::DTI("CDataPresetEquipInfo", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataEquipPreset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEquipPreset::MyDTI CDataEquipPreset::DTI("CDataEquipPreset", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

inline CDataItemEquipElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataItemEquipElement::MyDTI CDataItemEquipElement::DTI("CDataItemEquipElement", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataEquipBindNotice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEquipBindNotice::MyDTI CDataEquipBindNotice::DTI("CDataEquipBindNotice", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataCharacterItemSlotInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterItemSlotInfo::MyDTI CDataCharacterItemSlotInfo::DTI("CDataCharacterItemSlotInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataGameItemStorage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGameItemStorage::MyDTI CDataGameItemStorage::DTI("CDataGameItemStorage", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataGameItemStorageInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGameItemStorageInfo::MyDTI CDataGameItemStorageInfo::DTI("CDataGameItemStorageInfo", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataFurnitureLayoutData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataFurnitureLayoutData::MyDTI CDataFurnitureLayoutData::DTI("CDataFurnitureLayoutData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataFurnitureLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataFurnitureLayout::MyDTI CDataFurnitureLayout::DTI("CDataFurnitureLayout", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataFurnitureRecipe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataFurnitureRecipe::MyDTI CDataFurnitureRecipe::DTI("CDataFurnitureRecipe", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataJewelryEquipLimit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataJewelryEquipLimit::MyDTI CDataJewelryEquipLimit::DTI("CDataJewelryEquipLimit", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

