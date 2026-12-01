// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Common.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataCommonString::getDTI() const {
    return CDataCommonString::DTI;
}

void* CDataCommonString::operator new(size_t sz, u32 align) {
    return CDataCommonString::getAllocator()->memAlloc(sz, align, CDataCommonString::DTI.getID());
}

__attribute__((weak)) void CDataCommonString::operator delete(void* p_addr) {
    CDataCommonString::getAllocator()->memFree(p_addr);
}

inline CDataCommonString::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCommonString::MyDTI CDataCommonString::DTI("CDataCommonString", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataCommonString::MyDTI::newInstance() const {
    return new (16u) CDataCommonString;
}

const MtDTI& CDataCommonU32::getDTI() const {
    return CDataCommonU32::DTI;
}

void* CDataCommonU32::operator new(size_t sz, u32 align) {
    return CDataCommonU32::getAllocator()->memAlloc(sz, align, CDataCommonU32::DTI.getID());
}

__attribute__((weak)) void CDataCommonU32::operator delete(void* p_addr) {
    CDataCommonU32::getAllocator()->memFree(p_addr);
}

inline CDataCommonU32::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCommonU32::MyDTI CDataCommonU32::DTI("CDataCommonU32", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataCommonU32::MyDTI::newInstance() const {
    return new (16u) CDataCommonU32;
}

const MtDTI& CDataCommonU64::getDTI() const {
    return CDataCommonU64::DTI;
}

inline CDataCommonU64::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCommonU64::MyDTI CDataCommonU64::DTI("CDataCommonU64", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataCommonU64::MyDTI::newInstance() const {
    return new (16u) CDataCommonU64;
}

const MtDTI& CDataCommonU8::getDTI() const {
    return CDataCommonU8::DTI;
}

void* CDataCommonU8::operator new(size_t sz, u32 align) {
    return CDataCommonU8::getAllocator()->memAlloc(sz, align, CDataCommonU8::DTI.getID());
}

__attribute__((weak)) void CDataCommonU8::operator delete(void* p_addr) {
    CDataCommonU8::getAllocator()->memFree(p_addr);
}

inline CDataCommonU8::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCommonU8::MyDTI CDataCommonU8::DTI("CDataCommonU8", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataCommonU8::MyDTI::newInstance() const {
    return new (16u) CDataCommonU8;
}

const MtDTI& CDataQuestId::getDTI() const {
    return CDataQuestId::DTI;
}

void* CDataQuestId::operator new(size_t sz, u32 align) {
    return CDataQuestId::getAllocator()->memAlloc(sz, align, CDataQuestId::DTI.getID());
}

__attribute__((weak)) void CDataQuestId::operator delete(void* p_addr) {
    CDataQuestId::getAllocator()->memFree(p_addr);
}

inline CDataQuestId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuestId::MyDTI CDataQuestId::DTI("CDataQuestId", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataQuestId::MyDTI::newInstance() const {
    return new (16u) CDataQuestId;
}

