// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIShakeStick.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIShakeStick::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIShakeStick::MyDTI uGUIShakeStick::DTI("uGUIShakeStick", &::uGUIBase::DTI, 2640ul, 0u, 0u);

MtObject* uGUIShakeStick::MyDTI::newInstance() const {
    return new (16u) uGUIShakeStick;
}

void* uGUIShakeStick::operator new(size_t sz, u32 align) {
    return uGUIShakeStick::getAllocator()->memAlloc(sz, align, uGUIShakeStick::DTI.getID());
}

uGUIShakeStick::uGUIShakeStick() : uGUIBase(0u, false) {
    mpINST_Null_charges = nullptr;
    mActPltType = 0;
    mCurrent = 0.0f;
    mpInstAnim_lever = nullptr;
    mpInstAnim_gauge = nullptr;
    mpOBJ_fix_gauge_f_gauge = nullptr;
    mpGUIRes = nullptr;
    mBaseF = mBaseF | 32u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIShakeStick"), 0u, false);
}

uGUIShakeStick::~uGUIShakeStick() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIShakeStick::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ACTION00_GUI"), 129u, 1460980947l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIShakeStick::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7u), true);
    mpOBJ_fix_gauge_f_gauge = getObjectFromId(16u, 16u);
    if (mpInstanceList != nullptr) {
        mpInstAnim_gauge = static_cast<cGUIInstAnimation*>(mpInstanceList[2]);
        mpInstAnim_lever = static_cast<cGUIInstAnimation*>(*mpInstanceList);
        cGUIInstance* t0 = getInstance(24u, false);
        if ((mpINST_Null_charges = static_cast<cGUIInstNull*>(t0)) != nullptr) {
            t0->setVisible(false);
            if (mpINST_Null_charges != nullptr) {
                mpINST_Null_charges->setExecute(false);
            }
        }
        mChargesInfo.setup(static_cast<uGUIBase*>(this), getInstance(25u, false), 0u);
        setPlay(true);
        mpInstAnim_gauge->setVisible(false);
        mpInstAnim_lever->setVisible(false);
    } else {
        mpInstAnim_gauge = nullptr;
        mpInstAnim_lever = nullptr;
        cGUIInstance* t0 = getInstance(24u, false);
        if ((mpINST_Null_charges = static_cast<cGUIInstNull*>(t0)) != nullptr) {
            t0->setVisible(false);
            if (mpINST_Null_charges != nullptr) {
                mpINST_Null_charges->setExecute(false);
            }
        }
        mChargesInfo.setup(static_cast<uGUIBase*>(this), getInstance(25u, false), 0u);
        setPlay(true);
        mpInstAnim_gauge->setVisible(false);
        mpInstAnim_lever->setVisible(false);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIShakeStick::updateInit);
}

void uGUIShakeStick::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIShakeStick::updateHide);
}

