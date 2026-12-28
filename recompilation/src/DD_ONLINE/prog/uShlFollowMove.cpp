// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlFollowMove.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nShlBase.h"
#include "../../generated/shared/nSound.constants.h"
#include "sControlManager.h"
#include "sSetManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamFollowMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamFollowMove::DTI)->memFree(p_addr);
}

MtObject* uShlFollowMove::MyDTI::newInstance() const {
    return new (16u) uShlFollowMove;
}

MtObject* cShlParamFollowMove::MyDTI::newInstance() const {
    return new (16u) cShlParamFollowMove;
}

const cShlParamFollowMove* uShlFollowMove::getShlParam() const {
    return static_cast<const cShlParamFollowMove*>(getShlParamBase());
}

uShlFollowMove::uShlFollowMove() {
    mAliveOwnerStatus = 0;
    mpConstOwner = nullptr;
}

uShlFollowMove::~uShlFollowMove() {
}

void uShlFollowMove::updatePtr() {
    this->uShlBase::updatePtr();
    if (mpConstOwner == nullptr) {
        return;
    }
    if (mpConstOwner->isEnable()) {
        return;
    }
    mpConstOwner = nullptr;
}

void uShlFollowMove::setup() {
    uShlBase::setup();
    uDDOModel* pConstOwner = mpConstOwner;
    if (pConstOwner == nullptr) {
        if (getShlParam()->isNoConstOwner) {
            return;
        }
        if (getShlParam()->mConstOwnerType == cShlParamFollowMove::CONST_SHELL_TARGET) {
            uBaseModel* ptarget = sSetManager::getInstance()->getLayoutUnit(mTargetUId);
            if (ptarget != nullptr && ptarget->isKindOf(uDDOModel::DTI)) {
                pConstOwner = static_cast<uDDOModel*>(ptarget);
            } else {
                requestKill();
                return;
            }
        } else if (getShlParam()->mConstOwnerType == cShlParamFollowMove::CONST_SHELL_OWNER) {
            pConstOwner = mpOwner;
        } else {
            pConstOwner = mpOwner;
        }
    }
    if (pConstOwner != nullptr) {
        if (getShlParam()->jointNo == -1) {
            mPos = pConstOwner->getWorldPos();
            MtVector3 ofs = getShlParam()->offset.transformNormal(pConstOwner->getWorldMatrix(-1));
            ofs.y *= 100.0f;
            if (!mShotReqInfo.mIsConst) {
                mPos += ofs;
            }
        } else {
            if (!mShotReqInfo.mIsConst) {
                MtMatrix mat = pConstOwner->getWorldMatrix(getShlParam()->jointNo);
                MtVector3 ofs = getShlParam()->offset;
                mPos = ofs.transformCoord(mat);
            }
        }
        if (mShotReqInfo.mIsConst) {
            uControl* pControl = sControlManager::getInstance()->getUnitFromUniqueId(mShotReqInfo.mConstUId);
            if (pControl != nullptr) {
                uDDOModel* pTag = pControl->getObjModel();
                setTarget(pTag);
            }
            setParentFlags(1);
        }
    }
}

void uShlFollowMove::updateSub() {
    if (mpOwner == nullptr) {
        return;
    }
    if (mAliveOwnerStatus != 0) {
        if ((mpOwner->mObjStatus & mAliveOwnerStatus) == 0) {
            setOwnerSignal(1, 0.0f);
        }
    }
    if (getOwnerSignal() == 1) {
        requestKill();
        return;
    }
    uDDOModel* pConstOwner = mpConstOwner;
    if (pConstOwner == nullptr) {
        if (getShlParam()->isNoConstOwner) {
            return;
        }
        pConstOwner = mpOwner;
    }
    if (pConstOwner == nullptr) {
        if (mpParentTarget == nullptr) {
            requestKill();
            return;
        }
        pConstOwner = mpOwner;
    }
    if (pConstOwner != nullptr) {
        if (getShlParam()->jointNo == -1) {
            mPos = pConstOwner->getWorldPos();
            MtVector3 ofs = getShlParam()->offset.transformNormal(pConstOwner->getWorldMatrix(-1));
            ofs.y *= 100.0f;
            if (mShotReqInfo.mIsConst) {
                return;
            }
            mPos += ofs;
        } else {
            if (mShotReqInfo.mIsConst) {
                return;
            }
            MtMatrix mat = pConstOwner->getWorldMatrix(getShlParam()->jointNo);
            MtVector3 ofs(getShlParam()->offset.x, getShlParam()->offset.y, getShlParam()->offset.z);
            mPos = ofs.transformCoord(mat);
        }
    }
}

void uShlFollowMove::kill() {
    if (mShotReqInfo.mIsConst) {
        if (getTarget() != nullptr) {
            uDDOModel* t0 = getTarget();
            mPos.x = t0->mPos.x;
            mPos.y = t0->mPos.y;
            mPos.z = t0->mPos.z;
            mPos.pad_ = 0.0f;
            this->uShlBase::kill();
        } else {
            this->uShlBase::kill();
        }
    } else {
        this->uShlBase::kill();
    }
}

uDDOModel* uShlFollowMove::getConstOwner() const {
    if (mpConstOwner == nullptr) {
        if ((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(getShlParamBase()) + 384)) == 0) {
            return mpOwner;
        } else {
            return nullptr;
        }
    } else {
        return mpConstOwner;
    }
}

void cShlParamFollowMove::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "jointNo", &jointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "offset", &offset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isNoConstOwner", &isNoConstOwner, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "followLimitId", reinterpret_cast<s32*>(&followLimitId), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConstOwnerType", reinterpret_cast<s32*>(&mConstOwnerType), 0u, 0u);
}

const MtDTI& cShlParamFollowMove::getDTI() const {
    return cShlParamFollowMove::DTI;
}

MtDTI& cShlParamFollowMove::getShlDTI() const {
    return uShlFollowMove::DTI;
}

void cShlParamFollowMove::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamFollowMove* pParam = static_cast<const cShlParamFollowMove*>(pParamBase);
    jointNo = pParam->jointNo;
    offset = pParam->offset;
    isNoConstOwner = pParam->isNoConstOwner;
    followLimitId = pParam->followLimitId;
    mConstOwnerType = pParam->mConstOwnerType;
}

const MtDTI& uShlFollowMove::getDTI() const {
    return uShlFollowMove::DTI;
}

inline uShlFollowMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlFollowMove::MyDTI uShlFollowMove::DTI("uShlFollowMove", &::uShlBase::DTI, 10944ul, 0u, 0u);

inline cShlParamFollowMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamFollowMove::MyDTI cShlParamFollowMove::DTI("cShlParamFollowMove", &::cShlParamBase::DTI, 400ul, 0u, 0u);

