// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cGUIInstance.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cGUIObject.h"
#include "cGUIVariable.h"
#include "nGUI.h"
#include "nGUIDraw.h"
#include "rGUI.h"
#include "sCamera.h"
#include "uGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cGUIInstance::MyDTI::newInstance() const {
    return nullptr;
}

void cGUIInstance::setExecute(bool v) {
    if (static_cast<bool>(mAttr & ATTR_EXECUTE) == v) {
        return;
    }
    if (v) {
        mAttr |= ATTR_EXECUTE;
    } else {
        mAttr &= ~ATTR_EXECUTE;
    }
}

cGUIInstRoot::~cGUIInstRoot() {
    DDON_STUB("cGUIInstRoot::~cGUIInstRoot")
    /* stub */
}

cGUIInstance::~cGUIInstance() {
    if (mIsDeleteChild) {
        cGUIInstance* pChild = mpChild;
        while (pChild != nullptr) {
            cGUIInstance* pTemp = pChild->mpNext;
            delete pChild;
            pChild = pTemp;
        }
    }
}

MtUI* cGUIInstance::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstance::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Visible", reinterpret_cast<MT_MFUNC>(&::cGUIInstance::isVisible), reinterpret_cast<MT_MFUNC>(&::cGUIInstance::setVisible), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Play", reinterpret_cast<MT_MFUNC>(&::cGUIInstance::isPlay), reinterpret_cast<MT_MFUNC>(&::cGUIInstance::setPlay), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Mouse Reaction", reinterpret_cast<MT_MFUNC>(&::cGUIInstance::isMouseReaction), reinterpret_cast<MT_MFUNC>(&::cGUIInstance::setMouseReaction), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Priority", reinterpret_cast<MT_MFUNC>(&::cGUIInstance::getPriority), reinterpret_cast<MT_MFUNC>(&::cGUIInstance::setPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void cGUIInstance::setVisible(bool v) {
    if (static_cast<bool>(mAttr & ATTR_VISIBLE) == v) {
        return;
    }
    if (v) {
        mAttr |= ATTR_VISIBLE;
    } else {
        mAttr &= ~ATTR_VISIBLE;
    }
}

bool cGUIInstance::isPlay() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 88)) & 2) >> 1);
}

static auto ddon_emit_0x01b715b0 __attribute__((used)) = &cGUIInstance::setPlay;

bool cGUIInstance::isMouseReaction() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 88)) & 4) >> 2);
}

static auto ddon_emit_0x01b715e0 __attribute__((used)) = &cGUIInstance::setMouseReaction;

static auto ddon_emit_0x01b71600 __attribute__((used)) = &cGUIInstance::getPriority;

void cGUIInstance::setPriority(u32 prio) {
    if (mPriority == prio) {
        return;
    }
    mPriority = (prio <= 0xFFFFu) ? prio : 0xFFFFu;
    if (mpParent == nullptr) {
        return;
    }
    mpParent->mAttr = mpParent->mAttr | 0x40000u;
}

void cGUIInstance::createEditProperty(MtPropertyList& s) {
}

void cGUIInstance::createEventProperty(MtPropertyList& s) {
}

void cGUIInstance::init() {
    mAttr |= ATTR_UPDATE_MATRIX;
    if (mpParent != nullptr) {
        mpParent->mAttr |= ATTR_UPDATE_PRIORITY;
    }
    nGUI::INIT_PARAM* pInitParam = mpInitParam;
    for (u32 i = 0; i < mInitParamNum; i++, pInitParam++) {
        nGUI::initProperty(this, pInitParam);
    }
}

void cGUIInstance::clear() {
}

void cGUIInstance::msgPlay(f32 delta) {
    cGUIInstance* pCurrent = this;
    bool backParent = false;
    do {
        if (!backParent) {
            if ((pCurrent->mAttr & 0xa) == 0xa) {
                if ((pCurrent->mAttr & 0x10) != 0) {
                    pCurrent->play(delta);
                }
                pCurrent->mAttr |= 0x100000;
            }
            if ((pCurrent->mAttr & 0x100000) != 0 && pCurrent->mpChild != nullptr) {
                pCurrent = pCurrent->mpChild;
                continue;
            }
        }
        cGUIInstance* t0 = pCurrent->mpNext;
        pCurrent->mAttr &= ~0x100000u;
        if (t0 != nullptr) {
            pCurrent = t0;
            backParent = false;
        } else {
            pCurrent = pCurrent->mpParent;
            backParent = true;
        }
    } while (pCurrent != nullptr && pCurrent != this);
    mAttr &= ~0x100000u;
}

__attribute__((weak)) void cGUIInstance::msgDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstance::msgDraw")
    /* stub */
}

void cGUIInstance::msgCalcMatrix(const MtMatrix& wmat) {
    cGUIInstance* pCurrent = this;
    cGUIInstance* pParent = mpParent;
    bool backParent = false;
    do {
        if (!backParent) {
            if (pCurrent->isExecute()) {
                if (pParent != nullptr) {
                    pCurrent->calcMatrix(pParent->getMatrix());
                } else {
                    pCurrent->calcMatrix(wmat);
                }
                pCurrent->setExecuteMsg(true);
            }
            if (pCurrent->isExecuteMsg() && pCurrent->mpChild != nullptr) {
                if (pCurrent->isUpdateParentMatrix() || pCurrent->isUpdateMatrix()) {
                    for (cGUIInstance* pChild = pCurrent->mpChild; pChild != nullptr; pChild = pChild->mpNext) {
                        pChild->setUpdateMatrix(true);
                        pChild->setUpdateParentMatrix(true);
                    }
                }
                pParent = pCurrent;
                pCurrent = pCurrent->mpChild;
                continue;
            }
        }
        if (pCurrent->mpNext != nullptr) {
            if (pCurrent->isExecuteMsg()) {
                pCurrent->setUpdateMatrixOld(pCurrent->isUpdateMatrix());
                pCurrent->setUpdateMatrix(false);
                pCurrent->setUpdateParentMatrix(false);
                pCurrent->setExecuteMsg(false);
            }
            pCurrent = pCurrent->mpNext;
            backParent = false;
        } else {
            if (pCurrent->isExecuteMsg()) {
                pCurrent->setUpdateMatrixOld(pCurrent->isUpdateMatrix());
                pCurrent->setUpdateMatrix(false);
                pCurrent->setUpdateParentMatrix(false);
                pCurrent->setExecuteMsg(false);
            }
            pCurrent = pCurrent->mpParent;
            if (pCurrent == nullptr) {
                break;
            }
            pParent = pCurrent->mpParent;
            backParent = true;
        }
    } while (pCurrent != this);
    setUpdateMatrix(false);
    setUpdateParentMatrix(false);
    setExecuteMsg(false);
}

u32 cGUIInstance::msgCheckHit(const MtVector3& pt, bool checkMouseReaction, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) {
    if (getDTI().getID() == cGUIInstScissorMask::DTI.getID()) {
        if (!checkHit(pt, ratio, pRay, pInvViewMat)) {
            return 0xFFFFFFFF;
        }
    }
    cGUIInstance* pChild = mpChild;
    cGUIInstance* pEnd = nullptr;
    while (pChild != pEnd) {
        if (pChild->mpNext == pEnd) {
            if (pChild->isExecute() && pChild->isVisible()) {
                u32 id = pChild->msgCheckHit(pt, checkMouseReaction, ratio, pRay, pInvViewMat);
                if (id != 0xFFFFFFFF) {
                    return id;
                }
                if (!checkMouseReaction || pChild->isMouseReaction()) {
                    if (pChild->checkHit(pt, ratio, pRay, pInvViewMat)) {
                        return pChild->mId;
                    }
                }
            }
            pEnd = pChild;
            pChild = mpChild;
        } else {
            pChild = pChild->mpNext;
        }
    }
    return 0xFFFFFFFF;
}

void cGUIInstance::setExecuteTree(bool e) {
    setExecute(e);
    cGUIInstance* pChild = mpChild;
    while (pChild != nullptr) {
        pChild->setExecuteTree(e);
        pChild = pChild->mpNext;
    }
}

