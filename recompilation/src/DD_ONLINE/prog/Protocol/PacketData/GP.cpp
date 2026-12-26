// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "GP.h"
#include "Common.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataCAPtoGPChangeElement::getDTI() const {
    return CDataCAPtoGPChangeElement::DTI;
}

void* CDataCAPtoGPChangeElement::operator new(size_t sz, u32 align) {
    return CDataCAPtoGPChangeElement::getAllocator()->memAlloc(sz, align, CDataCAPtoGPChangeElement::DTI.getID());
}

void CDataCAPtoGPChangeElement::operator delete(void* p_addr) {
    CDataCAPtoGPChangeElement::getAllocator()->memFree(p_addr);
}

MtObject* CDataCAPtoGPChangeElement::MyDTI::newInstance() const {
    return new (16u) CDataCAPtoGPChangeElement;
}

const MtDTI& CDataGPCourseAvailable::getDTI() const {
    return CDataGPCourseAvailable::DTI;
}

void* CDataGPCourseAvailable::operator new(size_t sz, u32 align) {
    return CDataGPCourseAvailable::getAllocator()->memAlloc(sz, align, CDataGPCourseAvailable::DTI.getID());
}

void CDataGPCourseAvailable::operator delete(void* p_addr) {
    CDataGPCourseAvailable::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPCourseAvailable::MyDTI::newInstance() const {
    return new (16u) CDataGPCourseAvailable;
}

const MtDTI& CDataGPCourseEffect::getDTI() const {
    return CDataGPCourseEffect::DTI;
}

MtObject* CDataGPCourseEffect::MyDTI::newInstance() const {
    return new (16u) CDataGPCourseEffect;
}

const MtDTI& CDataGPCourseEffectParam::getDTI() const {
    return CDataGPCourseEffectParam::DTI;
}

void* CDataGPCourseEffectParam::operator new(size_t sz, u32 align) {
    return CDataGPCourseEffectParam::getAllocator()->memAlloc(sz, align, CDataGPCourseEffectParam::DTI.getID());
}

void CDataGPCourseEffectParam::operator delete(void* p_addr) {
    CDataGPCourseEffectParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPCourseEffectParam::MyDTI::newInstance() const {
    return new (16u) CDataGPCourseEffectParam;
}

const MtDTI& CDataGPCourseEffectSet::getDTI() const {
    return CDataGPCourseEffectSet::DTI;
}

MtObject* CDataGPCourseEffectSet::MyDTI::newInstance() const {
    return new (16u) CDataGPCourseEffectSet;
}

const MtDTI& CDataGPCourseInfo::getDTI() const {
    return CDataGPCourseInfo::DTI;
}

void* CDataGPCourseInfo::operator new(size_t sz, u32 align) {
    return CDataGPCourseInfo::getAllocator()->memAlloc(sz, align, CDataGPCourseInfo::DTI.getID());
}

void CDataGPCourseInfo::operator delete(void* p_addr) {
    CDataGPCourseInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPCourseInfo::MyDTI::newInstance() const {
    return new (16u) CDataGPCourseInfo;
}

const MtDTI& CDataGPCourseValid::getDTI() const {
    return CDataGPCourseValid::DTI;
}

void* CDataGPCourseValid::operator new(size_t sz, u32 align) {
    return CDataGPCourseValid::getAllocator()->memAlloc(sz, align, CDataGPCourseValid::DTI.getID());
}

void CDataGPCourseValid::operator delete(void* p_addr) {
    CDataGPCourseValid::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPCourseValid::MyDTI::newInstance() const {
    return new (16u) CDataGPCourseValid;
}

const MtDTI& CDataGPDetail::getDTI() const {
    return CDataGPDetail::DTI;
}

void* CDataGPDetail::operator new(size_t sz, u32 align) {
    return CDataGPDetail::getAllocator()->memAlloc(sz, align, CDataGPDetail::DTI.getID());
}

void CDataGPDetail::operator delete(void* p_addr) {
    CDataGPDetail::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPDetail::MyDTI::newInstance() const {
    // workaround
    CDataGPDetail* t1 = static_cast<CDataGPDetail*>(CDataGPDetail::operator new(sizeof(CDataGPDetail), 16u));
    new (t1) CDataGPDetail(*t1);
    t1->m_unGP = 0;
    t1->m_unMax = 0;
    t1->m_bIsFree = false;
    t1->m_unGetType = 0;
    t1->m_ullExpire = 0;
    t1->m_ullCreated = 0;
    return t1;
}

const MtDTI& CDataGPEditVoiceBuyHistory::getDTI() const {
    return CDataGPEditVoiceBuyHistory::DTI;
}

void* CDataGPEditVoiceBuyHistory::operator new(size_t sz, u32 align) {
    return CDataGPEditVoiceBuyHistory::getAllocator()->memAlloc(sz, align, CDataGPEditVoiceBuyHistory::DTI.getID());
}

void CDataGPEditVoiceBuyHistory::operator delete(void* p_addr) {
    CDataGPEditVoiceBuyHistory::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPEditVoiceBuyHistory::MyDTI::newInstance() const {
    return new (16u) CDataGPEditVoiceBuyHistory;
}

const MtDTI& CDataGPGetHistroy::getDTI() const {
    return CDataGPGetHistroy::DTI;
}

MtObject* CDataGPGetHistroy::MyDTI::newInstance() const {
    return new (16u) CDataGPGetHistroy;
}

const MtDTI& CDataGPPeriod::getDTI() const {
    return CDataGPPeriod::DTI;
}

void* CDataGPPeriod::operator new(size_t sz, u32 align) {
    return CDataGPPeriod::getAllocator()->memAlloc(sz, align, CDataGPPeriod::DTI.getID());
}

void CDataGPPeriod::operator delete(void* p_addr) {
    CDataGPPeriod::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPPeriod::MyDTI::newInstance() const {
    return new (16u) CDataGPPeriod;
}

const MtDTI& CDataGPShopBuyHistoryElement::getDTI() const {
    return CDataGPShopBuyHistoryElement::DTI;
}

void* CDataGPShopBuyHistoryElement::operator new(size_t sz, u32 align) {
    return CDataGPShopBuyHistoryElement::getAllocator()->memAlloc(sz, align, CDataGPShopBuyHistoryElement::DTI.getID());
}

void CDataGPShopBuyHistoryElement::operator delete(void* p_addr) {
    CDataGPShopBuyHistoryElement::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPShopBuyHistoryElement::MyDTI::newInstance() const {
    return new (16u) CDataGPShopBuyHistoryElement;
}

const MtDTI& CDataGPShopDisplayLineup::getDTI() const {
    return CDataGPShopDisplayLineup::DTI;
}

void* CDataGPShopDisplayLineup::operator new(size_t sz, u32 align) {
    return CDataGPShopDisplayLineup::getAllocator()->memAlloc(sz, align, CDataGPShopDisplayLineup::DTI.getID());
}

void CDataGPShopDisplayLineup::operator delete(void* p_addr) {
    CDataGPShopDisplayLineup::getAllocator()->memFree(p_addr);
}

CDataGPShopDisplayLineup::CDataGPShopDisplayLineup(u32 in_ID, u32 in_Category, u8 in_IconId, u32 in_GP, u32 in_DiscountType, u32 in_DiscountGP, const char* in_strName, const char* in_strComment, u32 in_LineupID, u32 in_BackIconID, u32 in_FrameIconID, u32 in_BehaviorAfterBuyingType) : m_unID(in_ID), m_unCategory(in_Category), m_ucIconId(in_IconId), m_unGP(in_GP), m_unDiscountType(in_DiscountType), m_unDiscountGP(in_DiscountGP), m_wstrName(in_strName), m_wstrComment(in_strComment), m_unLineupID(in_LineupID), m_unBackIconID(in_BackIconID), m_unFrameIconID(in_FrameIconID), m_unBehaviorAfterBuyingType(in_BehaviorAfterBuyingType) {
}

MtObject* CDataGPShopDisplayLineup::MyDTI::newInstance() const {
    return new (16u) CDataGPShopDisplayLineup;
}

const MtDTI& CDataGPShopDisplayType::getDTI() const {
    return CDataGPShopDisplayType::DTI;
}

void* CDataGPShopDisplayType::operator new(size_t sz, u32 align) {
    return CDataGPShopDisplayType::getAllocator()->memAlloc(sz, align, CDataGPShopDisplayType::DTI.getID());
}

void CDataGPShopDisplayType::operator delete(void* p_addr) {
    CDataGPShopDisplayType::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPShopDisplayType::MyDTI::newInstance() const {
    return new (16u) CDataGPShopDisplayType;
}

const MtDTI& CDataGPShopLineupElementBase::getDTI() const {
    return CDataGPShopLineupElementBase::DTI;
}

void CDataGPShopLineupElementBase::operator delete(void* p_addr) {
    CDataGPShopLineupElementBase::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPShopLineupElementBase::MyDTI::newInstance() const {
    return new (16u) CDataGPShopLineupElementBase;
}

const MtDTI& CDataGPShopLineupElementCourse::getDTI() const {
    return CDataGPShopLineupElementCourse::DTI;
}

void* CDataGPShopLineupElementCourse::operator new(size_t sz, u32 align) {
    return CDataGPShopLineupElementCourse::getAllocator()->memAlloc(sz, align, CDataGPShopLineupElementCourse::DTI.getID());
}

void CDataGPShopLineupElementCourse::operator delete(void* p_addr) {
    CDataGPShopLineupElementCourse::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPShopLineupElementCourse::MyDTI::newInstance() const {
    return new (16u) CDataGPShopLineupElementCourse;
}

const MtDTI& CDataGPShopLineupElementItem::getDTI() const {
    return CDataGPShopLineupElementItem::DTI;
}

void* CDataGPShopLineupElementItem::operator new(size_t sz, u32 align) {
    return CDataGPShopLineupElementItem::getAllocator()->memAlloc(sz, align, CDataGPShopLineupElementItem::DTI.getID());
}

void CDataGPShopLineupElementItem::operator delete(void* p_addr) {
    CDataGPShopLineupElementItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPShopLineupElementItem::MyDTI::newInstance() const {
    return new (16u) CDataGPShopLineupElementItem;
}

const MtDTI& CDataGPShopLineupElementPawn::getDTI() const {
    return CDataGPShopLineupElementPawn::DTI;
}

void* CDataGPShopLineupElementPawn::operator new(size_t sz, u32 align) {
    return CDataGPShopLineupElementPawn::getAllocator()->memAlloc(sz, align, CDataGPShopLineupElementPawn::DTI.getID());
}

void CDataGPShopLineupElementPawn::operator delete(void* p_addr) {
    CDataGPShopLineupElementPawn::getAllocator()->memFree(p_addr);
}

MtObject* CDataGPShopLineupElementPawn::MyDTI::newInstance() const {
    return new (16u) CDataGPShopLineupElementPawn;
}

const MtDTI& CDataGPShopLineupElementPawnVoice::getDTI() const {
    return CDataGPShopLineupElementPawnVoice::DTI;
}

MtObject* CDataGPShopLineupElementPawnVoice::MyDTI::newInstance() const {
    return new (16u) CDataGPShopLineupElementPawnVoice;
}

const MtDTI& CDataGPShopPickupElement::getDTI() const {
    return CDataGPShopPickupElement::DTI;
}

MtObject* CDataGPShopPickupElement::MyDTI::newInstance() const {
    return new (16u) CDataGPShopPickupElement;
}

inline CDataCAPtoGPChangeElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCAPtoGPChangeElement::MyDTI CDataCAPtoGPChangeElement::DTI("CDataCAPtoGPChangeElement", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataGPDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPDetail::MyDTI CDataGPDetail::DTI("CDataGPDetail", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataGPPeriod::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPPeriod::MyDTI CDataGPPeriod::DTI("CDataGPPeriod", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataGPGetHistroy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPGetHistroy::MyDTI CDataGPGetHistroy::DTI("CDataGPGetHistroy", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataGPShopDisplayType::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPShopDisplayType::MyDTI CDataGPShopDisplayType::DTI("CDataGPShopDisplayType", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataGPShopLineupElementBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPShopLineupElementBase::MyDTI CDataGPShopLineupElementBase::DTI("CDataGPShopLineupElementBase", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataGPShopDisplayLineup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPShopDisplayLineup::MyDTI CDataGPShopDisplayLineup::DTI("CDataGPShopDisplayLineup", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataGPShopLineupElementCourse::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPShopLineupElementCourse::MyDTI CDataGPShopLineupElementCourse::DTI("CDataGPShopLineupElementCourse", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataGPShopLineupElementItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPShopLineupElementItem::MyDTI CDataGPShopLineupElementItem::DTI("CDataGPShopLineupElementItem", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataGPShopLineupElementPawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPShopLineupElementPawn::MyDTI CDataGPShopLineupElementPawn::DTI("CDataGPShopLineupElementPawn", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataGPShopLineupElementPawnVoice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPShopLineupElementPawnVoice::MyDTI CDataGPShopLineupElementPawnVoice::DTI("CDataGPShopLineupElementPawnVoice", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

inline CDataGPShopPickupElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPShopPickupElement::MyDTI CDataGPShopPickupElement::DTI("CDataGPShopPickupElement", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataGPShopBuyHistoryElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPShopBuyHistoryElement::MyDTI CDataGPShopBuyHistoryElement::DTI("CDataGPShopBuyHistoryElement", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataGPCourseAvailable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPCourseAvailable::MyDTI CDataGPCourseAvailable::DTI("CDataGPCourseAvailable", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataGPCourseValid::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPCourseValid::MyDTI CDataGPCourseValid::DTI("CDataGPCourseValid", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataGPCourseEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPCourseEffect::MyDTI CDataGPCourseEffect::DTI("CDataGPCourseEffect", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataGPCourseEffectSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPCourseEffectSet::MyDTI CDataGPCourseEffectSet::DTI("CDataGPCourseEffectSet", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataGPEditVoiceBuyHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPEditVoiceBuyHistory::MyDTI CDataGPEditVoiceBuyHistory::DTI("CDataGPEditVoiceBuyHistory", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataGPCourseEffectParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPCourseEffectParam::MyDTI CDataGPCourseEffectParam::DTI("CDataGPCourseEffectParam", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataGPCourseInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGPCourseInfo::MyDTI CDataGPCourseInfo::DTI("CDataGPCourseInfo", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

