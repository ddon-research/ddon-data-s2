// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlAlchemCol.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cComponentManager.h"
#include "cEfcHandle.h"
#include "cpComponent.h"
#include "cpJob09.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlAlchemyTrap.h"
#include "uShlBase.h"
#include "uShlEnchant.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::DTI)->memFree(p_addr);
}

inline cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::DTI("cShlParamAlchemColBase", &::cShlParamBase::DTI, 368ul, 0u, 0u);

inline void cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::DTI)->memFree(p_addr);
}

inline cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::MyDTI cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::DTI("cShlParamAlchemColEnchant", &::cShlParamEnchant::DTI, 480ul, 0u, 0u);

inline void cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::DTI)->memFree(p_addr);
}

inline cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::MyDTI cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::DTI("cShlParamAlchemColTrapAttack", &::cShlParamAlchemyTrapAttack::DTI, 368ul, 0u, 0u);

MtObject* uShlAlchemCol<uShlBase>::MyDTI::newInstance() const {
    return new (16u) ::uShlAlchemCol<uShlBase>;
}

MtObject* cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI::newInstance() const {
    return new (16u) ::cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>;
}

MtObject* uShlAlchemCol<uShlEnchant>::MyDTI::newInstance() const {
    return new (16u) ::uShlAlchemCol<uShlEnchant>;
}

MtObject* cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::MyDTI::newInstance() const {
    return new (16u) ::cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>;
}

MtObject* uShlAlchemCol<uShlAlchemyTrapAttack>::MyDTI::newInstance() const {
    return new (16u) ::uShlAlchemCol<uShlAlchemyTrapAttack>;
}

MtObject* cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::MyDTI::newInstance() const {
    return new (16u) ::cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>;
}

void cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::createProperty(MtPropertyList& s) {
    this->::cShlParamAlchemyTrapAttack::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAttackShlNo", &this->mAttackShlNo, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAlchemyShlOption", &this->mAlchemyShlOption, 0u, 0u);
}

const MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::getDTI() const {
    return cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::DTI;
}

MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::getShlDTI() const {
    return ::uShlAlchemCol<uShlAlchemyTrapAttack>::DTI;
}

void cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::createPropertyEffect(MtPropertyList& s) {
    this->::cShlParamBase::createPropertyEffect(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgUseAreaEffect", &this->mFlgUseAreaEffect, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAreaEffectTime", &this->mAreaEffectTime, 0u, 0u);
}

void cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamBase::copy(pParamBase);
    const cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::ThisClass* pParam = static_cast<const cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::ThisClass*>(pParamBase);
    this->mFlgUseAreaEffect = pParam->mFlgUseAreaEffect;
    this->mAreaEffectTime = pParam->mAreaEffectTime;
    this->mAttackShlNo = pParam->mAttackShlNo;
    this->mAlchemyShlOption = pParam->mAlchemyShlOption;
}

const MtDTI& uShlAlchemCol<uShlAlchemyTrapAttack>::getDTI() const {
    return uShlAlchemCol<uShlAlchemyTrapAttack>::DTI;
}

void uShlAlchemCol<uShlAlchemyTrapAttack>::setup() {
    uShlAlchemyTrapAttack::setup();
    const cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>* pParam = static_cast<const cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>*>(getShlParamBase());
    if (pParam != nullptr && pParam->mFlgUseAreaEffect && mpOwner->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpOwner);
        if (pHuman != nullptr && pHuman->getJob() == nHuman::JOB_ID_09 && pHuman->mpJob09 != nullptr) {
            mpEfcAreaHandle = pHuman->mpJob09->requestAreaEffect(pParam->mAreaEffectTime, this);
        }
    }
}

void uShlAlchemCol<uShlAlchemyTrapAttack>::kill() {
    if (this->mpEfcAreaHandle != nullptr) {
        static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcAreaHandle, 1u);
        this->mpEfcAreaHandle = nullptr;
    }
    this->::uShlBase::kill();
}

void uShlAlchemCol<uShlAlchemyTrapAttack>::updateEfcHandle() {
    this->::uShlBase::updateEfcHandle();
    if (this->mpEfcAreaHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::isInvalidHandle(this->mpEfcAreaHandle)) {
        return;
    }
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this->mpEfcAreaHandle) + 96) = 0;
    this->mpEfcAreaHandle = nullptr;
}