void cGUIInstance::addChild(cGUIInstance* pInstance) {
    if (pInstance != nullptr) {
        pInstance->mpParent = this;
    }
    cGUIInstance* v0_0;
    if (mpChild == nullptr) {
        mpChild = pInstance;
        mAttr = mAttr | 0x40000u;
        return;
    } else {
        v0_0 = mpChild;
    }
    for (;;) {
        if (v0_0->mpNext != nullptr) {
            v0_0 = v0_0->mpNext;
        } else {
            break;
        }
    }
    v0_0->mpNext = pInstance;
    mAttr = mAttr | 0x40000u;
}

cGUIInstance* cGUIInstance::getInstanceFromId(u32 id) {
    cGUIInstance* v1_0;
    if (mId == id) {
        v1_0 = this;
    } else {
        for (cGUIInstance* pChild = mpChild;;) {
            if (pChild == nullptr) {
                v1_0 = nullptr;
                break;
            } else {
                cGUIInstance* pInstance = pChild->getInstanceFromId(id);
                if (pInstance != nullptr) {
                    v1_0 = pInstance;
                    break;
                } else {
                    pChild = pChild->mpNext;
                }
            }
        }
    }
    return v1_0;
}

cGUIInstance* cGUIInstance::getDuplicateInstanceFromId(u32 id) const {
    if (mDuplicateId == id) {
        return const_cast<cGUIInstance*>(this);
    }
    for (cGUIInstance* pChild = mpChild; pChild != nullptr; pChild = pChild->mpNext) {
        cGUIInstance* pInstance = pChild->getDuplicateInstanceFromId(id);
        if (pInstance != nullptr) {
            return pInstance;
        }
    }
    return nullptr;
}

MtRect cGUIInstance::getBoundingBox2D() const {
    MtAABB box(getBoundingBox3D(static_cast<const MtMatrix*>(nullptr)));
    return MtRect(static_cast<int>(box.minpos.x), static_cast<int>(box.minpos.y), static_cast<int>(box.maxpos.x), static_cast<int>(box.maxpos.y));
}

MtAABB cGUIInstance::getBoundingBox3D(const MtMatrix* pInvViewMat) const {
    MtAABB box = calcBoundingBox(pInvViewMat);
    for (cGUIInstance* pChild = mpChild; pChild != nullptr; pChild = pChild->mpNext) {
        if (pChild->isExecute() && pChild->isVisible()) {
            MtAABB b = pChild->getBoundingBox3D(pInvViewMat);
            if (b.minpos != MtVector3::Zero || b.maxpos != MtVector3::Zero) {
                box.inflate(b);
            }
        }
    }
    return box;
}

void cGUIInstance::calcBillboardMatrix(MtMatrix& mat, const u32 type, const MtMatrix* pInvViewMat) const {
    if (pInvViewMat == nullptr) {
        mat = mpUnit->getWorldMatrix(0);
        return;
    }
    switch (type) {
    case 1: {
        MtMatrix wmat = mMat * mpUnit->getWorldMatrix(0);
        MtVector3 scale(wmat.m[0].length(), wmat.m[1].length(), wmat.m[2].length());
        mat.m[0][0] = pInvViewMat->m[0][0] * scale.x;
        mat.m[0][1] = pInvViewMat->m[0][1] * scale.x;
        mat.m[0][2] = pInvViewMat->m[0][2] * scale.x;
        mat.m[0][3] = 0.0f;
        mat.m[1][0] = pInvViewMat->m[1][0] * scale.y;
        mat.m[1][1] = pInvViewMat->m[1][1] * scale.y;
        mat.m[1][2] = pInvViewMat->m[1][2] * scale.y;
        mat.m[1][3] = 0.0f;
        mat.m[2][0] = pInvViewMat->m[2][0] * scale.z;
        mat.m[2][1] = pInvViewMat->m[2][1] * scale.z;
        mat.m[2][2] = pInvViewMat->m[2][2] * scale.z;
        mat.m[2][3] = 0.0f;
        mat.m[3] = wmat.m[3];
        break;
    }
    case 2: {
        MtMatrix wmat = mMat * mpUnit->getWorldMatrix(0);
        MtVector3 scale(wmat.m[0].length(), wmat.m[1].length(), wmat.m[2].length());
        mat.setScale(scale);
        MtMatrix view;
        MtVector3 axisX = MtVector3::AxisY.outerProduct(pInvViewMat->m[2]);
        axisX = axisX.normalizeFast();
        MtVector3 axisZ = axisX.outerProduct(MtVector3::AxisY);
        axisZ = axisZ.normalizeFast();
        view.m[0] = MtVector4(axisX, 0.0f);
        view.m[1] = MtVector4(MtVector3::AxisY, 0.0f);
        view.m[2] = MtVector4(axisZ, 0.0f);
        view.m[3] = MtVector4::Identity;
        mat *= view;
        mat.m[3] = wmat.m[3];
        break;
    }
    }
}

MtAABB cGUIInstance::calcBoundingBox(const MtMatrix* pInvViewMat) const {
    MtVector3 t0(mMat.m[3]);
    return MtAABB(t0, t0);
}

void cGUIInstance::setupParent() {
    for (cGUIInstance* pChild = mpChild;;) {
        if (pChild == nullptr) {
            break;
        } else {
            pChild->mpParent = this;
            pChild->setupParent();
            pChild = pChild->mpNext;
        }
    }
}

MtObject* cGUIInstRoot::MyDTI::newInstance() const {
    return new (16u) cGUIInstRoot;
}

void* cGUIInstRoot::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cGUIInstRoot::DTI)->memAlloc(sz, align, cGUIInstRoot::DTI.mID);
}

cGUIInstRoot::cGUIInstRoot() {
    mAttr |= ATTR_EXECUTE;
}

