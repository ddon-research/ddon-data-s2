// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rOcdIrAdj.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cOcdIrAdj::getDTI() const {
    return cOcdIrAdj::DTI;
}

void cOcdIrAdj::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "レベル", &mLv, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ランク値", &mOcdRank, 0u, 0u);
}

MtObject* cOcdIrAdj::MyDTI::newInstance() const {
    return new (16u) cOcdIrAdj;
}

const MtDTI& cOcdIrAdjPL::getDTI() const {
    return cOcdIrAdjPL::DTI;
}

void cOcdIrAdjPL::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "アイテムランク", &mItemLank, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "計算式で使うランク", &mOcdRank, 0u, 0u);
}

MtObject* cOcdIrAdjPL::MyDTI::newInstance() const {
    return new (16u) cOcdIrAdjPL;
}

const MtDTI& rOcdIrAdj::getDTI() const {
    return rOcdIrAdj::DTI;
}

bool rOcdIrAdj::loadData(MtDataReader& in, cOcdIrAdj* pData) {
    nDDOIO::readData(in, pData->mLv);
    nDDOIO::readData(in, pData->mOcdRank);
    return true;
}

MT_CTSTR rOcdIrAdj::getExt() const {
    return "ir_adj";
}

u32 rOcdIrAdj::getDataVersion() const {
    return 1;
}

MtObject* rOcdIrAdj::MyDTI::newInstance() const {
    return new (16u) rOcdIrAdj;
}

const MtDTI& rOcdIrAdjPL::getDTI() const {
    return rOcdIrAdjPL::DTI;
}

bool rOcdIrAdjPL::loadData(MtDataReader& in, cOcdIrAdjPL* pData) {
    nDDOIO::readData(in, pData->mItemLank);
    nDDOIO::readData(in, pData->mOcdRank);
    return true;
}

MT_CTSTR rOcdIrAdjPL::getExt() const {
    return "ir_adj_pl";
}

u32 rOcdIrAdjPL::getDataVersion() const {
    return 1;
}

MtObject* rOcdIrAdjPL::MyDTI::newInstance() const {
    return new (16u) rOcdIrAdjPL;
}

inline cOcdIrAdj::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdIrAdj::MyDTI cOcdIrAdj::DTI("cOcdIrAdj", &::MtObject::DTI, 16ul, 0u, 0u);

inline rOcdIrAdj::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rOcdIrAdj::MyDTI rOcdIrAdj::DTI("rOcdIrAdj", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline cOcdIrAdjPL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdIrAdjPL::MyDTI cOcdIrAdjPL::DTI("cOcdIrAdjPL", &::MtObject::DTI, 16ul, 0u, 0u);

inline rOcdIrAdjPL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rOcdIrAdjPL::MyDTI rOcdIrAdjPL::DTI("rOcdIrAdjPL", &::rTbl2Base::DTI, 128ul, 0u, 0u);

template cOcdIrAdj* rTbl2<cOcdIrAdj>::getData(unsigned int);

template cOcdIrAdjPL* rTbl2<cOcdIrAdjPL>::getData(unsigned int);

template bool rTbl2<cOcdIrAdj>::load(MtStream&);

template bool rTbl2<cOcdIrAdjPL>::load(MtStream&);

template bool rTbl2<cOcdIrAdj>::loadCore(MtDataReader&);

template bool rTbl2<cOcdIrAdjPL>::loadCore(MtDataReader&);

template const cOcdIrAdj* rTbl2<cOcdIrAdj>::getData(unsigned int) const;

template const cOcdIrAdjPL* rTbl2<cOcdIrAdjPL>::getData(unsigned int) const;

template unsigned int rTbl2<cOcdIrAdj>::getDataNum() const;

template unsigned int rTbl2<cOcdIrAdjPL>::getDataNum() const;

template rTbl2<cOcdIrAdj>::~rTbl2();

template rTbl2<cOcdIrAdjPL>::~rTbl2();

