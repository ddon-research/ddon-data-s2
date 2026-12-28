// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpActionRequest.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "../../XFramework/cUnit.h"
#include "cpActionSelect.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpActionRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpActionRequest::MyDTI cpActionRequest::DTI("cpActionRequest", &::cpComponent::DTI, 200ul, 0u, 0u);

MtObject* cpActionRequest::MyDTI::newInstance() const {
    return new (16u) cpActionRequest;
}

void* cpActionRequest::operator new(size_t sz, u32 align) {
    return cpActionRequest::getAllocator()->memAlloc(sz, align, cpActionRequest::DTI.getID());
}

cpActionRequest::cpActionRequest() {
    mpModel = nullptr;
    mBlowActionReq = 0xFFFFFFFF;
    mHighPriorityActionReq = 0xFFFFFFFF;
    mTouchActionReq = 0xFFFFFFFF;
    mShrinkActionReq = 0xFFFFFFFF;
    mLandActionReq = 0xFFFFFFFF;
    mDamageActionReq = 0xFFFFFFFF;
    mFallActionReq = 0xFFFFFFFF;
    mEndActionReq = 0xFFFFFFFF;
    mBlowAction = 0xFFFFFFFF;
    mRequestActionReq = 0xFFFFFFFF;
    mTouchAction = 0xFFFFFFFF;
    mShrinkAction = 0xFFFFFFFF;
    mLandAction = 0xFFFFFFFF;
    mDamageAction = 0xFFFFFFFF;
    mFallAction = 0xFFFFFFFF;
    mEndAction = 0xFFFFFFFF;
    mIsArgument = false;
    mRequestActionNoSend = false;
    mEndActionNoSend = false;
    mFparam2 = 0.0f;
    mFparam3 = 0.0f;
    mFparam0 = 0.0f;
    mFparam1 = 0.0f;
    mUparam2 = 0;
    mUparam3 = 0;
    mUparam0 = 0;
    mUparam1 = 0;
    mLandActionNoSend = true;
    mFallActionNoSend = true;
    mDamageActionNoSend = false;
    mTouchActionNoSend = false;
    mShrinkActionNoSend = false;
    mBlowActionNoSend = false;
    mSetActionType = RESULT_NONE;
}

void cpActionRequest::resetNoSendFlag() {
    mRequestActionNoSend = false;
    mEndActionNoSend = false;
    mLandActionNoSend = true;
    mFallActionNoSend = true;
    mDamageActionNoSend = false;
    mTouchActionNoSend = false;
    mShrinkActionNoSend = false;
    mBlowActionNoSend = false;
    mSetActionType = RESULT_NONE;
}

cpActionRequest::~cpActionRequest() {
}

void cpActionRequest::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
    if (mpModel == nullptr) {
        return;
    }
    if (static_cast<uDDOModel*>(getOwner())->getActionSelectPtr() == nullptr) {
        return;
    }
    static_cast<uDDOModel*>(getOwner())->getActionSelectPtr()->callbackGetAutoAction.cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpActionRequest::callbackGetAutoAction, "");
    mpModel->getActionSelectPtr()->callbackGetDamageAction.cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpActionRequest::callbackGetDamageAction, "");
    mpModel->getActionSelectPtr()->callbackGetTouchAction.cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpActionRequest::callbackGetTouchAction, "");
    mpModel->getActionSelectPtr()->callbackGetEndAction.cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpActionRequest::callbackGetEndAction, "");
    mpModel->getActionSelectPtr()->callbackGetRequestAction.cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpActionRequest::callbackGetRequestAction, "");
    mpModel->getActionSelectPtr()->callbackGetHighPriorityAction.cDelegateCore<unsigned int, unsigned int (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpActionRequest::callbackGetHighPriorityAction, "");
}

u32 cpActionRequest::callbackGetAutoAction() {
    u32 t0 = mLandActionReq;
    if (t0 != 0xFFFFFFFFu) {
        mSetActionType = RESULT_LAND;
        mLandActionReq = 0xFFFFFFFF;
        mFallActionReq = 0xFFFFFFFF;
        return t0;
    } else {
        u32 t1 = mFallActionReq;
        if (t1 != 0xFFFFFFFFu) {
            mSetActionType = RESULT_FALL;
            mLandActionReq = 0xFFFFFFFF;
            mFallActionReq = 0xFFFFFFFF;
            return t1;
        } else {
            mLandActionReq = 0xFFFFFFFF;
            mFallActionReq = 0xFFFFFFFF;
            return 0xFFFFFFFF;
        }
    }
}

