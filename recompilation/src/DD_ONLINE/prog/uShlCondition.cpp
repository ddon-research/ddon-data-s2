// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlCondition.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nDDOGame.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCondition.h"
#include "../../generated/shared/nSound.constants.h"
#include "uShlBase.h"
#include "uShlFollowMove.h"
#include "uShlStick.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cShlConditionInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlConditionInfo::MyDTI cShlConditionInfo::DTI("cShlConditionInfo", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cShlConditionInfo::MyDTI::newInstance() const {
    return new (16u) cShlConditionInfo;
}

inline void cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::DTI)->memFree(p_addr);
}

inline cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::MyDTI cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::DTI("cShlParamConditionBase", &::cShlParamBase::DTI, 400ul, 0u, 0u);

inline void cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::DTI)->memFree(p_addr);
}

inline cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::MyDTI cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::DTI("cShlParamConditionFollowMove", &::cShlParamFollowMove::DTI, 448ul, 0u, 0u);

inline void cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::DTI)->memFree(p_addr);
}

inline cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::MyDTI cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::DTI("cShlParamConditionStick", &::cShlParamStick::DTI, 416ul, 0u, 0u);

void cShlConditionInfo::operator delete(void* p_addr) {
    cShlConditionInfo::getAllocator()->memFree(p_addr);
}

MtObject* uShlCondition<uShlBase>::MyDTI::newInstance() const {
    return new (16u) ::uShlCondition<uShlBase>;
}

MtObject* uShlCondition<uShlFollowMove>::MyDTI::newInstance() const {
    return new (16u) ::uShlCondition<uShlFollowMove>;
}

MtObject* uShlCondition<uShlStick>::MyDTI::newInstance() const {
    return new (16u) ::uShlCondition<uShlStick>;
}

MtObject* cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::MyDTI::newInstance() const {
    return new (16u) ::cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>;
}

MtObject* cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::MyDTI::newInstance() const {
    return new (16u) ::cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>;
}

MtObject* cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::MyDTI::newInstance() const {
    return new (16u) ::cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>;
}

void uShlCondition<uShlBase>::reCreateInfo() {
    const cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>* pParam = static_cast<const cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>*>(getShlParamBase());
    mInfo.copy(pParam->mInfo);
}

void uShlCondition<uShlFollowMove>::reCreateInfo() {
    const cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>* pParam = static_cast<const cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>*>(getShlParamBase());
    mInfo.copy(pParam->mInfo);
}

void uShlCondition<uShlStick>::reCreateInfo() {
    const cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>* pParam = static_cast<const cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>*>(getShlParamBase());
    mInfo.copy(pParam->mInfo);
}

void cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::createProperty(MtPropertyList& proplist) {
    this->::cShlParamStick::createProperty(proplist);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "isCondition", &this->isCondition, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "isAdd", &this->isAdd, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "goodStatus", &this->goodStatus, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "badStatus", &this->badStatus, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "HumanOriginalStatus", &this->HumanOriginalStatus, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mInfo.mIsSetActiveTime", &this->mInfo.mIsSetActiveTime, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mInfo.mActiveTime", &this->mInfo.mActiveTime, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mInfo.mBoostLv", reinterpret_cast<s32*>(&this->mInfo.mBoostLv), 0u, 0u);
}

const MtDTI& cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::getDTI() const {
    return cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::DTI;
}

MtDTI& cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::getShlDTI() const {
    return ::uShlCondition<uShlStick>::DTI;
}

void cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamBase::copy(pParamBase);
    const cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::ThisClass* pParam = static_cast<const cShlParamCondition<uShlCondition<uShlStick>, cShlParamStick>::ThisClass*>(pParamBase);
    this->::cShlParamStick::stickOption = pParam->::cShlParamStick::stickOption;
    this->isCondition = pParam->isCondition;
    this->isAdd = pParam->isAdd;
    this->goodStatus = pParam->goodStatus;
    this->badStatus = pParam->badStatus;
    this->HumanOriginalStatus = pParam->HumanOriginalStatus;
    this->mInfo.mIsSetActiveTime = pParam->mInfo.mIsSetActiveTime;
    this->mInfo.mActiveTime = pParam->mInfo.mActiveTime;
    this->mInfo.mBoostLv = pParam->mInfo.mBoostLv;
}

void cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::createProperty(MtPropertyList& proplist) {
    this->::cShlParamFollowMove::createProperty(proplist);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "isCondition", &this->isCondition, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "isAdd", &this->isAdd, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "goodStatus", &this->goodStatus, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "badStatus", &this->badStatus, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "HumanOriginalStatus", &this->HumanOriginalStatus, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mInfo.mIsSetActiveTime", &this->mInfo.mIsSetActiveTime, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mInfo.mActiveTime", &this->mInfo.mActiveTime, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mInfo.mBoostLv", reinterpret_cast<s32*>(&this->mInfo.mBoostLv), 0u, 0u);
}

