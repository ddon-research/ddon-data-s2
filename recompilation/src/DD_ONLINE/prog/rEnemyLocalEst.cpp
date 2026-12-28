// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rEnemyLocalEst.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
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

inline cEnemyLocalEstTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEnemyLocalEstTable::MyDTI cEnemyLocalEstTable::DTI("cEnemyLocalEstTable", &::MtObject::DTI, 40ul, 0u, 0u);

inline rEnemyLocalEst::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEnemyLocalEst::MyDTI rEnemyLocalEst::DTI("rEnemyLocalEst", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cEnemyLocalEstTable::MyDTI::newInstance() const {
    return new (16u) cEnemyLocalEstTable;
}

void cEnemyLocalEstTable::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIdx", &mIdx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSetUpOff", &mSetUpOff, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPlayAlways", &mPlayAlways, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStatus", &mStatus, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBitNo", &mBitNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckBit", &mCheckBit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mControlType", &mControlType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mControlIndex", &mControlIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBitContrlCommand", &mBitContrlCommand, 0u, 0u);
}

bool rEnemyLocalEst::loadData(MtDataReader& in, cEnemyLocalEstTable* pData) {
    nDDOIO::readData(in, pData->mIdx);
    nDDOIO::readData(in, pData->mBitNo);
    nDDOIO::readData(in, pData->mStatus);
    nDDOIO::readData(in, pData->mCheckBit);
    pData->mPlayAlways = in.readU8() != 0;
    nDDOIO::readData(in, pData->mControlType);
    nDDOIO::readData(in, pData->mControlIndex);
    nDDOIO::readData(in, pData->mBitContrlCommand);
    nDDOIO::readData(in, pData->mSetUpOff);
    return true;
}

MtObject* rEnemyLocalEst::MyDTI::newInstance() const {
    return new (16u) rEnemyLocalEst;
}

const MtDTI& cEnemyLocalEstTable::getDTI() const {
    return cEnemyLocalEstTable::DTI;
}

const MtDTI& rEnemyLocalEst::getDTI() const {
    return rEnemyLocalEst::DTI;
}

MT_CTSTR rEnemyLocalEst::getExt() const {
    return "ele";
}

u32 rEnemyLocalEst::getDataVersion() const {
    return 259;
}

template cEnemyLocalEstTable* rTbl2<cEnemyLocalEstTable>::getData(unsigned int);

template bool rTbl2<cEnemyLocalEstTable>::load(MtStream&);

template bool rTbl2<cEnemyLocalEstTable>::loadCore(MtDataReader&);

template const cEnemyLocalEstTable* rTbl2<cEnemyLocalEstTable>::getData(unsigned int) const;

template unsigned int rTbl2<cEnemyLocalEstTable>::getDataNum() const;

template rTbl2<cEnemyLocalEstTable>::~rTbl2();

