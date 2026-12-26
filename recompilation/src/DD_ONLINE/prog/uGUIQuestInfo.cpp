// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopRmcQuestInfo.h"
#include "uGUIQuestBoardBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIQuestInfo::getDTI() const {
    return uGUIQuestInfo::DTI;
}

void* uGUIQuestInfo::operator new(size_t sz, u32 align) {
    return uGUIQuestInfo::getAllocator()->memAlloc(sz, align, uGUIQuestInfo::DTI.getID());
}

uGUIQuestInfo::uGUIQuestInfo(u32 initFlags) : uGUIBase(initFlags | 1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpInstNull(nullptr), mFlowId(FLOW_NONE), mDrawItemId(0u), mSelectItemId(0u), mVar(), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpUDCtrl(nullptr), mpLRCtrl(nullptr), mpBtnCtrl(nullptr), mpOwner(nullptr), mpPopDetail(nullptr), mpPopBonus(nullptr), mQuestInfoResult(QUEST_INFO_RESULT_NONE), mDispPos(MtVector3::Zero), mIsCleared(true), mIsUpdateDetail(false), mIsMove(false), mIsOrderEnable(false), mIsEnd(false), mIsUpdateAfterDraw(false), mIsWaitOrderProgress(false), mMode(0u) {
    for (u32 i = 0; i < QI_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setBasePointerPriority(8, 1);
    setArcTag(rArchiveListArray::convTagId("uGUIQuestInfo"), 0, false);
}

uGUIQuestInfo::~uGUIQuestInfo() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQuestInfo::createProperty(MtPropertyList& s) {
}

bool uGUIQuestInfo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUEST_INFO_GUI"), 129u, 1466062383l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIQuestInfo::setup() {
    DDON_STUB("uGUIQuestInfo::setup")
    /* stub */
}

void uGUIQuestInfo::kill() {
    if (mpPopDetail != nullptr) {
        mpPopDetail->kill();
        mpPopDetail = nullptr;
    }
    if (mpPopBonus != nullptr) {
        mpPopBonus->kill();
        mpPopBonus = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIQuestInfo::move() {
    this->uGUIBase::move();
}

void uGUIQuestInfo::updatePtr() {
    if (mpPopDetail != nullptr) {
        if (!mpPopDetail->isEnable()) {
            mpPopDetail = nullptr;
        }
    }
    if (mpPopBonus == nullptr) {
        return;
    }
    if (mpPopBonus->isEnable()) {
        return;
    }
    mpPopBonus = nullptr;
}

void uGUIQuestInfo::setIndexData(nQuest::SCHEDULE_ID scheduleId) {
    if (scheduleId == nQuest::INVALID_SCHEDULE_ID) {
        clearDetail();
        return;
    }
    if (scheduleId != mIndexData.getScheduleId() || mIsCleared) {
        mIndexData = nQuest::cGUIInfoData(scheduleId);
        if (nQuest::getQuestLogDispType(mIndexData.getQuestType()) == nQuest::QUEST_UI_DISP_TYPE_MAIN) {
            mTexLoader.request(mIndexData.getQuestIdU32(), false);
        }
        mQuestInfoResult = 0;
        mIsUpdateDetail = true;
        setFlowId(FLOW_WAIT);
    }
}

void uGUIQuestInfo::setFocus(bool isFocus) {
    mIsMove = isFocus;
    mQuestInfoResult = 0;
    setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimWindowFrame), isFocus);
}

void uGUIQuestInfo::clearDetail() {
    setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimEmblem), false);
    setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgTitle), "", 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimPeriod), false);
    setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgPeriod), "", 0u, false);
    if (mMain.mpObjTexPeriod != nullptr) {
        mMain.mpObjTexPeriod->setVisible(false);
    }
    setInstanceVisible(static_cast<cGUIInstance*>(mDetail.mScrollCtrl.getInstNullScroll()), false);
    if (mDetail.mScrollCtrl.mBar.mpInstance != nullptr) {
        mDetail.mScrollCtrl.mBar.mpInstance->setVisible(false);
    }
    clearFocus();
    mIndexData.resetInfoData();
    mQuestInfoResult = 0;
    mIsCleared = true;
}

