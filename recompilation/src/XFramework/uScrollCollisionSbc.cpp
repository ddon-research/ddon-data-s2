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

__attribute__((weak)) void uScrollCollisionSbc::usage() {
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

__attribute__((weak)) void uScrollCollisionSbc::move() {
    DDON_STUB("uScrollCollisionSbc::move")
    /* stub */
}

__attribute__((weak)) void uScrollCollisionSbc::sync() {
}

__attribute__((weak)) void uScrollCollisionSbc::moveAfter() {
}

__attribute__((weak)) void uScrollCollisionSbc::draw(cDraw* pDraw) {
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

__attribute__((weak)) void uScrollCollisionSbc::registOwner(uModel* pOwner) {
    DDON_STUB("uScrollCollisionSbc::registOwner")
    /* stub */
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

__attribute__((weak)) bool uScrollCollisionSbc::setSbcActive(bool flag) {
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

__attribute__((weak)) MtVector3 uScrollCollisionSbc::getConnectPos() {
    DDON_STUB("uScrollCollisionSbc::getConnectPos")
    __builtin_unreachable();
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

__attribute__((weak)) void uScrollCollisionSbc::registResourceForUI(rCollision* pRSbc) {
    DDON_STUB("uScrollCollisionSbc::registResourceForUI")
    /* stub */
}

__attribute__((weak)) void uScrollCollisionSbc::setDummyBool(bool FlgSet) {
}

inline uScrollCollisionSbc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScrollCollisionSbc::MyDTI uScrollCollisionSbc::DTI("uScrollCollisionSbc", &::uScrollCollision::DTI, 256ul, 0u, 0u);

__attribute__((weak)) MtObject* uScrollCollisionSbc::MyDTI::newInstance() const {
    DDON_STUB("uScrollCollisionSbc::MyDTI::newInstance")
    return nullptr;
}

