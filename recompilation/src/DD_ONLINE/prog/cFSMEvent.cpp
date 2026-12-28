// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cFSMEvent.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "aStage.h"
#include "../../XFramework/cAIUserProcess.h"
#include "../../XFramework/cArea.h"
#include "cFSMCore.h"
#include "cFSMOrder.h"
#include "cFSMOrderParam.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "../../XFramework/sArea.h"
#include "sControlManager.h"
#include "sEventManager.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorldOffset.h"
#include "uControl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cFSMEvent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMEvent::MyDTI cFSMEvent::DTI("cFSMEvent", &::cFSMOrder::DTI, 296ul, 0u, 0u);

MtObject* cFSMEvent::MyDTI::newInstance() const {
    return new (16u) cFSMEvent;
}

void* cFSMEvent::operator new(size_t sz, u32 align) {
    return cFSMEvent::getAllocator()->memAlloc(sz, align, cFSMEvent::DTI.getID());
}

void cFSMEvent::callbackFinish() {
    sEventManager::getInstance()->finishEvent();
    if (mSetDispUnitOM.mLength != 0) {
        u32 v0_0 = mSetDispUnitOM.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mSetDispUnitOM.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mSetDispUnitOM.mpArray[i0_3];
                v1_0 = mSetDispUnitOM.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mSetDispUnitOM.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSetDispUnitOM.mpArray));
    }
    mSetDispUnitOM.mpArray = nullptr;
    mSetDispUnitOM.mBufsiz = 0;
    mSetDispUnitOM.mLength = 0;
}

u32 cFSMEvent::stateUpdateStartFsmEv(MtObject* pParam, MtObject* pCaller) {
    mRno = 0;
    if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEvent()) {
            static_cast<aStage*>(sArea::getInstance()->mpArea[2])->setFsmEvent(false);
        }
        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->setFsmEvent(true);
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEvent()) {
            mRno = mRno + 1u;
        }
    }
    return 0;
}

u32 cFSMEvent::stateStartFsmEv(MtObject* pParam, MtObject* pCaller) {
    if (mRno == 1) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEventBusy()) {
            mRno = 2;
        }
    } else {
        if (mRno == 0) {
            if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEvent()) {
                    static_cast<aStage*>(sArea::getInstance()->mpArea[2])->setFsmEvent(false);
                }
                static_cast<aStage*>(sArea::getInstance()->mpArea[2])->setFsmEvent(true);
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEvent()) {
                    mRno = mRno + 1u;
                }
            }
        }
    }
    return 0;
}

u32 cFSMEvent::stateUpdateFinishFsmEv(MtObject* pParam, MtObject* pCaller) {
    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEvent()) {
        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->setFsmEvent(false);
    }
    return 0;
}