void uGUIQuestInfo::adjustScale() {
    // Approximate from the ELF
    float t0 = 1.0f;
    const f32 fScaleRate = getScaleForDefaultResolution(t0);
    cGUIInstNull* t1 = mpInstNullBase;
    if (t1 != nullptr) {
        t1->setScaleX(fScaleRate);
        t1->setScaleY(fScaleRate);
        t1->setScaleZ(fScaleRate);
        f32 t2 = mDispPos.x;
        f32 t3 = mDispPos.y;
        f32 t4 = mDispPos.z;
        mPos.x = t2 * fScaleRate;
        mPos.y = t3 * fScaleRate;
        mPos.z = t4 * fScaleRate;
        mPos.pad_ = 0.0f;
        uGUIPopRmcQuestInfo* t5 = mpPopBonus;
        if (t5 != nullptr) {
            cGUIInstNull* t6 = mMain.mpInstNullBonus;
            MtVector2 frame48(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t6), mPos));
            uGUIPopRmcQuestInfo* t7 = mpPopBonus;
            f32 t8 = frame48.x;
            f32 t9 = frame48.y;
            t7->mPos.x = t8;
            t7->mPos.y = t9;
            t7->mPos.z = 0.0f;
            t7->mPos.pad_ = 0.0f;
            uGUIPopDetail01* t10 = mpPopDetail;
            if (t10 != nullptr) {
                cGUIInstNull* t11 = mMain.mpInstNullDetail;
                MtVector2 frame56(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t11), mPos));
                uGUIPopDetail01* t12 = mpPopDetail;
                f32 t13 = frame56.x;
                f32 t14 = frame56.y;
                t12->mPos.x = t13;
                t12->mPos.y = t14;
                t12->mPos.z = 0.0f;
                t12->mPos.pad_ = 0.0f;
            }
        } else {
            uGUIPopDetail01* t10 = mpPopDetail;
            if (t10 != nullptr) {
                cGUIInstNull* t11 = mMain.mpInstNullDetail;
                MtVector2 frame56(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t11), mPos));
                uGUIPopDetail01* t12 = mpPopDetail;
                f32 t13 = frame56.x;
                f32 t14 = frame56.y;
                t12->mPos.x = t13;
                t12->mPos.y = t14;
                t12->mPos.z = 0.0f;
                t12->mPos.pad_ = 0.0f;
            }
        }
    } else {
        f32 t2 = mDispPos.x;
        f32 t3 = mDispPos.y;
        f32 t4 = mDispPos.z;
        mPos.x = t2 * fScaleRate;
        mPos.y = t3 * fScaleRate;
        mPos.z = t4 * fScaleRate;
        mPos.pad_ = 0.0f;
        uGUIPopRmcQuestInfo* t5 = mpPopBonus;
        if (t5 != nullptr) {
            cGUIInstNull* t6 = mMain.mpInstNullBonus;
            MtVector2 frame48(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t6), mPos));
            uGUIPopRmcQuestInfo* t7 = mpPopBonus;
            f32 t8 = frame48.x;
            f32 t9 = frame48.y;
            t7->mPos.x = t8;
            t7->mPos.y = t9;
            t7->mPos.z = 0.0f;
            t7->mPos.pad_ = 0.0f;
            uGUIPopDetail01* t10 = mpPopDetail;
            if (t10 != nullptr) {
                cGUIInstNull* t11 = mMain.mpInstNullDetail;
                MtVector2 frame56(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t11), mPos));
                uGUIPopDetail01* t12 = mpPopDetail;
                f32 t13 = frame56.x;
                f32 t14 = frame56.y;
                t12->mPos.x = t13;
                t12->mPos.y = t14;
                t12->mPos.z = 0.0f;
                t12->mPos.pad_ = 0.0f;
            }
        } else {
            uGUIPopDetail01* t10 = mpPopDetail;
            if (t10 != nullptr) {
                cGUIInstNull* t11 = mMain.mpInstNullDetail;
                MtVector2 frame56(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(t11), mPos));
                uGUIPopDetail01* t12 = mpPopDetail;
                f32 t13 = frame56.x;
                f32 t14 = frame56.y;
                t12->mPos.x = t13;
                t12->mPos.y = t14;
                t12->mPos.z = 0.0f;
                t12->mPos.pad_ = 0.0f;
            }
        }
    }
}

void uGUIQuestInfo::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    if (mpUDCtrl != nullptr) {
        mpUDCtrl->mCtrlF = mpUDCtrl->mCtrlF | 8u;
    }
    if (mpLRCtrl != nullptr) {
        mpLRCtrl->mCtrlF = mpLRCtrl->mCtrlF | 8u;
    }
    if (mpBtnCtrl != nullptr) {
        mpBtnCtrl->mCtrlF = mpBtnCtrl->mCtrlF | 8u;
    }
    clearFocus();
    u32 v8_0 = mFlowId;
    if (v8_0 != 4) {
        if (v8_0 != 2) {
            if (v8_0 == 1) {
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                }
            }
            return;
        } else {
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpUDCtrl != nullptr) {
                mpUDCtrl->mCtrlF = mpUDCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
            adjustCursor();
            return;
        }
    } else {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestInfo::updateExit);
        return;
    }
}

void uGUIQuestInfo::moveInput() {
    if (mpOwner != nullptr && mpOwner->mInputEventId != 0) {
        return;
    }
    if (mQuestInfoResult != 0) {
        return;
    }
    switch (mFlowId) {
        case FLOW_WAIT:
            if (mIsMove) {
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->execute();
                }
            } else if (!mIsUpdateDetail && mIndexData.getScheduleId() != nQuest::INVALID_SCHEDULE_ID) {
                if (mpLRCtrl != nullptr) {
                    mpLRCtrl->execute();
                }
                if (mpBtnCtrl != nullptr) {
                    mpBtnCtrl->execute();
                }
            }
            break;
        case FLOW_INFO:
            mIsOrderEnable = sQuestManagerExt::getInstance()->isEnableOrderButton(mIndexData.getScheduleId());
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
            if (mpUDCtrl != nullptr) {
                mpUDCtrl->execute();
            }
            if (mpLRCtrl != nullptr) {
                mpLRCtrl->execute();
            }
            if (mpBtnCtrl != nullptr) {
                mpBtnCtrl->execute();
            }
            mDetail.mScrollCtrl.executeCtrl();
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
            break;
    }
}

void uGUIQuestInfo::moveEvent() {
    // Approximate from the ELF
    if (getInputEvent() != 68) {
        if (getInputEvent() == 67) {
            if (mFlowId == 2) {
                if (mIsWaitOrderProgress) {
                    mIsWaitOrderProgress = false;
                    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
                    t0->cancelReqQuestOrder(mIndexData.getScheduleId());
                    mIsMove = false;
                    setFlowId(1u);
                    mQuestInfoResult = 2;
                    clearFocus();
                } else {
                    mIsMove = false;
                    setFlowId(1u);
                    mQuestInfoResult = 2;
                    clearFocus();
                }
            }
        } else {
            if (getInputEvent() == 66) {
                eventDecide();
            }
        }
    } else {
        if (mFlowId == 2) {
            adjustCursor();
        }
    }
}