MtUI* cGUIInstRoot::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstRoot::createProperty(MtPropertyList& s) {
    this->cGUIInstance::createProperty(s);
    if (MtProperty* t1 = s.find("Mouse Reaction")) {
        t1->mAttr |= MtProperty::ATTR_READONLY;
    }
    if (MtProperty* t4 = s.find("Play")) {
        t4->mAttr |= MtProperty::ATTR_READONLY;
    }
    if (MtProperty* t7 = s.find("Priority")) {
        t7->mAttr |= MtProperty::ATTR_READONLY;
    }
    if (MtProperty* t10 = s.find("Visible")) {
        t10->mAttr |= MtProperty::ATTR_READONLY;
    }
    s << MtProperty(static_cast<MtObject*>(this), "Event00", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Event01", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 1u);
    s << MtProperty(static_cast<MtObject*>(this), "Event02", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "Event03", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "Event04", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "Event05", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "Event06", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 6u);
    s << MtProperty(static_cast<MtObject*>(this), "Event07", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 7u);
    s << MtProperty(static_cast<MtObject*>(this), "Event08", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 8u);
    s << MtProperty(static_cast<MtObject*>(this), "Event09", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 9u);
    s << MtProperty(static_cast<MtObject*>(this), "Event10", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 10u);
    s << MtProperty(static_cast<MtObject*>(this), "Event11", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 11u);
    s << MtProperty(static_cast<MtObject*>(this), "Event12", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 12u);
    s << MtProperty(static_cast<MtObject*>(this), "Event13", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 13u);
    s << MtProperty(static_cast<MtObject*>(this), "Event14", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 14u);
    s << MtProperty(static_cast<MtObject*>(this), "Event15", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 15u);
}

void cGUIInstRoot::triggerEvent(u32 eventNo) {
    uGUI* t0 = mpUnit;
    if (t0 == nullptr) {
        return;
    }
    nGUI::FLOW* t1 = t0->getPlayingFlow();
    if (t1 == nullptr) {
        return;
    }
    t0->callbackFlowEvent(t1->id, eventNo);
}

void cGUIInstRoot::calcMatrix(const MtMatrix& wmat) {
    if ((mAttr & 0x10000u) == 0) {
        return;
    }
    mMat.m[0].x = wmat.m[0].x;
    mMat.m[0].y = wmat.m[0].y;
    mMat.m[0].z = wmat.m[0].z;
    mMat.m[0].w = wmat.m[0].w;
    mMat.m[1] = wmat.m[1];
    mMat.m[2] = wmat.m[2];
    mMat.m[3] = wmat.m[3];
}

MtObject* cGUIInstNull::MyDTI::newInstance() const {
    return new (16u) cGUIInstNull;
}

void* cGUIInstNull::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIInstNull::cGUIInstNull() {
    mDrawPass = 0;
    mDepthState = 0;
    mAlignment = 0;
    mColorControl = 2;
    mResolutionAdjust = 0;
    mParentResolutionAdjust = 1;
    mReferencePosition = 1;
    mReferenceRotation = 1;
    mReferenceScaleX = 3;
    mReferenceScaleY = 3;
    mReferenceScaleZ = 3;
    mAmbientColor.rgba = 0;
    mColorScale = MtVector4(1.0f, 1.0f, 1.0f, 1.0f);
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mPosition.w = 0.0f;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mScale.w = 0.0f;
    mRotation.x = 0.0f;
    mRotation.y = 0.0f;
    mRotation.z = 0.0f;
    mRotation.w = 0.0f;
}

cGUIInstScissorMask::~cGUIInstScissorMask() {
    DDON_STUB("cGUIInstScissorMask::~cGUIInstScissorMask")
    /* stub */
}

cGUIInstNull::~cGUIInstNull() {
}

MtUI* cGUIInstNull::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstNull::createProperty(MtPropertyList& s) {
    this->cGUIInstance::createProperty(s);
    if (cGUIInstNull::DTI == getDTI()) {
        s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "DrawPass", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getDrawPass), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setDrawPass), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
        s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "DepthState", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getDepthState), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setDepthState), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    }
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Alignment", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getAlignment), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setAlignment), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    if (getDTI().getID() == cGUIInstNull::DTI.getID()) {
        s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ResolutionAdjust", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getResolutionAdjust), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setResolutionAdjust), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    }
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ReferencePosition", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::isReferencePosition), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setReferencePosition), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ReferenceRotation", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::isReferenceRotation), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setReferenceRotation), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ReferenceScaleX", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getReferenceScaleX), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setReferenceScaleX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ReferenceScaleY", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getReferenceScaleY), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setReferenceScaleY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ReferenceScaleZ", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getReferenceScaleZ), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setReferenceScaleZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "PosX", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getPositionX), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setPositionX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "PosY", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getPositionY), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setPositionY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "PosZ", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getPositionZ), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setPositionZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "SclX", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getScaleX), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setScaleX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "SclY", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getScaleY), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setScaleY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "SclZ", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getScaleZ), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setScaleZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RotationX", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getRotationX), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setRotationX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RotationY", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getRotationY), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setRotationY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RotationZ", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getRotationZ), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setRotationZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Rotation", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getRotationZ), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setRotationZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ColorControl", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getColorControl), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setColorControl), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR4, "ColorScale", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getColorScale), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setColorScale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "AmbientColor", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getAmbientColor), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setAmbientColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Saturation", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getSaturation), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setSaturation), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b71630 __attribute__((used)) = &cGUIInstNull::getDrawPass;

static auto ddon_emit_0x01b71640 __attribute__((used)) = &cGUIInstNull::setDrawPass;

static auto ddon_emit_0x01b71660 __attribute__((used)) = &cGUIInstNull::getDepthState;

static auto ddon_emit_0x01b71670 __attribute__((used)) = &cGUIInstNull::setDepthState;

static auto ddon_emit_0x01b71690 __attribute__((used)) = &cGUIInstNull::getAlignment;

void cGUIInstNull::setAlignment(u32 align) {
    if (mAlignment == align) {
        return;
    }
    mAlignment = align;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b716a0 __attribute__((used)) = &cGUIInstNull::getResolutionAdjust;

static auto ddon_emit_0x01b716b0 __attribute__((used)) = &cGUIInstNull::isReferencePosition;

void cGUIInstNull::setReferencePosition(bool v) {
    if (isReferencePosition() == v) {
        return;
    }
    mReferencePosition = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0x5a) |= 1;
}

static auto ddon_emit_0x01b716c0 __attribute__((used)) = &cGUIInstNull::isReferenceRotation;

void cGUIInstNull::setReferenceRotation(bool v) {
    if (isReferenceRotation() == v) {
        return;
    }
    mReferenceRotation = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0x5a) |= 1;
}

static auto ddon_emit_0x01b716d0 __attribute__((used)) = &cGUIInstNull::getReferenceScaleX;

void cGUIInstNull::setReferenceScaleX(u32 type) {
    if (mReferenceScaleX == type) {
        return;
    }
    mReferenceScaleX = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b716e0 __attribute__((used)) = &cGUIInstNull::getReferenceScaleY;

void cGUIInstNull::setReferenceScaleY(u32 type) {
    if (mReferenceScaleY == type) {
        return;
    }
    mReferenceScaleY = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b716f0 __attribute__((used)) = &cGUIInstNull::getReferenceScaleZ;

void cGUIInstNull::setReferenceScaleZ(u32 type) {
    if (mReferenceScaleZ == type) {
        return;
    }
    mReferenceScaleZ = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71700 __attribute__((used)) = &cGUIInstNull::getPositionX;

void cGUIInstNull::setPositionX(f32 v) {
    if (mPosition.x == v) {
        return;
    }
    mPosition.x = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71710 __attribute__((used)) = &cGUIInstNull::getPositionY;

void cGUIInstNull::setPositionY(f32 v) {
    if (mPosition.y == v) {
        return;
    }
    mPosition.y = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71720 __attribute__((used)) = &cGUIInstNull::getPositionZ;

void cGUIInstNull::setPositionZ(f32 v) {
    if (mPosition.z == v) {
        return;
    }
    mPosition.z = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71730 __attribute__((used)) = &cGUIInstNull::getScaleX;

void cGUIInstNull::setScaleX(f32 v) {
    if (mScale.x == v) {
        return;
    }
    mScale.x = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71740 __attribute__((used)) = &cGUIInstNull::getScaleY;

void cGUIInstNull::setScaleY(f32 v) {
    if (mScale.y == v) {
        return;
    }
    mScale.y = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71750 __attribute__((used)) = &cGUIInstNull::getScaleZ;

void cGUIInstNull::setScaleZ(f32 v) {
    if (mScale.z == v) {
        return;
    }
    mScale.z = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71760 __attribute__((used)) = &cGUIInstNull::getRotationX;

void cGUIInstNull::setRotationX(f32 v) {
    if (mRotation.x == (0.017453294f * v)) {
        return;
    }
    mRotation.x = 0.017453294f * v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71780 __attribute__((used)) = &cGUIInstNull::getRotationY;

void cGUIInstNull::setRotationY(f32 v) {
    if (mRotation.y == (0.017453294f * v)) {
        return;
    }
    mRotation.y = 0.017453294f * v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b717a0 __attribute__((used)) = &cGUIInstNull::getRotationZ;

void cGUIInstNull::setRotationZ(f32 v) {
    if (mRotation.z == (0.017453294f * v)) {
        return;
    }
    mRotation.z = 0.017453294f * v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b717c0 __attribute__((used)) = &cGUIInstNull::getColorControl;

void cGUIInstNull::setColorControl(u32 type) {
    if (mColorControl == type) {
        return;
    }
    mColorControl = type;
}

static auto ddon_emit_0x01b717d0 __attribute__((used)) = &cGUIInstNull::getColorScale;

void cGUIInstNull::setColorScale(const MtVector4& color) {
    mColorScale = color;
}

MtColor cGUIInstNull::getAmbientColor() const {
    MtColor result;
    result.rgba = mAmbientColor.rgba;
    return result;
}

void cGUIInstNull::setAmbientColor(const MtColor& color) {
    mAmbientColor.rgba = color.rgba;
}

static auto ddon_emit_0x01b71800 __attribute__((used)) = &cGUIInstNull::getSaturation;

static auto ddon_emit_0x01b71810 __attribute__((used)) = &cGUIInstNull::setSaturation;

void cGUIInstNull::setResolutionAdjust(u32 type) {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144);
    if (mResolutionAdjust != type) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144) = ((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu);
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
        setChildResolutionAdjust(static_cast<cGUIInstance*>(this), (((((((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu)) >> 16) & 15u) == 0) ? (t0 >> 20) : ((((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu)) >> 16)) & 15u);
    }
}

void cGUIInstNull::setChildResolutionAdjust(cGUIInstance* pInstance, u32 type) {
    if (pInstance->mpChild != nullptr) {
        cGUIInstance* pChild = pInstance->mpChild;
        const MtDTI* v1_0;
        for (;;) {
            const MtDTI& t0 = pChild->getDTI();
            MT_CTSTR v1_1 = cGUIInstNull::DTI.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 != v1_0->mName) {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        setChildResolutionAdjust(pChild, type);
                        break;
                    }
                } else {
                    cGUIInstNull* pInstNull = static_cast<cGUIInstNull*>(pChild);
                    pInstNull->setParentResolutionAdjust(type);
                    if ((pInstNull->mResolutionAdjust & 15u) == 0) {
                        setChildResolutionAdjust(pChild, type);
                    }
                    break;
                }
            }
            if (pChild->mpNext != nullptr) {
                pChild = pChild->mpNext;
            } else {
                break;
            }
        }
    }
}

void cGUIInstNull::setPosition(const MtVector4& pos) {
    if ((mPosition.x != pos.x) || ((mPosition.y != pos.y) || ((mPosition.z != pos.z) || (mPosition.w != pos.w)))) {
        mPosition = pos;
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
    }
}

void cGUIInstNull::beginDraw(nGUI::Draw& drawObj) {
    switch (mColorControl) {
        case 0:
            if (mColorScale != MtVector4::One || mAmbientColor.rgba != 0) {
                MtVector4 ambientColor(static_cast<u32>(mAmbientColor.r) * (1.0f / 255.0f), static_cast<u32>(mAmbientColor.g) * (1.0f / 255.0f), static_cast<u32>(mAmbientColor.b) * (1.0f / 255.0f), static_cast<u32>(mAmbientColor.a) * (1.0f / 255.0f));
                drawObj.pushColorConstantBuffer(mColorScale, ambientColor);
            }
            break;
        case 1:
            drawObj.setColorAttribute(true, mColorScale.w);
            break;
    }
}

void cGUIInstNull::draw(nGUI::Draw& drawObj) {
    setCDrawPass(drawObj);
}

void cGUIInstNull::setCDrawPass(nGUI::Draw& drawObj) {
    bool isChange = drawObj.setDrawPass(mDrawPass);
    if (isChange && !is3D()) {
        if (drawObj.getNDrawPass() == nDraw::PASS_SCREEN) {
            drawObj.getDraw()->setDrawPriority((getUnit()->getScreenLayer() << 20) + getUnit()->getPriority());
        }
    }
    drawObj.setDepthState(mDepthState);
}

void cGUIInstNull::endDraw(nGUI::Draw& drawObj) {
    if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 144)) >> 12) & 15u) == 1) {
        drawObj.setColorAttribute(false, 0.0f);
    } else {
        if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 144)) >> 12) & 15u) == 0) {
            if (!((mColorScale.x == MtVector4::One.x) && ((mColorScale.y == MtVector4::One.y) && ((mColorScale.z == MtVector4::One.z) && ((mColorScale.w == MtVector4::One.w) && (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 144)) >> 32) == 0)))))) {
                drawObj.popColorConstantBuffer();
            }
        }
    }
}

