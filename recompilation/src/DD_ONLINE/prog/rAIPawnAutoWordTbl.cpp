// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rAIPawnAutoWordTbl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#include "nDDOUtility.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cAIPawnAutoWordNode>::allocData(unsigned int);
#endif

MtObject* cAIPawnAutoMotionNode::MyDTI::newInstance() const {
    return new (16u) cAIPawnAutoMotionNode;
}

cAIPawnAutoMotionNode::~cAIPawnAutoMotionNode() {
}

u32 cAIPawnAutoMotionNode::getEMotActionNo() {
    return mEMotActionNo;
}

MtObject* rAIPawnAutoMotionTbl::MyDTI::newInstance() const {
    return new (16u) rAIPawnAutoMotionTbl;
}

rAIPawnAutoMotionTbl::~rAIPawnAutoMotionTbl() {
}

bool rAIPawnAutoMotionTbl::isMatchMotType(u32 motGroup, u32 motType) {
    if (mArray.mLength != 0) {
        u32 i = 0;
        do {
            cAIPawnAutoMotionNode* p_node = static_cast<cAIPawnAutoMotionNode*>(mArray.getBuffer()[static_cast<int>(i)]);
            if (p_node != nullptr) {
                if (p_node->mGroupNo == motGroup) {
                    if (p_node->mMotType == motType) {
                        return true;
                    }
                }
            }
            i += 1u;
        } while (i < mArray.mLength);
    }
    return false;
}

cAIPawnAutoMotionNode* rAIPawnAutoMotionTbl::getData(u32 idx) {
    if (idx < mArray.mLength) {
        return static_cast<cAIPawnAutoMotionNode*>(mArray.getBuffer()[static_cast<int>(idx)]);
    } else {
        return nullptr;
    }
}

u32 rAIPawnAutoMotionTbl::getDataNum() const {
    return mArray.mLength;
}

bool rAIPawnAutoMotionTbl::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    (&r)->readU32();
    (&r)->readU32();
    nDDOIO::readMtArray(r, mArray);
    return true;
}

MtObject* cAIPawnAutoWordNode::MyDTI::newInstance() const {
    return new (16u) cAIPawnAutoWordNode;
}

cAIPawnAutoWordNode::~cAIPawnAutoWordNode() {
}

MtObject* rAIPawnAutoWordTbl::MyDTI::newInstance() const {
    return new (16u) rAIPawnAutoWordTbl;
}

bool rAIPawnAutoWordTbl::loadData(MtDataReader& r, cAIPawnAutoWordNode* pData) {
    pData->mAutoWordSituationID = r.readU32();
    pData->mAutoCommonSituationID = r.readU32();
    pData->mLinkAutoMotionType = r.readU32();
    pData->mPersonalityMsgNos.elems[0] = r.readU32();
    pData->mPersonalityMsgNos.elems[1] = r.readU32();
    pData->mPersonalityMsgNos.elems[2] = r.readU32();
    pData->mPersonalityMsgNos.elems[3] = r.readU32();
    pData->mPersonalityMsgNos.elems[4] = r.readU32();
    pData->mPersonalityMsgNos.elems[5] = r.readU32();
    pData->mPersonalityMsgNos.elems[6] = r.readU32();
    pData->mPersonalityMsgNos.elems[7] = r.readU32();
    pData->mPersonalityMsgNos.elems[8] = r.readU32();
    pData->mPersonalitySndNos.elems[0] = r.readU32();
    pData->mPersonalitySndNos.elems[1] = r.readU32();
    pData->mPersonalitySndNos.elems[2] = r.readU32();
    pData->mPersonalitySndNos.elems[3] = r.readU32();
    pData->mPersonalitySndNos.elems[4] = r.readU32();
    pData->mPersonalitySndNos.elems[5] = r.readU32();
    pData->mPersonalitySndNos.elems[6] = r.readU32();
    pData->mPersonalitySndNos.elems[7] = r.readU32();
    pData->mPersonalitySndNos.elems[8] = r.readU32();
    return true;
}

const MtDTI& cAIPawnAutoMotionNode::getDTI() const {
    return cAIPawnAutoMotionNode::DTI;
}

const MtDTI& rAIPawnAutoMotionTbl::getDTI() const {
    return rAIPawnAutoMotionTbl::DTI;
}

MT_CTSTR rAIPawnAutoMotionTbl::getExt() const {
    return "pam";
}

const MtDTI& cAIPawnAutoWordNode::getDTI() const {
    return cAIPawnAutoWordNode::DTI;
}

const MtDTI& rAIPawnAutoWordTbl::getDTI() const {
    return rAIPawnAutoWordTbl::DTI;
}

MT_CTSTR rAIPawnAutoWordTbl::getExt() const {
    return "paw";
}

u32 rAIPawnAutoWordTbl::getDataVersion() const {
    return 4;
}

inline cAIPawnAutoMotionNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPawnAutoMotionNode::MyDTI cAIPawnAutoMotionNode::DTI("cAIPawnAutoMotionNode", &::cAIResource::DTI, 40ul, 0u, 0u);

inline rAIPawnAutoMotionTbl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIPawnAutoMotionTbl::MyDTI rAIPawnAutoMotionTbl::DTI("rAIPawnAutoMotionTbl", &::cResource::DTI, 144ul, 0u, 0u);

inline cAIPawnAutoWordNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPawnAutoWordNode::MyDTI cAIPawnAutoWordNode::DTI("cAIPawnAutoWordNode", &::cAIResource::DTI, 96ul, 0u, 0u);

inline rAIPawnAutoWordTbl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIPawnAutoWordTbl::MyDTI rAIPawnAutoWordTbl::DTI("rAIPawnAutoWordTbl", &::rTbl2Base::DTI, 128ul, 0u, 0u);

template MtTypedArray<cAIPawnAutoMotionNode>::~MtTypedArray();

template void nDDOIO::readMtArray(MtDataReader&, MtTypedArray<cAIPawnAutoMotionNode>&);

template cAIPawnAutoWordNode* rTbl2<cAIPawnAutoWordNode>::getData(unsigned int);

template bool rTbl2<cAIPawnAutoWordNode>::load(MtStream&);

template bool rTbl2<cAIPawnAutoWordNode>::loadCore(MtDataReader&);

template const cAIPawnAutoWordNode* rTbl2<cAIPawnAutoWordNode>::getData(unsigned int) const;

template unsigned int rTbl2<cAIPawnAutoWordNode>::getDataNum() const;

template rTbl2<cAIPawnAutoWordNode>::~rTbl2();

template void rTbl2<cAIPawnAutoWordNode>::allocData(unsigned int);

