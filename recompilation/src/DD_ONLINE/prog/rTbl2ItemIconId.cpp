// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rTbl2ItemIconId.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cTbl2ItemIconId::getDTI() const {
    return cTbl2ItemIconId::DTI;
}

void cTbl2ItemIconId::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
}

inline cTbl2ItemIconId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTbl2ItemIconId::MyDTI cTbl2ItemIconId::DTI("cTbl2ItemIconId", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cTbl2ItemIconId::MyDTI::newInstance() const {
    return new (16u) cTbl2ItemIconId;
}

const MtDTI& rTbl2ItemIconId::getDTI() const {
    return rTbl2ItemIconId::DTI;
}

__attribute__((weak)) bool rTbl2ItemIconId::loadData(MtDataReader& in, cTbl2ItemIconId* pData) {
    DDON_STUB("rTbl2ItemIconId::loadData")
    return {};
}

MT_CTSTR rTbl2ItemIconId::getExt() const {
    return "tii";
}

u32 rTbl2ItemIconId::getDataVersion() const {
    return 256;
}

inline rTbl2ItemIconId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rTbl2ItemIconId::MyDTI rTbl2ItemIconId::DTI("rTbl2ItemIconId", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rTbl2ItemIconId::MyDTI::newInstance() const {
    return new (16u) rTbl2ItemIconId;
}

template cTbl2ItemIconId* rTbl2<cTbl2ItemIconId>::getData(unsigned int);

template bool rTbl2<cTbl2ItemIconId>::load(MtStream&);

template bool rTbl2<cTbl2ItemIconId>::loadCore(MtDataReader&);

template const cTbl2ItemIconId* rTbl2<cTbl2ItemIconId>::getData(unsigned int) const;

template unsigned int rTbl2<cTbl2ItemIconId>::getDataNum() const;

template rTbl2<cTbl2ItemIconId>::~rTbl2();

