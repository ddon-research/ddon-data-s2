// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cFSMOrder.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEfcHandle.h"
#include "cFSMBase.h"
#include "cFSMCore.h"
#include "cFSMOrderParam.h"
#include "cFSMRelate.h"
#include "cScenario.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpFsmItem.h"
#include "nDDOUtility.h"
#include "nEnemyID.h"
#include "nFsm.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rStageInfo.h"
#include "rStartPos.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSoundManager.h"
#include "sUnitManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "uControl.h"
#include "uControlEnemy.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uNpc.h"
#include "uPlayer.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cFSMOrder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMOrder::MyDTI cFSMOrder::DTI("cFSMOrder", &::cFSMBase::DTI, 240ul, 0u, 0u);

MtObject* cFSMOrder::MyDTI::newInstance() const {
    return new (16u) cFSMOrder;
}

void* cFSMOrder::operator new(size_t sz, u32 align) {
    return cFSMOrder::getAllocator()->memAlloc(sz, align, cFSMOrder::DTI.getID());
}

u32 cFSMOrder::stateUpdateJumpArea(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamJumpArea::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
        cFSMOrderParamJumpArea* pParamJumpArea = static_cast<cFSMOrderParamJumpArea*>(pParam);
        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestStageJump(static_cast<s32>(pParamJumpArea->mJumpStageNo), pParamJumpArea->mJumpStagePosNo, 0u, false);
    }
    return 0;
}

u32 cFSMOrder::stateUpdateJumpPosition(MtObject* pParam, MtObject* pCaller) {
    mRno = 0;
    mIsEndJumpPos = false;
    stateJumpPosition(pParam, pCaller);
    return 0;
}

u32 cFSMOrder::stateJumpPosition(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamJumpPos* pParamJumpPos = static_cast<cFSMOrderParamJumpPos*>(pParam->cast(cFSMOrderParamJumpPos::DTI));
    if (pParamJumpPos == nullptr) {
        return 0;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return 0;
    }
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer == nullptr) {
        return 0;
    }
    switch (mRno) {
    case 0:
        sGame::getInstance()->fadeOut(pParamJumpPos->mFadeOutTime, 0);
        ++mRno;
        break;
    case 1:
        if (sGame::getInstance()->isFadeEnd()) {
            if (pParamJumpPos->mJumpType == cFSMOrderParamJumpPos::TYPE_DIRECT) {
                pPlayer->resetPos(pParamJumpPos->mPos);
                pPlayer->getActionRequestPtr()->requestAction(nHuman::ACT_FOOTWORK_WARP);
            } else if (pParamJumpPos->mJumpType == cFSMOrderParamJumpPos::TYPE_START_POS) {
                if (static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->getStageInfo() == nullptr) {
                    return 0;
                }
                if (static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->getStageInfo()->getStartPos() == nullptr) {
                    return 0;
                }
                if (pParamJumpPos->mJumpStagePosNo >= static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->getStageInfo()->getStartPos()->getInfoNum()) {
                    return 0;
                }
                rStartPos::Info* pInfo = static_cast<rStartPos::Info*>(static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->getStageInfo()->getStartPos()->mInfoList[pParamJumpPos->mJumpStagePosNo]);
                pPlayer->resetPos(sWorldOffset::getInstance()->getOffsetPos(pInfo->mPos));
                pPlayer->setAngle(pInfo->mAng);
                pPlayer->getActionRequestPtr()->requestAction(nHuman::ACT_FOOTWORK_WARP);
            }
            static_cast<sCameraExt*>(sCamera::getInstance())->resetGameCamera();
            sGame::getInstance()->fadeIn(pParamJumpPos->mFadeInTime, 0);
            ++mRno;
        }
        break;
    case 2:
        if (sGame::getInstance()->isFadeEnd()) {
            ++mRno;
        }
        break;
    case 3:
        mIsEndJumpPos = true;
        mRno = 4;
        break;
    }
    return 0;
}

