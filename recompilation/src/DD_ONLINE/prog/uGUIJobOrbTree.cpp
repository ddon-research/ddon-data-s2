// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIJobOrbTree.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/JobMaster.h"
#include "Protocol/PacketData/JobOrbTree.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cAcquirementData.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cEfcHandle.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rEffectProvider.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIJobSelectCommon.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIJobOrbTree::getDTI() const {
    return uGUIJobOrbTree::DTI;
}

uGUIJobOrbTree::uGUIJobOrbTree() : uGUIBase(0u, false), mpGUIRes(nullptr), mpSoundRes(nullptr), mpEffectRes(nullptr), mFlowId(FLOW_NONE), mFlowIdNext(FLOW_NONE), mRequestFlag(0u), mRequestJobId(0u), mNextRequestJobId(0u), mElementId(0u), mIsLoading(false), mIsGetOrb(false), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpTreeCtrl(nullptr), mpJobSelect(nullptr), mpSystemMsg(nullptr) {
    setEndType(ENDTYPE_EXIT);
    for (u32 i = 0; i < 10; i++) {
        mElementList[i].setAutoDelete(true);
        mQuestIdList[i].setAutoDelete(true);
    }
    setArcTag(rArchiveListArray::convTagId("uGUIJobOrbTree"), 0, false);
    static_cast<sGUIExt*>(sGUI::getInstance())->setSpUIF(sGUIExt::SPUIF_DOGMAORB);
}

uGUIJobOrbTree::~uGUIJobOrbTree() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    if (mpEffectRes != nullptr) {
        mpEffectRes->release();
        mpEffectRes = nullptr;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEffectHandle, 4u);
    static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF = static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF & 0xFFFFFFFEu;
}

void uGUIJobOrbTree::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIJobOrbTree::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_DOGMAORB_20_GUI"), 129u, 1461204400l))) != nullptr) {
            if (mpSoundRes == nullptr) {
                if ((mpSoundRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_ORB_SRQR"), 129u, 0l))) != nullptr) {
                    if (mpEffectRes == nullptr) {
                        if ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI002_EPV"), 129u, 0l))) != nullptr) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                                if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                                    if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                        return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                                    }
                                }
                            }
                        }
                    } else {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                                if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                    return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                                }
                            }
                        }
                    }
                }
            } else {
                if (mpEffectRes == nullptr) {
                    if ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI002_EPV"), 129u, 0l))) != nullptr) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                                if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                    return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                                }
                            }
                        }
                    }
                } else {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (mpSoundRes == nullptr) {
            if ((mpSoundRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_ORB_SRQR"), 129u, 0l))) != nullptr) {
                if (mpEffectRes == nullptr) {
                    if ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI002_EPV"), 129u, 0l))) != nullptr) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                                if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                    return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                                }
                            }
                        }
                    }
                } else {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                            }
                        }
                    }
                }
            }
        } else {
            if (mpEffectRes == nullptr) {
                if ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI002_EPV"), 129u, 0l))) != nullptr) {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                            }
                        }
                    }
                }
            } else {
                if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                            return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                        }
                    }
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void uGUIJobOrbTree::setup() {
    DDON_STUB("uGUIJobOrbTree::setup")
    /* stub */
}

void uGUIJobOrbTree::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->setChatAlpha(1.0f);
    if (mpJobSelect != nullptr) {
        mpJobSelect->kill();
        mpJobSelect = nullptr;
    }
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEffectHandle, 4u);
    if (mIsGetOrb) {
        sQuestManagerExt::getInstance()->notifyDogmaOrb();
    }
    this->uGUIBase::kill();
}

void uGUIJobOrbTree::move() {
    this->uGUIBase::move();
}

void uGUIJobOrbTree::updatePtr() {
    nDDOUtility::updateUnitPtr(&mpJobSelect);
    nDDOUtility::updateUnitPtr(&mpSystemMsg);
    static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtrArray(&mEffectHandle);
}

void uGUIJobOrbTree::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

