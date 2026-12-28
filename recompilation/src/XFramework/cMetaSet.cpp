// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cMetaSet.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "../MT/MtTime.h"
#include "cResource.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cMetaSetPropertyData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMetaSetPropertyData::MyDTI cMetaSetPropertyData::DTI("cMetaSetPropertyData", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* cMetaSetPropertyData::MyDTI::newInstance() const {
    return new (16u) cMetaSetPropertyData;
}

__attribute__((weak)) MtProperty cMetaSetPropertyData::getProperty() {
    DDON_STUB("cMetaSetPropertyData::getProperty")
    __builtin_unreachable();
}

cMetaSetPropertyData::cMetaSetPropertyData(MT_CTSTR name, MtProperty::TYPE type, u32 count, void* pdata, u32 data_size) {
    mpObjectPool = nullptr;
    mName = name;
    mType = type;
    mCount = count;
    if (type == MtProperty::TYPE_STRING) {
        mDataSize = sizeof(MtString) * count;
        mpData = new MtString[count];
    } else {
        mDataSize = data_size;
        mpData = MtMemoryAllocator::getAllocator(DTI)->memAlloc(mDataSize, 16u);
        memcpy(mpData, pdata, mDataSize);
    }
    mpObject = nullptr;
}

cMetaSetPropertyData::~cMetaSetPropertyData() {
    if (mType == MtProperty::TYPE_CUSTOM) {
        for (u32 i = 0; i < mCount; i++) {
            cResource* pres = *(static_cast<cResource**>(mpData) + i);
            if (pres) {
                pres->release();
            }
        }
    }
    if (mType == MtProperty::TYPE_STRING) {
        delete[] static_cast<MtString*>(mpData);
    } else {
        MtMemoryAllocator::getAllocator(cMetaSetPropertyData::DTI)->memFree(mpData);
    }
}

__attribute__((weak)) void cMetaSetPropertyData::copyProperty(MtProperty* pp) {
    DDON_STUB("cMetaSetPropertyData::copyProperty")
    /* stub */
}

__attribute__((weak)) void cMetaSetPropertyData::createProperty(MtPropertyList& s) {
    DDON_STUB("cMetaSetPropertyData::createProperty")
    /* stub */
}

MT_CTSTR cMetaSetPropertyData::getStringA(u32 index) const {
    if (mpObject != nullptr) {
        MtPropertyList s;
        mpObject->createProperty(s);
        MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
        if (pp != nullptr) {
            pp->setIndex(index);
            return pp->getString();
        }
        return "";
    }
    MT_CTSTR p = static_cast<MtString*>(mpData)[index];
    return p;
}

void cMetaSetPropertyData::setStringA(const MtString& str, u32 index) {
    if (mpObject) {
        MtPropertyList s;
        mpObject->createProperty(s);
        MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
        if (pp) {
            pp->setIndex(index);
            pp->setString(str);
        }
    } else {
        static_cast<MtString*>(mpData)[index] = str;
    }
}

u32 cMetaSetPropertyData::getCount() const {
    return mCount;
}

void cMetaSetPropertyData::setCount(u32 c) {
    if (mCount == c) {
        return;
    }
    MtMemoryAllocator::getAllocator(cMetaSetPropertyData::DTI)->memFree(mpData);
    mpData = nullptr;
    mCount = c;
}

s32 cMetaSetPropertyData::getClassAS32(u32 index) const {
    if (mpData) {
        return static_cast<s32*>(mpData)[index];
    }
    return -1;
}

void cMetaSetPropertyData::setClassAS32(s32 id, u32 index) {
    if (mpData == nullptr) {
        mDataSize = mCount * 4u;
        void* t0 = MtMemoryAllocator::getAllocator(cMetaSetPropertyData::DTI)->memAlloc(mDataSize, 16u);
        mpData = t0;
        memset(t0, 255, mDataSize);
        static_cast<s32*>(mpData)[index] = id;
    } else {
        static_cast<s32*>(mpData)[index] = id;
    }
}