u32 cFSMOrder::stateUpdatePlayBGM(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamBGMRequest::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    cFSMOrderParamBGMRequest* pParamBgmReq = static_cast<cFSMOrderParamBGMRequest*>(pParam);
    if ((pParamBgmReq->mBgmRequestType | 4u) == 7) {
        if (pParamBgmReq->mBgmRequestType == 3) {
            sQuestManagerExt::getInstance()->requestOverWriteBgm(1, static_cast<s32>(pParamBgmReq->mBgmRequestNo), 1);
        } else {
            sQuestManagerExt::getInstance()->requestOverWriteBgmFix(1, static_cast<s32>(pParamBgmReq->mBgmRequestNo));
        }
    } else {
        if (pParamBgmReq->mBgmRequestType == 6) {
            sSoundManager::getInstance()->startFsmReq(sEventManager::getInstance()->getFsmBgmStqr(), pParamBgmReq->mBgmRequestNo);
        } else {
            sSoundManager::getInstance()->startFsmReq(pParamBgmReq->mBgmRequestType, pParamBgmReq->mBgmRequestNo);
        }
    }
    sFlag::getInstance()->setFlag(4u, 4u, true, true, false);
    return 0;
}

u32 cFSMOrder::stateUpdatePlayStageBGM(MtObject* pParam, MtObject* pCaller) {
    static_cast<aStage*>(sArea::getInstance()->mpArea[2])->callNormalStageBGM();
    return 0;
}

u32 cFSMOrder::stateUpdateStopBGM(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamBGMStop::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    sSoundManager::getInstance()->endFsmReq(sEventManager::getInstance()->mIsContinuation);
    sFlag::getInstance()->setFlag(4u, 4u, true, true, false);
    return 0;
}

u32 cFSMOrder::stateUpdateCamera(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamCamera::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    mRno = 0;
    cFSMOrderParamCamera* pParamCamera = static_cast<cFSMOrderParamCamera*>(pParam);
    if (pParamCamera->mActType == 2) {
        if (pParamCamera->mCamRes != 0) {
            if (sEventManager::getInstance() != nullptr) {
                sEventManager::getInstance()->requestEventCamera(static_cast<u32>(pParamCamera->mCamId), static_cast<const uDDOModel*>(nullptr));
            }
        } else {
            if (sArea::getInstance()->mpArea[2] != nullptr) {
                static_cast<aStage*>(sArea::getInstance()->mpArea[2])->requestCameraEvt(static_cast<u32>(pParamCamera->mCamId), static_cast<const uDDOModel*>(nullptr));
            }
        }
    } else {
        if (pParamCamera->mActType == 1) {
            if (mpCamCtrl != nullptr) {
                mpCamCtrl->end();
            }
        }
    }
    return 0;
}

u32 cFSMOrder::stateCamera(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamCamera::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    if (mRno == 0) {
        cFSMOrderParamCamera* pParamCamera = static_cast<cFSMOrderParamCamera*>(pParam);
        if (pParamCamera->mActType == 0) {
            if (sArea::getInstance()->mpArea[2] != nullptr) {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isPlayEvent()) {
                    if (mpCamCtrl != nullptr) {
                        mpCamCtrl->end();
                        if (mpCamCtrl != nullptr) {
                            delete mpCamCtrl;
                            mpCamCtrl = nullptr;
                        }
                    }
                    nFsm::cCameraCtrl* t2 = new (16u) nFsm::cCameraCtrl;
                    if ((mpCamCtrl = t2) != nullptr) {
                        t2->start(pParamCamera);
                        mRno = mRno + 1u;
                    }
                }
            } else {
                if (mpCamCtrl != nullptr) {
                    mpCamCtrl->end();
                    if (mpCamCtrl != nullptr) {
                        delete mpCamCtrl;
                        mpCamCtrl = nullptr;
                    }
                }
                nFsm::cCameraCtrl* t2 = new (16u) nFsm::cCameraCtrl;
                if ((mpCamCtrl = t2) != nullptr) {
                    t2->start(pParamCamera);
                    mRno = mRno + 1u;
                }
            }
        }
    }
    return 0;
}

