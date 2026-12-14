// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGeometry2.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "rGeometry2.h"
#include "uGeometry2Base.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void uGeometry2::usage() {
}

const MtDTI& uGeometry2::getDTI() const {
    return uGeometry2::DTI;
}

void* uGeometry2::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uGeometry2::DTI)->memAlloc(sz, align, uGeometry2::DTI.mID);
}

uGeometry2::~uGeometry2() {
    if (mpRGeometry2 == nullptr) {
        return;
    }
    if (mpRGeometry2->isIncludeResource()) {
        return;
    }
    if (mpRGeometry2 == nullptr) {
        return;
    }
    mpRGeometry2->release();
    mpRGeometry2 = nullptr;
}

void uGeometry2::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "OwnerInfo", static_cast<MtObject*>(&mOwnerSystem), 6u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "rGeometry2", "resource", reinterpret_cast<MT_MFUNC>(&::uGeometry2::getResourceForUI), reinterpret_cast<MT_MFUNC>(&::uGeometry2::setResourceForUI), 2u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Geometry", static_cast<MtObject*>(&mGeometryArray), 6u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Parent", reinterpret_cast<MtObject* *>(&mpGeometryGroupUnit), 17u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGeometryArray", static_cast<MtObject*>(&mGeometryArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOwnerSystem", static_cast<MtObject*>(&mOwnerSystem), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRGeometry2", "resource", reinterpret_cast<MT_MFUNC>(&::uGeometry2::getResourceForUI), reinterpret_cast<MT_MFUNC>(&::uGeometry2::setResourceForUI), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpGeometryGroupUnit", reinterpret_cast<MtObject* *>(&mpGeometryGroupUnit), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&::uGeometry2::isGeometryActive), reinterpret_cast<MT_MFUNC>(&::uGeometry2::setGeometryActive), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Disp", reinterpret_cast<MT_MFUNC>(&::uGeometry2::isGeometryDraw), reinterpret_cast<MT_MFUNC>(&::uGeometry2::setGeometryDraw), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Num", reinterpret_cast<MT_MFUNC>(&::uGeometry2::getGeometryNum), reinterpret_cast<MT_MFUNC>(&::uGeometry2::setDummyU32), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void uGeometry2::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("uGeometry2::applyWorldOffset")
    /* stub */
}

MT_CTSTR uGeometry2::getName() {
    return uGeometry2::DTI.mName;
}

void uGeometry2::setup() {
    this->cUnit::setup();
}

void uGeometry2::move() {
    if (mOwnerSystem.isEnableOwner()) {
        mGeometryArray.rGeometry2::cGeometryArray::move();
    } else {
        kill();
    }
}

__attribute__((weak)) void uGeometry2::sync() {
}

__attribute__((weak)) void uGeometry2::moveAfter() {
}

__attribute__((weak)) void uGeometry2::draw(cDraw* pdraw) {
}

bool uGeometry2::isGeometryDraw() const {
    return mGeometryArray.isDisp();
}

void uGeometry2::setGeometryDraw(bool FlgDraw) {
    mGeometryArray.setDisp(FlgDraw);
}

bool uGeometry2::isGeometryActive() const {
    return static_cast<const rGeometry2::cGeometryArray&>(mGeometryArray).rGeometry2::cGeometryArray::isActive();
}

void uGeometry2::setGeometryActive(bool FlgActive) {
    mGeometryArray.rGeometry2::cGeometryArray::setActive(FlgActive);
}

void uGeometry2::registOwner(uModel* pOwner) {
    mOwnerSystem.registOwner(static_cast<MtObject*>(pOwner));
    mGeometryArray.setAttachModel(pOwner);
    if (mpRGeometry2 != nullptr) {
        mGeometryArray.restoreSweptSphere();
    }
    mGeometryArray.rGeometry2::cGeometryArray::move();
}

void uGeometry2::setParentGeometryGroup(uGeometry2Group* pNewParent) {
    mpGeometryGroupUnit = pNewParent;
}

bool uGeometry2::loadResource(rGeometry2* pRGeometry2) {
    if (mpRGeometry2 != nullptr) {
        if (!mpRGeometry2->isIncludeResource()) {
            if (mpRGeometry2 != nullptr) {
                mpRGeometry2->release();
                mpRGeometry2 = nullptr;
            }
        }
    }
    mpRGeometry2 = pRGeometry2;
    evLoadResource();
    if (mpRGeometry2 != nullptr) {
        if (!mpRGeometry2->isIncludeResource()) {
            mpRGeometry2->addRef();
        }
    }
    return true;
}

__attribute__((weak)) void uGeometry2::restoreGeometryFromResource() {
    if (mpRGeometry2 == nullptr) {
        return;
    }
    if (mpRGeometry2->getGeometryArray() == nullptr) {
        return;
    }
    mGeometryArray.rGeometry2::cGeometryArray::copy(*mpRGeometry2->getGeometryArray());
    mGeometryArray.setAttachModel(static_cast<uModel*>(mOwnerSystem.getRegistOwner()));
    mGeometryArray.restoreSweptSphere();
    mGeometryArray.rGeometry2::cGeometryArray::move();
}

u32 uGeometry2::getGeometryNum() const {
    return mGeometryArray.mGeometryArray.mLength;
}

MtObject* uGeometry2::getAddonObject() {
    return static_cast<const rGeometry2::cGeometryArray&>(mGeometryArray).getAddonObject();
}

MtGeomConvex* uGeometry2::getAttachGeometry(u32 TargetGeometryIndex) const {
    if (TargetGeometryIndex < mGeometryArray.mGeometryArray.mLength) {
        return mGeometryArray.getAttachGeometry(TargetGeometryIndex);
    } else {
        return nullptr;
    }
}

MtObject* uGeometry2::getGeometryAddonObject(u32 TargetGeometryIndex) const {
    if (TargetGeometryIndex < mGeometryArray.mGeometryArray.mLength) {
        return mGeometryArray.getGeometryAddonObject(TargetGeometryIndex);
    } else {
        return nullptr;
    }
}

void uGeometry2::evLoadResource() {
    restoreGeometryFromResource();
}

void uGeometry2::setResourceForUI(cResource* pRGeometry2) {
    if (mpRGeometry2 != nullptr) {
        if (!mpRGeometry2->isIncludeResource()) {
            if (mpRGeometry2 != nullptr) {
                mpRGeometry2->release();
                mpRGeometry2 = nullptr;
            }
        }
    }
    mpRGeometry2 = static_cast<rGeometry2*>(pRGeometry2);
    evLoadResource();
    if (mpRGeometry2 == nullptr) {
        return;
    }
    if (!mpRGeometry2->isIncludeResource()) {
        mpRGeometry2->addRef();
    }
}

cResource* uGeometry2::getResourceForUI() {
    return mpRGeometry2;
}

__attribute__((weak)) void uGeometry2::setDummyU32(u32) {
}

inline uGeometry2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGeometry2::MyDTI uGeometry2::DTI("uGeometry2", &::uGeometry2Base::DTI, 272ul, 0u, 0u);

__attribute__((weak)) MtObject* uGeometry2::MyDTI::newInstance() const {
    DDON_STUB("uGeometry2::MyDTI::newInstance")
    return nullptr;
}

