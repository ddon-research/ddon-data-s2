// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uScrollCollisionSbc.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rCollision.h"
#include "sCollision.h"
#include "uModel.h"
#include "uScrollCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uScrollCollisionSbc::usage() {
}

const MtDTI& uScrollCollisionSbc::getDTI() const {
    return uScrollCollisionSbc::DTI;
}

uScrollCollisionSbc::~uScrollCollisionSbc() {
    if ((sCollision::mpInstance) != nullptr) {
        if (!mFlgHandleRegistByOutside) {
            (sCollision::mpInstance)->sCollision::reserveUnregistResource(mSbcHandle);
        }
    }
    mSbcHandle = 0xFFFFFFFF;
    if (mpRSbc == nullptr) {
        return;
    }
    mpRSbc->release();
    mpRSbc = nullptr;
}

__attribute__((weak)) void uScrollCollisionSbc::createProperty(MtPropertyList& s) {
    DDON_STUB("uScrollCollisionSbc::createProperty")
    /* stub */
}

void uScrollCollisionSbc::setup() {
    this->cUnit::setup();
}

void uScrollCollisionSbc::move() {
    if (mFlgEnableOwner && (mpOwner == nullptr || mpOwner->getBeFlag() == BEFLAG_PRE_DELETE || mpOwner->getBeFlag() == BEFLAG_DELETE)) {
        if (mUnitAttr & UATTR_FIX) {
            return;
        }
        if (mBeFlag == BEFLAG_PRE_MOVE || mBeFlag == BEFLAG_MOVE) {
            mBeFlag = BEFLAG_PRE_DELETE;
        }
        return;
    }
    if (mpOwner == nullptr) {
        return;
    }
    if (mSbcHandle == 0xffffffff) {
        mFlgBeforeOwnerMove = false;
        return;
    }
    bool FlgNowOwnerMove = false;
    if (mpOwner->mBeFlag == BEFLAG_MOVE && (mpOwner->mUnitAttr & UATTR_MOVE)) {
        FlgNowOwnerMove = true;
    }
    if (!mFlgHandleRegistByOutside && mFlgEnableActiveLink) {
        switch (mMoveTargetLimitMode) {
        case MODE_ALL:
            if (!FlgNowOwnerMove) {
                sCollision::getInstance()->setActive(mSbcHandle, false);
                mFlgBeforeOwnerMove = false;
                return;
            }
            sCollision::getInstance()->setActive(mSbcHandle, true);
            break;
        case MODE_TARGET_PARTS_INDEX_ONLY:
            if (!FlgNowOwnerMove) {
                sCollision::getInstance()->setPartsActiveByIndex(mSbcHandle, mMoveTargetPartsIndex, false);
                mFlgBeforeOwnerMove = false;
                return;
            }
            sCollision::getInstance()->setPartsActiveByIndex(mSbcHandle, mMoveTargetPartsIndex, true);
            break;
        case MODE_TARGET_PARTS_ID_ONLY:
            if (!FlgNowOwnerMove) {
                sCollision::getInstance()->setPartsActive(mSbcHandle, mMoveTargetPartsID, false);
                mFlgBeforeOwnerMove = false;
                return;
            }
            sCollision::getInstance()->setPartsActive(mSbcHandle, mMoveTargetPartsID, true);
            break;
        }
    }
    moveConnect();
}

void uScrollCollisionSbc::sync() {
}

void uScrollCollisionSbc::moveAfter() {
}

void uScrollCollisionSbc::draw(cDraw* pDraw) {
}

rCollision* uScrollCollisionSbc::getRegistResource() {
    return mpRSbc;
}

u32 uScrollCollisionSbc::getSbcType() {
    return (sCollision::mpInstance)->sCollision::getType(mSbcHandle);
}

void uScrollCollisionSbc::setSbcType(u32 NewSbcType) {
    (sCollision::mpInstance)->sCollision::setType(mSbcHandle, NewSbcType);
}

u32 uScrollCollisionSbc::getSbcGroupByBit() {
    return (sCollision::mpInstance)->sCollision::getSbcGroupByBitFromHandle(mSbcHandle);
}

void uScrollCollisionSbc::setSbcGroupByBit(u32 NewScrollGroupBit) {
    (sCollision::mpInstance)->sCollision::setSbcGroupByBitFromHandle(NewScrollGroupBit, mSbcHandle);
}

void uScrollCollisionSbc::registOwner(uModel* pOwner) {
    if (mpOwner == pOwner) {
        return;
    }
    mpOwner = pOwner;
    mFlgBeforeOwnerMove = false;
    if (pOwner == nullptr) {
        return;
    }
    if (pOwner->getMoveLine() != 127 && pOwner->getMoveLine() >= getMoveLine()) {
        mpOwner = nullptr;
        return;
    }
    mFlgEnableOwner = true;
    mBeforeOwnerPos = getConnectPos();
    mBeforeOwnerQt = getConnectQuat();
    sCollision::getInstance()->setSbcOwnerFromHandle(mpOwner, mSbcHandle);
}

uModel* uScrollCollisionSbc::getRegistOwner() {
    return mpOwner;
}

