// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Gacha.h"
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

MtObject* CDataGachaSettlementInfo::MyDTI::newInstance() const {
    return new (16u) CDataGachaSettlementInfo;
}

void* CDataGachaSettlementInfo::operator new(size_t sz, u32 align) {
    return CDataGachaSettlementInfo::getAllocator()->memAlloc(sz, align, CDataGachaSettlementInfo::DTI.getID());
}

void CDataGachaSettlementInfo::operator delete(void* p_addr) {
    CDataGachaSettlementInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataGachaItemInfo::MyDTI::newInstance() const {
    return new (16u) CDataGachaItemInfo;
}

void* CDataGachaItemInfo::operator new(size_t sz, u32 align) {
    return CDataGachaItemInfo::getAllocator()->memAlloc(sz, align, CDataGachaItemInfo::DTI.getID());
}

void CDataGachaItemInfo::operator delete(void* p_addr) {
    CDataGachaItemInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataGachaDrawInfo::MyDTI::newInstance() const {
    return new (16u) CDataGachaDrawInfo;
}

void* CDataGachaDrawInfo::operator new(size_t sz, u32 align) {
    return CDataGachaDrawInfo::getAllocator()->memAlloc(sz, align, CDataGachaDrawInfo::DTI.getID());
}

void CDataGachaDrawInfo::operator delete(void* p_addr) {
    CDataGachaDrawInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataGachaDrawGroupInfo::MyDTI::newInstance() const {
    return new (16u) CDataGachaDrawGroupInfo;
}

void* CDataGachaDrawGroupInfo::operator new(size_t sz, u32 align) {
    return CDataGachaDrawGroupInfo::getAllocator()->memAlloc(sz, align, CDataGachaDrawGroupInfo::DTI.getID());
}

void CDataGachaDrawGroupInfo::operator delete(void* p_addr) {
    CDataGachaDrawGroupInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataGachaInfo::MyDTI::newInstance() const {
    return new (16u) CDataGachaInfo;
}

void* CDataGachaInfo::operator new(size_t sz, u32 align) {
    return CDataGachaInfo::getAllocator()->memAlloc(sz, align, CDataGachaInfo::DTI.getID());
}

void CDataGachaInfo::operator delete(void* p_addr) {
    CDataGachaInfo::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataGachaInfo::getDTI() const {
    return CDataGachaInfo::DTI;
}

const MtDTI& CDataGachaDrawGroupInfo::getDTI() const {
    return CDataGachaDrawGroupInfo::DTI;
}

const MtDTI& CDataGachaDrawInfo::getDTI() const {
    return CDataGachaDrawInfo::DTI;
}

const MtDTI& CDataGachaItemInfo::getDTI() const {
    return CDataGachaItemInfo::DTI;
}

const MtDTI& CDataGachaSettlementInfo::getDTI() const {
    return CDataGachaSettlementInfo::DTI;
}

inline CDataGachaSettlementInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGachaSettlementInfo::MyDTI CDataGachaSettlementInfo::DTI("CDataGachaSettlementInfo", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataGachaItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGachaItemInfo::MyDTI CDataGachaItemInfo::DTI("CDataGachaItemInfo", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataGachaDrawInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGachaDrawInfo::MyDTI CDataGachaDrawInfo::DTI("CDataGachaDrawInfo", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataGachaDrawGroupInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGachaDrawGroupInfo::MyDTI CDataGachaDrawGroupInfo::DTI("CDataGachaDrawGroupInfo", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

inline CDataGachaInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGachaInfo::MyDTI CDataGachaInfo::DTI("CDataGachaInfo", &::CPacketDataBase::DTI, 128ul, 0u, 0u);