u32 cFSMOrder::stateUpdateSetLayout(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamSetLayout* pParamSetLayout = static_cast<cFSMOrderParamSetLayout*>(pParam->cast(cFSMOrderParamSetLayout::DTI));
    if (pParamSetLayout == nullptr) {
        return 0;
    }
    switch (pParamSetLayout->mActType) {
    case 0:
        sFlag::getInstance()->setFlagOn_DemoLayout(pParamSetLayout->mFlagNo);
        break;
    case 1:
        sFlag::getInstance()->setFlagOff_DemoLayout(pParamSetLayout->mFlagNo);
        break;
    }
    if (sEventManager::getInstance()->isEventPlay()) {
        cLotLog* pLotData = new cLotLog(pParamSetLayout->mStageNo, pParamSetLayout->mFlagNo);
        if (pLotData != nullptr) {
            mLotOnLog.add(pLotData);
        }
    }
    return 0;
}

u32 cFSMOrder::stateCheckLayout(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamCheckLayout* pParamChkLot = static_cast<cFSMOrderParamCheckLayout*>(pParam->cast(cFSMOrderParamCheckLayout::DTI));
    if (pParamChkLot == nullptr) {
        return 0;
    }
    switch (pParamChkLot->mActType) {
        case 0:
            if (sFlag::getInstance()->chkFlag_DemoLayout(pParamChkLot->mLotNo)) {
                mIsChkLot = true;
            } else {
                mIsChkLot = false;
            }
            break;
        case 1:
            if (!sFlag::getInstance()->chkFlag_DemoLayout(pParamChkLot->mLotNo)) {
                mIsChkLot = true;
            } else {
                mIsChkLot = false;
            }
            break;
        default:
            break;
    }
    return 0;
}

u32 cFSMOrder::stateUpdateChangeBattleThink(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamChangeBattleThink* pFSMOrderParamChangeBattleThink;
    pFSMOrderParamChangeBattleThink = static_cast<cFSMOrderParamChangeBattleThink*>(pParam->cast(cFSMOrderParamChangeBattleThink::DTI));
    if (pFSMOrderParamChangeBattleThink == nullptr) {
        return 0;
    }
    nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), pFSMOrderParamChangeBattleThink->mGroup);
    uNpc* pNpc = static_cast<uNpc*>(sNpcManager::getInstance()->getLayoutUnit(layoutID, pFSMOrderParamChangeBattleThink->mId));
    if (pNpc == nullptr) {
        return 0;
    }
    if (!pNpc->isInvolveOCDAction()) {
        pNpc->getActMgrPtr()->endActionNoSend();
    }
    switch (pFSMOrderParamChangeBattleThink->mBattleThink) {
    case 0:
        pNpc->changeThinkToDefault();
        break;
    case 1:
        pNpc->changeThinkToPlayer();
        break;
    case 2:
        pNpc->changeThinkToEnemy();
        break;
    }
    return 0;
}

u32 cFSMOrder::stateUpdateCallSchdlEv(MtObject* pParam, MtObject* pCaller) {
    mRno = 0;
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamCallEvent::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    if (mRno == 1) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEventBusy()) {
            mRno = 2;
        }
    } else {
        if (mRno == 0) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 672)) == 0) {
                if (sEventManager::getInstance()->requestEvent(static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam) + 8)), static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam) + 12)), -1, -1)) {
                    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEventBusy()) {
                        mRno = mRno + 1u;
                    }
                }
            }
        }
    }
    return 0;
}

u32 cFSMOrder::stateCallSchdlEv(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamCallEvent::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    if (mRno == 1) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEventBusy()) {
            mRno = 2;
        }
    } else {
        if (mRno == 0) {
            if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
                cFSMOrderParamCallEvent* pParamCallEvent = static_cast<cFSMOrderParamCallEvent*>(pParam);
                if (sEventManager::getInstance()->requestEvent(pParamCallEvent->mStageNo, pParamCallEvent->mEventNo, -1, -1)) {
                    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEventBusy()) {
                        mRno = mRno + 1u;
                    }
                }
            }
        }
    }
    return 0;
}

u32 cFSMOrder::stateUpdateCallFsmEv(MtObject* pParam, MtObject* pCaller) {
    mRno = 0;
    stateCallFsmEv(pParam, pCaller);
    return 0;
}

