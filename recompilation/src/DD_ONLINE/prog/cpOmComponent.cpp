// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cpOmComponent.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtCollision.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtGeomOBB.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Party.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Server.h"
#include "aStage.h"
#include "../../XFramework/cAISvPathFinding.h"
#include "cActList.h"
#include "cAction.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cDelegate.h"
#include "../../XFramework/cDraw.h"
#include "cEfcHandle.h"
#include "cGUIUtility.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHitNode.h"
#include "cItemParam.h"
#include "cLightQuestManager.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "cPRTManager.h"
#include "cQuestSvRequestManager.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "cTalkMsgData.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpCatchCtrl.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEffectProvider.h"
#include "cpLayout.h"
#include "cpLockOn.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpOmBlink.h"
#include "cpRigidBody.h"
#include "cpRootComponent.h"
#include "cpSoftBody.h"
#include "cpTransparencyCtrl.h"
#include "nCastUtility.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nDDOModel.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../XFramework/nPhysicsRigidBody.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rDeformWeightMap.h"
#include "rEffectProvider.h"
#include "../../XFramework/rGUIMessage.h"
#include "rJointInfo.h"
#include "../../XFramework/rMaterial.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rMotionList.h"
#include "rObjCollision.h"
#include "rOmParam.h"
#include "../../XFramework/rRigidBody.h"
#include "rStageToSpot.h"
#include "res_ptr.h"
#include "../../XFramework/sAI.h"
#include "sAIExt.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "sClanKyoten.h"
#include "../../XFramework/sCollision.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sGeneralPoint.h"
#include "sItemManager.h"
#include "sLightExt.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uGUIDogmaOrb.h"
#include "uGUISystemMsg.h"
#include "uGUIWarehouseSelect.h"
#include "uHuman.h"
#include "../../XFramework/uLight.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#include "uPlayer.h"
#include "../../XFramework/uRigidBody.h"
#include "uRigidBodyExt.h"
#include "uSkyLight.h"
#include "uStageMyRoom.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern cActList cpOmCarrying__ActList[7];
extern cActList cpOmDelivery__ActList[3];
extern cActList cpOmEventBoard__ActList[3];
extern cActList cpOmLever__ActList[5];
extern cActList cpOmNoticeBorad__ActList[3];
extern cActList cpOmRim__ActList[3];
void elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(uBaseModel*, cOmControl*, bool) __asm__("_ZL13setOmKeyModelP10uBaseModelP10cOmControlb");

const MtDTI& cpOmAloneWarp::getDTI() const {
    return cpOmAloneWarp::DTI;
}

void* cpOmAloneWarp::operator new(size_t sz, u32 align) {
    return cpOmAloneWarp::getAllocator()->memAlloc(sz, align, cpOmAloneWarp::DTI.getID());
}

cpOmAloneWarp::cpOmAloneWarp() {
    mRno = 0;
    mbWarpReq = false;
}

void cpOmAloneWarp::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(this->cpOmBase::mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    this->cpOmBase::mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    if (mpuBaseModel == nullptr) {
        return;
    }
    mpuBaseModel->kill();
    mpuBaseModel = nullptr;
}

__attribute__((weak)) void cpOmAloneWarp::move() {
    DDON_STUB("cpOmAloneWarp::move")
    /* stub */
}

void cpOmAloneWarp::setTouch(uDDOModel* pUnit) {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr || pUnit == nullptr) {
        return;
    }
    if (!isCanTouch(pUnit)) {
        return;
    }
    if (pctrl->mPacket.mData.mGimmick) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 474), 1, nullptr, nullptr, 0, 0, true);
        mpTouchUnit = pUnit;
        cancelTouch();
        return;
    }
    if (mpTouchUnit != nullptr || mpTouchUnit == pUnit) {
        mRno = 6;
        return;
    }
    cpOmWarp::setTouch(pUnit);
}

void cpOmAloneWarp::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpModel == nullptr) {
        return;
    }
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mRno = 0;
}

MtObject* cpOmAloneWarp::MyDTI::newInstance() const {
    return new (16u) cpOmAloneWarp;
}

const MtDTI& cpOmBadStatus::getDTI() const {
    return cpOmBadStatus::DTI;
}

void* cpOmBadStatus::operator new(size_t sz, u32 align) {
    return cpOmBadStatus::getAllocator()->memAlloc(sz, align, cpOmBadStatus::DTI.getID());
}

cpOmBadStatus::cpOmBadStatus() {
    mBadRadius = 10.0f;
    mBadHeight = 10.0f;
    mBadPos = MtVector3::Zero;
    mbFxCam = false;
    mBreakHitNum = 10;
    mHitNum = 0;
    mShlTimer = 0.0f;
    mRno = 0;
    mbEnablePitch = false;
    mPitch = 0;
}

__attribute__((weak)) void cpOmBadStatus::setup() {
    DDON_STUB("cpOmBadStatus::setup")
    /* stub */
}

__attribute__((weak)) void cpOmBadStatus::move() {
    DDON_STUB("cpOmBadStatus::move")
    /* stub */
}

void cpOmBadStatus::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    uOmModel* puom = static_cast<uOmModel*>(getOwner());
    if (puom == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(puom->mOmComp.mpSoundRequest, 1000u, reinterpret_cast<const uintptr>(puom), sSoundExt::SE_SEARCH_KEY_ALL);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(puom->mOmComp.mpSoundRequest, 1001u, reinterpret_cast<uintptr>(puom), puom->getWorldPos(), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void cpOmBadStatus::createProperty(MtPropertyList& s) {
    cpOmBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBadRadius", &mBadRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBadHeight", &mBadHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBadPos", &mBadPos, 0u, 0u);
}

void cpOmBadStatus::killBadStatus() {
    MtObject* t0 = getOwner();
    if (t0 == nullptr) {
        return;
    }
    cOmControl* pctrl = static_cast<uOmModel*>(t0)->getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    sOmManager::getInstance()->deleteBad(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pctrl) + 224));
    uOmModel* puom = static_cast<uOmModel*>(t0);
    puom->mOmComp.finishFx(6, puom);
    static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(puom->mOmComp.mpSoundRequest, 1000u, reinterpret_cast<const uintptr>(t0), sSoundExt::SE_SEARCH_KEY_ALL);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(puom->mOmComp.mpSoundRequest, 1001u, reinterpret_cast<uintptr>(t0), static_cast<uCoord*>(t0)->getWorldPos(), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

MtObject* cpOmBadStatus::MyDTI::newInstance() const {
    return new (16u) cpOmBadStatus;
}

cpOmBath::~cpOmBath() {
    sGeneralPoint::getInstance()->releasePoint(mpPoint.get());
    if (mpPoint.mRefIdx > -1) {
        mpPoint.mpPtr = nullptr;
    }
}

cpOmDoor::~cpOmDoor() {
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4u);
        mpEfcHandle = nullptr;
    }
}

cpOmElfSW::~cpOmElfSW() {
    sGeneralPoint::getInstance()->releasePoint(mpPoint.get());
    if (mpPoint.mRefIdx > -1) {
        mpPoint.mpPtr = nullptr;
    }
}

cpOmHeal::~cpOmHeal() {
    sGeneralPoint::getInstance()->releasePoint(mpPoint.get());
    if (mpPoint.mRefIdx > -1) {
        mpPoint.mpPtr = nullptr;
    }
}

cpOmJukeBox::~cpOmJukeBox() {
}

cpOmPlPowerUp::~cpOmPlPowerUp() {
    if (mpGUIDogmaOrb != nullptr) {
        mpGUIDogmaOrb->kill();
        mpGUIDogmaOrb = nullptr;
    }
}

cpOmTegakariChk::~cpOmTegakariChk() {
    if (mpGMDRes == nullptr) {
        cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
        if (mTicket != t1) {
            sArchiveManager::getInstance()->returnTicket(mTicket);
            mTicket = t1;
        }
    } else {
        mpGMDRes->release();
        mpGMDRes = nullptr;
        cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
        if (mTicket != t1) {
            sArchiveManager::getInstance()->returnTicket(mTicket);
            mTicket = t1;
        }
    }
}

cpOmWarehouse::~cpOmWarehouse() {
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpGUIWarehouse = nullptr;
}

cpOmWeatherNews::~cpOmWeatherNews() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
}

const MtDTI& cpOmBase::getDTI() const {
    return cpOmBase::DTI;
}

cpOmBase::cpOmBase() {
    mbAreaMaster = false;
    mbSlave = false;
    mpTouchUnit = nullptr;
    mpModel = nullptr;
    mbFirst = true;
    mbLinkNav = true;
    mNavOBB.mOBB.extent = static_cast<MtVector3>(50.0f);
    mNavOBB.mOBB.coord = MtMatrix::Identity;
    mbNavEnd = false;
    mpGUISingleton = nullptr;
    mbDialog = true;
    mbLoopAct = false;
}

cpOmBase::~cpOmBase() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

void cpOmBase::move() {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    setLinkNavExt(mbLinkNav, false, false);
    if (pctrl->mLot.mAreaMasterNo == 0) {
        return;
    }
    mbAreaMaster = sQuestManagerExt::getInstance()->isAreaRelease(static_cast<unsigned short>(pctrl->mLot.mAreaMasterNo));
}

void cpOmBase::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

void cpOmBase::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpTouchUnit != nullptr) {
        if (!mpTouchUnit->isEnable()) {
            mpTouchUnit = nullptr;
        }
    }
    if (mpGUISingleton == nullptr) {
        return;
    }
    if (mpGUISingleton->isEnable()) {
        return;
    }
    mpGUISingleton = nullptr;
}

void cpOmBase::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uOmModel*>(pOwner);
}

void cpOmBase::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mbLinkNav", reinterpret_cast<MT_MFUNC>(&::cpOmBase::getLinkNav), reinterpret_cast<MT_MFUNC>(&::cpOmBase::setLinkNav), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mNavOBB", static_cast<MtObject*>(&mNavOBB), 0u, 0u);
}

void cpOmBase::setTouch(uDDOModel* pUnit) {
}

void cpOmBase::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
}

void cpOmBase::cancelTouch() {
}

bool cpOmBase::isCanTouch(uDDOModel* pu) {
    if (pu != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(pu->mUnitId) & 8) >> 3);
    } else {
        return false;
    }
}

bool cpOmBase::isUIOpen() {
    if (this->mpTouchUnit == nullptr) {
        return true;
    }
    if (this->mpTouchUnit->getMotion(static_cast<MOT_TYPE>(0))->mMotionNo == 1025) {
        return false;
    }
    if ((this->mpTouchUnit->getMotion(static_cast<MOT_TYPE>(0))->mSequence[1] & 0x10000u) != 0u) {
        return true;
    }
    return this->mpTouchUnit->getMotion(static_cast<MOT_TYPE>(0))->isMotionEnd();
}

bool cpOmBase::reqDialog(s32 dialogType, MT_CTSTR mainMsg, s32 defPos, MT_CTSTR choice1, MT_CTSTR choice2, MT_CTSTR choice3, MT_CTSTR choice4) {
    uGUIBase* t0 = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUISystemMsg::DTI));
    bool b2_0;
    if ((mpGUISingleton = t0) != nullptr) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != mpGUISingleton) {
            b2_0 = false;
        } else {
            const MtDTI& t1 = t0->getDTI();
            MT_CTSTR v0_1 = uGUISystemMsg::DTI.mName;
            for (const MtDTI* v0_0 = &t1;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    static_cast<uGUISystemMsg*>(mpGUISingleton)->setText(mainMsg, -1);
                    if (choice1 != nullptr) {
                        static_cast<uGUISystemMsg*>(mpGUISingleton)->addChoiceInfo(choice1, 0u, nHuman::JOB_ID_NONE, -1, true);
                        if (choice2 != nullptr) {
                            static_cast<uGUISystemMsg*>(mpGUISingleton)->addChoiceInfo(choice2, 0u, nHuman::JOB_ID_NONE, -1, true);
                            if (choice3 != nullptr) {
                                static_cast<uGUISystemMsg*>(mpGUISingleton)->addChoiceInfo(choice3, 0u, nHuman::JOB_ID_NONE, -1, true);
                                if (choice4 != nullptr) {
                                    static_cast<uGUISystemMsg*>(mpGUISingleton)->addChoiceInfo(choice4, 0u, nHuman::JOB_ID_NONE, -1, true);
                                    static_cast<uGUISystemMsg*>(mpGUISingleton)->setDefaultChoicePos(defPos, -1);
                                    static_cast<uGUISystemMsg*>(mpGUISingleton)->setCancelChoicePos(3, -1);
                                } else {
                                    static_cast<uGUISystemMsg*>(mpGUISingleton)->setDefaultChoicePos(defPos, -1);
                                    static_cast<uGUISystemMsg*>(mpGUISingleton)->setCancelChoicePos(2, -1);
                                }
                            } else {
                                static_cast<uGUISystemMsg*>(mpGUISingleton)->setDefaultChoicePos(defPos, -1);
                                static_cast<uGUISystemMsg*>(mpGUISingleton)->setCancelChoicePos(1, -1);
                            }
                        } else {
                            static_cast<uGUISystemMsg*>(mpGUISingleton)->setDefaultChoicePos(defPos, -1);
                            static_cast<uGUISystemMsg*>(mpGUISingleton)->setCancelChoicePos(0, -1);
                        }
                    } else {
                        static_cast<uGUISystemMsg*>(mpGUISingleton)->setDefaultChoicePos(defPos, -1);
                    }
                    b2_0 = true;
                    return b2_0;
                }
            }
            b2_0 = false;
        }
    } else {
        b2_0 = false;
    }
    return b2_0;
}

bool cpOmBase::reqDialogEx(MT_CTSTR title, s32 defPos, MT_CTSTR* pselect, u32 selectNum) {
    // Approximate from the ELF
    bool b4_0;
    if (pselect == nullptr) {
        b4_0 = false;
    } else {
        if (selectNum == 0) {
            b4_0 = false;
        } else {
            uGUIBase* t0 = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUISystemMsg::DTI));
            if ((mpGUISingleton = t0) != nullptr) {
                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != mpGUISingleton) {
                    b4_0 = false;
                } else {
                    const MtDTI& t1 = t0->getDTI();
                    MT_CTSTR v0_1 = uGUISystemMsg::DTI.mName;
                    const MtDTI* v0_0 = &t1;
                    MT_CTSTR* p2_3;
                    uGUIBase* v2_5;
                    u32 cnt;
                    uGUIBase* v3_5;
                    for (;;) {
                        if (v0_1 != v0_0->mName) {
                            if (v0_0->mpParent != nullptr) {
                                v0_0 = v0_0->mpParent;
                            } else {
                                b4_0 = false;
                                break;
                            }
                        } else {
                            p2_3 = pselect;
                            v2_5 = mpGUISingleton;
                            cnt = selectNum;
                            for (;;) {
                                static_cast<uGUISystemMsg*>(v2_5)->addChoiceInfo(*p2_3, 0u, nHuman::JOB_ID_NONE, -1, true);
                                v3_5 = mpGUISingleton;
                                if ((cnt - 1u) != 0) {
                                    p2_3 += 1;
                                    v2_5 = v3_5;
                                    cnt += 0xFFFFFFFFu;
                                } else {
                                    break;
                                }
                            }
                            static_cast<uGUISystemMsg*>(v3_5)->setText(title, -1);
                            static_cast<uGUISystemMsg*>(mpGUISingleton)->setDefaultChoicePos(defPos, -1);
                            static_cast<uGUISystemMsg*>(mpGUISingleton)->setCancelChoicePos(-1, -1);
                            b4_0 = true;
                            break;
                        }
                    }
                }
            } else {
                b4_0 = false;
            }
        }
    }
    return b4_0;
}

__attribute__((weak)) bool cpOmBase::reqText(u32 textType, u32 textNo, u32 questNo) {
    DDON_STUB("cpOmBase::reqText")
    return {};
}

cTalkMsgData* cpOmBase::getMsgData(u32 textType, u32 textNo, u32 questNo) {
    cTalkMsgData* pMsgData = nullptr;
    switch (textType) {
    case 0:
        pMsgData = sGame::getInstance()->getExmineMsgData();
        break;
    case 1:
        // workaround
        pMsgData = *reinterpret_cast<cTalkMsgData* const*>(reinterpret_cast<const unsigned char*>(sArea::getInstance()->getArea(2)) + 0x120);
        break;
    case 2:
        pMsgData = sQuestManagerExt::getInstance()->getQuestExmineData(nQuest::QUEST_ID(questNo));
        break;
    }
    return pMsgData;
}

void cpOmBase::createGUISingleton(const MtDTI* pDTI) {
    mpGUISingleton = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(pDTI);
}

void cpOmBase::deleteGUISingleton() {
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

bool cpOmBase::isMoveGUISingleton() {
    return (mpGUISingleton != nullptr) && (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu);
}

bool cpOmBase::isEndGUISingleton() {
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            return mpGUISingleton->mResult == uGUIBase::RESULT_EXIT;
        }
    }
    return true;
}

void cpOmBase::reqTextDialog(cTalkMsgData* pMsgData) {
    if (pMsgData != nullptr) {
        uGUIBase* t0 = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUISystemMsg::DTI));
        if ((mpGUISingleton = t0) != nullptr) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu == mpGUISingleton) {
                const MtDTI& t1 = t0->getDTI();
                MT_CTSTR v0_1 = uGUISystemMsg::DTI.mName;
                const MtDTI* v0_0 = &t1;
                unsigned int i2_3;
                for (;;) {
                    if (v0_1 != v0_0->mName) {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            return;
                        }
                    } else {
                        if (pMsgData->getDispPageNum() != 0) {
                            i2_3 = 0;
                            for (;;) {
                                if (pMsgData->getMessage() != nullptr) {
                                    uGUIBase* t2 = mpGUISingleton;
                                    MT_CTSTR t3 = pMsgData->getMessage();
                                    if (i2_3 != 0) {
                                        static_cast<uGUISystemMsg*>(t2)->addPageInfo(t3);
                                    } else {
                                        static_cast<uGUISystemMsg*>(t2)->setText(t3, -1);
                                    }
                                }
                                pMsgData->addDispPageNo();
                                if ((i2_3 + 1u) < pMsgData->getDispPageNum()) {
                                    i2_3 += 1u;
                                } else {
                                    goto loop_4e1e0d_end;
                                }
                            }
                        }
                        break;
                    }
                }
                loop_4e1e0d_end:;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUISingleton) + 7584) = 0;
            }
        }
    }
}

void cpOmBase::initAction(uOmModel* puom) {
}

__attribute__((weak)) bool cpOmBase::hasKeyNo(u32 keyNo, bool isUse) {
    DDON_STUB("cpOmBase::hasKeyNo")
    return {};
}

void cpOmBase::setPLAct(u32 actNo, bool isLoop) {
    uDDOModel* t0 = mpTouchUnit;
    if (t0 == nullptr) {
        return;
    }
    mbLoopAct = isLoop;
    u32 actNoNow = t0->getActMgrPtr()->getActionNo();
    if ((actNoNow - 196u) > 30u) {
        if (actNoNow > 10u) {
            if (actNoNow == 74) {
                t0->getActionRequestPtr()->mTouchAction = actNo;
                t0->getActionRequestPtr()->mTouchActionReq = actNo;
            }
        } else {
            t0->getActionRequestPtr()->mTouchAction = actNo;
            t0->getActionRequestPtr()->mTouchActionReq = actNo;
        }
    } else {
        t0->getActionRequestPtr()->mTouchAction = actNo;
        t0->getActionRequestPtr()->mTouchActionReq = actNo;
    }
}

bool cpOmBase::getLinkNav() {
    return mbLinkNav;
}

void cpOmBase::setLinkNav(bool islink) {
    setLinkNavExt(islink, false, false);
}

void cpOmBase::setLinkNavEnd(bool islink) {
    setLinkNavExt(islink, false, false);
    mbNavEnd = true;
}

__attribute__((weak)) void cpOmBase::setLinkNavExt(bool islink, bool update_obb, bool force_update) {
    DDON_STUB("cpOmBase::setLinkNavExt")
    /* stub */
}

MtObject* cpOmBase::MyDTI::newInstance() const {
    return new (16u) cpOmBase;
}

cpOmBadStatus::~cpOmBadStatus() {
}

cpOmWarp::~cpOmWarp() {
}

const MtDTI& cpOmBaseEx::getDTI() const {
    return cpOmBaseEx::DTI;
}

void* cpOmBaseEx::operator new(size_t sz, u32 align) {
    return cpOmBaseEx::getAllocator()->memAlloc(sz, align, cpOmBaseEx::DTI.getID());
}

cpOmBaseEx::cpOmBaseEx() {
    mRno = 0;
    mMesType = 0;
    mMesTimer = 0.0f;
}

cpOmBaseEx::~cpOmBaseEx() {
}

__attribute__((weak)) void cpOmBaseEx::setup() {
    DDON_STUB("cpOmBaseEx::setup")
    /* stub */
}

void cpOmBaseEx::move() {
    if (mpModel != nullptr) {
        cOmControl* t0 = mpModel->getOmCtrl();
        if (t0 != nullptr) {
            setLinkNavExt(mbLinkNav, false, false);
            if (t0->mLot.mAreaMasterNo != 0) {
                mbAreaMaster = sQuestManagerExt::getInstance()->isAreaRelease(static_cast<unsigned short>(t0->mLot.mAreaMasterNo));
            }
        }
        if (mRno == 0) {
            mRno = 1;
        }
        if (mpGUISingleton != nullptr) {
            if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                if (mMesType == 1) {
                    mMesTimer = mMesTimer - sMain::getInstance()->mDeltaTime;
                    if (0.0f > mMesTimer) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                        mpGUISingleton = nullptr;
                    }
                }
            }
        }
    } else {
        if (mRno == 0) {
            mRno = 1;
        }
        if (mpGUISingleton != nullptr) {
            if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                if (mMesType == 1) {
                    mMesTimer = mMesTimer - sMain::getInstance()->mDeltaTime;
                    if (0.0f > mMesTimer) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                        mpGUISingleton = nullptr;
                    }
                }
            }
        }
    }
}

MtObject* cpOmBaseEx::MyDTI::newInstance() const {
    return new (16u) cpOmBaseEx;
}

const MtDTI& cpOmBath::getDTI() const {
    return cpOmBath::DTI;
}

