// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Mail.h"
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

MtObject* CDataMailInfo::MyDTI::newInstance() const {
    return new (16u) CDataMailInfo;
}

void* CDataMailInfo::operator new(size_t sz, u32 align) {
    return CDataMailInfo::getAllocator()->memAlloc(sz, align, CDataMailInfo::DTI.getID());
}

void CDataMailInfo::operator delete(void* p_addr) {
    CDataMailInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataMailAttachmentInfo::MyDTI::newInstance() const {
    return new (16u) CDataMailAttachmentInfo;
}

void* CDataMailAttachmentInfo::operator new(size_t sz, u32 align) {
    return CDataMailAttachmentInfo::getAllocator()->memAlloc(sz, align, CDataMailAttachmentInfo::DTI.getID());
}

void CDataMailAttachmentInfo::operator delete(void* p_addr) {
    CDataMailAttachmentInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataMailItemInfo::MyDTI::newInstance() const {
    return new (16u) CDataMailItemInfo;
}

void* CDataMailItemInfo::operator new(size_t sz, u32 align) {
    return CDataMailItemInfo::getAllocator()->memAlloc(sz, align, CDataMailItemInfo::DTI.getID());
}

void CDataMailItemInfo::operator delete(void* p_addr) {
    CDataMailItemInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataMailGPInfo::MyDTI::newInstance() const {
    return new (16u) CDataMailGPInfo;
}

void* CDataMailGPInfo::operator new(size_t sz, u32 align) {
    return CDataMailGPInfo::getAllocator()->memAlloc(sz, align, CDataMailGPInfo::DTI.getID());
}

void CDataMailGPInfo::operator delete(void* p_addr) {
    CDataMailGPInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataMailOptionCourseInfo::MyDTI::newInstance() const {
    return new (16u) CDataMailOptionCourseInfo;
}

void* CDataMailOptionCourseInfo::operator new(size_t sz, u32 align) {
    return CDataMailOptionCourseInfo::getAllocator()->memAlloc(sz, align, CDataMailOptionCourseInfo::DTI.getID());
}

void CDataMailOptionCourseInfo::operator delete(void* p_addr) {
    CDataMailOptionCourseInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataMailLegendPawnInfo::MyDTI::newInstance() const {
    return new (16u) CDataMailLegendPawnInfo;
}

void* CDataMailLegendPawnInfo::operator new(size_t sz, u32 align) {
    return CDataMailLegendPawnInfo::getAllocator()->memAlloc(sz, align, CDataMailLegendPawnInfo::DTI.getID());
}

void CDataMailLegendPawnInfo::operator delete(void* p_addr) {
    CDataMailLegendPawnInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataMailAttachmentList::MyDTI::newInstance() const {
    return new (16u) CDataMailAttachmentList;
}

void CDataMailAttachmentList::operator delete(void* p_addr) {
    CDataMailAttachmentList::getAllocator()->memFree(p_addr);
}

MtObject* CDataMailTextInfo::MyDTI::newInstance() const {
    return new (16u) CDataMailTextInfo;
}

void CDataMailTextInfo::operator delete(void* p_addr) {
    CDataMailTextInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataServerMailTextInfo::MyDTI::newInstance() const {
    return new (16u) CDataServerMailTextInfo;
}

const MtDTI& CDataMailInfo::getDTI() const {
    return CDataMailInfo::DTI;
}

const MtDTI& CDataMailAttachmentList::getDTI() const {
    return CDataMailAttachmentList::DTI;
}

const MtDTI& CDataMailTextInfo::getDTI() const {
    return CDataMailTextInfo::DTI;
}

const MtDTI& CDataServerMailTextInfo::getDTI() const {
    return CDataServerMailTextInfo::DTI;
}

const MtDTI& CDataMailLegendPawnInfo::getDTI() const {
    return CDataMailLegendPawnInfo::DTI;
}

const MtDTI& CDataMailOptionCourseInfo::getDTI() const {
    return CDataMailOptionCourseInfo::DTI;
}

const MtDTI& CDataMailGPInfo::getDTI() const {
    return CDataMailGPInfo::DTI;
}

const MtDTI& CDataMailItemInfo::getDTI() const {
    return CDataMailItemInfo::DTI;
}

const MtDTI& CDataMailAttachmentInfo::getDTI() const {
    return CDataMailAttachmentInfo::DTI;
}

inline CDataMailInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMailInfo::MyDTI CDataMailInfo::DTI("CDataMailInfo", &::CPacketDataBase::DTI, 96ul, 0u, 0u);

inline CDataMailAttachmentInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMailAttachmentInfo::MyDTI CDataMailAttachmentInfo::DTI("CDataMailAttachmentInfo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataMailItemInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMailItemInfo::MyDTI CDataMailItemInfo::DTI("CDataMailItemInfo", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataMailGPInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMailGPInfo::MyDTI CDataMailGPInfo::DTI("CDataMailGPInfo", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataMailOptionCourseInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMailOptionCourseInfo::MyDTI CDataMailOptionCourseInfo::DTI("CDataMailOptionCourseInfo", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataMailLegendPawnInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMailLegendPawnInfo::MyDTI CDataMailLegendPawnInfo::DTI("CDataMailLegendPawnInfo", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataMailAttachmentList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMailAttachmentList::MyDTI CDataMailAttachmentList::DTI("CDataMailAttachmentList", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

inline CDataMailTextInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMailTextInfo::MyDTI CDataMailTextInfo::DTI("CDataMailTextInfo", &::CPacketDataBase::DTI, 152ul, 0u, 0u);

inline CDataServerMailTextInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataServerMailTextInfo::MyDTI CDataServerMailTextInfo::DTI("CDataServerMailTextInfo", &::CPacketDataBase::DTI, 168ul, 0u, 0u);

