// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rGatheringItem.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGatheringItem::getDTI() const {
    return cGatheringItem::DTI;
}

void cGatheringItem::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mItemNo", &mItemNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
}

MtUI* cGatheringItem::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

inline cGatheringItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGatheringItem::MyDTI cGatheringItem::DTI("cGatheringItem", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cGatheringItem::MyDTI::newInstance() const {
    return new (16u) cGatheringItem;
}

const MtDTI& rGatheringItem::getDTI() const {
    return rGatheringItem::DTI;
}

bool rGatheringItem::loadData(MtDataReader& r, cGatheringItem* pData) {
    nDDOIO::readData(r, pData->mItemNo);
    nDDOIO::readData(r, pData->mType);
    return true;
}

MT_CTSTR rGatheringItem::getExt() const {
    return "gat";
}

u32 rGatheringItem::getDataVersion() const {
    return 1;
}

inline rGatheringItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGatheringItem::MyDTI rGatheringItem::DTI("rGatheringItem", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rGatheringItem::MyDTI::newInstance() const {
    return new (16u) rGatheringItem;
}

template cGatheringItem* rTbl2<cGatheringItem>::getData(unsigned int);

template bool rTbl2<cGatheringItem>::load(MtStream&);

// Approximate from the ELF
template bool rTbl2<cGatheringItem>::loadCore(MtDataReader&);

template const cGatheringItem* rTbl2<cGatheringItem>::getData(unsigned int) const;

template unsigned int rTbl2<cGatheringItem>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cGatheringItem>::~rTbl2();