cResource* cMetaSetPropertyData::getResourceA(u32 index) {
    if (mpObject != nullptr) {
        MtPropertyList s;
        mpObject->createProperty(s);
        MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName.ptr());
        if (pp != nullptr) {
            copyCustomProperty(pp);
        }
    }
    return static_cast<cResource**>(mpData)[index];
}

void cMetaSetPropertyData::setResourceA(cResource* pres, u32 index) {
    if (mpData == nullptr) {
        mDataSize = mCount * sizeof(cResource*);
        mpData = MtMemoryAllocator::getAllocator(DTI)->memAlloc(mDataSize, 16);
        for (u32 i = 0; i < mCount; i++) {
            static_cast<cResource**>(mpData)[i] = nullptr;
        }
    }
    cResource* pr = static_cast<cResource**>(mpData)[index];
    if (pr != nullptr) {
        pr->release();
    }
    static_cast<cResource**>(mpData)[index] = pres;
    if (pres != nullptr) {
        pres->addRef();
    }
    if (mpObject != nullptr) {
        MtPropertyList s;
        mpObject->createProperty(s);
        MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
        if (pp != nullptr) {
            for (u32 i = 0; i < mCount; i++) {
                pp->setIndex(i);
                MtProperty::Custom* custom = MtProperty::getCustom(pp->getType());
                if (strcmp(custom->getName(), "resource") == 0) {
                    cResource** resources = static_cast<cResource**>(mpData);
                    cResource* resource = *(resources + i);
                    MtProperty::Custom::PARAM params[2];
                    params[0].name = "rtype";
                    params[1].name = "path";
                    params[0].value = resource != nullptr ? resource->getDTI().getName() : "null";
                    params[1].value = resource != nullptr ? resource->getPath() : "";
                    custom->setParam(pp, params, 2);
                }
            }
        }
    }
}

MtUI* cMetaSetPropertyData::createUI(MtProperty& prop) {
    if (mpObject != nullptr) {
        return mpObject->createUI(prop);
    } else {
        return this->MtObject::createUI(prop);
    }
}

MT_CTSTR cMetaSetPropertyData::getString() const {
    MT_CTSTR result = "";
    if (mpObject) {
        MtPropertyList list;
        mpObject->createProperty(list);
        MtProperty* prop = list.find(static_cast<MtProperty::TYPE>(mType), mName);
        if (prop) {
            prop->setIndex(0);
            result = prop->getString();
        }
    } else {
        result = *static_cast<MtString*>(mpData);
    }
    return result;
}

void cMetaSetPropertyData::setString(const MtString& str) {
    setStringA(str, 0u);
}

MtObject* cMetaSetPropertyData::getClassA(u32 index) {
    if (mpObjectPool && index < mpObjectPool->mLength) {
        if (mpObject) {
            MtPropertyList s;
            mpObject->createProperty(s);
            MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
            if (pp) {
                pp->setIndex(index);
                return pp->getClass();
            }
            return nullptr;
        } else {
            u32 id = static_cast<u32*>(mpData)[index];
            if (id < mpObjectPool->mLength) {
                return mpObjectPool->mpArray[id];
            }
        }
    }
    return nullptr;
}

void cMetaSetPropertyData::setClassA(MtObject* pobj, u32 index) {
    if (mpObjectPool != nullptr && index < mpObjectPool->mLength) {
        if (mpData == nullptr) {
            mDataSize = mCount * 4u;
            mpData = MtMemoryAllocator::getAllocator(cMetaSetPropertyData::DTI)->memAlloc(mDataSize, 16u);
            memset(mpData, 255, mDataSize);
        }
        if (mpObject != nullptr) {
            MtPropertyList s;
            mpObject->createProperty(s);
            MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
            if (pp != nullptr) {
                pp->setIndex(index);
                pp->setClass(pobj);
            }
        } else {
            s32 new_id = -1;
            for (u32 i = 0; i < mpObjectPool->mLength; i++) {
                if (mpObjectPool->mpArray[i] == pobj) {
                    new_id = i;
                    break;
                }
            }
            if (new_id >= 0) {
                static_cast<s32*>(mpData)[index] = new_id;
            }
        }
    }
}

