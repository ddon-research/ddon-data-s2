// Reconstructed from the game's DWARF debug information.
#include <new>
#include "CharacterEdit.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataEditInfo::MyDTI::newInstance() const {
    return new (16u) CDataEditInfo;
}

void CDataEditInfo::operator delete(void* p_addr) {
    CDataEditInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataEditParamPalette::MyDTI::newInstance() const {
    return new (16u) CDataEditParamPalette;
}

void CDataEditParamPalette::operator delete(void* p_addr) {
    CDataEditParamPalette::getAllocator()->memFree(p_addr);
}

MtObject* CDataEditParam::MyDTI::newInstance() const {
    return new (16u) CDataEditParam;
}

void* CDataEditParam::operator new(size_t sz, u32 align) {
    return CDataEditParam::getAllocator()->memAlloc(sz, align, CDataEditParam::DTI.getID());
}

void CDataEditParam::operator delete(void* p_addr) {
    CDataEditParam::getAllocator()->memFree(p_addr);
}

MtObject* CDataUnlockEditParam::MyDTI::newInstance() const {
    return new (16u) CDataUnlockEditParam;
}

void* CDataUnlockEditParam::operator new(size_t sz, u32 align) {
    return CDataUnlockEditParam::getAllocator()->memAlloc(sz, align, CDataUnlockEditParam::DTI.getID());
}

void CDataUnlockEditParam::operator delete(void* p_addr) {
    CDataUnlockEditParam::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataUnlockEditParam::getDTI() const {
    return CDataUnlockEditParam::DTI;
}

const MtDTI& CDataEditParam::getDTI() const {
    return CDataEditParam::DTI;
}

const MtDTI& CDataEditParamPalette::getDTI() const {
    return CDataEditParamPalette::DTI;
}

const MtDTI& CDataEditInfo::getDTI() const {
    return CDataEditInfo::DTI;
}

inline CDataEditInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEditInfo::MyDTI CDataEditInfo::DTI("CDataEditInfo", &::CPacketDataBase::DTI, 136ul, 0u, 0u);

inline CDataEditParamPalette::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEditParamPalette::MyDTI CDataEditParamPalette::DTI("CDataEditParamPalette", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataEditParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataEditParam::MyDTI CDataEditParam::DTI("CDataEditParam", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataUnlockEditParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataUnlockEditParam::MyDTI CDataUnlockEditParam::DTI("CDataUnlockEditParam", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

