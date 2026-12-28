// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "rEmResTable.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOIO.h"
#include "nEnemyID.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cEmResTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmResTable::MyDTI cEmResTable::DTI("cEmResTable", &::MtObject::DTI, 1008ul, 0u, 0u);

inline rEmResTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEmResTable::MyDTI rEmResTable::DTI("rEmResTable", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cEmResTable::MyDTI::newInstance() const {
    return new (16u) cEmResTable;
}

void cEmResTable::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "敵の種類", &mEnemyID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "開始Ver", &mDDOVersionInit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "特殊Ver", &mDDOVersionOtherFlag, 0u, 0u);
}

MtObject* rEmResTable::MyDTI::newInstance() const {
    return new (16u) rEmResTable;
}

bool rEmResTable::loadData(MtDataReader& in, cEmResTable* pData) {
    nDDOIO::readData(in, pData->mEnemyID);
    nDDOIO::readData(in, pData->mDDOVersionInit);
    nDDOIO::readData(in, pData->mDDOVersionOtherFlag);
    nDDOIO::readData(in, pData->mEnvOclType);
    nDDOIO::readData(in, pData->mEnvCpeType);
    nDDOIO::readData(in, pData->mEnvPrsType);
    nDDOIO::readData(in, pData->mEnvThkType);
    nDDOIO::readData(in, pData->mRefResEmBaseID);
    return true;
}

const MtDTI& cEmResTable::getDTI() const {
    return cEmResTable::DTI;
}

const MtDTI& rEmResTable::getDTI() const {
    return rEmResTable::DTI;
}

MT_CTSTR rEmResTable::getExt() const {
    return "ert";
}

u32 rEmResTable::getDataVersion() const {
    return 275;
}

template cEmResTable* rTbl2<cEmResTable>::getData(unsigned int);

template bool rTbl2<cEmResTable>::load(MtStream&);

template bool rTbl2<cEmResTable>::loadCore(MtDataReader&);

template const cEmResTable* rTbl2<cEmResTable>::getData(unsigned int) const;

template unsigned int rTbl2<cEmResTable>::getDataNum() const;

template rTbl2<cEmResTable>::~rTbl2();