MtObject* cMetaSetPropertyData::getClass() {
    return getClassA(0u);
}

void cMetaSetPropertyData::setClass(MtObject* pobj) {
    setClassA(pobj, 0u);
}

cResource* cMetaSetPropertyData::getResource() {
    return getResourceA(0);
}

void cMetaSetPropertyData::setResource(cResource* pres) {
    setResourceA(pres, 0u);
}

void cMetaSetPropertyData::setReferenceObject(MtObject* pobj) {
    syncReferenceObject();
    mpObject = pobj;
}

void cMetaSetPropertyData::syncReferenceObject() {
    if (mpObject == nullptr) {
        return;
    }
    MtPropertyList s;
    mpObject->createProperty(s);
    MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName.ptr());
    if (pp == nullptr) {
        return;
    }
    copyProperty(pp);
}

MtProperty::TYPE cMetaSetPropertyData::getType() const {
    return static_cast<MtProperty::TYPE>(mType);
}

MT_CTSTR cMetaSetPropertyData::getName() const {
    return mName.ptr();
}

__attribute__((weak)) void cMetaSetPropertyData::pasteProperty(MtProperty* pp) const {
    DDON_STUB("cMetaSetPropertyData::pasteProperty")
    /* stub */
}

void cMetaSetPropertyData::copyCustomProperty(MtProperty* pp) {
    for (u32 i = 0; i < mCount; i++) {
        pp->mIndex = i;
        MtProperty::Custom* pcustom = MtProperty::getCustom(static_cast<MtProperty::TYPE>(pp->mType));
        if (strcmp(pcustom->getName(), "resource") == 0) {
            MtProperty::Custom::PARAM params[32];
            cResource** pres = static_cast<cResource**>(mpData);
            if (pres[i]) {
                pres[i]->release();
                pres[i] = nullptr;
            }
            pcustom->getParam(pp, params);
            const MtDTI* pdti = MtDTI::from(params[0].value, cResource::DTI);
            if (pdti) {
                pres[i] = sResource::getInstance()->create(*pdti, params[1].value, 1);
            }
        }
    }
}

void cMetaSetPropertyData::setObjectPool(MtArray* ppool) {
    mpObjectPool = ppool;
}

u32 cMetaSetPropertyData::getDataSize() const {
    return mDataSize;
}

const void* cMetaSetPropertyData::getData() const {
    return mpData;
}

bool cMetaSetPropertyData::isValid(const MtProperty& prop) {
    u32 attr = prop.getAttr();
    if ((attr & MtProperty::ATTR_READONLY) != 0) {
        return false;
    }
    MtProperty::TYPE type = prop.getType();
    switch (type) {
        case MtProperty::TYPE_CLASS:
        case MtProperty::TYPE_STRING:
        case MtProperty::TYPE_GROUP:
        case MtProperty::TYPE_PAGE_BEGIN:
        case MtProperty::TYPE_PAGE_END:
        case MtProperty::TYPE_GROUP_END:
            return false;
        default:
            break;
    }
    return true;
}

const MtDTI& cMetaSetPropertyData::getDTI() const {
    return cMetaSetPropertyData::DTI;
}

template <typename T>
T cMetaSetPropertyData::get() const {
    if (mpObject != nullptr) {
        MtPropertyList s;
        mpObject->createProperty(s);
        MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
        return pp->get<T>();
    }
    return *static_cast<T*>(mpData);
}

template bool cMetaSetPropertyData::get<bool>() const;

template unsigned char cMetaSetPropertyData::get<unsigned char>() const;

template unsigned short cMetaSetPropertyData::get<unsigned short>() const;

