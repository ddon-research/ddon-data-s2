// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uScrModel.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/cZoneLayout.h"
#include "cZoneUnitCtrl.h"
#include "../../XFramework/nDraw.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uScrModel::MyDTI::newInstance() const {
    return new (16u) uScrModel;
}

uScrModel::~uScrModel() {
}

void uScrModel::setup() {
    this->cUnit::setup();
    u32 t0 = getHitLightToModel();
    mMaxLightNum = t0;
    mZoneUnitCtrl.initZoneUnitCtrlStg(cZoneLayout::INVALID_HANDLE, 1u);
    if (!sWorldOffset::getInstance()->isWorldOffset()) {
        return;
    }
    if (sWorldOffset::getInstance()->mStatus != 2) {
        return;
    }
    f32 t1 = sWorldOffset::getInstance()->mWorldAbsoluteOffset.y;
    f32 t2 = sWorldOffset::getInstance()->mWorldAbsoluteOffset.z;
    mOffsetPos.x = sWorldOffset::getInstance()->mWorldAbsoluteOffset.x;
    mOffsetPos.y = t1;
    mOffsetPos.z = t2;
    mOffsetPos.pad_ = 0.0f;
}

void uScrModel::createProperty(MtPropertyList& s) {
    this->uModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableZone", &mDisableZone, 0u, 0u);
    mZoneUnitCtrl.cZoneUnitCtrl::createPropertyForScrlModel(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mOffsetPos", reinterpret_cast<MT_MFUNC>(&::uScrModel::getOffsetPos), reinterpret_cast<MT_MFUNC>(&::uScrModel::setOffsetPos), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b0a710 __attribute__((used)) = &uScrModel::getOffsetPos;

void uScrModel::move() {
    if (mMoveSkip) {
        if (mPos.isNearEqual(MtVector3(mLmat.m[3]), MtVector3::Epsilon)) {
            return;
        }
        mMoveSkip = false;
    }
    bool enableMoveDraw = false;
    if (mDisableZone) {
        enableMoveDraw = true;
    } else if (mZoneUnitCtrl.checkZone()) {
        enableMoveDraw = true;
    }
    if (enableMoveDraw) {
        setDraw(true);
        mPos += mOffsetPos;
        uModel::move();
        mPos -= mOffsetPos;
    } else {
        setDraw(false);
    }
}

void uScrModel::moveAfter() {
    if (mMoveSkip) {
        return;
    }
    this->uBaseModel::moveAfter();
    if (!mDisableZone) {
        return;
    }
    const MtDTI& t0 = getDTI();
    if (t0.getID() != uScrModel::DTI.mID) {
        return;
    }
    mMoveSkip = true;
}

void uScrModel::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uModel::draw(pDraw);
}

void uScrModel::setCommonState(cDraw* pDraw) {
    this->uModel::setCommonState(pDraw);
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pDraw->mDefaultStates) + 25040)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pDraw) + 25832))) {
        return;
    }
    if ((pDraw->mES & 128u) != 0) {
        u32 t0 = pDraw->mStateCuePt;
        pDraw->mStateCue[t0].index = 1564;
        pDraw->mStateCue[t0].layout = 0;
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pDraw) + 25832);
        pDraw->mStateCue[t0].state = pDraw->mContext.states[1564];
        pDraw->mStateCuePt = pDraw->mStateCuePt + 1u;
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pDraw) + 25832) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pDraw->mDefaultStates) + 25040);
        pDraw->mContext.states[1564].crc = 0x19AAA61D;
        pDraw->mContext.sstate.modified = 1;
        pDraw->mContext.sstate.modifiedcrc = 1;
    } else {
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pDraw) + 25832) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pDraw->mDefaultStates) + 25040);
        pDraw->mContext.states[1564].crc = 0x19AAA61D;
        pDraw->mContext.sstate.modified = 1;
        pDraw->mContext.sstate.modifiedcrc = 1;
    }
}

void uScrModel::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uModel::applyWorldOffset(offset, absolute_offset);
    mMoveSkip = false;
}

void uScrModel::resetZoneUnitCtrl(u32 zoneHandle) {
    mZoneUnitCtrl.initZoneUnitCtrlStg(zoneHandle, 1u);
}

MtObject* uScrBaseModel::MyDTI::newInstance() const {
    return new (16u) uScrBaseModel;
}

uScrBaseModel::uScrBaseModel() {
    mDisableZone = false;
    mOffsetPos = MtVector3::Zero;
    mMoveSkip = false;
}

uScrBaseModel::~uScrBaseModel() {
}

