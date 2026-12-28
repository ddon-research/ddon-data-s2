// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <string.h>
#include "uGeometry2Collider.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cColliderParam.h"
#include "cUnit.h"
#include "nCollisionNode.h"
#include "sCollision.h"
#include "sMain.h"
#include "uGeometry2.h"
#include "uGeometry2Base.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGeometry2Collider::cContactInfo::MyDTI::newInstance() const {
    return new (16) uGeometry2Collider::cContactInfo;
}

uGeometry2Collider::cContactInfo::~cContactInfo() {
}

void uGeometry2Collider::cContactInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpHitActiveNode", reinterpret_cast<MtObject* *>(&mpHitActiveNode), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpHitPassiveNode", reinterpret_cast<MtObject* *>(&mpHitPassiveNode), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHitActiveNodeGeometryIndex", &mHitActiveNodeGeometryIndex, 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHitPassiveNodeGeometryIndex", &mHitPassiveNodeGeometryIndex, 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "pos(X)       ", &mContactResult.pos.x, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "pos(Y)       ", &mContactResult.pos.y, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "pos(Z)       ", &mContactResult.pos.z, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "normal(X)    ", &mContactResult.normal.x, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "normal(Y)    ", &mContactResult.normal.y, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "normal(Z)    ", &mContactResult.normal.z, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "distance     ", &mContactResult.distance, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "toi          ", &mContactResult.toi, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "bFind        ", &mContactResult.bFind, 2u, 0u);
}

MtObject* uGeometry2Collider::cNodeGeometryInfo::MyDTI::newInstance() const {
    return new (16u) uGeometry2Collider::cNodeGeometryInfo;
}

uGeometry2Collider::cNodeGeometryInfo::~cNodeGeometryInfo() {
}

void uGeometry2Collider::cNodeGeometryInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpRegistGeometry", reinterpret_cast<MtObject* *>(&mpRegistGeometry), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRegistGeometryParam", reinterpret_cast<MtObject* *>(&mpRegistGeometryParam), 16u, 0u);
}

MtObject* uGeometry2Collider::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(uGeometry2Collider::DTI)->memAlloc(sizeof(uGeometry2Collider), 16u, uGeometry2Collider::DTI.getID())) uGeometry2Collider;
}

void uGeometry2Collider::usage() {
}

uGeometry2Collider::~uGeometry2Collider() {
}

void uGeometry2Collider::createProperty(MtPropertyList& s) {
    MtPropertyList s2;
    cUnit::createProperty(s2);
    s << *s2.find("Move");
    s << *s2.find("Draw");
    
    s << MtProperty(this, "mpOwner", reinterpret_cast<MtObject**>(&mpOwner), MtProperty::ATTR_NOINSTANCE, 0);
    s << MtProperty(this, MtProperty::TYPE_CLASSREF, "mpAttachGeometry", reinterpret_cast<MT_MFUNC>(&uGeometry2Collider::getRegistAttachGeometry), reinterpret_cast<MT_MFUNC>(&uGeometry2Collider::registAttachGeometry), MtProperty::ATTR_NOINSTANCE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    s << MtProperty(this, "mFlgForceRegistActive", &mFlgForceRegistActive, 0, 0);
    s << MtProperty(this, "mFlgForceRegistPassive", &mFlgForceRegistPassive, 0, 0);
    s << MtProperty(this, "mFlgUseResourceType", &mFlgUseResourceType, 0, 0);
    s << MtProperty(this, "mDefaultType", &mDefaultType, 0, 0);
    s << MtProperty(this, "mFlgUseResourceAttribute", &mFlgUseResourceAttribute, 0, 0);
    s << MtProperty(this, "mDefaultAttribute", &mDefaultAttribute, 0, 0);
    s << MtProperty(this, "mFlgUseResourceActiveUseFunctionID", &mFlgUseResourceActiveUseFunctionID, 0, 0);
    s << MtProperty(this, "mDefaultActiveUseFunctionID", &mDefaultActiveUseFunctionID, 0, 0);
    
    s << MtProperty(this, "mColliderNode", static_cast<MtObject*>(&mColliderNode), MtProperty::ATTR_NOSERIALIZE, 0);
    s << MtProperty(this, "mpRegistNodeParam", reinterpret_cast<MtObject**>(&mpRegistNodeParam), MtProperty::ATTR_NOSERIALIZE, 0);
    
    s << MtProperty(this, "mHitNodeArrayArray", static_cast<MtObject*>(&mHitNodeArrayArray), 0, 0);
    
    cUnit::createProperty(s);
}

uGeometry2* uGeometry2Collider::getRegistAttachGeometry() {
    return mpAttachGeometry;
}

void uGeometry2Collider::registAttachGeometry(uGeometry2* pGeometry2Unit) {
    mpAttachGeometry = pGeometry2Unit;
    restoreNodeFromGeometry();
}

void uGeometry2Collider::move() {
    if ((mMoveLine & 127u) != 127) {
        if (mpOwner != nullptr) {
            if ((mpOwner->mBeFlag - 1u) > 1u) {
                if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
                    if ((mBeFlag - 1u) <= 1u) {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
                    }
                }
                mpOwner = nullptr;
                return;
            }
        }
    }
    registNode2Collider();
}