void uGUIQuestInfo::updateMove() {
    // Approximate from the ELF
    if (!mIsWaitOrderProgress) {
        if (mIsEnd) {
            mEndType = 0;
            setFlowId(4u);
        } else {
            if (mFlowId != 3) {
                if (mFlowId == 1) {
                    if (!mIsUpdateDetail) {
                        if (mIsMove) {
                            setFlowId(2u);
                        }
                    } else {
                        setupDetail();
                        if (!mIsUpdateDetail) {
                            if (mIsMove) {
                                setFlowId(2u);
                            }
                        }
                    }
                }
            } else {
                if (sQuestManagerExt::getInstance()->isFinishedOrderLightQuest()) {
                    setFlowId(1u);
                }
            }
            if (!mIsUpdateDetail) {
                mMain.mBtnYes.setEnable(mIsOrderEnable);
                if (mDetail.mReward.mRewardIndex < mDetail.mScrollCtrl.mInfoArray.mLength) {
                    cListInfo* pInfo = static_cast<cListInfo*>(mDetail.mScrollCtrl.mInfoArray.getBuffer()[static_cast<int>(mDetail.mReward.mRewardIndex)]);
                    if (pInfo != nullptr) {
                        if (pInfo->mIsReward) {
                            bool t2 = pInfo->mIsMouseCheck;
                            (&mDetail.mReward.mReward[0].mIcon)->update();
                            mDetail.mReward.mReward[0].mIcon.setAutoDispName(t2, true);
                            (&mDetail.mReward.mReward[1].mIcon)->update();
                            mDetail.mReward.mReward[1].mIcon.setAutoDispName(t2, true);
                            (&mDetail.mReward.mReward[2].mIcon)->update();
                            mDetail.mReward.mReward[2].mIcon.setAutoDispName(t2, true);
                            (&mDetail.mReward.mReward[3].mIcon)->update();
                            mDetail.mReward.mReward[3].mIcon.setAutoDispName(t2, true);
                            (&mDetail.mReward.mReward[4].mIcon)->update();
                            mDetail.mReward.mReward[4].mIcon.setAutoDispName(t2, true);
                            mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                            (&mMain.mBtnYes)->update();
                            (&mMain.mBtnNo)->update();
                            updateItemDetail();
                        } else {
                            (&mDetail.mReward.mReward[0].mIcon)->update();
                            mDetail.mReward.mReward[0].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[1].mIcon)->update();
                            mDetail.mReward.mReward[1].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[2].mIcon)->update();
                            mDetail.mReward.mReward[2].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[3].mIcon)->update();
                            mDetail.mReward.mReward[3].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[4].mIcon)->update();
                            mDetail.mReward.mReward[4].mIcon.setAutoDispName(false, true);
                            mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                            (&mMain.mBtnYes)->update();
                            (&mMain.mBtnNo)->update();
                            updateItemDetail();
                        }
                    } else {
                        (&mDetail.mReward.mReward[0].mIcon)->update();
                        mDetail.mReward.mReward[0].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[1].mIcon)->update();
                        mDetail.mReward.mReward[1].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[2].mIcon)->update();
                        mDetail.mReward.mReward[2].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[3].mIcon)->update();
                        mDetail.mReward.mReward[3].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[4].mIcon)->update();
                        mDetail.mReward.mReward[4].mIcon.setAutoDispName(false, true);
                        mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                        (&mMain.mBtnYes)->update();
                        (&mMain.mBtnNo)->update();
                        updateItemDetail();
                    }
                } else {
                    (&mDetail.mReward.mReward[0].mIcon)->update();
                    mDetail.mReward.mReward[0].mIcon.setAutoDispName(false, true);
                    (&mDetail.mReward.mReward[1].mIcon)->update();
                    mDetail.mReward.mReward[1].mIcon.setAutoDispName(false, true);
                    (&mDetail.mReward.mReward[2].mIcon)->update();
                    mDetail.mReward.mReward[2].mIcon.setAutoDispName(false, true);
                    (&mDetail.mReward.mReward[3].mIcon)->update();
                    mDetail.mReward.mReward[3].mIcon.setAutoDispName(false, true);
                    (&mDetail.mReward.mReward[4].mIcon)->update();
                    mDetail.mReward.mReward[4].mIcon.setAutoDispName(false, true);
                    mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                    (&mMain.mBtnYes)->update();
                    (&mMain.mBtnNo)->update();
                    updateItemDetail();
                }
            }
            mTexLoader.update(getDeltaTime());
        }
    } else {
        sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
        bool t1 = t0->isQuestOrderProgress(mIndexData.getScheduleId());
        if (!t1) {
            if (mIsEnd) {
                mEndType = 0;
                setFlowId(4u);
            } else {
                if (mFlowId == 3) {
                    if (sQuestManagerExt::getInstance()->isFinishedOrderLightQuest()) {
                        setFlowId(1u);
                    }
                } else {
                    if (mFlowId == 1) {
                        if (!mIsUpdateDetail) {
                            if (mIsMove) {
                                setFlowId(2u);
                            }
                        } else {
                            setupDetail();
                            if (!mIsUpdateDetail) {
                                if (mIsMove) {
                                    setFlowId(2u);
                                }
                            }
                        }
                    }
                }
                if (!mIsUpdateDetail) {
                    mMain.mBtnYes.setEnable(mIsOrderEnable);
                    if (mDetail.mReward.mRewardIndex < mDetail.mScrollCtrl.mInfoArray.mLength) {
                        cListInfo* pInfo = static_cast<cListInfo*>(mDetail.mScrollCtrl.mInfoArray.getBuffer()[static_cast<int>(mDetail.mReward.mRewardIndex)]);
                        if (pInfo != nullptr) {
                            if (pInfo->mIsReward) {
                                bool t2 = pInfo->mIsMouseCheck;
                                (&mDetail.mReward.mReward[0].mIcon)->update();
                                mDetail.mReward.mReward[0].mIcon.setAutoDispName(t2, true);
                                (&mDetail.mReward.mReward[1].mIcon)->update();
                                mDetail.mReward.mReward[1].mIcon.setAutoDispName(t2, true);
                                (&mDetail.mReward.mReward[2].mIcon)->update();
                                mDetail.mReward.mReward[2].mIcon.setAutoDispName(t2, true);
                                (&mDetail.mReward.mReward[3].mIcon)->update();
                                mDetail.mReward.mReward[3].mIcon.setAutoDispName(t2, true);
                                (&mDetail.mReward.mReward[4].mIcon)->update();
                                mDetail.mReward.mReward[4].mIcon.setAutoDispName(t2, true);
                                mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                                (&mMain.mBtnYes)->update();
                                (&mMain.mBtnNo)->update();
                                updateItemDetail();
                            } else {
                                (&mDetail.mReward.mReward[0].mIcon)->update();
                                mDetail.mReward.mReward[0].mIcon.setAutoDispName(false, true);
                                (&mDetail.mReward.mReward[1].mIcon)->update();
                                mDetail.mReward.mReward[1].mIcon.setAutoDispName(false, true);
                                (&mDetail.mReward.mReward[2].mIcon)->update();
                                mDetail.mReward.mReward[2].mIcon.setAutoDispName(false, true);
                                (&mDetail.mReward.mReward[3].mIcon)->update();
                                mDetail.mReward.mReward[3].mIcon.setAutoDispName(false, true);
                                (&mDetail.mReward.mReward[4].mIcon)->update();
                                mDetail.mReward.mReward[4].mIcon.setAutoDispName(false, true);
                                mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                                (&mMain.mBtnYes)->update();
                                (&mMain.mBtnNo)->update();
                                updateItemDetail();
                            }
                        } else {
                            (&mDetail.mReward.mReward[0].mIcon)->update();
                            mDetail.mReward.mReward[0].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[1].mIcon)->update();
                            mDetail.mReward.mReward[1].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[2].mIcon)->update();
                            mDetail.mReward.mReward[2].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[3].mIcon)->update();
                            mDetail.mReward.mReward[3].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[4].mIcon)->update();
                            mDetail.mReward.mReward[4].mIcon.setAutoDispName(false, true);
                            mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                            (&mMain.mBtnYes)->update();
                            (&mMain.mBtnNo)->update();
                            updateItemDetail();
                        }
                    } else {
                        (&mDetail.mReward.mReward[0].mIcon)->update();
                        mDetail.mReward.mReward[0].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[1].mIcon)->update();
                        mDetail.mReward.mReward[1].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[2].mIcon)->update();
                        mDetail.mReward.mReward[2].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[3].mIcon)->update();
                        mDetail.mReward.mReward[3].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[4].mIcon)->update();
                        mDetail.mReward.mReward[4].mIcon.setAutoDispName(false, true);
                        mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                        (&mMain.mBtnYes)->update();
                        (&mMain.mBtnNo)->update();
                        updateItemDetail();
                    }
                }
                mTexLoader.update(getDeltaTime());
            }
        } else {
            order();
            mIsWaitOrderProgress = false;
            if (mIsEnd) {
                mEndType = 0;
                setFlowId(4u);
            } else {
                if (mFlowId == 3) {
                    if (sQuestManagerExt::getInstance()->isFinishedOrderLightQuest()) {
                        setFlowId(1u);
                    }
                } else {
                    if (mFlowId == 1) {
                        if (mIsUpdateDetail) {
                            setupDetail();
                            if (!mIsUpdateDetail) {
                                if (mIsMove) {
                                    setFlowId(2u);
                                }
                            }
                        } else {
                            if (mIsMove) {
                                setFlowId(2u);
                            }
                        }
                    }
                }
                if (!mIsUpdateDetail) {
                    mMain.mBtnYes.setEnable(mIsOrderEnable);
                    if (mDetail.mReward.mRewardIndex < mDetail.mScrollCtrl.mInfoArray.mLength) {
                        cListInfo* pInfo = static_cast<cListInfo*>(mDetail.mScrollCtrl.mInfoArray.getBuffer()[static_cast<int>(mDetail.mReward.mRewardIndex)]);
                        if (pInfo != nullptr) {
                            if (pInfo->mIsReward) {
                                bool t2 = pInfo->mIsMouseCheck;
                                (&mDetail.mReward.mReward[0].mIcon)->update();
                                mDetail.mReward.mReward[0].mIcon.setAutoDispName(t2, true);
                                (&mDetail.mReward.mReward[1].mIcon)->update();
                                mDetail.mReward.mReward[1].mIcon.setAutoDispName(t2, true);
                                (&mDetail.mReward.mReward[2].mIcon)->update();
                                mDetail.mReward.mReward[2].mIcon.setAutoDispName(t2, true);
                                (&mDetail.mReward.mReward[3].mIcon)->update();
                                mDetail.mReward.mReward[3].mIcon.setAutoDispName(t2, true);
                                (&mDetail.mReward.mReward[4].mIcon)->update();
                                mDetail.mReward.mReward[4].mIcon.setAutoDispName(t2, true);
                                mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                                (&mMain.mBtnYes)->update();
                                (&mMain.mBtnNo)->update();
                                updateItemDetail();
                            } else {
                                (&mDetail.mReward.mReward[0].mIcon)->update();
                                mDetail.mReward.mReward[0].mIcon.setAutoDispName(false, true);
                                (&mDetail.mReward.mReward[1].mIcon)->update();
                                mDetail.mReward.mReward[1].mIcon.setAutoDispName(false, true);
                                (&mDetail.mReward.mReward[2].mIcon)->update();
                                mDetail.mReward.mReward[2].mIcon.setAutoDispName(false, true);
                                (&mDetail.mReward.mReward[3].mIcon)->update();
                                mDetail.mReward.mReward[3].mIcon.setAutoDispName(false, true);
                                (&mDetail.mReward.mReward[4].mIcon)->update();
                                mDetail.mReward.mReward[4].mIcon.setAutoDispName(false, true);
                                mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                                (&mMain.mBtnYes)->update();
                                (&mMain.mBtnNo)->update();
                                updateItemDetail();
                            }
                        } else {
                            (&mDetail.mReward.mReward[0].mIcon)->update();
                            mDetail.mReward.mReward[0].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[1].mIcon)->update();
                            mDetail.mReward.mReward[1].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[2].mIcon)->update();
                            mDetail.mReward.mReward[2].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[3].mIcon)->update();
                            mDetail.mReward.mReward[3].mIcon.setAutoDispName(false, true);
                            (&mDetail.mReward.mReward[4].mIcon)->update();
                            mDetail.mReward.mReward[4].mIcon.setAutoDispName(false, true);
                            mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                            (&mMain.mBtnYes)->update();
                            (&mMain.mBtnNo)->update();
                            updateItemDetail();
                        }
                    } else {
                        (&mDetail.mReward.mReward[0].mIcon)->update();
                        mDetail.mReward.mReward[0].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[1].mIcon)->update();
                        mDetail.mReward.mReward[1].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[2].mIcon)->update();
                        mDetail.mReward.mReward[2].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[3].mIcon)->update();
                        mDetail.mReward.mReward[3].mIcon.setAutoDispName(false, true);
                        (&mDetail.mReward.mReward[4].mIcon)->update();
                        mDetail.mReward.mReward[4].mIcon.setAutoDispName(false, true);
                        mDetail.mScrollCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                        (&mMain.mBtnYes)->update();
                        (&mMain.mBtnNo)->update();
                        updateItemDetail();
                    }
                }
                mTexLoader.update(getDeltaTime());
            }
        }
    }
}

