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

inline uOmModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOmModel::MyDTI uOmModel::DTI("uOmModel", &::uDDOModel::DTI, 14384ul, 0u, 0u);

inline uOmSimple::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOmSimple::MyDTI uOmSimple::DTI("uOmSimple", &::uDDOModel::DTI, 9344ul, 0u, 0u);

MtObject* uOmModel::MyDTI::newInstance() const {
    return new (16u) uOmModel;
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

void uOmModel::setup() {
    mOmComp.setup(this);
    if (mOmComp.isOnFlag(0x800)) {
        uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(getUnitParam());
        if (pCtrl != nullptr) {
            pCtrl->connectModel(this);
        }
    }
    uDDOModel::setup();
    setDrawMode(nDraw::MODE_DEFAULT | nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW0_CAST | nDraw::MODE_MOTIONBLUR | nDraw::MODE_SHADOW1_RECV | nDraw::MODE_SHADOW1_CAST);
    if (getOmCtrl() != nullptr && getOmParam() != nullptr) {
        setTargetUIOffset(getOmParam()->mTargetJntNo, getOmParam()->mTargetOfs);
    }
    const cOmParam* pparam = getOmParam();
    if (pparam != nullptr) {
        if (pparam->mbUseNightColor) {
            cpDDMrlMgr* pc = getComponent<cpDDMrlMgr>();
            if (pc != nullptr) {
                cDDMaterialCtrl* pm = pc->getDDMrlCtrl(0);
                pm->setMaterialMode(9);
            }
        }
                switch (pparam->mOmID) {
            case 610001:
                setLightGroup(0x20);
                break;
            case 522840:
            case 522841:
            case 522842:
                setLightGroup(0x2000);
                break;
            default:
                setLightGroup(1);
                break;
        }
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

void uOmModel::move() {
    uDDOModel::move();
    moveMotion();
    uModel::updateLocalMatrix();
    uModel::updateWorldMatrix();
    cOmControl* pctrl = getOmCtrl();
    const cOmParam* pparam = getOmParam();
    if (pctrl != nullptr && pparam != nullptr) {
        if (pparam->mUseComponent & 0x0a040000) {
            MtMatrix mat(mWmat);
            pctrl->updateSbc(mat);
        }
        if (!(pparam->mUseComponent & 0x200) && pctrl->mLot.mBreakUID != 0) {
            cOmControl* pctrlBreak = sOmManager::getInstance()->getOmCtrl(pctrl->mLot.mBreakUID);
            if (pctrlBreak != nullptr) {
                bool isBreak = false;
                switch (pctrlBreak->mPacket.getRno()) {
                case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
                    isBreak = true;
                    break;
                }
                if (isBreak) {
                    pctrl->mbBreak = true;
                }
            }
        }
    }
    mOmComp.move(this);
    if (sWeatherManager::getInstance() != nullptr) {
        if (mpDDMrlMgr != nullptr) {
            cDDMaterialCtrl* pmctrl = mpDDMrlMgr->getDDMrlCtrl(0);
            if (pmctrl->getMaterialMode() == 9) {
                cDDMaterialCtrl::cShaderDataConstantMaterialColor* pcolor = pmctrl->getConstantMaterialColor();
                if (pcolor != nullptr) {
                    const cOmParam* pparam = getOmParam();
                    if (pparam != nullptr) {
                        MtVector4 color(pparam->mNightColor.x, pparam->mNightColor.y, pparam->mNightColor.z, 1.0f);
                        pcolor->setDiffuse(color, sWeatherManager::getInstance()->getDayNightBlendRate());
                    }
                }
            }
        }
    }
    const cOmParam* pparam2 = getOmParam();
    if (pparam2 != nullptr && pparam2->mbAtk) {
        bool isOK = true;
        switch (pparam2->mOmID) {
        case 0x7ac51: case 0x7ac52: case 0x7ac53:
        case 0x7ac74: case 0x7ac75: case 0x7bcaa: case 0x7bcb4:
        case 0x7bcbe: case 0x7bcd2: case 0x7bcfa: case 0x7bcfb:
        case 0x7bcfc: case 0x7bd06: case 0x7bd56: case 0x7c062:
            if (pctrl != nullptr && (pctrl->mLot.mbOffAutoEFF || pctrl->mLot.mbOffOnlyAutoEFF)) {
                isOK = false;
            }
            break;
        case 0x7f7f8: case 0x7f7f9: case 0x7f7fa: case 0x7f7fb: case 0x7f7fc:
            isOK = false;
            break;
        }
        if (isOK) {
            mShlTimer -= sMain::getInstance()->getDeltaTime();
            if (mShlTimer <= 0.0f) {
                shotShl();
                mShlTimer = 65.0f;
            }
        }
    }
    moveHead();
}

void uOmModel::shotShl() {
    if (sEventManager::getInstance()->isEventPlay()) {
        return;
    }
    if (mGuardComponent.mpShlShotCtrl == nullptr) {
        return;
    }
    const cOmParam* pparam = getOmParam();
    if (pparam == nullptr) {
        return;
    }
    getShlShotCtrlPtr()->setShlParamList(sOmManager::getInstance()->mprShlParamList);
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = mPos;
    info.mIsUseShotCoordMatrix = true;
    info.mShlMatrix = getWorldMatrix(-1);
    info.mShotGroup = pparam->mShotGroup;
    info.mShotIndex = 0;
    getShlShotCtrlPtr()->requestShotShell(info, false);
    if (mpuAtkPL != nullptr) {
        getShlShotCtrlPtr()->setShlOwner(mpuAtkPL);
    }
}

void uOmModel::moveHead() {
    cOmControl* pctrl = getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    if (pctrl->getOmID() != 610000) {
        return;
    }
    cpHeadCtrl* pcp = getComponent<cpHeadCtrl>();
    if (pcp == nullptr) {
        return;
    }
    switch (mRnoHead) {
        case 0: {
            rHeadCtrl* pr = static_cast<rHeadCtrl*>(sArchiveManager::getInstance()->createRes(rHeadCtrl::DTI, "obj\\om\\om610000\\etc\\om610000", 1, false));
            if (pr != nullptr) {
                pcp->setResource(pr);
                pr->release();
            }
            mRnoHead++;
            break;
        }
        case 1: {
            uDDOModel* pTarget;
            u32 mno = getMotionNo(0);
            pTarget = sPlayerManager::getInstance()->getMyPlayer();
            if (pTarget != nullptr) {
                MtVector3 tpos = pTarget->getDefaultTargetPos();
                MtVector3 pos = getWorldPos();
                MtVector3 vec = tpos - pos;
                f32 len = vec.lengthSq();
                if (len < 6250000.0f) {
                    pcp->setTargetPos(tpos);
                    pcp->setActive(true);
                }
            }
            pcp->updateHeadCtrl();
            break;
        }
    }
}

void uOmModel::moveAfter() {
    this->uDDOModel::moveAfter();
}

void uOmModel::kill() {
    mOmComp.kill(static_cast<uBaseModel*>(this));
    this->uDDOModel::kill();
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

void uOmModel::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uDDOModel::applyWorldOffset(offset, absolute_offset);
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

void uOmModel::updateEfcHandle() {
    this->uDDOModel::updateEfcHandle();
    mOmComp.updateEfcHandle();
}

void uOmModel::callbackDamage(cHitInfo* pHitLocalInfo) {
    if (!pHitLocalInfo) {
        return;
    }
    mHitPos = pHitLocalInfo->mHitPos;
    const cAttackParam* pAttackParam = pHitLocalInfo->getAttackParam();
    if (!pAttackParam || pAttackParam->mAttackID == 5) {
        return;
    }
    cOmControl* pctrl = getOmCtrl();
    if (!pctrl) {
        mOmComp.mbHit = true;
        return;
    }
    uDDOModel* puatk = pHitLocalInfo->mpAtkModel;
    if (puatk) {
        if (puatk->isPlayer()) {
            mpuAtkPL = static_cast<uPlayer*>(puatk);
        }
        if (puatk->isShlBase()) {
            uShlBase* pushl = static_cast<uShlBase*>(puatk);
            uDDOModel* puowner = pushl->getOwner();
            if (puowner && puowner->isPlayer()) {
                mpuAtkPL = static_cast<uPlayer*>(puowner);
            }
        }
    }
    switch (pctrl->getOmID()) {
    case 522680:
    case 522681:
        if (puatk) {
            if (puatk->isPlayer()) {
                mOmComp.mbHit = true;
            }
            if (puatk->isShlBase()) {
                uShlBase* pushl = static_cast<uShlBase*>(puatk);
                uDDOModel* puowner = pushl->getOwner();
                if (puowner && puowner->isPlayer()) {
                    mOmComp.mbHit = true;
                }
            }
        }
        break;
    case 522370:
        mOmComp.mEnduranceHit = true;
        if (puatk && puatk->isOmModel()) {
            uOmModel* puom = static_cast<uOmModel*>(puatk);
            cOmControl* pctrl_atk = puom->getOmCtrl();
            if (pctrl_atk && (pctrl_atk->getOmID() == 522200 || pctrl_atk->getOmID() == 522201)) {
                mOmComp.mbHit = true;
                mOmComp.mEnduranceHit = false;
                pctrl->mbMapNone = true;
                sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 109), 20, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
            }
        }
        if (puatk && puatk->isHuman()) {
            mOmComp.mEnduranceHit = true;
        }
        break;
    case 502470:
    case 502471:
    case 502550:
    case 502551:
    case 502560:
    case 522730:
    case 522740:
    case 522741:
    case 522750:
    case 522890:
        if (puatk && puatk->isEnemy()) {
            if (!(pAttackParam->mFlag3 & 2)) {
                mOmComp.mEnduranceHit = true;
            } else {
                mOmComp.mbHit = true;
            }
        }
        break;
    default:
        mOmComp.mbHit = true;
        break;
    }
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

void uOmModel::notifyDeleteShell(s32 work) {
    mOmComp.eraseObjCollision(this);
}

void uOmModel::setTouch(uDDOModel* pUnit, bool isTouchSave) {
    if (!isEnable()) {
        return;
    }
    uDDOModel::setTouch(pUnit, isTouchSave);
    if (pUnit == nullptr) {
        return;
    }
    if (mOmComp.mpOmControl == nullptr) {
        return;
    }
    if (mOmComp.mpOmControl->getOmID() == 0x7aa62 || mOmComp.mpOmControl->getOmID() == 0x7f95e) {
        if (pUnit->isKindOf(uHuman::DTI) && !static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
            uHuman* puh = static_cast<uHuman*>(pUnit);
            u32 actNo = 218;
            puh->getActionRequestPtr()->setTouchAction(actNo);
            puh->getActionRequestPtr()->reqTouchAction();
        }
    }
    if (mOmComp.mpOmControl->getOmID() == 0x7fa94) {
        if (pUnit->isKindOf(uHuman::DTI)) {
            uHuman* puh = static_cast<uHuman*>(pUnit);
            u32 actNo = 238;
            puh->getActionRequestPtr()->setTouchAction(actNo);
            puh->getActionRequestPtr()->reqTouchAction();
        }
    }
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        cpComponent* pc = Itr.getComponent();
        if (pc != nullptr && pc->isKindOf(cpOmBase::DTI)) {
            cpOmBase* pcb = static_cast<cpOmBase*>(pc);
            pcb->setTouch(pUnit);
        }
    }
    if (mOmComp.isOnFlag(0x100)) {
        cpTalk* pTalk = getComponent<cpTalk>();
        if (pTalk != nullptr) {
            pTalk->setTouch(pUnit);
        }
    }
    if (getLayoutPtr() != nullptr) {
        const bool isQuestSet = nLayout::getUniqueIDKind(getUnitParam()) == nLayout::U_QUEST;
        const u32 questSeq = isQuestSet ? nLayout::getUniqueIdQstSeq(getUnitParam()) : 0;
        sQuestManagerExt::getInstance()->notifySetTouchOm(getLayoutPtr()->getLayoutId().mArea, getLayoutPtr()->getLayoutId().mGroup, getLayoutPtr()->getSetNo(), questSeq);
    }
}

void uOmModel::requestReleaseTouch(uDDOModel* pRelease, nDDOModel::TOUCH_RELEASE_TYPE type) {
    for (cpComponent::Iterator Itr(getRootComponent()); !Itr.isEnd(); Itr.next()) {
        cpComponent* pc = Itr.getComponent();
        if (pc == nullptr) {
            continue;
        }
        if (!pc->isKindOf(cpOmBase::DTI)) {
            continue;
        }
        cpOmBase* pcb = static_cast<cpOmBase*>(pc);
        pcb->finishTouch(type);
    }
    uDDOModel::requestReleaseTouch(pRelease, type);
    if (getLayoutPtr() != nullptr) {
        const bool isQuestSet = nLayout::getUniqueIDKind(getUnitParam()) == nLayout::U_QUEST;
        const u32 questSeq = isQuestSet ? nLayout::getUniqueIdQstSeq(getUnitParam()) : 0;
        sQuestManagerExt::getInstance()->notifyReleaseTouchOm(getLayoutPtr()->getLayoutIdArea(), getLayoutPtr()->getLayoutIdGroup(), getLayoutPtr()->getSetNo(), questSeq);
    }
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

cGatherItemList* uOmModel::getGatherItemList() {
    cGatherItemList* plist = nullptr;
    if (mOmComp.isOnFlag(0x1)) {
        cpOmGather* pCp = getComponent<cpOmGather>();
        if (pCp != nullptr) {
            plist = pCp->getGatherItemList();
        }
    } else if (mOmComp.isOnFlag(0x80000)) {
        cpOmMine* pCp = getComponent<cpOmMine>();
        if (pCp != nullptr) {
            plist = pCp->getGatherItemList();
        }
    } else if (mOmComp.isOnFlag(0x100000)) {
        cpOmFell* pCp = getComponent<cpOmFell>();
        if (pCp != nullptr) {
            plist = pCp->getGatherItemList();
        }
    } else if (mOmComp.isOnFlag(0x200000)) {
        cpOmOnDesk* pCp = getComponent<cpOmOnDesk>();
        if (pCp != nullptr) {
            plist = pCp->getGatherItemList();
        }
    } else if (mOmComp.isOnFlag(0x8)) {
        cpOmDropItem* pCp = getComponent<cpOmDropItem>();
        if (pCp != nullptr) {
            plist = pCp->getGatherItemList();
        }
    } else if (mOmComp.isOnFlag(0x4)) {
        cpOmTreasureBox* pCp = getComponent<cpOmTreasureBox>();
        if (pCp != nullptr) {
            plist = pCp->getGatherItemList();
        }
    } else {
        cpOmPawnDrop* pCp = getComponent<cpOmPawnDrop>();
        if (pCp != nullptr) {
            plist = pCp->getGatherItemList();
        }
    }
    return plist;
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

MtObject* uOmSimple::MyDTI::newInstance() const {
    return new (16u) uOmSimple;
}

uOmSimple::~uOmSimple() {
    mpCtrl = nullptr;
}

void uOmSimple::setup() {
    uDDOModel::setup();
    setLightGroup(1);
    setDrawMode(nDraw::MODE_DEFAULT | nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW0_CAST | nDraw::MODE_MOTIONBLUR | nDraw::MODE_SHADOW1_RECV | nDraw::MODE_SHADOW1_CAST);
    cOmControl* pctrl = mpCtrl;
    if (pctrl == nullptr) {
        return;
    }
    const cOmParam* pparam = pctrl->getOmParam();
    if (pparam == nullptr) {
        return;
    }
    rModel* prm = static_cast<rModel*>(sArchiveManager::getInstance()->createRes(pparam->mrModel.getResId(), 1, false));
    setModel(prm);
    if (prm != nullptr) {
        prm->release();
    }
    {
        const cOmParam* pparam = pctrl->getOmParam();
        if (pparam != nullptr && pparam->mbUseNightColor) {
            cpDDMrlMgr* pc = getComponent<cpDDMrlMgr>();
            if (pc != nullptr) {
                cDDMaterialCtrl* pm = pc->getDDMrlCtrl(0);
                pm->setMaterialMode(9);
            }
        }
    }
    cpTransparencyCtrl* pc = getComponent<cpTransparencyCtrl>();
    if (pc != nullptr) {
        if (!sFlag::getInstance()->chkFlag_SystemFix(5) && !sFlag::getInstance()->chkFlag_SystemFix(6) && !sFlag::getInstance()->chkFlag_Status(9)) {
            pc->startChangeTrp(0.1f, 1.0f, 15.0f);
        }
    }
}

void uOmSimple::move() {
    uDDOModel::move();
    moveMotion();
    uModel::updateLocalMatrix();
    uModel::updateWorldMatrix();
    cOmControl* pctrl = mpCtrl;
    if (pctrl == nullptr) {
        return;
    }
    const cOmParam* pparam = pctrl->getOmParam();
    if (pparam == nullptr) {
        return;
    }
    if (sWeatherManager::getInstance() != nullptr && pparam->mbUseNightColor) {
        if (mpDDMrlMgr != nullptr) {
            cDDMaterialCtrl* pmctrl = mpDDMrlMgr->getDDMrlCtrl(0);
            if (pmctrl->getMaterialMode() == 9) {
                cDDMaterialCtrl::cShaderDataConstantMaterialColor* pcolor = pmctrl->getConstantMaterialColor();
                if (pcolor != nullptr) {
                    MtVector4 color(pparam->mNightColor.x, pparam->mNightColor.y, pparam->mNightColor.z, 1.0f);
                    pcolor->setDiffuse(color, sWeatherManager::getInstance()->getDayNightBlendRate());
                }
            }
        }
    }
    if (mbReqKill) {
        cpTransparencyCtrl* pc = getComponent<cpTransparencyCtrl>();
        if (pc != nullptr && pc->isActive()) {
            return;
        }
        kill();
    }
}

void uOmSimple::moveAfter() {
    this->uDDOModel::moveAfter();
}

void uOmSimple::kill() {
    this->uDDOModel::kill();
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

const MtDTI& uOmModel::getDTI() const {
    return uOmModel::DTI;
}

u32 uOmModel::getHitLightToModel() {
    return 4;
}

const MtDTI& uOmSimple::getDTI() const {
    return uOmSimple::DTI;
}

u32 uOmSimple::getHitLightToModel() {
    return 4;
}

