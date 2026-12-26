// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uShlDividedCalled.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamDividedCalled::getDTI() const {
    return cShlParamDividedCalled::DTI;
}

MtDTI& cShlParamDividedCalled::getShlDTI() const {
    return uShlDividedCalled::DTI;
}

void cShlParamDividedCalled::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "shlList", static_cast<MtObject*>(&shlList), 0u, 0u);
}

cShlParamDividedCalled::~cShlParamDividedCalled() {
    for (u32 i = 0; i < shlList.mLength; i++) {
        delete shlList.mpArray[i];
    }
    if (shlList.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(shlList.mpArray));
    }
    shlList.mpArray = nullptr;
    shlList.mBufsiz = 0;
    shlList.mLength = 0;
}

void cShlParamDividedCalled::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    if (shlList.mLength != 0) {
        u32 v0_0 = shlList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (shlList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete shlList.mpArray[i0_3];
                v1_0 = shlList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (shlList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(shlList.mpArray));
    }
    shlList.mpArray = nullptr;
    shlList.mBufsiz = 0;
    shlList.mLength = 0;
    addShlList(static_cast<const cShlParamDividedCalled*>(pParamBase));
}

void cShlParamDividedCalled::addShlList(const cShlParamDividedCalled* pParam) {
    for (u32 i = 0; i < pParam->shlList.length(); i++) {
        cDividedCalledParam* pDest = new (16) cDividedCalledParam;
        cDividedCalledParam* pSrc = static_cast<cDividedCalledParam*>(pParam->shlList[i]);
        *pDest = *pSrc;
        shlList.add(pDest);
    }
}

MtObject* cShlParamDividedCalled::MyDTI::newInstance() const {
    return new (16u) cShlParamDividedCalled;
}

const MtDTI& cShlParamDividedCalled::cDividedCalledParam::getDTI() const {
    return cShlParamDividedCalled::cDividedCalledParam::DTI;
}

void cShlParamDividedCalled::cDividedCalledParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "value", &value, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlNo", &shlNo, 0u, 0u);
}

void cShlParamDividedCalled::cDividedCalledParam::createPropertyTool(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "value", &value, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlNo", &shlNo, 0u, 0u);
}

MtObject* cShlParamDividedCalled::cDividedCalledParam::MyDTI::newInstance() const {
    return new (16u) cShlParamDividedCalled::cDividedCalledParam;
}

const MtDTI& uShlDividedCalled::getDTI() const {
    return uShlDividedCalled::DTI;
}

uShlDividedCalled::~uShlDividedCalled() {
}

void uShlDividedCalled::setup() {
    this->uShlBase::setup();
}

void uShlDividedCalled::updateSub() {
    if (!isEnable()) {
        return;
    }
    if ((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 360)) != 0) {
        const cShlParamBase* v1_0 = getShlParamBase();
        unsigned int i1_3 = 0;
        const cShlParamBase* v2_0;
        for (;;) {
            cShlParamDividedCalled::cDividedCalledParam* pData = reinterpret_cast<cShlParamDividedCalled::cDividedCalledParam*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v1_0) + 376)) + (static_cast<unsigned long>(i1_3) * 8)) + 0));
            if (pData == nullptr) {
                v2_0 = v1_0;
            } else {
                if (pData->value != mDivideValue) {
                    v2_0 = v1_0;
                } else {
                    createNextShl(static_cast<u32>(pData->shlNo), 0u, false);
                    v2_0 = getShlParamBase();
                }
            }
            if ((i1_3 + 1u) < (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(v2_0) + 360))) {
                v1_0 = v2_0;
                i1_3 += 1u;
            } else {
                break;
            }
        }
    }
    requestKill();
}

MtObject* uShlDividedCalled::MyDTI::newInstance() const {
    return new (16u) uShlDividedCalled;
}

inline uShlDividedCalled::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlDividedCalled::MyDTI uShlDividedCalled::DTI("uShlDividedCalled", &::uShlBase::DTI, 10944ul, 0u, 0u);

inline cShlParamDividedCalled::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamDividedCalled::MyDTI cShlParamDividedCalled::DTI("cShlParamDividedCalled", &::cShlParamBase::DTI, 384ul, 0u, 0u);

inline cShlParamDividedCalled::cDividedCalledParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamDividedCalled::cDividedCalledParam::MyDTI cShlParamDividedCalled::cDividedCalledParam::DTI("cShlParamDividedCalled::cDividedCalledParam", &::MtObject::DTI, 16ul, 0u, 0u);

