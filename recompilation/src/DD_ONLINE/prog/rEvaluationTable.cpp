// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rEvaluationTable.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cEvaluationTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEvaluationTable::MyDTI cEvaluationTable::DTI("cEvaluationTable", &::MtObject::DTI, 32ul, 0u, 0u);

inline rEvaluationTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEvaluationTable::MyDTI rEvaluationTable::DTI("rEvaluationTable", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cEvaluationTable::MyDTI::newInstance() const {
    return new (16u) cEvaluationTable;
}

void cEvaluationTable::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEvalutionCategory", &mEvalutionCategory, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEvalutionCategoryMax", &mEvalutionCategoryMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEvalutionCategoryDecPer", &mEvalutionCategoryDecPer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEvalutionCategoryHosei", &mEvalutionCategoryHosei, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEvalutionCategoryEizokuHosei", &mEvalutionCategoryEizokuHosei, 0u, 0u);
}

bool rEvaluationTable::loadData(MtDataReader& in, cEvaluationTable* pData) {
    nDDOIO::readData(in, pData->mEvalutionCategory);
    nDDOIO::readData(in, pData->mEvalutionCategoryMax);
    nDDOIO::readData(in, pData->mEvalutionCategoryDecPer);
    nDDOIO::readData(in, pData->mEvalutionCategoryHosei);
    nDDOIO::readData(in, pData->mEvalutionCategoryEizokuHosei);
    return true;
}

MtObject* rEvaluationTable::MyDTI::newInstance() const {
    return new (16u) rEvaluationTable;
}

const MtDTI& cEvaluationTable::getDTI() const {
    return cEvaluationTable::DTI;
}

const MtDTI& rEvaluationTable::getDTI() const {
    return rEvaluationTable::DTI;
}

MT_CTSTR rEvaluationTable::getExt() const {
    return "evl";
}

u32 rEvaluationTable::getDataVersion() const {
    return 4;
}

template cEvaluationTable* rTbl2<cEvaluationTable>::getData(unsigned int);

template bool rTbl2<cEvaluationTable>::load(MtStream&);

template bool rTbl2<cEvaluationTable>::loadCore(MtDataReader&);

template const cEvaluationTable* rTbl2<cEvaluationTable>::getData(unsigned int) const;

template unsigned int rTbl2<cEvaluationTable>::getDataNum() const;

template rTbl2<cEvaluationTable>::~rTbl2();