u32 cFSMEvent::stateUpdateSetDispUnit(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamSetDispUnit* pParamSetDispUnit = static_cast<cFSMOrderParamSetDispUnit*>(pParam->cast(cFSMOrderParamSetDispUnit::DTI));
    if (pParamSetDispUnit == nullptr) {
        return 0;
    }
    uDDOModel* pModel = nullptr;
    uHuman* pHuman = nullptr;
    u32 uniqueId = 0;
    switch (pParamSetDispUnit->mTarget) {
    case cFSMOrderParamSetDispUnit::TARGET_NPC:
        uniqueId = nLayout::createUniqueID(nLayout::U_NPC, pParamSetDispUnit->mGroupNo, pParamSetDispUnit->mSetId, sGame::getInstance()->getStageNo());
        pHuman = static_cast<uHuman*>(sNpcManager::getInstance()->getLayoutUnit(uniqueId));
        break;
    case cFSMOrderParamSetDispUnit::TARGET_EM:
        uniqueId = nLayout::createUniqueID(nLayout::U_ENEMY, pParamSetDispUnit->mGroupNo, pParamSetDispUnit->mSetId, 31, sGame::getInstance()->getStageNo());
        break;
    case cFSMOrderParamSetDispUnit::TARGET_OM:
        uniqueId = nLayout::createUniqueID(nLayout::U_OM, pParamSetDispUnit->mGroupNo, pParamSetDispUnit->mSetId, sGame::getInstance()->getStageNo());
        pModel = static_cast<uDDOModel*>(sOmManager::getInstance()->getLayoutUnit(uniqueId));
        break;
    case cFSMOrderParamSetDispUnit::TARGET_QST:
        uniqueId = nLayout::createUniqueIDQuestSet(pParamSetDispUnit->mQstId, sGame::getInstance()->getStageNo(), pParamSetDispUnit->mGroupNo, pParamSetDispUnit->mSetId);
        pModel = static_cast<uDDOModel*>(sOmManager::getInstance()->getLayoutUnit(uniqueId));
        break;
    }
    uControl* pCtrl = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId);
    if (pCtrl != nullptr) {
        const bool isShow = pParamSetDispUnit->mAct == cFSMOrderParamSetDispUnit::ACT_SHOW;
        if (isShow) {
            pCtrl->setUnitMove(true);
            pCtrl->mUnitDraw = true;
        } else {
            pCtrl->setUnitMove(!pParamSetDispUnit->mIsStopMove);
            pCtrl->setUnitDraw(false);
        }
    }
    if (pModel != nullptr) {
        if (pParamSetDispUnit->mAct == cFSMOrderParamSetDispUnit::ACT_SHOW) {
            pModel->onDDOModelFlag(1);
        } else {
            pModel->offDDOModelFlag(1);
        }
    } else if (pParamSetDispUnit->mTarget == cFSMOrderParamSetDispUnit::TARGET_OM || pParamSetDispUnit->mTarget == cFSMOrderParamSetDispUnit::TARGET_QST) {
        cFSMOrderParamSetDispUnit* pOrderParam = new (16u) cFSMOrderParamSetDispUnit;
        if (pOrderParam != nullptr) {
            pOrderParam->mAct = pParamSetDispUnit->mAct;
            pOrderParam->mTarget = pParamSetDispUnit->mTarget;
            pOrderParam->mGroupNo = pParamSetDispUnit->mGroupNo;
            pOrderParam->mSetId = pParamSetDispUnit->mSetId;
            pOrderParam->mQstId = pParamSetDispUnit->mQstId;
            pOrderParam->mIsStopMove = pParamSetDispUnit->mIsStopMove;
            mSetDispUnitOM.add(pOrderParam);
        }
    }
    if (pHuman != nullptr) {
        if (pParamSetDispUnit->mAct == cFSMOrderParamSetDispUnit::ACT_SHOW) {
            pHuman->setDrawMode(pHuman->getDrawMode() | 1);
        } else {
            pHuman->setDrawMode(pHuman->getDrawMode() & ~1);
        }
    }
    return 0;
}

u32 cFSMEvent::stateUpdateSetCallSe(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamSetCallSe::DTI.mName;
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
    mStartFrame = sMain::getInstance()->getFrameTimer();
    mRnoSE = 0;
    return 0;
}

u32 cFSMEvent::stateSetCallSe(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamSetCallSe* pParamSetCallSe = static_cast<cFSMOrderParamSetCallSe*>(pParam->cast(cFSMOrderParamSetCallSe::DTI));
    if (pParamSetCallSe == nullptr) {
        return 0;
    }
    if (mRnoSE == 0) {
        u32 diffFrame = sMain::getInstance()->getFrameTimer() - mStartFrame;
        if (diffFrame >= pParamSetCallSe->mDelayFrame) {
            MtVector3 pos = sWorldOffset::getInstance()->getOffsetPos(pParamSetCallSe->mPos);
            if (pParamSetCallSe->mTarget == cFSMOrderParamSetCallSe::TARGET_POS) {
                sEventManager::getInstance()->callEventSe(pParamSetCallSe->mSeId, pos);
            } else {
                uDDOModel* pModel = nullptr;
                switch (pParamSetCallSe->mTarget) {
                case cFSMOrderParamSetCallSe::TARGET_NPC:
                    pModel = sControlManager::getInstance()->getUnitFSMDemo(1, pParamSetCallSe->mGroup, pParamSetCallSe->mId);
                    break;
                case cFSMOrderParamSetCallSe::TARGET_EM:
                    pModel = sControlManager::getInstance()->getUnitFSMDemo(2, pParamSetCallSe->mGroup, pParamSetCallSe->mId);
                    break;
                case cFSMOrderParamSetCallSe::TARGET_OM:
                    pModel = sControlManager::getInstance()->getUnitFSMDemo(3, pParamSetCallSe->mGroup, pParamSetCallSe->mId);
                    break;
                }
                if (pModel != nullptr) {
                    sEventManager::getInstance()->callEventSe(pParamSetCallSe->mSeId, pModel, pParamSetCallSe->mJointNo);
                }
            }
            mRnoSE++;
        }
    }
    return 0;
}

