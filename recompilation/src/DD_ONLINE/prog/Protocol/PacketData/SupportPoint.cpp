// Reconstructed from the game's DWARF debug information.
#include <new>
#include "SupportPoint.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataSupportRate::MyDTI::newInstance() const {
    return new (16u) CDataSupportRate;
}

void* CDataSupportRate::operator new(size_t sz, u32 align) {
    return CDataSupportRate::getAllocator()->memAlloc(sz, align, CDataSupportRate::DTI.getID());
}

void CDataSupportRate::operator delete(void* p_addr) {
    CDataSupportRate::getAllocator()->memFree(p_addr);
}

MtObject* CDataUseSupportPoint::MyDTI::newInstance() const {
    return new (16u) CDataUseSupportPoint;
}

void* CDataUseSupportPoint::operator new(size_t sz, u32 align) {
    return CDataUseSupportPoint::getAllocator()->memAlloc(sz, align, CDataUseSupportPoint::DTI.getID());
}

void CDataUseSupportPoint::operator delete(void* p_addr) {
    CDataUseSupportPoint::getAllocator()->memFree(p_addr);
}

MtObject* CDataCDSUseSupportPoint::MyDTI::newInstance() const {
    return new (16u) CDataCDSUseSupportPoint;
}

MtObject* CDataUseSupportPointRes::MyDTI::newInstance() const {
    return new (16u) CDataUseSupportPointRes;
}

void* CDataUseSupportPointRes::operator new(size_t sz, u32 align) {
    return CDataUseSupportPointRes::getAllocator()->memAlloc(sz, align, CDataUseSupportPointRes::DTI.getID());
}

void CDataUseSupportPointRes::operator delete(void* p_addr) {
    CDataUseSupportPointRes::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataUseSupportPointRes::getDTI() const {
    return CDataUseSupportPointRes::DTI;
}

const MtDTI& CDataCDSUseSupportPoint::getDTI() const {
    return CDataCDSUseSupportPoint::DTI;
}

const MtDTI& CDataUseSupportPoint::getDTI() const {
    return CDataUseSupportPoint::DTI;
}

const MtDTI& CDataSupportRate::getDTI() const {
    return CDataSupportRate::DTI;
}

inline CDataSupportRate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSupportRate::MyDTI CDataSupportRate::DTI("CDataSupportRate", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataUseSupportPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataUseSupportPoint::MyDTI CDataUseSupportPoint::DTI("CDataUseSupportPoint", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCDSUseSupportPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCDSUseSupportPoint::MyDTI CDataCDSUseSupportPoint::DTI("CDataCDSUseSupportPoint", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataUseSupportPointRes::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataUseSupportPointRes::MyDTI CDataUseSupportPointRes::DTI("CDataUseSupportPointRes", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