void uScrBaseModel::setup() {
    this->cUnit::setup();
    u32 t0 = getHitLightToModel();
    mMaxLightNum = t0;
    mZoneUnitCtrl.initZoneUnitCtrlStg(cZoneLayout::INVALID_HANDLE, 1u);
    if (!sWorldOffset::getInstance()->isWorldOffset()) {
        return;
    }
    if (sWorldOffset::getInstance()->mStatus != 2) {
        return;
    }
    f32 t1 = sWorldOffset::getInstance()->mWorldAbsoluteOffset.y;
    f32 t2 = sWorldOffset::getInstance()->mWorldAbsoluteOffset.z;
    mOffsetPos.x = sWorldOffset::getInstance()->mWorldAbsoluteOffset.x;
    mOffsetPos.y = t1;
    mOffsetPos.z = t2;
    mOffsetPos.pad_ = 0.0f;
}

void uScrBaseModel::createProperty(MtPropertyList& s) {
    this->uBaseModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDisableZone", &mDisableZone, 0u, 0u);
    mZoneUnitCtrl.cZoneUnitCtrl::createPropertyForScrlModel(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mOffsetPos", reinterpret_cast<MT_MFUNC>(&::uScrBaseModel::getOffsetPos), reinterpret_cast<MT_MFUNC>(&::uScrBaseModel::setOffsetPos), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b0a770 __attribute__((used)) = &uScrBaseModel::getOffsetPos;

void uScrBaseModel::move() {
    if (mMoveSkip) {
        if (mPos.isNearEqual(MtVector3(mLmat.m[3]), MtVector3::Epsilon)) {
            return;
        }
        mMoveSkip = false;
    }
    bool enableMoveDraw = false;
    if (mDisableZone) {
        enableMoveDraw = true;
    } else if (mZoneUnitCtrl.checkZone()) {
        enableMoveDraw = true;
    }
    if (enableMoveDraw) {
        setDraw(true);
        mPos += mOffsetPos;
        uBaseModel::move();
        mPos -= mOffsetPos;
    } else {
        setDraw(false);
    }
}

void uScrBaseModel::moveAfter() {
    if (mMoveSkip) {
        return;
    }
    this->uBaseModel::moveAfter();
    if (!mDisableZone) {
        return;
    }
    const MtDTI& t0 = getDTI();
    if (t0.getID() != uScrBaseModel::DTI.mID) {
        return;
    }
    mMoveSkip = true;
}

void uScrBaseModel::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uBaseModel::draw(pDraw);
}

void uScrBaseModel::setCommonState(cDraw* pDraw) {
    this->uBaseModel::setCommonState(pDraw);
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pDraw->mDefaultStates) + 25040)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pDraw) + 25832))) {
        return;
    }
    if ((pDraw->mES & 128u) != 0) {
        u32 t0 = pDraw->mStateCuePt;
        pDraw->mStateCue[t0].index = 1564;
        pDraw->mStateCue[t0].layout = 0;
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pDraw) + 25832);
        pDraw->mStateCue[t0].state = pDraw->mContext.states[1564];
        pDraw->mStateCuePt = pDraw->mStateCuePt + 1u;
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pDraw) + 25832) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pDraw->mDefaultStates) + 25040);
        pDraw->mContext.states[1564].crc = 0x19AAA61D;
        pDraw->mContext.sstate.modified = 1;
        pDraw->mContext.sstate.modifiedcrc = 1;
    } else {
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pDraw) + 25832) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pDraw->mDefaultStates) + 25040);
        pDraw->mContext.states[1564].crc = 0x19AAA61D;
        pDraw->mContext.sstate.modified = 1;
        pDraw->mContext.sstate.modifiedcrc = 1;
    }
}

void uScrBaseModel::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uCoord::applyWorldOffset(offset, absolute_offset);
    mMoveSkip = false;
}

void uScrBaseModel::resetZoneUnitCtrl(u32 zoneHandle) {
    mZoneUnitCtrl.initZoneUnitCtrlStg(zoneHandle, 1u);
}

const MtDTI& uScrModel::getDTI() const {
    return uScrModel::DTI;
}

void uScrModel::callbackChangeVisibleTrueToFalse() {
    clearCommandCache();
}

u32 uScrModel::getHitLightToModel() {
    return 4;
}

const MtDTI& uScrBaseModel::getDTI() const {
    return uScrBaseModel::DTI;
}

void uScrBaseModel::callbackChangeVisibleTrueToFalse() {
    clearCommandCache();
}

u32 uScrBaseModel::getLODLevel(s32 dist) {
    if (mLODType <= -1) {
        if (static_cast<float>(dist) > (mLODLowDist * 3.0f)) {
            return 4;
        } else {
            return static_cast<u32>(!(static_cast<float>(dist) > (mLODMidDist * 3.0f)) ? 1 : 2);
        }
    } else {
        return static_cast<u32>(mLODType);
    }
}

u32 uScrBaseModel::getHitLightToModel() {
    return 4;
}

inline uScrModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScrModel::MyDTI uScrModel::DTI("uScrModel", &::uModel::DTI, 8096ul, 0u, 0u);

inline uScrBaseModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uScrBaseModel::MyDTI uScrBaseModel::DTI("uScrBaseModel", &::uBaseModel::DTI, 4592ul, 0u, 0u);