void uGUIJobOrbTree::setFlowId(u32 flow_id) {
    // Approximate from the ELF
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    if (mpTreeCtrl == nullptr) {
        mList.mListCtrl.setEnableKey(false);
        uGUIBase* t0 = mList.mListCtrl.mpOwner;
        if (t0 == nullptr) {
            mList.mListCtrl.mIsAutoDispPointer = false;
            mList.mListCtrl.mPointerPrio = 10;
            switch (mFlowId - 2u) {
                case 0:
                {
                    setupJobList();
                    break;
                }
                case 2:
                {
                    if (mpDecideCtrl == nullptr) {
                        if (mpCancelCtrl == nullptr) {
                            if (mpTreeCtrl != nullptr) {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                        } else {
                            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                            if (mpTreeCtrl != nullptr) {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                        }
                    } else {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                        if (mpCancelCtrl == nullptr) {
                            if (mpTreeCtrl != nullptr) {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                        } else {
                            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                            if (mpTreeCtrl != nullptr) {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                        }
                    }
                    mList.mListCtrl.mIsAutoDispPointer = true;
                    mList.mListCtrl.mPointerPrio = 10;
                    break;
                }
                case 3:
                {
                    setupConfirm();
                    break;
                }
                case 4:
                {
                    setupGetAnimation();
                    break;
                }
                case 5:
                {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 35u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobOrbTree::updateExit);
                    break;
                }
                default:
                {
                    break;
                }
            }
        } else {
            u32 t1 = t0->getBasePointerPriority();
            mList.mListCtrl.mIsAutoDispPointer = false;
            mList.mListCtrl.mPointerPrio = t1;
            switch (mFlowId - 2u) {
                case 0:
                {
                    setupJobList();
                    break;
                }
                case 2:
                {
                    if (mpDecideCtrl != nullptr) {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                        if (mpCancelCtrl == nullptr) {
                            if (mpTreeCtrl == nullptr) {
                                u32 t2 = t0->getBasePointerPriority();
                            } else {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                                u32 t2 = t0->getBasePointerPriority();
                            }
                        } else {
                            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                            if (mpTreeCtrl == nullptr) {
                                u32 t2 = t0->getBasePointerPriority();
                            } else {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                                u32 t2 = t0->getBasePointerPriority();
                            }
                        }
                    } else {
                        if (mpCancelCtrl != nullptr) {
                            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                            if (mpTreeCtrl == nullptr) {
                                u32 t2 = t0->getBasePointerPriority();
                            } else {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                                u32 t2 = t0->getBasePointerPriority();
                            }
                        } else {
                            if (mpTreeCtrl != nullptr) {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                                u32 t2 = t0->getBasePointerPriority();
                            } else {
                                u32 t2 = t0->getBasePointerPriority();
                            }
                        }
                    }
                    mList.mListCtrl.mIsAutoDispPointer = true;
                    mList.mListCtrl.mPointerPrio = t0->getBasePointerPriority();
                    break;
                }
                case 3:
                {
                    setupConfirm();
                    break;
                }
                case 4:
                {
                    setupGetAnimation();
                    break;
                }
                case 5:
                {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 35u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobOrbTree::updateExit);
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    } else {
        mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF | 8u;
        mList.mListCtrl.setEnableKey(false);
        uGUIBase* t0 = mList.mListCtrl.mpOwner;
        if (t0 == nullptr) {
            mList.mListCtrl.mIsAutoDispPointer = false;
            mList.mListCtrl.mPointerPrio = 10;
            switch (mFlowId - 2u) {
                case 0:
                {
                    setupJobList();
                    break;
                }
                case 2:
                {
                    if (mpDecideCtrl == nullptr) {
                        if (mpCancelCtrl == nullptr) {
                            if (mpTreeCtrl != nullptr) {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                        } else {
                            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                            if (mpTreeCtrl != nullptr) {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                        }
                    } else {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                        if (mpCancelCtrl == nullptr) {
                            if (mpTreeCtrl != nullptr) {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                        } else {
                            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                            if (mpTreeCtrl != nullptr) {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                        }
                    }
                    mList.mListCtrl.mIsAutoDispPointer = true;
                    mList.mListCtrl.mPointerPrio = 10;
                    break;
                }
                case 3:
                {
                    setupConfirm();
                    break;
                }
                case 4:
                {
                    setupGetAnimation();
                    break;
                }
                case 5:
                {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 35u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobOrbTree::updateExit);
                    break;
                }
                default:
                {
                    break;
                }
            }
        } else {
            u32 t1 = t0->getBasePointerPriority();
            mList.mListCtrl.mIsAutoDispPointer = false;
            mList.mListCtrl.mPointerPrio = t1;
            switch (mFlowId - 2u) {
                case 0:
                {
                    setupJobList();
                    break;
                }
                case 2:
                {
                    if (mpDecideCtrl != nullptr) {
                        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                        if (mpCancelCtrl == nullptr) {
                            if (mpTreeCtrl == nullptr) {
                                u32 t2 = t0->getBasePointerPriority();
                            } else {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                                u32 t2 = t0->getBasePointerPriority();
                            }
                        } else {
                            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                            if (mpTreeCtrl == nullptr) {
                                u32 t2 = t0->getBasePointerPriority();
                            } else {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                                u32 t2 = t0->getBasePointerPriority();
                            }
                        }
                    } else {
                        if (mpCancelCtrl != nullptr) {
                            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                            if (mpTreeCtrl == nullptr) {
                                u32 t2 = t0->getBasePointerPriority();
                            } else {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                                u32 t2 = t0->getBasePointerPriority();
                            }
                        } else {
                            if (mpTreeCtrl != nullptr) {
                                mpTreeCtrl->mCtrlF = mpTreeCtrl->mCtrlF & 0xFFFFFFF7u;
                                u32 t2 = t0->getBasePointerPriority();
                            } else {
                                u32 t2 = t0->getBasePointerPriority();
                            }
                        }
                    }
                    mList.mListCtrl.mIsAutoDispPointer = true;
                    mList.mListCtrl.mPointerPrio = t0->getBasePointerPriority();
                    break;
                }
                case 3:
                {
                    setupConfirm();
                    break;
                }
                case 4:
                {
                    setupGetAnimation();
                    break;
                }
                case 5:
                {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 35u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobOrbTree::updateExit);
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
}

void uGUIJobOrbTree::moveInput() {
    if (mFlowId != 4) {
        return;
    }
    mList.mListCtrl.executeCtrl();
    if (mpTreeCtrl != nullptr) {
        mpTreeCtrl->execute();
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl == nullptr) {
        return;
    }
    mpCancelCtrl->execute();
}

void uGUIJobOrbTree::moveEvent() {
    if (!mList.mListCtrl.moveEvent()) {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                setFlowId(5u);
                return;
            }
            case 1:
            {
                if (mFlowId == 4) {
                    setFlowId(2u);
                    return;
                }
                break;
            }
            case 2:
            {
                adjustTreeCursor();
                return;
            }
            case 3:
            {
                u32 v0_0 = mList.mListCtrl.mInfoArray.mLength;
                if (v0_0 != 0) {
                    MtObject* * v0_1 = mList.mListCtrl.mInfoArray.mpArray;
                    for (unsigned int i0_3 = 0;;) {
                        if (v0_1[i0_3] != nullptr) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[i0_3]) + 33)) != 0) {
                                mList.mListCtrl.setListPos(i0_3, false);
                                adjustTreeCursor();
                                return;
                            }
                        }
                        if ((i0_3 + 1u) < v0_0) {
                            i0_3 = i0_3 + 1u;
                        } else {
                            break;
                        }
                    }
                }
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        adjustTreeCursor();
        return;
    }
}

__attribute__((weak)) void uGUIJobOrbTree::updateMove() {
    DDON_STUB("uGUIJobOrbTree::updateMove")
    /* stub */
}

void uGUIJobOrbTree::updateExit() {
    end();
}

__attribute__((weak)) void uGUIJobOrbTree::setupJobList() {
    DDON_STUB("uGUIJobOrbTree::setupJobList")
    /* stub */
}

__attribute__((weak)) void uGUIJobOrbTree::updateJobList() {
    DDON_STUB("uGUIJobOrbTree::updateJobList")
    /* stub */
}

void uGUIJobOrbTree::initJob(u32 job_id) {
    mJob.mJobId = job_id;
    cGUIObjMessage* t0 = mJob.mpObjMsgName;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(job_id), 0u, false);
    const cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(sContextManager::getInstance()->getContextMyPlayer());
    if (pPlInfo != nullptr) {
        cGUIObjMessage* t1 = mJob.mpObjMsgLvUnit;
        setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21u), 0u, false);
        const u32 job_lv = pPlInfo->getLevelJob(static_cast<unsigned char>(job_id));
        if (static_cast<unsigned short>(job_lv) != 0) {
            mTempStr.format("%d", static_cast<unsigned short>(job_lv));
            setObjectMessage(static_cast<cGUIObject*>(mJob.mpObjMsgLv), &mTempStr.mStr[0], 0u, false);
            mJob.mIcon.set(job_id);
            static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(job_id);
            setupPercent();
        } else {
            cGUIObjMessage* t3 = mJob.mpObjMsgLv;
            setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 41u), 0u, false);
            mJob.mIcon.set(job_id);
            static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(job_id);
            setupPercent();
        }
    } else {
        mJob.mIcon.set(job_id);
        static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(job_id);
        setupPercent();
    }
}

__attribute__((weak)) void uGUIJobOrbTree::setupPercent() {
    DDON_STUB("uGUIJobOrbTree::setupPercent")
    /* stub */
}

__attribute__((weak)) void uGUIJobOrbTree::setupExplain(uGUIJobOrbTree::cSphereInfo* pInfo) {
    DDON_STUB("uGUIJobOrbTree::setupExplain")
    /* stub */
}

void uGUIJobOrbTree::hideExplain() {
    if (mExp.mpInstAnimOrb != nullptr) {
        mExp.mpInstAnimOrb->setVisible(false);
    }
    if (mExp.mpInstAnimExp != nullptr) {
        mExp.mpInstAnimExp->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mExp.mpObjMsgOrb), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mExp.mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mExp.mpObjMsgExplain), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mExp.mpObjMsgTotalLevel00), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mExp.mpObjMsgTotalLevel01), "", 0u, false);
    mExp.mDispElementId = 0;
}

