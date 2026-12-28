// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rAIPawnSkillParam.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cAIObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cAIPawnSkillParamNode>::allocData(unsigned int);
#endif

using f32 = float;
bool isInSkilRange(const MtVector3& srcPos, const stSkillRangeXZY& scrRange, const MtVector3& targetPos, f32 targetSize);

inline cAIPawnSkillParamNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPawnSkillParamNode::MyDTI cAIPawnSkillParamNode::DTI("cAIPawnSkillParamNode", &::cAIResource::DTI, 112ul, 0u, 0u);

inline rAIPawnSkillParamTbl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIPawnSkillParamTbl::MyDTI rAIPawnSkillParamTbl::DTI("rAIPawnSkillParamTbl", &::rTbl2Base::DTI, 128ul, 0u, 0u);

bool isInSkilRange(const MtVector3& srcPos, const stSkillRangeXZY& scrRange, const MtVector3& targetPos, f32 targetSize) {
    if (scrRange.MaxRangeY != scrRange.MinRangeY) {
        f32 max_y = scrRange.MaxRangeY + srcPos.y + targetSize;
        f32 min_y = scrRange.MinRangeY + srcPos.y - targetSize;
        if (targetPos.y > max_y || targetPos.y < min_y) {
            return false;
        }
    }
    if (scrRange.MaxRangeXZ != scrRange.MinRangeXZ) {
        f32 max_xz = scrRange.MaxRangeXZ + targetSize;
        f32 min_xz = scrRange.MinRangeXZ - targetSize;
        if (!nDDOMath::isInSideXZ(srcPos, targetPos, max_xz, min_xz)) {
            return false;
        }
    }
    return true;
}

MtObject* cAIPawnSkillParamNode::MyDTI::newInstance() const {
    return new (16u) cAIPawnSkillParamNode;
}

cAIPawnSkillParamNode::~cAIPawnSkillParamNode() {
}

void cAIPawnSkillParamNode::load(MtDataReader& r) {
    mJob = r.readS32();
    mActNo = r.readS32();
    mNormalSkillId = r.readS32();
    mInputInfo = r.readU32();
    mInputInfoReady = r.readU32();
    mSkillRange.MaxRangeXZ = r.readF32();
    mSkillRange.MinRangeXZ = r.readF32();
    mSkillRange.MaxRangeY = r.readF32();
    mSkillRange.MinRangeY = r.readF32();
    mSkillOcd.elems[0] = r.readU32();
    mSkillOcd.elems[1] = r.readU32();
    mSkillOcd.elems[2] = r.readU32();
    mSkillOcd.elems[3] = r.readU32();
    mSkillOcd.elems[4] = r.readU32();
    mSkillOcd.elems[5] = r.readU32();
    mSkillOcd.elems[6] = r.readU32();
    mSkillOcd.elems[7] = r.readU32();
    mSkillOcd.elems[8] = r.readU32();
    mSkillOcd.elems[9] = r.readU32();
    mSkillOcd.elems[10] = r.readU32();
    mSkillOcd.elems[11] = r.readU32();
    mSkillOcd.elems[12] = r.readU32();
    mSkillOcd.elems[13] = r.readU32();
    mSkillOcd.elems[14] = r.readU32();
    mSkillOcd.elems[15] = r.readU32();
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(&mAIPawnSkillParamFlag), t0 * 4u);
}

void cAIPawnSkillParamNode::calcSkillRange(stSkillRangeXZY* pDst, bool isLand) {
    *pDst = mSkillRange;
    if (isLand && mAIPawnSkillParamFlag.checkOr(2, 3)) {
        pDst->MaxRangeXZ += 200.0f;
        pDst->MinRangeXZ += 200.0f;
        pDst->MaxRangeY += 150.0f;
        pDst->MinRangeY += 150.0f;
    }
}

s32 cAIPawnSkillParamNode::getActionNo() {
    return mActNo;
}

MtObject* rAIPawnSkillParamTbl::MyDTI::newInstance() const {
    return new (16u) rAIPawnSkillParamTbl;
}

rAIPawnSkillParamTbl::~rAIPawnSkillParamTbl() {
}

bool rAIPawnSkillParamTbl::loadCore(MtDataReader& r) {
    u32 magic = r.readU32();
    return this->rTbl2<cAIPawnSkillParamNode>::loadCore(r);
}

const MtDTI& cAIPawnSkillParamNode::getDTI() const {
    return cAIPawnSkillParamNode::DTI;
}

const MtDTI& rAIPawnSkillParamTbl::getDTI() const {
    return rAIPawnSkillParamTbl::DTI;
}

MT_CTSTR rAIPawnSkillParamTbl::getExt() const {
    return "aps";
}

bool rAIPawnSkillParamTbl::loadData(MtDataReader& r, cAIPawnSkillParamNode* pData) {
    pData->load(r);
    return true;
}

u32 rAIPawnSkillParamTbl::getDataVersion() const {
    return 6;
}

template cAIPawnSkillParamNode* rTbl2<cAIPawnSkillParamNode>::getData(unsigned int);

template bool rTbl2<cAIPawnSkillParamNode>::load(MtStream&);

template bool rTbl2<cAIPawnSkillParamNode>::loadCore(MtDataReader&);

template const cAIPawnSkillParamNode* rTbl2<cAIPawnSkillParamNode>::getData(unsigned int) const;

template unsigned int rTbl2<cAIPawnSkillParamNode>::getDataNum() const;

template rTbl2<cAIPawnSkillParamNode>::~rTbl2();

template void rTbl2<cAIPawnSkillParamNode>::allocData(unsigned int);

