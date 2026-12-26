// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include "cpOmGather.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpOmBlink.h"
#include "cpOmComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nDDOModel.h"
#include "nLayout.h"
#include "rLayoutGroupParam.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/sArea.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uGUIPick01.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpOmFell::getDTI() const {
    return cpOmFell::DTI;
}

void* cpOmFell::operator new(size_t sz, u32 align) {
    return cpOmFell::getAllocator()->memAlloc(sz, align, cpOmFell::DTI.getID());
}

cpOmFell::cpOmFell() {
    mbFellOK = false;
}

cpOmFell::~cpOmFell() {
}

void cpOmFell::setup() {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    if (puom->mOmComp.mpOmControl == nullptr) {
        return;
    }
    if (getGatherStatus() != 255) {
        return;
    }
    mRno = 10;
    puom->mOmComp.eraseObjCollision(puom);
    mpModel->mPartsDisp[0] = mpModel->mPartsDisp[0] & 0xFFFFF7FFu;
    setGatherEmpty();
}

void cpOmFell::move() {
    uOmModel* puom = mpModel;
    if (puom != nullptr) {
        uDDOModel* t0 = mpTouchUnit;
        cOmControl* pctrl = puom->getOmCtrl();
        u32 t2 = mRno;
        switch (t2) {
            case 0:
            {
                bool t12 = mIsRquestItemList;
                if (t12) {
                    mIsRquestItemList = false;
                    mRno = 12;
                }
                break;
            }
            case 1:
            {
                const MtDTI* t13 = MtDTI::from("uGUIPick01", MtDTI::mDTI);
                sGUI* t15 = sGUI::getInstance();
                uGUIBase* t16 = static_cast<sGUIExt*>(t15)->newSingletonMenu(t13);
                mpGUISingleton = t16;
                if ((mpGUIPick = static_cast<uGUIPick01*>(t16)) == nullptr) {
                    mRno = 2;
                } else {
                    static_cast<uGUIPick01*>(t16)->setProc(uGUIPick01::PR_ITEM, false);
                    uGUIPick01* t19 = mpGUIPick;
                    cOmControl* t20 = puom->getOmCtrl();
                    t19->setOM(t20, 0u);
                    mRno = 2;
                }
                break;
            }
            case 2:
            {
                uGUIPick01* t23 = mpGUIPick;
                if (t23 != nullptr) {
                    uGUIBase::GUI_RESULT t24 = t23->mResult;
                    if (t24 == uGUIBase::RESULT_EXIT) {
                        if (t23->isUseItem()) {
                            mRno = 4;
                            pctrl->mbItemUsed = true;
                        } else {
                            mRno = 11;
                        }
                    }
                } else {
                    mRno = 11;
                }
                break;
            }
            case 3:
            {
                bool t26 = pctrl->mbCalledItemBreak;
                if (t26) {
                    bool t27 = pctrl->isGatherUseItemBreak();
                    if (t27) {
                        uDDOModel* t28 = mpTouchUnit;
                        if (t28 == nullptr) {
                            mRno = 5;
                        } else {
                            mbLoopAct = false;
                            cpActionManager* t29 = t28->getActMgrPtr();
                            u32 t30 = t29->getActionNo();
                            if ((t30 - 196u) > 30u) {
                                if (t30 > 10u) {
                                    if (t30 == 74) {
                                        cpActionRequest* t32 = t28->getActionRequestPtr();
                                        t32->mTouchAction = 205;
                                        t32->mTouchActionReq = 205;
                                    }
                                } else {
                                    cpActionRequest* t32 = t28->getActionRequestPtr();
                                    t32->mTouchAction = 205;
                                    t32->mTouchActionReq = 205;
                                }
                            } else {
                                cpActionRequest* t32 = t28->getActionRequestPtr();
                                t32->mTouchAction = 205;
                                t32->mTouchActionReq = 205;
                            }
                            mRno = 5;
                        }
                    } else {
                        uDDOModel* t28 = mpTouchUnit;
                        if (t28 == nullptr) {
                            mRno = 5;
                        } else {
                            mbLoopAct = false;
                            cpActionManager* t29 = t28->getActMgrPtr();
                            u32 t30 = t29->getActionNo();
                            if ((t30 - 196u) > 30u) {
                                if (t30 > 10u) {
                                    if (t30 == 74) {
                                        cpActionRequest* t32 = t28->getActionRequestPtr();
                                        t32->mTouchAction = 204;
                                        t32->mTouchActionReq = 204;
                                    }
                                } else {
                                    cpActionRequest* t32 = t28->getActionRequestPtr();
                                    t32->mTouchAction = 204;
                                    t32->mTouchActionReq = 204;
                                }
                            } else {
                                cpActionRequest* t32 = t28->getActionRequestPtr();
                                t32->mTouchAction = 204;
                                t32->mTouchActionReq = 204;
                            }
                            mRno = 5;
                        }
                    }
                }
                break;
            }
            case 4:
            {
                mGatherItem.move();
                if (!mGatherItem.isError()) {
                    if (mGatherItem.isItemGetListComplete()) {
                        uOmModel* t36 = mpModel;
                        if (t36 != nullptr) {
                            setGatherStatus(2u);
                            if (mGatherItem.getItemGetInfoNum() != 0) {
                                bool t39 = mbFellOK;
                                if (t39) {
                                    mRno = 6;
                                } else {
                                    mRno = 3;
                                }
                            } else {
                                setGatherStatus(255u);
                                mRno = 11;
                            }
                        }
                    }
                } else {
                    mRno = 11;
                }
                break;
            }
            case 5:
            {
                uDDOModel* t40 = mpTouchUnit;
                if (t40 != nullptr) {
                    u16 t41 = t40->mMotion[0].mMotionNo;
                    if (t41 != 1025) {
                        unsigned char t42 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t40) + 4934);
                        if ((t40->mMotion[0].mSequence[1] & 0x10000u) == 0) {
                            if (t40->mMotion[0].isMotionEnd()) {
                                mRno = 6;
                                mbFellOK = true;
                            }
                        } else {
                            mRno = 6;
                            mbFellOK = true;
                        }
                    }
                } else {
                    mRno = 6;
                    mbFellOK = true;
                }
                break;
            }
            case 6:
            {
                uOmModel* t44 = mpModel;
                uDDOModel* pu = mpTouchUnit;
                t44->requestReleaseTouch(pu, nDDOModel::TOUCH_RELEASE_NONE);
                mpTouchUnit = pu;
                const MtDTI* t46 = MtDTI::from("uGUIPick01", MtDTI::mDTI);
                sGUI* t48 = sGUI::getInstance();
                uGUIBase* t49 = static_cast<sGUIExt*>(t48)->newSingletonMenu(t46);
                mpGUISingleton = t49;
                if ((mpGUIPick = static_cast<uGUIPick01*>(t49)) == nullptr) {
                    mRno = 7;
                } else {
                    static_cast<uGUIPick01*>(t49)->setProc(uGUIPick01::PR_PICK, false);
                    uGUIPick01* t52 = mpGUIPick;
                    cOmControl* t53 = puom->getOmCtrl();
                    t52->setOM(t53, 0u);
                    mRno = 7;
                }
                break;
            }
            case 7:
            {
                if (t0 == nullptr) {
                    uGUIPick01* t61 = mpGUIPick;
                    if (t61 != nullptr) {
                        uGUIBase::GUI_RESULT t62 = t61->mResult;
                        if (t62 == uGUIBase::RESULT_EXIT) {
                            bool t63 = t61->isGetAllItem();
                            if (t63) {
                                setGatherStatus(255u);
                                mRno = 8;
                            } else {
                                bool t72 = t61->isGetItem();
                                if (t72) {
                                    mRno = 8;
                                } else {
                                    mRno = 9;
                                }
                            }
                        }
                    } else {
                        mRno = 11;
                    }
                } else {
                    float t58 = 400.0f;
                    float t59 = -1.0f;
                    if (!nDDOMath::isInSide(puom->getWorldPos(), t0->getWorldPos(), t58, t59)) {
                        mRno = 9;
                    } else {
                        uGUIPick01* t61 = mpGUIPick;
                        if (t61 != nullptr) {
                            uGUIBase::GUI_RESULT t62 = t61->mResult;
                            if (t62 == uGUIBase::RESULT_EXIT) {
                                bool t63 = t61->isGetAllItem();
                                if (!t63) {
                                    bool t72 = t61->isGetItem();
                                    if (!t72) {
                                        mRno = 9;
                                    } else {
                                        mRno = 8;
                                    }
                                } else {
                                    setGatherStatus(255u);
                                    mRno = 8;
                                }
                            }
                        } else {
                            mRno = 11;
                        }
                    }
                }
                break;
            }
            case 8:
            {
                mRno = 11;
                break;
            }
            case 9:
            {
                mRno = 11;
                break;
            }
            case 10:
            {
                uGUIBase* t3 = mpGUISingleton;
                if (t3 == nullptr) {
                    mpGUISingleton = nullptr;
                    uOmModel* t7 = mpModel;
                    uDDOModel* t8 = mpTouchUnit;
                    t7->requestReleaseTouch(t8, nDDOModel::TOUCH_RELEASE_NONE);
                    if (getGatherStatus() == 255) {
                        finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                        mRno = 0;
                    } else {
                        cancelTouch();
                        mRno = 0;
                    }
                } else {
                    sGUI* t4 = sGUI::getInstance();
                    uGUIBase* t5 = static_cast<sGUIExt*>(t4)->mpSingletonMenu;
                    if (t3 != t5) {
                        mpGUISingleton = nullptr;
                        uOmModel* t7 = mpModel;
                        uDDOModel* t8 = mpTouchUnit;
                        t7->requestReleaseTouch(t8, nDDOModel::TOUCH_RELEASE_NONE);
                        if (getGatherStatus() == 255) {
                            finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                            mRno = 0;
                        } else {
                            cancelTouch();
                            mRno = 0;
                        }
                    } else {
                        static_cast<sGUIExt*>(t4)->killSingletonMenu();
                        mpGUISingleton = nullptr;
                        uOmModel* t7 = mpModel;
                        uDDOModel* t8 = mpTouchUnit;
                        t7->requestReleaseTouch(t8, nDDOModel::TOUCH_RELEASE_NONE);
                        if (getGatherStatus() == 255) {
                            finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                            mRno = 0;
                        } else {
                            cancelTouch();
                            mRno = 0;
                        }
                    }
                }
                break;
            }
            case 11:
            {
                uGUIBase* t3 = mpGUISingleton;
                if (t3 == nullptr) {
                    mpGUISingleton = nullptr;
                    uOmModel* t7 = mpModel;
                    uDDOModel* t8 = mpTouchUnit;
                    t7->requestReleaseTouch(t8, nDDOModel::TOUCH_RELEASE_NONE);
                    if (getGatherStatus() == 255) {
                        finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                        mRno = 0;
                    } else {
                        cancelTouch();
                        mRno = 0;
                    }
                } else {
                    sGUI* t4 = sGUI::getInstance();
                    uGUIBase* t5 = static_cast<sGUIExt*>(t4)->mpSingletonMenu;
                    if (t3 != t5) {
                        mpGUISingleton = nullptr;
                        uOmModel* t7 = mpModel;
                        uDDOModel* t8 = mpTouchUnit;
                        t7->requestReleaseTouch(t8, nDDOModel::TOUCH_RELEASE_NONE);
                        if (getGatherStatus() == 255) {
                            finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                            mRno = 0;
                        } else {
                            cancelTouch();
                            mRno = 0;
                        }
                    } else {
                        static_cast<sGUIExt*>(t4)->killSingletonMenu();
                        mpGUISingleton = nullptr;
                        uOmModel* t7 = mpModel;
                        uDDOModel* t8 = mpTouchUnit;
                        t7->requestReleaseTouch(t8, nDDOModel::TOUCH_RELEASE_NONE);
                        if (getGatherStatus() == 255) {
                            finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                            mRno = 0;
                        } else {
                            cancelTouch();
                            mRno = 0;
                        }
                    }
                }
                break;
            }
            case 12:
            {
                mGatherItem.reqGatherAgain();
                mRno = 13;
                mGatherItem.move();
                if (!mGatherItem.isError()) {
                    if (mGatherItem.isItemGetListComplete()) {
                        if (mGatherItem.getItemGetInfoNum() != 0) {
                            mRno = 11;
                        } else {
                            setGatherStatus(255u);
                            mRno = 11;
                        }
                    }
                } else {
                    mRno = 11;
                }
                break;
            }
            case 13:
            {
                mGatherItem.move();
                if (!mGatherItem.isError()) {
                    if (mGatherItem.isItemGetListComplete()) {
                        if (mGatherItem.getItemGetInfoNum() != 0) {
                            mRno = 11;
                        } else {
                            setGatherStatus(255u);
                            mRno = 11;
                        }
                    }
                } else {
                    mRno = 11;
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

void cpOmFell::setTouch(uDDOModel* pUnit) {
    // Approximate from the ELF
    mDetailBehavior = 3;
    uDDOModel* t0 = mpTouchUnit;
    if (t0 != nullptr) {
        return;
    }
    if (pUnit == t0) {
        return;
    }
    mpTouchUnit = pUnit;
    uOmModel* t1 = mpModel;
    if (t1 != nullptr) {
        if (getGatherStatus() == 255) {
            mRno = 10;
        } else {
            uOmModel* t3 = mpModel;
            if (t3->getGroupParam() != nullptr) {
                uOmModel* t5 = mpModel;
                const cGroupParam* t6 = t5->getGroupParam();
                u32 t8 = t6->getLayer();
                uOmModel* t9 = mpModel;
                nLayout::stLayoutID frame64(t9->getLayoutId());
                u32 t11 = frame64.mLayoutID;
                uOmModel* t12 = mpModel;
                s32 t13 = t12->getSetNo();
                mGatherItem.reqGather(t11 >> 10, t8, static_cast<u32>(t13), 0u);
                if (getGatherStatus() == 2) {
                    mbFellOK = true;
                    mRno = 4;
                } else {
                    mRno = 1;
                }
            } else {
                uOmModel* t9 = mpModel;
                nLayout::stLayoutID frame64(t9->getLayoutId());
                u32 t11 = frame64.mLayoutID;
                uOmModel* t12 = mpModel;
                s32 t13 = t12->getSetNo();
                mGatherItem.reqGather(t11 >> 10, 0u, static_cast<u32>(t13), 0u);
                if (getGatherStatus() == 2) {
                    mbFellOK = true;
                    mRno = 4;
                } else {
                    mRno = 1;
                }
            }
        }
    } else {
        mRno = 10;
    }
}

void cpOmFell::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    reqGatherEnd();
    if (mpModel != nullptr) {
        if (mpModel->mOmComp.mpOmControl != nullptr) {
            if (getGatherStatus() == 255) {
                mpModel->mPartsDisp[0] = mpModel->mPartsDisp[0] & 0xFFFFF7FFu;
                mpModel->mOmComp.eraseObjCollision(mpModel);
                setGatherEmpty();
            }
        }
    }
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpTouchUnit = nullptr;
}

void cpOmFell::cancelTouch() {
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpTouchUnit = nullptr;
}

MtObject* cpOmFell::MyDTI::newInstance() const {
    return new (16u) cpOmFell;
}

cpOmMine::~cpOmMine() {
}

cpOmOnDesk::~cpOmOnDesk() {
}

cpOmTreasureBox::~cpOmTreasureBox() {
    // Approximate from the ELF
    if (mbLoopAct) {
        uDDOModel* t0 = mpTouchUnit;
        if (t0 != nullptr) {
            if (mpModel != nullptr) {
                if ((mpModel->mWmat.m[3].y - t0->mWmat.m[3].y) > 50.0f) {
                    if (mpuBaseModel != nullptr) {
                        mpuBaseModel->kill();
                        mpuBaseModel = nullptr;
                    }
                } else {
                    mbLoopAct = false;
                    u32 t1 = t0->getActMgrPtr()->getActionNo();
                    if ((t1 - 196u) > 30u) {
                        if (t1 > 10u) {
                            if (t1 == 74) {
                                t0->getActionRequestPtr()->mTouchAction = 212;
                                t0->getActionRequestPtr()->mTouchActionReq = 212;
                            }
                        } else {
                            t0->getActionRequestPtr()->mTouchAction = 212;
                            t0->getActionRequestPtr()->mTouchActionReq = 212;
                        }
                    } else {
                        t0->getActionRequestPtr()->mTouchAction = 212;
                        t0->getActionRequestPtr()->mTouchActionReq = 212;
                    }
                    if (mpuBaseModel != nullptr) {
                        mpuBaseModel->kill();
                        mpuBaseModel = nullptr;
                    }
                }
            } else {
                mbLoopAct = false;
                u32 t1 = t0->getActMgrPtr()->getActionNo();
                if ((t1 - 196u) > 30u) {
                    if (t1 > 10u) {
                        if (t1 == 74) {
                            t0->getActionRequestPtr()->mTouchAction = 212;
                            t0->getActionRequestPtr()->mTouchActionReq = 212;
                        }
                    } else {
                        t0->getActionRequestPtr()->mTouchAction = 212;
                        t0->getActionRequestPtr()->mTouchActionReq = 212;
                    }
                } else {
                    t0->getActionRequestPtr()->mTouchAction = 212;
                    t0->getActionRequestPtr()->mTouchActionReq = 212;
                }
                if (mpuBaseModel != nullptr) {
                    mpuBaseModel->kill();
                    mpuBaseModel = nullptr;
                }
            }
        } else {
            if (mpuBaseModel != nullptr) {
                mpuBaseModel->kill();
                mpuBaseModel = nullptr;
            }
        }
    } else {
        if (mpuBaseModel != nullptr) {
            mpuBaseModel->kill();
            mpuBaseModel = nullptr;
        }
    }
}

const MtDTI& cpOmMine::getDTI() const {
    return cpOmMine::DTI;
}

void* cpOmMine::operator new(size_t sz, u32 align) {
    return cpOmMine::getAllocator()->memAlloc(sz, align, cpOmMine::DTI.getID());
}

cpOmMine::cpOmMine() {
    mbFellOK = false;
}

void cpOmMine::setup() {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    if (puom->mOmComp.mpOmControl == nullptr) {
        return;
    }
    if (getGatherStatus() != 255) {
        return;
    }
    mRno = 11;
    puom->mOmComp.eraseObjCollision(puom);
    mpModel->mPartsDisp[0] = mpModel->mPartsDisp[0] & 0xFFFFF7FFu;
    mpModel->mOmComp.mpOmControl->mbMapNone = true;
    setGatherEmpty();
}

void cpOmMine::move() {
    uOmModel* puom = mpModel;
    if (puom != nullptr) {
        uDDOModel* t0 = mpTouchUnit;
        cOmControl* pctrl = puom->getOmCtrl();
        u32 t2 = mRno;
        switch (t2) {
            case 0:
            {
                bool t22 = mIsRquestItemList;
                if (t22) {
                    mIsRquestItemList = false;
                    mRno = 13;
                }
                break;
            }
            case 1:
            {
                const MtDTI* t3 = MtDTI::from("uGUIPick01", MtDTI::mDTI);
                sGUI* t5 = sGUI::getInstance();
                uGUIBase* t6 = static_cast<sGUIExt*>(t5)->newSingletonMenu(t3);
                mpGUISingleton = t6;
                if ((mpGUIPick = static_cast<uGUIPick01*>(t6)) == nullptr) {
                    mRno = 3;
                } else {
                    static_cast<uGUIPick01*>(t6)->setProc(uGUIPick01::PR_ITEM, false);
                    uGUIPick01* t9 = mpGUIPick;
                    cOmControl* t10 = puom->getOmCtrl();
                    t9->setOM(t10, 0u);
                    mRno = 3;
                }
                break;
            }
            case 2:
            {
                const MtDTI* t3 = MtDTI::from("uGUIPick01", MtDTI::mDTI);
                sGUI* t5 = sGUI::getInstance();
                uGUIBase* t6 = static_cast<sGUIExt*>(t5)->newSingletonMenu(t3);
                mpGUISingleton = t6;
                if ((mpGUIPick = static_cast<uGUIPick01*>(t6)) == nullptr) {
                    mRno = 3;
                } else {
                    static_cast<uGUIPick01*>(t6)->setProc(uGUIPick01::PR_ITEM, false);
                    uGUIPick01* t9 = mpGUIPick;
                    cOmControl* t10 = puom->getOmCtrl();
                    t9->setOM(t10, 0u);
                    mRno = 3;
                }
                break;
            }
            case 3:
            {
                uGUIPick01* t23 = mpGUIPick;
                if (t23 != nullptr) {
                    uGUIBase::GUI_RESULT t24 = t23->mResult;
                    if (t24 == uGUIBase::RESULT_EXIT) {
                        if (t23->isUseItem()) {
                            pctrl->mbItemUsed = true;
                            mRno = 5;
                        } else {
                            mRno = 12;
                        }
                    }
                } else {
                    mRno = 12;
                }
                break;
            }
            case 4:
            {
                bool t26 = pctrl->mbCalledItemBreak;
                if (t26) {
                    bool t27 = pctrl->isGatherUseItemBreak();
                    if (t27) {
                        uDDOModel* t28 = mpTouchUnit;
                        if (t28 == nullptr) {
                            mRno = 6;
                        } else {
                            mbLoopAct = false;
                            cpActionManager* t29 = t28->getActMgrPtr();
                            u32 t30 = t29->getActionNo();
                            if ((t30 - 196u) > 30u) {
                                if (t30 > 10u) {
                                    if (t30 == 74) {
                                        cpActionRequest* t32 = t28->getActionRequestPtr();
                                        t32->mTouchAction = 203;
                                        t32->mTouchActionReq = 203;
                                    }
                                } else {
                                    cpActionRequest* t32 = t28->getActionRequestPtr();
                                    t32->mTouchAction = 203;
                                    t32->mTouchActionReq = 203;
                                }
                            } else {
                                cpActionRequest* t32 = t28->getActionRequestPtr();
                                t32->mTouchAction = 203;
                                t32->mTouchActionReq = 203;
                            }
                            mRno = 6;
                        }
                    } else {
                        uDDOModel* t28 = mpTouchUnit;
                        if (t28 == nullptr) {
                            mRno = 6;
                        } else {
                            mbLoopAct = false;
                            cpActionManager* t29 = t28->getActMgrPtr();
                            u32 t30 = t29->getActionNo();
                            if ((t30 - 196u) > 30u) {
                                if (t30 > 10u) {
                                    if (t30 == 74) {
                                        cpActionRequest* t32 = t28->getActionRequestPtr();
                                        t32->mTouchAction = 202;
                                        t32->mTouchActionReq = 202;
                                    }
                                } else {
                                    cpActionRequest* t32 = t28->getActionRequestPtr();
                                    t32->mTouchAction = 202;
                                    t32->mTouchActionReq = 202;
                                }
                            } else {
                                cpActionRequest* t32 = t28->getActionRequestPtr();
                                t32->mTouchAction = 202;
                                t32->mTouchActionReq = 202;
                            }
                            mRno = 6;
                        }
                    }
                }
                break;
            }
            case 5:
            {
                mGatherItem.move();
                if (!mGatherItem.isError()) {
                    if (mGatherItem.isItemGetListComplete()) {
                        uOmModel* t36 = mpModel;
                        if (t36 != nullptr) {
                            setGatherStatus(2u);
                            if (mGatherItem.getItemGetInfoNum() != 0) {
                                bool t39 = mbFellOK;
                                if (t39) {
                                    mRno = 7;
                                } else {
                                    mRno = 4;
                                }
                            } else {
                                setGatherStatus(255u);
                                mRno = 12;
                            }
                        }
                    }
                } else {
                    mRno = 12;
                }
                break;
            }
            case 6:
            {
                uDDOModel* t40 = mpTouchUnit;
                if (t40 != nullptr) {
                    u16 t41 = t40->mMotion[0].mMotionNo;
                    if (t41 != 1025) {
                        unsigned char t42 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t40) + 4934);
                        if ((t40->mMotion[0].mSequence[1] & 0x10000u) == 0) {
                            if (t40->mMotion[0].isMotionEnd()) {
                                mRno = 7;
                                mbFellOK = true;
                            }
                        } else {
                            mRno = 7;
                            mbFellOK = true;
                        }
                    }
                } else {
                    mRno = 7;
                    mbFellOK = true;
                }
                break;
            }
            case 7:
            {
                uOmModel* t44 = mpModel;
                uDDOModel* pu = mpTouchUnit;
                t44->requestReleaseTouch(pu, nDDOModel::TOUCH_RELEASE_NONE);
                mpTouchUnit = pu;
                const MtDTI* t46 = MtDTI::from("uGUIPick01", MtDTI::mDTI);
                sGUI* t48 = sGUI::getInstance();
                uGUIBase* t49 = static_cast<sGUIExt*>(t48)->newSingletonMenu(t46);
                mpGUISingleton = t49;
                if ((mpGUIPick = static_cast<uGUIPick01*>(t49)) == nullptr) {
                    mRno = 8;
                } else {
                    cOmControl* t51 = puom->getOmCtrl();
                    static_cast<uGUIPick01*>(t49)->setOM(t51, 0u);
                    mRno = 8;
                }
                break;
            }
            case 8:
            {
                if (t0 == nullptr) {
                    uGUIPick01* t59 = mpGUIPick;
                    if (t59 != nullptr) {
                        uGUIBase::GUI_RESULT t60 = t59->mResult;
                        if (t60 == uGUIBase::RESULT_EXIT) {
                            bool t61 = t59->isGetAllItem();
                            if (t61) {
                                setGatherStatus(255u);
                                mRno = 9;
                            } else {
                                bool t70 = t59->isGetItem();
                                if (t70) {
                                    mRno = 9;
                                } else {
                                    mRno = 10;
                                }
                            }
                        }
                    } else {
                        mRno = 12;
                    }
                } else {
                    float t56 = 400.0f;
                    float t57 = -1.0f;
                    if (!nDDOMath::isInSide(puom->getWorldPos(), t0->getWorldPos(), t56, t57)) {
                        mRno = 10;
                    } else {
                        uGUIPick01* t59 = mpGUIPick;
                        if (t59 != nullptr) {
                            uGUIBase::GUI_RESULT t60 = t59->mResult;
                            if (t60 == uGUIBase::RESULT_EXIT) {
                                bool t61 = t59->isGetAllItem();
                                if (!t61) {
                                    bool t70 = t59->isGetItem();
                                    if (!t70) {
                                        mRno = 10;
                                    } else {
                                        mRno = 9;
                                    }
                                } else {
                                    setGatherStatus(255u);
                                    mRno = 9;
                                }
                            }
                        } else {
                            mRno = 12;
                        }
                    }
                }
                break;
            }
            case 9:
            {
                mRno = 12;
                break;
            }
            case 10:
            {
                mRno = 12;
                break;
            }
            case 11:
            {
                uGUIBase* t13 = mpGUISingleton;
                if (t13 == nullptr) {
                    mpGUISingleton = nullptr;
                    uOmModel* t17 = mpModel;
                    uDDOModel* t18 = mpTouchUnit;
                    t17->requestReleaseTouch(t18, nDDOModel::TOUCH_RELEASE_NONE);
                    if (getGatherStatus() == 255) {
                        finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                        mRno = 0;
                    } else {
                        cancelTouch();
                        mRno = 0;
                    }
                } else {
                    sGUI* t14 = sGUI::getInstance();
                    uGUIBase* t15 = static_cast<sGUIExt*>(t14)->mpSingletonMenu;
                    if (t13 != t15) {
                        mpGUISingleton = nullptr;
                        uOmModel* t17 = mpModel;
                        uDDOModel* t18 = mpTouchUnit;
                        t17->requestReleaseTouch(t18, nDDOModel::TOUCH_RELEASE_NONE);
                        if (getGatherStatus() == 255) {
                            finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                            mRno = 0;
                        } else {
                            cancelTouch();
                            mRno = 0;
                        }
                    } else {
                        static_cast<sGUIExt*>(t14)->killSingletonMenu();
                        mpGUISingleton = nullptr;
                        uOmModel* t17 = mpModel;
                        uDDOModel* t18 = mpTouchUnit;
                        t17->requestReleaseTouch(t18, nDDOModel::TOUCH_RELEASE_NONE);
                        if (getGatherStatus() == 255) {
                            finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                            mRno = 0;
                        } else {
                            cancelTouch();
                            mRno = 0;
                        }
                    }
                }
                break;
            }
            case 12:
            {
                uGUIBase* t13 = mpGUISingleton;
                if (t13 == nullptr) {
                    mpGUISingleton = nullptr;
                    uOmModel* t17 = mpModel;
                    uDDOModel* t18 = mpTouchUnit;
                    t17->requestReleaseTouch(t18, nDDOModel::TOUCH_RELEASE_NONE);
                    if (getGatherStatus() == 255) {
                        finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                        mRno = 0;
                    } else {
                        cancelTouch();
                        mRno = 0;
                    }
                } else {
                    sGUI* t14 = sGUI::getInstance();
                    uGUIBase* t15 = static_cast<sGUIExt*>(t14)->mpSingletonMenu;
                    if (t13 != t15) {
                        mpGUISingleton = nullptr;
                        uOmModel* t17 = mpModel;
                        uDDOModel* t18 = mpTouchUnit;
                        t17->requestReleaseTouch(t18, nDDOModel::TOUCH_RELEASE_NONE);
                        if (getGatherStatus() == 255) {
                            finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                            mRno = 0;
                        } else {
                            cancelTouch();
                            mRno = 0;
                        }
                    } else {
                        static_cast<sGUIExt*>(t14)->killSingletonMenu();
                        mpGUISingleton = nullptr;
                        uOmModel* t17 = mpModel;
                        uDDOModel* t18 = mpTouchUnit;
                        t17->requestReleaseTouch(t18, nDDOModel::TOUCH_RELEASE_NONE);
                        if (getGatherStatus() == 255) {
                            finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
                            mRno = 0;
                        } else {
                            cancelTouch();
                            mRno = 0;
                        }
                    }
                }
                break;
            }
            case 13:
            {
                mGatherItem.reqGatherAgain();
                mRno = 14;
                mGatherItem.move();
                if (!mGatherItem.isError()) {
                    if (mGatherItem.isItemGetListComplete()) {
                        if (mGatherItem.getItemGetInfoNum() != 0) {
                            mRno = 12;
                        } else {
                            setGatherStatus(255u);
                            mRno = 12;
                        }
                    }
                } else {
                    mRno = 12;
                }
                break;
            }
            case 14:
            {
                mGatherItem.move();
                if (!mGatherItem.isError()) {
                    if (mGatherItem.isItemGetListComplete()) {
                        if (mGatherItem.getItemGetInfoNum() != 0) {
                            mRno = 12;
                        } else {
                            setGatherStatus(255u);
                            mRno = 12;
                        }
                    }
                } else {
                    mRno = 12;
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

void cpOmMine::setTouch(uDDOModel* pUnit) {
    if (pUnit == nullptr || !pUnit->isPlayer()) {
        return;
    }
    if (mpTouchUnit != nullptr || mpTouchUnit == pUnit) {
        return;
    }
    mpTouchUnit = pUnit;
    if (mpModel == nullptr || getGatherStatus() == 0xff) {
        mRno = 11;
        return;
    }
    u32 layerNo = 0;
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRandStage() && mpModel->getGroupParam() != nullptr) {
        layerNo = mpModel->getGroupParam()->getLayer();
    }
    mGatherItem.reqGather(mpModel->getLayoutId().mGroup, layerNo, mpModel->getSetNo(), 0);
    if (getGatherStatus() == 2) {
        mbFellOK = true;
        mRno = 5;
    } else {
        mRno = 2;
    }
}

void cpOmMine::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    reqGatherEnd();
    if (mpModel != nullptr) {
        if (mpModel->mOmComp.mpOmControl != nullptr) {
            if (getGatherStatus() == 255) {
                mpModel->mPartsDisp[0] = mpModel->mPartsDisp[0] & 0xFFFFF7FFu;
                mpModel->mOmComp.eraseObjCollision(mpModel);
                mpModel->mOmComp.mpOmControl->mbMapNone = true;
            }
        }
    }
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpTouchUnit = nullptr;
}

void cpOmMine::cancelTouch() {
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpTouchUnit = nullptr;
}

MtObject* cpOmMine::MyDTI::newInstance() const {
    return new (16u) cpOmMine;
}

const MtDTI& cpOmOnDesk::getDTI() const {
    return cpOmOnDesk::DTI;
}

void* cpOmOnDesk::operator new(size_t sz, u32 align) {
    return cpOmOnDesk::getAllocator()->memAlloc(sz, align, cpOmOnDesk::DTI.getID());
}

cpOmOnDesk::cpOmOnDesk() {
}

void cpOmOnDesk::setTouch(uDDOModel* pUnit) {
    if (pUnit == nullptr) {
        return;
    }
    if (!pUnit->mIsPlayer) {
        return;
    }
    mDetailBehavior = 4;
    this->cpOmGather::setTouch(pUnit);
}

void cpOmOnDesk::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    this->cpOmGather::finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

void cpOmOnDesk::cancelTouch() {
    this->cpOmGather::cancelTouch();
}

MtObject* cpOmOnDesk::MyDTI::newInstance() const {
    return new (16u) cpOmOnDesk;
}

const MtDTI& cpOmTreasureBox::getDTI() const {
    return cpOmTreasureBox::DTI;
}

void* cpOmTreasureBox::operator new(size_t sz, u32 align) {
    return cpOmTreasureBox::getAllocator()->memAlloc(sz, align, cpOmTreasureBox::DTI.getID());
}

cpOmTreasureBox::cpOmTreasureBox() {
    mbFellOK = false;
    mbItemOK = false;
    mKeyItemNo = 0;
    mpuBaseModel = nullptr;
    mNyoroTimer = 0.0f;
    mbMotOpen = false;
}

void cpOmTreasureBox::kill() {
    this->cpOmGather::kill();
    if (mpuBaseModel == nullptr) {
        return;
    }
    mpuBaseModel->kill();
    mpuBaseModel = nullptr;
}

void cpOmTreasureBox::setup() {
    uOmModel* puom = mpModel;
    if (puom == nullptr || puom->mOmComp.mpOmControl == nullptr) {
        return;
    }
    if (getGatherStatus() == 255 || getGatherStatus() == 3) {
        mRno = 10;
        puom->mOmComp.eraseObjCollision(puom);
        mpModel->setObjCollisionLayerOn(0, false);
        cpOmBlink* p_blink = mpModel->getComponent<cpOmBlink>();
        if (p_blink != nullptr) {
            p_blink->setBlinkOff();
        }
        mpModel->mOmComp.mpOmControl->mbMapNone = true;
        if (getGatherStatus() == 3) {
            puom->setVisible(false);
        }
    }
    switch (getGatherStatus()) {
    case 1: {
        cOmControl* pctrl = mpModel->mOmComp.mpOmControl;
        u32 itemList[8] = {};
        u32 itemNum = sOmManager::getInstance()->getGatheringItem(puom->mOmComp.mpOmControl->mLot.mGatheringType, itemList, 8);
        if (itemNum != 0) {
            u32 keyColor = 0;
            switch (pctrl->mOmID) {
            case 513050:
            case 513051:
            case 513052:
                keyColor = 522390;
                break;
            case 513060:
            case 513061:
                keyColor = 522393;
                break;
            }
            u32 grade = 2;
            for (u32 cnt = 0; cnt < itemNum; cnt++) {
                if (itemList[cnt] == 59 && grade > 0) {
                    grade = 0;
                }
                if (itemList[cnt] == 9403 && grade > 1) {
                    grade = 1;
                }
            }
            MT_CHAR path[1024];
            u32 keyPath = keyColor / 10 * 10;
            snprintf(path, sizeof(path), "obj\\om\\om%06d\\model\\om%06d", keyPath, keyColor + grade);
            rModel* pr = static_cast<rModel*>(sResource::getInstance()->create(rModel::DTI, path, 1));
            mpuBaseModel = new (16u) uBaseModel;
            if (mpuBaseModel != nullptr) {
                sUnit::getInstance()->addBottom(LINE_14, mpuBaseModel, sUnitExt::GPT_OBJ2);
                mpuBaseModel->setParent(mpModel, -1);
                mpuBaseModel->setModel(pr);
                mpuBaseModel->updateWorldMatrix();
            }
            if (pr != nullptr) {
                pr->release();
            }
        }
        break;
    }
    case 2:
    case 255:
        mpModel->setMotion(1, 0.0f, 0.0f, 1.0f, 0);
        break;
    }
}

__attribute__((weak)) void cpOmTreasureBox::move() {
    DDON_STUB("cpOmTreasureBox::move")
    /* stub */
}

void cpOmTreasureBox::setTouch(uDDOModel* pUnit) {
    if (pUnit == nullptr || !pUnit->isPlayer()) {
        return;
    }
    if (mpTouchUnit != nullptr || mpTouchUnit == pUnit) {
        return;
    }
    mpTouchUnit = pUnit;
    if (mpModel == nullptr || getGatherStatus() == 0xff) {
        mRno = 10;
        return;
    }
    u32 layerNo = 0;
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRandStage() && mpModel->getGroupParam() != nullptr) {
        layerNo = mpModel->getGroupParam()->getLayer();
    }
    mGatherItem.reqGather(mpModel->getLayoutId().mGroup, layerNo, mpModel->getSetNo(), 0);
    if (getGatherStatus() == 2) {
        mRno = 17;
    } else if (mbFellOK) {
        mRno = 17;
    } else {
        mRno = 2;
    }
}

void cpOmTreasureBox::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpModel != nullptr) {
        if (mpModel->mOmComp.mpOmControl != nullptr) {
            if (getGatherStatus() == 255) {
                mpModel->mPartsDisp[0] = mpModel->mPartsDisp[0] & 0xFFFFF7FFu;
                mpModel->mOmComp.eraseObjCollision(mpModel);
                mpModel->mOmComp.mpOmControl->mbMapNone = true;
            }
        }
    }
    if (!mbLoopAct) {
        mRno = 0;
        if (mpGUISingleton != nullptr) {
            if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
            }
        }
        mpGUISingleton = nullptr;
        mpTouchUnit = nullptr;
    } else {
        uDDOModel* t0 = mpTouchUnit;
        if (t0 == nullptr) {
            mRno = 0;
            if (mpGUISingleton != nullptr) {
                if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                }
            }
            mpGUISingleton = nullptr;
            mpTouchUnit = nullptr;
        } else {
            if (mpModel == nullptr) {
                mbLoopAct = false;
                u32 t1 = t0->getActMgrPtr()->getActionNo();
                if ((t1 - 196u) > 30u) {
                    if (t1 > 10u) {
                        if (t1 == 74) {
                            t0->getActionRequestPtr()->mTouchAction = 212;
                            t0->getActionRequestPtr()->mTouchActionReq = 212;
                        }
                    } else {
                        t0->getActionRequestPtr()->mTouchAction = 212;
                        t0->getActionRequestPtr()->mTouchActionReq = 212;
                    }
                } else {
                    t0->getActionRequestPtr()->mTouchAction = 212;
                    t0->getActionRequestPtr()->mTouchActionReq = 212;
                }
                mRno = 0;
                if (mpGUISingleton != nullptr) {
                    if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                    }
                }
                mpGUISingleton = nullptr;
                mpTouchUnit = nullptr;
            } else {
                if ((mpModel->mWmat.m[3].y - t0->mWmat.m[3].y) > 50.0f) {
                    mRno = 0;
                    if (mpGUISingleton != nullptr) {
                        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                        }
                    }
                    mpGUISingleton = nullptr;
                    mpTouchUnit = nullptr;
                } else {
                    mbLoopAct = false;
                    u32 t1 = t0->getActMgrPtr()->getActionNo();
                    if ((t1 - 196u) > 30u) {
                        if (t1 > 10u) {
                            if (t1 == 74) {
                                t0->getActionRequestPtr()->mTouchAction = 212;
                                t0->getActionRequestPtr()->mTouchActionReq = 212;
                            }
                        } else {
                            t0->getActionRequestPtr()->mTouchAction = 212;
                            t0->getActionRequestPtr()->mTouchActionReq = 212;
                        }
                    } else {
                        t0->getActionRequestPtr()->mTouchAction = 212;
                        t0->getActionRequestPtr()->mTouchActionReq = 212;
                    }
                    mRno = 0;
                    if (mpGUISingleton != nullptr) {
                        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
                            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                        }
                    }
                    mpGUISingleton = nullptr;
                    mpTouchUnit = nullptr;
                }
            }
        }
    }
}

void cpOmTreasureBox::cancelTouch() {
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpTouchUnit = nullptr;
}

MtObject* cpOmTreasureBox::MyDTI::newInstance() const {
    return new (16u) cpOmTreasureBox;
}

inline cpOmMine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmMine::MyDTI cpOmMine::DTI("cpOmMine", &::cpOmGather::DTI, 560ul, 0u, 0u);

inline cpOmFell::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmFell::MyDTI cpOmFell::DTI("cpOmFell", &::cpOmGather::DTI, 560ul, 0u, 0u);

inline cpOmTreasureBox::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmTreasureBox::MyDTI cpOmTreasureBox::DTI("cpOmTreasureBox", &::cpOmGather::DTI, 576ul, 0u, 0u);

inline cpOmOnDesk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOnDesk::MyDTI cpOmOnDesk::DTI("cpOmOnDesk", &::cpOmGather::DTI, 560ul, 0u, 0u);

