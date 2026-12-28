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

MtObject* cZoneCategoryUnitCtrlBase::MyDTI::newInstance() const {
    return new (16u) cZoneCategoryUnitCtrlBase;
}

MtObject* cZoneCategoryUnitCtrl::MyDTI::newInstance() const {
    return new (16u) cZoneCategoryUnitCtrl;
}

cZoneCategoryUnitCtrl::~cZoneCategoryUnitCtrl() {
}

void cZoneCategoryUnitCtrl::createProperty(MtPropertyList& s) {
    this->cZoneContents::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mZoneLinkType", &mZoneLinkType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInDoors", &mInDoors, 0u, 0u);
}

MtObject* cZoneUnitCtrl::MyDTI::newInstance() const {
    return new (16u) cZoneUnitCtrl;
}

cZoneUnitCtrl::cZoneUnitCtrl() {
    clearZoneUnitCtrl();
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

__attribute__((weak)) void cZoneUnitCtrl::callbackNotified(const nZone::cLayoutElement& e, u32 handle) {
    DDON_STUB("cZoneUnitCtrl::callbackNotified")
    /* stub */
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

bool cZoneUnitCtrl::checkZone() {
    mCheckZoneRet = checkZoneCore();
    return mCheckZoneRet;
}

bool cZoneUnitCtrl::checkZoneCore() {
    bool ans = true;
    ZONE_UNIT_CTRL_TYPE ctrl_type = static_cast<ZONE_UNIT_CTRL_TYPE>(mZoneUnitCtrlType);
    if (sZoneUnitCtrl::getInstance()->isDisableZoneCtrlType(ctrl_type)) {
        return ans;
    }
    cZoneUnitCtrl* p_target = sZoneUnitCtrl::getInstance()->getZoneUnitCtrl(ctrl_type);
    if (p_target == nullptr) {
        return ans;
    }
    if (!p_target->isInited()) {
        return ans;
    }
    s32 my_local_num = mLocalGroupNum;
    s32 tgt_local_num = p_target->mLocalGroupNum;
    bool local_hit;
    if (mNoCheckHandle) {
        local_hit = isOmContentsArrayCheckNoHandle(mLocalGroupID, my_local_num, p_target->mLocalGroupID, tgt_local_num);
    } else {
        local_hit = isOmContentsArrayCheck(mLocalGroupID, my_local_num, p_target->mLocalGroupID, tgt_local_num, ctrl_type);
    }
    ans = false;
    if (mCkZoneType == CKZONE_TYPE_OM) {
        if (my_local_num == 0) {
            ans = tgt_local_num == 0;
        } else {
            ans = local_hit;
        }
    } else if (mCkZoneType == CKZONE_TYPE_FM) {
        if (my_local_num == 0) {
            ans = true;
        } else if (tgt_local_num == 0) {
            ans = true;
        } else {
            ans = local_hit;
        }
    }
    return ans;
}

bool cZoneUnitCtrl::isOmContentsArrayCheck(const cZoneUnitCtrl::cOmContentsArray& a, s32 aNum, const cZoneUnitCtrl::cOmContentsArray& b, s32 bNum, ZONE_UNIT_CTRL_TYPE CtrlType) const {
    if (aNum > 0 && bNum > 0) {
        for (s32 j = 0; j < aNum; j++) {
            cZoneUnitCtrl::unZoneGroup a_id = a[j];
            for (s32 i = 0; i < bNum; i++) {
                cZoneUnitCtrl::unZoneGroup b_id = b[i];
                if (a_id.all == b_id.all) {
                    return true;
                }
                if (a_id.handle == b_id.handle) {
                    continue;
                }
                cZoneMultiStack* p_stack = sZoneUnitCtrl::getInstance()->getZoneStack(CtrlType);
                bool isZoneContactProcess = false;
                if (CtrlType == ZONE_UNIT_CTRL_TYPE_SCRL) {
                    isZoneContactProcess = true;
                } else if (CtrlType == ZONE_UNIT_CTRL_TYPE_OM || CtrlType == ZONE_UNIT_CTRL_TYPE_LIGHT) {
                    rStageList* pSl = static_cast<sAreaExt*>(sArea::getInstance())->getStageList();
                    if (pSl != nullptr) {
                        u32 RelVer = pSl->getVersion(sGame::getInstance()->getStageNo());
                        if (RelVer >= 0x2020) {
                            isZoneContactProcess = true;
                        }
                    }
                } else {
                    return true;
                }
                if (p_stack != nullptr && isZoneContactProcess) {
                    if (p_stack != nullptr) {
                        bool isContactHandleA = p_stack->isZoneContact(a_id.handle, b_id.handle, a_id.group, b_id.group);
                        if (isContactHandleA) {
                            return true;
                        }
                        bool isContactHandleB = p_stack->isZoneContact(b_id.handle, a_id.handle, b_id.group, a_id.group);
                        if (isContactHandleB) {
                            return true;
                        }
                    }
                } else {
                    if (a_id.group == 99 && b_id.group == 100) {
                        return true;
                    }
                    if (a_id.group == 100 && b_id.group == 99) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

void cZoneUnitCtrl::checkZoneUnitCtrl() {
    ZONE_UNIT_CTRL_TYPE ctrl_type = static_cast<ZONE_UNIT_CTRL_TYPE>(mZoneUnitCtrlType);
    if (sZoneUnitCtrl::getInstance()->isDisableZoneCtrlType(ctrl_type)) {
        return;
    }
    cZoneMultiStack* p_stack = sZoneUnitCtrl::getInstance()->getZoneStack(ctrl_type);
    if (p_stack == nullptr) {
        return;
    }
    for (u32 i = 0; i < mLocalGroupNum; i++) {
        unZoneGroup local = mLocalGroupID[i];
        for (u32 j = 0; j < p_stack->getZoneNum(); j++) {
            if (local.handle == p_stack->getZoneHandle(j)) {
                return;
            }
        }
    }
    clearZoneUnitCtrl();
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

const MtDTI& cZoneCategoryUnitCtrl::getDTI() const {
    return cZoneCategoryUnitCtrl::DTI;
}

const MtDTI& cZoneUnitCtrl::getDTI() const {
    return cZoneUnitCtrl::DTI;
}

const MtDTI& cZoneCategoryUnitCtrlBase::getDTI() const {
    return cZoneCategoryUnitCtrlBase::DTI;
}

inline cZoneCategoryUnitCtrlBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneCategoryUnitCtrlBase::MyDTI cZoneCategoryUnitCtrlBase::DTI("cZoneCategoryUnitCtrlBase", &::cZoneContents::DTI, 32ul, 0u, 0u);

inline cZoneCategoryUnitCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneCategoryUnitCtrl::MyDTI cZoneCategoryUnitCtrl::DTI("cZoneCategoryUnitCtrl", &::cZoneCategoryUnitCtrlBase::DTI, 40ul, 0u, 0u);

inline cZoneUnitCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cZoneUnitCtrl::MyDTI cZoneUnitCtrl::DTI("cZoneUnitCtrl", &::MtObject::DTI, 32ul, 0u, 0u);