u32 cFSMEvent::stateUpdateSetCallStreamSe(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamSetCallSe::DTI.mName;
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
    mStartFrameStreamSE = sMain::getInstance()->getFrameTimer();
    mRnoStreamSE = 0;
    return 0;
}

u32 cFSMEvent::stateSetCallStreamSe(MtObject* pParam, MtObject* pCaller) {
    cFSMOrderParamSetCallSe* pParamSetCallSe = static_cast<cFSMOrderParamSetCallSe*>(pParam->cast(cFSMOrderParamSetCallSe::DTI));
    if (pParamSetCallSe == nullptr) {
        return 0;
    }
    if (mRnoStreamSE == 0) {
        u32 diffFrame = sMain::getInstance()->getFrameTimer() - mStartFrameStreamSE;
        if (diffFrame >= pParamSetCallSe->mDelayFrame) {
            MtVector3 pos = sWorldOffset::getInstance()->getOffsetPos(pParamSetCallSe->mPos);
            if (pParamSetCallSe->mTarget == cFSMOrderParamSetCallSe::TARGET_POS) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestStream(static_cast<aStage*>(sArea::getInstance()->getArea(2))->getFSMEventStreamSeData(), pParamSetCallSe->mSeId, 0, nullptr, nullptr);
            } else {
                uDDOModel* pModel = nullptr;
                switch (pParamSetCallSe->mTarget) {
                case cFSMOrderParamSetCallSe::TARGET_NPC:
                    pModel = sControlManager::getInstance()->getUnitFSMDemo(1, pParamSetCallSe->mGroup, pParamSetCallSe->mId);
                    break;
                case cFSMOrderParamSetCallSe::TARGET_EM:
                    pModel = sControlManager::getInstance()->getUnitFSMDemo(2, pParamSetCallSe->mGroup, pParamSetCallSe->mId);
                    break;
                case cFSMOrderParamSetCallSe::TARGET_OM:
                    pModel = sControlManager::getInstance()->getUnitFSMDemo(3, pParamSetCallSe->mGroup, pParamSetCallSe->mId);
                    break;
                }
                if (pModel != nullptr) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(static_cast<aStage*>(sArea::getInstance()->getArea(2))->getFSMEventStreamSeData(), pParamSetCallSe->mSeId, reinterpret_cast<uintptr>(pModel), nullptr, nullptr);
                }
            }
            mRnoStreamSE++;
        }
    }
    return 0;
}

u32 cFSMEvent::stateUpdateSetVib(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamSetVib::DTI.mName;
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
    mWaitTimer = 0.0f;
    mCounter = 0;
    mIsEndVib = false;
    cFSMOrderParamSetVib* pParamSetVib = static_cast<cFSMOrderParamSetVib*>(pParam);
    sEventManager::getInstance()->reqEventVib(pParamSetVib->mVib);
    return 0;
}

u32 cFSMEvent::stateSetVib(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamSetVib::DTI.mName;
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
        mWaitTimer = mWaitTimer + (sMain::getInstance()->mDeltaTime / sMain::getInstance()->mFps);
        cFSMOrderParamSetVib* pParamSetVib = static_cast<cFSMOrderParamSetVib*>(pParam);
        if (mWaitTimer >= pParamSetVib->mWaitSec) {
            mCounter = mCounter + 1u;
            if (mCounter < pParamSetVib->mNum) {
                sEventManager::getInstance()->reqEventVib(pParamSetVib->mVib);
                mWaitTimer = 0.0f;
            } else {
                mIsEndVib = true;
                mRno = 1;
            }
        }
    }
    return 0;
}

u32 cFSMEvent::stateUpdateCtrlSubSdl(MtObject* pParam, MtObject* pCaller) {
    const MtDTI& t0 = pParam->getDTI();
    MT_CTSTR v0_1 = cFSMOrderParamCtrlSubSdl::DTI.mName;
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
    cFSMOrderParamCtrlSubSdl* pParamCtrlSubSdl = static_cast<cFSMOrderParamCtrlSubSdl*>(pParam);
    if (pParamCtrlSubSdl->mCtrl != 0) {
        sEventManager::getInstance()->killSubSdl(pParamCtrlSubSdl->mSdlNo);
    } else {
        sEventManager::getInstance()->callStartSubSdl(pParamCtrlSubSdl->mSdlNo, pParamCtrlSubSdl->mIsLoop);
    }
    return 0;
}

void cFSMEvent::move() {
    this->cFSMOrder::move();
    checkDispUnitOM();
}