void uGUIQuestInfo::updateExit() {
    end();
    if (mpPopDetail != nullptr) {
        mpPopDetail->mIsDraw = false;
    }
    if (mpPopBonus == nullptr) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) != 18434) {
        return;
    }
    mpPopBonus->callbackChangeVisibleTrueToFalse();
}

__attribute__((weak)) void uGUIQuestInfo::setupDetail() {
    DDON_STUB("uGUIQuestInfo::setupDetail")
    /* stub */
}

void uGUIQuestInfo::addInfo(cGUIInstance* pInst, cGUIObject* pObj, s32& list_pos, s32& length, bool isReward) {
    uGUIQuestInfo::cListInfo* t0 = new (16u) uGUIQuestInfo::cListInfo;
    s32 t1 = list_pos;
    t0->mTopPos = static_cast<float>(t1);
    t0->mBottomPos = static_cast<float>(t1 + (length));
    t0->mpInstPointerTarget = pInst;
    t0->mpObjPointerTarget = pObj;
    t0->mIsReward = isReward;
    if (isReward) {
        t0->mItemType = 1;
        t0->mMouseTopPos = static_cast<float>(t1);
        t0->mMouseBottomPos = 42.0f + static_cast<float>(t1);
        mDetail.mReward.mRewardIndex = mDetail.mScrollCtrl.length();
    }
    if (t0 != nullptr) {
        u32 t2 = mDetail.mScrollCtrl.mInfoArray.mLength;
        u32 t3 = mDetail.mScrollCtrl.mInfoArray.mBufsiz;
        if (t2 < t3) {
            mDetail.mScrollCtrl.mInfoArray.mLength = t2 + 1u;
            mDetail.mScrollCtrl.mInfoArray.mpArray[t2] = static_cast<MtObject*>(t0);
            list_pos = (length) + (list_pos);
            length = 0;
        } else {
            void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
            memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
            memcpy(t4, static_cast<const void*>(mDetail.mScrollCtrl.mInfoArray.mpArray), static_cast<size_t>(mDetail.mScrollCtrl.mInfoArray.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDetail.mScrollCtrl.mInfoArray.mpArray));
            mDetail.mScrollCtrl.mInfoArray.mpArray = static_cast<MtObject* *>(t4);
            mDetail.mScrollCtrl.mInfoArray.mBufsiz = t3 + 32u;
            u32 t5 = mDetail.mScrollCtrl.mInfoArray.mLength;
            mDetail.mScrollCtrl.mInfoArray.mLength = t5 + 1u;
            mDetail.mScrollCtrl.mInfoArray.mpArray[t5] = static_cast<MtObject*>(t0);
            list_pos = (length) + (list_pos);
            length = 0;
        }
    } else {
        list_pos = (length) + (list_pos);
        length = 0;
    }
}