u32 cFSMOrder::stateCallFsmEv(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamCallEvent* pParamCallEvent = static_cast<cFSMOrderParamCallEvent*>(pParam->cast(cFSMOrderParamCallEvent::DTI));
    if (pParamCallEvent == nullptr) {
        return 0;
    }
    s32 stNo = pParamCallEvent->mStageNo;
    s32 evNo = pParamCallEvent->mEventNo;
    switch (mRno) {
    case 0:
        if (!static_cast<aStage*>(sArea::getInstance()->getArea(2))->isEventBusy()) {
            sEventManager::getInstance()->clearFsmNpcList();
            for (u32 i = 0; i < pParamCallEvent->mNpcArray.length(); i++) {
                sEventManager::getInstance()->addFsmNpcId(pParamCallEvent->mNpcArray[i]->mNpcId);
            }
            if (sEventManager::getInstance()->requestEvent(stNo, evNo, -1, -1)) {
                if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isEventBusy()) {
                    mRno++;
                }
            }
        }
        break;
    case 1:
        if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isEventBusy()) {
            mRno = 2;
        }
        break;
    }
    return 0;
}

u32 cFSMOrder::stateUpdateSetAreaHit(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamAreaHit* pParamAreaHit = static_cast<cFSMOrderParamAreaHit*>(pParam->cast(cFSMOrderParamAreaHit::DTI));
    if (pParamAreaHit == nullptr) {
        return 0;
    }
    mIsSceAreaHit = false;
    mIsSceAreaHitOld = false;
    stateSetAreaHit(pParam, pCaller);
    return 0;
}

u32 cFSMOrder::stateSetAreaHit(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamAreaHit::DTI.mName;
    if (v0_1 != t0.mName) {
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_0->mpParent == nullptr) {
                return 0;
            } else {
                if (v0_1 != v0_0->mpParent->mName) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
        if (pParam == nullptr) {
            return 0;
        }
    }
    cScenario* t1 = static_cast<cFSMOrderParamAreaHit*>(pParam)->getScenario();
    if (t1 != nullptr) {
        if (t1->isEnable()) {
            mIsSceAreaHitOld = mIsSceAreaHit;
            cFSMOrderParamAreaHit* pParamAreaHit = static_cast<cFSMOrderParamAreaHit*>(pParam);
            if (pParamAreaHit->mAct != 2) {
                if (pParamAreaHit->mAct == 1) {
                    if (t1->isDetect()) {
                        mIsSceAreaHit = true;
                    } else {
                        mIsSceAreaHit = false;
                    }
                } else {
                    if (pParamAreaHit->mAct == 0) {
                        if (t1->isHit()) {
                            mIsSceAreaHit = true;
                        } else {
                            mIsSceAreaHit = false;
                        }
                    }
                }
            } else {
                if (t1->isDone()) {
                    mIsSceAreaHit = true;
                } else {
                    mIsSceAreaHit = false;
                }
            }
        }
    }
    return 0;
}