u32 cpActionRequest::callbackGetDamageAction() {
    u32 t0 = mDamageActionReq;
    if (t0 != 0xFFFFFFFFu) {
        mDamageAction = 0xFFFFFFFF;
        mSetActionType = RESULT_DAMAGE;
        mDamageActionReq = 0xFFFFFFFF;
        mBlowActionReq = 0xFFFFFFFF;
        mShrinkActionReq = 0xFFFFFFFF;
        return t0;
    } else {
        u32 t1 = mBlowActionReq;
        if (t1 != 0xFFFFFFFFu) {
            mSetActionType = RESULT_BLOW;
            mDamageActionReq = 0xFFFFFFFF;
            mBlowActionReq = 0xFFFFFFFF;
            mShrinkActionReq = 0xFFFFFFFF;
            return t1;
        } else {
            u32 t2 = mShrinkActionReq;
            if (t2 != 0xFFFFFFFFu) {
                mSetActionType = RESULT_SHRINK;
                mDamageActionReq = 0xFFFFFFFF;
                mBlowActionReq = 0xFFFFFFFF;
                mShrinkActionReq = 0xFFFFFFFF;
                return t2;
            } else {
                mDamageActionReq = 0xFFFFFFFF;
                mBlowActionReq = 0xFFFFFFFF;
                mShrinkActionReq = 0xFFFFFFFF;
                return 0xFFFFFFFF;
            }
        }
    }
}

u32 cpActionRequest::callbackGetTouchAction() {
    u32 ActNo = mTouchActionReq;
    if (ActNo != 0xFFFFFFFFu) {
        mSetActionType = RESULT_TOUCH;
        mTouchActionReq = 0xFFFFFFFF;
        return ActNo;
    } else {
        mTouchActionReq = 0xFFFFFFFF;
        return 0xFFFFFFFF;
    }
}

u32 cpActionRequest::callbackGetEndAction() {
    u32 ActNo = mEndActionReq;
    if (ActNo != 0xFFFFFFFFu) {
        mSetActionType = RESULT_END;
        mEndActionReq = 0xFFFFFFFF;
        return ActNo;
    } else {
        mEndActionReq = 0xFFFFFFFF;
        return 0xFFFFFFFF;
    }
}

u32 cpActionRequest::callbackGetRequestAction() {
    u32 ActNo = mRequestActionReq;
    if (ActNo != 0xFFFFFFFFu) {
        mSetActionType = RESULT_ACTION_REQ;
        mRequestActionReq = 0xFFFFFFFF;
        return ActNo;
    } else {
        mRequestActionReq = 0xFFFFFFFF;
        return 0xFFFFFFFF;
    }
}

u32 cpActionRequest::callbackGetHighPriorityAction() {
    u32 ActNo = mHighPriorityActionReq;
    if (ActNo != 0xFFFFFFFFu) {
        mSetActionType = RESULT_HIGH;
        mHighPriorityActionReq = 0xFFFFFFFF;
        return ActNo;
    } else {
        mHighPriorityActionReq = 0xFFFFFFFF;
        return 0xFFFFFFFF;
    }
}

void cpActionRequest::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpActionRequest::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpActionRequest::clearReqestActionAll() {
    mHighPriorityActionReq = 0xFFFFFFFF;
    mShrinkActionReq = 0xFFFFFFFF;
    mBlowActionReq = 0xFFFFFFFF;
    mDamageActionReq = 0xFFFFFFFF;
    mTouchActionReq = 0xFFFFFFFF;
    mEndActionReq = 0xFFFFFFFF;
    mLandActionReq = 0xFFFFFFFF;
    mRequestActionReq = 0xFFFFFFFF;
    mFallActionReq = 0xFFFFFFFF;
    mIsArgument = false;
    mFparam2 = 0.0f;
    mFparam3 = 0.0f;
    mFparam0 = 0.0f;
    mFparam1 = 0.0f;
    mUparam2 = 0;
    mUparam3 = 0;
    mUparam0 = 0;
    mUparam1 = 0;
}

bool cpActionRequest::checkNoSendFlag() {
    if (!mIsArgument) {
        switch (mSetActionType) {
            case RESULT_ACTION_REQ:
            {
                return mRequestActionNoSend;
            }
            case RESULT_FALL:
            {
                return mFallActionNoSend;
            }
            case RESULT_END:
            {
                return mEndActionNoSend;
            }
            case RESULT_LAND:
            {
                return mLandActionNoSend;
            }
            case RESULT_DAMAGE:
            {
                return mDamageActionNoSend;
            }
            case RESULT_TOUCH:
            {
                return mTouchActionNoSend;
            }
            case RESULT_SHRINK:
            {
                return mShrinkActionNoSend;
            }
            case RESULT_BLOW:
            {
                return mBlowActionNoSend;
            }
            default:
            {
                return false;
            }
        }
    } else {
        return true;
    }
}

const MtDTI& cpActionRequest::getDTI() const {
    return cpActionRequest::DTI;
}