void uShlAlchemCol<uShlAlchemyTrapAttack>::callbackAttack(cHitInfo* pHitInfo) {
    this->::uShlBase::callbackAttack(pHitInfo);
    if (this->::uShlBase::mpOwner != nullptr) {
        cpComponent* t0 = this->::uShlBase::mpOwner->mComponentMgr.::cComponentManager::find(::cpJob09::DTI, true);
        if (t0 != nullptr) {
            static_cast<cpJob09*>(t0)->::cpJob09::callbackAttackSubShellCommon(pHitInfo);
        }
    }
    const cShlParamBase* t1 = this->::uShlBase::getShlParamBase();
    if (t1 == nullptr) {
        return;
    }
    const cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>* pParam = static_cast<const cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>*>(t1);
    if (pParam->mAttackShlNo > -1) {
        uShlBase* pShl = this->::uShlBase::createNextShl(static_cast<u32>(pParam->mAttackShlNo), 0u, true);
        if (pShl != nullptr) {
            if ((pParam->mAlchemyShlOption & 1u) != 0) {
                pShl->setParent(static_cast<uCoord*>(pHitInfo->mpDfdModel), -1);
            }
        }
    }
}

void uShlAlchemCol<uShlAlchemyTrapAttack>::updateSub() {
    this->::uShlBase::updateSub();
}

void cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::createProperty(MtPropertyList& s) {
    this->::cShlParamEnchant::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAttackShlNo", &this->mAttackShlNo, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAlchemyShlOption", &this->mAlchemyShlOption, 0u, 0u);
}

const MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::getDTI() const {
    return cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::DTI;
}

MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::getShlDTI() const {
    return ::uShlAlchemCol<uShlEnchant>::DTI;
}

void cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::createPropertyEffect(MtPropertyList& s) {
    this->::cShlParamBase::createPropertyEffect(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgUseAreaEffect", &this->mFlgUseAreaEffect, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAreaEffectTime", &this->mAreaEffectTime, 0u, 0u);
}

void cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::copy(const cShlParamBase* pParamBase) {
    cShlParamEnchant::copy(pParamBase);
    const ThisClass* pParam = static_cast<const ThisClass*>(pParamBase);
    mFlgUseAreaEffect = pParam->mFlgUseAreaEffect;
    mAreaEffectTime = pParam->mAreaEffectTime;
    mAttackShlNo = pParam->mAttackShlNo;
    mAlchemyShlOption = pParam->mAlchemyShlOption;
}

const MtDTI& uShlAlchemCol<uShlEnchant>::getDTI() const {
    return uShlAlchemCol<uShlEnchant>::DTI;
}

void uShlAlchemCol<uShlEnchant>::setup() {
    uShlEnchant::setup();
    const cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>* pParam = static_cast<const cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>*>(getShlParamBase());
    if (pParam != nullptr && pParam->mFlgUseAreaEffect && mpOwner->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpOwner);
        if (pHuman != nullptr && pHuman->getJob() == nHuman::JOB_ID_09 && pHuman->mpJob09 != nullptr) {
            mpEfcAreaHandle = pHuman->mpJob09->requestAreaEffect(pParam->mAreaEffectTime, this);
        }
    }
}

void uShlAlchemCol<uShlEnchant>::kill() {
    if (this->mpEfcAreaHandle != nullptr) {
        static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcAreaHandle, 1u);
        this->mpEfcAreaHandle = nullptr;
    }
    this->::uShlBase::kill();
}

void uShlAlchemCol<uShlEnchant>::updateEfcHandle() {
    this->::uShlBase::updateEfcHandle();
    if (this->mpEfcAreaHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::isInvalidHandle(this->mpEfcAreaHandle)) {
        return;
    }
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this->mpEfcAreaHandle) + 96) = 0;
    this->mpEfcAreaHandle = nullptr;
}

void uShlAlchemCol<uShlEnchant>::callbackAttack(cHitInfo* pHitInfo) {
    this->::uShlBase::callbackAttack(pHitInfo);
    if (this->::uShlBase::mpOwner != nullptr) {
        cpComponent* t0 = this->::uShlBase::mpOwner->mComponentMgr.::cComponentManager::find(::cpJob09::DTI, true);
        if (t0 != nullptr) {
            static_cast<cpJob09*>(t0)->::cpJob09::callbackAttackSubShellCommon(pHitInfo);
        }
    }
    const cShlParamBase* t1 = this->::uShlBase::getShlParamBase();
    if (t1 == nullptr) {
        return;
    }
    const cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>* pParam = static_cast<const cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>*>(t1);
    if (pParam->mAttackShlNo > -1) {
        uShlBase* pShl = this->::uShlBase::createNextShl(static_cast<u32>(pParam->mAttackShlNo), 0u, true);
        if (pShl != nullptr) {
            if ((pParam->mAlchemyShlOption & 1u) != 0) {
                pShl->setParent(static_cast<uCoord*>(pHitInfo->mpDfdModel), -1);
            }
        }
    }
}