void uGUIQuestInfo::setupItemIcon(u32& count, u32 id, u32 num, bool isRandom, bool isOffset) {
    // Approximate from the ELF
    u32 t0 = count;
    if (t0 <= 4u) {
        if (t0 != 0) {
            cGUIInstNull* t1 = mDetail.mReward.mReward[0].mpInstNull;
            if (t1 != nullptr) {
                const f32 base_pos = t1->mPosition.x;
                s32 t2 = mVar.param_itemlist;
                if (isOffset) {
                    s32 t3 = mVar.param_spacing_reward;
                    cGUIInstNull* t4 = mDetail.mReward.mReward[t0].mpInstNull;
                    if (t4 != nullptr) {
                        t4->setPositionX(base_pos + static_cast<float>(t3 + (t0 * t2)));
                    }
                    if (isRandom) {
                        mDetail.mReward.mReward[t0].mIcon.setUnknown(false);
                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                        u32 t11 = count;
                        count = t11 + 1u;
                    } else {
                        if (id != 0) {
                            if (num != 0) {
                                sItemManager* t12 = sItemManager::getInstance();
                                rItemList::rItemParam* pParam = t12->getItemParam(id);
                                mDetail.mReward.mReward[t0].mIcon.setIconFromId(id);
                                if (pParam != nullptr) {
                                    u8 t15 = pParam->mCategory;
                                    if (t15 != 3) {
                                        mDetail.mReward.mReward[t0].mIcon.setNum(num);
                                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                        u32 t11 = count;
                                    } else {
                                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                        u32 t11 = count;
                                    }
                                } else {
                                    cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                    setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                    u32 t11 = count;
                                }
                                count = (count) + 1u;
                            }
                        }
                    }
                } else {
                    cGUIInstNull* t4 = mDetail.mReward.mReward[t0].mpInstNull;
                    if (t4 != nullptr) {
                        t4->setPositionX(base_pos + static_cast<float>(t0 * t2));
                    }
                    if (isRandom) {
                        mDetail.mReward.mReward[t0].mIcon.setUnknown(false);
                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                        u32 t11 = count;
                        count = t11 + 1u;
                    } else {
                        if (id != 0) {
                            if (num != 0) {
                                sItemManager* t12 = sItemManager::getInstance();
                                rItemList::rItemParam* pParam = t12->getItemParam(id);
                                mDetail.mReward.mReward[t0].mIcon.setIconFromId(id);
                                if (pParam != nullptr) {
                                    u8 t15 = pParam->mCategory;
                                    if (t15 != 3) {
                                        mDetail.mReward.mReward[t0].mIcon.setNum(num);
                                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                        u32 t11 = count;
                                    } else {
                                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                        u32 t11 = count;
                                    }
                                } else {
                                    cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                    setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                    u32 t11 = count;
                                }
                                count = (count) + 1u;
                            }
                        }
                    }
                }
            } else {
                s32 t2 = mVar.param_itemlist;
                if (isOffset) {
                    s32 t3 = mVar.param_spacing_reward;
                    cGUIInstNull* t4 = mDetail.mReward.mReward[t0].mpInstNull;
                    if (t4 != nullptr) {
                        t4->setPositionX(0.0f + static_cast<float>(t3 + (t0 * t2)));
                    }
                    if (isRandom) {
                        mDetail.mReward.mReward[t0].mIcon.setUnknown(false);
                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                        u32 t11 = count;
                        count = t11 + 1u;
                    } else {
                        if (id != 0) {
                            if (num != 0) {
                                sItemManager* t12 = sItemManager::getInstance();
                                rItemList::rItemParam* pParam = t12->getItemParam(id);
                                mDetail.mReward.mReward[t0].mIcon.setIconFromId(id);
                                if (pParam != nullptr) {
                                    u8 t15 = pParam->mCategory;
                                    if (t15 != 3) {
                                        mDetail.mReward.mReward[t0].mIcon.setNum(num);
                                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                        u32 t11 = count;
                                    } else {
                                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                        u32 t11 = count;
                                    }
                                } else {
                                    cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                    setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                    u32 t11 = count;
                                }
                                count = (count) + 1u;
                            }
                        }
                    }
                } else {
                    cGUIInstNull* t4 = mDetail.mReward.mReward[t0].mpInstNull;
                    if (t4 != nullptr) {
                        t4->setPositionX(0.0f + static_cast<float>(t0 * t2));
                    }
                    if (isRandom) {
                        mDetail.mReward.mReward[t0].mIcon.setUnknown(false);
                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                        u32 t11 = count;
                        count = t11 + 1u;
                    } else {
                        if (id != 0) {
                            if (num != 0) {
                                sItemManager* t12 = sItemManager::getInstance();
                                rItemList::rItemParam* pParam = t12->getItemParam(id);
                                mDetail.mReward.mReward[t0].mIcon.setIconFromId(id);
                                if (pParam != nullptr) {
                                    u8 t15 = pParam->mCategory;
                                    if (t15 != 3) {
                                        mDetail.mReward.mReward[t0].mIcon.setNum(num);
                                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                        u32 t11 = count;
                                    } else {
                                        cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                        u32 t11 = count;
                                    }
                                } else {
                                    cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                    setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                    u32 t11 = count;
                                }
                                count = (count) + 1u;
                            }
                        }
                    }
                }
            }
        } else {
            if (isRandom) {
                mDetail.mReward.mReward[t0].mIcon.setUnknown(false);
                cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                u32 t11 = count;
                count = t11 + 1u;
            } else {
                if (id != 0) {
                    if (num != 0) {
                        sItemManager* t12 = sItemManager::getInstance();
                        rItemList::rItemParam* pParam = t12->getItemParam(id);
                        mDetail.mReward.mReward[t0].mIcon.setIconFromId(id);
                        if (pParam != nullptr) {
                            u8 t15 = pParam->mCategory;
                            if (t15 != 3) {
                                mDetail.mReward.mReward[t0].mIcon.setNum(num);
                                cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                u32 t11 = count;
                            } else {
                                cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                                setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                                u32 t11 = count;
                            }
                        } else {
                            cGUIInstNull* t8 = mDetail.mReward.mReward[t0].mpInstNull;
                            setInstanceVisible(static_cast<cGUIInstance*>(t8), true);
                            u32 t11 = count;
                        }
                        count = (count) + 1u;
                    }
                }
            }
        }
    }
}