__attribute__((weak)) void uGUIJobOrbTree::setupTree() {
    DDON_STUB("uGUIJobOrbTree::setupTree")
    /* stub */
}

__attribute__((weak)) void uGUIJobOrbTree::checkEnable() {
    DDON_STUB("uGUIJobOrbTree::checkEnable")
    /* stub */
}

__attribute__((weak)) void uGUIJobOrbTree::setupLine() {
    DDON_STUB("uGUIJobOrbTree::setupLine")
    /* stub */
}

__attribute__((weak)) void uGUIJobOrbTree::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIJobOrbTree::setupListItem")
    /* stub */
}

__attribute__((weak)) void uGUIJobOrbTree::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    DDON_STUB("uGUIJobOrbTree::hideListItem")
    /* stub */
}

__attribute__((weak)) void uGUIJobOrbTree::adjustTreeCursor() {
    DDON_STUB("uGUIJobOrbTree::adjustTreeCursor")
    /* stub */
}

void uGUIJobOrbTree::setupConfirm() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cSphereInfo* pInfo = static_cast<cSphereInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                const CJobOrbDevoteElement* pData = pInfo->mpData;
                if (pData != nullptr) {
                    t0->mMsgAnalyzeAutoClear = false;
                    if (pData->m_ucOrbRewardType != 19) {
                        if (pData->m_ucOrbRewardType == 27) {
                            t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(mJob.mJobId, pData->m_unParamID));
                            mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                            uGUISystemMsg* t1 = mpSystemMsg;
                            t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                            uGUISystemMsg* t2 = mpSystemMsg;
                            t2->mMode = 2;
                            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            uGUISystemMsg* t3 = mpSystemMsg;
                            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpSystemMsg->setDefaultChoicePos(1, -1);
                            mpSystemMsg->setCancelChoicePos(1, -1);
                            sUnit* t4 = sUnit::getInstance();
                            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                        } else {
                            if (pData->m_ucOrbRewardType == 26) {
                                t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pData->m_unParamID));
                                mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                                uGUISystemMsg* t1 = mpSystemMsg;
                                t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                                uGUISystemMsg* t2 = mpSystemMsg;
                                t2->mMode = 2;
                                t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                uGUISystemMsg* t3 = mpSystemMsg;
                                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                mpSystemMsg->setDefaultChoicePos(1, -1);
                                mpSystemMsg->setCancelChoicePos(1, -1);
                                sUnit* t4 = sUnit::getInstance();
                                t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                            } else {
                                const u32 t5 = pData->m_unParamValue;
                                t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], static_cast<u32>(pData->m_ucOrbRewardType - 1)));
                                if (t5 != 0) {
                                    mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unParamValue));
                                    mpSystemMsg->setMsgAnalyzerWork(2u, static_cast<s32>(pData->m_unRequireOrb));
                                    uGUISystemMsg* t6 = mpSystemMsg;
                                    t6->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u), -1);
                                    uGUISystemMsg* t2 = mpSystemMsg;
                                    t2->mMode = 2;
                                    t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    uGUISystemMsg* t3 = mpSystemMsg;
                                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpSystemMsg->setDefaultChoicePos(1, -1);
                                    mpSystemMsg->setCancelChoicePos(1, -1);
                                    sUnit* t4 = sUnit::getInstance();
                                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                                } else {
                                    mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                                    uGUISystemMsg* t1 = mpSystemMsg;
                                    t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                                    uGUISystemMsg* t2 = mpSystemMsg;
                                    t2->mMode = 2;
                                    t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    uGUISystemMsg* t3 = mpSystemMsg;
                                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpSystemMsg->setDefaultChoicePos(1, -1);
                                    mpSystemMsg->setCancelChoicePos(1, -1);
                                    sUnit* t4 = sUnit::getInstance();
                                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                                }
                            }
                        }
                    } else {
                        t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pData->m_unParamID));
                        mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                        uGUISystemMsg* t1 = mpSystemMsg;
                        t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                        uGUISystemMsg* t2 = mpSystemMsg;
                        t2->mMode = 2;
                        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        uGUISystemMsg* t3 = mpSystemMsg;
                        t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        mpSystemMsg->setDefaultChoicePos(1, -1);
                        mpSystemMsg->setCancelChoicePos(1, -1);
                        sUnit* t4 = sUnit::getInstance();
                        t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                    }
                } else {
                    t0->mMode = 2;
                    t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t3 = mpSystemMsg;
                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpSystemMsg->setDefaultChoicePos(1, -1);
                    mpSystemMsg->setCancelChoicePos(1, -1);
                    sUnit* t4 = sUnit::getInstance();
                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                }
            } else {
                t0->mMode = 2;
                t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t3 = mpSystemMsg;
                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpSystemMsg->setDefaultChoicePos(1, -1);
                mpSystemMsg->setCancelChoicePos(1, -1);
                sUnit* t4 = sUnit::getInstance();
                t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
            }
        } else {
            t0->mMode = 2;
            t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t3 = mpSystemMsg;
            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->setDefaultChoicePos(1, -1);
            mpSystemMsg->setCancelChoicePos(1, -1);
            sUnit* t4 = sUnit::getInstance();
            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
        }
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cSphereInfo* pInfo = static_cast<cSphereInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                const CJobOrbDevoteElement* pData = pInfo->mpData;
                if (pData != nullptr) {
                    t0->mMsgAnalyzeAutoClear = false;
                    if (pData->m_ucOrbRewardType != 19) {
                        if (pData->m_ucOrbRewardType == 27) {
                            t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(mJob.mJobId, pData->m_unParamID));
                            mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                            uGUISystemMsg* t1 = mpSystemMsg;
                            t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                            uGUISystemMsg* t2 = mpSystemMsg;
                            t2->mMode = 2;
                            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            uGUISystemMsg* t3 = mpSystemMsg;
                            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpSystemMsg->setDefaultChoicePos(1, -1);
                            mpSystemMsg->setCancelChoicePos(1, -1);
                            sUnit* t4 = sUnit::getInstance();
                            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                        } else {
                            if (pData->m_ucOrbRewardType == 26) {
                                t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pData->m_unParamID));
                                mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                                uGUISystemMsg* t1 = mpSystemMsg;
                                t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                                uGUISystemMsg* t2 = mpSystemMsg;
                                t2->mMode = 2;
                                t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                uGUISystemMsg* t3 = mpSystemMsg;
                                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                mpSystemMsg->setDefaultChoicePos(1, -1);
                                mpSystemMsg->setCancelChoicePos(1, -1);
                                sUnit* t4 = sUnit::getInstance();
                                t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                            } else {
                                const u32 t5 = pData->m_unParamValue;
                                t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], static_cast<u32>(pData->m_ucOrbRewardType - 1)));
                                if (t5 != 0) {
                                    mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unParamValue));
                                    mpSystemMsg->setMsgAnalyzerWork(2u, static_cast<s32>(pData->m_unRequireOrb));
                                    uGUISystemMsg* t6 = mpSystemMsg;
                                    t6->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u), -1);
                                    uGUISystemMsg* t2 = mpSystemMsg;
                                    t2->mMode = 2;
                                    t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    uGUISystemMsg* t3 = mpSystemMsg;
                                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpSystemMsg->setDefaultChoicePos(1, -1);
                                    mpSystemMsg->setCancelChoicePos(1, -1);
                                    sUnit* t4 = sUnit::getInstance();
                                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                                } else {
                                    mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                                    uGUISystemMsg* t1 = mpSystemMsg;
                                    t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                                    uGUISystemMsg* t2 = mpSystemMsg;
                                    t2->mMode = 2;
                                    t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    uGUISystemMsg* t3 = mpSystemMsg;
                                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpSystemMsg->setDefaultChoicePos(1, -1);
                                    mpSystemMsg->setCancelChoicePos(1, -1);
                                    sUnit* t4 = sUnit::getInstance();
                                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                                }
                            }
                        }
                    } else {
                        t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pData->m_unParamID));
                        mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                        uGUISystemMsg* t1 = mpSystemMsg;
                        t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                        uGUISystemMsg* t2 = mpSystemMsg;
                        t2->mMode = 2;
                        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        uGUISystemMsg* t3 = mpSystemMsg;
                        t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        mpSystemMsg->setDefaultChoicePos(1, -1);
                        mpSystemMsg->setCancelChoicePos(1, -1);
                        sUnit* t4 = sUnit::getInstance();
                        t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                    }
                } else {
                    t0->mMode = 2;
                    t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t3 = mpSystemMsg;
                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpSystemMsg->setDefaultChoicePos(1, -1);
                    mpSystemMsg->setCancelChoicePos(1, -1);
                    sUnit* t4 = sUnit::getInstance();
                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                }
            } else {
                t0->mMode = 2;
                t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t3 = mpSystemMsg;
                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpSystemMsg->setDefaultChoicePos(1, -1);
                mpSystemMsg->setCancelChoicePos(1, -1);
                sUnit* t4 = sUnit::getInstance();
                t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
            }
        } else {
            t0->mMode = 2;
            t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t3 = mpSystemMsg;
            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->setDefaultChoicePos(1, -1);
            mpSystemMsg->setCancelChoicePos(1, -1);
            sUnit* t4 = sUnit::getInstance();
            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
        }
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