template unsigned int cMetaSetPropertyData::get<unsigned int>() const;

template long unsigned int cMetaSetPropertyData::get<long unsigned int>() const;

template signed char cMetaSetPropertyData::get<signed char>() const;

template short cMetaSetPropertyData::get<short>() const;

template int cMetaSetPropertyData::get<int>() const;

template long int cMetaSetPropertyData::get<long int>() const;

template float cMetaSetPropertyData::get<float>() const;

template double cMetaSetPropertyData::get<double>() const;

template const MtColor cMetaSetPropertyData::get<const MtColor>() const;

template const MtPoint cMetaSetPropertyData::get<const MtPoint>() const;

template const MtSize cMetaSetPropertyData::get<const MtSize>() const;

template const MtRect cMetaSetPropertyData::get<const MtRect>() const;

template const MtVector3 cMetaSetPropertyData::get<const MtVector3>() const;

template const MtVector4 cMetaSetPropertyData::get<const MtVector4>() const;

template const MtFloat2 cMetaSetPropertyData::get<const MtFloat2>() const;

template const MtFloat3 cMetaSetPropertyData::get<const MtFloat3>() const;

template const MtFloat4 cMetaSetPropertyData::get<const MtFloat4>() const;

template const MtQuaternion cMetaSetPropertyData::get<const MtQuaternion>() const;

template const MtEaseCurve cMetaSetPropertyData::get<const MtEaseCurve>() const;

template const MtHermiteCurve cMetaSetPropertyData::get<const MtHermiteCurve>() const;

template const MtTime cMetaSetPropertyData::get<const MtTime>() const;

template const MtLine cMetaSetPropertyData::get<const MtLine>() const;

template const MtLineSegment cMetaSetPropertyData::get<const MtLineSegment>() const;

template const MtRay cMetaSetPropertyData::get<const MtRay>() const;

template const MtPlane cMetaSetPropertyData::get<const MtPlane>() const;

template const MtSphere cMetaSetPropertyData::get<const MtSphere>() const;

template const MtCapsule cMetaSetPropertyData::get<const MtCapsule>() const;

template const MtAABB cMetaSetPropertyData::get<const MtAABB>() const;

template const MtOBB cMetaSetPropertyData::get<const MtOBB>() const;

template const MtCylinder cMetaSetPropertyData::get<const MtCylinder>() const;

template const MtTriangle cMetaSetPropertyData::get<const MtTriangle>() const;

template const MtCone cMetaSetPropertyData::get<const MtCone>() const;

template const MtTorus cMetaSetPropertyData::get<const MtTorus>() const;

template const MtEllipsoid cMetaSetPropertyData::get<const MtEllipsoid>() const;

template const MtRange cMetaSetPropertyData::get<const MtRange>() const;

template const MtRangeF cMetaSetPropertyData::get<const MtRangeF>() const;

template const MtRangeU16 cMetaSetPropertyData::get<const MtRangeU16>() const;

template const MtMatrix cMetaSetPropertyData::get<const MtMatrix>() const;

template <typename T>
T cMetaSetPropertyData::getA(u32 index) const {
    if (mpObject != nullptr) {
        MtPropertyList s;
        mpObject->createProperty(s);
        MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
        pp->setIndex(index);
        return pp->get<T>();
    }
    return static_cast<T*>(mpData)[index];
}

template bool cMetaSetPropertyData::getA<bool>(unsigned int) const;

template unsigned char cMetaSetPropertyData::getA<unsigned char>(unsigned int) const;

template unsigned short cMetaSetPropertyData::getA<unsigned short>(unsigned int) const;

template unsigned int cMetaSetPropertyData::getA<unsigned int>(unsigned int) const;

template long unsigned int cMetaSetPropertyData::getA<long unsigned int>(unsigned int) const;

template signed char cMetaSetPropertyData::getA<signed char>(unsigned int) const;

template short cMetaSetPropertyData::getA<short>(unsigned int) const;

