// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpOmPRT.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cEfcHandle.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cPRTManager.h"
#include "cTalkMsgData.h"
#include "cpEffectProvider.h"
#include "cpOmComponent.h"
#include "../../generated/shared/nDDOModel.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#include "uOmModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpOmPRT::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmPRT::MyDTI cpOmPRT::DTI("cpOmPRT", &::cpOmBase::DTI, 272ul, 0u, 0u);

MtObject* cpOmPRT::MyDTI::newInstance() const {
    return new (16u) cpOmPRT;
}

void* cpOmPRT::operator new(size_t sz, u32 align) {
    return cpOmPRT::getAllocator()->memAlloc(sz, align, cpOmPRT::DTI.getID());
}

cpOmPRT::cpOmPRT() {
    mpEfcHandle = nullptr;
    mRno = 0;
    mMesType = 1;
    mIsReadyAll = false;
    mIsReady = false;
    mMesTimer = 0.0f;
    mQuestNo = 0;
}

cpOmPRT::~cpOmPRT() {
    if (mpEfcHandle == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4u);
    mpEfcHandle = nullptr;
}

void cpOmPRT::setup() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mOmComp.mpOmControl == nullptr) {
        return;
    }
    sOmManager::getInstance()->setUnitGroup(true, static_cast<uBaseModel*>(mpModel), 55u);
    sOmManager::getInstance()->setUnitGroup(true, static_cast<uBaseModel*>(mpModel), 59u);
}

__attribute__((weak)) void cpOmPRT::move() {
    DDON_STUB("cpOmPRT::move")
    /* stub */
}

void cpOmPRT::reqMessage(u32 text) {
    reqText(0u, text, 0u);
    if (getMsgData(0u, text, 0u)->getDispGrpType() == 0) {
        mMesType = 0;
        if (isMoveGUISingleton()) {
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
                    break;
                }
            }
        }
        mMesTimer = sMain::getInstance()->getFps() * 3.0f;
    }
}

void cpOmPRT::updateEfcHandle() {
    if (mpEfcHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandle)) {
        return;
    }
    mpEfcHandle->mpOwner = nullptr;
    mpEfcHandle = nullptr;
}

void cpOmPRT::reqSelectDialog(u32 text, u32 defPos) {
    cTalkMsgData* pMsgData = sGame::getInstance()->getExmineMsgData();
    if (pMsgData != nullptr) {
        mMesType = 1;
        pMsgData->setDispGrpSerialNo(text);
        createGUISingleton(static_cast<const MtDTI*>(&uGUISystemMsg::DTI));
        if (isMoveGUISingleton()) {
            const MtDTI& t0 = mpGUISingleton->getDTI();
            MT_CTSTR v0_1 = uGUISystemMsg::DTI.mName;
            const MtDTI* v0_0 = &t0;
            unsigned int i2_10;
            unsigned int i2_12;
            unsigned int v3_9;
            for (;;) {
                if (v0_1 == v0_0->mName) {
                    if (pMsgData->getDispPageNum() == 0) {
                        static_cast<uGUISystemMsg*>(mpGUISingleton)->setDefaultChoicePos(static_cast<s32>(defPos), -1);
                        return;
                    } else {
                        i2_10 = 0;
                        i2_12 = 0;
                        for (;;) {
                            if (pMsgData->getMessage() == nullptr) {
                                v3_9 = i2_10;
                            } else {
                                if (i2_12 != 0) {
                                    uGUIBase* t1 = mpGUISingleton;
                                    static_cast<uGUISystemMsg*>(t1)->addChoiceInfo(pMsgData->getMessage(), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    v3_9 = i2_10 + 1u;
                                } else {
                                    uGUIBase* t2 = mpGUISingleton;
                                    static_cast<uGUISystemMsg*>(t2)->setText(pMsgData->getMessage(), -1);
                                    v3_9 = i2_10;
                                }
                            }
                            pMsgData->addDispPageNo();
                            if ((i2_12 + 1u) < pMsgData->getDispPageNum()) {
                                i2_10 = v3_9;
                                i2_12 += 1u;
                            } else {
                                break;
                            }
                        }
                        static_cast<uGUISystemMsg*>(mpGUISingleton)->setDefaultChoicePos(static_cast<s32>(defPos), -1);
                        if (v3_9 != 0) {
                            static_cast<uGUISystemMsg*>(mpGUISingleton)->setCancelChoicePos(static_cast<s32>(v3_9 - 1u), -1);
                            return;
                        } else {
                            break;
                        }
                        break;
                    }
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

__attribute__((weak)) void cpOmPRT::setTouch(uDDOModel* pUnit) {
    DDON_STUB("cpOmPRT::setTouch")
    /* stub */
}

void cpOmPRT::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    mpTouchUnit = nullptr;
}

void cpOmPRT::cancelTouch() {
    if (mpModel != nullptr) {
        mpModel->requestReleaseTouch(mpTouchUnit, nDDOModel::TOUCH_RELEASE_FINISH);
    }
    mpTouchUnit = nullptr;
}

const MtDTI& cpOmPRT::getDTI() const {
    return cpOmPRT::DTI;
}

