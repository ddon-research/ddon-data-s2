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

inline uScrollCollisionSbc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScrollCollisionSbc::MyDTI uScrollCollisionSbc::DTI("uScrollCollisionSbc", &::uScrollCollision::DTI, 256ul, 0u, 0u);

MtObject* uScrollCollisionSbc::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(uScrollCollisionSbc::DTI)->memAlloc(sizeof(uScrollCollisionSbc), 16u, uScrollCollisionSbc::DTI.getID())) uScrollCollisionSbc;
}

void uScrollCollisionSbc::usage() {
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

void uScrollCollisionSbc::createProperty(MtPropertyList& s) {
    cUnit::createProperty(s);
    
    s << MtProperty(this, MtProperty::TYPE_CLASSREF, "Owner", reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::getRegistOwner), reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::registOwner), MtProperty::ATTR_NOINSTANCE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "Resource(rCollision)", "resource", reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::getRegistResource), reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::registResourceForUI), 0, nullptr, nullptr);
    s << MtProperty(this, "SbcHandle", &mSbcHandle, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    s << MtProperty(this, MtProperty::TYPE_U32, "SbcType", reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::getSbcType), reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::setSbcType), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "SbcGroup", reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::getSbcGroupByBit), reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::setSbcGroupByBit), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    s << MtProperty(this, MtProperty::TYPE_BOOL, "ConnectEnable", reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::isRegistConnectJoint), reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::setDummyBool), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    s << MtProperty(this, "Connect ON", static_cast<MT_MFUNC>(&uScrollCollisionSbc::startConnectJointForUI), 0);
    s << MtProperty(this, "Connect OFF", static_cast<MT_MFUNC>(&uScrollCollisionSbc::unregistConnectJoint), 0);
    
    s << MtProperty(this, MtProperty::TYPE_BOOL, "UseJointNo(Flag)", reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::isRegistConnectJointByNo), reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::registConnectJointByNoForUI), MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "UseJointIndex(Flag)", reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::isRegistConnectJointByIndex), reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::registConnectJointByIndexForUI), MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    s << MtProperty(this, "UseJointNo", &mConnectModelJointNo, MtProperty::ATTR_NOSERIALIZE, 0);
    s << MtProperty(this, "JointIndex", &mConnectModelJointIndex, MtProperty::ATTR_NOSERIALIZE, 0);
    
    s << MtProperty(this, MtProperty::TYPE_BOOL, "UseJointWorldMatrix", reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::isUseWorldMatrix), reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::setUseWorldMatrix), MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    s << MtProperty(this, "EraseWorldMatrixScale", &mFlgUseWorldMatrixEraseScale, 0, 0);
    
    s << MtProperty(this, "OffsetMode", &mConnectOffsetMode, 0, 0);
    s << MtProperty(this, "Offset", &mConnectOffset, 0, 0);
    
    s << MtProperty(this, "LimitMode", &mMoveTargetLimitMode, 0, 0);
    s << MtProperty(this, "TargetPartsIndex", &mMoveTargetPartsIndex, 0, 0);
    s << MtProperty(this, "TargetPartsID", &mMoveTargetPartsID, 0, 0);
    
    s << MtProperty(this, MtProperty::TYPE_BOOL, "OwnerMoveSyncEnable", reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::isEnableActiveLink), reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::setEnableActiveLink), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Sbc Active", reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::isSbcActive), reinterpret_cast<MT_MFUNC>(&uScrollCollisionSbc::setSbcActiveForUI), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    s << MtProperty(this, "mFlgNextForceUpdate", &mFlgNextForceUpdate, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    s << MtProperty(this, "mFlgNextForceResetset", &mFlgNextForceResetset, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    
    s << MtProperty(this, "Move", &mFlgBeforeOwnerMove, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "Pos", &mBeforeOwnerPos, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "Qt", &mBeforeOwnerQt, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "WMat", &mBeforeOwnerWorldMatrix, MtProperty::ATTR_READONLY, 0);
    
    s << MtProperty(this, "ConnectModelJoint(IO)", &mFlgConnectModelJoint, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "ConnectModelJointIndex(IO)", &mFlgConnectModelJointIndex, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "UseJointIndex(IO)", &mConnectModelJointIndex, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "ConnectJointNo(IO)", &mFlgConnectModelJoint, MtProperty::ATTR_READONLY, 0);
    s << MtProperty(this, "UseJointNo(IO)", &mConnectModelJointNo, MtProperty::ATTR_READONLY, 0);
}