template int cMetaSetPropertyData::getA<int>(unsigned int) const;

template long int cMetaSetPropertyData::getA<long int>(unsigned int) const;

template float cMetaSetPropertyData::getA<float>(unsigned int) const;

template double cMetaSetPropertyData::getA<double>(unsigned int) const;

template const MtColor cMetaSetPropertyData::getA<const MtColor>(unsigned int) const;

template const MtPoint cMetaSetPropertyData::getA<const MtPoint>(unsigned int) const;

template const MtSize cMetaSetPropertyData::getA<const MtSize>(unsigned int) const;

template const MtRect cMetaSetPropertyData::getA<const MtRect>(unsigned int) const;

template const MtVector3 cMetaSetPropertyData::getA<const MtVector3>(unsigned int) const;

template const MtVector4 cMetaSetPropertyData::getA<const MtVector4>(unsigned int) const;

template const MtFloat2 cMetaSetPropertyData::getA<const MtFloat2>(unsigned int) const;

template const MtFloat3 cMetaSetPropertyData::getA<const MtFloat3>(unsigned int) const;

template const MtFloat4 cMetaSetPropertyData::getA<const MtFloat4>(unsigned int) const;

template const MtQuaternion cMetaSetPropertyData::getA<const MtQuaternion>(unsigned int) const;

template const MtEaseCurve cMetaSetPropertyData::getA<const MtEaseCurve>(unsigned int) const;

template const MtHermiteCurve cMetaSetPropertyData::getA<const MtHermiteCurve>(unsigned int) const;

template const MtTime cMetaSetPropertyData::getA<const MtTime>(unsigned int) const;

template const MtLine cMetaSetPropertyData::getA<const MtLine>(unsigned int) const;

template const MtLineSegment cMetaSetPropertyData::getA<const MtLineSegment>(unsigned int) const;

template const MtRay cMetaSetPropertyData::getA<const MtRay>(unsigned int) const;

template const MtPlane cMetaSetPropertyData::getA<const MtPlane>(unsigned int) const;

template const MtSphere cMetaSetPropertyData::getA<const MtSphere>(unsigned int) const;

template const MtCapsule cMetaSetPropertyData::getA<const MtCapsule>(unsigned int) const;

template const MtAABB cMetaSetPropertyData::getA<const MtAABB>(unsigned int) const;

template const MtOBB cMetaSetPropertyData::getA<const MtOBB>(unsigned int) const;

template const MtCylinder cMetaSetPropertyData::getA<const MtCylinder>(unsigned int) const;

template const MtTriangle cMetaSetPropertyData::getA<const MtTriangle>(unsigned int) const;

template const MtCone cMetaSetPropertyData::getA<const MtCone>(unsigned int) const;

template const MtTorus cMetaSetPropertyData::getA<const MtTorus>(unsigned int) const;

template const MtEllipsoid cMetaSetPropertyData::getA<const MtEllipsoid>(unsigned int) const;

template const MtRange cMetaSetPropertyData::getA<const MtRange>(unsigned int) const;

template const MtRangeF cMetaSetPropertyData::getA<const MtRangeF>(unsigned int) const;

template const MtRangeU16 cMetaSetPropertyData::getA<const MtRangeU16>(unsigned int) const;

template const MtMatrix cMetaSetPropertyData::getA<const MtMatrix>(unsigned int) const;

template <typename T>
void cMetaSetPropertyData::setNumeric(T v) {
    if (mpData == nullptr) {
        mDataSize = sizeof(T);
        mpData = MtMemoryAllocator::getAllocator(cMetaSetPropertyData::DTI)->memAlloc(mDataSize, 16u);
    }
    if (mpObject != nullptr) {
        MtPropertyList s;
        mpObject->createProperty(s);
        MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
        pp->setNumeric(v);
    } else {
        *static_cast<T*>(mpData) = v;
    }
}

template void cMetaSetPropertyData::setNumeric<bool>(bool);