__attribute__((weak)) void uGUIJobOrbTree::updateConfirm() {
    DDON_STUB("uGUIJobOrbTree::updateConfirm")
    /* stub */
}

__attribute__((weak)) void uGUIJobOrbTree::setupGetAnimation() {
    DDON_STUB("uGUIJobOrbTree::setupGetAnimation")
    /* stub */
}

void uGUIJobOrbTree::requestNotice() {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
            const CJobOrbDevoteElement* pData = reinterpret_cast<const CDataJobOrbDevoteElement*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40));
            if (pData != nullptr) {
                const u8 t0 = pData->m_ucOrbRewardType;
                if (t0 != 19) {
                    if (t0 == 27) {
                        MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
                        sGUI* t2 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t2)->requestAnnounce(t1, 0u, static_cast<sGUIExt*>(t2)->getCustomSkillName(mJob.mJobId, pData->m_unParamID), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    } else {
                        if (t0 == 26) {
                            MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
                            sGUI* t4 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t4)->requestAnnounce(t3, 0u, static_cast<sGUIExt*>(t4)->getAbilityName(pData->m_unParamID), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        } else {
                            if (pData->m_unParamValue != 0) {
                                MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 19u);
                                mTempStr.format("%d", pData->m_unParamValue);
                                sGUI* t7 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t7)->requestAnnounce(t5, 0u, static_cast<sGUIExt*>(t7)->getMsgFromIdxInfo(mpGUIMsgs.elems[1], static_cast<u32>(t0 - 1)), &mTempStr.mStr[0], 0u, 0u, true);
                            } else {
                                MT_CTSTR t8 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
                                sGUI* t9 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t9)->requestAnnounce(t8, 0u, static_cast<sGUIExt*>(t9)->getMsgFromIdxInfo(mpGUIMsgs.elems[1], static_cast<u32>(t0 - 1)), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            }
                        }
                    }
                } else {
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
                    sGUI* t4 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t4)->requestAnnounce(t3, 0u, static_cast<sGUIExt*>(t4)->getAbilityName(pData->m_unParamID), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                }
            }
        }
    }
}