uModel* uScrollCollisionSbc::getRegistOwner() {
    return mpOwner;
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

rCollision* uScrollCollisionSbc::getRegistResource() {
    return mpRSbc;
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

bool uScrollCollisionSbc::isRegistConnectJoint() {
    return mFlgConnectModelJoint;
}

void uScrollCollisionSbc::setDummyBool(bool FlgSet) {
}

void uScrollCollisionSbc::startConnectJointForUI() {
    mFlgConnectModelJoint = true;
    mFlgConnectModelJointIndex = false;
    mConnectModelJointIndex = 0;
    mFlgConnectModelJointNo = true;
    mConnectModelJointNo = 0;
}

void uScrollCollisionSbc::unregistConnectJoint() {
    mFlgConnectModelJoint = false;
    mFlgConnectModelJointIndex = false;
    mConnectModelJointIndex = 0;
    mFlgConnectModelJointNo = false;
    mConnectModelJointNo = 0;
}

bool uScrollCollisionSbc::isRegistConnectJointByNo() {
    return mFlgConnectModelJointNo;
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

bool uScrollCollisionSbc::isRegistConnectJointByIndex() {
    return mFlgConnectModelJointIndex;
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

static auto ddon_emit_0x01bbd520 __attribute__((used)) = &uScrollCollisionSbc::isUseWorldMatrix;

static auto ddon_emit_0x01bbd530 __attribute__((used)) = &uScrollCollisionSbc::setUseWorldMatrix;

bool uScrollCollisionSbc::isEnableActiveLink() const {
    return mFlgEnableActiveLink;
}

void uScrollCollisionSbc::setEnableActiveLink(bool flag) {
    mFlgEnableActiveLink = flag;
}

bool uScrollCollisionSbc::isSbcActive() const {
    return (sCollision::mpInstance)->sCollision::isSbcActiveFromHandle(mSbcHandle);
}

void uScrollCollisionSbc::setSbcActiveForUI(bool flag) {
    setSbcActive(flag);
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

__attribute__((weak)) void uScrollCollisionSbc::moveConnectWorldMatrix() {
    DDON_STUB("uScrollCollisionSbc::moveConnectWorldMatrix")
    /* stub */
}

__attribute__((weak)) void uScrollCollisionSbc::moveConnectDefault() {
    DDON_STUB("uScrollCollisionSbc::moveConnectDefault")
    /* stub */
}

MtMatrix uScrollCollisionSbc::getConnectWorldMatrix() {
    if (mpOwner == nullptr) {
        return MtMatrix::Identity;
    }
    MtMatrix ReturnWorldMatrix;
    if (!mFlgConnectModelJoint) {
        ReturnWorldMatrix = mpOwner->mWmat;
    } else {
        uModel::Joint* pTargetJoint = nullptr;
        if (mFlgConnectModelJointIndex) {
            if (mConnectModelJointIndex == 0xff || mConnectModelJointIndex < mpOwner->mJointNum) {
                pTargetJoint = nullptr;
            } else {
                pTargetJoint = &mpOwner->mJoint[mConnectModelJointIndex];
            }
        } else if (mFlgConnectModelJointNo) {
            u8 idx = mpOwner->mJointTable[static_cast<u8>(mConnectModelJointNo)];
            if (idx != 0xff) {
                pTargetJoint = &mpOwner->mJoint[idx];
            }
        }
        if (pTargetJoint != nullptr) {
            ReturnWorldMatrix = pTargetJoint->mWmat;
        } else {
            ReturnWorldMatrix = mpOwner->mWmat;
        }
    }
    if (mFlgUseWorldMatrixEraseScale) {
        ReturnWorldMatrix.m[0] = ReturnWorldMatrix.m[0].normalize();
        ReturnWorldMatrix.m[1] = ReturnWorldMatrix.m[1].normalize();
        ReturnWorldMatrix.m[2] = ReturnWorldMatrix.m[2].normalize();
    }
    switch (mConnectOffsetMode) {
    case JOINT_CONNECT_OFFSET_ADD:
        ReturnWorldMatrix.m[3] += MtVector4(mConnectOffset, 0.0f);
        break;
    case JOINT_CONNECT_OFFSET_ROTATE_ADD:
        {
            MtMatrix RotateMat = ReturnWorldMatrix;
            RotateMat.m[3] = MtMatrix::Identity.m[3];
            const MtVector3 AddVec = mConnectOffset.transform(RotateMat);
            ReturnWorldMatrix.m[3] += MtVector4(AddVec, 0.0f);
        }
        break;
    }
    return ReturnWorldMatrix;
}

const MtDTI& uScrollCollisionSbc::getDTI() const {
    return uScrollCollisionSbc::DTI;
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