void* cpOmBath::operator new(size_t sz, u32 align) {
    return cpOmBath::getAllocator()->memAlloc(sz, align, cpOmBath::DTI.getID());
}

cpOmBath::cpOmBath() {
    mRno = 0;
    if (mpPoint.mRefIdx > -1) {
        mpPoint.mpPtr = nullptr;
    }
    mbDone = false;
}

__attribute__((weak)) void cpOmBath::move() {
    DDON_STUB("cpOmBath::move")
    /* stub */
}

void cpOmBath::setTouch(uDDOModel* pUnit) {
    if (pUnit == nullptr) {
        return;
    }
    if (!pUnit->mIsPlayer) {
        return;
    }
    mpTouchUnit = pUnit;
    mbLoopAct = false;
    u32 t0 = pUnit->getActMgrPtr()->getActionNo();
    if ((t0 - 196u) > 30u) {
        if (t0 > 10u) {
            if (t0 == 74) {
                pUnit->getActionRequestPtr()->mTouchAction = 239;
                pUnit->getActionRequestPtr()->mTouchActionReq = 239;
            }
        } else {
            pUnit->getActionRequestPtr()->mTouchAction = 239;
            pUnit->getActionRequestPtr()->mTouchActionReq = 239;
        }
    } else {
        pUnit->getActionRequestPtr()->mTouchAction = 239;
        pUnit->getActionRequestPtr()->mTouchActionReq = 239;
    }
}

void cpOmBath::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    mpTouchUnit = nullptr;
}

void cpOmBath::cancelTouch() {
}

__attribute__((flatten)) MtObject* cpOmBath::MyDTI::newInstance() const {
    return new (16u) cpOmBath;
}

const MtDTI& cpOmBowlOfLife::getDTI() const {
    return cpOmBowlOfLife::DTI;
}

void* cpOmBowlOfLife::operator new(size_t sz, u32 align) {
    return cpOmBowlOfLife::getAllocator()->memAlloc(sz, align, cpOmBowlOfLife::DTI.getID());
}

cpOmBowlOfLife::cpOmBowlOfLife() {
    mRno = 0;
}

cpOmBowlOfLife::~cpOmBowlOfLife() {
}

__attribute__((weak)) void cpOmBowlOfLife::move() {
    DDON_STUB("cpOmBowlOfLife::move")
    /* stub */
}

MtObject* cpOmBowlOfLife::MyDTI::newInstance() const {
    return new (16u) cpOmBowlOfLife;
}

const MtDTI& cpOmBreak::getDTI() const {
    return cpOmBreak::DTI;
}

void* cpOmBreak::operator new(size_t sz, u32 align) {
    return cpOmBreak::getAllocator()->memAlloc(sz, align, cpOmBreak::DTI.getID());
}

cpOmBreak::cpOmBreak() {
    mbBroken = false;
    mRno = 0;
    mBreakWait = 150.0f;
    mKillNodeCount = 0;
}

cpOmBreak::~cpOmBreak() {
}

__attribute__((weak)) void cpOmBreak::move() {
    DDON_STUB("cpOmBreak::move")
    /* stub */
}

void cpOmBreak::createProperty(MtPropertyList& s) {
}

void cpOmBreak::initAction(uOmModel* puom) {
}

MtObject* cpOmBreak::MyDTI::newInstance() const {
    return new (16u) cpOmBreak;
}

const MtDTI& cpOmBreak::ActWait::getDTI() const {
    return cpOmBreak::ActWait::DTI;
}

void cpOmBreak::ActWait::init() {
}

void cpOmBreak::ActWait::move() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpModel) + 9520)) == 0) {
        return;
    }
    mpModel->getActMgrPtr()->setAction(4098u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
}

void cpOmBreak::ActWait::final() {
}

MtObject* cpOmBreak::ActWait::MyDTI::newInstance() const {
    return new (16u) cpOmBreak::ActWait;
}

const MtDTI& cpOmBreak::ActBreak::getDTI() const {
    return cpOmBreak::ActBreak::DTI;
}

__attribute__((weak)) void cpOmBreak::ActBreak::init() {
    DDON_STUB("cpOmBreak::ActBreak::init")
    /* stub */
}

void cpOmBreak::ActBreak::move() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (puom && puom->getActMgrPtr() != nullptr) {
        puom->mOmComp.eraseObjCollision(puom);
    }
}

void cpOmBreak::ActBreak::final() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (puom && puom->getActMgrPtr() != nullptr) {
        puom->mOmComp.eraseObjCollision(puom);
    }
}

MtObject* cpOmBreak::ActBreak::MyDTI::newInstance() const {
    return new (16u) cpOmBreak::ActBreak;
}

const MtDTI& cpOmBreakTarget::getDTI() const {
    return cpOmBreakTarget::DTI;
}

void* cpOmBreakTarget::operator new(size_t sz, u32 align) {
    return cpOmBreakTarget::getAllocator()->memAlloc(sz, align, cpOmBreakTarget::DTI.getID());
}

cpOmBreakTarget::cpOmBreakTarget() {
    mBreakHitNum = 10;
    mHitNum = 0;
    mRno = 0;
}

cpOmBreakTarget::~cpOmBreakTarget() {
}

__attribute__((weak)) void cpOmBreakTarget::setup() {
    DDON_STUB("cpOmBreakTarget::setup")
    /* stub */
}

__attribute__((weak)) void cpOmBreakTarget::move() {
    DDON_STUB("cpOmBreakTarget::move")
    /* stub */
}

void cpOmBreakTarget::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

void cpOmBreakTarget::createProperty(MtPropertyList& s) {
    cpOmBase::createProperty(s);
}

MtObject* cpOmBreakTarget::MyDTI::newInstance() const {
    return new (16u) cpOmBreakTarget;
}

const MtDTI& cpOmCarrying::getDTI() const {
    return cpOmCarrying::DTI;
}

void* cpOmCarrying::operator new(size_t sz, u32 align) {
    return cpOmCarrying::getAllocator()->memAlloc(sz, align, cpOmCarrying::DTI.getID());
}

cpOmCarrying::cpOmCarrying() {
}

cpOmCarrying::~cpOmCarrying() {
}

void cpOmCarrying::move() {
}

void cpOmCarrying::setTouch(uDDOModel* pUnit) {
}

void cpOmCarrying::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
}

void cpOmCarrying::cancelTouch() {
    finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

void cpOmCarrying::initAction(uOmModel* puom) {
    if (puom == nullptr) {
        return;
    }
    cpComponent* pComp = puom->getRootComponent()->find(cpActionManager::DTI, true, true);
    if (pComp == nullptr) {
        pComp = new (16u) cpActionManager;
    }
    if (pComp != nullptr) {
        pComp->setParent(puom->getRootComponent());
        pComp->setOwner(puom);
        cpActionManager* pActMgr = static_cast<cpActionManager*>(pComp);
        pActMgr->setName("ActMgr0");
        pActMgr->setID(0);
        pActMgr->setActionList(0, ::cpOmCarrying__ActList, nullptr);
        u32 actno = 1;
        pActMgr->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

MtObject* cpOmCarrying::MyDTI::newInstance() const {
    return new (16u) cpOmCarrying;
}

const MtDTI& cpOmCarrying::ActWait::getDTI() const {
    return cpOmCarrying::ActWait::DTI;
}

void cpOmCarrying::ActWait::init() {
}

void cpOmCarrying::ActWait::move() {
}

void cpOmCarrying::ActWait::final() {
}

MtObject* cpOmCarrying::ActWait::MyDTI::newInstance() const {
    return new (16u) cpOmCarrying::ActWait;
}

const MtDTI& cpOmCarrying::ActCatch::getDTI() const {
    return cpOmCarrying::ActCatch::DTI;
}

void cpOmCarrying::ActCatch::init() {
    // Approximate from the ELF
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (static_cast<uOmModel*>(t0)->getOmCtrl() == nullptr) {
        return;
    }
    uDDOModel* t1 = static_cast<uOmModel*>(t0)->getCatchUnit();
    if (t1 != nullptr) {
        if (t0->mComponentMgr.getRootComponent() != nullptr) {
            cpMotionSe* pCpMotSe = static_cast<cpMotionSe*>(t0->mComponentMgr.getRootComponent()->find(cpMotionSe::DTI, true, true));
            if (pCpMotSe != nullptr) {
                static_cast<uHuman*>(t1)->setMotionSeResource(pCpMotSe->getRequest(0u), 10u);
                static_cast<uOmModel*>(t0)->setActiveEfcSbc(false);
                static_cast<uOmModel*>(t0)->setActiveScrSbc(false);
                cpObjCollisionBase* pc = static_cast<cpObjCollisionBase*>(t0->mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true));
                if (pc != nullptr) {
                    pc->killNodeAll();
                }
                if (t0->isMaster()) {
                    if (!t1->isMaster()) {
                        t0->throwMaster(cContextInterface::getMemberIndex(t1->mContextInterface.mpContextInstance));
                    }
                }
            } else {
                static_cast<uOmModel*>(t0)->setActiveEfcSbc(false);
                static_cast<uOmModel*>(t0)->setActiveScrSbc(false);
                cpObjCollisionBase* pc = static_cast<cpObjCollisionBase*>(t0->mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true));
                if (pc != nullptr) {
                    pc->killNodeAll();
                }
                if (t0->isMaster()) {
                    if (!t1->isMaster()) {
                        t0->throwMaster(cContextInterface::getMemberIndex(t1->mContextInterface.mpContextInstance));
                    }
                }
            }
        } else {
            static_cast<uOmModel*>(t0)->setActiveEfcSbc(false);
            static_cast<uOmModel*>(t0)->setActiveScrSbc(false);
            cpObjCollisionBase* pc = static_cast<cpObjCollisionBase*>(t0->mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true));
            if (pc != nullptr) {
                pc->killNodeAll();
            }
            if (t0->isMaster()) {
                if (!t1->isMaster()) {
                    t0->throwMaster(cContextInterface::getMemberIndex(t1->mContextInterface.mpContextInstance));
                }
            }
        }
    } else {
        static_cast<uOmModel*>(t0)->setActiveEfcSbc(false);
        static_cast<uOmModel*>(t0)->setActiveScrSbc(false);
        cpObjCollisionBase* pc = static_cast<cpObjCollisionBase*>(t0->mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true));
        if (pc != nullptr) {
            pc->killNodeAll();
        }
        if (t0->isMaster()) {
        }
    }
}

void cpOmCarrying::ActCatch::move() {
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (static_cast<uOmModel*>(t0)->getCatchUnit() == nullptr) {
        return;
    }
    uDDOModel* pDm = static_cast<uOmModel*>(t0)->getCatchUnit();
    if (pDm == nullptr) {
        return;
    }
    if (!pDm->mIsHuman) {
        return;
    }
    u32 actNo = pDm->getActMgrPtr()->getActionNo();
    if ((actNo - 71u) > 29u) {
        if (!pDm->isMaster()) {
            if (cContextInterface::isSessionLost(pDm->getContextInst())) {
                if (pDm->isMaster()) {
                    t0->getCatchCtrlPtr()->throwOm();
                } else {
                    t0->getCatchCtrlPtr()->setThrowOm();
                }
                pDm->getCatchCtrlPtr()->forceCancel();
                t0->getActMgrPtr()->setAction(6u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
            }
        } else {
            if (pDm->isMaster()) {
                t0->getCatchCtrlPtr()->throwOm();
            } else {
                t0->getCatchCtrlPtr()->setThrowOm();
            }
            pDm->getCatchCtrlPtr()->forceCancel();
            t0->getActMgrPtr()->setAction(6u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        }
    }
}

void cpOmCarrying::ActCatch::final() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    cpObjCollisionBase* pc = static_cast<cpObjCollisionBase*>(mpModel->mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true));
    if (pc == nullptr) {
        return;
    }
    pc->createNodeFromIndex(0u, 0, false, 0xFFFFFFFFu);
}

MtObject* cpOmCarrying::ActCatch::MyDTI::newInstance() const {
    return new (16u) cpOmCarrying::ActCatch;
}

const MtDTI& cpOmCarrying::ActThrow::getDTI() const {
    return cpOmCarrying::ActThrow::DTI;
}

__attribute__((weak)) void cpOmCarrying::ActThrow::init() {
    DDON_STUB("cpOmCarrying::ActThrow::init")
    /* stub */
}

void cpOmCarrying::ActThrow::move() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (!puom->mOmComp.mbHit) {
        return;
    }
    puom->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
}

void cpOmCarrying::ActThrow::final() {
}

void cpOmCarrying::ActThrow::callbackCollide(const cPhysicsContactInfo* pInfo) {
    uOmModel* puom = reinterpret_cast<uOmModel*>(this);
    if (puom != nullptr) {
        cOmControl* pctrl = puom->getOmCtrl();
        if (pctrl != nullptr) {
            cpActionManager* pComp = static_cast<cpActionManager*>(puom->getRootComponent()->find(cpActionManager::DTI, true, true));
            ActThrow* pAction = nullptr;
            if (pComp != nullptr) {
                cAction* pAct = pComp->getAction();
                if (pAct != nullptr && pAct->getDTI() == ActThrow::DTI) {
                    pAction = static_cast<ActThrow*>(pAct);
                }
            }
            if (pAction != nullptr && !pAction->mbReceive) {
                pAction->mbReceive = true;
                InsValue pack;
                stInsValue::Data data;
                data.mOneTime = true;
                data.mRno = 1;
                pack.setU32(data.mU32);
                pctrl->sendPacket(pack);
                cpRigidBody* pc_rigid = puom->getComponent<cpRigidBody>();
                if (pc_rigid != nullptr) {
                    pc_rigid->setActive(false);
                }
                cpOmBreak* pc = puom->getComponent<cpOmBreak>();
                if (pc != nullptr) {
                    pc->move();
                }
                u32 actno = 1;
                puom->getActMgrPtr()->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
}

MtObject* cpOmCarrying::ActThrow::MyDTI::newInstance() const {
    return new (16u) cpOmCarrying::ActThrow;
}

const MtDTI& cpOmCarrying::ActPut::getDTI() const {
    return cpOmCarrying::ActPut::DTI;
}

void cpOmCarrying::ActPut::init() {
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    uHuman* puh = static_cast<uHuman*>(static_cast<uOmModel*>(t0)->getCatchUnit());
    if (puh != nullptr) {
        puh->setMotionSeResource(static_cast<rSoundRequest*>(nullptr), 10u);
    }
    uOmModel* puom = static_cast<uOmModel*>(t0);
    static_cast<uOmModel*>(t0)->getOmParam();
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(puom->mOmComp.mpSoundRequest, 30u, reinterpret_cast<uintptr>(t0), t0->getWorldPos(), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
    puom->setActiveScrSbc(true);
    cpObjCollisionBase* pc = static_cast<cpObjCollisionBase*>(t0->mComponentMgr.getRootComponent()->find(cpObjCollisionBase::DTI, true, true));
    if (pc != nullptr) {
        pc->createNodeFromIndex(0u, 3, false, 0xFFFFFFFFu);
    }
    t0->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
}

void cpOmCarrying::ActPut::move() {
}

void cpOmCarrying::ActPut::final() {
}

MtObject* cpOmCarrying::ActPut::MyDTI::newInstance() const {
    return new (16u) cpOmCarrying::ActPut;
}

const MtDTI& cpOmCarrying::ActDrop::getDTI() const {
    return cpOmCarrying::ActDrop::DTI;
}

__attribute__((weak)) void cpOmCarrying::ActDrop::init() {
    DDON_STUB("cpOmCarrying::ActDrop::init")
    /* stub */
}

void cpOmCarrying::ActDrop::move() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (!puom->mOmComp.mbHit) {
        return;
    }
    puom->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
}

void cpOmCarrying::ActDrop::final() {
}

void cpOmCarrying::ActDrop::callbackCollide(const cPhysicsContactInfo* pInfo) {
    uOmModel* puom = reinterpret_cast<uOmModel*>(this);
    if (puom != nullptr) {
        cOmControl* pctrl = puom->getOmCtrl();
        if (pctrl != nullptr) {
            cpActionManager* pComp = static_cast<cpActionManager*>(puom->getRootComponent()->find(cpActionManager::DTI, true, true));
            ActDrop* pAction = nullptr;
            if (pComp != nullptr) {
                cAction* pAct = pComp->getAction();
                if (pAct != nullptr && pAct->getDTI() == ActDrop::DTI) {
                    pAction = static_cast<ActDrop*>(pAct);
                }
            }
            if (pAction != nullptr && !pAction->mbReceive) {
                pAction->mbReceive = true;
                InsValue pack;
                stInsValue::Data data;
                data.mOneTime = true;
                data.mRno = 1;
                pack.setU32(data.mU32);
                pctrl->sendPacket(pack);
                cpRigidBody* pc_rigid = puom->getComponent<cpRigidBody>();
                if (pc_rigid != nullptr) {
                    pc_rigid->setActive(false);
                }
                cpOmBreak* pc = puom->getComponent<cpOmBreak>();
                if (pc != nullptr) {
                    pc->move();
                }
                u32 actno = 1;
                puom->getActMgrPtr()->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
}

MtObject* cpOmCarrying::ActDrop::MyDTI::newInstance() const {
    return new (16u) cpOmCarrying::ActDrop;
}

const MtDTI& cpOmCarrying::ActVanish::getDTI() const {
    return cpOmCarrying::ActVanish::DTI;
}

void cpOmCarrying::ActVanish::init() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (puom == nullptr) {
        return;
    }
    uHuman* puh = static_cast<uHuman*>(puom->getCatchUnit());
    if (puh != nullptr) {
        puh->setMotionSeResource(nullptr, 10);
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl != nullptr) {
        InsValue pack;
        stInsValue::Data data;
        data.mRno = 8;
        data.mGimmick = 1;
        pack.setU32(data.mU32);
        pctrl->sendPacket(pack);
    }
}

void cpOmCarrying::ActVanish::move() {
}

void cpOmCarrying::ActVanish::final() {
}

MtObject* cpOmCarrying::ActVanish::MyDTI::newInstance() const {
    return new (16u) cpOmCarrying::ActVanish;
}

const MtDTI& cpOmClanQuestBoard::getDTI() const {
    return cpOmClanQuestBoard::DTI;
}

void* cpOmClanQuestBoard::operator new(size_t sz, u32 align) {
    return cpOmClanQuestBoard::getAllocator()->memAlloc(sz, align, cpOmClanQuestBoard::DTI.getID());
}

cpOmClanQuestBoard::cpOmClanQuestBoard() {
    mRno = 0;
    mBoardID = 0;
}

cpOmClanQuestBoard::~cpOmClanQuestBoard() {
}

void cpOmClanQuestBoard::setup() {
    mBoardID = mpModel->mOmComp.mpOmControl->mLot.mBoardID;
}

__attribute__((weak)) void cpOmClanQuestBoard::move() {
    DDON_STUB("cpOmClanQuestBoard::move")
    /* stub */
}

void cpOmClanQuestBoard::createProperty(MtPropertyList& s) {
}

void cpOmClanQuestBoard::setTouch(uDDOModel* pUnit) {
    if (mpTouchUnit != nullptr) {
        return;
    }
    if (pUnit == mpTouchUnit) {
        return;
    }
    mpTouchUnit = pUnit;
    sQuestManagerExt::getInstance()->notifyTouchClanBoard();
    if (sQuestManagerExt::getInstance()->isEnableLightQuest()) {
        if (sQuestManagerExt::getInstance()->isEnableClan()) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
                if (mBoardID == 25) {
                    if (sClanKyoten::getInstance()->mbOpenLot[1]) {
                        mRno = 1;
                    } else {
                        mRno = 4;
                    }
                } else {
                    mRno = 1;
                }
            } else {
                mRno = 4;
            }
        } else {
            mRno = 4;
        }
    } else {
        mRno = 4;
    }
}

void cpOmClanQuestBoard::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteClanQuestBoard();
    sGame::getInstance()->mDisableActionPlayer = false;
    if (mpModel == nullptr) {
        return;
    }
    mpTouchUnit = nullptr;
}

MtObject* cpOmClanQuestBoard::MyDTI::newInstance() const {
    return new (16u) cpOmClanQuestBoard;
}

const MtDTI& cpOmDelivery::getDTI() const {
    return cpOmDelivery::DTI;
}

void* cpOmDelivery::operator new(size_t sz, u32 align) {
    return cpOmDelivery::getAllocator()->memAlloc(sz, align, cpOmDelivery::DTI.getID());
}

cpOmDelivery::cpOmDelivery() {
}

cpOmDelivery::~cpOmDelivery() {
}

void cpOmDelivery::move() {
    if (mpTouchUnit == nullptr) {
        return;
    }
    u32 actNoNow = mpTouchUnit->getActMgrPtr()->getActionNo();
    if ((actNoNow - 196u) > 30u) {
        if (actNoNow > 10u) {
            finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
        }
    }
}

__attribute__((weak)) void cpOmDelivery::setTouch(uDDOModel* pUnit) {
    DDON_STUB("cpOmDelivery::setTouch")
    /* stub */
}

void cpOmDelivery::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    uOmModel* t0 = mpModel;
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDelivery();
    if (t0 == nullptr) {
        return;
    }
    mpTouchUnit = nullptr;
}

void cpOmDelivery::cancelTouch() {
    finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

void cpOmDelivery::initAction(uOmModel* puom) {
    if (puom == nullptr) {
        return;
    }
    cpComponent* pComp = new (16u) cpActionManager;
    if (pComp != nullptr) {
        pComp->setParent(puom->getRootComponent());
        pComp->setOwner(puom);
        cpActionManager* pActMgr = static_cast<cpActionManager*>(pComp);
        pActMgr->setName("ActMgr0");
        pActMgr->setID(0);
        pActMgr->setActionList(0, ::cpOmDelivery__ActList, nullptr);
        u32 actno = 1;
        pActMgr->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

MtObject* cpOmDelivery::MyDTI::newInstance() const {
    return new (16u) cpOmDelivery;
}

const MtDTI& cpOmDelivery::ActWait::getDTI() const {
    return cpOmDelivery::ActWait::DTI;
}

void cpOmDelivery::ActWait::init() {
}

void cpOmDelivery::ActWait::move() {
}

void cpOmDelivery::ActWait::final() {
}

MtObject* cpOmDelivery::ActWait::MyDTI::newInstance() const {
    return new (16u) cpOmDelivery::ActWait;
}

const MtDTI& cpOmDelivery::ActTouch::getDTI() const {
    return cpOmDelivery::ActTouch::DTI;
}

void cpOmDelivery::ActTouch::init() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    static_cast<uOmModel*>(mpModel)->getOmCtrl();
}

void cpOmDelivery::ActTouch::move() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (puom == nullptr) {
        return;
    }
    if (puom->getActMgrPtr() == nullptr) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isExecuteDelivery()) {
        return;
    }
    cpActionManager* pc_act = puom->getActMgrPtr();
    u32 actno = 1;
    pc_act->setAction(actno, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
}

void cpOmDelivery::ActTouch::final() {
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDelivery();
    sGame::getInstance()->mDisableActionPlayer = false;
    if (t0->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t1 = t0->mComponentMgr.getRootComponent()->find(cpOmDelivery::DTI, true, true);
    if (t1 == nullptr) {
        return;
    }
    cpOmDelivery* pc_rim = static_cast<cpOmDelivery*>(t1);
    t0->requestReleaseTouch(pc_rim->mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
}

MtObject* cpOmDelivery::ActTouch::MyDTI::newInstance() const {
    return new (16u) cpOmDelivery::ActTouch;
}

const MtDTI& cpOmDoor::getDTI() const {
    return cpOmDoor::DTI;
}

void* cpOmDoor::operator new(size_t sz, u32 align) {
    return cpOmDoor::getAllocator()->memAlloc(sz, align, cpOmDoor::DTI.getID());
}

cpOmDoor::cpOmDoor() {
    mMesTimer = 0.0f;
    mbPRT = false;
    mMesType = 0;
    mIsReadyAll = false;
    mIsReady = false;
    mpuBaseModel = nullptr;
    mRno = 0;
    mColliOffTimer = 0.0f;
    mTouchType = 1;
    mbTouchCol = true;
    mbOpen = false;
    mpEfcHandle = nullptr;
    mbPRTCol = false;
}

void cpOmDoor::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    if (mpuBaseModel == nullptr) {
        return;
    }
    mpuBaseModel->kill();
    mpuBaseModel = nullptr;
}

__attribute__((weak)) void cpOmDoor::setup() {
    DDON_STUB("cpOmDoor::setup")
    /* stub */
}

__attribute__((weak)) void cpOmDoor::move() {
    DDON_STUB("cpOmDoor::move")
    /* stub */
}

__attribute__((weak)) void cpOmDoor::setTouch(uDDOModel* pUnit) {
    DDON_STUB("cpOmDoor::setTouch")
    /* stub */
}

void cpOmDoor::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    mpTouchUnit = nullptr;
    if (type != nDDOModel::TOUCH_RELEASE_DAMAGE) {
        if (type == nDDOModel::TOUCH_RELEASE_EVENT_END) {
            mRno = 22;
            setTouchCol(true);
            if (mpGUISingleton != nullptr) {
                if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                }
            }
            mpGUISingleton = nullptr;
        }
    } else {
        mRno = 22;
        setTouchCol(true);
        if (mpGUISingleton != nullptr) {
            if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
            }
        }
        mpGUISingleton = nullptr;
    }
}

