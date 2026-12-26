// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rFunctionList.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cFunctionList::getDTI() const {
    return cFunctionList::DTI;
}

void cFunctionList::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "FunctionType", &mFunctionType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SelectName", &mSelectName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ClassName", &mClassName, 0u, 0u);
}

inline cFunctionList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFunctionList::MyDTI cFunctionList::DTI("cFunctionList", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cFunctionList::MyDTI::newInstance() const {
    return new (16u) cFunctionList;
}

const MtDTI& rFunctionList::getDTI() const {
    return rFunctionList::DTI;
}

bool rFunctionList::loadData(MtDataReader& in, cFunctionList* pData) {
    nDDOIO::readData(in, pData->mFunctionType);
    nDDOIO::readData(in, pData->mSelectName);
    nDDOIO::readData(in, pData->mClassName);
    return true;
}

MT_CTSTR rFunctionList::getExt() const {
    return "ftl";
}

u32 rFunctionList::getDataVersion() const {
    return 2;
}

inline rFunctionList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFunctionList::MyDTI rFunctionList::DTI("rFunctionList", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rFunctionList::MyDTI::newInstance() const {
    return new (16u) rFunctionList;
}

template cFunctionList* rTbl2<cFunctionList>::getData(unsigned int);

template bool rTbl2<cFunctionList>::load(MtStream&);

template bool rTbl2<cFunctionList>::loadCore(MtDataReader&);

template const cFunctionList* rTbl2<cFunctionList>::getData(unsigned int) const;

template unsigned int rTbl2<cFunctionList>::getDataNum() const;

template rTbl2<cFunctionList>::~rTbl2();