void cGUIInstNull::calcMatrix(const MtMatrix& wmat) {
    if (!(mAttr & ATTR_UPDATE_MATRIX)) {
        return;
    }
    MtMatrix pmat = MtMatrix::Identity;
    MtMatrix lmat;
    lmat.setRotTransXYZ(mRotation, mPosition);
    if (isReferencePosition()) {
        MtVector3 pos;
        if (is3D() || getAlignment() == nGUI::ALIGNMENT_NONE) {
            pos = wmat.m[3];
        } else {
            const MtVector2& alignmentPos = mpUnit->getAlignmentPosition(static_cast<nGUI::ALIGNMENT>(getAlignment()));
            pos.x = alignmentPos.x;
            pos.y = alignmentPos.y;
            pos.z = 0.0f;
        }
        pmat.setTranslate(pos);
    }
    MtVector4 parentScale(wmat.m[0].length(), wmat.m[1].length(), wmat.m[2].length(), 1.0f);
    if (isReferenceRotation()) {
        if (__builtin_fabsf(parentScale.x) < 1.1920929e-07f) {
            pmat.m[0] = wmat.m[0];
        } else {
            pmat.m[0] = wmat.m[0] * (1.0f / parentScale.x);
        }
        if (__builtin_fabsf(parentScale.y) < 1.1920929e-07f) {
            pmat.m[1] = wmat.m[1];
        } else {
            pmat.m[1] = wmat.m[1] * (1.0f / parentScale.y);
        }
        if (__builtin_fabsf(parentScale.z) < 1.1920929e-07f) {
            pmat.m[2] = wmat.m[2];
        } else {
            pmat.m[2] = wmat.m[2] * (1.0f / parentScale.z);
        }
    }
    if (!is3D()) {
        const MtVector2& parentResolutionScale = mpUnit->getResolutionAdjustScale(static_cast<nGUI::RESOLUTION_ADJUST>(getParentResolutionAdjust()));
        parentScale.x /= parentResolutionScale.x;
        parentScale.y /= parentResolutionScale.y;
    }
    MtVector4 offsetScale;
    MtVector4 objectScale;
    nGUI::calcScale(offsetScale.x, objectScale.x, mScale.x, parentScale.x, static_cast<nGUI::SCALING_TYPE>(getReferenceScaleX()));
    nGUI::calcScale(offsetScale.y, objectScale.y, mScale.y, parentScale.y, static_cast<nGUI::SCALING_TYPE>(getReferenceScaleY()));
    nGUI::calcScale(offsetScale.z, objectScale.z, mScale.z, parentScale.z, static_cast<nGUI::SCALING_TYPE>(getReferenceScaleZ()));
    offsetScale.w = 1.0f;
    lmat.m[0] *= objectScale.x;
    lmat.m[1] *= objectScale.y;
    lmat.m[2] *= objectScale.z;
    if (!is3D()) {
        const MtVector2& resolutionScale = mpUnit->getResolutionAdjustScale(static_cast<nGUI::RESOLUTION_ADJUST>(getValidResolutionAdjust()));
        offsetScale.x *= resolutionScale.x;
        offsetScale.y *= resolutionScale.y;
    }
    lmat.m[3] *= offsetScale;
    mMat = lmat * pmat;
    if (!is3D()) {
        const MtVector2& resolutionScale = mpUnit->getResolutionAdjustScale(static_cast<nGUI::RESOLUTION_ADJUST>(getValidResolutionAdjust()));
        mMat.m[0] *= resolutionScale.x;
        mMat.m[1] *= resolutionScale.y;
    }
}

MtObject* cGUIInstScissorMask::MyDTI::newInstance() const {
    return new (16u) cGUIInstScissorMask;
}

void* cGUIInstScissorMask::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIInstScissorMask::cGUIInstScissorMask() : mSize(128, 128) {
    *reinterpret_cast<volatile u32*>(reinterpret_cast<u8*>(this) + 0xe0) |= 3u;
}

MtUI* cGUIInstScissorMask::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstScissorMask::createProperty(MtPropertyList& s) {
    this->cGUIInstNull::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Enable", reinterpret_cast<MT_MFUNC>(&::cGUIInstScissorMask::isEnableScissor), reinterpret_cast<MT_MFUNC>(&::cGUIInstScissorMask::setEnableScissor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_SIZE, "Size", reinterpret_cast<MT_MFUNC>(&::cGUIInstScissorMask::getSize), reinterpret_cast<MT_MFUNC>(&::cGUIInstScissorMask::setSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool cGUIInstScissorMask::isEnableScissor() const {
    return static_cast<bool>((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 224)) & 1u);
}

void cGUIInstScissorMask::setEnableScissor(bool v) {
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 224) = static_cast<unsigned int>(static_cast<unsigned long>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 224)) & 0xFFFFFFFEu) | static_cast<unsigned long>(v));
}

static auto ddon_emit_0x01b71860 __attribute__((used)) = &cGUIInstScissorMask::getSize;