bool uScrollCollisionSbc::isEnableActiveLink() const {
    return mFlgEnableActiveLink;
}

void uScrollCollisionSbc::setEnableActiveLink(bool flag) {
    mFlgEnableActiveLink = flag;
}

bool uScrollCollisionSbc::isSbcActive() const {
    return (sCollision::mpInstance)->sCollision::isSbcActiveFromHandle(mSbcHandle);
}

bool uScrollCollisionSbc::setSbcActive(bool flag) {
    if (mSbcHandle == sCollision::INVALID_HANDLE) {
        return false;
    }
    if (mFlgEnableActiveLink) {
        return false;
    }
    if (sCollision::getInstance()->isSbcActiveFromHandle(mSbcHandle) != flag) {
        switch (mMoveTargetLimitMode) {
            case MODE_ALL:
                sCollision::getInstance()->setSbcActiveFromHandle(flag, mSbcHandle);
                break;
            case MODE_TARGET_PARTS_INDEX_ONLY:
                sCollision::getInstance()->setPartsActiveByIndex(mSbcHandle, mMoveTargetPartsIndex, flag);
                break;
            case MODE_TARGET_PARTS_ID_ONLY:
                sCollision::getInstance()->setPartsActive(mSbcHandle, mMoveTargetPartsID, flag);
                break;
        }
        if (flag) {
            mFlgNextForceUpdate = true;
            mFlgNextForceResetset = true;
        }
    }
    return true;
}

bool uScrollCollisionSbc::isRegistConnectJointByIndex() {
    return mFlgConnectModelJointIndex;
}

bool uScrollCollisionSbc::isRegistConnectJointByNo() {
    return mFlgConnectModelJointNo;
}

void uScrollCollisionSbc::unregistConnectJoint() {
    mFlgConnectModelJoint = false;
    mFlgConnectModelJointIndex = false;
    mConnectModelJointIndex = 0;
    mFlgConnectModelJointNo = false;
    mConnectModelJointNo = 0;
}

bool uScrollCollisionSbc::isRegistConnectJoint() {
    return mFlgConnectModelJoint;
}

static auto ddon_emit_0x01bbd520 __attribute__((used)) = &uScrollCollisionSbc::isUseWorldMatrix;

static auto ddon_emit_0x01bbd530 __attribute__((used)) = &uScrollCollisionSbc::setUseWorldMatrix;

__attribute__((weak)) void uScrollCollisionSbc::moveConnectDefault() {
    DDON_STUB("uScrollCollisionSbc::moveConnectDefault")
    /* stub */
}

__attribute__((weak)) void uScrollCollisionSbc::moveConnectWorldMatrix() {
    DDON_STUB("uScrollCollisionSbc::moveConnectWorldMatrix")
    /* stub */
}

MtVector3 uScrollCollisionSbc::getConnectPos() {
    if (mpOwner == nullptr) {
        return MtVector3::Zero;
    }
    MtVector3 ReturnPos;
    if (!mFlgConnectModelJoint) {
        ReturnPos = mpOwner->getPos();
    } else {
        uModel::Joint* pTargetJoint = getConnectJoint();
        if (pTargetJoint == nullptr) {
            ReturnPos = mpOwner->getPos();
        } else {
            ReturnPos = pTargetJoint->getWorldPos();
        }
    }
    switch (mConnectOffsetMode) {
    case JOINT_CONNECT_OFFSET_ADD:
        ReturnPos += mConnectOffset;
        break;
    case JOINT_CONNECT_OFFSET_ROTATE_ADD: {
        const MtQuaternion& UseQuat = getConnectQuat();
        MtMatrix QtMat;
        QtMat.setRotateQuaternion(UseQuat);
        const MtVector3 AddVec = mConnectOffset.transform(QtMat);
        ReturnPos += AddVec;
        break;
    }
    }
    return ReturnPos;
}

__attribute__((weak)) MtMatrix uScrollCollisionSbc::getConnectWorldMatrix() {
    DDON_STUB("uScrollCollisionSbc::getConnectWorldMatrix")
    __builtin_unreachable();
}

void uScrollCollisionSbc::startConnectJointForUI() {
    mFlgConnectModelJoint = true;
    mFlgConnectModelJointIndex = false;
    mConnectModelJointIndex = 0;
    mFlgConnectModelJointNo = true;
    mConnectModelJointNo = 0;
}

void uScrollCollisionSbc::registConnectJointByIndexForUI(bool FlgRegist) {
    if (FlgRegist) {
        mFlgConnectModelJoint = true;
        mFlgConnectModelJointIndex = true;
    } else {
        mFlgConnectModelJoint = false;
        mFlgConnectModelJointIndex = false;
        mConnectModelJointIndex = 0;
    }
    mFlgConnectModelJointNo = false;
    mConnectModelJointNo = 0;
}

void uScrollCollisionSbc::registConnectJointByNoForUI(bool FlgRegist) {
    if (FlgRegist) {
        mFlgConnectModelJoint = true;
        mFlgConnectModelJointIndex = false;
        mConnectModelJointIndex = 0;
        mFlgConnectModelJointNo = true;
    } else {
        mFlgConnectModelJoint = false;
        mFlgConnectModelJointIndex = false;
        mConnectModelJointIndex = 0;
        mFlgConnectModelJointNo = false;
        mConnectModelJointNo = 0;
    }
}

