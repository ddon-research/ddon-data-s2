// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rKeyCustomParam.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nKeyCustom.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cKeyCustomParam::getDTI() const {
    return cKeyCustomParam::DTI;
}

inline cKeyCustomParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cKeyCustomParam::MyDTI cKeyCustomParam::DTI("cKeyCustomParam", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* cKeyCustomParam::MyDTI::newInstance() const {
    return new (16u) cKeyCustomParam;
}

const MtDTI& rKeyCustomParam::getDTI() const {
    return rKeyCustomParam::DTI;
}

bool rKeyCustomParam::loadData(MtDataReader& in, cKeyCustomParam* pData) {
    nDDOIO::readData(in, pData->mKbc);
    nDDOIO::readData(in, pData->mOverlapGroup);
    nDDOIO::readData(in, pData->mGmdId);
    nDDOIO::readData(in, pData->mKbmFlags);
    nDDOIO::readData(in, pData->mKey);
    nDDOIO::readData(in, pData->mBtn);
    nDDOIO::readData(in, pData->mPadFlags);
    nDDOIO::readData(in, pData->mPad);
    nDDOIO::readData(in, pData->mPadFlags2);
    nDDOIO::readData(in, pData->mPad2);
    return true;
}

MT_CTSTR rKeyCustomParam::getExt() const {
    return "kcp";
}

u32 rKeyCustomParam::getDataVersion() const {
    return 21;
}

inline rKeyCustomParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rKeyCustomParam::MyDTI rKeyCustomParam::DTI("rKeyCustomParam", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rKeyCustomParam::MyDTI::newInstance() const {
    return new (16u) rKeyCustomParam;
}

template cKeyCustomParam* rTbl2<cKeyCustomParam>::getData(unsigned int);

template bool rTbl2<cKeyCustomParam>::load(MtStream&);

// Approximate from the ELF
template bool rTbl2<cKeyCustomParam>::loadCore(MtDataReader&);

template const cKeyCustomParam* rTbl2<cKeyCustomParam>::getData(unsigned int) const;

template unsigned int rTbl2<cKeyCustomParam>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cKeyCustomParam>::~rTbl2();

