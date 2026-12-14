// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uShlAlchemCol.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cComponentManager.h"
#include "cEfcHandle.h"
#include "cpJob09.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlAlchemyTrap.h"
#include "uShlBase.h"
#include "uShlEnchant.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void* cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::DTI)->memAlloc(sz, align, cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::DTI.getID());
}

inline void cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::DTI)->memFree(p_addr);
}

inline cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::DTI("cShlParamAlchemColBase", &::cShlParamBase::DTI, 368ul, 0u, 0u);

MtObject* cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>;
}

inline void* cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::DTI)->memAlloc(sz, align, cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::DTI.getID());
}

inline void cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::DTI)->memFree(p_addr);
}

inline cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::MyDTI cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::DTI("cShlParamAlchemColEnchant", &::cShlParamEnchant::DTI, 480ul, 0u, 0u);

MtObject* cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>;
}

inline void* cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::DTI)->memAlloc(sz, align, cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::DTI.getID());
}

inline void cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::DTI)->memFree(p_addr);
}

inline cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::MyDTI cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::DTI("cShlParamAlchemColTrapAttack", &::cShlParamAlchemyTrapAttack::DTI, 368ul, 0u, 0u);

MtObject* cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>;
}

const MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::getDTI() const {
    return cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::DTI;
}

MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::getShlDTI() const {
    return ::uShlAlchemCol<uShlBase>::DTI;
}

void cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamBase::copy(pParamBase);
    const cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::ThisClass* pParam = static_cast<const cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::ThisClass*>(pParamBase);
    this->mFlgUseAreaEffect = pParam->mFlgUseAreaEffect;
    this->mAreaEffectTime = pParam->mAreaEffectTime;
    this->mAttackShlNo = pParam->mAttackShlNo;
    this->mAlchemyShlOption = pParam->mAlchemyShlOption;
}

void cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::createProperty(MtPropertyList& s) {
    this->::cShlParamBase::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAttackShlNo", &this->mAttackShlNo, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAlchemyShlOption", &this->mAlchemyShlOption, 0u, 0u);
}

void cShlParamAlchemCol<uShlAlchemCol<uShlBase>, cShlParamBase>::createPropertyEffect(MtPropertyList& s) {
    this->::cShlParamBase::createPropertyEffect(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgUseAreaEffect", &this->mFlgUseAreaEffect, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAreaEffectTime", &this->mAreaEffectTime, 0u, 0u);
}

const MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::getDTI() const {
    return cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::DTI;
}

MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::getShlDTI() const {
    return ::uShlAlchemCol<uShlEnchant>::DTI;
}

void cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::createProperty(MtPropertyList& s) {
    this->::cShlParamEnchant::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAttackShlNo", &this->mAttackShlNo, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAlchemyShlOption", &this->mAlchemyShlOption, 0u, 0u);
}

void cShlParamAlchemCol<uShlAlchemCol<uShlEnchant>, cShlParamEnchant>::createPropertyEffect(MtPropertyList& s) {
    this->::cShlParamBase::createPropertyEffect(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgUseAreaEffect", &this->mFlgUseAreaEffect, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAreaEffectTime", &this->mAreaEffectTime, 0u, 0u);
}

const MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::getDTI() const {
    return cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::DTI;
}

MtDTI& cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::getShlDTI() const {
    return ::uShlAlchemCol<uShlAlchemyTrapAttack>::DTI;
}

void cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::copy(const cShlParamBase* pParamBase) {
    this->::cShlParamBase::copy(pParamBase);
    const cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::ThisClass* pParam = static_cast<const cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::ThisClass*>(pParamBase);
    this->mFlgUseAreaEffect = pParam->mFlgUseAreaEffect;
    this->mAreaEffectTime = pParam->mAreaEffectTime;
    this->mAttackShlNo = pParam->mAttackShlNo;
    this->mAlchemyShlOption = pParam->mAlchemyShlOption;
}

void cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::createProperty(MtPropertyList& s) {
    this->::cShlParamAlchemyTrapAttack::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAttackShlNo", &this->mAttackShlNo, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAlchemyShlOption", &this->mAlchemyShlOption, 0u, 0u);
}

void cShlParamAlchemCol<uShlAlchemCol<uShlAlchemyTrapAttack>, cShlParamAlchemyTrapAttack>::createPropertyEffect(MtPropertyList& s) {
    this->::cShlParamBase::createPropertyEffect(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgUseAreaEffect", &this->mFlgUseAreaEffect, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAreaEffectTime", &this->mAreaEffectTime, 0u, 0u);
}

const MtDTI& uShlAlchemCol<uShlAlchemyTrapAttack>::getDTI() const {
    return uShlAlchemCol<uShlAlchemyTrapAttack>::DTI;
}

uShlAlchemCol<uShlAlchemyTrapAttack>::~uShlAlchemCol() {
}

void uShlAlchemCol<uShlAlchemyTrapAttack>::updateSub() {
    this->::uShlBase::updateSub();
}

void uShlAlchemCol<uShlAlchemyTrapAttack>::kill() {
    if (this->mpEfcAreaHandle != nullptr) {
        static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcAreaHandle, 1u);
        this->mpEfcAreaHandle = nullptr;
    }
    this->::uShlBase::kill();
}

void uShlAlchemCol<uShlAlchemyTrapAttack>::updateEfcHandle() {
    // Approximate from the ELF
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

const MtDTI& uShlAlchemCol<uShlBase>::getDTI() const {
    return uShlAlchemCol<uShlBase>::DTI;
}

uShlAlchemCol<uShlBase>::~uShlAlchemCol() {
}

void uShlAlchemCol<uShlBase>::updateSub() {
    this->::uShlBase::updateSub();
}

void uShlAlchemCol<uShlBase>::kill() {
    if (this->mpEfcAreaHandle != nullptr) {
        static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcAreaHandle, 1u);
        this->mpEfcAreaHandle = nullptr;
    }
    this->::uShlBase::kill();
}

void uShlAlchemCol<uShlBase>::updateEfcHandle() {
    // Approximate from the ELF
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

const MtDTI& uShlAlchemCol<uShlEnchant>::getDTI() const {
    return uShlAlchemCol<uShlEnchant>::DTI;
}

uShlAlchemCol<uShlEnchant>::~uShlAlchemCol() {
}

void uShlAlchemCol<uShlEnchant>::updateSub() {
    this->::uShlBase::updateSub();
}

void uShlAlchemCol<uShlEnchant>::kill() {
    if (this->mpEfcAreaHandle != nullptr) {
        static_cast<sEffectExt*>(::sEffect::getInstance())->::sEffectExt::endEffect(this->mpEfcAreaHandle, 1u);
        this->mpEfcAreaHandle = nullptr;
    }
    this->::uShlBase::kill();
}

void uShlAlchemCol<uShlEnchant>::updateEfcHandle() {
    // Approximate from the ELF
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

