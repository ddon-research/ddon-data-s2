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

inline uMetaSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMetaSet::MyDTI uMetaSet::DTI("uMetaSet", &::cUnit::DTI, 144ul, 0u, 0u);

MtObject* uMetaSet::MyDTI::newInstance() const {
    return new (16u) uMetaSet;
}

void uMetaSet::usage() {
}

uMetaSet::~uMetaSet() {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    deleteNoUnitObject();
}

void uMetaSet::deleteNoUnitObject() {
    for (u32 i = 0; i < mObjectArray.length(); i++) {
        ObjectData* pod = static_cast<ObjectData*>(mObjectArray[i]);
        if (pod->mObjectType != ObjectData::TYPE_UNIT) {
            delete pod->mpObject;
        }
        delete pod;
    }
    mObjectArray.clear(true);
    mObjectPool.clear(true);
}

void uMetaSet::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uMetaSet::getResource), reinterpret_cast<MT_MFUNC>(&::uMetaSet::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

rMetaSet* uMetaSet::getResource() {
    return mpResource;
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

MtUI* uMetaSet::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uMetaSet::move() {
    DDON_STUB("uMetaSet::move")
    /* stub */
}

bool uMetaSet::sortFunc(const MtObject* pa, const MtObject* pb, u32) {
    return (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pb) + 20)) < (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pa) + 20));
}

void uMetaSet::createAllObject() {
    if (mpResource == nullptr) {
        return;
    }
    deleteAllObject();
    mpResource->createAllObject(&mObjectPool);
    if (mpResource->isKindOf(rMetaSetXml::DTI)) {
        rMetaSetXml* pres = static_cast<rMetaSetXml*>(mpResource);
        MtArray* pall = pres->getObjectArray();
        u32 ctr = 0;
        for (u32 i = 0; i < pall->length(); i++) {
            rMetaSetXml::ObjectData* res_od = static_cast<rMetaSetXml::ObjectData*>(pall->at(i));
            if (res_od->getAutoCreation()) {
                uMetaSet::ObjectData* unt_od = new uMetaSet::ObjectData(mObjectPool[ctr]);
                unt_od->mManagementNo = res_od->getManagementNo();
                mObjectArray.add(unt_od);
                ctr++;
            }
        }
        if (mpResource != nullptr) {
            rMetaSetXml* pres = static_cast<rMetaSetXml*>(mpResource);
            for (u32 i = 0; i < mObjectArray.length(); i++) {
                uMetaSet::ObjectData* unt_od = static_cast<uMetaSet::ObjectData*>(mObjectArray[i]);
                rMetaSetXml::ObjectData* res_od = static_cast<rMetaSetXml::ObjectData*>(pres->getObjectArray()->at(i));
                res_od->apply(unt_od->mpObject);
                res_od->setObject(unt_od->mpObject);
                res_od->initPropertyID();
            }
        }
    }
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

const MtDTI& uMetaSet::getDTI() const {
    return uMetaSet::DTI;
}

uMetaSet::ObjectData::~ObjectData() {
}

inline uMetaSet::ObjectData::ObjectData(MtObject* pobj) : mpObject(pobj) {
    // unproven
    mObjectType = pobj->isKindOf(cUnit::DTI) ? TYPE_UNIT : TYPE_OTHER;
}

