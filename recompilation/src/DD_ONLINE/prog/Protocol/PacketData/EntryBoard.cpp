// Reconstructed from the game's DWARF debug information.
#include <new>
#include "EntryBoard.h"
#include "Common.h"
#include "Community.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataEntryBoardItemSearchParameter::getDTI() const {
    return CDataEntryBoardItemSearchParameter::DTI;
}

void CDataEntryBoardItemSearchParameter::operator delete(void* p_addr) {
    CDataEntryBoardItemSearchParameter::getAllocator()->memFree(p_addr);
}

MtObject* CDataEntryBoardItemSearchParameter::MyDTI::newInstance() const {
    return new (16u) CDataEntryBoardItemSearchParameter;
}

const MtDTI& CDataEntryItem::getDTI() const {
    return CDataEntryItem::DTI;
}

void* CDataEntryItem::operator new(size_t sz, u32 align) {
    return CDataEntryItem::getAllocator()->memAlloc(sz, align, CDataEntryItem::DTI.getID());
}

void CDataEntryItem::operator delete(void* p_addr) {
    CDataEntryItem::getAllocator()->memFree(p_addr);
}

MtObject* CDataEntryItem::MyDTI::newInstance() const {
    return new (16u) CDataEntryItem;
}

const MtDTI& CDataEntryItemParam::getDTI() const {
    return CDataEntryItemParam::DTI;
}

void CDataEntryItemParam::operator delete(void* p_addr) {
    CDataEntryItemParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataEntryItemParam::MyDTI::newInstance() const {
    return new (16u) CDataEntryItemParam;
}

const MtDTI& CDataEntryMemberData::getDTI() const {
    return CDataEntryMemberData::DTI;
}

void* CDataEntryMemberData::operator new(size_t sz, u32 align) {
    return CDataEntryMemberData::getAllocator()->memAlloc(sz, align, CDataEntryMemberData::DTI.getID());
}

void CDataEntryMemberData::operator delete(void* p_addr) {
    CDataEntryMemberData::getAllocator()->memFree(p_addr);
}

MtObject* CDataEntryMemberData::MyDTI::newInstance() const {
    return new (16u) CDataEntryMemberData;
}

const MtDTI& CDataEntryRecruitData::getDTI() const {
    return CDataEntryRecruitData::DTI;
}

void* CDataEntryRecruitData::operator new(size_t sz, u32 align) {
    return CDataEntryRecruitData::getAllocator()->memAlloc(sz, align, CDataEntryRecruitData::DTI.getID());
}

void CDataEntryRecruitData::operator delete(void* p_addr) {
    CDataEntryRecruitData::getAllocator()->memFree(p_addr);
}

MtObject* CDataEntryRecruitData::MyDTI::newInstance() const {
    return new (16u) CDataEntryRecruitData;
}

const MtDTI& CDataEntryRecruitJob::getDTI() const {
    return CDataEntryRecruitJob::DTI;
}

void* CDataEntryRecruitJob::operator new(size_t sz, u32 align) {
    return CDataEntryRecruitJob::getAllocator()->memAlloc(sz, align, CDataEntryRecruitJob::DTI.getID());
}

void CDataEntryRecruitJob::operator delete(void* p_addr) {
    CDataEntryRecruitJob::getAllocator()->memFree(p_addr);
}

MtObject* CDataEntryRecruitJob::MyDTI::newInstance() const {
    return new (16u) CDataEntryRecruitJob;
}

inline CDataEntryRecruitJob::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEntryRecruitJob::MyDTI CDataEntryRecruitJob::DTI("CDataEntryRecruitJob", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataEntryRecruitData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEntryRecruitData::MyDTI CDataEntryRecruitData::DTI("CDataEntryRecruitData", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataEntryMemberData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEntryMemberData::MyDTI CDataEntryMemberData::DTI("CDataEntryMemberData", &::CPacketDataBase::DTI, 120ul, 0u, 0u);

inline CDataEntryItemParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEntryItemParam::MyDTI CDataEntryItemParam::DTI("CDataEntryItemParam", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

inline CDataEntryItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEntryItem::MyDTI CDataEntryItem::DTI("CDataEntryItem", &::CPacketDataBase::DTI, 128ul, 0u, 0u);

inline CDataEntryBoardItemSearchParameter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEntryBoardItemSearchParameter::MyDTI CDataEntryBoardItemSearchParameter::DTI("CDataEntryBoardItemSearchParameter", &::CPacketDataBase::DTI, 88ul, 0u, 0u);

