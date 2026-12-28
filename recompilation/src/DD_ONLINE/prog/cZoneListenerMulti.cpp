// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "cZoneListenerMulti.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtCollision.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../XFramework/cZoneListener.h"
#include "cZoneUnitCtrl.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#include "../../XFramework/rZone.h"
#include "res_ptr.h"
#include "../../XFramework/sZone.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cZoneMultiStackNode::MyDTI::newInstance() const {
    return new (16u) cZoneMultiStackNode;
}

MtObject* cZoneContactInfo::MyDTI::newInstance() const {
    return new (16u) cZoneContactInfo;
}

MtObject* cZoneContactPairInfo::MyDTI::newInstance() const {
    return new (16u) cZoneContactPairInfo;
}

MtObject* cZoneContactInfoList::MyDTI::newInstance() const {
    return new (16u) cZoneContactInfoList;
}

void cZoneContactInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHandle", &mHandle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroupId", &mGroupId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffset", &mOffset, 0u, 0u);
}

void cZoneContactPairInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mBasic", static_cast<MtObject*>(&mBasic), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mObject", static_cast<MtObject*>(&mObject), 0u, 0u);
}

void cZoneContactInfoList::initList() {
    if (mContactPairListStart.mLength != 0) {
        u32 v0_0 = mContactPairListStart.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mContactPairListStart.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mContactPairListStart.mpArray[i0_3];
                v1_0 = mContactPairListStart.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mContactPairListStart.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mContactPairListStart.mpArray));
    }
    mContactPairListStart.mpArray = nullptr;
    mContactPairListStart.mBufsiz = 0;
    mContactPairListStart.mLength = 0;
    if (mContactPairListEnd.mLength != 0) {
        u32 v3_0 = mContactPairListEnd.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mContactPairListEnd.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mContactPairListEnd.mpArray[i3_3];
                v4_0 = mContactPairListEnd.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mContactPairListEnd.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mContactPairListEnd.mpArray));
    }
    mContactPairListEnd.mpArray = nullptr;
    mContactPairListEnd.mBufsiz = 0;
    mContactPairListEnd.mLength = 0;
}

cZoneContactInfoList::~cZoneContactInfoList() {
    initList();
}

void cZoneContactInfoList::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mContactPairListStart", static_cast<MtObject*>(&mContactPairListStart), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mContactPairListEnd", static_cast<MtObject*>(&mContactPairListEnd), 0u, 0u);
}

cZoneMultiStackNode::~cZoneMultiStackNode() {
    releaseZone();
}

void cZoneMultiStackNode::setZone(rZone* pZone, const MtVector3& pos) {
    const u32 t0 = cZoneLayout::INVALID_HANDLE;
    if (t0 != mZoneHandle) {
        sZone::getInstance()->deleteZoneHandle(mZoneHandle);
        mZoneHandle = t0;
        mRes.releasePtr();
        u32 handle = sZone::getInstance()->addZoneLayout(pZone, static_cast<const MtDTI*>(nullptr));
        mZoneHandle = handle;
        if (mZoneHandle < sZone::getInstance()->mZoneLayoutArray.mLength) {
            if (sZone::getInstance()->mZoneLayoutArray.mpArray[handle] != nullptr) {
                static_cast<cZoneLayout*>(sZone::getInstance()->mZoneLayoutArray.mpArray[handle])->applyWorldOffset(MtVector3::Zero, pos);
            }
        }
        mRes.setPtr(pZone);
    } else {
        mRes.releasePtr();
        u32 handle = sZone::getInstance()->addZoneLayout(pZone, static_cast<const MtDTI*>(nullptr));
        mZoneHandle = handle;
        if (mZoneHandle < sZone::getInstance()->mZoneLayoutArray.mLength) {
            if (sZone::getInstance()->mZoneLayoutArray.mpArray[handle] != nullptr) {
                static_cast<cZoneLayout*>(sZone::getInstance()->mZoneLayoutArray.mpArray[handle])->applyWorldOffset(MtVector3::Zero, pos);
            }
        }
        mRes.setPtr(pZone);
    }
}

