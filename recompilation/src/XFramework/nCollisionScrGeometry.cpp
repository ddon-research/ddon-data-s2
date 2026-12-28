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

MtObject* nCollision::cScrGeometryParam::MyDTI::newInstance() const {
    return new (16u) nCollision::cScrGeometryParam;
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

MtObject* nCollision::cScrGeometryGroupParam::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cScrGeometryGroupParam;
}

nCollision::cScrGeometryGroupParam::~cScrGeometryGroupParam() {
}

void nCollision::cScrGeometryGroupParam::createProperty(MtPropertyList& s) {
    mScrCommonFilter.createPropertySupport(s, static_cast<MtObject*>(this), "属性", "グループ", "グループインデックス");
}

const MtDTI& nCollision::cScrGeometryParam::getDTI() const {
    return nCollision::cScrGeometryParam::DTI;
}

const MtDTI& nCollision::cScrGeometryGroupParam::getDTI() const {
    return nCollision::cScrGeometryGroupParam::DTI;
}

inline nCollision::cScrGeometryParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cScrGeometryParam::MyDTI nCollision::cScrGeometryParam::DTI("nCollision::cScrGeometryParam", &::MtObject::DTI, 48ul, 0u, 0u);

inline nCollision::cScrGeometryGroupParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cScrGeometryGroupParam::MyDTI nCollision::cScrGeometryGroupParam::DTI("nCollision::cScrGeometryGroupParam", &::MtObject::DTI, 32ul, 0u, 0u);

inline nCollision::cScrGeometryParam::cScrGeometryParam() {
    mScrMaterialInfo.attribute = 0x3fffffff;
    for (u32 i = 0; i < nCollision::ScrMaterialInfo::USER_ATTRIBUTE_NUM; i++) {
        mScrMaterialInfo.attr[i] = 0;
    }
}

inline void* nCollision::cScrGeometryParam::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::nCollision::cScrGeometryParam::DTI.::MtDTI::getID());
}