u32 cFSMOrder::stateUpdateStartQuake(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamStartQuake* pParamStartQuake = static_cast<cFSMOrderParamStartQuake*>(pParam->cast(cFSMOrderParamStartQuake::DTI));
    if (pParamStartQuake == nullptr) {
        return 0;
    }
    uCamera* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
    if (pCam == nullptr) {
        return 0;
    }
    uCameraGame* pCamGame = static_cast<uCameraGame*>(pCam->cast(uCameraGame::DTI));
    if (pCamGame == nullptr) {
        return 0;
    }
    MtVector3 seismicCenterPos = MtVector3::Zero;
    if (pParamStartQuake->mTargetType == cFSMOrderParamStartQuake::TARGET_PLAYER) {
        uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
        if (pPlayer == nullptr) {
            return 0;
        }
        seismicCenterPos = pPlayer->getWorldPos();
    } else if (pParamStartQuake->mTargetType == cFSMOrderParamStartQuake::TARGET_WORLD) {
        seismicCenterPos = pParamStartQuake->mPos;
    } else if (pParamStartQuake->mTargetType == cFSMOrderParamStartQuake::TARGET_NPC || pParamStartQuake->mTargetType == cFSMOrderParamStartQuake::TARGET_EM || pParamStartQuake->mTargetType == cFSMOrderParamStartQuake::TARGET_OM) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            uCoord* pTarget = nullptr;
            const nLayout::stLayoutID lotId(static_cast<aStage*>(sArea::getInstance()->getArea(sAreaExt::LV_STAGE))->getStageNo(), pParamStartQuake->mTargetGroup);
            if (pParamStartQuake->mTargetType == cFSMOrderParamStartQuake::TARGET_NPC) {
                pTarget = sNpcManager::getInstance()->getLayoutUnit(lotId, pParamStartQuake->mTargetId);
            } else if (pParamStartQuake->mTargetType == cFSMOrderParamStartQuake::TARGET_EM) {
                pTarget = sEnemyManager::getInstance()->getLayoutUnit(lotId, pParamStartQuake->mTargetId);
            }
            if (pTarget == nullptr) {
                return 0;
            }
            seismicCenterPos = pTarget->getWorldPos();
        }
    }
    pCamGame->setQuake(1, pParamStartQuake->mHeadTime, pParamStartQuake->mMainTime, pParamStartQuake->mTailTime, pParamStartQuake->mMagnitude, seismicCenterPos, pParamStartQuake->mRadius, pParamStartQuake->mSpread, pParamStartQuake->mDamping, pParamStartQuake->mPeriod, pParamStartQuake->mRoll, pParamStartQuake->mBalance, pParamStartQuake->mIsAsync, pParamStartQuake->mCamera1QuakeTime, pParamStartQuake->mTarget1QuakeTime, pParamStartQuake->mRoll1QuakeTime, pParamStartQuake->mRandDrop, static_cast<cCameraQuake::EASE_TYPE>(pParamStartQuake->mHeadCurve), static_cast<cCameraQuake::EASE_TYPE>(pParamStartQuake->mTailCurve));
    return 0;
}

u32 cFSMOrder::stateUpdateStopQuake(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamStopQuake* pParamStopQuake = static_cast<cFSMOrderParamStopQuake*>(pParam->cast(cFSMOrderParamStopQuake::DTI));
    if (pParamStopQuake == nullptr) {
        return 0;
    }
    uCamera* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
    if (pCam != nullptr) {
        uCameraGame* pCamGame = static_cast<uCameraGame*>(pCam->cast(uCameraGame::DTI));
        if (pCamGame != nullptr) {
            pCamGame->delQuake(1, pParamStopQuake->mIsForceStop);
        }
    }
    return 0;
}

