// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpShlSelector.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cpComponent.h"
#include "cpShlBase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uShlComponentCtrl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamCompList::getDTI() const {
    return cShlParamCompList::DTI;
}

const MtDTI& cShlParamCompList::getComponentDTI() const {
    return cpShlList::DTI;
}

cShlParamCompList::~cShlParamCompList() {
    if (mShlComponent.mLength != 0) {
        u32 v0_0 = mShlComponent.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mShlComponent.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mShlComponent.mpArray[i0_3];
                v1_0 = mShlComponent.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mShlComponent.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mShlComponent.mpArray));
    }
    mShlComponent.mpArray = nullptr;
    mShlComponent.mBufsiz = 0;
    mShlComponent.mLength = 0;
}

void cShlParamCompList::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mShlComponent", static_cast<MtObject*>(&mShlComponent), 0u, 0u);
}

void cShlParamCompList::copy(const cShlParamComponent* pParamBase) {
    cShlParamComponent::copy(pParamBase);
    const cShlParamCompList* pParam = static_cast<const cShlParamCompList*>(pParamBase);
    mShlComponent.deleteAll(true);
    for (u32 i = 0; i < pParam->mShlComponent.length(); i++) {
        cShlParamComponent* pComp = pParam->mShlComponent[i];
        cShlParamComponent* pDest = static_cast<cShlParamComponent*>(pComp->getDTI().newInstance());
        pDest->copy(pComp);
        mShlComponent.add(pDest);
    }
}

MtObject* cShlParamCompList::MyDTI::newInstance() const {
    return new (16u) cShlParamCompList;
}

const MtDTI& cShlParamCompSelector::getDTI() const {
    return cShlParamCompSelector::DTI;
}

void cShlParamCompSelector::operator delete(void* p_addr) {
    cShlParamCompSelector::getAllocator()->memFree(p_addr);
}

const MtDTI& cShlParamCompSelector::getComponentDTI() const {
    return cpShlSelector::DTI;
}

cShlParamCompSelector::~cShlParamCompSelector() {
    if (mShlComponent.mLength != 0) {
        u32 v0_0 = mShlComponent.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mShlComponent.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mShlComponent.mpArray[i0_3];
                v1_0 = mShlComponent.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mShlComponent.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mShlComponent.mpArray));
    }
    mShlComponent.mpArray = nullptr;
    mShlComponent.mBufsiz = 0;
    mShlComponent.mLength = 0;
}

void cShlParamCompSelector::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mShlComponent", static_cast<MtObject*>(&mShlComponent), 0u, 0u);
}

void cShlParamCompSelector::copy(const cShlParamComponent* pParamBase) {
    cShlParamComponent::copy(pParamBase);
    const cShlParamCompSelector* pParam = static_cast<const cShlParamCompSelector*>(pParamBase);
    mShlComponent.deleteAll(true);
    for (u32 i = 0; i < pParam->mShlComponent.length(); i++) {
        cShlParamComponent* pComp = pParam->mShlComponent[i];
        cShlParamComponent* pDest = static_cast<cShlParamComponent*>(pComp->getDTI().newInstance());
        pDest->copy(pComp);
        mShlComponent.add(pDest);
    }
}

MtObject* cShlParamCompSelector::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cpShlList::getDTI() const {
    return cpShlList::DTI;
}

void cpShlList::initSub() {
    cpShlBase::initSub();
    cShlParamCompList* pParam = static_cast<cShlParamCompList*>(mpParam);
    for (u32 i = 0; i < pParam->mShlComponent.length(); i++) {
        cShlParamComponent* pCompParam = pParam->mShlComponent[i];
        cpShlBase* pComp = static_cast<cpShlBase*>(pCompParam->getComponentDTI().newInstance());
        pComp->setOwner(getOwner());
        pComp->setParam(pCompParam);
        pComp->initSub();
        static_cast<uShlComponentCtrl*>(getOwner())->mShlComponent.add(pComp);
    }
}

MtObject* cpShlList::MyDTI::newInstance() const {
    return new (16u) cpShlList;
}

const MtDTI& cpShlSelector::getDTI() const {
    return cpShlSelector::DTI;
}

void cpShlSelector::initSub() {
    cpShlBase::initSub();
    cShlParamCompSelector* pParam = static_cast<cShlParamCompSelector*>(mpParam);
    const u32 index = getSelectedIndex();
    if (pParam->mShlComponent.length() <= index) {
        return;
    }
    cShlParamComponent* pCompParam = pParam->mShlComponent[index];
    cpShlBase* pComp = static_cast<cpShlBase*>(pCompParam->getComponentDTI().newInstance());
    pComp->setOwner(getOwner());
    pComp->setParam(pCompParam);
    pComp->initSub();
    static_cast<uShlComponentCtrl*>(getOwner())->mShlComponent.add(pComp);
}

u32 cpShlSelector::getSelectedIndex() const {
    return 0;
}

MtObject* cpShlSelector::MyDTI::newInstance() const {
    return new (16u) cpShlSelector;
}

inline cpShlSelector::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpShlSelector::MyDTI cpShlSelector::DTI("cpShlSelector", &::cpShlBase::DTI, 88ul, 0u, 0u);

inline cpShlList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpShlList::MyDTI cpShlList::DTI("cpShlList", &::cpShlBase::DTI, 88ul, 0u, 0u);

inline cShlParamCompSelector::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCompSelector::MyDTI cShlParamCompSelector::DTI("cShlParamCompSelector", &::cShlParamComponent::DTI, 40ul, 0u, 1u);

inline cShlParamCompList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamCompList::MyDTI cShlParamCompList::DTI("cShlParamCompList", &::cShlParamComponent::DTI, 40ul, 0u, 0u);

template MtTypedArray<cShlParamComponent>::~MtTypedArray();

