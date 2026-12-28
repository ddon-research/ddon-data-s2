// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uSoundZoneBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/cZoneContents.h"
#include "../../XFramework/cZoneExtendObject.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../XFramework/cZoneListener.h"
#include "../../generated/shared/nSoundZone.h"
#include "../../XFramework/nZone.h"
#include "../../XFramework/sZone.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* nSoundZoneBase::cSoundZoneContents::MyDTI::newInstance() const {
    return new (16u) ::nSoundZoneBase::cSoundZoneContents;
}

nSoundZoneBase::cSoundZoneContents::cSoundZoneContents() {
}

nSoundZoneBase::cSoundZoneContents::~cSoundZoneContents() {
}

MtObject* cSoundZoneListener::MyDTI::newInstance() const {
    return new (16u) cSoundZoneListener;
}

cSoundZoneListener::cSoundZoneListener() {
    mMyPos = MtVector3::Zero;
}

cSoundZoneListener::~cSoundZoneListener() {
}

void cSoundZoneListener::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mMyPos", &mMyPos, 0u, 0u);
    this->cZoneListener::createProperty(s);
}

MtUI* cSoundZoneListener::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtVector3 cSoundZoneListener::myPos() {
    return mMyPos;
}

MtObject* cSoundLayoutInfo::MyDTI::newInstance() const {
    return new (16u) cSoundLayoutInfo;
}

cSoundLayoutInfo::cSoundLayoutInfo() {
    mZoneHit = 0;
}

cSoundLayoutInfo::~cSoundLayoutInfo() {
}

MtUI* cSoundLayoutInfo::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cSoundLayoutInfo::createProperty(MtPropertyList& s) {
    this->cZoneExtendObject::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneHit", &mZoneHit, 3u, 0u);
}

void cSoundLayoutInfo::evChangeEnable(bool flag) {
}

const nZone::ShapeInfoBase* cSoundLayoutInfo::getOriginalShape() {
    if (getOwner() != nullptr) {
        return getOwner()->getShapeInfoResource();
    } else {
        return nullptr;
    }
}

MtObject* uSoundZoneBase::cGroupManager::MyDTI::newInstance() const {
    return new (16u) uSoundZoneBase::cGroupManager;
}

uSoundZoneBase::cGroupManager::cGroupManager() {
}

uSoundZoneBase::cGroupManager::~cGroupManager() {
}

void uSoundZoneBase::cGroupManager::createProperty(MtPropertyList& s) {
    this->cZoneLayout::cInGameGroupManager::createProperty(s);
}

MtUI* uSoundZoneBase::cGroupManager::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uSoundZoneBase::MyDTI::newInstance() const {
    return new (16u) uSoundZoneBase;
}

uSoundZoneBase::uSoundZoneBase() {
    mZoneHandle = cZoneLayout::INVALID_HANDLE;
    mpParentModel = nullptr;
    mParentJntNo = 255;
    mFollowMatrix = MtMatrix::Identity;
    mFollowMatrixOld = MtMatrix::Identity;
    mQuat = MtQuaternion::Identity;
}

uSoundZoneBase::~uSoundZoneBase() {
    sZone::getInstance()->deleteZoneHandle(mZoneHandle);
}

void uSoundZoneBase::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "ParentModel", reinterpret_cast<MtObject* *>(&mpParentModel), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentJntNo", &mParentJntNo, 0u, 0u);
    this->cUnit::createProperty(s);
}

MtUI* uSoundZoneBase::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uSoundZoneBase::setup() {
}

void uSoundZoneBase::sync() {
    if (mpParentModel == nullptr) {
        return;
    }
    if (mpParentModel->isEnable()) {
        return;
    }
    mpParentModel = nullptr;
}

void uSoundZoneBase::setupFromResource(rZone* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mZoneHandle != (cZoneLayout::INVALID_HANDLE)) {
        sZone::getInstance()->deleteZoneHandle(mZoneHandle);
        const MtDTI* pGroupManagerDTI = getGroupManagerDTI();
        mZoneHandle = sZone::getInstance()->addZoneLayout(pRes, pGroupManagerDTI);
        cSoundZoneListener* pListener = getZoneListener();
        sZone::getInstance()->addListener(static_cast<cZoneListener*>(pListener), mZoneHandle);
        getZoneListener();
    } else {
        const MtDTI* pGroupManagerDTI = getGroupManagerDTI();
        mZoneHandle = sZone::getInstance()->addZoneLayout(pRes, pGroupManagerDTI);
        cSoundZoneListener* pListener = getZoneListener();
        sZone::getInstance()->addListener(static_cast<cZoneListener*>(pListener), mZoneHandle);
        getZoneListener();
    }
}

cZoneLayout* uSoundZoneBase::getZoneLayout() {
    cZoneListener* pListener = getZoneListener();
    if (pListener != nullptr) {
        return pListener->getZoneLayout();
    } else {
        return nullptr;
    }
}

