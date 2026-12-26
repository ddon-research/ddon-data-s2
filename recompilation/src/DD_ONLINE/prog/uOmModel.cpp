// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uOmModel.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cComponentManager.h"
#include "cDDMaterialCtrl.h"
#include "cHitInfoAfter.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionRequest.h"
#include "cpCatchCtrl.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpHeadCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpLayout.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpOmComponent.h"
#include "cpOmDropItem.h"
#include "cpOmGather.h"
#include "cpRootComponent.h"
#include "cpShlShotCtrl.h"
#include "cpTalk.h"
#include "cpTransparencyCtrl.h"
#include "../../generated/shared/nDDOModel.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "../../XFramework/rGUIMessage.h"
#include "rHeadCtrl.h"
#include "../../XFramework/rModel.h"
#include "rOmParam.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "../../XFramework/sCollision.h"
#include "sControlManager.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sWeatherManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uOmModel::getDTI() const {
    return uOmModel::DTI;
}

uOmModel::~uOmModel() {
    if (mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t0 = mComponentMgr.getRootComponent()->find(cpOmNav::DTI, true, true);
    if (t0 == nullptr) {
        return;
    }
    static_cast<cpOmBase*>(t0)->setLinkNav(true);
}

__attribute__((weak)) void uOmModel::setup() {
    DDON_STUB("uOmModel::setup")
    /* stub */
}

__attribute__((weak)) void uOmModel::move() {
    DDON_STUB("uOmModel::move")
    /* stub */
}

void uOmModel::moveAfter() {
    this->uDDOModel::moveAfter();
}

void uOmModel::kill() {
    mOmComp.kill(static_cast<uBaseModel*>(this));
    this->uDDOModel::kill();
}

void uOmModel::createProperty(MtPropertyList& s) {
    this->uDDOModel::createProperty(s);
    if (mOmComp.mpOmControl == nullptr) {
        return;
    }
    s << MtProperty(static_cast<MtObject*>(this), "getOmCtrl()->mLot.mUniqueId", &mOmComp.mpOmControl->mLot.mUniqueId, 0u, 0u);
}

MtUI* uOmModel::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

void uOmModel::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    if (!isAQCDraw()) {
        return;
    }
    this->uDDOModel::draw(pDraw);
    if (mpCpOmLadder == nullptr) {
        return;
    }
    mpCpOmLadder->draw(pDraw);
}

void uOmModel::updatePtr() {
    this->uDDOModel::updatePtr();
    if (isEnable()) {
        mOmComp.updatePtr();
        if (mOmComp.mpOmControl != nullptr) {
            if (mOmComp.mpOmControl->mpuModel != nullptr) {
                if (!mOmComp.mpOmControl->mpuModel->isEnable()) {
                    mOmComp.mpOmControl->mpuModel = nullptr;
                }
            }
        }
        if (mpuAtkPL != nullptr) {
            if (!mpuAtkPL->isEnable()) {
                mpuAtkPL = nullptr;
            }
        }
    }
}

void uOmModel::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uDDOModel::applyWorldOffset(offset, absolute_offset);
}

u32 uOmModel::getLODLevel(s32 dist) {
    if (mLODType <= -1) {
        if (static_cast<float>(static_cast<int>(sOmManager::getInstance()->mAQCLODScale * static_cast<float>(dist))) > mLODLowDist) {
            return 4;
        } else {
            if (static_cast<float>(static_cast<int>(sOmManager::getInstance()->mAQCLODScale * static_cast<float>(dist))) > mLODMidDist) {
                return 2;
            } else {
                return 1;
            }
        }
    } else {
        return static_cast<u32>(mLODType);
    }
}

cOmControl* uOmModel::getOmCtrl() const {
    return mOmComp.mpOmControl;
}

const cOmParam* uOmModel::getOmParam() const {
    if (mOmComp.mpOmControl != nullptr) {
        return mOmComp.mpOmControl->getOmParam();
    } else {
        return nullptr;
    }
}

void uOmModel::setActiveScrSbc(bool f) {
    if (mOmComp.mpOmControl == nullptr) {
        return;
    }
    mOmComp.mpOmControl->setActiveScrSbc(f);
}

void uOmModel::setActiveEfcSbc(bool f) {
    if (mOmComp.mpOmControl == nullptr) {
        return;
    }
    mOmComp.mpOmControl->setActiveEfcSbc(f);
}

sCollision::SBC_HANDLE uOmModel::getSBCHandle(u32 type, u32 index) {
    if (type < 2 && index < 2) {
        cOmControl* pctrl = getOmCtrl();
        if (pctrl != nullptr) {
            return pctrl->mhSbc[type][index];
        }
    }
    return 0xffffffff;
}

__attribute__((weak)) void uOmModel::callbackDamage(cHitInfo* pHitLocalInfo) {
    DDON_STUB("uOmModel::callbackDamage")
    /* stub */
}