void cZoneMultiStackNode::setZone(rZone* pZone, const MtVector3& pos, const MtQuaternion& quat) {
    const u32 t0 = cZoneLayout::INVALID_HANDLE;
    if (t0 != mZoneHandle) {
        sZone::getInstance()->deleteZoneHandle(mZoneHandle);
        mZoneHandle = t0;
        mRes.releasePtr();
        u32 handle = sZone::getInstance()->addZoneLayout(pZone, static_cast<const MtDTI*>(nullptr));
        mZoneHandle = handle;
        if (mZoneHandle < sZone::getInstance()->mZoneLayoutArray.mLength) {
            if (sZone::getInstance()->mZoneLayoutArray.mpArray[handle] != nullptr) {
                static_cast<cZoneLayout*>(sZone::getInstance()->mZoneLayoutArray.mpArray[handle])->applyWorldOffset(MtVector3::Zero, pos);
            }
        }
        sZone::getInstance()->setQuaternion(handle, quat);
        mRes.setPtr(pZone);
    } else {
        mRes.releasePtr();
        u32 handle = sZone::getInstance()->addZoneLayout(pZone, static_cast<const MtDTI*>(nullptr));
        mZoneHandle = handle;
        if (mZoneHandle < sZone::getInstance()->mZoneLayoutArray.mLength) {
            if (sZone::getInstance()->mZoneLayoutArray.mpArray[handle] != nullptr) {
                static_cast<cZoneLayout*>(sZone::getInstance()->mZoneLayoutArray.mpArray[handle])->applyWorldOffset(MtVector3::Zero, pos);
            }
        }
        sZone::getInstance()->setQuaternion(handle, quat);
        mRes.setPtr(pZone);
    }
}

MtObject* cZoneMultiStack::MyDTI::newInstance() const {
    return new (16u) cZoneMultiStack;
}

