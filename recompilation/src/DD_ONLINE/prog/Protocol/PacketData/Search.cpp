// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Search.h"
#include "Community.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "Pawn.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline CDataCharacterSearchParameter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataCharacterSearchParameter::MyDTI CDataCharacterSearchParameter::DTI("CDataCharacterSearchParameter", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataPartySearchParameter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPartySearchParameter::MyDTI CDataPartySearchParameter::DTI("CDataPartySearchParameter", &::CPacketDataBase::DTI, 48ul, 0u, 0u);

inline CDataPawnSearchParameter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataPawnSearchParameter::MyDTI CDataPawnSearchParameter::DTI("CDataPawnSearchParameter", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

inline CDataQuickMatchSearchParameter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataQuickMatchSearchParameter::MyDTI CDataQuickMatchSearchParameter::DTI("CDataQuickMatchSearchParameter", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

MtObject* CDataCharacterSearchParameter::MyDTI::newInstance() const {
    return new (16u) CDataCharacterSearchParameter;
}

void CDataCharacterSearchParameter::operator delete(void* p_addr) {
    CDataCharacterSearchParameter::getAllocator()->memFree(p_addr);
}

MtObject* CDataPartySearchParameter::MyDTI::newInstance() const {
    return new (16u) CDataPartySearchParameter;
}

void CDataPartySearchParameter::operator delete(void* p_addr) {
    CDataPartySearchParameter::getAllocator()->memFree(p_addr);
}

MtObject* CDataPawnSearchParameter::MyDTI::newInstance() const {
    return new (16u) CDataPawnSearchParameter;
}

void CDataPawnSearchParameter::operator delete(void* p_addr) {
    CDataPawnSearchParameter::getAllocator()->memFree(p_addr);
}

MtObject* CDataQuickMatchSearchParameter::MyDTI::newInstance() const {
    return new (16u) CDataQuickMatchSearchParameter;
}

void CDataQuickMatchSearchParameter::operator delete(void* p_addr) {
    CDataQuickMatchSearchParameter::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataQuickMatchSearchParameter::getDTI() const {
    return CDataQuickMatchSearchParameter::DTI;
}

const MtDTI& CDataPawnSearchParameter::getDTI() const {
    return CDataPawnSearchParameter::DTI;
}

const MtDTI& CDataPartySearchParameter::getDTI() const {
    return CDataPartySearchParameter::DTI;
}

const MtDTI& CDataCharacterSearchParameter::getDTI() const {
    return CDataCharacterSearchParameter::DTI;
}