void uGUIQuestInfo::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    pItemBase->mpObjPointerTarget = pInfo->mpObjPointerTarget;
    pItemBase->mpInstPointerTarget = pInfo->mpInstPointerTarget;
}

void uGUIQuestInfo::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
}

void uGUIQuestInfo::order() {
    mQuestInfoResult = QUEST_INFO_RESULT_DECIDE;
    u32 next_flow = FLOW_WAIT;
    if (nQuest::getQuestLogDispType(mIndexData.getQuestType()) == 2) {
        sQuestManagerExt::getInstance()->requestOrderLightQuest(mIndexData.getScheduleId());
        next_flow = FLOW_ORDER_WAIT;
    }
    mIsMove = false;
    setFlowId(next_flow);
    clearFocus();
}

void uGUIQuestInfo::cancelInfo() {
    mIsMove = false;
    setFlowId(1u);
    mQuestInfoResult = 2;
    clearFocus();
}

void uGUIQuestInfo::adjustCursor() {
    if (mpLRCtrl != nullptr) {
        mpLRCtrl->mCtrlF = mpLRCtrl->mCtrlF | 8u;
    }
    if (mpBtnCtrl != nullptr) {
        mpBtnCtrl->mCtrlF = mpBtnCtrl->mCtrlF | 8u;
    }
    if (mpPopDetail != nullptr) {
        mpPopDetail->mIsDraw = false;
        mMain.mGuide.setDispBit(0u);
    }
    mDrawItemId = 0;
    mSelectItemId = 0;
    if (mpPopBonus != nullptr) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16) = t0 | 2048u;
        if ((t0 & 18439u) == 18434) {
            if (((t0 | 2048u) & 18439u) != 18434) {
                mpPopBonus->callbackChangeVisibleTrueToFalse();
            }
        }
    }
    clearFocus();
    s32 v4_9;
    if (mpUDCtrl == nullptr) {
        v4_9 = 0;
    } else {
        v4_9 = mpUDCtrl->getCurrentPos();
    }
    s32 v5_10;
    if (mpLRCtrl == nullptr) {
        v5_10 = 0;
    } else {
        v5_10 = mpLRCtrl->getCurrentPos();
    }
    if (static_cast<unsigned int>(v4_9) >= mDetail.mScrollCtrl.mInfoArray.mLength) {
        cHorizontalList* t2 = mpBtnCtrl;
        if (t2 != nullptr) {
            t2->mCtrlF = t2->mCtrlF & 0xFFFFFFF7u;
            if (t2->mCurrentPos != 0) {
                mMain.mBtnNo.uGUIBase::cReferenceUIButton::setFocus(true);
                return;
            }
        }
        (&mMain.mBtnYes)->setFocus(true);
        return;
    } else {
        mDetail.mScrollCtrl.setListPos(static_cast<u32>(v4_9), false);
        if (static_cast<unsigned int>(v4_9) < mDetail.mScrollCtrl.mInfoArray.mLength) {
            MtObject* * v6_1 = mDetail.mScrollCtrl.mInfoArray.mpArray;
            if (v6_1[v4_9] != nullptr) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v6_1[v4_9]) + 56)) != 0) {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v6_1[v4_9]) + 8)) != 0) {
                        if (static_cast<unsigned int>(v5_10) <= 4) {
                            if (mpLRCtrl != nullptr) {
                                mpLRCtrl->mCtrlF = mpLRCtrl->mCtrlF & 0xFFFFFFF7u;
                            }
                            (&mDetail.mReward.mReward[static_cast<unsigned int>(v5_10)].mIcon)->setFocus(true);
                            u32 t1 = mDetail.mReward.mReward[static_cast<unsigned int>(v5_10)].mIcon.getItemId();
                            mSelectItemId = t1;
                            setupItemDetail(t1);
                            return;
                        }
                    }
                }
            }
        }
    }
    u32 v8_0;
    if (mDetail.mScrollCtrl.mpOwner == nullptr) {
        v8_0 = 10;
    } else {
        v8_0 = mDetail.mScrollCtrl.mpOwner->getBasePointerPriority();
    }
    mDetail.mScrollCtrl.mIsAutoDispPointer = true;
    mDetail.mScrollCtrl.mPointerPrio = v8_0;
}