void cpOmDoor::reqSysDialog2(u32 text, u32 keyNo) {
    reqText(0u, text, 0u);
    if (sGame::getInstance()->getExmineMsgData()->getDispGrpType() == 0) {
        mMesType = 1;
        if (mpGUISingleton != nullptr) {
            if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                const MtDTI& t0 = mpGUISingleton->getDTI();
                MT_CTSTR v0_1 = uGUISystemMsg::DTI.mName;
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_1 != v0_0->mName) {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUISingleton) + 7584) = 1;
                        mpGUISingleton->mMsgAnalyzeAutoClear = false;
                        mpGUISingleton->setMsgAnalyzerWork(0u, static_cast<s32>(keyNo));
                        break;
                    }
                }
            }
        }
        mMesTimer = sMain::getInstance()->getFps() * 3.0f;
    }
}

__attribute__((weak)) bool cpOmDoor::reqSysDialog(u32 text, u32 type) {
    DDON_STUB("cpOmDoor::reqSysDialog")
    return {};
}

void cpOmDoor::reqSysSelectDialog(u32 text, u32 defPos) {
    sGame* t0 = sGame::getInstance();
    cTalkMsgData* pMsgData = t0->getExmineMsgData();
    if (pMsgData != nullptr) {
        mMesType = 2;
        pMsgData->setDispGrpSerialNo(text);
        sGUI* t2 = sGUI::getInstance();
        uGUIBase* t3 = static_cast<sGUIExt*>(t2)->newSingletonMenu(static_cast<const MtDTI*>(&uGUISystemMsg::DTI));
        if ((mpGUISingleton = t3) != nullptr) {
            sGUI* t5 = sGUI::getInstance();
            uGUIBase* t6 = static_cast<sGUIExt*>(t5)->mpSingletonMenu;
            if (t6 == mpGUISingleton) {
                if (pMsgData->getDispPageNum() == 0) {
                    uGUIBase* t23 = mpGUISingleton;
                    static_cast<uGUISystemMsg*>(t23)->setDefaultChoicePos(static_cast<s32>(defPos), -1);
                    return;
                } else {
                    unsigned int i0_10 = 0;
                    unsigned int i0_12 = 0;
                    unsigned int v1_9;
                    for (;;) {
                        if (pMsgData->getMessage() == nullptr) {
                            v1_9 = i0_10;
                        } else {
                            if (i0_12 != 0) {
                                uGUIBase* t9 = mpGUISingleton;
                                MT_CTSTR t10 = pMsgData->getMessage();
                                static_cast<uGUISystemMsg*>(t9)->addChoiceInfo(t10, 0u, nHuman::JOB_ID_NONE, -1, true);
                                v1_9 = i0_10 + 1u;
                            } else {
                                uGUIBase* t13 = mpGUISingleton;
                                MT_CTSTR t14 = pMsgData->getMessage();
                                static_cast<uGUISystemMsg*>(t13)->setText(t14, -1);
                                v1_9 = i0_10;
                            }
                        }
                        pMsgData->addDispPageNo();
                        if ((i0_12 + 1u) < pMsgData->getDispPageNum()) {
                            i0_10 = v1_9;
                            i0_12 += 1u;
                        } else {
                            break;
                        }
                    }
                    uGUIBase* t19 = mpGUISingleton;
                    static_cast<uGUISystemMsg*>(t19)->setDefaultChoicePos(static_cast<s32>(defPos), -1);
                    if (v1_9 != 0) {
                        uGUIBase* t22 = mpGUISingleton;
                        static_cast<uGUISystemMsg*>(t22)->setCancelChoicePos(static_cast<s32>(v1_9 - 1u), -1);
                        return;
                    }
                }
            }
        }
    }
}

void cpOmDoor::setTouchCol(bool v) {
    if (mbTouchCol == v) {
        return;
    }
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    const cOmParam* pparam = pctrl->getOmParam();
    if (pparam == nullptr) {
        return;
    }
    if (v) {
        if (!mbOpen) {
            if (!mbTouchCol) {
                rObjCollision* p_obj_col = static_cast<rObjCollision*>(sArchiveManager::getInstance()->createRes(pparam->mrObjCollision.getResId(), 1u, false));
                if (p_obj_col != nullptr) {
                    puom->mOmComp.initObjCollision(puom, p_obj_col);
                    p_obj_col->release();
                }
                mbTouchCol = true;
            }
        }
    } else {
        puom->mOmComp.eraseObjCollision(puom);
        mbTouchCol = false;
    }
}

void cpOmDoor::updateEfcHandle() {
    if (mpEfcHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandle)) {
        return;
    }
    mpEfcHandle->mpOwner = nullptr;
    mpEfcHandle = nullptr;
}

void cpOmDoor::setTouchPRT(uDDOModel* pUnit) {
    uOmModel* puom = mpModel;
    if (puom != nullptr) {
        cOmControl* pctrl = puom->getOmCtrl();
        if (pctrl != nullptr) {
            uOmModel* t1 = mpModel;
            cOmControl* t2 = t1->mOmComp.mpOmControl;
            u32 uniqueId = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t2) + 224);
            sQuestManagerExt* t3 = sQuestManagerExt::getInstance();
            cPRTManager* t4 = t3->getPRTMgr();
            u32 t6 = t4->mBootPRTUniqueId;
            sNetwork* t7 = sNetwork::getInstance();
            nSessionManager::cNetSessionManager* t8 = static_cast<sNetworkExt*>(t7)->getSessionManager();
            bool t9 = t8->isPartyLeader();
            if (uniqueId == t6) {
                sQuestManagerExt* t11 = sQuestManagerExt::getInstance();
                cPRTManager* t12 = t11->getPRTMgr();
                if (t9) {
                    sQuestManagerExt* t14 = sQuestManagerExt::getInstance();
                    cPRTManager* t15 = t14->getPRTMgr();
                    u32 t17 = t15->mReadyStatus;
                    if (t17 == 1) {
                        reqSysSelectDialog(136u, 2u);
                        mRno = 14;
                    } else {
                        sQuestManagerExt* t34 = sQuestManagerExt::getInstance();
                        cPRTManager* t35 = t34->getPRTMgr();
                        bool t37 = t35->mIsReady;
                        if (t37) {
                            reqSysSelectDialog(132u, 1u);
                            mRno = 13;
                        } else {
                            reqSysSelectDialog(131u, 2u);
                            mRno = 12;
                        }
                    }
                } else {
                    bool t22 = t12->mIsReady;
                    if (t22) {
                        reqSysSelectDialog(128u, 1u);
                        mRno = 17;
                    } else {
                        reqSysSelectDialog(127u, 1u);
                        mRno = 16;
                    }
                }
            } else {
                if (t9) {
                    reqSysSelectDialog(134u, 1u);
                    mRno = 11;
                } else {
                    reqText(0u, 135u, 0u);
                    sGame* t26 = sGame::getInstance();
                    cTalkMsgData* t27 = t26->getExmineMsgData();
                    if (t27->getDispGrpType() == 0) {
                        mMesType = 1;
                        uGUIBase* t29 = mpGUISingleton;
                        if (t29 != nullptr) {
                            sGUI* t30 = sGUI::getInstance();
                            uGUIBase* t31 = static_cast<sGUIExt*>(t30)->mpSingletonMenu;
                            if (t29 == t31) {
                                const MtDTI& t0_ = t29->getDTI();
                                MT_CTSTR v0_1 = uGUISystemMsg::DTI.mName;
                                for (const MtDTI* v0_0 = &t0_;;) {
                                    const MT_CTSTR t32 = v0_0->mName;
                                    if (v0_1 != t32) {
                                        MtDTI* t33 = v0_0->mpParent;
                                        if (t33 != nullptr) {
                                            v0_0 = t33;
                                        } else {
                                            break;
                                        }
                                    } else {
                                        uGUIBase* t44 = mpGUISingleton;
                                        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t44) + 7584) = 1;
                                        break;
                                    }
                                }
                            }
                        }
                        sMain* t45 = sMain::getInstance();
                        f32 t46 = t45->getFps();
                        float t47 = 3.0f;
                        mMesTimer = t46 * t47;
                    }
                    cancelTouch();
                    mRno = 10;
                }
            }
        }
    }
}

void cpOmDoor::cancelTouch() {
    if (mpModel != nullptr) {
        mpModel->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
    }
    mpTouchUnit = nullptr;
}

