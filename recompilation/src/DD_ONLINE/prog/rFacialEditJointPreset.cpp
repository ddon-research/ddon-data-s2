// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rFacialEditJointPreset.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cFacialEditJointPreset>::allocData(unsigned int);
#endif

inline cFacialEditJointPreset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFacialEditJointPreset::MyDTI cFacialEditJointPreset::DTI("cFacialEditJointPreset", &::MtObject::DTI, 64ul, 0u, 0u);

inline rFacialEditJointPreset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFacialEditJointPreset::MyDTI rFacialEditJointPreset::DTI("rFacialEditJointPreset", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cFacialEditJointPreset::MyDTI::newInstance() const {
    return new (16u) cFacialEditJointPreset;
}

void cFacialEditJointPreset::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mJntNo", &mJntNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTrans", &mTrans, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRot", &mRot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 0u, 0u);
}

bool rFacialEditJointPreset::loadData(MtDataReader& in, cFacialEditJointPreset* pData) {
    pData->mJntNo = in.readS32();
    pData->mTrans = in.readV3();
    pData->mRot = in.readV3();
    pData->mScale = in.readV3();
    return true;
}

MtObject* rFacialEditJointPreset::MyDTI::newInstance() const {
    return new (16u) rFacialEditJointPreset;
}

const MtDTI& cFacialEditJointPreset::getDTI() const {
    return cFacialEditJointPreset::DTI;
}

const MtDTI& rFacialEditJointPreset::getDTI() const {
    return rFacialEditJointPreset::DTI;
}

MT_CTSTR rFacialEditJointPreset::getExt() const {
    return "fedt_jntpreset";
}

u32 rFacialEditJointPreset::getDataVersion() const {
    return 256;
}

template cFacialEditJointPreset* rTbl2<cFacialEditJointPreset>::getData(unsigned int);

template bool rTbl2<cFacialEditJointPreset>::load(MtStream&);

template bool rTbl2<cFacialEditJointPreset>::loadCore(MtDataReader&);

template const cFacialEditJointPreset* rTbl2<cFacialEditJointPreset>::getData(unsigned int) const;

template unsigned int rTbl2<cFacialEditJointPreset>::getDataNum() const;

template rTbl2<cFacialEditJointPreset>::~rTbl2();

template void rTbl2<cFacialEditJointPreset>::allocData(unsigned int);

