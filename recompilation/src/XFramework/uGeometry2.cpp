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

inline uGeometry2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGeometry2::MyDTI uGeometry2::DTI("uGeometry2", &::uGeometry2Base::DTI, 272ul, 0u, 0u);

MtObject* uGeometry2::MyDTI::newInstance() const {
    return new (16u) uGeometry2;
}

void* uGeometry2::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uGeometry2::DTI)->memAlloc(sz, align, uGeometry2::DTI.mID);
}

void uGeometry2::usage() {
}

uGeometry2::uGeometry2() : mGeometryArray(&rGeometry2::cGeometry::DTI) {
    mpRGeometry2 = nullptr;
    mpGeometryGroupUnit = nullptr;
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

cResource* uGeometry2::getResourceForUI() {
    return mpRGeometry2;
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

bool uGeometry2::isGeometryActive() const {
    return static_cast<const rGeometry2::cGeometryArray&>(mGeometryArray).rGeometry2::cGeometryArray::isActive();
}

void uGeometry2::setGeometryActive(bool FlgActive) {
    mGeometryArray.rGeometry2::cGeometryArray::setActive(FlgActive);
}

bool uGeometry2::isGeometryDraw() const {
    return mGeometryArray.isDisp();
}

void uGeometry2::setGeometryDraw(bool FlgDraw) {
    mGeometryArray.setDisp(FlgDraw);
}

u32 uGeometry2::getGeometryNum() const {
    return mGeometryArray.mGeometryArray.mLength;
}

void uGeometry2::setDummyU32(u32) {
}

void uGeometry2::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mOwnerSystem.getRegistOwner() != nullptr) {
        return;
    }
    rGeometry2* pResourceGeometry = mpRGeometry2;
    if (pResourceGeometry != nullptr && absolute_offset.x == MtVector3::Zero.x && absolute_offset.y == MtVector3::Zero.y &&
        absolute_offset.z == MtVector3::Zero.z && absolute_offset.pad_ == MtVector3::Zero.pad_) {
        const u32 MyGeometryNum = getGeometryNum();
        const u32 SrcGeometryNum = pResourceGeometry->getGeometryNum();
        const u32 LoopNum = (SrcGeometryNum < MyGeometryNum) ? SrcGeometryNum : MyGeometryNum;
        const rGeometry2::cGeometryArray* pRGeometryArray = pResourceGeometry->getGeometryArray();
        if (pRGeometryArray == nullptr) {
            return;
        }
        for (u32 i = 0; i < LoopNum; i++) {
            MtGeomConvex* pMyConvex = mGeometryArray.getGeometry(i);
            if (pMyConvex == nullptr) {
                continue;
            }
            const MtGeomConvex* pSrcConvex = pRGeometryArray->getGeometryConst(i);
            if (pSrcConvex == nullptr) {
                continue;
            }
            if (pMyConvex->getType() != pSrcConvex->getType()) {
                continue;
            }
            pMyConvex->copy(*pSrcConvex);
            pMyConvex->addPos(absolute_offset);
        }
    } else {
        const u32 GeometryInfoNum = getGeometryNum();
        for (u32 i = 0; i < GeometryInfoNum; i++) {
            MtGeomConvex* pNowConvex = mGeometryArray.getLocalGeometry(i);
            if (pNowConvex == nullptr) {
                continue;
            }
            pNowConvex->addPos(offset);
        }
    }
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

void uGeometry2::sync() {
}

void uGeometry2::moveAfter() {
}

void uGeometry2::draw(cDraw* pdraw) {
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

void uGeometry2::restoreGeometryFromResource() {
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

void uGeometry2::evLoadResource() {
    restoreGeometryFromResource();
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

const MtDTI& uGeometry2::getDTI() const {
    return uGeometry2::DTI;
}