void uGUIShakeStick::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIShakeStick::updateHide() {
    mpInstAnim_gauge->setVisible(false);
    mpInstAnim_gauge->setExecute(false);
    mpInstAnim_lever->setVisible(false);
    mpInstAnim_lever->setExecute(false);
    if (mpINST_Null_charges != nullptr) {
        if ((mpINST_Null_charges->mAttr & 1u) != 0) {
            mpINST_Null_charges->setVisible(false);
            if (mpINST_Null_charges != nullptr) {
                mpINST_Null_charges->setExecute(false);
            }
            mChargesInfo.deleteData();
        }
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
}

void uGUIShakeStick::updateWait() {
    mpInstAnim_gauge->setVisible(true);
    mpInstAnim_gauge->setExecute(true);
    mpInstAnim_lever->setVisible(true);
    mpInstAnim_lever->setExecute(true);
    setSequenceId(mpInstAnim_gauge, 1u, true);
    mpOBJ_fix_gauge_f_gauge->setCurrentFrame(mCurrent, true);
    if (mpINST_Null_charges != nullptr) {
        if ((mpINST_Null_charges->mAttr & 1u) == 0) {
            mpINST_Null_charges->setVisible(true);
            if (mpINST_Null_charges != nullptr) {
                mpINST_Null_charges->setExecute(true);
            }
            if (!sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
                if (!sQuestManagerExt::getInstance()->isEndContentsPlayNow()) {
                    mChargesInfo.addData(47u, 280u, static_cast<MT_CTSTR>(nullptr));
                }
            }
        }
    } else {
        if (!sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
            if (!sQuestManagerExt::getInstance()->isEndContentsPlayNow()) {
                mChargesInfo.addData(47u, 280u, static_cast<MT_CTSTR>(nullptr));
            }
        }
    }
    mChargesInfo.uGUIBase::cReferenceUIChargesInfo::update();
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
    if ((t0 & 18439u) == 18434) {
        if (((t0 | 2048u) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIShakeStick::updateHide);
}

void uGUIShakeStick::updateSuccess() {
    if (mRoutine == 1) {
        if (isEndAnimation(static_cast<cGUIInstance*>(mpInstAnim_gauge))) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIShakeStick::updateHide);
        }
        mChargesInfo.uGUIBase::cReferenceUIChargesInfo::update();
    } else {
        if (mRoutine == 0) {
            mpInstAnim_gauge->setVisible(true);
            mpInstAnim_gauge->setExecute(true);
            mpInstAnim_lever->setVisible(true);
            mpInstAnim_lever->setExecute(true);
            if (mpINST_Null_charges != nullptr) {
                mpINST_Null_charges->setVisible(true);
                if (mpINST_Null_charges != nullptr) {
                    mpINST_Null_charges->setExecute(true);
                    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                    if ((t0 & 18439u) == 18434) {
                        if (((t0 | 2048u) & 18439u) != 18434) {
                            callbackChangeVisibleTrueToFalse();
                        }
                    }
                    setSequenceId(mpInstAnim_gauge, 0xF4240u, true);
                    mRoutine = 1;
                    mChargesInfo.uGUIBase::cReferenceUIChargesInfo::update();
                } else {
                    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                    if ((t0 & 18439u) == 18434) {
                        if (((t0 | 2048u) & 18439u) != 18434) {
                            callbackChangeVisibleTrueToFalse();
                        }
                    }
                    setSequenceId(mpInstAnim_gauge, 0xF4240u, true);
                    mRoutine = 1;
                    mChargesInfo.uGUIBase::cReferenceUIChargesInfo::update();
                }
            } else {
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
                if ((t0 & 18439u) == 18434) {
                    if (((t0 | 2048u) & 18439u) != 18434) {
                        callbackChangeVisibleTrueToFalse();
                    }
                }
                setSequenceId(mpInstAnim_gauge, 0xF4240u, true);
                mRoutine = 1;
                mChargesInfo.uGUIBase::cReferenceUIChargesInfo::update();
            }
        } else {
            mChargesInfo.uGUIBase::cReferenceUIChargesInfo::update();
        }
    }
}

void uGUIShakeStick::setCount(s32 count, s32 countMax) {
    f32 percent = 0.0f;
    if (static_cast<f32>(count) >= 0.0f && static_cast<f32>(countMax) > 0.0f) {
        percent = count * 100.0f / countMax;
        percent = nDDOMath::clampValue(percent, 0.0f, 100.0f);
    }
    mCurrent = percent;
    updateActPltType();
    if (cmpCurrentFunc(&uGUIShakeStick::updateHide)) {
        setNextFuncWithClearRoutine(&uGUIShakeStick::updateWait);
    }
}

void uGUIShakeStick::setSuccess() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIShakeStick::updateSuccess);
    mRoutine = 0;
}

const MtDTI& uGUIShakeStick::getDTI() const {
    return uGUIShakeStick::DTI;
}