void uOmModel::callbackAttack(cHitInfo* pHitInfo) {
    mOmComp.mbHit = true;
}

void uOmModel::callbackCheck(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackCheck(pHitInfo);
}

void uOmModel::callbackChecked(cHitInfo* pHitInfo) {
    this->uDDOModel::callbackChecked(pHitInfo);
    cOmControl* pctrl = mOmComp.mpOmControl;
    if (pctrl == nullptr) {
        return;
    }
    if (static_cast<unsigned int>(pctrl->mOmID - 522610) <= 2) {
        uDDOModel* t0 = pHitInfo->mpAtkModel;
        if (t0 != nullptr) {
            if ((t0->mUnitId & 72u) != 0) {
                if (t0->isMaster()) {
                    if (mComponentMgr.getRootComponent() != nullptr) {
                        cpOmSpa* pc = static_cast<cpOmSpa*>(mComponentMgr.getRootComponent()->find(cpOmSpa::DTI, true, true));
                        if (pc != nullptr) {
                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 13724) = 1;
                            if (!pc->mbDone) {
                                pc->mbDone = true;
                            }
                            if (pctrl->mOmID != 522612) {
                                if (pctrl->mOmID == 522611) {
                                    if (t0->getOcdCtrlPtr()->isOcdActive(19u)) {
                                        t0->getOcdCtrlPtr()->resetActiveTimer(19u);
                                    } else {
                                        t0->catchAbnormalCondition(19u, nObjCondition::OCD_REASON_NONE, -1.0f, false);
                                    }
                                } else {
                                    if (pctrl->mOmID == 522610) {
                                        t0->healHp(2ul, true, 0u);
                                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 13726)) == 0) {
                                            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 13728) = 0x41F00000;
                                        }
                                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 13725) = 1;
                                    }
                                }
                            } else {
                                if (t0->getOcdCtrlPtr()->isOcdActive(18u)) {
                                    t0->getOcdCtrlPtr()->resetActiveTimer(18u);
                                } else {
                                    t0->catchAbnormalCondition(18u, nObjCondition::OCD_REASON_NONE, -1.0f, false);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void uOmModel::makeHitSeInfo_Attack(cDamageSeInfo* pSeInfo) {
    if (pSeInfo == nullptr) {
        return;
    }
    pSeInfo->mEnemyWeaponType = static_cast<u32>(mOmComp.mpOmControl->getOmParam()->mWepType);
}

void uOmModel::makeOcdAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeOcdAttackInfo(pHitInfo);
    if (pHitInfo->mCommonInfo.mpAttackParam == nullptr) {
        return;
    }
    u8 t0 = pHitInfo->mCommonInfo.mpAttackParam->mElementType2;
    if (t0 <= 1) {
        if (pHitInfo->mOcdDamageInfo.mElementResultType == nDDOGame::ELEMENT_TYPE_INIT) {
            if (pHitInfo->mCommonInfo.mpAttackParam->mIsPhysAttackOnly) {
                pHitInfo->mOcdDamageInfo.mIsElementNone = true;
            }
        }
    } else {
        pHitInfo->mOcdDamageInfo.mElementResultType = static_cast<nDDOGame::ELEMENT_TYPE>(t0);
        if (t0 == 1) {
            if (pHitInfo->mCommonInfo.mpAttackParam->mIsPhysAttackOnly) {
                pHitInfo->mOcdDamageInfo.mIsElementNone = true;
            }
        }
    }
}

void uOmModel::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    this->uDDOModel::makeOcdAttackInfoShl(pHitInfo);
    if (pHitInfo->mCommonInfo.mpAttackParam == nullptr) {
        return;
    }
    u8 t0 = pHitInfo->mCommonInfo.mpAttackParam->mElementType2;
    if (t0 <= 1) {
        if (pHitInfo->mOcdDamageInfo.mElementResultType == nDDOGame::ELEMENT_TYPE_INIT) {
            if (pHitInfo->mCommonInfo.mpAttackParam->mIsPhysAttackOnly) {
                pHitInfo->mOcdDamageInfo.mIsElementNone = true;
            }
        }
    } else {
        pHitInfo->mOcdDamageInfo.mElementResultType = static_cast<nDDOGame::ELEMENT_TYPE>(t0);
        if (t0 == 1) {
            if (pHitInfo->mCommonInfo.mpAttackParam->mIsPhysAttackOnly) {
                pHitInfo->mOcdDamageInfo.mIsElementNone = true;
            }
        }
    }
}

void uOmModel::setObjCollisionLayerOn(u32 no, bool on) {
    if (getObjCollisionPtr() == nullptr) {
        cpComponent* t0 = mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true);
        if (t0 != nullptr) {
            static_cast<cpObjCollisionBase*>(t0)->setLayerOn(no, on);
        }
    } else {
        getObjCollisionPtr()->setLayerOn(no, on);
    }
}

