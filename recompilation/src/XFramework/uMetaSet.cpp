// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uMetaSet.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "cUnit.h"
#include "rMetaSet.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uMetaSet::usage() {
}

const MtDTI& uMetaSet::getDTI() const {
    return uMetaSet::DTI;
}

uMetaSet::~uMetaSet() {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    deleteNoUnitObject();
}

void uMetaSet::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uMetaSet::getResource), reinterpret_cast<MT_MFUNC>(&::uMetaSet::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* uMetaSet::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uMetaSet::move() {
    DDON_STUB("uMetaSet::move")
    /* stub */
}

__attribute__((weak)) void uMetaSet::createAllObject() {
    DDON_STUB("uMetaSet::createAllObject")
    /* stub */
}

void uMetaSet::deleteAllObject() {
    if (mObjectArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            ObjectData* pod = static_cast<ObjectData*>(mObjectArray.mpArray[i0_3]);
            cUnit* punit = static_cast<cUnit*>(pod->mpObject);
            if (pod->mObjectType != 0) {
                if (punit != nullptr) {
                    delete punit;
                }
            } else {
                punit->kill();
            }
            if (pod != nullptr) {
                delete pod;
            }
            if ((i0_3 + 1u) < mObjectArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mObjectArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mObjectArray.mpArray));
    }
    mObjectArray.mpArray = nullptr;
    mObjectArray.mBufsiz = 0;
    mObjectArray.mLength = 0;
    if (mObjectPool.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mObjectPool.mpArray));
    }
    mObjectPool.mpArray = nullptr;
    mObjectPool.mLength = 0;
    mObjectPool.mBufsiz = 0;
}

void uMetaSet::setResource(rMetaSet* pres) {
    if (pres == mpResource) {
        return;
    }
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    mpResource = pres;
    if (pres == nullptr) {
        return;
    }
    pres->addRef();
    createAllObject();
}

rMetaSet* uMetaSet::getResource() {
    return mpResource;
}

bool uMetaSet::sortFunc(const MtObject* pa, const MtObject* pb, u32) {
    return (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pb) + 20)) < (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pa) + 20));
}

void uMetaSet::deleteNoUnitObject() {
    // Approximate from the ELF
    if (mObjectArray.mLength != 0) {
        u32 v0_0 = mObjectArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            ObjectData* pod = static_cast<ObjectData*>(mObjectArray.mpArray[i0_3]);
            if (pod->mObjectType != 0) {
                if (pod->mpObject != nullptr) {
                    delete pod->mpObject;
                }
                delete pod;
                v1_0 = mObjectArray.mLength;
            } else {
                if (pod == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete pod;
                    v1_0 = mObjectArray.mLength;
                }
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mObjectArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mObjectArray.mpArray));
    }
    mObjectArray.mpArray = nullptr;
    mObjectArray.mBufsiz = 0;
    mObjectArray.mLength = 0;
    if (mObjectPool.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mObjectPool.mpArray));
    }
    mObjectPool.mpArray = nullptr;
    mObjectPool.mLength = 0;
    mObjectPool.mBufsiz = 0;
}

inline uMetaSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMetaSet::MyDTI uMetaSet::DTI("uMetaSet", &::cUnit::DTI, 144ul, 0u, 0u);

MtObject* uMetaSet::MyDTI::newInstance() const {
    return new (16u) uMetaSet;
}

uMetaSet::ObjectData::~ObjectData() {
}