u32 cFSMOrder::stateUpdateSetEffect(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamSetEffect* pFSMOrderParamSetEffect = static_cast<cFSMOrderParamSetEffect*>(pParam->cast(cFSMOrderParamSetEffect::DTI));
    if (pFSMOrderParamSetEffect == nullptr) {
        return 0;
    }
    if (pFSMOrderParamSetEffect->mAct == cFSMOrderParamSetEffect::ACT_PLAY) {
        uDDOModel* pModel = nullptr;
        switch (pFSMOrderParamSetEffect->mTarget) {
        case 0: {
            u32 uniqueId = nLayout::createUniqueID(nLayout::U_OM, pFSMOrderParamSetEffect->mGroup, pFSMOrderParamSetEffect->mId, sGame::getInstance()->getStageNo());
            pModel = static_cast<uDDOModel*>(sOmManager::getInstance()->getLayoutUnit(uniqueId));
            break;
        }
        case 1: {
            nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), pFSMOrderParamSetEffect->mGroup);
            pModel = static_cast<uDDOModel*>(sNpcManager::getInstance()->getLayoutUnit(layoutID, pFSMOrderParamSetEffect->mId));
            break;
        }
        case 2: {
            nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), pFSMOrderParamSetEffect->mGroup);
            pModel = static_cast<uDDOModel*>(sEnemyManager::getInstance()->getLayoutUnit(layoutID, pFSMOrderParamSetEffect->mId));
            break;
        }
        }
        rEffectProvider* pEpv = nullptr;
        switch (pFSMOrderParamSetEffect->mType) {
        case 0: {
            if (pModel == nullptr) {
                return 0;
            }
            cpEffectProvider* pEpvCp = static_cast<cpEffectProvider*>(pModel->getRootComponent()->find(cpEffectProvider::DTI, true, true));
            if (pEpvCp == nullptr) {
                return 0;
            }
            pEpv = pEpvCp->getResource(cpEffectProvider::EPV_TYPE_COMMON);
            break;
        }
        case 1:
        case 3:
            pEpv = sEventManager::getInstance()->getEfcPvdEx(sEventManager::getInstance()->getEfcPvdIndex(pFSMOrderParamSetEffect->mType));
            break;
        case 2:
            pEpv = sEventManager::getInstance()->getEfcOm(pFSMOrderParamSetEffect->mOmId);
            break;
        }
        if (pEpv == nullptr) {
            return 0;
        }
        s32 joint = -1;
        if (pFSMOrderParamSetEffect->mHaveItem) {
            if (pModel == nullptr) {
                return 0;
            }
            cpFsmItem* pComp = static_cast<cpFsmItem*>(pModel->getRootComponent()->find(cpFsmItem::DTI, true, true));
            if (pComp == nullptr) {
                return 0;
            }
            pModel = pComp->getFsmItem();
            if (pModel == nullptr) {
                return 0;
            }
            joint = 0;
        }
        cEfcHandle* pHandle;
        sEffectExt::EfcParam efcParam;
        if (pModel != nullptr) {
            efcParam.setParent(pModel, joint);
        } else {
            efcParam.setOptionFlag(sEffectExt::EfcParam::EFC_OPTION_WORLD_ABSOLUTE_POS);
            efcParam.setPos(sWorldOffset::getInstance()->getOffsetPos(pFSMOrderParamSetEffect->mPos));
            efcParam.setAngle(pFSMOrderParamSetEffect->mAng);
            efcParam.setScale(pFSMOrderParamSetEffect->mScl);
        }
        pHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, pFSMOrderParamSetEffect->mIndex, pFSMOrderParamSetEffect->mElement, efcParam, pModel);
        sEventManager::getInstance()->setEfcHandle(pFSMOrderParamSetEffect->mEfcId, pHandle, pModel);
    } else if (pFSMOrderParamSetEffect->mEfcId != 0) {
        s32 index;
        while ((index = sEventManager::getInstance()->getEfcHandleIndex(pFSMOrderParamSetEffect->mEfcId)) >= 0) {
            cEfcHandle* pHandle = sEventManager::getInstance()->getEfcHandle(index);
            if (pFSMOrderParamSetEffect->mAct == cFSMOrderParamSetEffect::ACT_FINISH) {
                if (pHandle != nullptr) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(pHandle, 1);
                }
            } else {
                if (pHandle != nullptr) {
                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(pHandle, 2);
                }
            }
            sEventManager::getInstance()->resetEfcHandle(index);
        }
    }
    return 0;
}

u32 cFSMOrder::stateUpdateSetFade(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamSetFade* pParamSetFade;
    pParamSetFade = static_cast<cFSMOrderParamSetFade*>(pParam->cast(cFSMOrderParamSetFade::DTI));
    if (pParamSetFade == nullptr) {
        return 0;
    }
    f32 fadeTime = pParamSetFade->mFadeTime * sMain::getInstance()->getFps();
    switch (pParamSetFade->mFadeType) {
    case 0:
        sGame::getInstance()->fadeIn(fadeTime, 0);
        break;
    case 1:
        sGame::getInstance()->fadeIn(fadeTime, 1);
        break;
    case 2:
        sGame::getInstance()->fadeOut(fadeTime, 0);
        break;
    case 3:
        sGame::getInstance()->fadeOut(fadeTime, 1);
        break;
    }
    return 0;
}

__attribute__((weak)) u32 cFSMOrder::stateUpdateSetEnemy(MtObject* pParam, MtObject* pCaller) {
    DDON_STUB("cFSMOrder::stateUpdateSetEnemy")
    return {};
}