u32 uGUIJobOrbTree::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(0u);
    if (mList.mListCtrl.isVisiblePos()) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cSphereInfo* pInfo = static_cast<cSphereInfo*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                if (pInfo->mpData != nullptr) {
                    if (pInfo->mpData->m_bIsReleased) {
                        sGUI* t0 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 9u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        setInputEvent(2u);
                        return 0;
                    } else {
                        if (pInfo->mIsConnect) {
                            if (pInfo->mIsEnoughOrb) {
                                if (pInfo->mIsQuestClear) {
                                    setInputEvent(66u);
                                    return 1;
                                } else {
                                    sGUI* t3 = sGUI::getInstance();
                                    static_cast<sGUIExt*>(t3)->requestAnnounce(static_cast<sGUIExt*>(t3)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 28u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                                    setInputEvent(2u);
                                    return 0;
                                }
                            } else {
                                sGUI* t2 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 15u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                                setInputEvent(2u);
                                return 0;
                            }
                        } else {
                            sGUI* t1 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 27u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            setInputEvent(2u);
                            return 0;
                        }
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 3u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
        setInputEvent(68u);
        return 1;
    }
}

u32 uGUIJobOrbTree::evCtrlCancel(cControl::Message* msg) {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 5u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
    setInputEvent(67u);
    return 0;
}

__attribute__((weak)) u32 uGUIJobOrbTree::evCtrlAdjustCursor(cControl::Message* msg) {
    DDON_STUB("uGUIJobOrbTree::evCtrlAdjustCursor")
    return {};
}

u32 uGUIJobOrbTree::evCtrlWarpCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    if (!mList.mListCtrl.isVisiblePos()) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 3u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
        setInputEvent(69u);
    }
    return 0;
}

