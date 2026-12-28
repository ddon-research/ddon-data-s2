// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sOccluderExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#include "../../XFramework/rOccluder.h"
#include "rOccluderExt.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sOccluder.h"
#include "../../XFramework/uCamera.h"

#include "../../XFramework/rOccluder.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* sOccluderEx::MyDTI::newInstance() const {
    return new (16u) sOccluderEx;
}

void* sOccluderEx::operator new(size_t sz, u32 align) {
    return sOccluderEx::getAllocator()->memAlloc(sz, align, sOccluderEx::DTI.getID());
}

sOccluderEx::sOccluderEx() {
    sOccluder::mpInstance = static_cast<sOccluder*>(this);
    mprOCC = nullptr;
    mpFilterTarget = nullptr;
    mCameraAreaNum = 0;
    mCameraAreaNo = 0;
}

sOccluderEx::~sOccluderEx() {
    sOccluder::mpInstance = nullptr;
}

void sOccluderEx::createProperty(MtPropertyList& s) {
    this->sOccluder::createProperty(s);
}

MtUI* sOccluderEx::createUI(MtProperty& prop) {
    return this->sOccluder::createUI(prop);
}

void sOccluderEx::move() {
    updateCameraArea();
    rOccluderEx* t0 = mprOCC;
    if (t0 == nullptr) {
        return;
    }
    if (t0->getArea(mCameraAreaNo) != nullptr) {
        Area* t1 = t0->getArea(mCameraAreaNo);
        if (t1 != nullptr) {
            setResource(t1->mprOCC);
        }
    } else {
        Area* t1 = t0->getArea(0u);
        if (t1 != nullptr) {
            setResource(t1->mprOCC);
        }
    }
}

void sOccluderEx::updateCameraArea() {
    mCameraAreaNum = 0;
    mCameraAreaNo = 0xFFFFFFFF;
    if (getOCC() == nullptr) {
        return;
    }
    u32 anum = getOCC()->getAreaNum();
    if (anum == 0 || anum >= 128) {
        return;
    }
    sCamera::Viewport* pv = sCamera::getInstance()->getViewport(sCamera::VIEWPORT_0);
    mpFilterTarget = pv->getCamera();
    nDDOUtility::updateUnitPtr<uCamera>(&mpFilterTarget);
    uCamera* puc = mpFilterTarget;
    MtVector3 pos;
    if (puc != nullptr) {
        pos = puc->getWorldPos();
    }
    u32 ano[128];
    for (u32 i = 0; i < anum; i++) {
        ano[i] = i;
    }
    for (u32 i = 0; i < anum - 1; i++) {
        for (u32 j = i + 1; j < anum; j++) {
            Area* pa[2];
            pa[0] = getOCC()->getArea(i);
            pa[1] = getOCC()->getArea(j);
            if (pa[0] != nullptr && pa[1] != nullptr) {
                if (pa[0]->mPrio < pa[1]->mPrio) {
                    u32 no = ano[i];
                    ano[i] = ano[j];
                    ano[j] = no;
                }
            }
        }
    }
    for (u32 acnt = 0; acnt < anum; acnt++) {
        Area* pa = getOCC()->getArea(ano[acnt]);
        if (pa == nullptr) {
            continue;
        }
        if (!pa->mbOCC) {
            continue;
        }
        u32 snum = getOCC()->getAreaShapeNum(ano[acnt]);
        f32 weight = 0.0f;
        for (u32 scnt = 0; scnt < snum; scnt++) {
            Shape* ps = getOCC()->getAreaShape(ano[acnt], scnt);
            if (ps == nullptr) {
                continue;
            }
            nZone::ShapeInfoBase* pInfo = ps->getZone();
            if (pInfo == nullptr) {
                continue;
            }
            f32 tmp_weight = pInfo->calcWeight(pos);
            if (tmp_weight < 0.001f) {
                continue;
            }
            if (weight > tmp_weight) {
                continue;
            }
            weight = tmp_weight;
        }
        if (weight >= 0.001f) {
            mCameraAreaNo = ano[acnt];
            mCameraAreaNum++;
        }
        if (mCameraAreaNum == 1) {
            break;
        }
    }
    if (mCameraAreaNum == 0) {
        mCameraAreaNum = 1;
        mCameraAreaNo = 0;
    }
}

nZone::ShapeInfoBase* sOccluderEx::Shape::getZone() {
    return mpZShape;
}

void sOccluderEx::stageInit() {
    mpFilterTarget = nullptr;
    if (sArea::getInstance()->mpArea[2] == nullptr) {
        return;
    }
    rOccluderEx* prOCC = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getOCC();
    if (prOCC == nullptr) {
        return;
    }
    if (prOCC == mprOCC) {
        return;
    }
    if (mprOCC != nullptr) {
        mprOCC->release();
        mprOCC = nullptr;
    }
    mprOCC = prOCC;
    prOCC->addRef();
}

void sOccluderEx::stageFinal() {
    setResource(static_cast<rOccluder*>(nullptr));
    if (mprOCC == nullptr) {
        return;
    }
    mprOCC->release();
    mprOCC = nullptr;
}

