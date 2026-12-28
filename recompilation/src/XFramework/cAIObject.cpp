// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cAIObject.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cAIObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIObject::MyDTI cAIObject::DTI("cAIObject", &::MtObject::DTI, 8ul, 0u, 0u);

inline cAIResource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIResource::MyDTI cAIResource::DTI("cAIResource", &::MtObject::DTI, 8ul, 0u, 0u);

MtObject* cAIObject::MyDTI::newInstance() const {
    return new (16u) cAIObject;
}

cAIObject::cAIObject() {
}

cAIObject::~cAIObject() {
}

MtUI* cAIObject::createUI(MtProperty& prop) {
    return nullptr;
}

void cAIObject::createProperty(MtPropertyList& s) {
}

MtObject* cAIResource::MyDTI::newInstance() const {
    return new (16u) cAIResource;
}

cAIResource::cAIResource() {
}

cAIResource::~cAIResource() {
}

MtUI* cAIResource::createUI(MtProperty& prop) {
    return nullptr;
}

void cAIResource::createProperty(MtPropertyList& s) {
}

const MtDTI& cAIObject::getDTI() const {
    return cAIObject::DTI;
}

const MtDTI& cAIResource::getDTI() const {
    return cAIResource::DTI;
}