void uShlAlchemCol<uShlEnchant>::updateSub() {
    this->::uShlBase::updateSub();
}

void cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::createProperty(MtPropertyList& s) {
    this->::cShlParamBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAttackShlNo", &this->mAttackShlNo, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAlchemyShlOption", &this->mAlchemyShlOption, 0u, 0u);
}

const MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::getDTI() const {
    return cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::DTI;
}

MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::getShlDTI() const {
    return ::uShlAlchemCol<uShlBase>::DTI;
}

void cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::createPropertyEffect(MtPropertyList& s) {
    this->::cShlParamBase::createPropertyEffect(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgUseAreaEffect", &this->mFlgUseAreaEffect, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAreaEffectTime", &this->mAreaEffectTime, 0u, 0u);
}

void cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamBase::copy(pParamBase);
    const cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::ThisClass* pParam = static_cast<const cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::ThisClass*>(pParamBase);
    this->mFlgUseAreaEffect = pParam->mFlgUseAreaEffect;
    this->mAreaEffectTime = pParam->mAreaEffectTime;
    this->mAttackShlNo = pParam->mAttackShlNo;
    this->mAlchemyShlOption = pParam->mAlchemyShlOption;
}

const MtDTI& uShlAlchemCol<uShlBase>::getDTI() const {
    return uShlAlchemCol<uShlBase>::DTI;
}

void uShlAlchemCol<uShlBase>::setup() {
    uShlBase::setup();
    const cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>* pParam = static_cast<const cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>*>(getShlParamBase());
    if (pParam != nullptr && pParam->mFlgUseAreaEffect && mpOwner->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpOwner);
        if (pHuman != nullptr && pHuman->getJob() == nHuman::JOB_ID_09 && pHuman->mpJob09 != nullptr) {
            mpEfcAreaHandle = pHuman->mpJob09->requestAreaEffect(pParam->mAreaEffectTime, this);
        }
    }
}

void uShlAlchemCol<uShlBase>::kill() {
    if (this->mpEfcAreaHandle != nullptr) {
        static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcAreaHandle, 1u);
        this->mpEfcAreaHandle = nullptr;
    }
    this->::uShlBase::kill();
}

void uShlAlchemCol<uShlBase>::updateEfcHandle() {
    this->::uShlBase::updateEfcHandle();
    if (this->mpEfcAreaHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::isInvalidHandle(this->mpEfcAreaHandle)) {
        return;
    }
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this->mpEfcAreaHandle) + 96) = 0;
    this->mpEfcAreaHandle = nullptr;
}

void uShlAlchemCol<uShlBase>::callbackAttack(cHitInfo* pHitInfo) {
    this->::uShlBase::callbackAttack(pHitInfo);
    if (this->::uShlBase::mpOwner != nullptr) {
        cpComponent* t0 = this->::uShlBase::mpOwner->mComponentMgr.::cComponentManager::find(::cpJob09::DTI, true);
        if (t0 != nullptr) {
            static_cast<cpJob09*>(t0)->::cpJob09::callbackAttackSubShellCommon(pHitInfo);
        }
    }
    const cShlParamBase* t1 = this->::uShlBase::getShlParamBase();
    if (t1 == nullptr) {
        return;
    }
    const cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>* pParam = static_cast<const cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>*>(t1);
    if (pParam->mAttackShlNo > -1) {
        uShlBase* pShl = this->::uShlBase::createNextShl(static_cast<u32>(pParam->mAttackShlNo), 0u, true);
        if (pShl != nullptr) {
            if ((pParam->mAlchemyShlOption & 1u) != 0) {
                pShl->setParent(static_cast<uCoord*>(pHitInfo->mpDfdModel), -1);
            }
        }
    }
}

void uShlAlchemCol<uShlBase>::updateSub() {
    this->::uShlBase::updateSub();
}