void cpOmDoor::updateDispKey() {
    // Approximate from the ELF
    if (mpuBaseModel != nullptr) {
        mpuBaseModel->kill();
        mpuBaseModel = nullptr;
        uOmModel* puom = mpModel;
        if (puom != nullptr) {
            cOmControl* pctrl = puom->getOmCtrl();
            if (pctrl != nullptr) {
                if (pctrl->mLot.mKeyNo == 0) {
                    if (mpModel != nullptr) {
                        cOmControl* t0 = mpModel->getOmCtrl();
                        if (t0 != nullptr) {
                            if (t0->mLot.mAreaMasterNo != 0) {
                                if (!mbAreaMaster) {
                                    uBaseModel* t1 = new (16u) uBaseModel;
                                    if ((mpuBaseModel = t1) != nullptr) {
                                        if (mpModel != nullptr) {
                                            cOmControl* t3 = mpModel->getOmCtrl();
                                            if (t3 != nullptr) {
                                                if (t3->mLot.mAreaMasterNo != 0) {
                                                    elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, mbAreaMaster);
                                                } else {
                                                    elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                                                }
                                            } else {
                                                elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                                            }
                                            mpuBaseModel->setParent(static_cast<uCoord*>(puom), -1);
                                            sUnit::getInstance()->addBottom(LINE_14, static_cast<cUnit*>(mpuBaseModel), sUnitExt::GPT_OBJ2);
                                        } else {
                                            elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                                            mpuBaseModel->setParent(static_cast<uCoord*>(puom), -1);
                                            sUnit::getInstance()->addBottom(LINE_14, static_cast<cUnit*>(mpuBaseModel), sUnitExt::GPT_OBJ2);
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    uBaseModel* t1 = new (16u) uBaseModel;
                    if ((mpuBaseModel = t1) != nullptr) {
                        if (mpModel != nullptr) {
                            cOmControl* t3 = mpModel->getOmCtrl();
                            if (t3 != nullptr) {
                                if (t3->mLot.mAreaMasterNo != 0) {
                                    elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, mbAreaMaster);
                                } else {
                                    elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                                }
                            } else {
                                elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                            }
                            mpuBaseModel->setParent(static_cast<uCoord*>(puom), -1);
                            sUnit::getInstance()->addBottom(LINE_14, static_cast<cUnit*>(mpuBaseModel), sUnitExt::GPT_OBJ2);
                        } else {
                            elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                            mpuBaseModel->setParent(static_cast<uCoord*>(puom), -1);
                            sUnit::getInstance()->addBottom(LINE_14, static_cast<cUnit*>(mpuBaseModel), sUnitExt::GPT_OBJ2);
                        }
                    }
                }
            }
        }
    } else {
        uOmModel* puom = mpModel;
        if (puom != nullptr) {
            cOmControl* pctrl = puom->getOmCtrl();
            if (pctrl != nullptr) {
                if (pctrl->mLot.mKeyNo == 0) {
                    if (mpModel != nullptr) {
                        cOmControl* t0 = mpModel->getOmCtrl();
                        if (t0 != nullptr) {
                            if (t0->mLot.mAreaMasterNo != 0) {
                                if (!mbAreaMaster) {
                                    uBaseModel* t1 = new (16u) uBaseModel;
                                    if ((mpuBaseModel = t1) != nullptr) {
                                        if (mpModel != nullptr) {
                                            cOmControl* t3 = mpModel->getOmCtrl();
                                            if (t3 != nullptr) {
                                                if (t3->mLot.mAreaMasterNo != 0) {
                                                    elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, mbAreaMaster);
                                                } else {
                                                    elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                                                }
                                            } else {
                                                elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                                            }
                                            mpuBaseModel->setParent(static_cast<uCoord*>(puom), -1);
                                            sUnit::getInstance()->addBottom(LINE_14, static_cast<cUnit*>(mpuBaseModel), sUnitExt::GPT_OBJ2);
                                        } else {
                                            elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                                            mpuBaseModel->setParent(static_cast<uCoord*>(puom), -1);
                                            sUnit::getInstance()->addBottom(LINE_14, static_cast<cUnit*>(mpuBaseModel), sUnitExt::GPT_OBJ2);
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    uBaseModel* t1 = new (16u) uBaseModel;
                    if ((mpuBaseModel = t1) != nullptr) {
                        if (mpModel != nullptr) {
                            cOmControl* t3 = mpModel->getOmCtrl();
                            if (t3 != nullptr) {
                                if (t3->mLot.mAreaMasterNo != 0) {
                                    elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, mbAreaMaster);
                                } else {
                                    elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                                }
                            } else {
                                elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                            }
                            mpuBaseModel->setParent(static_cast<uCoord*>(puom), -1);
                            sUnit::getInstance()->addBottom(LINE_14, static_cast<cUnit*>(mpuBaseModel), sUnitExt::GPT_OBJ2);
                        } else {
                            elf_v_ZL13setOmKeyModelP10uBaseModelP10cOmControlb(t1, pctrl, true);
                            mpuBaseModel->setParent(static_cast<uCoord*>(puom), -1);
                            sUnit::getInstance()->addBottom(LINE_14, static_cast<cUnit*>(mpuBaseModel), sUnitExt::GPT_OBJ2);
                        }
                    }
                }
            }
        }
    }
}

MtObject* cpOmDoor::MyDTI::newInstance() const {
    return new (16u) cpOmDoor;
}

const MtDTI& cpOmEXM::getDTI() const {
    return cpOmEXM::DTI;
}

void* cpOmEXM::operator new(size_t sz, u32 align) {
    return cpOmEXM::getAllocator()->memAlloc(sz, align, cpOmEXM::DTI.getID());
}

cpOmEXM::cpOmEXM() {
    mRno = 0;
}

cpOmEXM::~cpOmEXM() {
}

void cpOmEXM::move() {
    uOmModel* puom = static_cast<uOmModel*>(getOwner());
    if (puom == nullptr) {
        return;
    }
    if (puom->getOmCtrl() == nullptr) {
        return;
    }
    switch (mRno) {
        case 0:
        {
            mRno = 1;
            break;
        }
        case 1:
        {
            if (sQuestManagerExt::getInstance()->isWaitDivide()) {
                mRno = 2;
            }
            break;
        }
        case 2:
        {
            puom->mOmComp.setEffect(6, puom);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(puom->mOmComp.mpSoundRequest, 6u, reinterpret_cast<uintptr>(puom), puom->getWorldPos(), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            mRno = 3;
            break;
        }
        case 3:
        {
            if (sQuestManagerExt::getInstance()->isFinishDivide()) {
                if (sQuestManagerExt::getInstance()->isSucceededDevide()) {
                    mRno = 4;
                } else {
                    mRno = 5;
                }
            }
            break;
        }
        case 4:
        {
            puom->mOmComp.finishFx(6, puom);
            static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(puom->mOmComp.mpSoundRequest, 6u, reinterpret_cast<const uintptr>(puom), sSoundExt::SE_SEARCH_KEY_ALL);
            puom->mOmComp.setEffect(7, puom);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(puom->mOmComp.mpSoundRequest, 7u, reinterpret_cast<uintptr>(puom), puom->getWorldPos(), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            mRno = 1;
            break;
        }
        case 5:
        {
            puom->mOmComp.finishFx(6, puom);
            static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(puom->mOmComp.mpSoundRequest, 6u, reinterpret_cast<const uintptr>(puom), sSoundExt::SE_SEARCH_KEY_ALL);
            mRno = 1;
            break;
        }
        default:
        {
            break;
        }
    }
}

void cpOmEXM::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

MtObject* cpOmEXM::MyDTI::newInstance() const {
    return new (16u) cpOmEXM;
}

const MtDTI& cpOmElfSW::getDTI() const {
    return cpOmElfSW::DTI;
}

void* cpOmElfSW::operator new(size_t sz, u32 align) {
    return cpOmElfSW::getAllocator()->memAlloc(sz, align, cpOmElfSW::DTI.getID());
}

cpOmElfSW::cpOmElfSW() {
    mRno = 0;
    mRadius = 400.0f;
    if (mpPoint.mRefIdx > -1) {
        mpPoint.mpPtr = nullptr;
    }
    mbOnMyPL = false;
    mPLCount = 0;
}

__attribute__((weak)) void cpOmElfSW::move() {
    DDON_STUB("cpOmElfSW::move")
    /* stub */
}

void cpOmElfSW::updateEfcHandle() {
}

__attribute__((flatten)) MtObject* cpOmElfSW::MyDTI::newInstance() const {
    return new (16u) cpOmElfSW;
}

const MtDTI& cpOmErosionBlock::getDTI() const {
    return cpOmErosionBlock::DTI;
}

void* cpOmErosionBlock::operator new(size_t sz, u32 align) {
    return cpOmErosionBlock::getAllocator()->memAlloc(sz, align, cpOmErosionBlock::DTI.getID());
}

cpOmErosionBlock::cpOmErosionBlock() {
    mRno = 0;
}

cpOmErosionBlock::~cpOmErosionBlock() {
}

__attribute__((weak)) void cpOmErosionBlock::move() {
    DDON_STUB("cpOmErosionBlock::move")
    /* stub */
}

void cpOmErosionBlock::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

MtObject* cpOmErosionBlock::MyDTI::newInstance() const {
    return new (16u) cpOmErosionBlock;
}

const MtDTI& cpOmEventBoard::getDTI() const {
    return cpOmEventBoard::DTI;
}

cpOmEventBoard::~cpOmEventBoard() {
}

void cpOmEventBoard::setup() {
}

void cpOmEventBoard::move() {
}

void cpOmEventBoard::setTouch(uDDOModel* pUnit) {
    if (pUnit != nullptr) {
        if (pUnit->mIsPlayer) {
            if (mpModel != nullptr) {
                if (mpModel->getActMgrPtr() != nullptr) {
                    mpModel->getActMgrPtr()->setAction(2u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                    if (mpTouchUnit == nullptr) {
                        if (pUnit != mpTouchUnit) {
                            mpTouchUnit = pUnit;
                            mpGUISingleton = static_cast<sGUIExt*>(sGUI::mpInstance)->createEventBoard();
                            sQuestManagerExt::getInstance()->notifyTouchEventBoard();
                        }
                    }
                }
            }
        }
    }
}

void cpOmEventBoard::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    mpTouchUnit = nullptr;
}

void cpOmEventBoard::cancelTouch() {
    finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

void cpOmEventBoard::initAction(uOmModel* puom) {
    if (puom == nullptr) {
        return;
    }
    cpComponent* pComp = new (16u) cpActionManager;
    if (pComp != nullptr) {
        pComp->setParent(puom->getRootComponent());
        pComp->setOwner(puom);
        cpActionManager* pActMgr = static_cast<cpActionManager*>(pComp);
        pActMgr->setName("ActMgr0");
        pActMgr->setID(0);
        pActMgr->setActionList(0, ::cpOmEventBoard__ActList, nullptr);
        u32 actno = 1;
        pActMgr->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
        puom->setPartsDisp(false, 11);
    }
}

MtObject* cpOmEventBoard::MyDTI::newInstance() const {
    return new (16u) cpOmEventBoard;
}

const MtDTI& cpOmEventBoard::ActWait::getDTI() const {
    return cpOmEventBoard::ActWait::DTI;
}

void cpOmEventBoard::ActWait::init() {
}

void cpOmEventBoard::ActWait::move() {
}

void cpOmEventBoard::ActWait::final() {
}

MtObject* cpOmEventBoard::ActWait::MyDTI::newInstance() const {
    return new (16u) cpOmEventBoard::ActWait;
}

const MtDTI& cpOmEventBoard::ActTouch::getDTI() const {
    return cpOmEventBoard::ActTouch::DTI;
}

void cpOmEventBoard::ActTouch::init() {
}

__attribute__((weak)) void cpOmEventBoard::ActTouch::move() {
    DDON_STUB("cpOmEventBoard::ActTouch::move")
    /* stub */
}

void cpOmEventBoard::ActTouch::final() {
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (t0->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t1 = t0->mComponentMgr.getRootComponent()->find(cpOmEventBoard::DTI, true, true);
    if (t1 == nullptr) {
        return;
    }
    cpOmEventBoard* pc_eb = static_cast<cpOmEventBoard*>(t1);
    if (pc_eb->mpGUISingleton != nullptr) {
        if (pc_eb->mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    pc_eb->mpGUISingleton = nullptr;
    t0->requestReleaseTouch(pc_eb->mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
}

MtObject* cpOmEventBoard::ActTouch::MyDTI::newInstance() const {
    return new (16u) cpOmEventBoard::ActTouch;
}

const MtDTI& cpOmFall::getDTI() const {
    return cpOmFall::DTI;
}

void* cpOmFall::operator new(size_t sz, u32 align) {
    return cpOmFall::getAllocator()->memAlloc(sz, align, cpOmFall::DTI.getID());
}

cpOmFall::cpOmFall() {
    mRno = 0;
    mRno2 = 0;
    mRadius = 300.0f;
    mbOnMyPL = false;
    mHeight = 800.0f;
    mBreakHeight = 150.0f;
    mSpeed = 30.0f;
    mAcce = 10.0f;
    mbReset = false;
    mDiffuseColorCtr = 0.0f;
    mNowSpeed = 10.0f;
    mNowHeight = 0.0f;
}

cpOmFall::~cpOmFall() {
}

__attribute__((weak)) void cpOmFall::move() {
    DDON_STUB("cpOmFall::move")
    /* stub */
}

void cpOmFall::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeed", &mSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAcce", &mAcce, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBreakHeight", &mBreakHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbReset", &mbReset, 0u, 0u);
}

MtObject* cpOmFall::MyDTI::newInstance() const {
    return new (16u) cpOmFall;
}

const MtDTI& cpOmFeed::getDTI() const {
    return cpOmFeed::DTI;
}

void* cpOmFeed::operator new(size_t sz, u32 align) {
    return cpOmFeed::getAllocator()->memAlloc(sz, align, cpOmFeed::DTI.getID());
}

cpOmFeed::cpOmFeed() {
    mRno = 0;
}

cpOmFeed::~cpOmFeed() {
}

void cpOmFeed::move() {
    if (getOwner() != nullptr) {
        if (static_cast<uOmModel*>(getOwner())->getOmCtrl() != nullptr) {
            switch (mRno - 2u) {
                case 0:
                {
                    mRno = 3;
                    return;
                }
                case 1:
                {
                    reqText(0u, 12u, 0u);
                    mRno = 4;
                    return;
                }
                case 2:
                {
                    if (!mbDialog) {
                        if (mpModel != nullptr) {
                            mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
                            mpTouchUnit = nullptr;
                            mRno = 1;
                            return;
                        } else {
                            mpTouchUnit = nullptr;
                            mRno = 1;
                            return;
                        }
                    } else {
                        if (mpGUISingleton != nullptr) {
                            if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                                const MtDTI& t0 = mpGUISingleton->getDTI();
                                MT_CTSTR v0_1 = uGUISystemMsg::DTI.mName;
                                for (const MtDTI* v0_0 = &t0;;) {
                                    if (v0_1 == v0_0->mName) {
                                        if (mpGUISingleton != nullptr) {
                                            if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                                                if (mpGUISingleton->mResult != uGUIBase::RESULT_EXIT) {
                                                    return;
                                                }
                                                static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                                            }
                                        }
                                        mpGUISingleton = nullptr;
                                        break;
                                    } else {
                                        if (v0_0->mpParent != nullptr) {
                                            v0_0 = v0_0->mpParent;
                                        } else {
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                case 3:
                {
                    mpModel->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
                    mpTouchUnit = nullptr;
                    mRno = 1;
                    return;
                }
                default:
                {
                    return;
                }
            }
        } else {
            return;
        }
    } else {
        return;
    }
    mRno = 5;
}

void cpOmFeed::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

void cpOmFeed::setTouch(uDDOModel* pUnit) {
    if (mpTouchUnit != nullptr) {
        return;
    }
    if (pUnit == mpTouchUnit) {
        return;
    }
    mpTouchUnit = pUnit;
    mRno = 2;
}

void cpOmFeed::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

MtObject* cpOmFeed::MyDTI::newInstance() const {
    return new (16u) cpOmFeed;
}

const MtDTI& cpOmFxBlock::getDTI() const {
    return cpOmFxBlock::DTI;
}

void* cpOmFxBlock::operator new(size_t sz, u32 align) {
    return cpOmFxBlock::getAllocator()->memAlloc(sz, align, cpOmFxBlock::DTI.getID());
}

cpOmFxBlock::cpOmFxBlock() {
    mRno = 0;
}

cpOmFxBlock::~cpOmFxBlock() {
}

__attribute__((weak)) void cpOmFxBlock::move() {
    DDON_STUB("cpOmFxBlock::move")
    /* stub */
}

void cpOmFxBlock::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

MtObject* cpOmFxBlock::MyDTI::newInstance() const {
    return new (16u) cpOmFxBlock;
}

const MtDTI& cpOmGate::getDTI() const {
    return cpOmGate::DTI;
}

void* cpOmGate::operator new(size_t sz, u32 align) {
    return cpOmGate::getAllocator()->memAlloc(sz, align, cpOmGate::DTI.getID());
}

cpOmGate::cpOmGate() {
    mRno = 0;
    mpuLight = nullptr;
}

cpOmGate::~cpOmGate() {
}

void cpOmGate::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpTouchUnit != nullptr) {
        if (!mpTouchUnit->isEnable()) {
            mpTouchUnit = nullptr;
        }
    }
    if (mpGUISingleton != nullptr) {
        if (!mpGUISingleton->isEnable()) {
            mpGUISingleton = nullptr;
        }
    }
    if (mpuLight != nullptr) {
        if (!mpuLight->isEnable()) {
            mpuLight = nullptr;
        }
    }
}

void cpOmGate::kill() {
    if (mpuLight == nullptr) {
        return;
    }
    mpuLight->kill();
    mpuLight = nullptr;
}

__attribute__((weak)) void cpOmGate::move() {
    DDON_STUB("cpOmGate::move")
    /* stub */
}

MtObject* cpOmGate::MyDTI::newInstance() const {
    return new (16u) cpOmGate;
}

const MtDTI& cpOmHakuryuu::getDTI() const {
    return cpOmHakuryuu::DTI;
}

void* cpOmHakuryuu::operator new(size_t sz, u32 align) {
    return cpOmHakuryuu::getAllocator()->memAlloc(sz, align, cpOmHakuryuu::DTI.getID());
}

cpOmHakuryuu::cpOmHakuryuu() {
    mRno = 0;
    mMot = 0xFFFFFFFF;
    mStatus = 0;
}

cpOmHakuryuu::~cpOmHakuryuu() {
}

void cpOmHakuryuu::move() {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    if (puom->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t0 = puom->mComponentMgr.getRootComponent()->find(cpDDMrlMgr::DTI, true, true);
    if (t0 == nullptr) {
        return;
    }
    if (mRno == 1) {
        if (mStatus != 2) {
            if (mStatus == 1) {
                if (!sTalkManager::getInstance()->isWait()) {
                    if (sTalkManager::getInstance()->isNormalTalk()) {
                        mStatus = 2;
                        u32 t1 = pctrl->mLot.mStoneLevel;
                        if (mMot != (t1 + 12u)) {
                            if (mpModel != nullptr) {
                                cpComponent* t7 = mpModel->mComponentMgr.getRootComponent()->find(cpOmMotionSet::DTI, true, true);
                                if (t7 != nullptr) {
                                    mMot = t1 + 12u;
                                    static_cast<cpOmMotionSet*>(t7)->setMotion(7u, t1 + 12u);
                                }
                            }
                        }
                    }
                } else {
                    mStatus = 0;
                    u32 t2 = pctrl->mLot.mStoneLevel;
                    if (mMot != (t2 + 8u)) {
                        if (mpModel != nullptr) {
                            cpComponent* t7 = mpModel->mComponentMgr.getRootComponent()->find(cpOmMotionSet::DTI, true, true);
                            if (t7 != nullptr) {
                                mMot = t2 + 8u;
                                static_cast<cpOmMotionSet*>(t7)->setMotion(7u, t2 + 8u);
                            }
                        }
                    }
                }
            } else {
                if (mStatus == 0) {
                    if (sTalkManager::getInstance()->isTalkNow()) {
                        const uDDOModel* pModel = sTalkManager::getInstance()->getTalkTarget();
                        if (puom == pModel) {
                            mStatus = 1;
                            u32 t3 = pctrl->mLot.mStoneLevel;
                            if (mMot != (t3 + 4u)) {
                                if (mpModel != nullptr) {
                                    cpComponent* t7 = mpModel->mComponentMgr.getRootComponent()->find(cpOmMotionSet::DTI, true, true);
                                    if (t7 != nullptr) {
                                        mMot = t3 + 4u;
                                        static_cast<cpOmMotionSet*>(t7)->setMotion(7u, t3 + 4u);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (sTalkManager::getInstance()->isWait()) {
                mStatus = 0;
                u32 t2 = pctrl->mLot.mStoneLevel;
                if (mMot != (t2 + 8u)) {
                    if (mpModel != nullptr) {
                        cpComponent* t7 = mpModel->mComponentMgr.getRootComponent()->find(cpOmMotionSet::DTI, true, true);
                        if (t7 != nullptr) {
                            mMot = t2 + 8u;
                            static_cast<cpOmMotionSet*>(t7)->setMotion(7u, t2 + 8u);
                        }
                    }
                }
            } else {
                if (!sTalkManager::getInstance()->isNormalTalk()) {
                    mStatus = 1;
                    u32 t4 = pctrl->mLot.mStoneLevel;
                    if (mMot != (t4 + 16u)) {
                        if (mpModel != nullptr) {
                            cpComponent* t7 = mpModel->mComponentMgr.getRootComponent()->find(cpOmMotionSet::DTI, true, true);
                            if (t7 != nullptr) {
                                mMot = t4 + 16u;
                                static_cast<cpOmMotionSet*>(t7)->setMotion(7u, t4 + 16u);
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (mRno == 0) {
            puom->mDrawMode = puom->mDrawMode & 0xFFFFFDF7u;
            mRno = 1;
            mStatus = 0;
            switch (pctrl->mLot.mStoneLevel) {
                case 0:
                {
                    static_cast<cpDDMrlMgr*>(t0)->requestHakuryuStonePhase(0u);
                    if (mpModel != nullptr) {
                        cOmControl* t5 = mpModel->getOmCtrl();
                        if (t5 != nullptr) {
                            u32 t6 = t5->mLot.mStoneLevel;
                            if (t6 != mMot) {
                                if (mpModel != nullptr) {
                                    cpComponent* t7 = mpModel->mComponentMgr.getRootComponent()->find(cpOmMotionSet::DTI, true, true);
                                    if (t7 != nullptr) {
                                        mMot = t6;
                                        static_cast<cpOmMotionSet*>(t7)->setMotion(7u, t6);
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                case 1:
                {
                    static_cast<cpDDMrlMgr*>(t0)->requestHakuryuStonePhase(1u);
                    if (mpModel != nullptr) {
                        cOmControl* t5 = mpModel->getOmCtrl();
                        if (t5 != nullptr) {
                            u32 t6 = t5->mLot.mStoneLevel;
                            if (t6 != mMot) {
                                if (mpModel != nullptr) {
                                    cpComponent* t7 = mpModel->mComponentMgr.getRootComponent()->find(cpOmMotionSet::DTI, true, true);
                                    if (t7 != nullptr) {
                                        mMot = t6;
                                        static_cast<cpOmMotionSet*>(t7)->setMotion(7u, t6);
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                case 2:
                {
                    static_cast<cpDDMrlMgr*>(t0)->requestHakuryuStonePhase(2u);
                    if (mpModel != nullptr) {
                        cOmControl* t5 = mpModel->getOmCtrl();
                        if (t5 != nullptr) {
                            u32 t6 = t5->mLot.mStoneLevel;
                            if (t6 != mMot) {
                                if (mpModel != nullptr) {
                                    cpComponent* t7 = mpModel->mComponentMgr.getRootComponent()->find(cpOmMotionSet::DTI, true, true);
                                    if (t7 != nullptr) {
                                        mMot = t6;
                                        static_cast<cpOmMotionSet*>(t7)->setMotion(7u, t6);
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                case 3:
                {
                    static_cast<cpDDMrlMgr*>(t0)->requestHakuryuStonePhase(3u);
                    pctrl->setActiveAllSbcParts(false);
                    if (mpModel != nullptr) {
                        cOmControl* t5 = mpModel->getOmCtrl();
                        if (t5 != nullptr) {
                            u32 t6 = t5->mLot.mStoneLevel;
                            if (t6 != mMot) {
                                if (mpModel != nullptr) {
                                    cpComponent* t7 = mpModel->mComponentMgr.getRootComponent()->find(cpOmMotionSet::DTI, true, true);
                                    if (t7 != nullptr) {
                                        mMot = t6;
                                        static_cast<cpOmMotionSet*>(t7)->setMotion(7u, t6);
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                default:
                {
                    if (mpModel != nullptr) {
                        cOmControl* t5 = mpModel->getOmCtrl();
                        if (t5 != nullptr) {
                            u32 t6 = t5->mLot.mStoneLevel;
                            if (t6 != mMot) {
                                if (mpModel != nullptr) {
                                    cpComponent* t7 = mpModel->mComponentMgr.getRootComponent()->find(cpOmMotionSet::DTI, true, true);
                                    if (t7 != nullptr) {
                                        mMot = t6;
                                        static_cast<cpOmMotionSet*>(t7)->setMotion(7u, t6);
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
}

void cpOmHakuryuu::createProperty(MtPropertyList& s) {
}

MtObject* cpOmHakuryuu::MyDTI::newInstance() const {
    return new (16u) cpOmHakuryuu;
}

const MtDTI& cpOmHeal::getDTI() const {
    return cpOmHeal::DTI;
}

void* cpOmHeal::operator new(size_t sz, u32 align) {
    return cpOmHeal::getAllocator()->memAlloc(sz, align, cpOmHeal::DTI.getID());
}

cpOmHeal::cpOmHeal() {
    mRno = 0;
    if (mpPoint.mRefIdx > -1) {
        mpPoint.mpPtr = nullptr;
    }
    mbDone = false;
}

__attribute__((weak)) void cpOmHeal::move() {
    DDON_STUB("cpOmHeal::move")
    /* stub */
}

void cpOmHeal::setTouch(uDDOModel* pUnit) {
}

void cpOmHeal::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
}

void cpOmHeal::cancelTouch() {
}

__attribute__((flatten)) MtObject* cpOmHeal::MyDTI::newInstance() const {
    return new (16u) cpOmHeal;
}

const MtDTI& cpOmJukeBox::getDTI() const {
    return cpOmJukeBox::DTI;
}

void* cpOmJukeBox::operator new(size_t sz, u32 align) {
    return cpOmJukeBox::getAllocator()->memAlloc(sz, align, cpOmJukeBox::DTI.getID());
}

cpOmJukeBox::cpOmJukeBox() {
    mRno = 0;
}

void cpOmJukeBox::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    sSoundManager::getInstance()->endJukeBox();
}

__attribute__((weak)) void cpOmJukeBox::move() {
    DDON_STUB("cpOmJukeBox::move")
    /* stub */
}

void cpOmJukeBox::setTouch(uDDOModel* pUnit) {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr || pUnit == nullptr) {
        return;
    }
    if (!isCanTouch(pUnit)) {
        return;
    }
    if (mpTouchUnit != nullptr || mpTouchUnit == pUnit) {
        mRno = RNO_END;
        return;
    }
    mpTouchUnit = pUnit;
    mRno = RNO_GUI_SETUP;
}

void cpOmJukeBox::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpModel == nullptr) {
        return;
    }
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mRno = 1;
}

MtObject* cpOmJukeBox::MyDTI::newInstance() const {
    return new (16u) cpOmJukeBox;
}

const MtDTI& cpOmKeep::getDTI() const {
    return cpOmKeep::DTI;
}

void* cpOmKeep::operator new(size_t sz, u32 align) {
    return cpOmKeep::getAllocator()->memAlloc(sz, align, cpOmKeep::DTI.getID());
}

cpOmKeep::cpOmKeep() {
    mbMenu = false;
}

cpOmKeep::~cpOmKeep() {
}

void cpOmKeep::move() {
    if (mpModel != nullptr) {
        cOmControl* t0 = mpModel->getOmCtrl();
        if (t0 != nullptr) {
            setLinkNavExt(mbLinkNav, false, false);
            if (t0->mLot.mAreaMasterNo != 0) {
                mbAreaMaster = sQuestManagerExt::getInstance()->isAreaRelease(static_cast<unsigned short>(t0->mLot.mAreaMasterNo));
            }
        }
        if (mbMenu) {
            if (sMenu::getInstance()->mMenuBaggageMenu.moveBaggageMenu() == nMenu::MENU_RET_EXIT) {
                mpModel->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
            }
        }
    } else {
        if (mbMenu) {
            if (sMenu::getInstance()->mMenuBaggageMenu.moveBaggageMenu() == nMenu::MENU_RET_EXIT) {
                mpModel->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
            }
        }
    }
}

void cpOmKeep::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

void cpOmKeep::setTouch(uDDOModel* pUnit) {
    if (mpModel != nullptr) {
        if (mpModel->getOmCtrl() != nullptr) {
            if (sItemManager::getInstance()->isUseBaggageStorage()) {
                if (pUnit != nullptr) {
                    if (pUnit->mIsPlayer) {
                        if (mpTouchUnit == nullptr) {
                            if (pUnit != mpTouchUnit) {
                                if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPlayEntry(-1)) {
                                    mpTouchUnit = pUnit;
                                    if (sItemManager::getInstance()->isUseBaggageStorage()) {
                                        sGame::getInstance()->mDisableActionPlayer = true;
                                    }
                                    mbMenu = true;
                                    sMenu::getInstance()->mMenuBaggageMenu.initBaggageMenu();
                                    mpModel->setMotion(2u, 10.0f, 0.0f, 1.0f, 0u);
                                } else {
                                    mpModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                }
                            }
                        }
                    }
                }
            } else {
                sGUI* t0 = sGUI::getInstance();
                static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 454u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                mpModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
            }
        }
    }
}

void cpOmKeep::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    mbMenu = false;
    if (mpTouchUnit != nullptr) {
        mpModel->setMotion(3u, 10.0f, 0.0f, 1.0f, 0u);
    }
    mpTouchUnit = nullptr;
    sGame::getInstance()->mDisableActionPlayer = false;
}

void cpOmKeep::cancelTouch() {
    finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

MtObject* cpOmKeep::MyDTI::newInstance() const {
    return new (16u) cpOmKeep;
}

cpOmLadderEx::~cpOmLadderEx() {
    if (mprModel[0] != nullptr) {
        mprModel[0]->cResource::release();
        mprModel[0] = nullptr;
    }
    if (mprModel[1] != nullptr) {
        mprModel[1]->cResource::release();
        mprModel[1] = nullptr;
    }
    if (mprModel[2] != nullptr) {
        mprModel[2]->cResource::release();
        mprModel[2] = nullptr;
    }
    for (unsigned int i0_3 = 0; i0_3 != 24; i0_3 = i0_3 + 1u) {
        if (mpuModel[i0_3] != nullptr) {
            delete mpuModel[i0_3];
            mpuModel[i0_3] = nullptr;
        }
    }
}

const MtDTI& cpOmLadder::getDTI() const {
    return cpOmLadder::DTI;
}

void* cpOmLadder::operator new(size_t sz, u32 align) {
    return cpOmLadder::getAllocator()->memAlloc(sz, align, cpOmLadder::DTI.getID());
}

cpOmLadder::cpOmLadder() {
    mpuOm = nullptr;
    mbSetup = false;
    mHeight = 5;
    mpHitNode[2] = nullptr;
    mpHitNode[1] = nullptr;
    mpHitNode[0] = nullptr;
}

cpOmLadder::~cpOmLadder() {
}

void cpOmLadder::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpuOm == nullptr) {
        return;
    }
    if (mpuOm->isEnable()) {
        return;
    }
    mpuOm = nullptr;
}

void cpOmLadder::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpuOm = static_cast<uOmModel*>(pOwner);
}

void cpOmLadder::setup() {
    if (mpuOm == nullptr) {
        return;
    }
    if (mpuOm->getOmCtrl() == nullptr) {
        return;
    }
    if (mpuOm->getOmParam() == nullptr) {
        return;
    }
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent != nullptr) {
        pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpOmLadder::compMoveAfter, "");
    }
    if (mpuOm->mOmComp.mpOmControl != nullptr) {
        mHeight = mpuOm->mOmComp.mpOmControl->mLot.mHeight;
    }
    setupModelUnit();
    mbSetup = true;
}

void cpOmLadder::move() {
}

void cpOmLadder::kill() {
}

void cpOmLadder::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "再設定", static_cast<MT_MFUNC>(&::cpOmLadder::setupModelUnit), 10u);
}

void cpOmLadder::compMoveAfter() {
}

__attribute__((weak)) void cpOmLadder::setupModelUnit() {
    DDON_STUB("cpOmLadder::setupModelUnit")
    /* stub */
}

MtObject* cpOmLadder::MyDTI::newInstance() const {
    return new (16u) cpOmLadder;
}

const MtDTI& cpOmLadderEx::getDTI() const {
    return cpOmLadderEx::DTI;
}

void* cpOmLadderEx::operator new(size_t sz, u32 align) {
    return cpOmLadderEx::getAllocator()->memAlloc(sz, align, cpOmLadderEx::DTI.getID());
}

cpOmLadderEx::cpOmLadderEx() {
    mpuOm = nullptr;
    mprModel[0] = nullptr;
    mprModel[1] = nullptr;
    mprModel[2] = nullptr;
    mpuModel[0] = nullptr;
    mpuModel[1] = nullptr;
    mpuModel[2] = nullptr;
    mpuModel[3] = nullptr;
    mpuModel[4] = nullptr;
    mpuModel[5] = nullptr;
    mpuModel[6] = nullptr;
    mpuModel[7] = nullptr;
    mpuModel[8] = nullptr;
    mpuModel[9] = nullptr;
    mpuModel[10] = nullptr;
    mpuModel[11] = nullptr;
    mpuModel[12] = nullptr;
    mpuModel[13] = nullptr;
    mpuModel[14] = nullptr;
    mpuModel[15] = nullptr;
    mpuModel[16] = nullptr;
    mpuModel[17] = nullptr;
    mpuModel[18] = nullptr;
    mpuModel[19] = nullptr;
    mpuModel[20] = nullptr;
    mpuModel[21] = nullptr;
    mpuModel[22] = nullptr;
    mpuModel[23] = nullptr;
}

void cpOmLadderEx::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpuOm == nullptr) {
        return;
    }
    if (mpuOm->isEnable()) {
        return;
    }
    mpuOm = nullptr;
}

void cpOmLadderEx::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpuOm = static_cast<uOmModel*>(pOwner);
}

__attribute__((weak)) void cpOmLadderEx::setup() {
    DDON_STUB("cpOmLadderEx::setup")
    /* stub */
}

void cpOmLadderEx::move() {
    if (!mbSetup) {
        return;
    }
    if (mpuOm == nullptr) {
        return;
    }
    for (u32 i = 0; i < 24; ++i) {
        MtVector3 pos = mpuOm->mPos;
        pos.y += mOfsY[i];
        mpuModel[i]->setPos(pos);
        mpuModel[i]->setQuat(mpuOm->mQuat);
        mpuModel[i]->move();
    }
}

void cpOmLadderEx::kill() {
    if (mprModel[0] != nullptr) {
        mprModel[0]->cResource::release();
        mprModel[0] = nullptr;
    }
    if (mprModel[1] != nullptr) {
        mprModel[1]->cResource::release();
        mprModel[1] = nullptr;
    }
    if (mprModel[2] != nullptr) {
        mprModel[2]->cResource::release();
        mprModel[2] = nullptr;
    }
    for (unsigned int i0_3 = 0; i0_3 != 24; i0_3 = i0_3 + 1u) {
        if (mpuModel[i0_3] != nullptr) {
            delete mpuModel[i0_3];
            mpuModel[i0_3] = nullptr;
        }
    }
}

void cpOmLadderEx::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "再設定", static_cast<MT_MFUNC>(&::cpOmLadderEx::setupModelUnit), 10u);
}

__attribute__((weak)) void cpOmLadderEx::setupModelUnit() {
    DDON_STUB("cpOmLadderEx::setupModelUnit")
    /* stub */
}

void cpOmLadderEx::draw(cDraw* pDraw) {
    if (mbSetup) {
        for (u32 i = 0; i < 24; i++) {
            mpuModel[i]->draw(pDraw);
        }
    }
}

MtObject* cpOmLadderEx::MyDTI::newInstance() const {
    return new (16u) cpOmLadderEx;
}

const MtDTI& cpOmLever::getDTI() const {
    return cpOmLever::DTI;
}

void* cpOmLever::operator new(size_t sz, u32 align) {
    return cpOmLever::getAllocator()->memAlloc(sz, align, cpOmLever::DTI.getID());
}

cpOmLever::cpOmLever() {
    mbPull = false;
}

cpOmLever::~cpOmLever() {
}

void cpOmLever::move() {
}

void cpOmLever::setTouch(uDDOModel* pUnit) {
    if (pUnit != nullptr) {
        if (pUnit->mIsPlayer) {
            uOmModel* t0 = mpModel;
            if (t0 != nullptr) {
                if (t0->getActMgrPtr() != nullptr) {
                    if (t0->mOmComp.mpOmControl != nullptr) {
                        if (t0->mOmComp.mpOmControl->mLot.mbReqLever) {
                            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
                            if (t1 != nullptr) {
                                u32 index = 0;
                                if (t1->searchItem(1069u, &index)) {
                                    if (t1->getItemParam(index) != nullptr) {
                                        t0->mPartsDisp[0] = t0->mPartsDisp[0] | 2048u;
                                        t0->getActMgrPtr()->setAction(2u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                                        if (mpTouchUnit == nullptr) {
                                            if (pUnit != mpTouchUnit) {
                                                mpTouchUnit = pUnit;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            t0->getActMgrPtr()->setAction(2u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                            if (mpTouchUnit == nullptr) {
                                if (pUnit != mpTouchUnit) {
                                    mpTouchUnit = pUnit;
                                }
                            }
                        }
                    } else {
                        t0->getActMgrPtr()->setAction(2u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                        if (mpTouchUnit == nullptr) {
                            if (pUnit != mpTouchUnit) {
                                mpTouchUnit = pUnit;
                            }
                        }
                    }
                }
            }
        }
    }
}

void cpOmLever::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpModel == nullptr) {
        return;
    }
    mpTouchUnit = nullptr;
}

void cpOmLever::cancelTouch() {
    finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

void cpOmLever::initAction(uOmModel* puom) {
    if (puom == nullptr) {
        return;
    }
    cpComponent* pComp = new (16u) cpActionManager;
    if (pComp != nullptr) {
        pComp->setParent(puom->getRootComponent());
        pComp->setOwner(puom);
        cpActionManager* pActMgr = static_cast<cpActionManager*>(pComp);
        pActMgr->setName("ActMgr0");
        pActMgr->setID(0);
        pActMgr->setActionList(0, ::cpOmLever__ActList, nullptr);
        u32 actno = 1;
        pActMgr->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    puom->setPartsDispAll(false);
    if (puom->mOmComp.mpOmControl != nullptr && puom->mOmComp.mpOmControl->mLot.mbReqLever) {
        puom->setPartsDisp(true, 0);
    } else {
        puom->setPartsDisp(true, 0);
        puom->setPartsDisp(true, 11);
    }
}

MtObject* cpOmLever::MyDTI::newInstance() const {
    return new (16u) cpOmLever;
}

const MtDTI& cpOmLever::ActWait::getDTI() const {
    return cpOmLever::ActWait::DTI;
}

void cpOmLever::ActWait::init() {
}

void cpOmLever::ActWait::move() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (puom == nullptr) {
        return;
    }
    cpActionManager* pc_act = puom->getActMgrPtr();
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl != nullptr && pctrl->isReceive()) {
        cpOmLever* pc_rim = puom->getComponent<cpOmLever>();
        if (pc_rim != nullptr && !pc_rim->mbPull) {
            if (pctrl->mPacket.getRno() == ACT_PULL) {
                u32 actno = ACT_PULL;
                pc_act->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            }
            if (pctrl->mPacket.getRno() == ACT_PULLED) {
                u32 actno = ACT_PULLED;
                pc_act->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
}

void cpOmLever::ActWait::final() {
}

MtObject* cpOmLever::ActWait::MyDTI::newInstance() const {
    return new (16u) cpOmLever::ActWait;
}

const MtDTI& cpOmLever::ActTouch::getDTI() const {
    return cpOmLever::ActTouch::DTI;
}

void cpOmLever::ActTouch::init() {
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (static_cast<uOmModel*>(t0)->getOmCtrl() == nullptr) {
        return;
    }
    if (t0->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t1 = t0->mComponentMgr.getRootComponent()->find(cpOmLever::DTI, true, true);
    if (t1 == nullptr) {
        return;
    }
    cpOmLever* pc = static_cast<cpOmLever*>(t1);
    uDDOModel* t2 = pc->mpTouchUnit;
    if (t2 == nullptr) {
        return;
    }
    pc->mbLoopAct = false;
    u32 t3 = t2->getActMgrPtr()->getActionNo();
    if ((t3 - 196u) > 30u) {
        if (t3 > 10u) {
            if (t3 == 74) {
                cpActionRequest* t4 = t2->getActionRequestPtr();
                t4->mTouchAction = 216;
                t4->mTouchActionReq = 216;
            }
        } else {
            cpActionRequest* t4 = t2->getActionRequestPtr();
            t4->mTouchAction = 216;
            t4->mTouchActionReq = 216;
        }
    } else {
        cpActionRequest* t4 = t2->getActionRequestPtr();
        t4->mTouchAction = 216;
        t4->mTouchActionReq = 216;
    }
}

void cpOmLever::ActTouch::move() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (puom == nullptr) {
        return;
    }
    cpActionManager* pc_act = puom->getActMgrPtr();
    if (pc_act == nullptr) {
        return;
    }
    cpOmLever* pc = puom->getComponent<cpOmLever>();
    if (pc == nullptr) {
        return;
    }
    uHuman* puh = static_cast<uHuman*>(pc->mpTouchUnit);
    if (puh == nullptr) {
        return;
    }
    if (puh->getIsOmTiming()) {
        pc_act->setAction(ACT_PULL, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
        cOmControl* pctrl = puom->getOmCtrl();
        if (pctrl != nullptr) {
            InsValue pack;
            stInsValue::Data data;
            data.mRno = ACT_PULL;
            if (pc->mpTouchUnit != nullptr) {
                data.mMemberIndex = pc->mpTouchUnit->getContextInterface().getMemberIndex();
            }
            pack.setU32(data.mU32);
            pctrl->sendPacket(pack);
        }
    }
}

void cpOmLever::ActTouch::final() {
}

MtObject* cpOmLever::ActTouch::MyDTI::newInstance() const {
    return new (16u) cpOmLever::ActTouch;
}

const MtDTI& cpOmLever::ActPull::getDTI() const {
    return cpOmLever::ActPull::DTI;
}

__attribute__((weak)) void cpOmLever::ActPull::init() {
    DDON_STUB("cpOmLever::ActPull::init")
    /* stub */
}

void cpOmLever::ActPull::move() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (puom == nullptr) {
        return;
    }
    if (puom->getActMgrPtr() == nullptr) {
        return;
    }
    if (!puom->isMotionEnd(static_cast<MOT_TYPE>(0))) {
        return;
    }
    cpActionManager* pc_act = puom->getActMgrPtr();
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl != nullptr) {
        InsValue pack;
        stInsValue::Data data;
        data.mRno = 4;
        pack.setU32(data.mU32);
        pctrl->sendPacket(pack);
    }
    u32 actno = 4;
    pc_act->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
}

void cpOmLever::ActPull::final() {
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (t0->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t1 = t0->mComponentMgr.getRootComponent()->find(cpOmLever::DTI, true, true);
    if (t1 == nullptr) {
        return;
    }
    cpOmLever* pc_rim = static_cast<cpOmLever*>(t1);
    t0->requestReleaseTouch(pc_rim->mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
    pc_rim->mbPull = true;
    uOmModel* puom = static_cast<uOmModel*>(t0);
    static_cast<aStage*>(sArea::getInstance()->mpArea[2])->addFSMCamEvFromName(static_cast<u32>(sGame::getInstance()->getStageNo()), puom->mOmComp.mpOmControl->mLot.mLeverCamEvNo);
}

MtObject* cpOmLever::ActPull::MyDTI::newInstance() const {
    return new (16u) cpOmLever::ActPull;
}

const MtDTI& cpOmLever::ActPulled::getDTI() const {
    return cpOmLever::ActPulled::DTI;
}

void cpOmLever::ActPulled::init() {
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mComponentMgr.getRootComponent() != nullptr) {
        cpOmBlink* p_blink = static_cast<cpOmBlink*>(t0->mComponentMgr.getRootComponent()->find(cpOmBlink::DTI, true, true));
        if (p_blink != nullptr) {
            p_blink->setBlinkOff();
        }
    }
    uOmModel* puom = static_cast<uOmModel*>(t0);
    puom->mOmComp.eraseObjCollision(puom);
    t0->setMotion(1u, 0.0f, 0.0f, 1.0f, 0u);
    if (puom->mOmComp.mpOmControl == nullptr) {
        return;
    }
    puom->mOmComp.mpOmControl->setCtrlState(1u);
}

void cpOmLever::ActPulled::move() {
}

void cpOmLever::ActPulled::final() {
}

MtObject* cpOmLever::ActPulled::MyDTI::newInstance() const {
    return new (16u) cpOmLever::ActPulled;
}

const MtDTI& cpOmMapErase::getDTI() const {
    return cpOmMapErase::DTI;
}

void* cpOmMapErase::operator new(size_t sz, u32 align) {
    return cpOmMapErase::getAllocator()->memAlloc(sz, align, cpOmMapErase::DTI.getID());
}

cpOmMapErase::cpOmMapErase() {
    mRno = 0;
    mbDone = false;
}

cpOmMapErase::~cpOmMapErase() {
}

void cpOmMapErase::move() {
    if (mpModel == nullptr) {
        return;
    }
    if (getOwner() == nullptr) {
        return;
    }
    static_cast<uOmModel*>(getOwner())->getOmCtrl();
}

MtObject* cpOmMapErase::MyDTI::newInstance() const {
    return new (16u) cpOmMapErase;
}

const MtDTI& cpOmMelgoda::getDTI() const {
    return cpOmMelgoda::DTI;
}

void* cpOmMelgoda::operator new(size_t sz, u32 align) {
    return cpOmMelgoda::getAllocator()->memAlloc(sz, align, cpOmMelgoda::DTI.getID());
}

cpOmMelgoda::cpOmMelgoda() {
    mRno = 0;
    mCenter.x = MtVector3::Zero.x;
    mCenter.y = MtVector3::Zero.y;
    mCenter.z = MtVector3::Zero.z;
    mCenter.pad_ = 0.0f;
    mMin = -120.0f;
    mMax = 120.0f;
    mSpeed = 0.5f;
    mTimer = nDDOMath::random(0.1f, 360.0f);
}

cpOmMelgoda::~cpOmMelgoda() {
}

void cpOmMelgoda::move() {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    switch (mRno) {
    case 0:
        mRno = 1;
        mMin = -120.0f;
        mMax = 120.0f;
        mSpeed = 0.5f;
        mTimer = nDDOMath::random(0.1f, 360.0f);
        mCenter = puom->mPos;
        break;
    case 1: {
        MtVector3 pos = mCenter;
        f32 speed = mSpeed;
        mTimer += speed * sMain::getInstance()->mDeltaTime;
        if (mTimer > 360.0f) {
            mTimer -= 360.0f;
        }
        f32 amp = (mMax - mMin) * 0.5f;
        f32 ofsy = sinf(mTimer * 0.0174532942f) * amp + (mMin + amp);
        if (ofsy > mMax) {
            ofsy = mMax;
        }
        if (ofsy < mMin) {
            ofsy = mMin;
        }
        pos.y += ofsy;
        puom->setPos(pos);
        break;
    }
    }
}

MtObject* cpOmMelgoda::MyDTI::newInstance() const {
    return new (16u) cpOmMelgoda;
}

const MtDTI& cpOmMotionSet::getDTI() const {
    return cpOmMotionSet::DTI;
}

void* cpOmMotionSet::operator new(size_t sz, u32 align) {
    return cpOmMotionSet::getAllocator()->memAlloc(sz, align, cpOmMotionSet::DTI.getID());
}

cpOmMotionSet::cpOmMotionSet() {
    mIsActive = false;
    mMotCategory = 0;
    mMotNo = 0;
    mMotIndex = 0;
    mMotTimer = 0.0f;
}

cpOmMotionSet::~cpOmMotionSet() {
}

__attribute__((weak)) void cpOmMotionSet::move() {
    DDON_STUB("cpOmMotionSet::move")
    /* stub */
}

__attribute__((weak)) void cpOmMotionSet::setMotion(u32 category, u32 no) {
    DDON_STUB("cpOmMotionSet::setMotion")
    /* stub */
}

MtObject* cpOmMotionSet::MyDTI::newInstance() const {
    return new (16u) cpOmMotionSet;
}

const MtDTI& cpOmMoveFloor::getDTI() const {
    return cpOmMoveFloor::DTI;
}

void* cpOmMoveFloor::operator new(size_t sz, u32 align) {
    return cpOmMoveFloor::getAllocator()->memAlloc(sz, align, cpOmMoveFloor::DTI.getID());
}

cpOmMoveFloor::cpOmMoveFloor() {
    mRno = 0;
}

cpOmMoveFloor::~cpOmMoveFloor() {
}

void cpOmMoveFloor::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

void cpOmMoveFloor::move() {
    cpOmBase::move();
    uOmModel* puom = static_cast<uOmModel*>(getOwner());
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    const cOmParam* pparam = puom->getOmParam();
    if (pparam == nullptr) {
        return;
    }
    switch (mRno) {
        case RNO_SETUP:
            puom->setMotion(2, 0.0f, 0.0f, 1.0f, 16);
            mRno = RNO_WAIT;
            break;
        case RNO_WAIT:
            if (pctrl->isReceive()) {
                if (pctrl->mPacket.getRno() == RNO_MOVE) {
                    mRno = RNO_MOVE;
                }
                if (pctrl->mPacket.getRno() == RNO_MOVED) {
                    mRno = RNO_MOVED;
                }
                if (pctrl->mPacket.getRno() == RNO_MOVE2) {
                    mRno = RNO_MOVE2;
                }
                if (pctrl->mPacket.getRno() == RNO_MOVED2) {
                    mRno = RNO_MOVED2;
                }
                if (pctrl->mPacket.getRno() == RNO_END) {
                    mRno = RNO_END;
                }
                if (pctrl->mPacket.getRno() != RNO_WAIT) {
                    break;
                }
            }
            if (sOmManager::getInstance()->mbMoveFloor[0]) {
                setRno(RNO_MOVE);
            }
            break;
        case RNO_MOVE:
            puom->setMotion(0, 0.0f, 0.0f, 1.0f, 0);
            mRno = RNO_MOVE_WAIT;
            break;
        case RNO_MOVE_WAIT:
            if (puom->getMotion(MOT_BASE)->isMotionEnd()) {
                setRno(RNO_MOVED);
                mRno = RNO_MOVED;
            }
            break;
        case RNO_MOVED: {
            f32 fmax = puom->getMotion(MOT_BASE)->getFrameMax();
            puom->getMotion(MOT_BASE)->setFrame(fmax);
            mRno = RNO_MOVED_WAIT;
            break;
        }
        case RNO_MOVED_WAIT:
        case RNO_WAIT2:
            if (pctrl->isReceive()) {
                if (pctrl->mPacket.getRno() == RNO_MOVE2) {
                    mRno = RNO_MOVE2;
                }
                if (pctrl->mPacket.getRno() == RNO_MOVED2) {
                    mRno = RNO_MOVED2;
                }
                if (pctrl->mPacket.getRno() == RNO_END) {
                    mRno = RNO_END;
                }
                if (pctrl->mPacket.getRno() != RNO_MOVED) {
                    break;
                }
            }
            if (sOmManager::getInstance()->mbMoveFloor[1]) {
                setRno(RNO_MOVE2);
            }
            break;
        case RNO_MOVE2: {
            puom->setMotion(0, 0.0f, 0.0f, 1.0f, 0);
            f32 fmax = puom->getMotion(MOT_BASE)->getFrameMax();
            puom->getMotion(MOT_BASE)->setFrame(fmax);
            puom->setMotion(1, 0.0f, 0.0f, 1.0f, 0);
            mRno = RNO_MOVE_WAIT2;
            break;
        }
        case RNO_MOVE_WAIT2:
            if (puom->getMotion(MOT_BASE)->isMotionEnd()) {
                setRno(RNO_MOVED2);
                mRno = RNO_MOVED2;
            }
            break;
        case RNO_MOVED2: {
            cpEffectProvider* pepv = static_cast<cpEffectProvider*>(puom->getRootComponent()->find(cpEffectProvider::DTI, true, true));
            if (pepv != nullptr) {
                pepv->releaseResource(cpEffectProvider::EPV_TYPE_COMMON);
            }
            puom->setMotion(0, 0.0f, 50000.0f, 1.0f, 0);
            puom->setMotion(1, 0.0f, 50000.0f, 1.0f, 0);
            mRno = RNO_MOVED_WAIT2;
            break;
        }
        case RNO_MOVED_WAIT2:
            if (sOmManager::getInstance()->mbMoveFloorReset) {
                rEffectProvider* pre = static_cast<rEffectProvider*>(sArchiveManager::getInstance()->createRes(pparam->mrEffectProvider.getResId(), sArchiveManager::ARC_LOAD_MODE_ONCE, false));
                cpEffectProvider* pepv = static_cast<cpEffectProvider*>(puom->getRootComponent()->find(cpEffectProvider::DTI, true, true));
                if (pepv != nullptr) {
                    pepv->setResource(pre, cpEffectProvider::EPV_TYPE_COMMON);
                    if (pre != nullptr) {
                        pre->release();
                    }
                }
                setRno(RNO_WAIT);
                mRno = RNO_RESET_WAIT;
                puom->setMotion(2, 0.0f, 0.0f, 1.0f, 16);
            }
            break;
        case RNO_RESET_WAIT:
            if (pctrl->isReceive()) {
                if (pctrl->mPacket.getRno() == RNO_WAIT) {
                    mRno = RNO_WAIT;
                }
            }
            break;
    }
}

MtObject* cpOmMoveFloor::MyDTI::newInstance() const {
    return new (16u) cpOmMoveFloor;
}

const MtDTI& cpOmMoveWall::getDTI() const {
    return cpOmMoveWall::DTI;
}

void* cpOmMoveWall::operator new(size_t sz, u32 align) {
    return cpOmMoveWall::getAllocator()->memAlloc(sz, align, cpOmMoveWall::DTI.getID());
}

cpOmMoveWall::cpOmMoveWall() {
    mRno = 0;
}

cpOmMoveWall::~cpOmMoveWall() {
}

void cpOmMoveWall::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

__attribute__((weak)) void cpOmMoveWall::move() {
    DDON_STUB("cpOmMoveWall::move")
    /* stub */
}

MtObject* cpOmMoveWall::MyDTI::newInstance() const {
    return new (16u) cpOmMoveWall;
}

const MtDTI& cpOmNav::getDTI() const {
    return cpOmNav::DTI;
}

void* cpOmNav::operator new(size_t sz, u32 align) {
    return cpOmNav::getAllocator()->memAlloc(sz, align, cpOmNav::DTI.getID());
}

cpOmNav::cpOmNav() {
    mRno = 0;
}

cpOmNav::~cpOmNav() {
}

void cpOmNav::move() {
    if (mpModel != nullptr) {
        cOmControl* t0 = mpModel->getOmCtrl();
        if (t0 != nullptr) {
            setLinkNavExt(mbLinkNav, false, false);
            if (t0->mLot.mAreaMasterNo != 0) {
                mbAreaMaster = sQuestManagerExt::getInstance()->isAreaRelease(static_cast<unsigned short>(t0->mLot.mAreaMasterNo));
            }
        }
        if (mRno == 0) {
            mRno = 1;
            setLinkNavExt(false, false, false);
        }
    } else {
        if (mRno == 0) {
            mRno = 1;
            setLinkNavExt(false, false, false);
        }
    }
}

MtObject* cpOmNav::MyDTI::newInstance() const {
    return new (16u) cpOmNav;
}

const MtDTI& cpOmNoticeBorad::getDTI() const {
    return cpOmNoticeBorad::DTI;
}

void* cpOmNoticeBorad::operator new(size_t sz, u32 align) {
    return cpOmNoticeBorad::getAllocator()->memAlloc(sz, align, cpOmNoticeBorad::DTI.getID());
}

cpOmNoticeBorad::cpOmNoticeBorad() {
    mBoardID = 0;
}

cpOmNoticeBorad::~cpOmNoticeBorad() {
}

void cpOmNoticeBorad::setup() {
    mBoardID = mpModel->mOmComp.mpOmControl->mLot.mBoardID;
}

void cpOmNoticeBorad::move() {
    if (mpGUISingleton == nullptr) {
        return;
    }
    if (mpGUISingleton != static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
        return;
    }
    if (mpGUISingleton->mResult != uGUIBase::RESULT_EXIT) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
    mpGUISingleton = nullptr;
}

__attribute__((weak)) void cpOmNoticeBorad::setTouch(uDDOModel* pUnit) {
    DDON_STUB("cpOmNoticeBorad::setTouch")
    /* stub */
}

void cpOmNoticeBorad::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteQuestBoard();
    if (mpModel == nullptr) {
        return;
    }
    mpTouchUnit = nullptr;
}

void cpOmNoticeBorad::cancelTouch() {
    finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

void cpOmNoticeBorad::initAction(uOmModel* puom) {
    if (puom == nullptr) {
        return;
    }
    cpComponent* pComp = new (16u) cpActionManager;
    if (pComp != nullptr) {
        pComp->setParent(puom->getRootComponent());
        pComp->setOwner(puom);
        cpActionManager* pActMgr = static_cast<cpActionManager*>(pComp);
        pActMgr->setName("ActMgr0");
        pActMgr->setID(0);
        pActMgr->setActionList(0, ::cpOmNoticeBorad__ActList, nullptr);
        u32 actno = 1;
        pActMgr->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

MtObject* cpOmNoticeBorad::MyDTI::newInstance() const {
    return new (16u) cpOmNoticeBorad;
}

const MtDTI& cpOmNoticeBorad::ActWait::getDTI() const {
    return cpOmNoticeBorad::ActWait::DTI;
}

void cpOmNoticeBorad::ActWait::init() {
}

void cpOmNoticeBorad::ActWait::move() {
}

void cpOmNoticeBorad::ActWait::final() {
}

MtObject* cpOmNoticeBorad::ActWait::MyDTI::newInstance() const {
    return new (16u) cpOmNoticeBorad::ActWait;
}

const MtDTI& cpOmNoticeBorad::ActTouch::getDTI() const {
    return cpOmNoticeBorad::ActTouch::DTI;
}

void cpOmNoticeBorad::ActTouch::init() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    static_cast<uOmModel*>(mpModel)->getOmCtrl();
}

void cpOmNoticeBorad::ActTouch::move() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (puom == nullptr) {
        return;
    }
    if (puom->getActMgrPtr() == nullptr) {
        return;
    }
    cpOmNoticeBorad* pc_rim = puom->getComponent<cpOmNoticeBorad>();
    if (pc_rim == nullptr) {
        return;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isExecuteQuestBoard()) {
        return;
    }
    cpActionManager* pc_act = puom->getActMgrPtr();
    u32 actno = 1;
    pc_act->setAction(actno, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
}

void cpOmNoticeBorad::ActTouch::final() {
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteQuestBoard();
    sGame::getInstance()->mDisableActionPlayer = false;
    if (t0->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t1 = t0->mComponentMgr.getRootComponent()->find(cpOmNoticeBorad::DTI, true, true);
    if (t1 == nullptr) {
        return;
    }
    cpOmNoticeBorad* pc_rim = static_cast<cpOmNoticeBorad*>(t1);
    t0->requestReleaseTouch(pc_rim->mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
}

MtObject* cpOmNoticeBorad::ActTouch::MyDTI::newInstance() const {
    return new (16u) cpOmNoticeBorad::ActTouch;
}

const MtDTI& cpOmOldDoor::getDTI() const {
    return cpOmOldDoor::DTI;
}

void* cpOmOldDoor::operator new(size_t sz, u32 align) {
    return cpOmOldDoor::getAllocator()->memAlloc(sz, align, cpOmOldDoor::DTI.getID());
}

cpOmOldDoor::cpOmOldDoor() {
    mbChgFx[2] = false;
    mbChgFx[0] = false;
    mbChgFx[1] = false;
    mRno = 0;
}

cpOmOldDoor::~cpOmOldDoor() {
}

void cpOmOldDoor::move() {
    cpOmBase::move();
    uOmModel* puom = static_cast<uOmModel*>(getOwner());
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    switch (mRno) {
    case 0:
        if (pctrl->mPacket.getRno() != 4) {
            if (pctrl->mLot.mUID[0] != 0) {
                puom->mOmComp.setEffect(6, puom);
            }
            if (pctrl->mLot.mUID[1] != 0) {
                puom->mOmComp.setEffect(7, puom);
            }
            if (pctrl->mLot.mUID[2] != 0) {
                puom->mOmComp.setEffect(8, puom);
            }
        }
        mRno = 1;
        break;
    case 1:
        if (pctrl->isReceive()) {
            if (pctrl->mPacket.getRno() == 2) {
                mRno = 2;
            }
            if (pctrl->mPacket.getRno() == 4) {
                mRno = 4;
            }
        } else {
            if (pctrl->mLot.mUID[0] != 0 && !mbChgFx[0]) {
                cOmControl* pctrl2 = sOmManager::getInstance()->getOmCtrl(pctrl->mLot.mUID[0]);
                if (pctrl2 != nullptr && pctrl2->mPacket.getRno() >= 2) {
                    mbChgFx[0] = true;
                    puom->mOmComp.finishFx(6, puom);
                    puom->mOmComp.setEffect(9, puom);
                }
            }
            if (pctrl->mLot.mUID[1] != 0 && !mbChgFx[1]) {
                cOmControl* pctrl2 = sOmManager::getInstance()->getOmCtrl(pctrl->mLot.mUID[1]);
                if (pctrl2 != nullptr && pctrl2->mPacket.getRno() >= 2) {
                    mbChgFx[1] = true;
                    puom->mOmComp.finishFx(7, puom);
                    puom->mOmComp.setEffect(10, puom);
                }
            }
            if (pctrl->mLot.mUID[2] != 0 && !mbChgFx[2]) {
                cOmControl* pctrl2 = sOmManager::getInstance()->getOmCtrl(pctrl->mLot.mUID[2]);
                if (pctrl2 != nullptr && pctrl2->mPacket.getRno() >= 2) {
                    mbChgFx[2] = true;
                    puom->mOmComp.finishFx(8, puom);
                    puom->mOmComp.setEffect(11, puom);
                }
            }
        }
        break;
    case 2:
        puom->mOmComp.finishFx(6, puom);
        puom->mOmComp.finishFx(7, puom);
        puom->mOmComp.finishFx(8, puom);
        puom->mOmComp.finishFx(9, puom);
        puom->mOmComp.finishFx(10, puom);
        puom->mOmComp.finishFx(11, puom);
        puom->mOmComp.setEffect(13, puom);
        puom->setMotion(2, 10.0f, 0.0f, 1.0f, 0);
        setLinkNav(true);
        pctrl->setActiveAllSbcParts(false);
        pctrl->setActiveSbc(true, 0, 0, 1);
        pctrl->setActiveSbc(true, 1, 0, 1);
        mRno = 3;
        break;
    case 3: {
        if (pctrl->isReceive()) {
            if (pctrl->mPacket.getRno() == 4) {
                mRno = 4;
                break;
            }
        }
        uModel::Motion* pmot = puom->getMotion(MOT_BASE);
        if (pmot->isMotionEnd()) {
            setRno(4);
        }
        break;
    }
    case 4:
        puom->setMotion(1, 0.0f, 0.0f, 1.0f, 0);
        setLinkNav(true);
        pctrl->setActiveAllSbcParts(false);
        pctrl->setActiveSbc(true, 0, 0, 1);
        pctrl->setActiveSbc(true, 1, 0, 1);
        mRno = 5;
        break;
    }
}

MtObject* cpOmOldDoor::MyDTI::newInstance() const {
    return new (16u) cpOmOldDoor;
}

const MtDTI& cpOmOldSw::getDTI() const {
    return cpOmOldSw::DTI;
}

void* cpOmOldSw::operator new(size_t sz, u32 align) {
    return cpOmOldSw::getAllocator()->memAlloc(sz, align, cpOmOldSw::DTI.getID());
}

cpOmOldSw::cpOmOldSw() {
    mRno = 0;
    mRadius = 150.0f;
}

cpOmOldSw::~cpOmOldSw() {
}

void cpOmOldSw::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

__attribute__((weak)) void cpOmOldSw::move() {
    DDON_STUB("cpOmOldSw::move")
    /* stub */
}

void cpOmOldSw::updateEfcHandle() {
}

MtObject* cpOmOldSw::MyDTI::newInstance() const {
    return new (16u) cpOmOldSw;
}

const MtDTI& cpOmOneWay::getDTI() const {
    return cpOmOneWay::DTI;
}

void* cpOmOneWay::operator new(size_t sz, u32 align) {
    return cpOmOneWay::getAllocator()->memAlloc(sz, align, cpOmOneWay::DTI.getID());
}

cpOmOneWay::cpOmOneWay() {
    mRno = 0;
}

cpOmOneWay::~cpOmOneWay() {
}

void cpOmOneWay::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

__attribute__((weak)) void cpOmOneWay::move() {
    DDON_STUB("cpOmOneWay::move")
    /* stub */
}

void cpOmOneWay::setTouch(uDDOModel* pUnit) {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr || pUnit == nullptr) {
        return;
    }
    if (!isCanTouch(pUnit)) {
        return;
    }
    if (mpTouchUnit != nullptr || mpTouchUnit == pUnit) {
        mRno = RNO_END;
        return;
    }
    mpTouchUnit = pUnit;
    mRno = RNO_GUI_SETUP;
}

void cpOmOneWay::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpModel == nullptr) {
        return;
    }
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mRno = 1;
}

MtObject* cpOmOneWay::MyDTI::newInstance() const {
    return new (16u) cpOmOneWay;
}

const MtDTI& cpOmPlPowerUp::getDTI() const {
    return cpOmPlPowerUp::DTI;
}

void* cpOmPlPowerUp::operator new(size_t sz, u32 align) {
    return cpOmPlPowerUp::getAllocator()->memAlloc(sz, align, cpOmPlPowerUp::DTI.getID());
}

cpOmPlPowerUp::cpOmPlPowerUp() {
    mpModel = nullptr;
    mRno = 0;
    mItemChkResult = false;
    mpGUIDogmaOrb = nullptr;
    mpTouchUnit = nullptr;
}

void cpOmPlPowerUp::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    this->cpOmBase::mpModel = static_cast<uOmModel*>(pOwner);
    mpModel = static_cast<uOmModel*>(pOwner);
}

void cpOmPlPowerUp::setup() {
}

void cpOmPlPowerUp::move() {
    if (mRno == 2) {
        if (mpGUIDogmaOrb != nullptr) {
            if (mpGUIDogmaOrb->mResult == uGUIBase::RESULT_EXIT) {
                mpGUIDogmaOrb->kill();
                mpGUIDogmaOrb = nullptr;
                mRno = 0;
            }
        } else {
            mRno = 0;
        }
    } else {
        if (mRno == 1) {
            if (mpGUIDogmaOrb != nullptr) {
                mpGUIDogmaOrb->kill();
                mpGUIDogmaOrb = nullptr;
            }
            mRno = 2;
        }
    }
}

void cpOmPlPowerUp::updatePtr() {
    this->cpComponent::updatePtr();
    if (this->cpOmBase::mpModel != nullptr) {
        if (!this->cpOmBase::mpModel->isEnable()) {
            this->cpOmBase::mpModel = nullptr;
        }
    }
    if (this->cpOmBase::mpTouchUnit != nullptr) {
        if (!this->cpOmBase::mpTouchUnit->isEnable()) {
            this->cpOmBase::mpTouchUnit = nullptr;
        }
    }
    if (mpGUISingleton != nullptr) {
        if (!mpGUISingleton->isEnable()) {
            mpGUISingleton = nullptr;
        }
    }
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpGUIDogmaOrb != nullptr) {
        if (!mpGUIDogmaOrb->isEnable()) {
            mpGUIDogmaOrb = nullptr;
        }
    }
}

void cpOmPlPowerUp::setTouch(uDDOModel* pUnit) {
    if (pUnit == nullptr) {
        return;
    }
    if (!pUnit->mIsPlayer) {
        return;
    }
    if (mRno != 0) {
        return;
    }
    mRno = 1;
}

MtObject* cpOmPlPowerUp::MyDTI::newInstance() const {
    return new (16u) cpOmPlPowerUp;
}

const MtDTI& cpOmRange::getDTI() const {
    return cpOmRange::DTI;
}

void* cpOmRange::operator new(size_t sz, u32 align) {
    return cpOmRange::getAllocator()->memAlloc(sz, align, cpOmRange::DTI.getID());
}

cpOmRange::cpOmRange() {
    mRno = 0;
    mRange = 400.0f;
    mGrp = 0;
    mIsAll = false;
    mIsOneTime = true;
}

cpOmRange::~cpOmRange() {
}

void cpOmRange::move() {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    switch (mRno) {
    case 0: {
        uOmModel* puom = static_cast<uOmModel*>(getOwner());
        if (puom != nullptr && puom->mOmComp.mpOmControl != nullptr) {
            mRange = puom->mOmComp.mpOmControl->mLot.mRange;
            mGrp = puom->mOmComp.mpOmControl->mLot.mGrp;
            mIsAll = puom->mOmComp.mpOmControl->mLot.mIsAll;
            mIsOneTime = puom->mOmComp.mpOmControl->mLot.mIsOneTime;
        }
        mRno = 1;
        break;
    }
    case 1: {
        MtSphere sh;
        sh.pos = puom->mPos;
        sh.r = mRange;
        if (sOmManager::getInstance()->isInsideGrp(mGrp, sh, mIsAll)) {
            mRno = 2;
        }
        break;
    }
    case 2:
        if (!mIsOneTime) {
            MtSphere sh;
            sh.pos = puom->mPos;
            sh.r = mRange;
            if (!sOmManager::getInstance()->isInsideGrp(mGrp, sh, mIsAll)) {
                mRno = 1;
            }
        }
        break;
    }
}

void cpOmRange::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mRange", &mRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGrp", &mGrp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsAll", &mIsAll, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsOneTime", &mIsOneTime, 0u, 0u);
}

MtObject* cpOmRange::MyDTI::newInstance() const {
    return new (16u) cpOmRange;
}

const MtDTI& cpOmRanking::getDTI() const {
    return cpOmRanking::DTI;
}

void* cpOmRanking::operator new(size_t sz, u32 align) {
    return cpOmRanking::getAllocator()->memAlloc(sz, align, cpOmRanking::DTI.getID());
}

cpOmRanking::cpOmRanking() {
    mRno = 1;
}

cpOmRanking::~cpOmRanking() {
}

void cpOmRanking::move() {
    if (mpModel == nullptr) {
        return;
    }
    cOmControl* t0 = mpModel->getOmCtrl();
    if (t0 != nullptr) {
        setLinkNavExt(mbLinkNav, false, false);
        if (t0->mLot.mAreaMasterNo != 0) {
            mbAreaMaster = sQuestManagerExt::getInstance()->isAreaRelease(static_cast<unsigned short>(t0->mLot.mAreaMasterNo));
            uOmModel* puom = mpModel;
            if (puom != nullptr) {
                cOmControl* pctrl = puom->getOmCtrl();
                if (pctrl != nullptr) {
                    if (puom->mComponentMgr.getRootComponent() != nullptr) {
                        if (puom->mComponentMgr.getRootComponent()->find(cpOmRanking::DTI, true, true) != nullptr) {
                            if (mRno == 2) {
                                if (mpGUISingleton != nullptr) {
                                    if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                                        if (mpGUISingleton->mResult == uGUIBase::RESULT_EXIT) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                                            mpGUISingleton = nullptr;
                                            puom->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                            mpTouchUnit = nullptr;
                                            mRno = 1;
                                        }
                                    } else {
                                        mpGUISingleton = nullptr;
                                        puom->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                        mpTouchUnit = nullptr;
                                        mRno = 1;
                                    }
                                } else {
                                    mpGUISingleton = nullptr;
                                    puom->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                    mpTouchUnit = nullptr;
                                    mRno = 1;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            uOmModel* puom = mpModel;
            if (puom != nullptr) {
                cOmControl* pctrl = puom->getOmCtrl();
                if (pctrl != nullptr) {
                    if (puom->mComponentMgr.getRootComponent() != nullptr) {
                        if (puom->mComponentMgr.getRootComponent()->find(cpOmRanking::DTI, true, true) != nullptr) {
                            if (mRno == 2) {
                                if (mpGUISingleton != nullptr) {
                                    if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                                        if (mpGUISingleton->mResult == uGUIBase::RESULT_EXIT) {
                                            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                                            mpGUISingleton = nullptr;
                                            puom->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                            mpTouchUnit = nullptr;
                                            mRno = 1;
                                        }
                                    } else {
                                        mpGUISingleton = nullptr;
                                        puom->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                        mpTouchUnit = nullptr;
                                        mRno = 1;
                                    }
                                } else {
                                    mpGUISingleton = nullptr;
                                    puom->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                    mpTouchUnit = nullptr;
                                    mRno = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        uOmModel* puom = mpModel;
        if (puom != nullptr) {
            cOmControl* pctrl = puom->getOmCtrl();
            if (pctrl != nullptr) {
                if (puom->mComponentMgr.getRootComponent() != nullptr) {
                    if (puom->mComponentMgr.getRootComponent()->find(cpOmRanking::DTI, true, true) != nullptr) {
                        if (mRno == 2) {
                            if (mpGUISingleton != nullptr) {
                                if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                                    if (mpGUISingleton->mResult == uGUIBase::RESULT_EXIT) {
                                        static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                                        mpGUISingleton = nullptr;
                                        puom->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                        mpTouchUnit = nullptr;
                                        mRno = 1;
                                    }
                                } else {
                                    mpGUISingleton = nullptr;
                                    puom->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                    mpTouchUnit = nullptr;
                                    mRno = 1;
                                }
                            } else {
                                mpGUISingleton = nullptr;
                                puom->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                mpTouchUnit = nullptr;
                                mRno = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}

void cpOmRanking::setTouch(uDDOModel* pUnit) {
    if (mpTouchUnit != nullptr) {
        return;
    }
    if (pUnit == mpTouchUnit) {
        return;
    }
    mpTouchUnit = pUnit;
    mpGUISingleton = static_cast<sGUIExt*>(sGUI::mpInstance)->createRankingBoard();
    mRno = 2;
}

void cpOmRanking::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

MtObject* cpOmRanking::MyDTI::newInstance() const {
    return new (16u) cpOmRanking;
}

const MtDTI& cpOmRim::getDTI() const {
    return cpOmRim::DTI;
}

void* cpOmRim::operator new(size_t sz, u32 align) {
    return cpOmRim::getAllocator()->memAlloc(sz, align, cpOmRim::DTI.getID());
}

cpOmRim::cpOmRim() {
    mERNo = 0;
    mAnimFrame = 0.0f;
}

cpOmRim::~cpOmRim() {
}

void cpOmRim::move() {
    uDDOModel* ppl = sPlayerManager::getInstance()->getMyPlayer();
    MtVector3 pos = MtVector3::Zero;
    if (ppl != nullptr) {
        pos = ppl->getWorldPos();
    }
    uOmModel* puom = static_cast<uOmModel*>(getOwner());
    if (puom == nullptr) {
        return;
    }
    cpEffectProvider* pe = static_cast<cpEffectProvider*>(puom->getRootComponent()->find(cpEffectProvider::DTI, true, true));
    {
        u32 mnum = puom->getMaterialNum();
        for (u32 mcnt = 0; mcnt < mnum; mcnt++) {
            nDraw::Material* pmat = puom->getMaterial(mcnt);
            if (pmat != nullptr) {
                if (pmat->getID() == 1) {
                    pmat->setFrame(nDraw::Material::SLOT_0, 0.0f);
                }
            }
        }
    }
    switch (mERNo) {
    case 0:
        if (!nDDOMath::isInSide(puom->getWorldPos(), pos, 300.0f, -1.0f)) {
            break;
        }
        mERNo++;
    case 1: {
        puom->mOmComp.setEffect(6, puom);
        mAnimFrame = 0.0f;
        u32 mnum = puom->getMaterialNum();
        for (u32 mcnt = 0; mcnt < mnum; mcnt++) {
            nDraw::Material* pmat = puom->getMaterial(mcnt);
            if (pmat != nullptr) {
                if (pmat->getID() == 1) {
                    pmat->setFunction(0xFDB6F599u, 0xFE58E59Au);
                    pmat->setFrame(nDraw::Material::SLOT_0, mAnimFrame);
                    puom->setCacheMode(uBaseModel::CACHE_NONE);
                }
            }
        }
        mERNo++;
    }
    case 2: {
        mAnimFrame += sMain::getInstance()->getDeltaTime();
        if (mAnimFrame >= 20.0f) {
            mAnimFrame = 20.0f;
            mERNo++;
        }
        u32 mnum = puom->getMaterialNum();
        for (u32 mcnt = 0; mcnt < mnum; mcnt++) {
            nDraw::Material* pmat = puom->getMaterial(mcnt);
            if (pmat != nullptr) {
                if (pmat->getID() == 1) {
                    pmat->setFunction(0xFDB6F599u, 0xFE58E59Au);
                    pmat->setFrame(nDraw::Material::SLOT_0, mAnimFrame);
                }
            }
        }
        break;
    }
    case 3: {
        mAnimFrame += sMain::getInstance()->getDeltaTime();
        if (mAnimFrame >= 80.0f) {
            mAnimFrame = 20.0f;
        }
        u32 mnum = puom->getMaterialNum();
        for (u32 mcnt = 0; mcnt < mnum; mcnt++) {
            nDraw::Material* pmat = puom->getMaterial(mcnt);
            if (pmat != nullptr) {
                if (pmat->getID() == 1) {
                    pmat->setFunction(0xFDB6F599u, 0xFE58E59Au);
                    pmat->setAnimation(nDraw::Material::SLOT_0, 0);
                    pmat->setFrame(nDraw::Material::SLOT_0, mAnimFrame);
                }
            }
        }
        if (nDDOMath::isInSide(puom->getWorldPos(), pos, 500.0f, -1.0f)) {
            break;
        }
        puom->mOmComp.finishFx(6, puom);
        mERNo++;
    }
    case 4: {
        mAnimFrame += sMain::getInstance()->getDeltaTime();
        if (mAnimFrame >= 119.0f) {
            mAnimFrame = 0.0f;
            mERNo++;
            break;
        }
        u32 mnum = puom->getMaterialNum();
        for (u32 mcnt = 0; mcnt < mnum; mcnt++) {
            nDraw::Material* pmat = puom->getMaterial(mcnt);
            if (pmat != nullptr) {
                if (pmat->getID() == 1) {
                    pmat->setFunction(0xFDB6F599u, 0xFE58E59Au);
                    pmat->setFrame(nDraw::Material::SLOT_0, mAnimFrame);
                }
            }
        }
    }
    case 5: {
        mERNo = 0;
        u32 mnum = puom->getMaterialNum();
        for (u32 mcnt = 0; mcnt < mnum; mcnt++) {
            nDraw::Material* pmat = puom->getMaterial(mcnt);
            if (pmat != nullptr) {
                if (pmat->getID() == 1) {
                    pmat->setFunction(0xFDB6F599u, 0xFDB6F599u);
                    pmat->setFrame(nDraw::Material::SLOT_0, mAnimFrame);
                }
            }
        }
        break;
    }
    }
}

void cpOmRim::setTouch(uDDOModel* pUnit) {
    if (pUnit != nullptr) {
        if (pUnit->mIsPlayer) {
            if (sQuestManagerExt::getInstance()->isEnableRimStone()) {
                if (mpModel != nullptr) {
                    if (mpModel->getActMgrPtr() != nullptr) {
                        mpModel->getActMgrPtr()->setAction(2u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
                        if (mpTouchUnit == nullptr) {
                            if (pUnit != mpTouchUnit) {
                                mpTouchUnit = pUnit;
                                sMenu::getInstance()->mPawnManageMenu.initPawnManageMenu();
                                sQuestManagerExt::getInstance()->notifyTouchRimStone();
                            }
                        }
                    }
                }
            } else {
                sGUI* t0 = sGUI::getInstance();
                static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 227u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                if (mpModel != nullptr) {
                    mpModel->uDDOModel::requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_NONE);
                }
                mpTouchUnit = nullptr;
            }
        }
    }
}

void cpOmRim::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    mpTouchUnit = nullptr;
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    mpModel->getActMgrPtr()->setAction(1u, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
}

void cpOmRim::cancelTouch() {
    finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

void cpOmRim::initAction(uOmModel* puom) {
    if (puom == nullptr) {
        return;
    }
    cpComponent* pComp = new (16u) cpActionManager;
    if (pComp != nullptr) {
        pComp->setParent(puom->getRootComponent());
        pComp->setOwner(puom);
        cpActionManager* pActMgr = static_cast<cpActionManager*>(pComp);
        pActMgr->setName("ActMgr0");
        pActMgr->setID(0);
        pActMgr->setActionList(0, ::cpOmRim__ActList, nullptr);
        u32 actno = 1;
        pActMgr->setAction(actno, false, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

MtObject* cpOmRim::MyDTI::newInstance() const {
    return new (16u) cpOmRim;
}

const MtDTI& cpOmRim::ActWait::getDTI() const {
    return cpOmRim::ActWait::DTI;
}

void cpOmRim::ActWait::init() {
}

void cpOmRim::ActWait::move() {
}

void cpOmRim::ActWait::final() {
}

MtObject* cpOmRim::ActWait::MyDTI::newInstance() const {
    return new (16u) cpOmRim::ActWait;
}

const MtDTI& cpOmRim::ActTouch::getDTI() const {
    return cpOmRim::ActTouch::DTI;
}

void cpOmRim::ActTouch::init() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    static_cast<uOmModel*>(mpModel)->getOmCtrl();
}

void cpOmRim::ActTouch::move() {
    uOmModel* puom = static_cast<uOmModel*>(mpModel);
    if (puom == nullptr) {
        return;
    }
    if (puom->getActMgrPtr() == nullptr) {
        return;
    }
    if (sMenu::getInstance()->getMenuPawnManageMenu()->movePawnManageMenu() != nMenu::MENU_RET_EXIT) {
        return;
    }
    cpActionManager* pc_act = puom->getActMgrPtr();
    u32 actno = 1;
    pc_act->setAction(actno, false, 0u, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
}

void cpOmRim::ActTouch::final() {
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (t0->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t1 = t0->mComponentMgr.getRootComponent()->find(cpOmRim::DTI, true, true);
    if (t1 == nullptr) {
        return;
    }
    cpOmRim* pc_rim = static_cast<cpOmRim*>(t1);
    t0->requestReleaseTouch(pc_rim->mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
}

MtObject* cpOmRim::ActTouch::MyDTI::newInstance() const {
    return new (16u) cpOmRim::ActTouch;
}

const MtDTI& cpOmShip::getDTI() const {
    return cpOmShip::DTI;
}

void* cpOmShip::operator new(size_t sz, u32 align) {
    return cpOmShip::getAllocator()->memAlloc(sz, align, cpOmShip::DTI.getID());
}

cpOmShip::cpOmShip() {
    mRno = 0;
    mCenter.x = MtVector3::Zero.x;
    mCenter.y = MtVector3::Zero.y;
    mCenter.z = MtVector3::Zero.z;
    mCenter.pad_ = 0.0f;
    mMin = 0.0f;
    mMax = 25.0f;
    mSpeed = 2.0f;
    mTimer = nDDOMath::random(0.1f, 360.0f);
}

cpOmShip::~cpOmShip() {
}

__attribute__((weak)) void cpOmShip::move() {
    DDON_STUB("cpOmShip::move")
    /* stub */
}

MtObject* cpOmShip::MyDTI::newInstance() const {
    return new (16u) cpOmShip;
}

const MtDTI& cpOmSpa::getDTI() const {
    return cpOmSpa::DTI;
}

void* cpOmSpa::operator new(size_t sz, u32 align) {
    return cpOmSpa::getAllocator()->memAlloc(sz, align, cpOmSpa::DTI.getID());
}

cpOmSpa::cpOmSpa() {
    mRno = 0;
    mbDone = false;
}

cpOmSpa::~cpOmSpa() {
}

void cpOmSpa::move() {
    if (mpModel == nullptr) {
        return;
    }
    if (mRno != 0) {
        return;
    }
    mRno = 1;
}

void cpOmSpa::setTouch(uDDOModel* pUnit) {
    if (pUnit == nullptr) {
        return;
    }
    if (!pUnit->mIsPlayer) {
        return;
    }
    mpTouchUnit = pUnit;
    mbLoopAct = false;
    u32 t0 = pUnit->getActMgrPtr()->getActionNo();
    if ((t0 - 196u) > 30u) {
        if (t0 > 10u) {
            if (t0 == 74) {
                pUnit->getActionRequestPtr()->mTouchAction = 208;
                pUnit->getActionRequestPtr()->mTouchActionReq = 208;
            }
        } else {
            pUnit->getActionRequestPtr()->mTouchAction = 208;
            pUnit->getActionRequestPtr()->mTouchActionReq = 208;
        }
    } else {
        pUnit->getActionRequestPtr()->mTouchAction = 208;
        pUnit->getActionRequestPtr()->mTouchActionReq = 208;
    }
}

void cpOmSpa::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    mpTouchUnit = nullptr;
}

MtObject* cpOmSpa::MyDTI::newInstance() const {
    return new (16u) cpOmSpa;
}

const MtDTI& cpOmTegakariChk::getDTI() const {
    return cpOmTegakariChk::DTI;
}

void* cpOmTegakariChk::operator new(size_t sz, u32 align) {
    return cpOmTegakariChk::getAllocator()->memAlloc(sz, align, cpOmTegakariChk::DTI.getID());
}

cpOmTegakariChk::cpOmTegakariChk() {
    mRno = 0;
    mTicket = sArchiveManager::INVALID_TICKET;
    mpGMDRes = nullptr;
    mGroupPos = 0;
    mCluePos = 0;
}

void cpOmTegakariChk::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

void cpOmTegakariChk::move() {
    if (mpModel == nullptr) {
        return;
    }
    cOmControl* t0 = mpModel->getOmCtrl();
    if (t0 == nullptr) {
        return;
    }
    setLinkNavExt(mbLinkNav, false, false);
    if (t0->mLot.mAreaMasterNo == 0) {
        return;
    }
    mbAreaMaster = sQuestManagerExt::getInstance()->isAreaRelease(static_cast<unsigned short>(t0->mLot.mAreaMasterNo));
}

void cpOmTegakariChk::setTouch(uDDOModel* pUnit) {
}

void cpOmTegakariChk::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpModel == nullptr) {
        return;
    }
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mRno = 1;
}

MtObject* cpOmTegakariChk::MyDTI::newInstance() const {
    return new (16u) cpOmTegakariChk;
}

const MtDTI& cpOmText::getDTI() const {
    return cpOmText::DTI;
}

void* cpOmText::operator new(size_t sz, u32 align) {
    return cpOmText::getAllocator()->memAlloc(sz, align, cpOmText::DTI.getID());
}

cpOmText::cpOmText() {
    mIsFinish = false;
    mTextNo = 0;
    mQuestNo = 0;
    mRno = 0;
    mTextType = 0;
}

cpOmText::~cpOmText() {
}

void cpOmText::move() {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    if (!mbDialog) {
        if (mpModel != nullptr) {
            mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
        }
        mpTouchUnit = nullptr;
    }
    switch (mRno) {
        case 1: {
            uOmModel* puom = static_cast<uOmModel*>(getOwner());
            if (puom != nullptr && puom->mOmComp.mpOmControl != nullptr) {
                mTextNo = puom->mOmComp.mpOmControl->mLot.mTextNo;
                mTextType = puom->mOmComp.mpOmControl->mLot.mTextType;
                mQuestNo = puom->mOmComp.mpOmControl->mLot.mTextQuestNo;
            }
            mRno = 2;
            break;
        }
        case 2:
            reqText(mTextType, mTextNo, mQuestNo);
            mRno = 3;
            break;
        case 3:
            if (isMoveGUISingleton() && mpGUISingleton->getDTI() == uGUISystemMsg::DTI) {
                if (isEndGUISingleton()) {
                    mIsFinish = true;
                    deleteGUISingleton();
                    mRno = 4;
                }
            } else {
                mRno = 4;
            }
            break;
        case 4:
            if (mIsFinish) {
                if (mTextType != 0 || mTextNo != 0 || mQuestNo != 0) {
                    uDDOModel* pModel = static_cast<uDDOModel*>(getOwner());
                    if (pModel != nullptr) {
                        cpLayout* pLayout = pModel->getLayoutPtr();
                        if (pLayout != nullptr) {
                            const bool isQuestSet = nLayout::getUniqueIDKind(pModel->getUnitParam()) == nLayout::U_QUEST;
                            const u32 questSeq = isQuestSet ? nLayout::getUniqueIdQstSeq(pModel->getUnitParam()) : 0;
                            sQuestManagerExt::getInstance()->notifyEndTextOm(pLayout->mLayoutId.mArea, pLayout->mLayoutId.mGroup, pLayout->mSetNo, questSeq);
                            if (pctrl->mOmID == 522990) {
                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->plTouchOmNtc(pLayout->mLayoutId.mArea, pLayout->mLayoutId.mGroup, pLayout->mSetNo);
                            }
                        }
                    }
                }
            }
            mpModel->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
            mpTouchUnit = nullptr;
            mRno = 0;
            break;
        default:
            break;
    }
}

void cpOmText::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTextType", &mTextType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestNo", &mQuestNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextNo", &mTextNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsFinish", &mIsFinish, 0u, 0u);
}

void cpOmText::setTouch(uDDOModel* pUnit) {
    if (mpTouchUnit == nullptr) {
        if (pUnit != mpTouchUnit) {
            mpTouchUnit = pUnit;
            mIsFinish = false;
            if (mpModel != nullptr) {
                cOmControl* t0 = mpModel->getOmCtrl();
                if (t0 != nullptr) {
                    if (t0->mLot.mAreaMasterNo != 0) {
                        if (mbAreaMaster) {
                            mRno = 1;
                        } else {
                            MT_CTSTR v0_9 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 180u);
                            uGUIBase* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUISystemMsg::DTI));
                            if ((mpGUISingleton = t1) != nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu == mpGUISingleton) {
                                    const MtDTI& t2 = t1->getDTI();
                                    MT_CTSTR v0_1 = uGUISystemMsg::DTI.mName;
                                    for (const MtDTI* v0_0 = &t2;;) {
                                        if (v0_1 != v0_0->mName) {
                                            if (v0_0->mpParent != nullptr) {
                                                v0_0 = v0_0->mpParent;
                                            } else {
                                                break;
                                            }
                                        } else {
                                            static_cast<uGUISystemMsg*>(mpGUISingleton)->setText(v0_9, -1);
                                            static_cast<uGUISystemMsg*>(mpGUISingleton)->setDefaultChoicePos(0, -1);
                                            break;
                                        }
                                    }
                                }
                            }
                            mRno = 3;
                        }
                    } else {
                        mRno = 1;
                    }
                } else {
                    mRno = 1;
                }
            } else {
                mRno = 1;
            }
        }
    }
}

void cpOmText::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

MtObject* cpOmText::MyDTI::newInstance() const {
    return new (16u) cpOmText;
}

const MtDTI& cpOmWall::getDTI() const {
    return cpOmWall::DTI;
}

void* cpOmWall::operator new(size_t sz, u32 align) {
    return cpOmWall::getAllocator()->memAlloc(sz, align, cpOmWall::DTI.getID());
}

cpOmWall::cpOmWall() {
    mRno = 0;
    mWallType = 0;
    mhSbc = 0xFFFFFFFF;
}

cpOmWall::~cpOmWall() {
}

void cpOmWall::move() {
    if (mpModel != nullptr) {
        cOmControl* t0 = mpModel->getOmCtrl();
        if (t0 != nullptr) {
            setLinkNavExt(mbLinkNav, false, false);
            if (t0->mLot.mAreaMasterNo != 0) {
                mbAreaMaster = sQuestManagerExt::getInstance()->isAreaRelease(static_cast<unsigned short>(t0->mLot.mAreaMasterNo));
                uOmModel* puom = static_cast<uOmModel*>(getOwner());
                if (puom != nullptr) {
                    if (mRno == 1) {
                        sCollision* t4 = sCollision::getInstance();
                        sCollision::SBC_HANDLE t5 = mhSbc;
                        t4->reserveMatrixAll(t5, puom->getWorldMatrix(-1), true);
                    } else {
                        if (mRno == 0) {
                            mRno = 1;
                            u32 t6 = puom->mOmComp.mpOmControl->mLot.mWallType;
                            mWallType = t6;
                            rCollision* prc = sOmManager::getInstance()->mprSbc[t6].mpPtr;
                            if (prc != nullptr) {
                                sCollision::getInstance()->reserveRegistResource(prc, mhSbc, 1u, static_cast<u8>(0));
                            }
                        }
                    }
                }
            } else {
                uOmModel* puom = static_cast<uOmModel*>(getOwner());
                if (puom != nullptr) {
                    if (mRno == 1) {
                        sCollision* t4 = sCollision::getInstance();
                        sCollision::SBC_HANDLE t5 = mhSbc;
                        t4->reserveMatrixAll(t5, puom->getWorldMatrix(-1), true);
                    } else {
                        if (mRno == 0) {
                            mRno = 1;
                            u32 t6 = puom->mOmComp.mpOmControl->mLot.mWallType;
                            mWallType = t6;
                            rCollision* prc = sOmManager::getInstance()->mprSbc[t6].mpPtr;
                            if (prc != nullptr) {
                                sCollision::getInstance()->reserveRegistResource(prc, mhSbc, 1u, static_cast<u8>(0));
                            }
                        }
                    }
                }
            }
        } else {
            uOmModel* puom = static_cast<uOmModel*>(getOwner());
            if (puom != nullptr) {
                if (mRno == 1) {
                    sCollision* t4 = sCollision::getInstance();
                    sCollision::SBC_HANDLE t5 = mhSbc;
                    t4->reserveMatrixAll(t5, puom->getWorldMatrix(-1), true);
                } else {
                    if (mRno == 0) {
                        mRno = 1;
                        u32 t6 = puom->mOmComp.mpOmControl->mLot.mWallType;
                        mWallType = t6;
                        rCollision* prc = sOmManager::getInstance()->mprSbc[t6].mpPtr;
                        if (prc != nullptr) {
                            sCollision::getInstance()->reserveRegistResource(prc, mhSbc, 1u, static_cast<u8>(0));
                        }
                    }
                }
            }
        }
    } else {
        uOmModel* puom = static_cast<uOmModel*>(getOwner());
        if (puom != nullptr) {
            if (mRno == 1) {
                sCollision* t4 = sCollision::getInstance();
                sCollision::SBC_HANDLE t5 = mhSbc;
                t4->reserveMatrixAll(t5, puom->getWorldMatrix(-1), true);
            } else {
                if (mRno == 0) {
                    mRno = 1;
                    u32 t6 = puom->mOmComp.mpOmControl->mLot.mWallType;
                    mWallType = t6;
                    rCollision* prc = sOmManager::getInstance()->mprSbc[t6].mpPtr;
                    if (prc != nullptr) {
                        sCollision::getInstance()->reserveRegistResource(prc, mhSbc, 1u, static_cast<u8>(0));
                    }
                }
            }
        }
    }
}

void cpOmWall::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    if (mhSbc != 0xFFFFFFFFu) {
        sCollision::getInstance()->reserveUnregistResource(mhSbc);
    }
    mhSbc = 0xFFFFFFFF;
}

void cpOmWall::createProperty(MtPropertyList& s) {
    cpOmBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mWallType", &mWallType, 0u, 0u);
}

MtObject* cpOmWall::MyDTI::newInstance() const {
    return new (16u) cpOmWall;
}

const MtDTI& cpOmWarehouse::getDTI() const {
    return cpOmWarehouse::DTI;
}

void* cpOmWarehouse::operator new(size_t sz, u32 align) {
    return cpOmWarehouse::getAllocator()->memAlloc(sz, align, cpOmWarehouse::DTI.getID());
}

cpOmWarehouse::cpOmWarehouse() {
    mpGUIWarehouse = nullptr;
}

void cpOmWarehouse::move() {
    // Approximate from the ELF
    if (mpModel != nullptr) {
        cOmControl* t0 = mpModel->getOmCtrl();
        if (t0 != nullptr) {
            setLinkNavExt(mbLinkNav, false, false);
            if (t0->mLot.mAreaMasterNo != 0) {
                mbAreaMaster = sQuestManagerExt::getInstance()->isAreaRelease(static_cast<unsigned short>(t0->mLot.mAreaMasterNo));
            }
        }
    }
    uGUIBase* v1_0 = mpGUISingleton;
    if (v1_0 != nullptr) {
        if (v1_0 == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            goto region_4fc08e;
        }
    }
    if (mpTouchUnit != nullptr) {
        if (v1_0 == nullptr) {
            goto region_4fc0aa;
        }
    } else {
        goto region_4fc0d0;
    }
    region_4fc08e:;
    if (v1_0 == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
        if (v1_0->mResult != uGUIBase::RESULT_EXIT) {
            goto region_4fc0d0;
        }
    }
    region_4fc0aa:;
    mpModel->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
    region_4fc0d0:;
    if (mpTouchUnit == nullptr) {
        if (mpGUIWarehouse != nullptr) {
            mpModel->requestReleaseTouch(static_cast<uDDOModel*>(nullptr), nDDOModel::TOUCH_RELEASE_FINISH);
        }
    }
}

void cpOmWarehouse::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpGUIWarehouse = nullptr;
}

void cpOmWarehouse::setTouch(uDDOModel* pUnit) {
    if (mpModel != nullptr) {
        cOmControl* t0 = mpModel->getOmCtrl();
        if (t0 != nullptr) {
            if (t0->mOmID == 522121) {
                if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_EXTRA_STRAGE_BOX)) {
                    if (t0->mOmID == 522122) {
                        if (sItemManager::getInstance()->isUseBaggageStorage()) {
                            if (pUnit != nullptr) {
                                if (pUnit->mIsPlayer) {
                                    if (mpTouchUnit == nullptr) {
                                        if (pUnit != mpTouchUnit) {
                                            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPlayEntry(-1)) {
                                                mpTouchUnit = pUnit;
                                                if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_EXTRA_STRAGE_BOX)) {
                                                    sGame::getInstance()->mDisableActionPlayer = true;
                                                }
                                                uGUIBase* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUIWarehouseSelect::DTI));
                                                mpGUISingleton = t1;
                                                mpGUIWarehouse = mpGUISingleton;
                                                mpModel->setMotion(2u, 10.0f, 0.0f, 1.0f, 0u);
                                            } else {
                                                mpModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            sGUI* t3 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t3)->requestAnnounce(static_cast<sGUIExt*>(t3)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t3)->getMsgCommonDialog(), 454u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            mpModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                        }
                    } else {
                        if (pUnit != nullptr) {
                            if (pUnit->mIsPlayer) {
                                if (mpTouchUnit == nullptr) {
                                    if (pUnit != mpTouchUnit) {
                                        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPlayEntry(-1)) {
                                            mpTouchUnit = pUnit;
                                            if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_EXTRA_STRAGE_BOX)) {
                                                sGame::getInstance()->mDisableActionPlayer = true;
                                            }
                                            uGUIBase* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUIWarehouseSelect::DTI));
                                            mpGUISingleton = t1;
                                            mpGUIWarehouse = mpGUISingleton;
                                            mpModel->setMotion(2u, 10.0f, 0.0f, 1.0f, 0u);
                                        } else {
                                            mpModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    sGUI* t2 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 397u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    mpModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                }
            } else {
                if (t0->mOmID == 522122) {
                    if (sItemManager::getInstance()->isUseBaggageStorage()) {
                        if (pUnit != nullptr) {
                            if (pUnit->mIsPlayer) {
                                if (mpTouchUnit == nullptr) {
                                    if (pUnit != mpTouchUnit) {
                                        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPlayEntry(-1)) {
                                            mpTouchUnit = pUnit;
                                            if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_EXTRA_STRAGE_BOX)) {
                                                sGame::getInstance()->mDisableActionPlayer = true;
                                            }
                                            uGUIBase* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUIWarehouseSelect::DTI));
                                            mpGUISingleton = t1;
                                            mpGUIWarehouse = mpGUISingleton;
                                            mpModel->setMotion(2u, 10.0f, 0.0f, 1.0f, 0u);
                                        } else {
                                            mpModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        sGUI* t3 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t3)->requestAnnounce(static_cast<sGUIExt*>(t3)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t3)->getMsgCommonDialog(), 454u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        mpModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                    }
                } else {
                    if (pUnit != nullptr) {
                        if (pUnit->mIsPlayer) {
                            if (mpTouchUnit == nullptr) {
                                if (pUnit != mpTouchUnit) {
                                    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPlayEntry(-1)) {
                                        mpTouchUnit = pUnit;
                                        if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_EXTRA_STRAGE_BOX)) {
                                            sGame::getInstance()->mDisableActionPlayer = true;
                                        }
                                        uGUIBase* t1 = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUIWarehouseSelect::DTI));
                                        mpGUISingleton = t1;
                                        mpGUIWarehouse = mpGUISingleton;
                                        mpModel->setMotion(2u, 10.0f, 0.0f, 1.0f, 0u);
                                    } else {
                                        mpModel->requestReleaseTouch(pUnit, nDDOModel::TOUCH_RELEASE_FINISH);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void cpOmWarehouse::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpTouchUnit != nullptr) {
        mpModel->setMotion(3u, 10.0f, 0.0f, 1.0f, 0u);
    }
    mpTouchUnit = nullptr;
    sGame::getInstance()->mDisableActionPlayer = false;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpGUIWarehouse = nullptr;
}

void cpOmWarehouse::cancelTouch() {
    finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

void cpOmWarehouse::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpTouchUnit != nullptr) {
        if (!mpTouchUnit->isEnable()) {
            mpTouchUnit = nullptr;
        }
    }
    if (mpGUISingleton != nullptr) {
        if (!mpGUISingleton->isEnable()) {
            mpGUISingleton = nullptr;
        }
    }
    if (mpGUIWarehouse != nullptr) {
        if (!mpGUIWarehouse->isEnable()) {
            mpGUIWarehouse = nullptr;
        }
    }
}

MtObject* cpOmWarehouse::MyDTI::newInstance() const {
    return new (16u) cpOmWarehouse;
}

const MtDTI& cpOmWarp::getDTI() const {
    return cpOmWarp::DTI;
}

void* cpOmWarp::operator new(size_t sz, u32 align) {
    return cpOmWarp::getAllocator()->memAlloc(sz, align, cpOmWarp::DTI.getID());
}

cpOmWarp::cpOmWarp() : mpTouchUnit(), mRno(), mWarpParam(), mWarpParamChoice(), mWarpNum(), mChoiceNum(), mChoiceNo(), mAnimFrame(), mpuBaseModel() {
}

void cpOmWarp::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(this->cpOmBase::mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    this->cpOmBase::mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    if (mpuBaseModel == nullptr) {
        return;
    }
    mpuBaseModel->kill();
    mpuBaseModel = nullptr;
}

void cpOmWarp::setup() {
    if (mpModel != nullptr && mpModel->mOmComp.mpOmControl != nullptr) {
        for (u32 i = 0; i < 3; i++) {
            if (mpModel->mOmComp.mpOmControl->mLot.mStageNo[i] == 0 && mpModel->mOmComp.mpOmControl->mLot.mStartPosNo[i] == 0 && mpModel->mOmComp.mpOmControl->mLot.mSpotId[i] == 0) {
                continue;
            }
            mWarpParam[i].mStageNo = mpModel->mOmComp.mpOmControl->mLot.mStageNo[i];
            mWarpParam[i].mStartPosNo = mpModel->mOmComp.mpOmControl->mLot.mStartPosNo[i];
            mWarpParam[i].mQuestNo = mpModel->mOmComp.mpOmControl->mLot.mQuestNo[i];
            mWarpParam[i].mFlagNo = mpModel->mOmComp.mpOmControl->mLot.mQuestFlagNo[i];
            mWarpParam[i].mSpotId = mpModel->mOmComp.mpOmControl->mLot.mSpotId[i];
            mWarpParam[i].mSpotMessId = 0;
            u32 chk_spot_id = mWarpParam[i].mSpotId;
            if (chk_spot_id == 0 && mWarpParam[i].mStageNo != 0) {
                if (!static_cast<sAreaExt*>(sArea::getInstance())->isExistStage(mWarpParam[i].mStageNo)) {
                    cStageToSpot* pData = sGame::getInstance()->getStageToSpot(mWarpParam[i].mStageNo);
                    if (pData != nullptr) {
                        chk_spot_id = pData->mSpotId;
                    }
                }
            }
            if (chk_spot_id != 0) {
                rGUIMessage* const r_msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSpotName();
                if (r_msg != nullptr) {
                    MtStringEx<64> spot_msg_name;
                    spot_msg_name.format("SPOT_NAME_%d", chk_spot_id);
                    const rGUIMessage::INDEX* const r_msg_index = r_msg->getIndex(spot_msg_name);
                    if (r_msg_index != nullptr) {
                        mWarpParam[i].mSpotMessId = r_msg_index->index;
                    }
                }
            }
            mWarpNum++;
        }
    }
    uOmModel* puom = mpModel;
    if (puom != nullptr) {
        s32 type = 0;
        if (mWarpNum == 0) {
            type = 1;
        }
        puom->setTouchType(static_cast<nDDOModel::TOUCH_TYPE>(type));
        updateDispKey();
    }
}

__attribute__((weak)) void cpOmWarp::move() {
    DDON_STUB("cpOmWarp::move")
    /* stub */
}

void cpOmWarp::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (this->cpOmBase::mpTouchUnit != nullptr) {
        if (!this->cpOmBase::mpTouchUnit->isEnable()) {
            this->cpOmBase::mpTouchUnit = nullptr;
        }
    }
    if (mpGUISingleton != nullptr) {
        if (!mpGUISingleton->isEnable()) {
            mpGUISingleton = nullptr;
        }
    }
    if (mpTouchUnit != nullptr) {
        if (!mpTouchUnit->isEnable()) {
            mpTouchUnit = nullptr;
        }
    }
}

void cpOmWarp::getStageName(MtString& stgName, u8& recLv, const cpOmWarp::stWarpParam* param) {
    if (param == nullptr) {
        return;
    }
    if (IsUseSpotName(*param)) {
        rGUIMessage* const r_msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSpotName();
        if (r_msg != nullptr) {
            stgName = r_msg->getMessage(param->mSpotMessId);
        }
    } else {
        if (!static_cast<sAreaExt*>(sArea::getInstance())->isExistStage(param->mStageNo)) {
            cStageToSpot* pData = sGame::getInstance()->getStageToSpot(param->mStageNo);
            if (pData != nullptr) {
                rGUIMessage* const r_msg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSpotName();
                if (r_msg != nullptr) {
                    stgName = r_msg->getMessage(param->mSpotMessId);
                }
                recLv = pData->mRecommendLevel;
            }
            return;
        }
        stgName = cGUIUtility::GetStageName(param->mStageNo);
    }
    recLv = static_cast<sAreaExt*>(sArea::getInstance())->getRecommendLevel(param->mStageNo);
}

void cpOmWarp::jumpStage(u32 stageNo, u32 startPos) {
    if (sArea::getInstance()->mpArea[2] == nullptr) {
        return;
    }
    if (sGame::getInstance()->mStageNo == static_cast<int>(stageNo)) {
        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestWarp(static_cast<s32>(startPos), 3u);
    } else {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEnableStageJumpSce(static_cast<s32>(stageNo))) {
            if (static_cast<sAreaExt*>(sArea::getInstance())->isExistStage(static_cast<s32>(stageNo))) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setLoadingAreaNo(static_cast<s32>(stageNo), static_cast<s32>(startPos), false);
                static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestStageJump(static_cast<s32>(stageNo), startPos, 0u, false);
            }
        }
    }
}

__attribute__((weak)) void cpOmWarp::setTouch(uDDOModel* pUnit) {
    DDON_STUB("cpOmWarp::setTouch")
    /* stub */
}

void cpOmWarp::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpModel == nullptr) {
        return;
    }
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mRno = 0;
}

void cpOmWarp::cancelTouch() {
    if (mpModel == nullptr) {
        return;
    }
    mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mRno = 0;
}

__attribute__((weak)) void cpOmWarp::updateDispKey() {
    DDON_STUB("cpOmWarp::updateDispKey")
    /* stub */
}

bool cpOmWarp::IsValidWarpParam(const cpOmWarp::stWarpParam& warpParam) {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return false;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return false;
    }
    if (warpParam.mStageNo == 0 && warpParam.mSpotId == 0) {
        return false;
    }
    if (warpParam.mQuestNo == 0 || warpParam.mFlagNo == 0) {
        return true;
    }
    bool is_valid = sOmManager::getInstance()->isQuestFlag(pctrl, warpParam.mFlagNo, nQuest::QUEST_ID(warpParam.mQuestNo));
    return is_valid;
}

const cpOmWarp::stWarpParam* cpOmWarp::getWarpParam(u32 warpIndex) const {
    if (warpIndex < mWarpNum) {
        return &mWarpParam[warpIndex];
    } else {
        return nullptr;
    }
}

bool cpOmWarp::isEnableStageJump() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        if (mWarpNum == 0) {
            return true;
        }
    } else {
        if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEnableStageJump(false)) {
            reqText(0u, 138u, 0u);
            return false;
        } else {
            return true;
        }
    }
    u32 i = 0;
    do {
        if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEnableStageJumpSce(static_cast<s32>(mWarpParam[i].mStageNo))) {
            reqText(0u, 373u, 0u);
            return false;
        }
        i += 1u;
    } while (i < mWarpNum);
    return true;
}

MtObject* cpOmWarp::MyDTI::newInstance() const {
    return new (16u) cpOmWarp;
}

cpOmAloneWarp::~cpOmAloneWarp() {
}

const MtDTI& cpOmWeatherNews::getDTI() const {
    return cpOmWeatherNews::DTI;
}

void* cpOmWeatherNews::operator new(size_t sz, u32 align) {
    return cpOmWeatherNews::getAllocator()->memAlloc(sz, align, cpOmWeatherNews::DTI.getID());
}

cpOmWeatherNews::cpOmWeatherNews() {
    mpGMDRes = nullptr;
    mIsOtenkiMotion = false;
    mRno = 0;
}

void cpOmWeatherNews::kill() {
    if (mpModel != nullptr) {
        mpModel->uDDOModel::requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_NONE);
    }
    mpModel = nullptr;
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
}

__attribute__((weak)) void cpOmWeatherNews::move() {
    DDON_STUB("cpOmWeatherNews::move")
    /* stub */
}

void cpOmWeatherNews::setTouch(uDDOModel* pUnit) {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr || pUnit == nullptr) {
        return;
    }
    if (!isCanTouch(pUnit)) {
        return;
    }
    if (mpTouchUnit != nullptr || mpTouchUnit == pUnit) {
        mRno = RNO_END;
        return;
    }
    mpTouchUnit = pUnit;
    mRno = RNO_REQ_SERVER;
}

void cpOmWeatherNews::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpModel == nullptr) {
        return;
    }
    mpTouchUnit = nullptr;
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mRno = 1;
}

MtObject* cpOmWeatherNews::MyDTI::newInstance() const {
    return new (16u) cpOmWeatherNews;
}

inline cpOmBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmBase::MyDTI cpOmBase::DTI("cpOmBase", &::cpComponent::DTI, 240ul, 0u, 0u);

inline cpOmBaseEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmBaseEx::MyDTI cpOmBaseEx::DTI("cpOmBaseEx", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmOldDoor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOldDoor::MyDTI cpOmOldDoor::DTI("cpOmOldDoor", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmOldSw::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOldSw::MyDTI cpOmOldSw::DTI("cpOmOldSw", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmMoveFloor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmMoveFloor::MyDTI cpOmMoveFloor::DTI("cpOmMoveFloor", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmMoveWall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmMoveWall::MyDTI cpOmMoveWall::DTI("cpOmMoveWall", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmJukeBox::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmJukeBox::MyDTI cpOmJukeBox::DTI("cpOmJukeBox", &::cpOmBase::DTI, 384ul, 0u, 0u);

inline cpOmTegakariChk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmTegakariChk::MyDTI cpOmTegakariChk::DTI("cpOmTegakariChk", &::cpOmBase::DTI, 272ul, 0u, 0u);

inline cpOmWeatherNews::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmWeatherNews::MyDTI cpOmWeatherNews::DTI("cpOmWeatherNews", &::cpOmBase::DTI, 272ul, 0u, 0u);

inline cpOmNav::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmNav::MyDTI cpOmNav::DTI("cpOmNav", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmHakuryuu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmHakuryuu::MyDTI cpOmHakuryuu::DTI("cpOmHakuryuu", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmBowlOfLife::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmBowlOfLife::MyDTI cpOmBowlOfLife::DTI("cpOmBowlOfLife", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmMotionSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmMotionSet::MyDTI cpOmMotionSet::DTI("cpOmMotionSet", &::cpOmBase::DTI, 272ul, 0u, 0u);

inline cpOmMelgoda::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmMelgoda::MyDTI cpOmMelgoda::DTI("cpOmMelgoda", &::cpOmBase::DTI, 288ul, 0u, 0u);

inline cpOmShip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmShip::MyDTI cpOmShip::DTI("cpOmShip", &::cpOmBase::DTI, 288ul, 0u, 0u);

inline cpOmFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmFall::MyDTI cpOmFall::DTI("cpOmFall", &::cpOmBase::DTI, 320ul, 0u, 0u);

inline cpOmRange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmRange::MyDTI cpOmRange::DTI("cpOmRange", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmText::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmText::MyDTI cpOmText::DTI("cpOmText", &::cpOmBase::DTI, 272ul, 0u, 0u);

inline cpOmWall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmWall::MyDTI cpOmWall::DTI("cpOmWall", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmElfSW::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmElfSW::MyDTI cpOmElfSW::DTI("cpOmElfSW", &::cpOmBase::DTI, 272ul, 0u, 0u);

inline cpOmCarrying::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmCarrying::MyDTI cpOmCarrying::DTI("cpOmCarrying", &::cpOmBase::DTI, 240ul, 0u, 0u);

inline cpOmCarrying::ActWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmCarrying::ActWait::MyDTI cpOmCarrying::ActWait::DTI("cpOmCarrying::ActWait", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmCarrying::ActCatch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmCarrying::ActCatch::MyDTI cpOmCarrying::ActCatch::DTI("cpOmCarrying::ActCatch", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmCarrying::ActThrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmCarrying::ActThrow::MyDTI cpOmCarrying::ActThrow::DTI("cpOmCarrying::ActThrow", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmCarrying::ActPut::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmCarrying::ActPut::MyDTI cpOmCarrying::ActPut::DTI("cpOmCarrying::ActPut", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmCarrying::ActDrop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmCarrying::ActDrop::MyDTI cpOmCarrying::ActDrop::DTI("cpOmCarrying::ActDrop", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmCarrying::ActVanish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmCarrying::ActVanish::MyDTI cpOmCarrying::ActVanish::DTI("cpOmCarrying::ActVanish", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmLever::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmLever::MyDTI cpOmLever::DTI("cpOmLever", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmLever::ActWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmLever::ActWait::MyDTI cpOmLever::ActWait::DTI("cpOmLever::ActWait", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmLever::ActTouch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmLever::ActTouch::MyDTI cpOmLever::ActTouch::DTI("cpOmLever::ActTouch", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmLever::ActPull::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmLever::ActPull::MyDTI cpOmLever::ActPull::DTI("cpOmLever::ActPull", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmLever::ActPulled::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmLever::ActPulled::MyDTI cpOmLever::ActPulled::DTI("cpOmLever::ActPulled", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmDelivery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmDelivery::MyDTI cpOmDelivery::DTI("cpOmDelivery", &::cpOmBase::DTI, 240ul, 0u, 0u);

inline cpOmDelivery::ActWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmDelivery::ActWait::MyDTI cpOmDelivery::ActWait::DTI("cpOmDelivery::ActWait", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmDelivery::ActTouch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmDelivery::ActTouch::MyDTI cpOmDelivery::ActTouch::DTI("cpOmDelivery::ActTouch", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmNoticeBorad::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmNoticeBorad::MyDTI cpOmNoticeBorad::DTI("cpOmNoticeBorad", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmNoticeBorad::ActWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmNoticeBorad::ActWait::MyDTI cpOmNoticeBorad::ActWait::DTI("cpOmNoticeBorad::ActWait", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmNoticeBorad::ActTouch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmNoticeBorad::ActTouch::MyDTI cpOmNoticeBorad::ActTouch::DTI("cpOmNoticeBorad::ActTouch", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmEventBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmEventBoard::MyDTI cpOmEventBoard::DTI("cpOmEventBoard", &::cpOmBase::DTI, 240ul, 0u, 0u);

inline cpOmEventBoard::ActWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmEventBoard::ActWait::MyDTI cpOmEventBoard::ActWait::DTI("cpOmEventBoard::ActWait", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmEventBoard::ActTouch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmEventBoard::ActTouch::MyDTI cpOmEventBoard::ActTouch::DTI("cpOmEventBoard::ActTouch", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmHeal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmHeal::MyDTI cpOmHeal::DTI("cpOmHeal", &::cpOmBase::DTI, 272ul, 0u, 0u);

inline cpOmBath::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmBath::MyDTI cpOmBath::DTI("cpOmBath", &::cpOmBase::DTI, 272ul, 0u, 0u);

inline cpOmMapErase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmMapErase::MyDTI cpOmMapErase::DTI("cpOmMapErase", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmGate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmGate::MyDTI cpOmGate::DTI("cpOmGate", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmSpa::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmSpa::MyDTI cpOmSpa::DTI("cpOmSpa", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmRim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmRim::MyDTI cpOmRim::DTI("cpOmRim", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmRim::ActWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmRim::ActWait::MyDTI cpOmRim::ActWait::DTI("cpOmRim::ActWait", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmRim::ActTouch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmRim::ActTouch::MyDTI cpOmRim::ActTouch::DTI("cpOmRim::ActTouch", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmBreak::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmBreak::MyDTI cpOmBreak::DTI("cpOmBreak", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmBreak::ActWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmBreak::ActWait::MyDTI cpOmBreak::ActWait::DTI("cpOmBreak::ActWait", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmBreak::ActBreak::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmBreak::ActBreak::MyDTI cpOmBreak::ActBreak::DTI("cpOmBreak::ActBreak", &::cAction::DTI, 40ul, 0u, 0u);

inline cpOmRanking::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmRanking::MyDTI cpOmRanking::DTI("cpOmRanking", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmDoor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmDoor::MyDTI cpOmDoor::DTI("cpOmDoor", &::cpOmBase::DTI, 304ul, 0u, 0u);

inline cpOmWarehouse::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmWarehouse::MyDTI cpOmWarehouse::DTI("cpOmWarehouse", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmKeep::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmKeep::MyDTI cpOmKeep::DTI("cpOmKeep", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmLadder::MyDTI cpOmLadder::DTI("cpOmLadder", &::cpComponent::DTI, 216ul, 0u, 0u);

inline cpOmLadderEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmLadderEx::MyDTI cpOmLadderEx::DTI("cpOmLadderEx", &::cpOmLadder::DTI, 432ul, 0u, 0u);

inline cpOmBadStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmBadStatus::MyDTI cpOmBadStatus::DTI("cpOmBadStatus", &::cpOmBase::DTI, 304ul, 0u, 0u);

inline cpOmBreakTarget::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmBreakTarget::MyDTI cpOmBreakTarget::DTI("cpOmBreakTarget", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmFxBlock::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmFxBlock::MyDTI cpOmFxBlock::DTI("cpOmFxBlock", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmErosionBlock::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmErosionBlock::MyDTI cpOmErosionBlock::DTI("cpOmErosionBlock", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmEXM::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmEXM::MyDTI cpOmEXM::DTI("cpOmEXM", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmFeed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmFeed::MyDTI cpOmFeed::DTI("cpOmFeed", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmPlPowerUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmPlPowerUp::MyDTI cpOmPlPowerUp::DTI("cpOmPlPowerUp", &::cpOmBase::DTI, 288ul, 0u, 0u);

inline cpOmWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmWarp::MyDTI cpOmWarp::DTI("cpOmWarp", &::cpOmBaseEx::DTI, 512ul, 0u, 0u);

inline cpOmAloneWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmAloneWarp::MyDTI cpOmAloneWarp::DTI("cpOmAloneWarp", &::cpOmWarp::DTI, 512ul, 0u, 0u);

inline cpOmOneWay::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOneWay::MyDTI cpOmOneWay::DTI("cpOmOneWay", &::cpOmBase::DTI, 256ul, 0u, 0u);

inline cpOmClanQuestBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmClanQuestBoard::MyDTI cpOmClanQuestBoard::DTI("cpOmClanQuestBoard", &::cpOmBase::DTI, 256ul, 0u, 0u);