uControlEnemy* cFSMOrder::createControlEnemy(u32 enemyId, u32 uniqueId, const MtVector3& pos, const MtVector3& angle, MT_CTSTR filePath) {
    u32 ctxtId = 0;
    if (enemyId >= nEnemy::EM_HUMAN_START && enemyId < nEnemy::EM_HUMAN_END) {
        ctxtId = 8;
    } else {
        ctxtId = 9;
    }
    cContextInstance* pInst = sContextManager::getInstance()->createContextInstance(ctxtId, uniqueId, sGame::getInstance()->getStageNo(), -1);
    if (pInst == nullptr) {
        return nullptr;
    }
    uControl* pCtrl = uControl::createControl(32, 0, uniqueId);
    if (pCtrl == nullptr) {
        return nullptr;
    }
    sControlManager::getInstance()->addUnit(pCtrl);
    pCtrl->setUnitInfo(0, uniqueId, enemyId);
    pCtrl->setContextInst(pInst);
    pInst->onSync();
    pCtrl->setIsCommunicate(false);
    pCtrl->getContextInterface().setMasterChangeFlag(false);
    pCtrl->getContextInterface().setSetWaitFlag(false);
    uControlEnemy* pCtrlEm = static_cast<uControlEnemy*>(pCtrl->cast(uControlEnemy::DTI));
    if (pCtrlEm == nullptr) {
        return nullptr;
    }
    pCtrlEm->setSetPos(pos);
    pCtrlEm->setSetDir(angle.y);
    pCtrlEm->setFsmPath(filePath);
    pCtrlEm->setFsmEvent(true);
    return pCtrlEm;
}

bool cFSMOrder::isCameraAnimationEnded() const {
    if (isCameraEnded()) {
        return true;
    }
    uCameraGame* pCam = getTargetCamera();
    if (pCam != nullptr) {
        if (pCam->isAnmEnd()) {
            return true;
        }
    }
    return false;
}

bool cFSMOrder::isCameraEnded() const {
    if (mpCamCtrl != nullptr) {
        return mpCamCtrl->isCameraEnded();
    } else {
        return true;
    }
}

bool cFSMOrder::isEventEnded() const {
    return !static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mbFsmEventPlay;
}

bool cFSMOrder::isSceAreaHitOut() const {
    if (mIsSceAreaHitOld) {
        return !mIsSceAreaHit;
    } else {
        return false;
    }
}

void cFSMOrder::callbackUpdate() {
    this->cFSMBase::callbackUpdate();
    mIsSceAreaHit = false;
    mIsSceAreaHitOld = false;
}

bool cFSMOrder::isNpcUnit(u32 npcId) const {
    uNpc* pNpc = sNpcManager::getInstance()->getNpcUnit(npcId);
    if (pNpc != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pNpc) + 16)) & 2) >> 1);
    } else {
        return false;
    }
}

s32 cFSMOrder::getStageNo() const {
    if (sGame::getInstance() != nullptr) {
        return sGame::getInstance()->getStageNo();
    } else {
        return -1;
    }
}

