// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rOcdParam.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "cOcdParamRes.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rOcdImmuneParamRes::getDTI() const {
    return rOcdImmuneParamRes::DTI;
}

bool rOcdImmuneParamRes::loadData(MtDataReader& in, cOcdImmuneParamRes* pData) {
    nDDOIO::readData(in, pData->mOcdUID);
    nDDOIO::readData(in, pData->mImmuneRate);
    nDDOIO::readData(in, pData->mImmuneNum);
    return true;
}

MT_CTSTR rOcdImmuneParamRes::getExt() const {
    return "oIp";
}

u32 rOcdImmuneParamRes::getDataVersion() const {
    return 23;
}

inline rOcdImmuneParamRes::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rOcdImmuneParamRes::MyDTI rOcdImmuneParamRes::DTI("rOcdImmuneParamRes", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rOcdImmuneParamRes::MyDTI::newInstance() const {
    return new (16u) rOcdImmuneParamRes;
}

const MtDTI& rOcdStatusParamRes::getDTI() const {
    return rOcdStatusParamRes::DTI;
}

bool rOcdStatusParamRes::loadData(MtDataReader& in, cOcdStatusParamRes* pData) {
    pData->mOcdUID = in.readU32();
    pData->mIsEffective = in.readU8() != 0;
    pData->setEndurance(in.readF32());
    pData->mIsTimeRecover = in.readU8() != 0;
    pData->setActiveTime(in.readF32());
    pData->mCureWaitTime = in.readF32();
    pData->setCureValue(in.readF32());
    pData->setFreeParam0(in.readF32());
    pData->setFreeParam1(in.readF32());
    return true;
}

MT_CTSTR rOcdStatusParamRes::getExt() const {
    return "osp";
}

u32 rOcdStatusParamRes::getDataVersion() const {
    return 23;
}

inline rOcdStatusParamRes::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rOcdStatusParamRes::MyDTI rOcdStatusParamRes::DTI("rOcdStatusParamRes", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rOcdStatusParamRes::MyDTI::newInstance() const {
    return new (16u) rOcdStatusParamRes;
}

template cOcdImmuneParamRes* rTbl2<cOcdImmuneParamRes>::getData(unsigned int);

template cOcdStatusParamRes* rTbl2<cOcdStatusParamRes>::getData(unsigned int);

template bool rTbl2<cOcdImmuneParamRes>::load(MtStream&);

template bool rTbl2<cOcdStatusParamRes>::load(MtStream&);

// Approximate from the ELF
template bool rTbl2<cOcdImmuneParamRes>::loadCore(MtDataReader&);

// Approximate from the ELF
template bool rTbl2<cOcdStatusParamRes>::loadCore(MtDataReader&);

template const cOcdImmuneParamRes* rTbl2<cOcdImmuneParamRes>::getData(unsigned int) const;

template const cOcdStatusParamRes* rTbl2<cOcdStatusParamRes>::getData(unsigned int) const;

template unsigned int rTbl2<cOcdImmuneParamRes>::getDataNum() const;

template unsigned int rTbl2<cOcdStatusParamRes>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cOcdImmuneParamRes>::~rTbl2();

// Approximate from the ELF
template rTbl2<cOcdStatusParamRes>::~rTbl2();

