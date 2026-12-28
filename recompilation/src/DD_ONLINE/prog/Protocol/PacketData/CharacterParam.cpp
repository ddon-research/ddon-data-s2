// Reconstructed from the game's DWARF debug information.
#include <new>
#include "CharacterParam.h"
#include "Achievement.h"
#include "Character.h"
#include "CharacterCommon.h"
#include "CharacterEdit.h"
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

MtObject* CDataPlayPointData::MyDTI::newInstance() const {
    return new (16u) CDataPlayPointData;
}

void CDataPlayPointData::operator delete(void* p_addr) {
    CDataPlayPointData::getAllocator()->memFree(p_addr);
}

MtObject* CDataJobPlayPoint::MyDTI::newInstance() const {
    return new (16u) CDataJobPlayPoint;
}

void* CDataJobPlayPoint::operator new(size_t sz, u32 align) {
    return CDataJobPlayPoint::getAllocator()->memAlloc(sz, align, CDataJobPlayPoint::DTI.getID());
}

void CDataJobPlayPoint::operator delete(void* p_addr) {
    CDataJobPlayPoint::getAllocator()->memFree(p_addr);
}

MtObject* CDataJobExpMode::MyDTI::newInstance() const {
    return new (16u) CDataJobExpMode;
}

void* CDataJobExpMode::operator new(size_t sz, u32 align) {
    return CDataJobExpMode::getAllocator()->memAlloc(sz, align, CDataJobExpMode::DTI.getID());
}

MtObject* CDataJobValueShopItem::MyDTI::newInstance() const {
    return new (16u) CDataJobValueShopItem;
}

void* CDataJobValueShopItem::operator new(size_t sz, u32 align) {
    return CDataJobValueShopItem::getAllocator()->memAlloc(sz, align, CDataJobValueShopItem::DTI.getID());
}

void CDataJobValueShopItem::operator delete(void* p_addr) {
    CDataJobValueShopItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterInfo::MyDTI::newInstance() const {
    return new (16u) CDataCharacterInfo;
}

void CDataCharacterInfo::operator delete(void* p_addr) {
    CDataCharacterInfo::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataCharacterInfo::getDTI() const {
    return CDataCharacterInfo::DTI;
}

CDataCharacterInfo::CDataCharacterInfo() : m_unCharacterId(0), m_unUserId(0), m_unVersion(0), m_ucJob(0), m_ucJewelrySlotNum(0), m_ucMyPawnSlotNum(0), m_ucRentalPawnSlotNum(0) {
    m_ucArisenProfileShareRange = 0;
    m_ucOnlineStatus = 0;
    m_bHideEquipHead = 0;
    m_bHideEquipLantern = 0;
    m_bHideEquipHeadPawn = 0;
    m_bHideEquipLanternPawn = 0;
}

const MtDTI& CDataJobValueShopItem::getDTI() const {
    return CDataJobValueShopItem::DTI;
}

const MtDTI& CDataJobExpMode::getDTI() const {
    return CDataJobExpMode::DTI;
}

const MtDTI& CDataJobPlayPoint::getDTI() const {
    return CDataJobPlayPoint::DTI;
}

const MtDTI& CDataPlayPointData::getDTI() const {
    return CDataPlayPointData::DTI;
}

inline CDataPlayPointData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPlayPointData::MyDTI CDataPlayPointData::DTI("CDataPlayPointData", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataJobPlayPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataJobPlayPoint::MyDTI CDataJobPlayPoint::DTI("CDataJobPlayPoint", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataJobExpMode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataJobExpMode::MyDTI CDataJobExpMode::DTI("CDataJobExpMode", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataJobValueShopItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataJobValueShopItem::MyDTI CDataJobValueShopItem::DTI("CDataJobValueShopItem", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCharacterInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterInfo::MyDTI CDataCharacterInfo::DTI("CDataCharacterInfo", &::CPacketDataBase::DTI, 712ul, 0u, 0u);

