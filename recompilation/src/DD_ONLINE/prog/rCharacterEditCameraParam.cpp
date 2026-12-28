// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "rCharacterEditCameraParam.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTbl2.h"
#include "uCharacterEdit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cCharacterEditCameraParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCharacterEditCameraParam::MyDTI cCharacterEditCameraParam::DTI("cCharacterEditCameraParam", &::MtObject::DTI, 208ul, 0u, 0u);

inline cCharacterEditCameraParam::cCameraParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCharacterEditCameraParam::cCameraParam::MyDTI cCharacterEditCameraParam::cCameraParam::DTI("cCharacterEditCameraParam::cCameraParam", &::MtObject::DTI, 64ul, 0u, 0u);

inline rCharacterEditCameraParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCharacterEditCameraParam::MyDTI rCharacterEditCameraParam::DTI("rCharacterEditCameraParam", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* cCharacterEditCameraParam::MyDTI::newInstance() const {
    return new (16u) cCharacterEditCameraParam;
}

MtObject* cCharacterEditCameraParam::cCameraParam::MyDTI::newInstance() const {
    return new (16u) cCharacterEditCameraParam::cCameraParam;
}

MtObject* rCharacterEditCameraParam::MyDTI::newInstance() const {
    return new (16u) rCharacterEditCameraParam;
}

bool rCharacterEditCameraParam::loadData(MtDataReader& r, cCharacterEditCameraParam* pData) {
    nDDOIO::readData(r, pData->mName);
    nDDOIO::readData(r, pData->mUseFarParam);
    nDDOIO::readData(r, pData->mNearFarParcent);
    nDDOIO::readData(r, pData->mDefaultLength);
    pData->mLimitRotateX.load(r);
    pData->mLimitRotateY.load(r);
    pData->mLimitLength.load(r);
    nDDOIO::readClass(r, pData->mNear);
    nDDOIO::readClass(r, pData->mFar);
    return true;
}

const MtDTI& rCharacterEditCameraParam::getDTI() const {
    return rCharacterEditCameraParam::DTI;
}

MT_CTSTR rCharacterEditCameraParam::getExt() const {
    return "cecp";
}

u32 rCharacterEditCameraParam::getDataVersion() const {
    return 4;
}

const MtDTI& cCharacterEditCameraParam::getDTI() const {
    return cCharacterEditCameraParam::DTI;
}

void cCharacterEditCameraParam::cCameraParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAttachJoint", &mAttachJoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraOffset", &mCameraOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetOffset", &mTargetOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGlobalOffset", &mGlobalOffset, 0u, 0u);
}

const MtDTI& cCharacterEditCameraParam::cCameraParam::getDTI() const {
    return cCharacterEditCameraParam::cCameraParam::DTI;
}

template cCharacterEditCameraParam* rTbl2<cCharacterEditCameraParam>::getData(unsigned int);

template bool rTbl2<cCharacterEditCameraParam>::load(MtStream&);

template bool rTbl2<cCharacterEditCameraParam>::loadCore(MtDataReader&);

template const cCharacterEditCameraParam* rTbl2<cCharacterEditCameraParam>::getData(unsigned int) const;

template unsigned int rTbl2<cCharacterEditCameraParam>::getDataNum() const;

template rTbl2<cCharacterEditCameraParam>::~rTbl2();