void uGeometry2Collider::registNode2Collider() {
    if ((mpRegistNodeParam != nullptr && (mpRegistNodeParam->getFlgUseActive() || mpRegistNodeParam->getFlgUsePush())) || mFlgForceRegistActive) {
        const u32 RunCount = mHitNodeArrayArray.mLength;
        for (u32 i = 0; i < RunCount; i++) {
            MtArray* pBufArray = static_cast<MtArray*>(mHitNodeArrayArray.mpArray[i]);
            const u32 ThreadCount = pBufArray->mLength;
            for (u32 j = 0; j < ThreadCount; j++) {
                MtArray* pArray = static_cast<MtArray*>(pBufArray->mpArray[j]);
                if (pArray->mAutoDelete) {
                    for (u32 k = 0; k < pArray->mLength; k++) {
                        delete pArray->mpArray[k];
                    }
                    memset(pArray->mpArray, 0, pArray->mLength * sizeof(MtObject*));
                }
                pArray->mLength = 0;
            }
        }
    }
    if (mpAttachGeometry == nullptr || !mColliderNode.isActive()) {
        return;
    }
    if (mpAttachGeometry->mBeFlag != BEFLAG_PRE_MOVE && mpAttachGeometry->mBeFlag != BEFLAG_MOVE) {
        return;
    }
    if (mpAttachGeometry != nullptr && !mpAttachGeometry->isGeometryActive()) {
        return;
    }
    if ((mpRegistNodeParam != nullptr && (mpRegistNodeParam->getFlgUseActive() || mpRegistNodeParam->getFlgUsePush())) || mFlgForceRegistActive) {
        const u32 TargetColliderType = (mpRegistNodeParam != nullptr && !mFlgUseResourceType) ? mpRegistNodeParam->getColliderType() : mDefaultType;
        const u32 UseCollisionFunction = (mpRegistNodeParam != nullptr && !mFlgUseResourceActiveUseFunctionID) ? mpRegistNodeParam->getActiveUseFunctionID() : mDefaultActiveUseFunctionID;
        const u32 SendUserParam = 0;
        sCollision::getInstance()->mCollider.enumContact(&mColliderNode, TargetColliderType, this, reinterpret_cast<sCollision::OBJ_FUNC>(&uGeometry2Collider::callbackColliderCollisionDetect), SendUserParam, UseCollisionFunction);
    }
    if ((mpRegistNodeParam != nullptr && (mpRegistNodeParam->getFlgUsePassive() || mpRegistNodeParam->getFlgUsePush())) || mFlgForceRegistPassive) {
        const u32 TargetColliderType = (mpRegistNodeParam != nullptr && !mFlgUseResourceType) ? mpRegistNodeParam->getColliderType() : mDefaultType;
        sCollision::getInstance()->mCollider.entryNode(&mColliderNode, TargetColliderType);
    }
}

void uGeometry2Collider::callbackColliderCollisionDetect(sCollision::CALLBACK_MODE mode, sCollision::Node* pThisNode, sCollision::Node* pNode, MtContact* pContact, u32 param, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool Hited) {
    switch (mode) {
    case sCollision::PHASE_ENUM: {
        const u32 NowRunCount = sCollision::getInstance()->getCollider()->getRunCount();
        const u32 ThreadID = (sMain::getInstance()->getJobThreadIndex() != 0xffffffff)
            ? 0u
            : ((sMain::getInstance()->getDelayJobThreadIndex() != 0xffffffff)
                ? 0u
                : static_cast<u32>(reinterpret_cast<uintptr>(scePthreadSelf())));
        (void)ThreadID;
        MtArray* pBufferArray = static_cast<MtArray*>(static_cast<MtArray*>(mHitNodeArrayArray.at(NowRunCount))->at(NowRunCount));
        cContactInfo* pContactInfo = new (16u) cContactInfo;
        pContactInfo->initialize(*pThisNode, *pNode, HitGeomThisID, HitGeomID, *pContact);
        pBufferArray->add(pContactInfo);
        break;
    }
    case sCollision::PHASE_MOVE:
        if (mpOwner != nullptr && mpCallbackSetup != nullptr) {
            (mpOwner->*mpCallbackSetup)(mColliderNode);
        }
        break;
    default:
        break;
    }
}