void cFSMEvent::checkDispUnitOM() {
    for (u32 i = 0; i < mSetDispUnitOM.length(); i++) {
        cFSMOrderParamSetDispUnit* pParam = mSetDispUnitOM.at(i);
        if (pParam == nullptr) {
            continue;
        }
        uDDOModel* pModel = nullptr;
        u32 uniqueId = 0;
        switch (pParam->mTarget) {
        case cFSMOrderParamSetDispUnit::TARGET_OM:
            uniqueId = nLayout::createUniqueID(nLayout::U_OM, pParam->mGroupNo, pParam->mSetId, sGame::getInstance()->getStageNo());
            pModel = static_cast<uDDOModel*>(sOmManager::getInstance()->getLayoutUnit(uniqueId));
            break;
        case cFSMOrderParamSetDispUnit::TARGET_QST:
            uniqueId = nLayout::createUniqueIDQuestSet(pParam->mQstId, sGame::getInstance()->getStageNo(), pParam->mGroupNo, pParam->mSetId);
            pModel = static_cast<uDDOModel*>(sOmManager::getInstance()->getLayoutUnit(uniqueId));
            break;
        default:
            continue;
        }
        if (pModel != nullptr) {
            if (pParam->mAct == cFSMOrderParamSetDispUnit::ACT_SHOW) {
                pModel->onDDOModelFlag(1);
            } else {
                pModel->offDDOModelFlag(1);
            }
            mSetDispUnitOM.erase(pParam);
        }
    }
}

bool cFSMEvent::isEventStarted() const {
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isEventBusy()) {
            return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmEventPlay();
        }
    }
    return false;
}

bool cFSMEvent::isCancelFsmEvent() const {
    return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isFsmCancel();
}

cFSMEvent::cFSMEvent() : mIsEndVib(false), mWaitTimer(0.0f), mCounter(0u), mStartFrame(0u), mRnoSE(0u), mStartFrameStreamSE(0u), mRnoStreamSE(0u) {
    addFSMAction("StartEvt", &cFSMEvent::DTI, &cAICopiableParameter::DTI, static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateUpdateStartFsmEv), static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateStartFsmEv));
    addFSMAction("EndEvt", &cFSMEvent::DTI, &cAICopiableParameter::DTI, static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateUpdateFinishFsmEv), nullptr);
    addFSMAction("SetDispUnit", &cFSMEvent::DTI, &cFSMOrderParamSetDispUnit::DTI, static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateUpdateSetDispUnit), nullptr);
    addFSMAction("SetCallSe", &cFSMEvent::DTI, &cFSMOrderParamSetCallSe::DTI, static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateUpdateSetCallSe), static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateSetCallSe));
    addFSMAction("SetCallStreamSe", &cFSMEvent::DTI, &cFSMOrderParamSetCallSe::DTI, static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateUpdateSetCallStreamSe), static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateSetCallStreamSe));
    addFSMAction("SetVib", &cFSMEvent::DTI, &cFSMOrderParamSetVib::DTI, static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateUpdateSetVib), static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateSetVib));
    addFSMAction("SetEnemy", &cFSMEvent::DTI, &cFSMOrderParamSetEnemy::DTI, static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMOrder::stateUpdateSetEnemy), nullptr);
    addFSMAction("CtrlSubSdl", &cFSMEvent::DTI, &cFSMOrderParamCtrlSubSdl::DTI, static_cast<cFSMCore::PROCESS_FUNC>(&::cFSMEvent::stateUpdateCtrlSubSdl), nullptr);
    mSetDispUnitOM.setAutoDelete(true);
}

cFSMEvent::~cFSMEvent() {
}

void cFSMEvent::createPropertyFSM(MtPropertyList& s) {
    this->cFSMOrder::createPropertyFSM(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsStartEvent", reinterpret_cast<MT_MFUNC>(&::cFSMEvent::isEventStarted), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsCancelEvent", reinterpret_cast<MT_MFUNC>(&::cFSMEvent::isCancelFsmEvent), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "IsEndVib", reinterpret_cast<MT_MFUNC>(&::cFSMEvent::isEndVib), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x019889a0 __attribute__((used)) = &cFSMEvent::isEndVib;

const MtDTI& cFSMEvent::getDTI() const {
    return cFSMEvent::DTI;
}

template MtTypedArray<cFSMOrderParamSetDispUnit>::~MtTypedArray();