void uScrollCollisionSbc::setSbcActiveForUI(bool flag) {
    setSbcActive(flag);
}

void uScrollCollisionSbc::registResourceForUI(rCollision* pRSbc) {
    u32 RegistType = 0xFFFFFFFFu;
    u8 RegistGroup = 0;
    if (mSbcHandle != sCollision::INVALID_HANDLE && sCollision::mpInstance->getSbc(mSbcHandle) != nullptr) {
        if (sCollision::mpInstance->getResourceFromHandle(mSbcHandle) == pRSbc) {
            mpRSbc = pRSbc;
            if (pRSbc != nullptr) {
                pRSbc->addRef();
            }
            return;
        }
        RegistType = sCollision::mpInstance->getSbcTypeFromHandle(mSbcHandle);
        RegistGroup = sCollision::mpInstance->getSbcGroupByIndexFromHandle(mSbcHandle);
    }
    unregistResource();
    if (pRSbc != nullptr) {
        mSbcHandle = sCollision::mpInstance->registResource(pRSbc, RegistType, RegistGroup, true, false);
        mpRSbc = pRSbc;
        pRSbc->addRef();
    }
}

void uScrollCollisionSbc::setDummyBool(bool FlgSet) {
}

inline uScrollCollisionSbc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScrollCollisionSbc::MyDTI uScrollCollisionSbc::DTI("uScrollCollisionSbc", &::uScrollCollision::DTI, 256ul, 0u, 0u);

MtObject* uScrollCollisionSbc::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(uScrollCollisionSbc::DTI)->memAlloc(sizeof(uScrollCollisionSbc), 16u, uScrollCollisionSbc::DTI.getID())) uScrollCollisionSbc;
}

inline uModel::Joint* uScrollCollisionSbc::getConnectJoint() {
    if (mpOwner == nullptr) {
        return nullptr;
    }
    if (!mFlgConnectModelJoint) {
        return nullptr;
    }
    if (mFlgConnectModelJointIndex) {
        if (!(mConnectModelJointIndex != 255 && mConnectModelJointIndex >= mpOwner->getJointNum())) {
            return nullptr;
        }
        return mpOwner->getJointFromIndex(mConnectModelJointIndex);
    }
    if (mFlgConnectModelJointNo) {
        return mpOwner->getJointFromNo(static_cast<u8>(mConnectModelJointNo));
    }
    return nullptr;
}

inline const MtQuaternion& uScrollCollisionSbc::getConnectQuat() {
    if (mpOwner == nullptr) {
        return MtQuaternion::Identity;
    }
    if (!mFlgConnectModelJoint) {
        return mpOwner->getQuat();
    }
    uModel::Joint* pTargetJoint = getConnectJoint();
    if (pTargetJoint == nullptr) {
        return mpOwner->getQuat();
    }
    return pTargetJoint->getQuat();
}

inline void uScrollCollisionSbc::moveConnect() {
    if (mFlgUseWorldMatrix) {
        moveConnectWorldMatrix();
    } else {
        moveConnectDefault();
    }
}

inline uScrollCollisionSbc::uScrollCollisionSbc() {
    mpOwner = nullptr;
    mFlgEnableOwner = false;
    mFlgBeforeOwnerMove = false;
    mBeforeOwnerPos = MtVector3::Zero;
    mBeforeOwnerQt = MtQuaternion::Identity;
    mBeforeOwnerWorldMatrix = MtMatrix::Identity;
    mFlgOwnerSetPosOK = true;
    mFlgOwnerSetAngleQuatOK = true;
    mFlgBeforeResetset = true;
    mFlgBeforeActive = true;
    mpRSbc = nullptr;
    mSbcHandle = 0xffffffffu;
    mFlgHandleRegistByOutside = false;
    mFlgConnectModelJoint = false;
    mFlgConnectModelJointIndex = false;
    mFlgConnectModelJointNo = false;
    mConnectOffsetMode = 0;
    mConnectModelJointIndex = 0;
    mConnectModelJointNo = 0;
    mConnectOffset = MtVector3::Zero;
    mMoveTargetLimitMode = 0;
    mMoveTargetPartsIndex = 0;
    mMoveTargetPartsID = 0;
    mFlgUseWorldMatrix = false;
    mFlgUseWorldMatrixEraseScale = false;
    mFlgEnableActiveLink = true;
    mFlgNextForceUpdate = false;
    mFlgNextForceResetset = true;
}

inline void uScrollCollisionSbc::unregistResource() {
    if (sCollision::mpInstance != nullptr && !mFlgHandleRegistByOutside) {
        sCollision::mpInstance->reserveUnregistResource(mSbcHandle);
    }
    mSbcHandle = sCollision::INVALID_HANDLE;
    if (mpRSbc != nullptr) {
        mpRSbc->release();
        mpRSbc = nullptr;
    }
}