void cGUIInstScissorMask::setSize(const MtSize& size) {
    if (size.wh == mSize.wh) {
        return;
    }
    mSize.w = static_cast<s32>(static_cast<unsigned int>(size.wh));
    mSize.h = size.h;
    mUpdateSize = 1;
}

void cGUIInstScissorMask::calcMatrix(const MtMatrix& wmat) {
    cGUIInstNull::calcMatrix(wmat);
    if (mUpdateSize || isUpdateMatrix()) {
        calcScissorMask(mScissorRect);
        mUpdateSize = 0;
    }
}

void cGUIInstScissorMask::beginDraw(nGUI::Draw& drawObj) {
    mEnabledScissor = drawObj.isEnableScissor();
    drawObj.setEnableScissor(true);
    drawObj.getScissorRect(mParentScissorRect);
    MtRect rect = mScissorRect;
    if (!mParentScissorRect.isEmpty()) {
        rect &= mParentScissorRect;
    }
    drawObj.setScissorRect(rect);
}

void cGUIInstScissorMask::endDraw(nGUI::Draw& drawObj) {
    if (mEnableScissor) {
        drawObj.setEnableScissor(mEnabledScissor);
        drawObj.setScissorRect(mParentScissorRect);
    }
}

bool cGUIInstScissorMask::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const {
    if (is3D()) {
        return false;
    }
    MtRect rect;
    calcScissorMask(rect);
    if (ratio != 1.0f) {
        f32 x = (rect.w() * ratio - rect.w()) * 0.5f;
        f32 y = (rect.h() * ratio - rect.h()) * 0.5f;
        rect.inflate(static_cast<s32>(x), static_cast<s32>(y));
    }
    MtPoint pos(static_cast<s32>(pt.x), static_cast<s32>(pt.y));
    return rect.intersect(pos);
}

MtObject* cGUIInstAnimation::MyDTI::newInstance() const {
    return new (16u) cGUIInstAnimation;
}

void* cGUIInstAnimation::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIInstAnimation::cGUIInstAnimation() : mCurrentFrame(0.0f), mStopFrame(-1.0f), mMaskType(0), mBillboard(0), mFoundation(0), mSpeed(1.0f), mResourceId(0xffffffff), mAnimationId(0xffffffff), mpObject(nullptr), mpObjRoot(nullptr) {
    mAttr |= ATTR_PLAYABLE;
    mDeleteGUIObject = 1;
    mDelete_pObjectBuffer = 1;
}

cGUIInstAnimation::~cGUIInstAnimation() {
    if (mDeleteGUIObject) {
        if (mpObjRoot != nullptr) {
            delete mpObjRoot;
            mpObjRoot = nullptr;
        }
    }
    if (mDelete_pObjectBuffer) {
        if (mpObject != nullptr) {
            memFree(mpObject);
            mpObject = nullptr;
        }
    }
}

MtUI* cGUIInstAnimation::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstAnimation::createProperty(MtPropertyList& s) {
    this->cGUIInstNull::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ResourceId", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getResourceId), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setResourceId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "AnimationId", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getAnimationId), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setAnimationId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "SequenceId", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getSequenceId), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setSequenceId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Speed", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getSpeed), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setSpeed), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Mask", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getMaskType), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setMaskType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Foundation", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::isFoundation), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setFoundation), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Billboard", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getBillboard), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setBillboard), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b71880 __attribute__((used)) = &cGUIInstAnimation::getResourceId;

void cGUIInstAnimation::setResourceId(u32 id) {
    if (mResourceId == id) {
        return;
    }
    mResourceId = id;
    if (mpObjRoot == nullptr) {
        return;
    }
    u32 animationId = mAnimationId;
    if (animationId != 0xFFFFFFFFu) {
        if ((mDeleteGUIObject & 1u) != 0) {
            delete mpObjRoot;
            mpObjRoot = nullptr;
        }
        if ((mDelete_pObjectBuffer & 1u) != 0) {
            cGUIObject* * t0 = mpObject;
            if (t0 != nullptr) {
                MtMemoryAllocator::getAllocator(cGUIInstance::DTI)->memFree(static_cast<void*>(t0));
                mpObject = nullptr;
            }
            mAnimationId = 0xFFFFFFFF;
            setAnimationId(animationId);
        } else {
            mAnimationId = 0xFFFFFFFF;
            setAnimationId(animationId);
        }
    } else {
        setAnimationId(animationId);
    }
}

static auto ddon_emit_0x01b71890 __attribute__((used)) = &cGUIInstAnimation::getAnimationId;

void cGUIInstAnimation::setAnimationId(u32 id) {
    if (mAnimationId == id && mpObjRoot != nullptr) {
        return;
    }
    if (isDeleteGUIObject()) {
        if (mpObjRoot != nullptr) {
            delete mpObjRoot;
            mpObjRoot = nullptr;
        }
    }
    if (isDeleteObjectBuffer()) {
        if (mpObject != nullptr) {
            memFree(mpObject);
            mpObject = nullptr;
        }
    }
    mAnimationId = id;
    if (id == 0xFFFFFFFF) {
        return;
    }
    rGUI* pResource = getAnimationResource();
    if (pResource == nullptr) {
        return;
    }
    bool IsAllocByPlacementNew = false;
    mpObjRoot = createAnimation(mpUnit, pResource, id, mpObject, IsAllocByPlacementNew);
    setDeleteObjectBuffer(!IsAllocByPlacementNew);
    if (mpObjRoot == nullptr) {
        return;
    }
    if (mpUnit->mIsPlacementNewMode) {
        setDeleteGUIObject(false);
    }
    mpObjRoot->setInstanceId(mId);
    if (mpObjRoot != nullptr) {
        mpObjRoot->setParentResolutionAdjust(getValidResolutionAdjust());
    }
}

u32 cGUIInstAnimation::getSequenceId() const {
    if (mpObjRoot != nullptr) {
        if (mpObjRoot->mpPlayingSequence != nullptr) {
            return mpObjRoot->mpPlayingSequence->id;
        } else {
            return 0xFFFFFFFF;
        }
    } else {
        return 1;
    }
}

void cGUIInstAnimation::setSequenceId(u32 id) {
    if (mpObjRoot == nullptr) {
        return;
    }
    if (mpObjRoot->mpPlayingSequence != nullptr) {
        if (mpObjRoot->mpPlayingSequence->id != id) {
            mpObjRoot->setSequenceId(id);
            mCurrentFrame = 0.0f;
        }
    } else {
        if (id != 0xFFFFFFFFu) {
            mpObjRoot->setSequenceId(id);
            mCurrentFrame = 0.0f;
        }
    }
}

static auto ddon_emit_0x01b718a0 __attribute__((used)) = &cGUIInstAnimation::getSpeed;

static auto ddon_emit_0x01b718b0 __attribute__((used)) = &cGUIInstAnimation::setSpeed;

static auto ddon_emit_0x01b718c0 __attribute__((used)) = &cGUIInstAnimation::getMaskType;

static auto ddon_emit_0x01b718d0 __attribute__((used)) = &cGUIInstAnimation::setMaskType;

static auto ddon_emit_0x01b718f0 __attribute__((used)) = &cGUIInstAnimation::isFoundation;

static auto ddon_emit_0x01b71900 __attribute__((used)) = &cGUIInstAnimation::setFoundation;

static auto ddon_emit_0x01b71920 __attribute__((used)) = &cGUIInstAnimation::getBillboard;

void cGUIInstAnimation::setBillboard(u32 type) {
    if (mBillboard == type) {
        return;
    }
    mBillboard = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

void cGUIInstAnimation::createEventProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Frame Reset", static_cast<MT_MFUNC>(&::cGUIInstAnimation::resetCurrentFrame), 0u);
}

void cGUIInstAnimation::init() {
    cGUIInstance::init();
    mCurrentFrame = -1.0f;
    mStopFrame = -1.0f;
    if (mpObjRoot != nullptr) {
        mpObjRoot->msgInit();
    }
}