bool cZoneMultiStack::createZoneContactInfo(const nZone::cLayoutElement* BasicLERes, u32 ObjectHandle, s32 ObjectLinkType, cZoneContactPairInfo* dst) {
    cZoneLayout* pObjectLayout = sZone::getInstance()->getZoneLayoutFromHandle(ObjectHandle);
    if (pObjectLayout) {
        u32 ObjectLElemNum = pObjectLayout->getLayoutElementNum();
        for (u32 ObjectLElemIdx = 0; ObjectLElemIdx < ObjectLElemNum; ObjectLElemIdx++) {
            const nZone::cLayoutElement* ObjectLERes = pObjectLayout->getLayoutElement(ObjectLElemIdx);
            cZoneCategoryUnitCtrl* ObjectZoneContents = getZoneCategoryUnitCtrl(ObjectLERes);
            if (ObjectZoneContents) {
                dst->setObjectHandle(ObjectHandle);
                dst->setObjectGroupId(ObjectLERes->getContentsPoolGroupID());
                dst->setObjectOffset(pObjectLayout->getWorldOffset());
                if (ObjectZoneContents->getZoneLinkType() == ObjectLinkType) {
                    if (ObjectZoneContents->getZoneLinkType() == 1) {
                        dst->setObjectGroupId(99);
                    } else if (ObjectZoneContents->getZoneLinkType() == 2) {
                        dst->setObjectGroupId(100);
                    }
                    bool isContact = isContactShape(BasicLERes->getShapeInfoConst(), ObjectLERes->getShapeInfoConst(), dst);
                    if (isContact) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool cZoneMultiStack::isContactShape(const nZone::ShapeInfoBase* pBasicShape, const nZone::ShapeInfoBase* pObjectShape, cZoneContactPairInfo* dst) {
    MtAABB BasicAABB = pBasicShape->getAABB();
    BasicAABB.maxpos += dst->getBasic()->getOffset();
    BasicAABB.minpos += dst->getBasic()->getOffset();
    MtAABB ObjectAABB = pObjectShape->getAABB();
    ObjectAABB.maxpos += dst->getObject()->getOffset();
    ObjectAABB.minpos += dst->getObject()->getOffset();
    ObjectAABB.maxpos += 50.0f;
    ObjectAABB.minpos -= 50.0f;
    return MtCollision::intersect(BasicAABB, ObjectAABB);
}

void cZoneMultiStack::createZoneContactInfo(u32 BasicHandle, u32 ObjectHandle, u32 BasicIdx, u32 ObjectIdx) {
    cZoneLayout* pBasicLayout = sZone::getInstance()->getZoneLayoutFromHandle(BasicHandle);
    if (pBasicLayout == nullptr) {
        return;
    }
    u32 BasicLElemNum = pBasicLayout->getLayoutElementNum();
    for (u32 BasicLElemIdx = 0; BasicLElemIdx < BasicLElemNum; BasicLElemIdx++) {
        const nZone::cLayoutElement* BasicLERes = pBasicLayout->getLayoutElement(BasicLElemIdx);
        cZoneCategoryUnitCtrl* pBasicZoneContents = getZoneCategoryUnitCtrl(BasicLERes);
        if (pBasicZoneContents == nullptr) {
            continue;
        }
        cZoneContactPairInfo* dst = new (16u) cZoneContactPairInfo();
        if (dst == nullptr) {
            continue;
        }
        dst->setBasicHandle(BasicHandle);
        dst->setBasicGroupId(BasicLERes->getContentsPoolGroupID());
        dst->setBasicOffset(pBasicLayout->mWorldOffset);
        bool isContact = false;
        switch (pBasicZoneContents->getZoneLinkType()) {
        case 1:
            dst->setBasicGroupId(99);
            isContact = createZoneContactInfo(BasicLERes, ObjectHandle, 2, dst);
            if (isContact) {
                mNotifiedStack.at(BasicIdx)->addZoneContactInfoListStart(dst);
            }
            break;
        case 2:
            dst->setBasicGroupId(100);
            isContact = createZoneContactInfo(BasicLERes, ObjectHandle, 1, dst);
            if (isContact) {
                mNotifiedStack.at(BasicIdx)->addZoneContactInfoListEnd(dst);
            }
            break;
        }
        if (!isContact) {
            delete dst;
        }
    }
}

void cZoneMultiStack::updateZoneContactInfo() {
    u32 t0 = mNotifiedStack.length();
    for (u32 t1 = 0; t1 < t0; t1++) {
        static_cast<cZoneMultiStackNode*>(mNotifiedStack.MtArray::operator[](t1))->resetZoneContactInfo();
    }
    t0 = mNotifiedStack.length();
    for (u32 t1 = 0; t1 < t0; t1++) {
        const u32 t2 = static_cast<cZoneMultiStackNode*>(mNotifiedStack.MtArray::operator[](t1))->getZoneHandle();
        for (u32 t3 = 0; t3 < t0; t3++) {
            if (t1 != t3) {
                createZoneContactInfo(t2, static_cast<cZoneMultiStackNode*>(mNotifiedStack.MtArray::operator[](t3))->getZoneHandle(), t1, t3);
            }
        }
    }
}

bool cZoneMultiStack::isZoneContact(u32 BasicHandle, u32 ObjectHandle, s8 BasicGroupNo, s32 ObjectGroupNo) {
    u32 ZoneNum = mNotifiedStack.length();
    for (u32 ZoneIdx = 0; ZoneIdx < ZoneNum; ZoneIdx++) {
        cZoneMultiStackNode* pStack = mNotifiedStack.at(ZoneIdx);
        if (pStack->mZoneHandle == BasicHandle) {
            cZoneContactPairInfo ckData;
            ckData.setBasicHandle(BasicHandle);
            ckData.setBasicGroupId(BasicGroupNo);
            ckData.setObjectHandle(ObjectHandle);
            ckData.setObjectGroupId(ObjectGroupNo);
            if (BasicGroupNo == 99) {
                return pStack->isZoneContactStart(&ckData);
            }
            if (BasicGroupNo == 100) {
                return pStack->isZoneContactEnd(&ckData);
            }
        }
    }
    return false;
}

u32 cZoneMultiStack::addZone(rZone* pZone, const MtVector3& pos) {
    if (pZone == nullptr) {
        return ::cZoneLayout::INVALID_HANDLE;
    }
    MtAutoCriticalSection cs(&mCS);
    cZoneMultiStackNode* p_stack = new (16u) cZoneMultiStackNode;
    p_stack->setZone(pZone, pos);
    mNotifiedStack.add(p_stack);
    return p_stack->getZoneHandle();
}

u32 cZoneMultiStack::addZone(rZone* pZone, const MtVector3& pos, const MtQuaternion& quat) {
    if (pZone == nullptr) {
        return ::cZoneLayout::INVALID_HANDLE;
    }
    MtAutoCriticalSection cs(&mCS);
    cZoneMultiStackNode* p_stack = new (16u) cZoneMultiStackNode;
    p_stack->setZone(pZone, pos, quat);
    mNotifiedStack.add(p_stack);
    return p_stack->getZoneHandle();
}

void cZoneMultiStack::releaseZone(u32 handle) {
    MtAutoCriticalSection cs(&mCS);
    u32 num = mNotifiedStack.length();
    for (u32 i = 0; i < num; i++) {
        cZoneMultiStackNode* p_stack = mNotifiedStack[i];
        if (p_stack == nullptr) {
            continue;
        }
        if (p_stack->getZoneHandle() == handle) {
            mNotifiedStack.erase(i);
            break;
        }
    }
}

void cZoneMultiStack::releaseZoneAll() {
    if (scePthreadMutexLock(&mCS.mCSection) == 0) {
        if (mNotifiedStack.mAutoDelete) {
            u32 v3_0;
            if (mNotifiedStack.mLength != 0) {
                u32 v0_0 = mNotifiedStack.mLength;
                unsigned int i0_3 = 0;
                u32 v1_0;
                for (;;) {
                    if (mNotifiedStack.mpArray[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        delete mNotifiedStack.mpArray[i0_3];
                        v1_0 = mNotifiedStack.mLength;
                    }
                    if ((i0_3 + 1u) < v1_0) {
                        v0_0 = v1_0;
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
                v3_0 = v1_0;
            } else {
                v3_0 = 0;
            }
            memset(static_cast<void*>(mNotifiedStack.mpArray), 0, static_cast<size_t>(v3_0) * 8);
        }
        mNotifiedStack.mLength = 0;
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return;
        }
    }
    abort();
}

u32 cZoneMultiStack::getZoneNum() const {
    return mNotifiedStack.mLength;
}

u32 cZoneMultiStack::getZoneHandle(u32 idx) {
    if (idx < mNotifiedStack.mLength) {
        if (mNotifiedStack.getBuffer()[static_cast<int>(idx)] != nullptr) {
            return static_cast<cZoneMultiStackNode*>(mNotifiedStack.getBuffer()[static_cast<int>(idx)])->mZoneHandle;
        }
    }
    return cZoneLayout::INVALID_HANDLE;
}

MtObject* cZoneMultiListener::MyDTI::newInstance() const {
    return new (16u) cZoneMultiListener;
}

cZoneMultiListener::cZoneMultiListener() {
    mpCallbackFunc = nullptr;
    mpCallbackOwner = nullptr;
    mNotifiedStackNum = 0;
    mCheckHandle = cZoneLayout::INVALID_HANDLE;
    mCheckPos = MtVector3::Zero;
    mCheckLine = MtLineSegment(MtVector3::Zero, MtVector3::Zero);
    mLastHitNum = 0;
    mIsLine = false;
}

void cZoneMultiListener::moveMultiListener(cZoneMultiStack* pStack) {
    if (pStack == nullptr) {
        return;
    }
    mNotifiedStackNum = 0;
    mLastHitNum = 0;
    u32 num = pStack->getZoneNum();
    for (u32 i = 0; i < num; i++) {
        u32 handle = pStack->getZoneHandle(i);
        if (cZoneLayout::INVALID_HANDLE == handle) {
            continue;
        }
        mCheckHandle = handle;
        sZone::getInstance()->addListener(this, handle);
        if (mIsLine) {
            sZone::getInstance()->moveListenerLineSegment(this);
        } else {
            sZone::getInstance()->moveListener(this);
        }
        sZone::getInstance()->removeListener(this);
    }
    s32 max_prio = -1;
    for (u32 i = 0; i < mNotifiedStackNum; i++) {
        const nZone::cLayoutElement* p_elm = mNotifiedStack[i].pElement;
        if (p_elm == nullptr) {
            continue;
        }
        if (max_prio < p_elm->getPriority()) {
            max_prio = p_elm->getPriority();
        }
    }
    if (max_prio >= 0) {
        for (u32 i = 0; i < mNotifiedStackNum; i++) {
            const nZone::cLayoutElement* p_elm = mNotifiedStack[i].pElement;
            if (max_prio == p_elm->getPriority()) {
                if (mLastHitNum < 16) {
                    mpLastHit[mLastHitNum] = mNotifiedStack[i];
                    mLastHitNum++;
                }
            }
        }
    }
    CallbackFunc p_func = mpCallbackFunc;
    if (p_func != nullptr) {
        for (u32 i = 0; i < mLastHitNum; i++) {
            (mpCallbackOwner->*p_func)(*mpLastHit[i].pElement);
        }
    }
}

void cZoneMultiListener::notified(const nZone::cLayoutElement& e) {
    if (mNotifiedStackNum <= 47u) {
        mNotifiedStack.elems[mNotifiedStackNum].pElement = &e;
        u32 t0 = mNotifiedStackNum;
        mNotifiedStack.elems[(t0 <= 47u) ? t0 : 0u].Handle = mCheckHandle;
        mNotifiedStackNum = t0 + 1u;
    }
}

MtObject* cZoneListenerMulti::MyDTI::newInstance() const {
    return new (16u) cZoneListenerMulti;
}

const MtDTI& cZoneContactInfo::getDTI() const {
    return cZoneContactInfo::DTI;
}

const MtDTI& cZoneContactPairInfo::getDTI() const {
    return cZoneContactPairInfo::DTI;
}

const MtDTI& cZoneMultiListener::getDTI() const {
    return cZoneMultiListener::DTI;
}

MtVector3 cZoneMultiListener::myPos() {
    return mCheckPos;
}

MtLineSegment cZoneMultiListener::myLineSegment() {
    return mCheckLine;
}

const MtDTI& cZoneContactInfoList::getDTI() const {
    return cZoneContactInfoList::DTI;
}

const MtDTI& cZoneMultiStackNode::getDTI() const {
    return cZoneMultiStackNode::DTI;
}

const MtDTI& cZoneListenerMulti::getDTI() const {
    return cZoneListenerMulti::DTI;
}

const MtDTI& cZoneMultiStack::getDTI() const {
    return cZoneMultiStack::DTI;
}

bool cZoneContactInfoList::isContactEnd(cZoneContactPairInfo* pData) {
    return isContact(pData, mContactPairListEnd);
}

bool cZoneContactInfoList::isContactStart(cZoneContactPairInfo* pData) {
    return isContact(pData, mContactPairListStart);
}

inline cZoneMultiStackNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneMultiStackNode::MyDTI cZoneMultiStackNode::DTI("cZoneMultiStackNode", &::cAIObject::DTI, 96ul, 0u, 0u);

inline cZoneContactInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneContactInfo::MyDTI cZoneContactInfo::DTI("cZoneContactInfo", &::MtObject::DTI, 48ul, 0u, 0u);

inline cZoneContactPairInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneContactPairInfo::MyDTI cZoneContactPairInfo::DTI("cZoneContactPairInfo", &::MtObject::DTI, 112ul, 0u, 0u);

inline cZoneContactInfoList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneContactInfoList::MyDTI cZoneContactInfoList::DTI("cZoneContactInfoList", &::MtObject::DTI, 72ul, 0u, 0u);

inline cZoneMultiStack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneMultiStack::MyDTI cZoneMultiStack::DTI("cZoneMultiStack", &::cAIObject::DTI, 48ul, 0u, 0u);

inline cZoneMultiListener::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneMultiListener::MyDTI cZoneMultiListener::DTI("cZoneMultiListener", &::cZoneListener::DTI, 1168ul, 0u, 0u);

inline cZoneListenerMulti::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneListenerMulti::MyDTI cZoneListenerMulti::DTI("cZoneListenerMulti", &::cZoneMultiListener::DTI, 1216ul, 0u, 0u);

template MtTypedArray<cZoneContactPairInfo>::~MtTypedArray();

template MtTypedArray<cZoneMultiStackNode>::~MtTypedArray();

