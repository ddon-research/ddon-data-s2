// Reconstructed from the game's DWARF debug information.
#include <new>
#include "JobMaster.h"
#include "Item.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataActiveJobOrder::getDTI() const {
    return CDataActiveJobOrder::DTI;
}

void* CDataActiveJobOrder::operator new(size_t sz, u32 align) {
    return CDataActiveJobOrder::getAllocator()->memAlloc(sz, align, CDataActiveJobOrder::DTI.getID());
}

__attribute__((weak)) void CDataActiveJobOrder::operator delete(void* p_addr) {
    CDataActiveJobOrder::getAllocator()->memFree(p_addr);
}

inline CDataActiveJobOrder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataActiveJobOrder::MyDTI CDataActiveJobOrder::DTI("CDataActiveJobOrder", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

MtObject* CDataActiveJobOrder::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataActiveJobOrder;
}

const MtDTI& CDataJobChangeInfo::getDTI() const {
    return CDataJobChangeInfo::DTI;
}

void* CDataJobChangeInfo::operator new(size_t sz, u32 align) {
    return CDataJobChangeInfo::getAllocator()->memAlloc(sz, align, CDataJobChangeInfo::DTI.getID());
}

__attribute__((weak)) void CDataJobChangeInfo::operator delete(void* p_addr) {
    CDataJobChangeInfo::getAllocator()->memFree(p_addr);
}

inline CDataJobChangeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataJobChangeInfo::MyDTI CDataJobChangeInfo::DTI("CDataJobChangeInfo", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

MtObject* CDataJobChangeInfo::MyDTI::newInstance() const {
    return new (16u) CDataJobChangeInfo;
}

const MtDTI& CDataJobOrderProgress::getDTI() const {
    return CDataJobOrderProgress::DTI;
}

void* CDataJobOrderProgress::operator new(size_t sz, u32 align) {
    return CDataJobOrderProgress::getAllocator()->memAlloc(sz, align, CDataJobOrderProgress::DTI.getID());
}

__attribute__((weak)) void CDataJobOrderProgress::operator delete(void* p_addr) {
    CDataJobOrderProgress::getAllocator()->memFree(p_addr);
}

inline CDataJobOrderProgress::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataJobOrderProgress::MyDTI CDataJobOrderProgress::DTI("CDataJobOrderProgress", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

MtObject* CDataJobOrderProgress::MyDTI::newInstance() const {
    return new (16u) CDataJobOrderProgress;
}

const MtDTI& CDataPawnJobChangeInfo::getDTI() const {
    return CDataPawnJobChangeInfo::DTI;
}

void* CDataPawnJobChangeInfo::operator new(size_t sz, u32 align) {
    return CDataPawnJobChangeInfo::getAllocator()->memAlloc(sz, align, CDataPawnJobChangeInfo::DTI.getID());
}

__attribute__((weak)) void CDataPawnJobChangeInfo::operator delete(void* p_addr) {
    CDataPawnJobChangeInfo::getAllocator()->memFree(p_addr);
}

inline CDataPawnJobChangeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnJobChangeInfo::MyDTI CDataPawnJobChangeInfo::DTI("CDataPawnJobChangeInfo", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

MtObject* CDataPawnJobChangeInfo::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataPawnJobChangeInfo;
}

const MtDTI& CDataReleaseElement::getDTI() const {
    return CDataReleaseElement::DTI;
}

void* CDataReleaseElement::operator new(size_t sz, u32 align) {
    return CDataReleaseElement::getAllocator()->memAlloc(sz, align, CDataReleaseElement::DTI.getID());
}

__attribute__((weak)) void CDataReleaseElement::operator delete(void* p_addr) {
    CDataReleaseElement::getAllocator()->memFree(p_addr);
}

inline CDataReleaseElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataReleaseElement::MyDTI CDataReleaseElement::DTI("CDataReleaseElement", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* CDataReleaseElement::MyDTI::newInstance() const {
    return new (16u) CDataReleaseElement;
}

