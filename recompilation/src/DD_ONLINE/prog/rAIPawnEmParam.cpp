// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rAIPawnEmParam.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cAIObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "nDDOUtility.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cAIPawnEmNode>::allocData(unsigned int);
#endif

const MtDTI& cAIPawnEmNode::getDTI() const {
    return cAIPawnEmNode::DTI;
}

cAIPawnEmNode::~cAIPawnEmNode() {
}

inline cAIPawnEmNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPawnEmNode::MyDTI cAIPawnEmNode::DTI("cAIPawnEmNode", &::cAIResource::DTI, 80ul, 0u, 0u);

__attribute__((weak)) MtObject* cAIPawnEmNode::MyDTI::newInstance() const {
    return new (16u) cAIPawnEmNode;
}

const MtDTI& rAIPawnEmParam::getDTI() const {
    return rAIPawnEmParam::DTI;
}

rAIPawnEmParam::~rAIPawnEmParam() {
    // Approximate from the ELF
}

bool rAIPawnEmParam::loadData(MtDataReader& r, cAIPawnEmNode* pData) {
    // Approximate from the ELF
    pData->mEmStatusNo = r.readU32();
    cAIPawnActionGroupFlag* held0 = &pData->mWeakAttrFlag;
    u32 t0 = r.readU32();
    cAIPawnActionGroupFlag* held1 = &pData->mDisableAttrFlag;
    r.read(static_cast<void*>(held0), t0 * 4u);
    u32 t1 = r.readU32();
    cAIPawnTargetPosFlag* held2 = &pData->mTargetPosFlag;
    r.read(static_cast<void*>(held1), t1 * 4u);
    u32 t2 = r.readU32();
    r.read(static_cast<void*>(held2), t2 * 4u);
    pData->mActiveCoreRegionNo = r.readS32();
    pData->mAddPrio = r.readS32();
    cAIPawnEmParamFlag* held3 = &pData->mAIPawnEmParamFlag;
    u32 t3 = r.readU32();
    r.read(static_cast<void*>(held3), t3 * 4u);
    nDDOIO::readData(r, pData->mFlgDefaultAttr);
    pData->mAttackNoInterval = r.readU8() != 0;
    nDDOIO::readData(r, pData->mLayer);
    nDDOIO::readData(r, pData->mActiveMaskEffectResionNo);
    nDDOIO::readData(r, pData->mEmSpStatus);
    return true;
}

MT_CTSTR rAIPawnEmParam::getExt() const {
    return "pep";
}

u32 rAIPawnEmParam::getDataVersion() const {
    return 15;
}

__attribute__((weak)) bool rAIPawnEmParam::loadCore(MtDataReader& r) {
    this->mDistance = r.readF32();
    this->mRangeSize = r.readF32();
    this->mRootPoint = r.readU32();
    return this->rTbl2<cAIPawnEmNode>::loadCore(r);
}

f32 rAIPawnEmParam::getDistance() const {
    return mDistance;
}

inline rAIPawnEmParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIPawnEmParam::MyDTI rAIPawnEmParam::DTI("rAIPawnEmParam", &::rTbl2Base::DTI, 136ul, 0u, 0u);

MtObject* rAIPawnEmParam::MyDTI::newInstance() const {
    return new (16u) rAIPawnEmParam;
}

template cAIPawnEmNode* rTbl2<cAIPawnEmNode>::getData(unsigned int);

template bool rTbl2<cAIPawnEmNode>::load(MtStream&);

template bool rTbl2<cAIPawnEmNode>::loadCore(MtDataReader&);

template const cAIPawnEmNode* rTbl2<cAIPawnEmNode>::getData(unsigned int) const;

template unsigned int rTbl2<cAIPawnEmNode>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cAIPawnEmNode>::~rTbl2();

