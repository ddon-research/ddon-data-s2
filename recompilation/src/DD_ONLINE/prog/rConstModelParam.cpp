// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rConstModelParam.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cConstModelParam.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rConstModelParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rConstModelParam::MyDTI rConstModelParam::DTI("rConstModelParam", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rConstModelParam::MyDTI::newInstance() const {
    return new (16u) rConstModelParam;
}

bool rConstModelParam::loadData(MtDataReader& r, cConstModelParam* pData) {
    pData->mConstJointNo = r.readS32();
    pData->mConstOffset = r.readV3();
    return true;
}

const MtDTI& rConstModelParam::getDTI() const {
    return rConstModelParam::DTI;
}

MT_CTSTR rConstModelParam::getExt() const {
    return "cmp";
}

u32 rConstModelParam::getDataVersion() const {
    return 1;
}

template cConstModelParam* rTbl2<cConstModelParam>::getData(unsigned int);

template bool rTbl2<cConstModelParam>::load(MtStream&);

template bool rTbl2<cConstModelParam>::loadCore(MtDataReader&);

template const cConstModelParam* rTbl2<cConstModelParam>::getData(unsigned int) const;

template unsigned int rTbl2<cConstModelParam>::getDataNum() const;

template rTbl2<cConstModelParam>::~rTbl2();