void cGUIInstAnimation::clear() {
    mAnimationId = 0xFFFFFFFF;
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232)) >> 8) & 2u) != 0) {
        if (mpObjRoot != nullptr) {
            delete mpObjRoot;
            mpObjRoot = nullptr;
        }
    }
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232)) >> 8) & 4u) != 0) {
        cGUIObject* * t0 = mpObject;
        if (t0 != nullptr) {
            MtMemoryAllocator::getAllocator(cGUIInstance::DTI)->memFree(static_cast<void*>(t0));
            mpObject = nullptr;
        }
    } else {
        mpObject = nullptr;
    }
}

cGUIObjRoot* cGUIInstAnimation::createAnimation(uGUI* pUnit, rGUI* pResource, u32 animationId, cGUIObject* * & pObjectTable, bool& IsAllocByPlacementNew) {
    nGUI::ANIMATION* prAnimation = pResource->getAnimation(animationId);
    if (prAnimation == nullptr) {
        return nullptr;
    }
    u32 objectNum = prAnimation->objectNum;
    nGUI::OBJECT* prObject = &pResource->getObjectAdrs()[prAnimation->objectIndex];
    pObjectTable = static_cast<cGUIObject**>(pUnit->allocBufferForDuplicateInstance(sizeof(cGUIObject*) * objectNum));
    if (pObjectTable != nullptr) {
        IsAllocByPlacementNew = true;
    } else {
        IsAllocByPlacementNew = false;
        pObjectTable = static_cast<cGUIObject**>(memAlloc(sizeof(cGUIObject*) * objectNum));
    }
    nGUI::PARAM_WORK* pParamWork = nullptr;
    cGUIObjRoot* pObjRoot = nullptr;
    for (u32 i = 0; i < objectNum; i++) {
        pObjectTable[i] = pUnit->allocGUIObject(prObject->pDti);
        if (pObjectTable[i] == nullptr) {
            pObjectTable[i] = static_cast<cGUIObject*>(prObject->pDti != nullptr ? prObject->pDti->newInstance() : cGUIObjNull::DTI.newInstance());
        }
        pObjectTable[i]->setUnit(pUnit);
        if (i == 0) {
            pObjRoot = static_cast<cGUIObjRoot*>(pObjectTable[i]);
            pObjRoot->setObject(prAnimation, pObjectTable);
            pObjRoot->setSequence(prAnimation->sequenceNum, prAnimation->pSequence);
            pObjRoot->setAnimationId(animationId);
            pParamWork = pObjRoot->getParamWorkTop();
        }
        pObjectTable[i]->set3D((pResource->mAttr & rGUI::ATTR_3D) != 0);
        pObjectTable[i]->setResource(pResource);
        pObjectTable[i]->setObjectInfo(prObject, pParamWork);
        pObjectTable[i]->setId(prObject->id);
        pParamWork += prObject->animateParamNum;
        prObject++;
    }
    prObject = &pResource->getObjectAdrs()[prAnimation->objectIndex];
    for (u32 i = 0; i < objectNum; i++) {
        if (prObject->childIndex != 0xFFFFFFFF) {
            pObjectTable[i]->setChild(pObjectTable[prObject->childIndex - prAnimation->objectIndex]);
        }
        if (prObject->nextIndex != 0xFFFFFFFF) {
            pObjectTable[i]->setNext(pObjectTable[prObject->nextIndex - prAnimation->objectIndex]);
        }
        if (prObject->pExtendData != nullptr) {
            pObjectTable[i]->setExtendData(prObject->pExtendData);
        }
        prObject++;
    }
    return pObjRoot;
}

void cGUIInstAnimation::setCurrentFrame(f32 frame, bool changeFixFrame) {
    if (mpObjRoot == nullptr) {
        return;
    }
    if (mCurrentFrame == frame) {
        return;
    }
    mCurrentFrame = frame;
    setCurrentFrame(static_cast<cGUIObject*>(mpObjRoot), frame, changeFixFrame);
}

void cGUIInstAnimation::setCurrentFrame(cGUIObject* pObject, f32 frame, bool changeFixFrame) {
    pObject->setCurrentFrame(frame, changeFixFrame);
    const MtDTI& t0 = pObject->getDTI();
    MT_CTSTR v0_1 = cGUIObjChildAnimationRoot::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
    for (cGUIObject* pChild = pObject->mpChild;;) {
        if (pChild == nullptr) {
            break;
        } else {
            setCurrentFrame(pChild, frame, changeFixFrame);
            pChild = pChild->mpNext;
        }
    }
}

bool cGUIInstAnimation::isAnimationEnd() const {
    if (mpObjRoot != nullptr) {
        if (mStopFrame >= 0.0f) {
            if (mCurrentFrame >= mStopFrame) {
                return true;
            }
        } else {
            if (mpObjRoot->mpPlayingSequence != nullptr) {
                if (mCurrentFrame >= static_cast<float>(mpObjRoot->mpPlayingSequence->frameCount)) {
                    return true;
                }
            } else {
                if (mCurrentFrame >= 0.0f) {
                    return true;
                }
            }
        }
        return false;
    } else {
        return true;
    }
}

void cGUIInstAnimation::gotoAndPlay(f32 frame, bool changeFixFrame) {
    if (mpObjRoot == nullptr) {
        return;
    }
    mCurrentFrame = frame;
    setCurrentFrame(static_cast<cGUIObject*>(mpObjRoot), frame, changeFixFrame);
    mpObjRoot->msgPlay(0.0f, true);
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88)) | 2;
}

void cGUIInstAnimation::gotoAndStop(f32 frame, bool changeFixFrame) {
    if (mpObjRoot == nullptr) {
        return;
    }
    mCurrentFrame = frame;
    setCurrentFrame(static_cast<cGUIObject*>(mpObjRoot), frame, changeFixFrame);
    mpObjRoot->msgPlay(0.0f, true);
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88)) & 253;
}

u32 cGUIInstAnimation::getFrameCount() const {
    if (mpObjRoot != nullptr) {
        if (mpObjRoot->mpPlayingSequence != nullptr) {
            return mpObjRoot->mpPlayingSequence->frameCount;
        }
    }
    return 0;
}

void cGUIInstAnimation::setResolutionAdjust(u32 type) {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144);
    if (mResolutionAdjust == type) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144) = ((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu);
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
    setChildResolutionAdjust(static_cast<cGUIInstance*>(this), (((((((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu)) >> 16) & 15u) == 0) ? (t0 >> 20) : ((((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu)) >> 16)) & 15u);
    if (mpObjRoot == nullptr) {
        return;
    }
    mpObjRoot->setParentResolutionAdjust((mResolutionAdjust == 0) ? mParentResolutionAdjust : mResolutionAdjust);
}

void cGUIInstAnimation::play(f32 delta) {
    f32 j0;
    cGUIObjRoot* t0 = mpObjRoot;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = mSpeed;
    f32 t2 = mCurrentFrame;
    if (0.0f > t2) {
        mCurrentFrame = 0.0f;
        j0 = 0.0f;
    } else {
        float t3 = 65535.0f;
        if (t3 > t2) {
            mCurrentFrame = t2 + (t1 * delta);
            j0 = t2 + (t1 * delta);
        } else {
            j0 = t2;
        }
    }
    f32 t4 = mStopFrame;
    if (t4 >= 0.0f) {
        if (j0 >= t4) {
            setCurrentFrame(static_cast<cGUIObject*>(t0), t4, false);
            cGUIObjRoot* t5 = mpObjRoot;
            t5->msgPlay(0.0f, false);
            unsigned char t8 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88);
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88) = t8 & 253;
            mStopFrame = -1.0f;
        } else {
            t0->msgPlay(t1 * delta, false);
        }
    } else {
        t0->msgPlay(t1 * delta, false);
    }
}

void cGUIInstAnimation::beginDraw(nGUI::Draw& drawObj) {
    if (mAttr & ATTR_3D) {
        if (isFoundation()) {
            if ((drawObj.mAttr & 4) == 0) {
                drawObj.beginStencilMask(nGUI::MASK_TYPE_ON);
            }
        }
        cGUIInstNull::beginDraw(drawObj);
    } else {
        switch (getMaskType()) {
            case nGUI::MASK_TYPE_ON:
            case nGUI::MASK_TYPE_REVERSE:
            case nGUI::MASK_TYPE_ON_ADD:
            case nGUI::MASK_TYPE_REVERSE_ADD:
                if ((drawObj.mAttr & 4) == 0) {
                    drawObj.beginStencilMask(getMaskType());
                }
                break;
            case nGUI::MASK_TYPE_ALPHA:
            case nGUI::MASK_TYPE_ALPHA_ADD:
                drawObj.beginAlphaMask(getMaskType());
                break;
            case nGUI::MASK_TYPE_NONE:
                cGUIInstNull::beginDraw(drawObj);
                break;
        }
    }
}

