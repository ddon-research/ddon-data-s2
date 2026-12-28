// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rAcquirement.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "cUIObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<rAcquirement::cAbilityAddData>::allocData(unsigned int);
extern template __attribute__((noinline)) void rTbl2<rAcquirement::cCustomSkillData>::allocData(unsigned int);
#endif

MtObject* rAcquirement::cSkillLevelData::MyDTI::newInstance() const {
    return new (16u) ::rAcquirement::cSkillLevelData;
}

MtObject* rAcquirement::cCustomSkillData::MyDTI::newInstance() const {
    return new (16u) ::rAcquirement::cCustomSkillData;
}

MtObject* rAcquirement::cNormalSkillData::MyDTI::newInstance() const {
    return new (16u) ::rAcquirement::cNormalSkillData;
}

MtObject* rAcquirement::cAbilityLevelData::MyDTI::newInstance() const {
    return new (16u) ::rAcquirement::cAbilityLevelData;
}

MtObject* rAcquirement::cAbilityData::MyDTI::newInstance() const {
    return new (16u) ::rAcquirement::cAbilityData;
}

MtObject* rAcquirement::cAbilityAddData::MyDTI::newInstance() const {
    return new (16u) ::rAcquirement::cAbilityAddData;
}

MtObject* rAcquirement::rCustomSkillData::MyDTI::newInstance() const {
    return new (16u) ::rAcquirement::rCustomSkillData;
}

MtObject* rAcquirement::rNormalSkillData::MyDTI::newInstance() const {
    return new (16u) ::rAcquirement::rNormalSkillData;
}

MtObject* rAcquirement::rAbilityData::MyDTI::newInstance() const {
    return new (16u) ::rAcquirement::rAbilityData;
}

MtObject* rAcquirement::rAbilityAddData::MyDTI::newInstance() const {
    return new (16u) ::rAcquirement::rAbilityAddData;
}

bool rAcquirement::rCustomSkillData::loadData(MtDataReader& r, rAcquirement::cCustomSkillData* pData) {
    ::nDDOIO::readData(r, pData->mId);
    ::nDDOIO::readData(r, pData->mMsgNameIndex);
    ::nDDOIO::readData(r, pData->mIconId);
    ::nDDOIO::readMtArray(r, pData->mLvArray);
    return true;
}

bool rAcquirement::rNormalSkillData::loadData(MtDataReader& r, rAcquirement::cNormalSkillData* pData) {
    ::nDDOIO::readData(r, pData->mNeedJp);
    ::nDDOIO::readData(r, pData->mNeedLv);
    ::nDDOIO::readData(r, pData->mSkillNo);
    ::nDDOIO::readData(r, pData->mIconId);
    ::nDDOIO::readData(r, pData->mIndex);
    ::nDDOIO::readData(r, pData->mMsgIndex);
    ::nDDOIO::readData(r, pData->mCategory);
    ::nDDOIO::readData(r, pData->mPreSkillIndex);
    ::nDDOIO::readData(r, pData->mSlotNo);
    return true;
}

bool rAcquirement::rAbilityData::loadData(MtDataReader& r, rAcquirement::cAbilityData* pData) {
    ::nDDOIO::readData(r, pData->mId);
    ::nDDOIO::readData(r, pData->mMsgNameIndex);
    ::nDDOIO::readData(r, pData->mMsgExpIndex);
    ::nDDOIO::readData(r, pData->mIconId);
    ::nDDOIO::readData(r, pData->mCost);
    ::nDDOIO::readData(r, pData->mSortNo);
    ::nDDOIO::readData(r, pData->mIsPawnDisable);
    return true;
}

bool rAcquirement::rAbilityAddData::loadData(MtDataReader& r, rAcquirement::cAbilityAddData* pData) {
    ::nDDOIO::readData(r, pData->mId);
    ::nDDOIO::readData(r, pData->mSortCategory);
    ::nDDOIO::readMtArray(r, pData->mLvArray);
    return true;
}

const MtDTI& rAcquirement::rCustomSkillData::getDTI() const {
    return rAcquirement::rCustomSkillData::DTI;
}

MT_CTSTR rAcquirement::rCustomSkillData::getExt() const {
    return "csd";
}

u32 rAcquirement::rCustomSkillData::getDataVersion() const {
    return 1;
}

const MtDTI& rAcquirement::rNormalSkillData::getDTI() const {
    return rAcquirement::rNormalSkillData::DTI;
}

MT_CTSTR rAcquirement::rNormalSkillData::getExt() const {
    return "nsd";
}

u32 rAcquirement::rNormalSkillData::getDataVersion() const {
    return 5;
}

const MtDTI& rAcquirement::rAbilityData::getDTI() const {
    return rAcquirement::rAbilityData::DTI;
}

MT_CTSTR rAcquirement::rAbilityData::getExt() const {
    return "abd";
}

u32 rAcquirement::rAbilityData::getDataVersion() const {
    return 3;
}

const MtDTI& rAcquirement::rAbilityAddData::getDTI() const {
    return rAcquirement::rAbilityAddData::DTI;
}

MT_CTSTR rAcquirement::rAbilityAddData::getExt() const {
    return "aad";
}

u32 rAcquirement::rAbilityAddData::getDataVersion() const {
    return 1;
}

const MtDTI& rAcquirement::cAbilityAddData::getDTI() const {
    return rAcquirement::cAbilityAddData::DTI;
}

const MtDTI& rAcquirement::cCustomSkillData::getDTI() const {
    return rAcquirement::cCustomSkillData::DTI;
}

const MtDTI& rAcquirement::cAbilityData::getDTI() const {
    return rAcquirement::cAbilityData::DTI;
}

const MtDTI& rAcquirement::cAbilityLevelData::getDTI() const {
    return rAcquirement::cAbilityLevelData::DTI;
}