void uGUIQuestInfo::clearFocus() {
    // Approximate from the ELF
    mDetail.mReward.mReward[0].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    mDetail.mReward.mReward[1].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    mDetail.mReward.mReward[2].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    mDetail.mReward.mReward[3].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    mDetail.mReward.mReward[4].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    (&mMain.mBtnYes)->setFocus(false);
    mMain.mBtnNo.uGUIBase::cReferenceUIButton::setFocus(false);
    if (mDetail.mScrollCtrl.mpOwner != nullptr) {
        mDetail.mScrollCtrl.mIsAutoDispPointer = false;
        mDetail.mScrollCtrl.mPointerPrio = mDetail.mScrollCtrl.mpOwner->getBasePointerPriority();
    } else {
        mDetail.mScrollCtrl.mIsAutoDispPointer = false;
        mDetail.mScrollCtrl.mPointerPrio = 10;
    }
}

void uGUIQuestInfo::setupItemDetail(u32 item_id) {
    if (mpPopDetail == nullptr) {
        return;
    }
    mpPopDetail->mIsDraw = false;
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(item_id);
    if (pParam == nullptr) {
        return;
    }
    mpPopDetail->setItemParam(static_cast<cItemParam*>(nullptr), pParam, nCharacterData::EQUIP_SLOT_TYPE_START);
    mpPopDetail->mIsDraw = true;
    if (static_cast<int>(mpPopDetail->mRefPageDot.mDispPageNum) > 1) {
        if (mpPopDetail->isVisible()) {
            mMain.mGuide.setDispBit(1u);
        }
    }
    mDrawItemId = item_id;
    if (mpPopBonus == nullptr) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpPopBonus) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) != 18434) {
        return;
    }
    mpPopBonus->callbackChangeVisibleTrueToFalse();
}