void uSoundZoneBase::setupFromResource(rZone* pRes, const MtVector3& pos) {
    if (pRes == nullptr) {
        return;
    }
    if (mZoneHandle != (cZoneLayout::INVALID_HANDLE)) {
        sZone::getInstance()->deleteZoneHandle(mZoneHandle);
        const MtDTI* pGroupManagerDTI = getGroupManagerDTI();
        u32 t0 = sZone::getInstance()->addZoneLayout(pRes, pGroupManagerDTI);
        mZoneHandle = t0;
        if (mZoneHandle < sZone::getInstance()->mZoneLayoutArray.mLength) {
            if (sZone::getInstance()->mZoneLayoutArray.mpArray[t0] != nullptr) {
                static_cast<cZoneLayout*>(sZone::getInstance()->mZoneLayoutArray.mpArray[t0])->applyWorldOffset(MtVector3::Zero, pos);
                cSoundZoneListener* pListener = getZoneListener();
                sZone::getInstance()->addListener(static_cast<cZoneListener*>(pListener), mZoneHandle);
                getZoneListener();
            } else {
                cSoundZoneListener* pListener = getZoneListener();
                sZone::getInstance()->addListener(static_cast<cZoneListener*>(pListener), mZoneHandle);
                getZoneListener();
            }
        } else {
            cSoundZoneListener* pListener = getZoneListener();
            sZone::getInstance()->addListener(static_cast<cZoneListener*>(pListener), mZoneHandle);
            getZoneListener();
        }
    } else {
        const MtDTI* pGroupManagerDTI = getGroupManagerDTI();
        u32 t0 = sZone::getInstance()->addZoneLayout(pRes, pGroupManagerDTI);
        mZoneHandle = t0;
        if (mZoneHandle < sZone::getInstance()->mZoneLayoutArray.mLength) {
            if (sZone::getInstance()->mZoneLayoutArray.mpArray[t0] != nullptr) {
                static_cast<cZoneLayout*>(sZone::getInstance()->mZoneLayoutArray.mpArray[t0])->applyWorldOffset(MtVector3::Zero, pos);
                cSoundZoneListener* pListener = getZoneListener();
                sZone::getInstance()->addListener(static_cast<cZoneListener*>(pListener), mZoneHandle);
                getZoneListener();
            } else {
                cSoundZoneListener* pListener = getZoneListener();
                sZone::getInstance()->addListener(static_cast<cZoneListener*>(pListener), mZoneHandle);
                getZoneListener();
            }
        } else {
            cSoundZoneListener* pListener = getZoneListener();
            sZone::getInstance()->addListener(static_cast<cZoneListener*>(pListener), mZoneHandle);
            getZoneListener();
        }
    }
}

void uSoundZoneBase::setQuat(MtQuaternion& quat) {
    mQuat = quat;
}

