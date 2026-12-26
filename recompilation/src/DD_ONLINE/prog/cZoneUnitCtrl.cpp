// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cZoneUnitCtrl.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cZoneContents.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../XFramework/cZoneListener.h"
#include "cZoneListenerMulti.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#include "../../generated/shared/nZoneUnitCtrl.h"
#include "rStageList.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sGame.h"
#include "sZoneUnitCtrl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cZoneCategoryUnitCtrl::getDTI() const {
    return cZoneCategoryUnitCtrl::DTI;
}

cZoneCategoryUnitCtrl::~cZoneCategoryUnitCtrl() {
}

void cZoneCategoryUnitCtrl::createProperty(MtPropertyList& s) {
    this->cZoneContents::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLinkType", &mZoneLinkType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInDoors", &mInDoors, 0u, 0u);
}

MtObject* cZoneCategoryUnitCtrl::MyDTI::newInstance() const {
    return new (16u) cZoneCategoryUnitCtrl;
}

const MtDTI& cZoneCategoryUnitCtrlBase::getDTI() const {
    return cZoneCategoryUnitCtrlBase::DTI;
}

MtObject* cZoneCategoryUnitCtrlBase::MyDTI::newInstance() const {
    return new (16u) cZoneCategoryUnitCtrlBase;
}

const MtDTI& cZoneUnitCtrl::getDTI() const {
    return cZoneUnitCtrl::DTI;
}

cZoneUnitCtrl::cZoneUnitCtrl() {
    clearZoneUnitCtrl();
}

cZoneUnitCtrl::~cZoneUnitCtrl() {
}

void cZoneUnitCtrl::initZoneUnitCtrl(const MtVector3& pos, ZONE_UNIT_CTRL_TYPE type, u32 ckType) {
    clearZoneUnitCtrl();
    if (ckType == 0) {
        return;
    }
    cZoneMultiListener listener;
    listener.setMyPos(pos);
    bool ret = sZoneUnitCtrl::getInstance()->checkZone(listener, type);
    if (ret) {
        for (u32 i = 0; i < listener.getLastHitNum(); i++) {
            const nZone::cLayoutElement* p_elm = listener.getLastHit(i);
            if (p_elm != nullptr) {
                callbackNotified(*p_elm, listener.getLastHitHandle(i));
            }
        }
        mZoneUnitCtrlType = type;
        mCkZoneType = ckType;
    }
}

void cZoneUnitCtrl::initZoneUnitCtrlStg(u32 zoneHandle, u32 ckType) {
    cZoneMultiStack* p_stack = sZoneUnitCtrl::getInstance()->getZoneStack(ZONE_UNIT_CTRL_TYPE_SCRL);
    if (p_stack == nullptr) {
        return;
    }
    for (u32 i = 0; i < OM_CONTENTS_MAX - 1; i++) {
        if (mLocalGroupID[i].all == -1) {
            for (u32 j = i + 1; j < OM_CONTENTS_MAX; j++) {
                if (mLocalGroupID[j].all != -1) {
                    mLocalGroupID[i].all = mLocalGroupID[j].all;
                    mLocalGroupID[j].all = -1;
                    break;
                }
            }
        }
    }
    mLocalGroupNum = 0;
    for (u32 i = 0; i < OM_CONTENTS_MAX; i++) {
        if (mLocalGroupID[i].all != -1) {
            mLocalGroupID[i].handle = zoneHandle;
            mLocalGroupNum++;
        }
    }
    mZoneUnitCtrlType = ZONE_UNIT_CTRL_TYPE_SCRL;
    mCkZoneType = ckType;
    mNoCheckHandle = zoneHandle == cZoneLayout::INVALID_HANDLE;
}

void cZoneUnitCtrl::clearZoneUnitCtrl() {
    mLocalGroupNum = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 16) = 0xFFFFFFFFFFFFFFFFul;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 8) = 0xFFFFFFFFFFFFFFFFul;
    mZoneUnitCtrlType = 0;
    mCkZoneType = 0;
    mCheckZoneRet = true;
    mNoCheckHandle = false;
}

bool cZoneUnitCtrl::checkZone() {
    mCheckZoneRet = checkZoneCore();
    return mCheckZoneRet;
}

__attribute__((weak)) void cZoneUnitCtrl::checkZoneUnitCtrl() {
    DDON_STUB("cZoneUnitCtrl::checkZoneUnitCtrl")
    /* stub */
}

__attribute__((weak)) bool cZoneUnitCtrl::checkZoneCore() {
    DDON_STUB("cZoneUnitCtrl::checkZoneCore")
    return {};
}

__attribute__((weak)) void cZoneUnitCtrl::callbackNotified(const nZone::cLayoutElement& e, u32 handle) {
    DDON_STUB("cZoneUnitCtrl::callbackNotified")
    /* stub */
}

__attribute__((weak)) bool cZoneUnitCtrl::isOmContentsArrayCheck(const cZoneUnitCtrl::cOmContentsArray& a, s32 aNum, const cZoneUnitCtrl::cOmContentsArray& b, s32 bNum, ZONE_UNIT_CTRL_TYPE CtrlType) const {
    DDON_STUB("cZoneUnitCtrl::isOmContentsArrayCheck")
    return {};
}

void cZoneUnitCtrl::createPropertyForScrlModel(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLocalGp[0]", reinterpret_cast<s8*>(&(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 9))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLocalGp[1]", reinterpret_cast<s8*>(&(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 11))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLocalGp[2]", reinterpret_cast<s8*>(&(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 13))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLocalGp[3]", reinterpret_cast<s8*>(&(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 15))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLocalGp[4]", reinterpret_cast<s8*>(&(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 17))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLocalGp[5]", reinterpret_cast<s8*>(&(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 19))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLocalGp[6]", reinterpret_cast<s8*>(&(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 21))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLocalGp[7]", reinterpret_cast<s8*>(&(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 23))), 0u, 0u);
}

MtObject* cZoneUnitCtrl::MyDTI::newInstance() const {
    return new (16u) cZoneUnitCtrl;
}

inline cZoneCategoryUnitCtrlBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneCategoryUnitCtrlBase::MyDTI cZoneCategoryUnitCtrlBase::DTI("cZoneCategoryUnitCtrlBase", &::cZoneContents::DTI, 32ul, 0u, 0u);

inline cZoneCategoryUnitCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneCategoryUnitCtrl::MyDTI cZoneCategoryUnitCtrl::DTI("cZoneCategoryUnitCtrl", &::cZoneCategoryUnitCtrlBase::DTI, 40ul, 0u, 0u);

inline cZoneUnitCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneUnitCtrl::MyDTI cZoneUnitCtrl::DTI("cZoneUnitCtrl", &::MtObject::DTI, 32ul, 0u, 0u);