const MtDTI& cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::getDTI() const {
    return cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::DTI;
}

MtDTI& cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::getShlDTI() const {
    return ::uShlCondition<uShlFollowMove>::DTI;
}

void cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamBase::copy(pParamBase);
    const cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::ThisClass* pParam = static_cast<const cShlParamCondition<uShlCondition<uShlFollowMove>, cShlParamFollowMove>::ThisClass*>(pParamBase);
    this->::cShlParamFollowMove::jointNo = pParam->::cShlParamFollowMove::jointNo;
    this->::cShlParamFollowMove::offset.x = pParam->::cShlParamFollowMove::offset.x;
    this->::cShlParamFollowMove::offset.y = pParam->::cShlParamFollowMove::offset.y;
    this->::cShlParamFollowMove::offset.z = pParam->::cShlParamFollowMove::offset.z;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 380) = 0;
    this->::cShlParamFollowMove::isNoConstOwner = pParam->::cShlParamFollowMove::isNoConstOwner;
    this->::cShlParamFollowMove::followLimitId = pParam->::cShlParamFollowMove::followLimitId;
    this->::cShlParamFollowMove::mConstOwnerType = pParam->::cShlParamFollowMove::mConstOwnerType;
    this->isCondition = pParam->isCondition;
    this->isAdd = pParam->isAdd;
    this->goodStatus = pParam->goodStatus;
    this->badStatus = pParam->badStatus;
    this->HumanOriginalStatus = pParam->HumanOriginalStatus;
    this->mInfo.mIsSetActiveTime = pParam->mInfo.mIsSetActiveTime;
    this->mInfo.mActiveTime = pParam->mInfo.mActiveTime;
    this->mInfo.mBoostLv = pParam->mInfo.mBoostLv;
}

void cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::createProperty(MtPropertyList& proplist) {
    this->::cShlParamBase::createProperty(proplist);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "isCondition", &this->isCondition, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "isAdd", &this->isAdd, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "goodStatus", &this->goodStatus, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "badStatus", &this->badStatus, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "HumanOriginalStatus", &this->HumanOriginalStatus, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mInfo.mIsSetActiveTime", &this->mInfo.mIsSetActiveTime, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mInfo.mActiveTime", &this->mInfo.mActiveTime, 0u, 0u);
    proplist << ::MtProperty(static_cast<MtObject*>(this), "mInfo.mBoostLv", reinterpret_cast<s32*>(&this->mInfo.mBoostLv), 0u, 0u);
}

const MtDTI& cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::getDTI() const {
    return cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::DTI;
}

MtDTI& cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::getShlDTI() const {
    return ::uShlCondition<uShlBase>::DTI;
}

void cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamBase::copy(pParamBase);
    const cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::ThisClass* pParam = static_cast<const cShlParamCondition<uShlCondition<uShlBase>, cShlParamBase>::ThisClass*>(pParamBase);
    this->isCondition = pParam->isCondition;
    this->isAdd = pParam->isAdd;
    this->goodStatus = pParam->goodStatus;
    this->badStatus = pParam->badStatus;
    this->HumanOriginalStatus = pParam->HumanOriginalStatus;
    this->mInfo.mIsSetActiveTime = pParam->mInfo.mIsSetActiveTime;
    this->mInfo.mActiveTime = pParam->mInfo.mActiveTime;
    this->mInfo.mBoostLv = pParam->mInfo.mBoostLv;
}

const MtDTI& uShlCondition<uShlStick>::getDTI() const {
    return uShlCondition<uShlStick>::DTI;
}

void uShlCondition<uShlStick>::setup() {
    this->::uShlBase::setup();
}

void uShlCondition<uShlStick>::update() {
    this->::uShlBase::update();
}

const MtDTI& uShlCondition<uShlFollowMove>::getDTI() const {
    return uShlCondition<uShlFollowMove>::DTI;
}

void uShlCondition<uShlFollowMove>::setup() {
    this->::uShlFollowMove::setup();
}

void uShlCondition<uShlFollowMove>::update() {
    this->::uShlBase::update();
}

const MtDTI& uShlCondition<uShlBase>::getDTI() const {
    return uShlCondition<uShlBase>::DTI;
}

void uShlCondition<uShlBase>::setup() {
    this->::uShlBase::setup();
}

void uShlCondition<uShlBase>::update() {
    this->::uShlBase::update();
}

const MtDTI& cShlConditionInfo::getDTI() const {
    return cShlConditionInfo::DTI;
}

