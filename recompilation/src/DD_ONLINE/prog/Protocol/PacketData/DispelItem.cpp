// Reconstructed from the game's DWARF debug information.
#include <new>
#include "DispelItem.h"
#include "Character.h"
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

MtObject* CDataGetDispelItem::MyDTI::newInstance() const {
    return new (16u) CDataGetDispelItem;
}

void* CDataGetDispelItem::operator new(size_t sz, u32 align) {
    return CDataGetDispelItem::getAllocator()->memAlloc(sz, align, CDataGetDispelItem::DTI.getID());
}

MtObject* CDataDispelLotCrest::MyDTI::newInstance() const {
    return new (16u) CDataDispelLotCrest;
}

void* CDataDispelLotCrest::operator new(size_t sz, u32 align) {
    return CDataDispelLotCrest::getAllocator()->memAlloc(sz, align, CDataDispelLotCrest::DTI.getID());
}

void CDataDispelLotCrest::operator delete(void* p_addr) {
    CDataDispelLotCrest::getAllocator()->memFree(p_addr);
}

MtObject* CDataDispelLotColor::MyDTI::newInstance() const {
    return new (16u) CDataDispelLotColor;
}

void* CDataDispelLotColor::operator new(size_t sz, u32 align) {
    return CDataDispelLotColor::getAllocator()->memAlloc(sz, align, CDataDispelLotColor::DTI.getID());
}

void CDataDispelLotColor::operator delete(void* p_addr) {
    CDataDispelLotColor::getAllocator()->memFree(p_addr);
}

MtObject* CDataDispelLotPlus::MyDTI::newInstance() const {
    return new (16u) CDataDispelLotPlus;
}

void* CDataDispelLotPlus::operator new(size_t sz, u32 align) {
    return CDataDispelLotPlus::getAllocator()->memAlloc(sz, align, CDataDispelLotPlus::DTI.getID());
}

void CDataDispelLotPlus::operator delete(void* p_addr) {
    CDataDispelLotPlus::getAllocator()->memFree(p_addr);
}

MtObject* CDataDispelLotItem::MyDTI::newInstance() const {
    return new (16u) CDataDispelLotItem;
}

void CDataDispelLotItem::operator delete(void* p_addr) {
    CDataDispelLotItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataDispelLotData::MyDTI::newInstance() const {
    return new (16u) CDataDispelLotData;
}

void* CDataDispelLotData::operator new(size_t sz, u32 align) {
    return CDataDispelLotData::getAllocator()->memAlloc(sz, align, CDataDispelLotData::DTI.getID());
}

void CDataDispelLotData::operator delete(void* p_addr) {
    CDataDispelLotData::getAllocator()->memFree(p_addr);
}

MtObject* CDataDispelBaseItemData::MyDTI::newInstance() const {
    return new (16u) CDataDispelBaseItemData;
}

void* CDataDispelBaseItemData::operator new(size_t sz, u32 align) {
    return CDataDispelBaseItemData::getAllocator()->memAlloc(sz, align, CDataDispelBaseItemData::DTI.getID());
}

void CDataDispelBaseItemData::operator delete(void* p_addr) {
    CDataDispelBaseItemData::getAllocator()->memFree(p_addr);
}

MtObject* CDataDispelBaseItem::MyDTI::newInstance() const {
    return new (16u) CDataDispelBaseItem;
}

void* CDataDispelBaseItem::operator new(size_t sz, u32 align) {
    return CDataDispelBaseItem::getAllocator()->memAlloc(sz, align, CDataDispelBaseItem::DTI.getID());
}

void CDataDispelBaseItem::operator delete(void* p_addr) {
    CDataDispelBaseItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataDispelResultInfo::MyDTI::newInstance() const {
    return new (16u) CDataDispelResultInfo;
}

void* CDataDispelResultInfo::operator new(size_t sz, u32 align) {
    return CDataDispelResultInfo::getAllocator()->memAlloc(sz, align, CDataDispelResultInfo::DTI.getID());
}

void CDataDispelResultInfo::operator delete(void* p_addr) {
    CDataDispelResultInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataDispelMasterCategoryInfo::MyDTI::newInstance() const {
    return new (16u) CDataDispelMasterCategoryInfo;
}

MtObject* CDataDispelCategoryInfo::MyDTI::newInstance() const {
    return new (16u) CDataDispelCategoryInfo;
}

void* CDataDispelCategoryInfo::operator new(size_t sz, u32 align) {
    return CDataDispelCategoryInfo::getAllocator()->memAlloc(sz, align, CDataDispelCategoryInfo::DTI.getID());
}

void CDataDispelCategoryInfo::operator delete(void* p_addr) {
    CDataDispelCategoryInfo::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataDispelCategoryInfo::getDTI() const {
    return CDataDispelCategoryInfo::DTI;
}

const MtDTI& CDataDispelMasterCategoryInfo::getDTI() const {
    return CDataDispelMasterCategoryInfo::DTI;
}

const MtDTI& CDataDispelResultInfo::getDTI() const {
    return CDataDispelResultInfo::DTI;
}

const MtDTI& CDataDispelBaseItem::getDTI() const {
    return CDataDispelBaseItem::DTI;
}

const MtDTI& CDataDispelBaseItemData::getDTI() const {
    return CDataDispelBaseItemData::DTI;
}

const MtDTI& CDataDispelLotData::getDTI() const {
    return CDataDispelLotData::DTI;
}

const MtDTI& CDataDispelLotItem::getDTI() const {
    return CDataDispelLotItem::DTI;
}

const MtDTI& CDataDispelLotPlus::getDTI() const {
    return CDataDispelLotPlus::DTI;
}

const MtDTI& CDataDispelLotColor::getDTI() const {
    return CDataDispelLotColor::DTI;
}

const MtDTI& CDataDispelLotCrest::getDTI() const {
    return CDataDispelLotCrest::DTI;
}

const MtDTI& CDataGetDispelItem::getDTI() const {
    return CDataGetDispelItem::DTI;
}

inline CDataGetDispelItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGetDispelItem::MyDTI CDataGetDispelItem::DTI("CDataGetDispelItem", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataDispelLotCrest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDispelLotCrest::MyDTI CDataDispelLotCrest::DTI("CDataDispelLotCrest", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataDispelLotColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDispelLotColor::MyDTI CDataDispelLotColor::DTI("CDataDispelLotColor", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataDispelLotPlus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDispelLotPlus::MyDTI CDataDispelLotPlus::DTI("CDataDispelLotPlus", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataDispelLotItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDispelLotItem::MyDTI CDataDispelLotItem::DTI("CDataDispelLotItem", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataDispelLotData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDispelLotData::MyDTI CDataDispelLotData::DTI("CDataDispelLotData", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

inline CDataDispelBaseItemData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDispelBaseItemData::MyDTI CDataDispelBaseItemData::DTI("CDataDispelBaseItemData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataDispelBaseItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDispelBaseItem::MyDTI CDataDispelBaseItem::DTI("CDataDispelBaseItem", &::CPacketDataBase::DTI, 160ul, 0u, 0u);

inline CDataDispelResultInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDispelResultInfo::MyDTI CDataDispelResultInfo::DTI("CDataDispelResultInfo", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataDispelMasterCategoryInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDispelMasterCategoryInfo::MyDTI CDataDispelMasterCategoryInfo::DTI("CDataDispelMasterCategoryInfo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataDispelCategoryInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataDispelCategoryInfo::MyDTI CDataDispelCategoryInfo::DTI("CDataDispelCategoryInfo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

