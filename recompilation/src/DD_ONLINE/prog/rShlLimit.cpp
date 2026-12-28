// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rShlLimit.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cShlLimit::MyDTI::newInstance() const {
    return new (16u) cShlLimit;
}

MtObject* rShlLimit::MyDTI::newInstance() const {
    return new (16u) rShlLimit;
}

MtObject* cCustomShlLimit::MyDTI::newInstance() const {
    return new (16u) cCustomShlLimit;
}

MtObject* rCustimShlLimit::MyDTI::newInstance() const {
    return new (16u) rCustimShlLimit;
}

bool rShlLimit::loadData(MtDataReader& r, cShlLimit* pData) {
    nDDOIO::readData(r, pData->mShlMaxNum);
    nDDOIO::readData(r, pData->mLimitType);
    nDDOIO::readData(r, pData->mCustomShlLimitId);
    return true;
}

bool rCustimShlLimit::loadData(MtDataReader& r, cCustomShlLimit* pData) {
    nDDOIO::readData(r, pData->mLimitId);
    nDDOIO::readData(r, pData->mShlMaxNum);
    nDDOIO::readData(r, pData->mLimitType);
    nDDOIO::readData(r, pData->mKillType);
    return true;
}

const MtDTI& rShlLimit::getDTI() const {
    return rShlLimit::DTI;
}

MT_CTSTR rShlLimit::getExt() const {
    return "slm";
}

u32 rShlLimit::getDataVersion() const {
    return 2;
}

const MtDTI& rCustimShlLimit::getDTI() const {
    return rCustimShlLimit::DTI;
}

MT_CTSTR rCustimShlLimit::getExt() const {
    return "csl";
}

u32 rCustimShlLimit::getDataVersion() const {
    return 1;
}

const MtDTI& cCustomShlLimit::getDTI() const {
    return cCustomShlLimit::DTI;
}

const MtDTI& cShlLimit::getDTI() const {
    return cShlLimit::DTI;
}

inline cShlLimit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlLimit::MyDTI cShlLimit::DTI("cShlLimit", &::MtObject::DTI, 24ul, 0u, 0u);

inline rShlLimit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rShlLimit::MyDTI rShlLimit::DTI("rShlLimit", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline cCustomShlLimit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCustomShlLimit::MyDTI cCustomShlLimit::DTI("cCustomShlLimit", &::MtObject::DTI, 24ul, 0u, 0u);

inline rCustimShlLimit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCustimShlLimit::MyDTI rCustimShlLimit::DTI("rCustimShlLimit", &::rTbl2Base::DTI, 128ul, 0u, 0u);

template cShlLimit* rTbl2<cShlLimit>::getData(unsigned int);

template cCustomShlLimit* rTbl2<cCustomShlLimit>::getData(unsigned int);

template bool rTbl2<cShlLimit>::load(MtStream&);

template bool rTbl2<cCustomShlLimit>::load(MtStream&);

template bool rTbl2<cShlLimit>::loadCore(MtDataReader&);

template bool rTbl2<cCustomShlLimit>::loadCore(MtDataReader&);

template const cShlLimit* rTbl2<cShlLimit>::getData(unsigned int) const;

template const cCustomShlLimit* rTbl2<cCustomShlLimit>::getData(unsigned int) const;

template unsigned int rTbl2<cShlLimit>::getDataNum() const;

template unsigned int rTbl2<cCustomShlLimit>::getDataNum() const;

template rTbl2<cCustomShlLimit>::~rTbl2();

template rTbl2<cShlLimit>::~rTbl2();

