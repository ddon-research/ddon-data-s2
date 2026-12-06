// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Party.h"
#include "Community.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataPartyListInfo::getDTI() const {
    return CDataPartyListInfo::DTI;
}

void* CDataPartyListInfo::operator new(size_t sz, u32 align) {
    return CDataPartyListInfo::getAllocator()->memAlloc(sz, align, CDataPartyListInfo::DTI.getID());
}

__attribute__((weak)) void CDataPartyListInfo::operator delete(void* p_addr) {
    CDataPartyListInfo::getAllocator()->memFree(p_addr);
}

inline CDataPartyListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartyListInfo::MyDTI CDataPartyListInfo::DTI("CDataPartyListInfo", &::CPacketDataBase::DTI, 64ul, 0u, 0u);

MtObject* CDataPartyListInfo::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataPartyListInfo;
}

const MtDTI& CDataPartyMember::getDTI() const {
    return CDataPartyMember::DTI;
}

void* CDataPartyMember::operator new(size_t sz, u32 align) {
    return CDataPartyMember::getAllocator()->memAlloc(sz, align, CDataPartyMember::DTI.getID());
}

__attribute__((weak)) void CDataPartyMember::operator delete(void* p_addr) {
    CDataPartyMember::getAllocator()->memFree(p_addr);
}

inline CDataPartyMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartyMember::MyDTI CDataPartyMember::DTI("CDataPartyMember", &::CPacketDataBase::DTI, 144ul, 0u, 0u);

MtObject* CDataPartyMember::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataPartyMember;
}

const MtDTI& CDataPartyMemberMaxNum::getDTI() const {
    return CDataPartyMemberMaxNum::DTI;
}

void* CDataPartyMemberMaxNum::operator new(size_t sz, u32 align) {
    return CDataPartyMemberMaxNum::getAllocator()->memAlloc(sz, align, CDataPartyMemberMaxNum::DTI.getID());
}

__attribute__((weak)) void CDataPartyMemberMaxNum::operator delete(void* p_addr) {
    CDataPartyMemberMaxNum::getAllocator()->memFree(p_addr);
}

inline CDataPartyMemberMaxNum::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartyMemberMaxNum::MyDTI CDataPartyMemberMaxNum::DTI("CDataPartyMemberMaxNum", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

MtObject* CDataPartyMemberMaxNum::MyDTI::newInstance() const {
    return new (16u) CDataPartyMemberMaxNum;
}

const MtDTI& CDataPartyMemberMinimum::getDTI() const {
    return CDataPartyMemberMinimum::DTI;
}

void* CDataPartyMemberMinimum::operator new(size_t sz, u32 align) {
    return CDataPartyMemberMinimum::getAllocator()->memAlloc(sz, align, CDataPartyMemberMinimum::DTI.getID());
}

__attribute__((weak)) void CDataPartyMemberMinimum::operator delete(void* p_addr) {
    CDataPartyMemberMinimum::getAllocator()->memFree(p_addr);
}

inline CDataPartyMemberMinimum::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartyMemberMinimum::MyDTI CDataPartyMemberMinimum::DTI("CDataPartyMemberMinimum", &::CPacketDataBase::DTI, 72ul, 0u, 0u);

MtObject* CDataPartyMemberMinimum::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) CDataPartyMemberMinimum;
}