bool uGUIJobOrbTree::evCtrlScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            adjustTreeCursor();
            evCtrlDecide(static_cast<cControl::Message*>(nullptr));
            return false;
        }
    }
    return true;
}

void uGUIJobOrbTree::requestNext() {
    if (isRequest(REQ_FLAG_GET_JOB_ORB_TREE_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestGetJobOrbTreeList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_JOB_ORB_TREE_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackGetJobOrbTreeList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestGetJobOrbTreeList);
            mServerCommandStatus = cNetGameServer::COM_GET_JOB_ORB_TREE_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackGetJobOrbTreeList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_JOB_ORB_TREE_ELEMENT_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestGetJobOrbTreeElementList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_JOB_ORB_TREE_ELEMENT_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackGetJobOrbTreeElementList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestGetJobOrbTreeElementList);
            mServerCommandStatus = cNetGameServer::COM_GET_JOB_ORB_TREE_ELEMENT_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackGetJobOrbTreeElementList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_RELEASE_JOB_ORB_TREE_ELEMENT)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestReleaseJobOrbTreeElement);
            mServerCommandStatusRsv = cNetGameServer::COM_RELEASE_JOB_ORB_TREE_ELEMENT;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackReleaseJobOrbTreeElement);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestReleaseJobOrbTreeElement);
            mServerCommandStatus = cNetGameServer::COM_RELEASE_JOB_ORB_TREE_ELEMENT;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackReleaseJobOrbTreeElement);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setFlowId(mFlowIdNext);
    }
}