const MtDTI& rAcquirement::cNormalSkillData::getDTI() const {
    return rAcquirement::cNormalSkillData::DTI;
}

const MtDTI& rAcquirement::cSkillLevelData::getDTI() const {
    return rAcquirement::cSkillLevelData::DTI;
}

inline rAcquirement::cSkillLevelData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAcquirement::cSkillLevelData::MyDTI rAcquirement::cSkillLevelData::DTI("rAcquirement::cSkillLevelData", &::cUIResource::DTI, 16ul, 0u, 0u);

inline rAcquirement::cCustomSkillData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAcquirement::cCustomSkillData::MyDTI rAcquirement::cCustomSkillData::DTI("rAcquirement::cCustomSkillData", &::cUIResource::DTI, 48ul, 0u, 0u);

inline rAcquirement::cNormalSkillData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAcquirement::cNormalSkillData::MyDTI rAcquirement::cNormalSkillData::DTI("rAcquirement::cNormalSkillData", &::cUIResource::DTI, 24ul, 0u, 0u);

inline rAcquirement::cAbilityLevelData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAcquirement::cAbilityLevelData::MyDTI rAcquirement::cAbilityLevelData::DTI("rAcquirement::cAbilityLevelData", &::cUIResource::DTI, 16ul, 0u, 0u);

inline rAcquirement::cAbilityData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAcquirement::cAbilityData::MyDTI rAcquirement::cAbilityData::DTI("rAcquirement::cAbilityData", &::cUIResource::DTI, 24ul, 0u, 0u);

inline rAcquirement::cAbilityAddData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAcquirement::cAbilityAddData::MyDTI rAcquirement::cAbilityAddData::DTI("rAcquirement::cAbilityAddData", &::cUIResource::DTI, 48ul, 0u, 0u);

inline rAcquirement::rCustomSkillData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAcquirement::rCustomSkillData::MyDTI rAcquirement::rCustomSkillData::DTI("rAcquirement::rCustomSkillData", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline rAcquirement::rNormalSkillData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAcquirement::rNormalSkillData::MyDTI rAcquirement::rNormalSkillData::DTI("rAcquirement::rNormalSkillData", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline rAcquirement::rAbilityData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAcquirement::rAbilityData::MyDTI rAcquirement::rAbilityData::DTI("rAcquirement::rAbilityData", &::rTbl2Base::DTI, 128ul, 0u, 0u);

inline rAcquirement::rAbilityAddData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAcquirement::rAbilityAddData::MyDTI rAcquirement::rAbilityAddData::DTI("rAcquirement::rAbilityAddData", &::rTbl2Base::DTI, 128ul, 0u, 0u);

template MtTypedArray<rAcquirement::cAbilityLevelData>::~MtTypedArray();

template MtTypedArray<rAcquirement::cSkillLevelData>::~MtTypedArray();

template void nDDOIO::readMtArray(MtDataReader&, MtTypedArray<rAcquirement::cSkillLevelData>&);

template void nDDOIO::readMtArray(MtDataReader&, MtTypedArray<rAcquirement::cAbilityLevelData>&);

template rAcquirement::cCustomSkillData* rTbl2<rAcquirement::cCustomSkillData>::getData(unsigned int);

template rAcquirement::cNormalSkillData* rTbl2<rAcquirement::cNormalSkillData>::getData(unsigned int);

template rAcquirement::cAbilityData* rTbl2<rAcquirement::cAbilityData>::getData(unsigned int);

template rAcquirement::cAbilityAddData* rTbl2<rAcquirement::cAbilityAddData>::getData(unsigned int);

template bool rTbl2<rAcquirement::cCustomSkillData>::load(MtStream&);

template bool rTbl2<rAcquirement::cNormalSkillData>::load(MtStream&);

template bool rTbl2<rAcquirement::cAbilityData>::load(MtStream&);

template bool rTbl2<rAcquirement::cAbilityAddData>::load(MtStream&);

template bool rTbl2<rAcquirement::cCustomSkillData>::loadCore(MtDataReader&);

template bool rTbl2<rAcquirement::cNormalSkillData>::loadCore(MtDataReader&);

template bool rTbl2<rAcquirement::cAbilityData>::loadCore(MtDataReader&);

template bool rTbl2<rAcquirement::cAbilityAddData>::loadCore(MtDataReader&);

template const rAcquirement::cCustomSkillData* rTbl2<rAcquirement::cCustomSkillData>::getData(unsigned int) const;

template const rAcquirement::cNormalSkillData* rTbl2<rAcquirement::cNormalSkillData>::getData(unsigned int) const;

template const rAcquirement::cAbilityData* rTbl2<rAcquirement::cAbilityData>::getData(unsigned int) const;

template const rAcquirement::cAbilityAddData* rTbl2<rAcquirement::cAbilityAddData>::getData(unsigned int) const;

template unsigned int rTbl2<rAcquirement::cCustomSkillData>::getDataNum() const;

template unsigned int rTbl2<rAcquirement::cNormalSkillData>::getDataNum() const;

template unsigned int rTbl2<rAcquirement::cAbilityData>::getDataNum() const;

template unsigned int rTbl2<rAcquirement::cAbilityAddData>::getDataNum() const;

template rTbl2<rAcquirement::cAbilityAddData>::~rTbl2();

template rTbl2<rAcquirement::cAbilityData>::~rTbl2();

template rTbl2<rAcquirement::cNormalSkillData>::~rTbl2();

template rTbl2<rAcquirement::cCustomSkillData>::~rTbl2();

template void rTbl2<rAcquirement::cAbilityAddData>::allocData(unsigned int);

template void rTbl2<rAcquirement::cCustomSkillData>::allocData(unsigned int);