__attribute__((weak)) void cGUIInstAnimation::draw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstAnimation::draw")
    /* stub */
}

void cGUIInstAnimation::drawFinaly(nGUI::Draw& drawObj) {
    if (is3D()) {
        if (isFoundation()) {
            drawObj.applyMask(nGUI::MASK_TYPE_ON);
            drawObj.setDepthState(1);
        }
    } else {
        drawObj.applyMask(mMaskType);
    }
}

void cGUIInstAnimation::endDraw(nGUI::Draw& drawObj) {
    if (is3D()) {
        if (isFoundation()) {
            drawObj.endMask(nGUI::MASK_TYPE_ON);
            drawObj.setDepthState(nGUI::DEPTH_TEST_WRITE);
        }
        cGUIInstNull::endDraw(drawObj);
    } else {
        if (mMaskType != nGUI::MASK_TYPE_NONE) {
            drawObj.endMask(mMaskType);
        } else {
            cGUIInstNull::endDraw(drawObj);
        }
    }
}

void cGUIInstAnimation::calcMatrix(const MtMatrix& wmat) {
    cGUIInstNull::calcMatrix(wmat);
    if (mpObjRoot == nullptr) {
        return;
    }
    if (isUpdateMatrix() || mpObjRoot->isUpdateRootMatrix()) {
        if (is3D()) {
            switch (mBillboard) {
                case nGUI::BILLBOARD_NONE:
                    mpObjRoot->msgCalcMatrix(mMat, isUpdateMatrix());
                    break;
                case nGUI::BILLBOARD_XYZ:
                    mpObjRoot->msgCalcMatrix(MtMatrix::Identity, isUpdateMatrix());
                    break;
                case nGUI::BILLBOARD_Y:
                    mpObjRoot->msgCalcMatrix(MtMatrix::Identity, isUpdateMatrix());
                    break;
            }
        } else {
            mpObjRoot->msgCalcMatrix(mMat, isUpdateMatrix());
        }
    }
}

void cGUIInstAnimation::invisible() {
    if (mpObjRoot == nullptr) {
        return;
    }
    mpObjRoot->msgInvisible();
}

bool cGUIInstAnimation::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const {
    if (mpObjRoot == nullptr) {
        return false;
    }
    u32 id = 0xffffffff;
    if (mAttr & ATTR_3D) {
        switch (mBillboard) {
        case nGUI::BILLBOARD_NONE:
            id = mpObjRoot->msgCheckHit(pt, ratio, pRay);
            break;
        case nGUI::BILLBOARD_XYZ:
        case nGUI::BILLBOARD_Y: {
            MtMatrix mat;
            calcBillboardMatrix(mat, mBillboard, pInvViewMat);
            mat = mat.inverse();
            MtVector3 normal = pRay[1].dir.transformNormal(mat);
            MtRay ray(pRay[1].from.transform(mat), normal.normalizeFast());
            id = mpObjRoot->msgCheckHit(pt, ratio, &ray);
            break;
        }
        }
    } else {
        id = mpObjRoot->msgCheckHit(pt, ratio, nullptr);
    }
    return id != 0xffffffff;
}

MtAABB cGUIInstAnimation::calcBoundingBox(const MtMatrix* pInvViewMat) const {
    if (mpObjRoot != nullptr) {
        if (mAttr & ATTR_3D) {
            MtMatrix mat;
            switch (mBillboard) {
                case nGUI::BILLBOARD_NONE:
                    mat = mpUnit->getWorldMatrix(0);
                    break;
                case nGUI::BILLBOARD_XYZ:
                case nGUI::BILLBOARD_Y:
                    calcBillboardMatrix(mat, mBillboard, pInvViewMat);
                    break;
            }
            MtAABB box = mpObjRoot->getBoundingBox3D();
            MtVector3 pos[8];
            pos[0] = MtVector3(box.minpos.x, box.minpos.y, box.minpos.z);
            pos[1] = MtVector3(box.maxpos.x, box.minpos.y, box.minpos.z);
            pos[2] = MtVector3(box.minpos.x, box.minpos.y, box.maxpos.z);
            pos[3] = MtVector3(box.maxpos.x, box.minpos.y, box.maxpos.z);
            pos[4] = MtVector3(box.minpos.x, box.maxpos.y, box.minpos.z);
            pos[5] = MtVector3(box.maxpos.x, box.maxpos.y, box.minpos.z);
            pos[6] = MtVector3(box.minpos.x, box.maxpos.y, box.maxpos.z);
            pos[7] = MtVector3(box.maxpos.x, box.maxpos.y, box.maxpos.z);
            for (u32 i = 0; i < 8; i++) {
                pos[i] = pos[i].transform(mat);
            }
            return MtAABB(pos, 8);
        }
        return mpObjRoot->getBoundingBox3D();
    }
    return MtAABB(MtVector3::Zero, MtVector3::Zero);
}

void cGUIInstAnimation::setParentResolutionAdjust(u32 type) {
    if (mParentResolutionAdjust == type) {
        return;
    }
    mParentResolutionAdjust = type;
    if (mpObjRoot != nullptr) {
        mpObjRoot->setParentResolutionAdjust(mResolutionAdjust != 0 ? mResolutionAdjust : mParentResolutionAdjust);
    }
}

void cGUIInstNull::setParentResolutionAdjust(u32 type) {
    mParentResolutionAdjust = type;
}

MtObject* cGUIInstAnimVariable::MyDTI::newInstance() const {
    return new (16u) cGUIInstAnimVariable;
}

void* cGUIInstAnimVariable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIInstAnimVariable::cGUIInstAnimVariable() : mVariableId(0xffffffff), mpVariable(nullptr) {
}

cGUIInstAnimVariable::~cGUIInstAnimVariable() {
}