cFSMOrder::cFSMOrder() : mpCamCtrl(static_cast<nFsm::cCameraCtrl*>(nullptr)) {
    addFSMAction("GameGlobalFlagOn", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamFlagCommon::DTI), static_cast<PROCESS_FUNC>(&::cFSMBase::stateUpdateGameGlobalFlagOn), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("GameGlobalFlagOff", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamFlagCommon::DTI), static_cast<PROCESS_FUNC>(&::cFSMBase::stateUpdateGameGlobalFlagOff), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("ScenarioFlagOn", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamFlagCommon::DTI), static_cast<PROCESS_FUNC>(&::cFSMBase::stateUpdateSceFlagOn), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("ScenarioFlagOff", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamFlagCommon::DTI), static_cast<PROCESS_FUNC>(&::cFSMBase::stateUpdateSceFlagOff), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("EventFlagOff", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamFlagCommon::DTI), static_cast<PROCESS_FUNC>(&::cFSMBase::stateUpdateEvtFlagOff), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("JumpStage", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamJumpArea::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateJumpArea), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("JumpPos", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamJumpPos::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateJumpPosition), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateJumpPosition));
    addFSMAction("BGMRequest", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamBGMRequest::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdatePlayBGM), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("StageBGMRequest", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamBGMRequest::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdatePlayStageBGM), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("BGMStop", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamBGMStop::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateStopBGM), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("Camera", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamCamera::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateCamera), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateCamera));
    addFSMAction("SetLayout", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamSetLayout::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateSetLayout), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("CheckLayout", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamCheckLayout::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateCheckLayout), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("ChangeBattleThink", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamChangeBattleThink::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateChangeBattleThink), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("CallSchedulerEvent", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamCallEvent::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateCallSchdlEv), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateCallSchdlEv));
    addFSMAction("CallFsmEvent", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamCallEvent::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateCallFsmEv), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateCallFsmEv));
    addFSMAction("SetAreaHit", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamAreaHit::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateSetAreaHit), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateSetAreaHit));
    addFSMAction("StartQuake", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamStartQuake::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateStartQuake), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("StopQuake", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamStopQuake::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateStopQuake), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetEffectVersatile", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamSetEffect::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateSetEffect), static_cast<cFSMCore::PROCESS_FUNC>(0));
    addFSMAction("SetFade", static_cast<const MtDTI*>(&cFSMOrder::DTI), static_cast<const MtDTI*>(&cFSMOrderParamSetFade::DTI), static_cast<PROCESS_FUNC>(&::cFSMOrder::stateUpdateSetFade), static_cast<cFSMCore::PROCESS_FUNC>(0));
    mGroupID = 257;
    mLayoutID = 0;
    mAHStarter = 0;
    mIsSceAreaHit = false;
    mIsSceAreaHitOld = false;
    mIsEndJumpPos = false;
    mIsChkLot = false;
}

cFSMOrder::~cFSMOrder() {
    for (u32 i = 0; i < mLotOnLog.length(); i++) {
        sFlag::getInstance()->setFlagOff_DemoLayout(mLotOnLog[i]->mLotNo);
    }
    mLotOnLog.deleteAll(true);
    mLotOnLog.clear(true);
    if (mpCamCtrl != nullptr) {
        delete mpCamCtrl;
        mpCamCtrl = nullptr;
    }
}

void cFSMOrder::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpCamCtrl", reinterpret_cast<MtObject* *>(&mpCamCtrl), 0u, 0u);
    this->cFSMBase::createProperty(s);
}

void cFSMOrder::move() {
    if (!isEnable()) {
        return;
    }
    this->cFSMBase::move();
    if (mpCamCtrl == nullptr) {
        return;
    }
    if (mpCamCtrl->isEnable()) {
        mpCamCtrl->move();
    } else {
        delete mpCamCtrl;
        mpCamCtrl = nullptr;
    }
}

void cFSMOrder::createPropertyFSM(MtPropertyList& s) {
    this->cFSMBase::createPropertyFSM(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndCamAnm", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isCameraAnimationEnded), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndCamera", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isCameraEnded), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndEvent", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isEventEnded), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsAreaHit", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isSceAreaHit), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsAreaHitOut", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isSceAreaHitOut), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndJumpPos", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isEndJumpPos), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsChkLot", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isCheckLayout), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsNpcUnit", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::isNpcUnit), static_cast<MT_MFUNC>(0), 163u, reinterpret_cast<MT_MFUNC>(&::cFSMOrder::getNpcNum), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "NowStageNo", reinterpret_cast<MT_MFUNC>(&::cFSMOrder::getStageNo), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool cFSMOrder::isSceAreaHit() const {
    return mIsSceAreaHit;
}

bool cFSMOrder::isEndJumpPos() const {
    return mIsEndJumpPos;
}

bool cFSMOrder::isCheckLayout() const {
    return mIsChkLot;
}

u32 cFSMOrder::getNpcNum() const {
    return 10000;
}

const MtDTI& cFSMOrder::getDTI() const {
    return cFSMOrder::DTI;
}

template MtTypedArray<cFSMOrder::cLotLog>::~MtTypedArray();

