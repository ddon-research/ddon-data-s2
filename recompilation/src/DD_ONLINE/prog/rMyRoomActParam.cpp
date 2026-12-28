// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rMyRoomActParam.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cMyRoomActParam>::allocData(unsigned int);
#endif

inline cMyRoomActParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMyRoomActParam::MyDTI cMyRoomActParam::DTI("cMyRoomActParam", &::MtObject::DTI, 80ul, 0u, 0u);

inline rMyRoomActParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMyRoomActParam::MyDTI rMyRoomActParam::DTI("rMyRoomActParam", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cMyRoomActParam::MyDTI::newInstance() const {
    return new (16u) cMyRoomActParam;
}

void cMyRoomActParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Waypoint", &mWaypoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Pos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "AngleY", &mAngleY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NpcMotNo", &mNpcMotNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "StartIdx", &mStartIdx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NeedOM", &mNeedOM, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NeedOM2", &mNeedOM2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NeedOM3", &mNeedOM3, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NeedOM4", &mNeedOM4, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NeedOM5", &mNeedOM5, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Message", &mMessage, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Condition", &mCondition, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LinkActNo", &mLinkActNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LinkActLv", &mLinkActLv, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ChangeEquip", &mChangeEquip, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "IsGriffin", &mIsGriffin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "IsNotAvoid", &mIsNotAvoid, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "IsSingle", &mIsSingle, 0u, 0u);
}

MtObject* rMyRoomActParam::MyDTI::newInstance() const {
    return new (16u) rMyRoomActParam;
}

bool rMyRoomActParam::loadData(MtDataReader& in, cMyRoomActParam* pData) {
    nDDOIO::readData(in, pData->mPos.x);
    nDDOIO::readData(in, pData->mPos.y);
    nDDOIO::readData(in, pData->mPos.z);
    nDDOIO::readData(in, pData->mAngleY);
    nDDOIO::readData(in, pData->mWaypoint);
    nDDOIO::readData(in, pData->mNpcMotNo);
    nDDOIO::readData(in, pData->mStartIdx);
    nDDOIO::readData(in, pData->mNeedOM);
    nDDOIO::readData(in, pData->mNeedOM2);
    nDDOIO::readData(in, pData->mNeedOM3);
    nDDOIO::readData(in, pData->mNeedOM4);
    nDDOIO::readData(in, pData->mNeedOM5);
    nDDOIO::readData(in, pData->mMessage);
    nDDOIO::readData(in, pData->mCondition);
    nDDOIO::readData(in, pData->mLinkActNo);
    nDDOIO::readData(in, pData->mLinkActLv);
    nDDOIO::readData(in, pData->mChangeEquip);
    nDDOIO::readData(in, pData->mIsGriffin);
    pData->mIsNotAvoid = in.readU8() != 0;
    pData->mIsSingle = in.readU8() != 0;
    return true;
}

const MtDTI& cMyRoomActParam::getDTI() const {
    return cMyRoomActParam::DTI;
}

const MtDTI& rMyRoomActParam::getDTI() const {
    return rMyRoomActParam::DTI;
}

MT_CTSTR rMyRoomActParam::getExt() const {
    return "mra";
}

u32 rMyRoomActParam::getDataVersion() const {
    return 14;
}

template cMyRoomActParam* rTbl2<cMyRoomActParam>::getData(unsigned int);

template bool rTbl2<cMyRoomActParam>::load(MtStream&);

template bool rTbl2<cMyRoomActParam>::loadCore(MtDataReader&);

template const cMyRoomActParam* rTbl2<cMyRoomActParam>::getData(unsigned int) const;

template unsigned int rTbl2<cMyRoomActParam>::getDataNum() const;

template rTbl2<cMyRoomActParam>::~rTbl2();

template void rTbl2<cMyRoomActParam>::allocData(unsigned int);