MtUI* cGUIInstAnimVariable::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstAnimVariable::createProperty(MtPropertyList& s) {
    this->cGUIInstAnimation::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Variable", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimVariable::getVariableId), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimVariable::setVariableId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b71ad0 __attribute__((used)) = &cGUIInstAnimVariable::getVariableId;

void cGUIInstAnimVariable::init() {
    cGUIInstAnimation::init();
    setCurrentFrame(-1.0f, false);
}

void cGUIInstAnimVariable::setVariableId(u32 id) {
    mVariableId = id;
    mpVariable = nullptr;
    if (mpUnit == nullptr) {
        return;
    }
    mpVariable = mpUnit->getVariable(id);
}

void cGUIInstAnimVariable::play(f32 delta) {
    cGUIObjRoot* pObjRoot = getRootObject();
    if (pObjRoot == nullptr) {
        return;
    }
    if (mpVariable == nullptr) {
        return;
    }
    f32 value = 0.0f;
    if (mpVariable->isKindOf(cGUIVarInt::DTI)) {
        cGUIVarInt* pVarInt = static_cast<cGUIVarInt*>(mpVariable);
        value = pVarInt->get();
    } else if (mpVariable->isKindOf(cGUIVarFloat::DTI)) {
        cGUIVarFloat* pVarFloat = static_cast<cGUIVarFloat*>(mpVariable);
        value = pVarFloat->get();
    }
    if (value < 0.0f) {
        value = 0.0f;
    }
    if (value == getCurrentFrame()) {
        return;
    }
    setCurrentFrame(value, false);
    pObjRoot->msgPlay(0.0f, false);
}

MtObject* cGUIInstAnimControl::MyDTI::newInstance() const {
    return new (16u) cGUIInstAnimControl;
}

void* cGUIInstAnimControl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIInstAnimControl::cGUIInstAnimControl() : mAnimSectionNum(0), mNowValue(-1), mSectionCurrentFrame(0.0f), mUseSequence(false), mpAnimSection(nullptr), mpNowAnimSection(nullptr) {
}

cGUIInstAnimControl::~cGUIInstAnimControl() {
}

MtUI* cGUIInstAnimControl::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstAnimControl::createProperty(MtPropertyList& s) {
    this->cGUIInstAnimation::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Variable", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimVariable::getVariableId), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimVariable::setVariableId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "UseSequence", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimControl::isUseSequence), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimControl::setUseSequence), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool cGUIInstAnimControl::isUseSequence() const {
    return mUseSequence;
}

void cGUIInstAnimControl::setUseSequence(bool v) {
    mUseSequence = v;
}

void cGUIInstAnimControl::init() {
    cGUIInstAnimation::init();
    setCurrentFrame(-1.0f, false);
    mNowValue = -1;
}

void cGUIInstAnimControl::restart() {
    if (mpNowAnimSection == nullptr) {
        mpNowAnimSection = searchSection(mNowValue);
        if (mpNowAnimSection == nullptr) {
            return;
        }
    }
    if (mpNowAnimSection->attr & nGUI::ANIM_SECTION::ATTR_REVERSE) {
        gotoAndPlay(mpNowAnimSection->endFrame, false);
        mSectionCurrentFrame = mpNowAnimSection->endFrame;
    } else {
        gotoAndPlay(mpNowAnimSection->startFrame, false);
        mSectionCurrentFrame = mpNowAnimSection->startFrame;
    }
}

void cGUIInstAnimControl::play(f32 delta) {
    if (mpVariable == nullptr) {
        return;
    }
    if (mUseSequence) {
        playSequence(delta);
    } else {
        playSection(delta);
    }
}

__attribute__((weak)) void cGUIInstAnimControl::playSequence(f32 delta) {
    DDON_STUB("cGUIInstAnimControl::playSequence")
    /* stub */
}

__attribute__((weak)) void cGUIInstAnimControl::playSection(f32 delta) {
    DDON_STUB("cGUIInstAnimControl::playSection")
    /* stub */
}

void cGUIInstAnimControl::setExtendData(void* pData) {
    mAnimSectionNum = *static_cast<u32*>(pData);
    mpAnimSection = reinterpret_cast<nGUI::ANIM_SECTION*>(static_cast<u32*>(pData) + 1);
}

void cGUIInstAnimControl::copyExtendData(cGUIInstance* pInstance) {
    cGUIInstAnimControl* pDist = static_cast<cGUIInstAnimControl*>(pInstance);
    pDist->mAnimSectionNum = mAnimSectionNum;
    pDist->mpAnimSection = mpAnimSection;
}

const MtDTI& cGUIInstance::getDTI() const {
    return cGUIInstance::DTI;
}

bool cGUIInstance::isAnimationEnd() const {
    return true;
}

bool cGUIInstance::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const {
    return false;
}

bool cGUIInstance::isUpdateParentMatrix() const {
    return static_cast<bool>(static_cast<unsigned long>(*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 90)) >> 7);
}

const MtDTI& cGUIInstNull::getDTI() const {
    return cGUIInstNull::DTI;
}

const MtDTI& cGUIInstAnimControl::getDTI() const {
    return cGUIInstAnimControl::DTI;
}

bool cGUIInstAnimControl::isAnimationEnd() const {
    return mpNowAnimSection == nullptr;
}

void cGUIInstAnimControl::resetCurrentFrame() {
    restart();
}

const MtDTI& cGUIInstRoot::getDTI() const {
    return cGUIInstRoot::DTI;
}

const MtDTI& cGUIInstScissorMask::getDTI() const {
    return cGUIInstScissorMask::DTI;
}

const MtDTI& cGUIInstAnimation::getDTI() const {
    return cGUIInstAnimation::DTI;
}

void cGUIInstAnimation::resetCurrentFrame() {
    if (mpObjRoot == nullptr) {
        return;
    }
    if (mCurrentFrame == 0.0f) {
        return;
    }
    mCurrentFrame = 0.0f;
    setCurrentFrame(static_cast<cGUIObject*>(mpObjRoot), 0.0f, false);
}

const MtDTI& cGUIInstAnimVariable::getDTI() const {
    return cGUIInstAnimVariable::DTI;
}

bool cGUIInstAnimVariable::isAnimationEnd() const {
    return true;
}

inline cGUIInstance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstance::MyDTI cGUIInstance::DTI("cGUIInstance", &::MtObject::DTI, 144ul, 0u, 1u);

inline cGUIInstRoot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstRoot::MyDTI cGUIInstRoot::DTI("cGUIInstRoot", &::cGUIInstance::DTI, 144ul, 0u, 2u);

inline cGUIInstNull::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstNull::MyDTI cGUIInstNull::DTI("cGUIInstNull", &::cGUIInstance::DTI, 224ul, 0u, 0u);

inline cGUIInstScissorMask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstScissorMask::MyDTI cGUIInstScissorMask::DTI("cGUIInstScissorMask", &::cGUIInstNull::DTI, 272ul, 0u, 0u);

inline cGUIInstAnimation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstAnimation::MyDTI cGUIInstAnimation::DTI("cGUIInstAnimation", &::cGUIInstNull::DTI, 272ul, 0u, 0u);

inline cGUIInstAnimVariable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstAnimVariable::MyDTI cGUIInstAnimVariable::DTI("cGUIInstAnimVariable", &::cGUIInstAnimation::DTI, 288ul, 0u, 0u);

inline cGUIInstAnimControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstAnimControl::MyDTI cGUIInstAnimControl::DTI("cGUIInstAnimControl", &::cGUIInstAnimVariable::DTI, 320ul, 0u, 0u);

inline void cGUIInstAnimControl::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline nGUI::ANIM_SECTION* cGUIInstAnimControl::searchSection(s32 value) const {
    const u32 num = mAnimSectionNum;
    nGUI::ANIM_SECTION* pSection = mpAnimSection;
    if (num != 0 && pSection != nullptr) {
        for (u32 i = 0; i < num; i++, pSection++) {
            if (pSection->value == value) {
                return pSection;
            }
        }
    }
    return nullptr;
}

inline void cGUIInstAnimVariable::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline rGUI* cGUIInstAnimation::getAnimationResource() const {
    rGUI* pResource = getResource();
    if (mResourceId == 0xFFFFFFFF) {
        return pResource;
    }
    if (pResource == nullptr) {
        return nullptr;
    }
    nGUI::GUIRESOURCE* pGUIResource = pResource->getGUIResourceFromId(mResourceId);
    if (pGUIResource == nullptr) {
        return nullptr;
    }
    return static_cast<rGUI*>(pGUIResource->pResource);
}

inline void cGUIInstAnimation::operator delete(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void cGUIInstScissorMask::calcScissorMask(MtRect& rect) const {
    const f32 w = mSize.w;
    const f32 h = mSize.h;
    MtVector3 pos[4];
    pos[0] = MtVector3(0.0f, 0.0f, 0.0f).transform(mMat);
    pos[1] = MtVector3(0.0f, h, 0.0f).transform(mMat);
    pos[2] = MtVector3(w, h, 0.0f).transform(mMat);
    pos[3] = MtVector3(w, 0.0f, 0.0f).transform(mMat);
    rect.l = rect.r = static_cast<s32>(pos[0].x);
    rect.t = rect.b = static_cast<s32>(pos[0].y);
    for (u32 i = 1; i < 4; i++) {
        const s32 x = static_cast<s32>(pos[i].x);
        rect.l = rect.l < x ? rect.l : x;
        const s32 y = static_cast<s32>(pos[i].y);
        rect.t = rect.t < y ? rect.t : y;
        rect.r = x < rect.r ? rect.r : x;
        rect.b = y < rect.b ? rect.b : y;
    }
}

inline cGUIInstance::cGUIInstance() {
    mId = 0xffffffff;
    mPriority = 0;
    mDuplicateId = 0xffffffff;
    mDrawView = 0xf;
    mInitParamNum = 0;
    mpInitParam = nullptr;
    mpChild = nullptr;
    mpNext = nullptr;
    mpParent = nullptr;
    mpUnit = nullptr;
    mpResource = nullptr;
    mAttr = ATTR_VISIBLE | ATTR_PLAY | ATTR_UPDATE_MATRIX | ATTR_UPDATE_PRIORITY;
    mIsDeleteChild = true;
}