uSoundZoneBase::cGroupManager* uSoundZoneBase::getGroupManagerFromLayout(nZone::cLayoutElement* pLayoutElement) {
    if (pLayoutElement != nullptr) {
        cSoundZoneListener* t0 = getZoneListener();
        if (t0 != nullptr) {
            cZoneLayout* pMyZoneLayout = t0->getZoneLayout();
            if (pMyZoneLayout != nullptr) {
                return static_cast<cGroupManager*>(pMyZoneLayout->getGroupManagerFromLayout(*pLayoutElement));
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

uSoundZoneBase::cGroupManager* uSoundZoneBase::getGroupManagerFromGroupId(s32 groupId) {
    cSoundZoneListener* t0 = getZoneListener();
    if (t0 != nullptr) {
        cZoneLayout* pMyZoneLayout = t0->getZoneLayout();
        if (pMyZoneLayout != nullptr) {
            return static_cast<cGroupManager*>(pMyZoneLayout->getGroupManagerFromGroupID(groupId));
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

void uSoundZoneBase::updateZoneHit() {
    cSoundZoneListener* t0 = getZoneListener();
    if (t0 != nullptr) {
        cZoneLayout* pZone = t0->getZoneLayout();
        if (pZone != nullptr) {
            const u32 layoutNum = pZone->getLayoutElementNum();
            if (layoutNum != 0) {
                for (unsigned int i0_3 = 0;;) {
                    cSoundLayoutInfo* t1 = nSoundZone::getLayoutInfoFromZoneLayout(pZone, i0_3);
                    if (t1 != nullptr) {
                        t1->mZoneHit = (((t1->mZoneHit & 13u) == 0) ? (t1->mZoneHit & 0xFFFFFFF0u) : (t1->mZoneHit | 2u)) & 0xFFFFFFF2u;
                    }
                    if (layoutNum != (i0_3 + 1u)) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void uSoundZoneBase::clearZoneHit() {
    cSoundZoneListener* t0 = getZoneListener();
    if (t0 != nullptr) {
        cZoneLayout* pZone = t0->getZoneLayout();
        if (pZone != nullptr) {
            const u32 layoutNum = pZone->getLayoutElementNum();
            if (layoutNum != 0) {
                for (unsigned int i0_3 = 0;;) {
                    cSoundLayoutInfo* t1 = nSoundZone::getLayoutInfoFromZoneLayout(pZone, i0_3);
                    if (t1 != nullptr) {
                        t1->mZoneHit = t1->mZoneHit & 0xFFFFFFFCu;
                    }
                    if (layoutNum != (i0_3 + 1u)) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void uSoundZoneBase::followMatrix() {
    if (mpParentModel == nullptr) {
        return;
    }
    if (mFollowMatrix.m[0] == mFollowMatrixOld.m[0] && mFollowMatrix.m[1] == mFollowMatrixOld.m[1] && mFollowMatrix.m[2] == mFollowMatrixOld.m[2] && mFollowMatrix.m[3] == mFollowMatrixOld.m[3]) {
        return;
    }
    cZoneLayout* pZone = getZoneLayout();
    if (pZone == nullptr) {
        return;
    }
    const u32 layoutNum = pZone->getLayoutElementNum();
    for (u32 i = 0; i < layoutNum; i++) {
        nZone::cLayoutElement* pLayout = pZone->getLayoutElement(i);
        if (pLayout == nullptr) {
            continue;
        }
        nZone::ShapeInfoBase* pShape = pLayout->getShapeInfo();
        if (pShape == nullptr) {
            continue;
        }
        cSoundLayoutInfo* pLayoutInfo = static_cast<cSoundLayoutInfo*>(pLayout->getExtendObj());
        if (pLayoutInfo == nullptr) {
            continue;
        }
        const nZone::ShapeInfoBase* pOriginalShape = pLayoutInfo->getOriginalShape();
        if (pOriginalShape == nullptr) {
            continue;
        }
        pLayout->setDynamic(true);
        pOriginalShape->mulMatrix(*pShape, mFollowMatrix);
    }
}

__attribute__((weak)) void uSoundZoneBase::followQuatMatrix() {
    DDON_STUB("uSoundZoneBase::followQuatMatrix")
    /* stub */
}

const MtDTI& uSoundZoneBase::getDTI() const {
    return uSoundZoneBase::DTI;
}

const MtDTI* uSoundZoneBase::getGroupManagerDTI() const {
    return &uSoundZoneBase::cGroupManager::DTI;
}

cSoundZoneListener* uSoundZoneBase::getZoneListener() {
    return nullptr;
}

MtVector3 uSoundZoneBase::getZoneListenerPos() {
    if (getZoneListener() != nullptr) {
        return getZoneListener()->myPos();
    } else {
        return MtVector3::Zero;
    }
}

void uSoundZoneBase::setZoneListenerPos(const MtVector3& NewListenerPos) {
    if (getZoneListener() == nullptr) {
        return;
    }
    getZoneListener()->setMyPos(NewListenerPos);
}

cSoundLayoutInfo* uSoundZoneBase::getLayoutInfo(u32 index) {
    return nullptr;
}

const MtDTI& cSoundZoneListener::getDTI() const {
    return cSoundZoneListener::DTI;
}

void cSoundZoneListener::setMyPos(const MtVector3& pos) {
    mMyPos = pos;
}

const MtDTI& nSoundZoneBase::cSoundZoneContents::getDTI() const {
    return nSoundZoneBase::cSoundZoneContents::DTI;
}

const MtDTI& cSoundLayoutInfo::getDTI() const {
    return cSoundLayoutInfo::DTI;
}

s32 cSoundLayoutInfo::getContentsIndex(u32 index) {
    return -1;
}

const MtDTI& uSoundZoneBase::cGroupManager::getDTI() const {
    return uSoundZoneBase::cGroupManager::DTI;
}

inline nSoundZoneBase::cSoundZoneContents::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSoundZoneBase::cSoundZoneContents::MyDTI nSoundZoneBase::cSoundZoneContents::DTI("nSoundZoneBase::cSoundZoneContents", &::cZoneContents::DTI, 32ul, 0u, 0u);

inline cSoundZoneListener::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSoundZoneListener::MyDTI cSoundZoneListener::DTI("cSoundZoneListener", &::cZoneListener::DTI, 64ul, 0u, 0u);

inline cSoundLayoutInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSoundLayoutInfo::MyDTI cSoundLayoutInfo::DTI("cSoundLayoutInfo", &::cZoneExtendObject::DTI, 24ul, 0u, 0u);

inline uSoundZoneBase::cGroupManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundZoneBase::cGroupManager::MyDTI uSoundZoneBase::cGroupManager::DTI("uSoundZoneBase::cGroupManager", &::cZoneLayout::cInGameGroupManager::DTI, 56ul, 0u, 0u);

inline uSoundZoneBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundZoneBase::MyDTI uSoundZoneBase::DTI("uSoundZoneBase", &::cUnit::DTI, 256ul, 0u, 0u);