void uGeometry2Collider::registOwner(uModel* pOwner) {
    mpOwner = pOwner;
}

void uGeometry2Collider::restoreNodeFromGeometry() {
    if (mpAttachGeometry == nullptr) {
        mColliderNode.eraseGeometryAll();
        return;
    }
    
    MtObject* pGroupAddonObject = mpAttachGeometry->getAddonObject();
    if (pGroupAddonObject != nullptr) {
        cColliderNodeParam* pNodeParam = nullptr;
        u32 group = nCollision::cCollisionNodeObject::DEFAULT_GROUP;
        u32 attribute = nCollision::cCollisionNodeObject::DEFAULT_ATTRIBUTE;
        if (pGroupAddonObject->isKindOf(cColliderNodeParam::DTI)) {
            pNodeParam = static_cast<cColliderNodeParam*>(pGroupAddonObject);
            group = pNodeParam->getColliderGroup();
            attribute = pNodeParam->getAttribute();
        }
        mColliderNode.setUserDataPtr(this);
        if (group == nCollision::cCollisionNodeObject::DEFAULT_GROUP) {
            group = static_cast<u32>(reinterpret_cast<size_t>(this));
        }
        mColliderNode.setGroup(group);
        mColliderNode.setAttribute(attribute);
        mpRegistNodeParam = pNodeParam;
    }
    
    mColliderNode.registOwner(this, nullptr);
    mColliderNode.registCallbackSetup(static_cast<MT_MFUNC>(&uGeometry2Collider::callbackColliderSetup));
    
    const u32 GeometryNum = mpAttachGeometry->getGeometryNum();
    for (u32 j = 0; j < GeometryNum; ++j) {
        MtObject* pGeometryAddonObject = mpAttachGeometry->getGeometryAddonObject(j);
        if (pGeometryAddonObject != nullptr && pGeometryAddonObject->isKindOf(cColliderGeometryParam::DTI)) {
            cColliderGeometryParam* pGeometryParam = static_cast<cColliderGeometryParam*>(pGeometryAddonObject);
            MtGeomConvex* pAttachGeometry = mpAttachGeometry->getAttachGeometry(j);
            u32 attribute = pGeometryParam->getAttribute();
            cNodeGeometryInfo* pUserData = nullptr;
            if (mColliderNode.getGeometryNum() < j) {
                pUserData = new (16u) cNodeGeometryInfo();
                pUserData->registGeometryParam(pGeometryParam);
                mColliderNode.addGeometry(pAttachGeometry, attribute, j, pUserData, false, true);
            } else {
                pUserData = static_cast<cNodeGeometryInfo*>(mColliderNode.getGeometryUserPtr(j));
                if (pUserData == nullptr || pUserData->getDTI().getID() != cNodeGeometryInfo::DTI.getID()) {
                    if (pUserData != nullptr) {
                        delete pUserData;
                    }
                    pUserData = new (16u) cNodeGeometryInfo();
                }
                pUserData->registGeometryParam(pGeometryParam);
                mColliderNode.setGeometry(pAttachGeometry, j, attribute, j, pUserData, false, true);
            }
            nCollision::cGeometryExpansion* pNowGeometry = static_cast<nCollision::cGeometryExpansion*>(mColliderNode.getGeometryClass(j));
            pUserData->registGeometry(pNowGeometry);
        } else {
            MtGeomConvex* pAttachGeometry = mpAttachGeometry->getAttachGeometry(j);
            mColliderNode.setGeometry(pAttachGeometry, j, nCollision::cCollisionNodeObject::DEFAULT_ATTRIBUTE, j, nullptr, false, false);
        }
    }
}

