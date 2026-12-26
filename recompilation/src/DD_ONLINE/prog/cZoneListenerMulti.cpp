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

const MtDTI& cZoneContactInfo::getDTI() const {
    return cZoneContactInfo::DTI;
}

void cZoneContactInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHandle", &mHandle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroupId", &mGroupId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffset", &mOffset, 0u, 0u);
}

MtObject* cZoneContactInfo::MyDTI::newInstance() const {
    return new (16u) cZoneContactInfo;
}

const MtDTI& cZoneContactInfoList::getDTI() const {
    return cZoneContactInfoList::DTI;
}

cZoneContactInfoList::~cZoneContactInfoList() {
    initList();
}

void cZoneContactInfoList::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mContactPairListStart", static_cast<MtObject*>(&mContactPairListStart), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mContactPairListEnd", static_cast<MtObject*>(&mContactPairListEnd), 0u, 0u);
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

bool cZoneContactInfoList::isContactStart(cZoneContactPairInfo* pData) {
    return isContact(pData, mContactPairListStart);
}

bool cZoneContactInfoList::isContactEnd(cZoneContactPairInfo* pData) {
    return isContact(pData, mContactPairListEnd);
}

MtObject* cZoneContactInfoList::MyDTI::newInstance() const {
    return new (16u) cZoneContactInfoList;
}

const MtDTI& cZoneContactPairInfo::getDTI() const {
    return cZoneContactPairInfo::DTI;
}

void cZoneContactPairInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mBasic", static_cast<MtObject*>(&mBasic), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mObject", static_cast<MtObject*>(&mObject), 0u, 0u);
}

MtObject* cZoneContactPairInfo::MyDTI::newInstance() const {
    return new (16u) cZoneContactPairInfo;
}

const MtDTI& cZoneListenerMulti::getDTI() const {
    return cZoneListenerMulti::DTI;
}

MtObject* cZoneListenerMulti::MyDTI::newInstance() const {
    return new (16u) cZoneListenerMulti;
}

const MtDTI& cZoneMultiListener::getDTI() const {
    return cZoneMultiListener::DTI;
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

__attribute__((weak)) void cZoneMultiListener::moveMultiListener(cZoneMultiStack* pStack) {
    DDON_STUB("cZoneMultiListener::moveMultiListener")
    /* stub */
}

void cZoneMultiListener::notified(const nZone::cLayoutElement& e) {
    if (mNotifiedStackNum <= 47u) {
        mNotifiedStack.elems[mNotifiedStackNum].pElement = &e;
        u32 t0 = mNotifiedStackNum;
        mNotifiedStack.elems[(t0 <= 47u) ? t0 : 0u].Handle = mCheckHandle;
        mNotifiedStackNum = t0 + 1u;
    }
}

MtVector3 cZoneMultiListener::myPos() {
    return mCheckPos;
}

MtLineSegment cZoneMultiListener::myLineSegment() {
    return mCheckLine;
}

MtObject* cZoneMultiListener::MyDTI::newInstance() const {
    return new (16u) cZoneMultiListener;
}

const MtDTI& cZoneMultiStack::getDTI() const {
    return cZoneMultiStack::DTI;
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

__attribute__((weak)) void cZoneMultiStack::createZoneContactInfo(u32 BasicHandle, u32 ObjectHandle, u32 BasicIdx, u32 ObjectIdx) {
    DDON_STUB("cZoneMultiStack::createZoneContactInfo")
    /* stub */
}

__attribute__((weak)) bool cZoneMultiStack::createZoneContactInfo(const nZone::cLayoutElement* BasicLERes, u32 ObjectHandle, s32 ObjectLinkType, cZoneContactPairInfo* dst) {
    DDON_STUB("cZoneMultiStack::createZoneContactInfo")
    return {};
}

__attribute__((weak)) bool cZoneMultiStack::isContactShape(const nZone::ShapeInfoBase* pBasicShape, const nZone::ShapeInfoBase* pObjectShape, cZoneContactPairInfo* dst) {
    DDON_STUB("cZoneMultiStack::isContactShape")
    return {};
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

__attribute__((weak)) bool cZoneMultiStack::isZoneContact(u32 BasicHandle, u32 ObjectHandle, s8 BasicGroupNo, s32 ObjectGroupNo) {
    DDON_STUB("cZoneMultiStack::isZoneContact")
    return {};
}

MtObject* cZoneMultiStack::MyDTI::newInstance() const {
    return new (16u) cZoneMultiStack;
}

const MtDTI& cZoneMultiStackNode::getDTI() const {
    return cZoneMultiStackNode::DTI;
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

MtObject* cZoneMultiStackNode::MyDTI::newInstance() const {
    return new (16u) cZoneMultiStackNode;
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

