// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "Community.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataCharacterName::MyDTI::newInstance() const {
    return new (16u) CDataCharacterName;
}

void CDataCharacterName::operator delete(void* p_addr) {
    CDataCharacterName::getAllocator()->memFree(p_addr);
}

MtObject* CDataCommunityCharacterBaseInfo::MyDTI::newInstance() const {
    return new (16u) CDataCommunityCharacterBaseInfo;
}

void* CDataCommunityCharacterBaseInfo::operator new(size_t sz, u32 align) {
    return CDataCommunityCharacterBaseInfo::getAllocator()->memAlloc(sz, align, CDataCommunityCharacterBaseInfo::DTI.getID());
}

void CDataCommunityCharacterBaseInfo::operator delete(void* p_addr) {
    CDataCommunityCharacterBaseInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataJobBaseInfo::MyDTI::newInstance() const {
    return new (16u) CDataJobBaseInfo;
}

void* CDataJobBaseInfo::operator new(size_t sz, u32 align) {
    return CDataJobBaseInfo::getAllocator()->memAlloc(sz, align, CDataJobBaseInfo::DTI.getID());
}

void CDataJobBaseInfo::operator delete(void* p_addr) {
    CDataJobBaseInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataCharacterListElement::MyDTI::newInstance() const {
    return new (16u) CDataCharacterListElement;
}

void* CDataCharacterListElement::operator new(size_t sz, u32 align) {
    return CDataCharacterListElement::getAllocator()->memAlloc(sz, align, CDataCharacterListElement::DTI.getID());
}

void CDataCharacterListElement::operator delete(void* p_addr) {
    CDataCharacterListElement::getAllocator()->memFree(p_addr);
}

MtObject* CDataUpdateMatchingProfileInfo::MyDTI::newInstance() const {
    return new (16u) CDataUpdateMatchingProfileInfo;
}

void* CDataUpdateMatchingProfileInfo::operator new(size_t sz, u32 align) {
    return CDataUpdateMatchingProfileInfo::getAllocator()->memAlloc(sz, align, CDataUpdateMatchingProfileInfo::DTI.getID());
}

void CDataUpdateMatchingProfileInfo::operator delete(void* p_addr) {
    CDataUpdateMatchingProfileInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataPendingCharacterInfo::MyDTI::newInstance() const {
    return new (16u) CDataPendingCharacterInfo;
}

MtObject* CDataFriendInfo::MyDTI::newInstance() const {
    return new (16u) CDataFriendInfo;
}

void* CDataFriendInfo::operator new(size_t sz, u32 align) {
    return CDataFriendInfo::getAllocator()->memAlloc(sz, align, CDataFriendInfo::DTI.getID());
}

void CDataFriendInfo::operator delete(void* p_addr) {
    CDataFriendInfo::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataCommunityCharacterBaseInfo::getDTI() const {
    return CDataCommunityCharacterBaseInfo::DTI;
}

const MtDTI& CDataCharacterName::getDTI() const {
    return CDataCharacterName::DTI;
}

const MtDTI& CDataCharacterListElement::getDTI() const {
    return CDataCharacterListElement::DTI;
}

const MtDTI& CDataFriendInfo::getDTI() const {
    return CDataFriendInfo::DTI;
}

const MtDTI& CDataPendingCharacterInfo::getDTI() const {
    return CDataPendingCharacterInfo::DTI;
}

const MtDTI& CDataUpdateMatchingProfileInfo::getDTI() const {
    return CDataUpdateMatchingProfileInfo::DTI;
}

const MtDTI& CDataJobBaseInfo::getDTI() const {
    return CDataJobBaseInfo::DTI;
}

CDataCharacterName::CDataCharacterName(const char* in_strFirstName, const char* in_strLastName) : m_wstrFirstName(in_strFirstName), m_wstrLastName(in_strLastName) {
}

inline CDataCharacterName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterName::MyDTI CDataCharacterName::DTI("CDataCharacterName", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataCommunityCharacterBaseInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCommunityCharacterBaseInfo::MyDTI CDataCommunityCharacterBaseInfo::DTI("CDataCommunityCharacterBaseInfo", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataJobBaseInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataJobBaseInfo::MyDTI CDataJobBaseInfo::DTI("CDataJobBaseInfo", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataCharacterListElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterListElement::MyDTI CDataCharacterListElement::DTI("CDataCharacterListElement", &::CPacketDataBase::DTI, 104ul, 0u, 0u);

inline CDataUpdateMatchingProfileInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataUpdateMatchingProfileInfo::MyDTI CDataUpdateMatchingProfileInfo::DTI("CDataUpdateMatchingProfileInfo", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataPendingCharacterInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPendingCharacterInfo::MyDTI CDataPendingCharacterInfo::DTI("CDataPendingCharacterInfo", &::CPacketDataBase::DTI, 40ul, 0u, 0u);

inline CDataFriendInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataFriendInfo::MyDTI CDataFriendInfo::DTI("CDataFriendInfo", &::CPacketDataBase::DTI, 128ul, 0u, 0u);