template void cMetaSetPropertyData::setNumeric<unsigned char>(unsigned char);

template void cMetaSetPropertyData::setNumeric<unsigned short>(unsigned short);

template void cMetaSetPropertyData::setNumeric<unsigned int>(unsigned int);

template void cMetaSetPropertyData::setNumeric<long unsigned int>(long unsigned int);

template void cMetaSetPropertyData::setNumeric<signed char>(signed char);

template void cMetaSetPropertyData::setNumeric<short>(short);

template void cMetaSetPropertyData::setNumeric<int>(int);

template void cMetaSetPropertyData::setNumeric<long int>(long int);

template void cMetaSetPropertyData::setNumeric<float>(float);

template void cMetaSetPropertyData::setNumeric<double>(double);

template <typename T>
void cMetaSetPropertyData::set(const T& v) {
    if (mpData == nullptr) {
        mDataSize = sizeof(T);
        mpData = MtMemoryAllocator::getAllocator(cMetaSetPropertyData::DTI)->memAlloc(mDataSize, 16u);
    }
    if (mpObject != nullptr) {
        MtPropertyList s;
        mpObject->createProperty(s);
        MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
        pp->set(v);
    } else {
        *static_cast<T*>(mpData) = v;
    }
}

template void cMetaSetPropertyData::set(const MtColor&);

template void cMetaSetPropertyData::set(const MtPoint&);

template void cMetaSetPropertyData::set(const MtSize&);

template void cMetaSetPropertyData::set(const MtRect&);

template void cMetaSetPropertyData::set(const MtVector3&);

template void cMetaSetPropertyData::set(const MtVector4&);

template void cMetaSetPropertyData::set(const MtFloat2&);

template void cMetaSetPropertyData::set(const MtFloat3&);

template void cMetaSetPropertyData::set(const MtFloat4&);

template void cMetaSetPropertyData::set(const MtQuaternion&);

template void cMetaSetPropertyData::set(const MtEaseCurve&);

template void cMetaSetPropertyData::set(const MtHermiteCurve&);

template void cMetaSetPropertyData::set(const MtTime&);

template void cMetaSetPropertyData::set(const MtLine&);

template void cMetaSetPropertyData::set(const MtLineSegment&);

template void cMetaSetPropertyData::set(const MtRay&);

template void cMetaSetPropertyData::set(const MtPlane&);

template void cMetaSetPropertyData::set(const MtSphere&);

template void cMetaSetPropertyData::set(const MtCapsule&);

template void cMetaSetPropertyData::set(const MtAABB&);

template void cMetaSetPropertyData::set(const MtOBB&);

template void cMetaSetPropertyData::set(const MtCylinder&);

template void cMetaSetPropertyData::set(const MtTriangle&);

template void cMetaSetPropertyData::set(const MtCone&);

template void cMetaSetPropertyData::set(const MtTorus&);

template void cMetaSetPropertyData::set(const MtEllipsoid&);

template void cMetaSetPropertyData::set(const MtRange&);

template void cMetaSetPropertyData::set(const MtRangeF&);

template void cMetaSetPropertyData::set(const MtRangeU16&);

template void cMetaSetPropertyData::set(const MtMatrix&);

template <typename T>
void cMetaSetPropertyData::setNumericA(T v, u32 index) {
    if (mpData == nullptr) {
        mDataSize = sizeof(T) * mCount;
        mpData = MtMemoryAllocator::getAllocator(cMetaSetPropertyData::DTI)->memAlloc(mDataSize, 16u);
    }
    if (mpObject != nullptr) {
        MtPropertyList s;
        mpObject->createProperty(s);
        MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
        pp->setIndex(index);
        pp->setNumeric(v);
    } else {
        static_cast<T*>(mpData)[index] = v;
    }
}

template void cMetaSetPropertyData::setNumericA<bool>(bool, unsigned int);

template void cMetaSetPropertyData::setNumericA<unsigned char>(unsigned char, unsigned int);