void uGeometry2Collider::callbackColliderSetup() {
    const u32 NowRunCount = sCollision::getInstance()->getCollider()->getRunCount() + 1;
    if (mHitNodeArrayArray.length() < NowRunCount) {
        MtArray* pNewPhaseArray = new (16u) MtCollisionUtil::MtArrayEx();
        pNewPhaseArray->setAutoDelete(true);
        for (u32 i = 0; i < 19; i++) {
            MtArray* pBufferArray = new (16u) MtCollisionUtil::MtArrayEx();
            pBufferArray->setAutoDelete(true);
            pNewPhaseArray->add(pBufferArray);
        }
        mHitNodeArrayArray.add(pNewPhaseArray);
    }
    if (mpOwner != nullptr && mpCallbackSetup != nullptr) {
        (mpOwner->*mpCallbackSetup)(mColliderNode);
    }
}

const MtDTI& uGeometry2Collider::cContactInfo::getDTI() const {
    return uGeometry2Collider::cContactInfo::DTI;
}

const MtDTI& uGeometry2Collider::cNodeGeometryInfo::getDTI() const {
    return uGeometry2Collider::cNodeGeometryInfo::DTI;
}

const MtDTI& uGeometry2Collider::getDTI() const {
    return uGeometry2Collider::DTI;
}

inline uGeometry2Collider::cContactInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGeometry2Collider::cContactInfo::MyDTI uGeometry2Collider::cContactInfo::DTI("uGeometry2Collider::cContactInfo", &::MtObject::DTI, 80ul, 0u, 0u);

inline uGeometry2Collider::cNodeGeometryInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGeometry2Collider::cNodeGeometryInfo::MyDTI uGeometry2Collider::cNodeGeometryInfo::DTI("uGeometry2Collider::cNodeGeometryInfo", &::MtObject::DTI, 88ul, 0u, 0u);

inline uGeometry2Collider::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGeometry2Collider::MyDTI uGeometry2Collider::DTI("uGeometry2Collider", &::uGeometry2Base::DTI, 416ul, 0u, 0u);

inline uGeometry2Collider::uGeometry2Collider() : mColliderNode(nullptr, -1, -1, nullptr) {
    mpRegistNodeParam = nullptr;
    mpOwner = nullptr;
    mpCallbackSetup = nullptr;
    mpCallbackMove = nullptr;
    mpAttachGeometry = nullptr;
    mFlgForceRegistActive = false;
    mFlgForceRegistPassive = false;
    mFlgUseResourceType = false;
    mDefaultType = -1;
    mFlgUseResourceAttribute = false;
    mDefaultAttribute = -1;
    mFlgUseResourceActiveUseFunctionID = false;
    mDefaultActiveUseFunctionID = 1;
    mHitNodeArrayArray.setAutoDelete(true);
}

inline uGeometry2Collider::cContactInfo::cContactInfo() {
    mpHitPassiveNode = nullptr;
    mpHitActiveNode = nullptr;
    mHitActiveNodeGeometryIndex = 0xffffffff;
    mHitPassiveNodeGeometryIndex = 0xffffffff;
    mContactResult.pos = MtVector3::Zero;
    mContactResult.normal = MtVector3::Zero;
    mContactResult.bFind = false;
    mContactResult.toi = 0.0f;
    mContactResult.distance = 0.0f;
}

inline void uGeometry2Collider::cContactInfo::initialize(sCollision::Node& HitActiveNode, sCollision::Node& HitPassiveNode, u32 HitActiveNodeGeometryIndex, u32 HitPassiveNodeGeometryIndex, const MtContact& ContactResult) {
    mpHitActiveNode = &HitActiveNode;
    mpHitPassiveNode = &HitPassiveNode;
    mHitActiveNodeGeometryIndex = HitActiveNodeGeometryIndex;
    mHitPassiveNodeGeometryIndex = HitPassiveNodeGeometryIndex;
    mContactResult = ContactResult;
}

inline void* uGeometry2Collider::cContactInfo::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGeometry2Collider::cContactInfo::DTI)->memAlloc(sz, align, ::uGeometry2Collider::cContactInfo::DTI.::MtDTI::getID());
}

inline void uGeometry2Collider::cNodeGeometryInfo::registGeometry(nCollision::cGeometryExpansion* pGeometry) {
    mpRegistGeometry = pGeometry;
}

inline void uGeometry2Collider::cNodeGeometryInfo::registGeometryParam(cColliderGeometryParam* pGeometryParam) {
    mpRegistGeometryParam = pGeometryParam;
}