void sOccluderEx::partsInit(rOccluderEx* prOCC) {
    mpFilterTarget = nullptr;
    if (sArea::getInstance()->mpArea[2] == nullptr) {
        return;
    }
    if (prOCC == nullptr) {
        return;
    }
    if (prOCC == mprOCC) {
        return;
    }
    if (mprOCC != nullptr) {
        mprOCC->release();
        mprOCC = nullptr;
    }
    mprOCC = prOCC;
    prOCC->addRef();
}

void sOccluderEx::partsFinal() {
    setResource(static_cast<rOccluder*>(nullptr));
    if (mprOCC == nullptr) {
        return;
    }
    mprOCC->release();
    mprOCC = nullptr;
}

MtObject* sOccluderEx::Shape::MyDTI::newInstance() const {
    return new (16u) sOccluderEx::Shape;
}

sOccluderEx::Shape::~Shape() {
    if (mpZShape == nullptr) {
        return;
    }
    delete mpZShape;
    mpZShape = nullptr;
}

void sOccluderEx::Shape::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mbEnable", &mbEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mType", reinterpret_cast<MT_MFUNC>(&::sOccluderEx::Shape::getShapeType), reinterpret_cast<MT_MFUNC>(&::sOccluderEx::Shape::setShapeType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpZShape", reinterpret_cast<MT_MFUNC>(&::sOccluderEx::Shape::getZone), reinterpret_cast<MT_MFUNC>(&::sOccluderEx::Shape::setZone), 132u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

nZone::ShapeInfoBase::SHAPE_TYPE sOccluderEx::Shape::getShapeType() {
    return mType;
}

void sOccluderEx::Shape::setShapeType(nZone::ShapeInfoBase::SHAPE_TYPE type) {
    if (mType == type) {
        return;
    }
    mType = type;
    nZone::ShapeInfoBase* ps = nullptr;
    switch (type) {
    case nZone::ShapeInfoBase::SHAPE_TYPE_AREA:
        ps = new (16u) nZone::ShapeInfoArea;
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_AABB:
        ps = new (16u) nZone::ShapeInfoAABB;
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_OBB:
        ps = new (16u) nZone::ShapeInfoOBB;
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_SPHERE:
        ps = new (16u) nZone::ShapeInfoSphere;
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_CAPSULE:
        ps = new (16u) nZone::ShapeInfoCapsule;
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_CYLINDER:
        ps = new (16u) nZone::ShapeInfoCylinder;
        break;
    case nZone::ShapeInfoBase::SHAPE_TYPE_PANEL:
        ps = new (16u) nZone::ShapeInfoPanel;
        break;
    default:
        break;
    }
    if (mpZShape != ps) {
        if (mpZShape != nullptr) {
            delete mpZShape;
            mpZShape = nullptr;
        }
        mpZShape = ps;
    }
}

void sOccluderEx::Shape::setZone(nZone::ShapeInfoBase* pInfo) {
    if (pInfo == mpZShape) {
        return;
    }
    if (mpZShape != nullptr) {
        delete mpZShape;
        mpZShape = nullptr;
    }
    mpZShape = pInfo;
}

MtUI* sOccluderEx::Shape::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* sOccluderEx::Area::MyDTI::newInstance() const {
    return new (16u) sOccluderEx::Area;
}

sOccluderEx::Area::~Area() {
    if (mprOCC != nullptr) {
        mprOCC->release();
        mprOCC = nullptr;
    }
    mShapeList.deleteAll(true);
}

void sOccluderEx::Area::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAreaName", &mAreaName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPrio", &mPrio, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbOCC", &mbOCC, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShapeList", static_cast<MtObject*>(&mShapeList), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mprOCC", "resource", static_cast<void*>(&mprOCC), 0u, 0u);
}

MtUI* sOccluderEx::Area::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

sOccluderEx::Shape* sOccluderEx::Area::getShape(u32 index) {
    if (index < mShapeList.mLength) {
        return static_cast<Shape*>(mShapeList.mpArray[index]);
    } else {
        return nullptr;
    }
}

u32 sOccluderEx::Area::getShapeNum() {
    return mShapeList.mLength;
}

const MtDTI& sOccluderEx::Shape::getDTI() const {
    return sOccluderEx::Shape::DTI;
}

const MtDTI& sOccluderEx::getDTI() const {
    return sOccluderEx::DTI;
}

const MtDTI& sOccluderEx::Area::getDTI() const {
    return sOccluderEx::Area::DTI;
}

inline sOccluderEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sOccluderEx::MyDTI sOccluderEx::DTI("sOccluderEx", &::sOccluder::DTI, 33712ul, 0u, 0u);

inline sOccluderEx::Shape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sOccluderEx::Shape::MyDTI sOccluderEx::Shape::DTI("sOccluderEx::Shape", &::MtObject::DTI, 24ul, 0u, 0u);

inline sOccluderEx::Area::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sOccluderEx::Area::MyDTI sOccluderEx::Area::DTI("sOccluderEx::Area", &::MtObject::DTI, 72ul, 0u, 0u);