__attribute__((weak)) void uGUIQuestInfo::updateItemDetail() {
    DDON_STUB("uGUIQuestInfo::updateItemDetail")
    /* stub */
}

void uGUIQuestInfo::eventDecide() {
    if (mFlowId != 2) {
        return;
    }
    if (mIsWaitOrderProgress) {
        return;
    }
    mIsWaitOrderProgress = true;
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    t0->reqQuestOrder(mIndexData.getScheduleId());
    sQuestManagerExt* t2 = sQuestManagerExt::getInstance();
    bool t3 = t2->isQuestOrderProgress(mIndexData.getScheduleId());
    if (!t3) {
        return;
    }
    order();
    mIsWaitOrderProgress = false;
}

__attribute__((weak)) u32 uGUIQuestInfo::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIQuestInfo::evCtrlDecide")
    return {};
}

u32 uGUIQuestInfo::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (mFlowId == 2) {
            msg->changeSE = 5;
            setInputEvent(67u);
            return 1;
        }
    } else {
        if (mFlowId == 2) {
            setInputEvent(67u);
            return 1;
        }
    }
    return 0;
}

u32 uGUIQuestInfo::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    if (mFlowId == FLOW_INFO) {
        if (msg != nullptr) {
            if (msg->pSender == mpUDCtrl) {
                const u32 select = mpUDCtrl != nullptr ? mpUDCtrl->getCurrentPos() : 0;
                if (select < mDetail.mScrollCtrl.mInfoArray.length()) {
                    if (mpLRCtrl != nullptr) {
                        mpLRCtrl->setCurrentPos(0, false);
                    }
                } else if (mIsOrderEnable) {
                    if (mpBtnCtrl != nullptr) {
                        mpBtnCtrl->setCurrentPos(0, false);
                    }
                } else {
                    if (mpBtnCtrl != nullptr) {
                        mpBtnCtrl->setCurrentPos(1, false);
                    }
                }
            }
            msg->changeSE = 2;
        }
        setInputEvent(68);
    }
    return 0;
}

__attribute__((weak)) u32 uGUIQuestInfo::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUIQuestInfo::evCtrlMouseClick")
    return {};
}

inline uGUIQuestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestInfo::MyDTI uGUIQuestInfo::DTI("uGUIQuestInfo", &::uGUIBase::DTI, 8032ul, 0u, 0u);

MtObject* uGUIQuestInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestInfo(0u);
}

uGUIQuestInfo::stDetail::stDetail() {
    DDON_STUB("uGUIQuestInfo::stDetail::stDetail")
    /* stub */
}

const MtDTI& uGUIQuestInfo::cRewardItem::getDTI() const {
    return uGUIQuestInfo::cRewardItem::DTI;
}

inline uGUIQuestInfo::cRewardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestInfo::cRewardItem::MyDTI uGUIQuestInfo::cRewardItem::DTI("uGUIQuestInfo::cRewardItem", &::uGUIBase::cScrollListItemBase::DTI, 2096ul, 0u, 0u);

MtObject* uGUIQuestInfo::cRewardItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestInfo::cRewardItem;
}

const MtDTI& uGUIQuestInfo::cListInfo::getDTI() const {
    return uGUIQuestInfo::cListInfo::DTI;
}

void uGUIQuestInfo::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (mIsReward && pCtrl != nullptr && mpItem != nullptr) {
        cRewardItem* pItem = static_cast<cRewardItem*>(mpItem);
        const u32 num = pItem->mRewardNum < cRewardItem::reward_num ? pItem->mRewardNum : cRewardItem::reward_num;
        for (u32 i = 0; i < num; i++) {
            pItem->mReward[i].mIcon.addMouseTouchList(pCtrl, pos, i);
        }
    }
}

inline uGUIQuestInfo::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestInfo::cListInfo::MyDTI uGUIQuestInfo::cListInfo::DTI("uGUIQuestInfo::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

MtObject* uGUIQuestInfo::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestInfo::cListInfo;
}