template void cMetaSetPropertyData::setNumericA<unsigned short>(unsigned short, unsigned int);

template void cMetaSetPropertyData::setNumericA<unsigned int>(unsigned int, unsigned int);

template void cMetaSetPropertyData::setNumericA<long unsigned int>(long unsigned int, unsigned int);

template void cMetaSetPropertyData::setNumericA<signed char>(signed char, unsigned int);

template void cMetaSetPropertyData::setNumericA<short>(short, unsigned int);

template void cMetaSetPropertyData::setNumericA<int>(int, unsigned int);

template void cMetaSetPropertyData::setNumericA<long int>(long int, unsigned int);

template void cMetaSetPropertyData::setNumericA<float>(float, unsigned int);

template void cMetaSetPropertyData::setNumericA<double>(double, unsigned int);

template <typename T>
void cMetaSetPropertyData::setA(const T& v, u32 index) {
    if (mpData == nullptr) {
        mDataSize = sizeof(T) * mCount;
        mpData = MtMemoryAllocator::getAllocator(cMetaSetPropertyData::DTI)->memAlloc(mDataSize, 16u);
    }
    if (mpObject != nullptr) {
        MtPropertyList s;
        mpObject->createProperty(s);
        MtProperty* pp = s.find(static_cast<MtProperty::TYPE>(mType), mName);
        pp->setIndex(index);
        pp->set(v);
    } else {
        static_cast<T*>(mpData)[index] = v;
    }
}

template void cMetaSetPropertyData::setA(const MtColor&, unsigned int);

template void cMetaSetPropertyData::setA(const MtPoint&, unsigned int);

template void cMetaSetPropertyData::setA(const MtSize&, unsigned int);

template void cMetaSetPropertyData::setA(const MtRect&, unsigned int);

template void cMetaSetPropertyData::setA(const MtVector3&, unsigned int);

template void cMetaSetPropertyData::setA(const MtVector4&, unsigned int);

template void cMetaSetPropertyData::setA(const MtFloat2&, unsigned int);

template void cMetaSetPropertyData::setA(const MtFloat3&, unsigned int);

template void cMetaSetPropertyData::setA(const MtFloat4&, unsigned int);

template void cMetaSetPropertyData::setA(const MtQuaternion&, unsigned int);

template void cMetaSetPropertyData::setA(const MtEaseCurve&, unsigned int);

template void cMetaSetPropertyData::setA(const MtHermiteCurve&, unsigned int);

template void cMetaSetPropertyData::setA(const MtTime&, unsigned int);

template void cMetaSetPropertyData::setA(const MtLine&, unsigned int);

template void cMetaSetPropertyData::setA(const MtLineSegment&, unsigned int);

template void cMetaSetPropertyData::setA(const MtRay&, unsigned int);

template void cMetaSetPropertyData::setA(const MtPlane&, unsigned int);

template void cMetaSetPropertyData::setA(const MtSphere&, unsigned int);

template void cMetaSetPropertyData::setA(const MtCapsule&, unsigned int);

template void cMetaSetPropertyData::setA(const MtAABB&, unsigned int);

template void cMetaSetPropertyData::setA(const MtOBB&, unsigned int);

template void cMetaSetPropertyData::setA(const MtCylinder&, unsigned int);

template void cMetaSetPropertyData::setA(const MtTriangle&, unsigned int);

template void cMetaSetPropertyData::setA(const MtCone&, unsigned int);

template void cMetaSetPropertyData::setA(const MtTorus&, unsigned int);

template void cMetaSetPropertyData::setA(const MtEllipsoid&, unsigned int);

template void cMetaSetPropertyData::setA(const MtRange&, unsigned int);

template void cMetaSetPropertyData::setA(const MtRangeF&, unsigned int);

template void cMetaSetPropertyData::setA(const MtRangeU16&, unsigned int);

template void cMetaSetPropertyData::setA(const MtMatrix&, unsigned int);