void uOmModel::notifyDeleteShell(s32 work) {
    mOmComp.eraseObjCollision(this);
}

void uOmModel::updateEfcHandle() {
    this->uDDOModel::updateEfcHandle();
    mOmComp.updateEfcHandle();
}

__attribute__((weak)) void uOmModel::setTouch(uDDOModel* pUnit, bool isTouchSave) {
    DDON_STUB("uOmModel::setTouch")
    /* stub */
}

__attribute__((weak)) void uOmModel::requestReleaseTouch(uDDOModel* pRelease, nDDOModel::TOUCH_RELEASE_TYPE type) {
    DDON_STUB("uOmModel::requestReleaseTouch")
    /* stub */
}

uDDOModel* uOmModel::getCatchUnit() {
    if (mComponentMgr.getRootComponent() != nullptr) {
        cpCatchCtrl* pc = static_cast<cpCatchCtrl*>(mComponentMgr.getRootComponent()->find(cpCatchCtrl::DTI, true, true));
        if (pc != nullptr) {
            u32 uid = pc->mCaughtInfo.getCatchUid();
            uBaseModel* t0 = sPlayerManager::getInstance()->getLayoutUnit(uid);
            if (t0 != nullptr) {
                mOmComp.mpuCatchOld = static_cast<uDDOModel*>(t0);
            }
            return mOmComp.mpuCatchOld;
        } else {
            return mOmComp.mpuCatchOld;
        }
    } else {
        return mOmComp.mpuCatchOld;
    }
}

__attribute__((weak)) cGatherItemList* uOmModel::getGatherItemList() {
    DDON_STUB("uOmModel::getGatherItemList")
    return nullptr;
}

u32 uOmModel::getItemGetInfoNum() {
    cGatherItemList* pil = getGatherItemList();
    if (pil != nullptr) {
        return pil->getItemGetInfoNum();
    } else {
        return 0;
    }
}

ItemGetInfo* uOmModel::getItemGetInfo(u32 idx) {
    if (getGatherItemList() != nullptr) {
        return getGatherItemList()->getItemGetInfo(idx);
    } else {
        return nullptr;
    }
}

u32 uOmModel::getHitLightToModel() {
    return 4;
}

__attribute__((weak)) void uOmModel::shotShl() {
    DDON_STUB("uOmModel::shotShl")
    /* stub */
}

void uOmModel::shotShl(const MtVector3& pos) {
    if (mGuardComponent.mpShlShotCtrl == nullptr) {
        return;
    }
    const cOmParam* pparam = getOmParam();
    if (pparam == nullptr) {
        return;
    }
    getShlShotCtrlPtr()->setShlParamList(sOmManager::getInstance()->mprShlParamList);
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = pos;
    info.mShotGroup = pparam->mShotGroup;
    info.mShotIndex = 0;
    getShlShotCtrlPtr()->requestShotShell(info, false);
}

__attribute__((weak)) void uOmModel::moveHead() {
    DDON_STUB("uOmModel::moveHead")
    /* stub */
}

inline uOmModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOmModel::MyDTI uOmModel::DTI("uOmModel", &::uDDOModel::DTI, 14384ul, 0u, 0u);

MtObject* uOmModel::MyDTI::newInstance() const {
    return new (16u) uOmModel;
}

const MtDTI& uOmSimple::getDTI() const {
    return uOmSimple::DTI;
}

uOmSimple::~uOmSimple() {
    mpCtrl = nullptr;
}

__attribute__((weak)) void uOmSimple::setup() {
    DDON_STUB("uOmSimple::setup")
    /* stub */
}

__attribute__((weak)) void uOmSimple::move() {
    DDON_STUB("uOmSimple::move")
    /* stub */
}

void uOmSimple::moveAfter() {
    this->uDDOModel::moveAfter();
}

void uOmSimple::kill() {
    this->uDDOModel::kill();
}

u32 uOmSimple::getHitLightToModel() {
    return 4;
}

void uOmSimple::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uDDOModel::applyWorldOffset(offset, absolute_offset);
}

void uOmSimple::reqKill() {
    mbReqKill = true;
    if (mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpTransparencyCtrl* pc = static_cast<cpTransparencyCtrl*>(mComponentMgr.getRootComponent()->find(cpTransparencyCtrl::DTI, true, true));
    if (pc == nullptr) {
        return;
    }
    pc->startChangeTrp(1.0f, 0.0f, 15.0f);
}

inline uOmSimple::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOmSimple::MyDTI uOmSimple::DTI("uOmSimple", &::uDDOModel::DTI, 9344ul, 0u, 0u);

MtObject* uOmSimple::MyDTI::newInstance() const {
    return new (16u) uOmSimple;
}

