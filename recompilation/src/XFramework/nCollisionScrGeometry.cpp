// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nCollisionScrGeometry.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "nCollision.h"
#include "rCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nCollision::cScrGeometryGroupParam::getDTI() const {
    return nCollision::cScrGeometryGroupParam::DTI;
}

nCollision::cScrGeometryGroupParam::~cScrGeometryGroupParam() {
}

void nCollision::cScrGeometryGroupParam::createProperty(MtPropertyList& s) {
    mScrCommonFilter.createPropertySupport(s, static_cast<MtObject*>(this), "属性", "グループ", "グループインデックス");
}

MtObject* nCollision::cScrGeometryGroupParam::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cScrGeometryGroupParam;
}

const MtDTI& nCollision::cScrGeometryParam::getDTI() const {
    return nCollision::cScrGeometryParam::DTI;
}

nCollision::cScrGeometryParam::~cScrGeometryParam() {
}

void nCollision::cScrGeometryParam::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "属性       ", &mScrMaterialInfo.attribute, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "ユーザ属性0", &mScrMaterialInfo.attr[0], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "ユーザ属性1", &mScrMaterialInfo.attr[1], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "ユーザ属性2", &mScrMaterialInfo.attr[2], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "ユーザ属性3", &mScrMaterialInfo.attr[3], 0u, 0u);
}

__attribute__((weak)) MtObject* nCollision::cScrGeometryParam::MyDTI::newInstance() const {
    DDON_STUB("nCollision::cScrGeometryParam::MyDTI::newInstance")
    return nullptr;
}

inline nCollision::cScrGeometryParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cScrGeometryParam::MyDTI nCollision::cScrGeometryParam::DTI("nCollision::cScrGeometryParam", &::MtObject::DTI, 48ul, 0u, 0u);

inline nCollision::cScrGeometryGroupParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cScrGeometryGroupParam::MyDTI nCollision::cScrGeometryGroupParam::DTI("nCollision::cScrGeometryGroupParam", &::MtObject::DTI, 32ul, 0u, 0u);

