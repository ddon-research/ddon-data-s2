// Reconstructed from the game's DWARF debug information.
#include <new>
#include "ServerUI.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataUIListCommand::MyDTI::newInstance() const {
    return new (16u) CDataUIListCommand;
}

void* CDataUIListCommand::operator new(size_t sz, u32 align) {
    return CDataUIListCommand::getAllocator()->memAlloc(sz, align, CDataUIListCommand::DTI.getID());
}

void CDataUIListCommand::operator delete(void* p_addr) {
    CDataUIListCommand::getAllocator()->memFree(p_addr);
}

MtObject* CDataUIListElementChild::MyDTI::newInstance() const {
    return new (16u) CDataUIListElementChild;
}

void* CDataUIListElementChild::operator new(size_t sz, u32 align) {
    return CDataUIListElementChild::getAllocator()->memAlloc(sz, align, CDataUIListElementChild::DTI.getID());
}

void CDataUIListElementChild::operator delete(void* p_addr) {
    CDataUIListElementChild::getAllocator()->memFree(p_addr);
}

MtObject* CDataUIListElement::MyDTI::newInstance() const {
    return new (16u) CDataUIListElement;
}

void* CDataUIListElement::operator new(size_t sz, u32 align) {
    return CDataUIListElement::getAllocator()->memAlloc(sz, align, CDataUIListElement::DTI.getID());
}

void CDataUIListElement::operator delete(void* p_addr) {
    CDataUIListElement::getAllocator()->memFree(p_addr);
}

const MtDTI& CDataUIListElement::getDTI() const {
    return CDataUIListElement::DTI;
}

const MtDTI& CDataUIListElementChild::getDTI() const {
    return CDataUIListElementChild::DTI;
}

const MtDTI& CDataUIListCommand::getDTI() const {
    return CDataUIListCommand::DTI;
}

inline CDataUIListCommand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataUIListCommand::MyDTI CDataUIListCommand::DTI("CDataUIListCommand", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataUIListElementChild::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataUIListElementChild::MyDTI CDataUIListElementChild::DTI("CDataUIListElementChild", &::CPacketDataBase::DTI, 24ul, 0u, 0u);

inline CDataUIListElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataUIListElement::MyDTI CDataUIListElement::DTI("CDataUIListElement", &::CPacketDataBase::DTI, 80ul, 0u, 0u);

