// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlIntervalHit.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cResource.h"
#include "cpObjCollision.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rObjCollision.h"
#include "../../XFramework/sMain.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlStick.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::DTI)->memFree(p_addr);
}

inline cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::MyDTI cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::DTI("cShlParamIntervalHitBase", &::cShlParamBase::DTI, 416ul, 0u, 0u);

inline void cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::DTI)->memFree(p_addr);
}

inline cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::MyDTI cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::DTI("cShlParamIntervalHitStick", &::cShlParamStick::DTI, 416ul, 0u, 0u);

MtObject* cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::MyDTI::newInstance() const {
    return new (16u) ::cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>;
}

MtObject* cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::MyDTI::newInstance() const {
    return new (16u) ::cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>;
}

void cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::createProperty(MtPropertyList& proplist) {
    this->::cShlParamStick::createProperty(proplist);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mHitInterVal", reinterpret_cast<s32*>(&this->mHitInterVal), 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mSeNo", &this->mSeNo, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mEfNo", &this->mEfNo, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mColNo", &this->mColNo, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mIsUseRandamInterVal", &this->mIsUseRandamInterVal, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[0]", &this->mRandamInterVal.elems[0], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[1]", &this->mRandamInterVal.elems[1], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[2]", &this->mRandamInterVal.elems[2], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[3]", &this->mRandamInterVal.elems[3], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[4]", &this->mRandamInterVal.elems[4], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[5]", &this->mRandamInterVal.elems[5], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[6]", &this->mRandamInterVal.elems[6], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[7]", &this->mRandamInterVal.elems[7], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[8]", &this->mRandamInterVal.elems[8], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[9]", &this->mRandamInterVal.elems[9], 0u, 0u);
}

const MtDTI& cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::getDTI() const {
    return cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::DTI;
}

MtDTI& cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::getShlDTI() const {
    return ::uShlIntervalHit<uShlStick>::DTI;
}

void cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamBase::copy(pParamBase);
    const cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::ThisClass* pParam = static_cast<const cShlParamIntervalHit<uShlIntervalHit<uShlStick>, cShlParamStick>::ThisClass*>(pParamBase);
    this->::cShlParamStick::stickOption = pParam->::cShlParamStick::stickOption;
    this->mHitInterVal = pParam->mHitInterVal;
    this->mSeNo = pParam->mSeNo;
    this->mEfNo = pParam->mEfNo;
    this->mColNo = pParam->mColNo;
    this->mIsUseRandamInterVal = pParam->mIsUseRandamInterVal;
    this->mRandamInterVal.elems[0] = pParam->mRandamInterVal.elems[0];
    this->mRandamInterVal.elems[1] = pParam->mRandamInterVal.elems[1];
    this->mRandamInterVal.elems[2] = pParam->mRandamInterVal.elems[2];
    this->mRandamInterVal.elems[3] = pParam->mRandamInterVal.elems[3];
    this->mRandamInterVal.elems[4] = pParam->mRandamInterVal.elems[4];
    this->mRandamInterVal.elems[5] = pParam->mRandamInterVal.elems[5];
    this->mRandamInterVal.elems[6] = pParam->mRandamInterVal.elems[6];
    this->mRandamInterVal.elems[7] = pParam->mRandamInterVal.elems[7];
    this->mRandamInterVal.elems[8] = pParam->mRandamInterVal.elems[8];
    this->mRandamInterVal.elems[9] = pParam->mRandamInterVal.elems[9];
}

void cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::createProperty(MtPropertyList& proplist) {
    this->::cShlParamBase::createProperty(proplist);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mHitInterVal", reinterpret_cast<s32*>(&this->mHitInterVal), 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mSeNo", &this->mSeNo, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mEfNo", &this->mEfNo, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mColNo", &this->mColNo, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mIsUseRandamInterVal", &this->mIsUseRandamInterVal, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[0]", &this->mRandamInterVal.elems[0], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[1]", &this->mRandamInterVal.elems[1], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[2]", &this->mRandamInterVal.elems[2], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[3]", &this->mRandamInterVal.elems[3], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[4]", &this->mRandamInterVal.elems[4], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[5]", &this->mRandamInterVal.elems[5], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[6]", &this->mRandamInterVal.elems[6], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[7]", &this->mRandamInterVal.elems[7], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[8]", &this->mRandamInterVal.elems[8], 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mRandamInterVal[9]", &this->mRandamInterVal.elems[9], 0u, 0u);
}

const MtDTI& cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::getDTI() const {
    return cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::DTI;
}

MtDTI& cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::getShlDTI() const {
    return ::uShlIntervalHit<uShlBase>::DTI;
}

void cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamBase::copy(pParamBase);
    const cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::ThisClass* pParam = static_cast<const cShlParamIntervalHit<uShlIntervalHit<uShlBase>, cShlParamBase>::ThisClass*>(pParamBase);
    this->mHitInterVal = pParam->mHitInterVal;
    this->mSeNo = pParam->mSeNo;
    this->mEfNo = pParam->mEfNo;
    this->mColNo = pParam->mColNo;
    this->mIsUseRandamInterVal = pParam->mIsUseRandamInterVal;
    this->mRandamInterVal.elems[0] = pParam->mRandamInterVal.elems[0];
    this->mRandamInterVal.elems[1] = pParam->mRandamInterVal.elems[1];
    this->mRandamInterVal.elems[2] = pParam->mRandamInterVal.elems[2];
    this->mRandamInterVal.elems[3] = pParam->mRandamInterVal.elems[3];
    this->mRandamInterVal.elems[4] = pParam->mRandamInterVal.elems[4];
    this->mRandamInterVal.elems[5] = pParam->mRandamInterVal.elems[5];
    this->mRandamInterVal.elems[6] = pParam->mRandamInterVal.elems[6];
    this->mRandamInterVal.elems[7] = pParam->mRandamInterVal.elems[7];
    this->mRandamInterVal.elems[8] = pParam->mRandamInterVal.elems[8];
    this->mRandamInterVal.elems[9] = pParam->mRandamInterVal.elems[9];
}

template const MtDTI& uShlIntervalHit<uShlStick>::getDTI() const;

template const MtDTI& uShlIntervalHit<uShlBase>::getDTI() const;

template <typename ParentClass>
void uShlIntervalHit<ParentClass>::kill() {
    ParentClass::kill();
    mpIntervalAtkNode = nullptr;
}

template void uShlIntervalHit<uShlStick>::kill();

template void uShlIntervalHit<uShlBase>::kill();

template <typename ParentClass>
void uShlIntervalHit<ParentClass>::setup() {
    ParentClass::setup();
    mpIntervalAtkNode = nullptr;
    mIntervalTimer = 0.0f;
    mHitingTimer = 0.0f;
    mIsCreatedCol = false;
    mIsOnce = false;
    mCounter = 0;
}

template void uShlIntervalHit<uShlStick>::setup();

template void uShlIntervalHit<uShlBase>::setup();

template uShlIntervalHit<uShlStick>::~uShlIntervalHit();

template uShlIntervalHit<uShlBase>::~uShlIntervalHit();

template <typename ParentClass>
MtObject* uShlIntervalHit<ParentClass>::MyDTI::newInstance() const {
    return new (16u) ::uShlIntervalHit<ParentClass>;
}

template MtObject* uShlIntervalHit<uShlBase>::MyDTI::newInstance() const;

template MtObject* uShlIntervalHit<uShlStick>::MyDTI::newInstance() const;

