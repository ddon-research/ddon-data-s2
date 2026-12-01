// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rRegionBreakInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cRegionBreakInfo::getDTI() const {
    return cRegionBreakInfo::DTI;
}

inline cRegionBreakInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cRegionBreakInfo::MyDTI cRegionBreakInfo::DTI("cRegionBreakInfo", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cRegionBreakInfo::MyDTI::newInstance() const {
    return new (16u) cRegionBreakInfo;
}

const MtDTI& rRegionBreakInfo::getDTI() const {
    return rRegionBreakInfo::DTI;
}

void* rRegionBreakInfo::operator new(size_t sz, u32 align) {
    return rRegionBreakInfo::getAllocator()->memAlloc(sz, align, rRegionBreakInfo::DTI.getID());
}

bool rRegionBreakInfo::loadData(MtDataReader& r, cRegionBreakInfo* pData) {
    nDDOIO::readData(r, pData->mLockOffJointID);
    nDDOIO::readData(r, pData->mLockOnJointID);
    nDDOIO::readData(r, pData->mSoundJointNo);
    return true;
}

MT_CTSTR rRegionBreakInfo::getExt() const {
    return "erb";
}

u32 rRegionBreakInfo::getDataVersion() const {
    return 2;
}

inline rRegionBreakInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rRegionBreakInfo::MyDTI rRegionBreakInfo::DTI("rRegionBreakInfo", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rRegionBreakInfo::MyDTI::newInstance() const {
    return new (16u) rRegionBreakInfo;
}

template cRegionBreakInfo* rTbl2<cRegionBreakInfo>::getData(unsigned int);

template bool rTbl2<cRegionBreakInfo>::load(MtStream&);

// Approximate from the ELF
template bool rTbl2<cRegionBreakInfo>::loadCore(MtDataReader&);

template const cRegionBreakInfo* rTbl2<cRegionBreakInfo>::getData(unsigned int) const;

template unsigned int rTbl2<cRegionBreakInfo>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cRegionBreakInfo>::~rTbl2();

