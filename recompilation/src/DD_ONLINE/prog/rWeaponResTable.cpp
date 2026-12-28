// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "rWeaponResTable.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cResPath.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "rDDOModelMontage.h"
#include "../../XFramework/rDeformWeightMap.h"
#include "rEffectProvider.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rSoundRequest.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cWeaponResTable>::deleteData();
#endif

inline cWeaponResTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWeaponResTable::MyDTI cWeaponResTable::DTI("cWeaponResTable", &::MtObject::DTI, 96ul, 0u, 0u);

inline rWeaponResTable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rWeaponResTable::MyDTI rWeaponResTable::DTI("rWeaponResTable", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cWeaponResTable::MyDTI::newInstance() const {
    return new (16u) cWeaponResTable;
}

void cWeaponResTable::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mMTag", &mMTag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mArcTag", &mArcTag, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "性別", &mSex, 0u, 0u);
}

u64 cWeaponResTable::getModelResId() {
    return mpModelRes.getResId();
}

u64 cWeaponResTable::getModelResId2() {
    return mpModelRes2.getResId();
}

u64 cWeaponResTable::getSndResId() {
    return mpSndRes.getResId();
}

u64 cWeaponResTable::getMontageResId() {
    return mpMontageRes.getResId();
}

MtObject* rWeaponResTable::MyDTI::newInstance() const {
    return new (16u) rWeaponResTable;
}

bool rWeaponResTable::loadData(MtDataReader& in, cWeaponResTable* pData) {
    ::nDDOIO::readData(in, pData->mMTag);
    ::nDDOIO::readData(in, pData->mArcTag);
    ::nDDOIO::readData(in, pData->mSex);
    ::nDDOIO::readData(in, pData->mpModelRes);
    ::nDDOIO::readData(in, pData->mpModelRes2);
    ::nDDOIO::readData(in, pData->mpDeformWeightMapRes);
    ::nDDOIO::readData(in, pData->mpEffRes);
    ::nDDOIO::readData(in, pData->mpSndRes);
    ::nDDOIO::readData(in, pData->mpMontageRes);
    ::nDDOIO::readData(in, pData->mpMontageRes2);
    return true;
}

const MtDTI& cWeaponResTable::getDTI() const {
    return cWeaponResTable::DTI;
}

const MtDTI& rWeaponResTable::getDTI() const {
    return rWeaponResTable::DTI;
}

MT_CTSTR rWeaponResTable::getExt() const {
    return "wrt";
}

u32 rWeaponResTable::getDataVersion() const {
    return 9;
}

template cWeaponResTable* rTbl2<cWeaponResTable>::getData(unsigned int);

template bool rTbl2<cWeaponResTable>::load(MtStream&);

template bool rTbl2<cWeaponResTable>::loadCore(MtDataReader&);

template const cWeaponResTable* rTbl2<cWeaponResTable>::getData(unsigned int) const;

template unsigned int rTbl2<cWeaponResTable>::getDataNum() const;

template rTbl2<cWeaponResTable>::~rTbl2();

template void rTbl2<cWeaponResTable>::deleteData();

