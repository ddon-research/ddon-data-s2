// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rEnemyBloodStain.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEnemyBloodStain::getDTI() const {
    return cEnemyBloodStain::DTI;
}

inline cEnemyBloodStain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEnemyBloodStain::MyDTI cEnemyBloodStain::DTI("cEnemyBloodStain", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* cEnemyBloodStain::MyDTI::newInstance() const {
    return new (16u) cEnemyBloodStain;
}

const MtDTI& rEnemyBloodStain::getDTI() const {
    return rEnemyBloodStain::DTI;
}

bool rEnemyBloodStain::loadData(MtDataReader& r, cEnemyBloodStain* pData) {
    nDDOIO::readData(r, pData->mBloodStainType);
    nDDOIO::readData(r, pData->mHpRateLv1);
    nDDOIO::readData(r, pData->mHpRateLv2);
    nDDOIO::readData(r, pData->mHpRateLv3);
    nDDOIO::readData(r, pData->mRegionNoLv1);
    nDDOIO::readData(r, pData->mRegionNoLv2);
    nDDOIO::readData(r, pData->mRegionNoLv3);
    return true;
}

MT_CTSTR rEnemyBloodStain::getExt() const {
    return "ebs";
}

u32 rEnemyBloodStain::getDataVersion() const {
    return 1;
}

inline rEnemyBloodStain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEnemyBloodStain::MyDTI rEnemyBloodStain::DTI("rEnemyBloodStain", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rEnemyBloodStain::MyDTI::newInstance() const {
    return new (16u) rEnemyBloodStain;
}

template cEnemyBloodStain* rTbl2<cEnemyBloodStain>::getData(unsigned int);

template bool rTbl2<cEnemyBloodStain>::load(MtStream&);

template bool rTbl2<cEnemyBloodStain>::loadCore(MtDataReader&);

template const cEnemyBloodStain* rTbl2<cEnemyBloodStain>::getData(unsigned int) const;

template unsigned int rTbl2<cEnemyBloodStain>::getDataNum() const;

template rTbl2<cEnemyBloodStain>::~rTbl2();