bool uGUIJobOrbTree::requestGetJobOrbTreeList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getJobOrbTreeList();
}

void uGUIJobOrbTree::callbackGetJobOrbTreeList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestNext();
}

bool uGUIJobOrbTree::requestGetJobOrbTreeElementList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getJobOrbTreeElementList(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 17584));
}

__attribute__((weak)) void uGUIJobOrbTree::callbackGetJobOrbTreeElementList() {
    DDON_STUB("uGUIJobOrbTree::callbackGetJobOrbTreeElementList")
    /* stub */
}

bool uGUIJobOrbTree::requestReleaseJobOrbTreeElement() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->releaseJobOrbTreeElement(mElementId);
}

void uGUIJobOrbTree::callbackReleaseJobOrbTreeElement() {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40)) != 0) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40)) + 40) = 1;
            }
        }
    }
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestNext();
    mIsGetOrb = true;
}

__attribute__((weak)) void uGUIJobOrbTree::callbackGetJobOrbTreeElementListEx() {
    DDON_STUB("uGUIJobOrbTree::callbackGetJobOrbTreeElementListEx")
    /* stub */
}

__attribute__((weak)) void uGUIJobOrbTree::setupReceivedElementList() {
    DDON_STUB("uGUIJobOrbTree::setupReceivedElementList")
    /* stub */
}

MtObject* uGUIJobOrbTree::MyDTI::newInstance() const {
    return new (16u) uGUIJobOrbTree;
}

const MtDTI& uGUIJobOrbTree::cSphereItem::getDTI() const {
    return uGUIJobOrbTree::cSphereItem::DTI;
}

MtObject* uGUIJobOrbTree::cSphereItem::MyDTI::newInstance() const {
    return new (16u) uGUIJobOrbTree::cSphereItem;
}

const MtDTI& uGUIJobOrbTree::cLineItem::getDTI() const {
    return uGUIJobOrbTree::cLineItem::DTI;
}

__attribute__((weak)) MtObject* uGUIJobOrbTree::cLineItem::MyDTI::newInstance() const {
    DDON_STUB("uGUIJobOrbTree::cLineItem::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIJobOrbTree::cSphereInfo::getDTI() const {
    return uGUIJobOrbTree::cSphereInfo::DTI;
}

__attribute__((weak)) MtObject* uGUIJobOrbTree::cSphereInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIJobOrbTree::cSphereInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIJobOrbTree::cLineInfo::getDTI() const {
    return uGUIJobOrbTree::cLineInfo::DTI;
}

MtObject* uGUIJobOrbTree::cLineInfo::MyDTI::newInstance() const {
    return new (16u) uGUIJobOrbTree::cLineInfo;
}

inline uGUIJobOrbTree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobOrbTree::MyDTI uGUIJobOrbTree::DTI("uGUIJobOrbTree", &::uGUIBase::DTI, 18800ul, 0u, 0u);

inline uGUIJobOrbTree::cSphereInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobOrbTree::cSphereInfo::MyDTI uGUIJobOrbTree::cSphereInfo::DTI("uGUIJobOrbTree::cSphereInfo", &::uGUIBase::cScrollListInfoBase::DTI, 128ul, 0u, 0u);

inline uGUIJobOrbTree::cSphereItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobOrbTree::cSphereItem::MyDTI uGUIJobOrbTree::cSphereItem::DTI("uGUIJobOrbTree::cSphereItem", &::uGUIBase::cScrollListItemBase::DTI, 352ul, 0u, 0u);

inline uGUIJobOrbTree::cLineInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobOrbTree::cLineInfo::MyDTI uGUIJobOrbTree::cLineInfo::DTI("uGUIJobOrbTree::cLineInfo", &::uGUIBase::cScrollListInfoBase::DTI, 96ul, 0u, 0u);

inline uGUIJobOrbTree::cLineItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobOrbTree::cLineItem::MyDTI uGUIJobOrbTree::cLineItem::DTI("uGUIJobOrbTree::cLineItem", &::uGUIBase::cScrollListItemBase::DTI, 720ul, 0u, 0u);

template MtTypedArray<uGUIJobOrbTree::cSphereInfo>::~MtTypedArray();

