// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIGaugeSkill.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "cpChargeCtrl.h"
#include "cpJob02.h"
#include "cpJob07.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sPlayerManager.h"
#include "uDDOModel.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIGaugeSkill::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeSkill::MyDTI uGUIGaugeSkill::DTI("uGUIGaugeSkill", &::uGUIBase::DTI, 2416ul, 0u, 0u);

MtObject* uGUIGaugeSkill::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeSkill;
}

void* uGUIGaugeSkill::operator new(size_t sz, u32 align) {
    return uGUIGaugeSkill::getAllocator()->memAlloc(sz, align, uGUIGaugeSkill::DTI.getID());
}

uGUIGaugeSkill::uGUIGaugeSkill() : uGUIBase(0u, false) {
    mLvOld = 0;
    mAlpha = 0.0f;
    mRateLast = 0.0f;
    mpOBJ_fix_gauge_f_gaugemax = nullptr;
    mpOBJ_fix_gauge_f_gauge = nullptr;
    mpINST_gauge_flash = nullptr;
    mpINST_fix_gauge = nullptr;
    for (u32 i = 0; i < 5; ++i) {
        mpINST_fix_charges[i] = nullptr;
    }
    mpINST_fix_charge = nullptr;
    mpINST_Null_all = nullptr;
    mpINST_Null = nullptr;
    mpGUIRes = nullptr;
    mRendaCountMax = 0;
    mRendaLevel = 0;
    mMode = static_cast<uGUIGaugeSkill::MODE>(0);
    mRendaCount = 0;
    mRendaLevelMax = 1;
    mRendaKeyCustom = static_cast<nKeyCustom::KB_CUSTOM>(0);
    mIsIgnoreModifierKey = false;
    mpOBJ_push_m_button = nullptr;
    mpINST_Null_push = nullptr;
    mBaseF |= 32u;
    mEndType = 1u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUIGaugeSkill"), 0u, false);
}

uGUIGaugeSkill::~uGUIGaugeSkill() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGaugeSkill::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GAUGE_COMMON_GUI"), 129u, 1447667993l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIGaugeSkill::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7), true);
    setPlay(true);
    getCastInstance(mpINST_Null, 4);
    setInstNull(mpINST_Null, true);
    getCastInstance(mpINST_Null_all, 5);
    getCastInstance(mpINST_fix_charge, 3);
    if (mpINST_fix_charge != nullptr) {
        const f32 x0 = mpINST_fix_charge->getPositionX();
        const s32 dx = getVariableParamS32FromId(1);
        for (u32 i = 0; i < 5; i++) {
            getCastDupliInstance(mpINST_fix_charges[i], mpINST_fix_charge);
            cGUIInstAnimation* const dup_inst = mpINST_fix_charges[i];
            if (dup_inst != nullptr) {
                dup_inst->setExecuteTree(true);
                dup_inst->setVisible(false);
                dup_inst->setExecute(false);
                const f32 x = x0 + dx * i;
                dup_inst->setPositionX(x);
            }
        }
    }
    getCastInstance(mpINST_fix_gauge, 2);
    if (mpINST_fix_gauge != nullptr) {
        getCastObject(mpOBJ_fix_gauge_f_gauge, mpINST_fix_gauge, 7);
        cGUIUtility::setCurrentFrame(mpOBJ_fix_gauge_f_gauge, 0.0f, true);
        getCastObject(mpOBJ_fix_gauge_f_gaugemax, mpINST_fix_gauge, 12);
        cGUIUtility::setCurrentFrame(mpOBJ_fix_gauge_f_gaugemax, 0.0f, true);
    }
    getCastInstance(mpINST_gauge_flash, 12);
    cGUIUtility::setVisible(mpINST_gauge_flash, false);
    cGUIUtility::setExecute(mpINST_gauge_flash, false);
    getCastInstance(mpINST_Null_push, 23);
    getCastObject(mpOBJ_push_m_button, 24, 2);
    cGUIUtility::setVisible(mpINST_Null_push, false);
    cGUIUtility::setExecute(mpINST_Null_push, false);
    cGUIUtility::setVisible(mpINST_Null_all, false);
    cGUIUtility::setExecute(mpINST_Null_all, false);
    setNextFunc(&uGUIGaugeSkill::updateInit);
}

void uGUIGaugeSkill::updateInit() {
    if (mpINST_fix_charge != nullptr) {
        mpINST_fix_charge->setVisible(false);
        if (mpINST_fix_charge != nullptr) {
            mpINST_fix_charge->setExecute(false);
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeSkill::updateWait);
}

void uGUIGaugeSkill::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGaugeSkill::rendaStart(nKeyCustom::KB_CUSTOM keyCustom, bool isIgnoreModifierKey) {
    mInputGuideMonitor.mLastActPltType = 0xFF;
    mMode = MODE_RENDA;
    mRendaCount = 0;
    mRendaCountMax = 0;
    mRendaLevel = 0;
    mRendaLevelMax = 1;
    mRendaKeyCustom = keyCustom;
    mIsIgnoreModifierKey = isIgnoreModifierKey;
}

void uGUIGaugeSkill::rendaEnd() {
    mRendaCountMax = 0;
    mRendaLevel = 0;
    mMode = MODE_DEFAULT;
    mRendaCount = 0;
    mRendaLevelMax = 1;
    mRendaKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
}

void uGUIGaugeSkill::rendaUpdate(u32 count, u32 countMax, u32 level, u32 levelMax) {
    mRendaCount = count;
    mRendaCountMax = countMax;
    mRendaLevel = level;
    mRendaLevelMax = levelMax;
}

void uGUIGaugeSkill::updateWait() {
    updateDisp();
}

void uGUIGaugeSkill::updateDisp() {
    bool is_visible = false;
    UpdateParam update_param(1, 0.0f, 0, 1);
    switch (mMode) {
    case MODE_DEFAULT:
        is_visible = updateModeDefault(update_param);
        break;
    case MODE_RENDA:
        is_visible = updateModeRenda(update_param);
        break;
    }
    if (is_visible) {
        const u8 lv = update_param.mLv;
        const u8 lv_max = update_param.mLvMax;
        cGUIUtility::setSequenceId(mpINST_fix_gauge, update_param.mSeqId, false);
        const f32 fFixF = update_param.mRate * 100.0f;
        cGUIUtility::setCurrentFrame(mpOBJ_fix_gauge_f_gauge, fFixF, true);
        const f32 gaugemax_frame = lv < lv_max ? 0.0f : 1.0f;
        cGUIUtility::setCurrentFrame(mpOBJ_fix_gauge_f_gaugemax, gaugemax_frame, true);
        for (u32 i = 0; i < 5; i++) {
            cGUIInstAnimation* const inst = mpINST_fix_charges[i];
            if (inst != nullptr) {
                if (lv_max <= i + 1) {
                    inst->setVisible(false);
                    inst->setExecute(false);
                } else {
                    inst->setVisible(true);
                    inst->setExecute(true);
                    cGUIUtility::setCurrentFrame(inst, lv < i + 1 ? 0.0f : 1.0f, true);
                }
            }
        }
        if (mLvOld != lv && lv == lv_max) {
            cGUIUtility::setVisible(mpINST_gauge_flash, true);
            cGUIUtility::setExecute(mpINST_gauge_flash, true);
            cGUIUtility::setSequenceId(mpINST_gauge_flash, update_param.mSeqId, true);
            cGUIUtility::setCurrentFrame(mpINST_gauge_flash, 0.0f, true);
        }
    }
    if (cGUIUtility::isVisible(mpINST_gauge_flash)) {
        if (isEndAnimation(mpINST_gauge_flash)) {
            cGUIUtility::setVisible(mpINST_gauge_flash, false);
            cGUIUtility::setExecute(mpINST_gauge_flash, false);
        } else {
            is_visible = true;
        }
    }
    mLvOld = update_param.mLv;
    mRateLast = update_param.mRate;
    if (is_visible) {
        mAlpha = 1.0f;
    } else if (mAlpha > 0.0f) {
        is_visible = true;
    }
    if (mpINST_Null_all != nullptr) {
        mpINST_Null_all->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlpha));
    }
    mAlpha *= 0.6f;
    if (mAlpha < 0.1f) {
        mAlpha = 0.0f;
    }
    if (is_visible) {
        bool is_visible_msg = false;
        const nKeyCustom::KB_CUSTOM key_custom = mRendaKeyCustom;
        if (key_custom != nKeyCustom::KEY_CUSTOM_NOTHING) {
            is_visible_msg = true;
            if (mInputGuideMonitor.checkUpdate()) {
                nGUIExt::StringKeyCustomIconTag icon_tag;
                const cGUIUtility::ICON_TAG_OUT_TYPE out_type = mIsIgnoreModifierKey ? cGUIUtility::ICON_TAG_OUT_TYPE_BASE : cGUIUtility::ICON_TAG_OUT_TYPE_ALL;
                cGUIUtility::getIconTag(icon_tag, key_custom, out_type, cGUIUtility::ICON_TAG_JOINT_TYPE_PLUS, 0);
                cGUIUtility::setMessage(mpOBJ_push_m_button, icon_tag.ptr(), icon_tag.length());
            }
        }
        cGUIUtility::setVisible(mpINST_Null_push, is_visible_msg);
        cGUIUtility::setExecute(mpINST_Null_push, is_visible_msg);
    }
    cGUIUtility::setVisible(mpINST_Null_all, is_visible);
    cGUIUtility::setExecute(mpINST_Null_all, is_visible);
}

bool uGUIGaugeSkill::updateModeDefault(uGUIGaugeSkill::UpdateParam& updateParam) {
    uPlayer* const pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer != nullptr) {
        cpChargeCtrl* const pChargeCtrl = pPlayer->getChargeCtrlPtr();
        if (pChargeCtrl != nullptr) {
            if (pChargeCtrl->isCharging()) {
                if (pChargeCtrl->getIsEnableGage()) {
                    if (pChargeCtrl->mChargeType != 1) {
                        const u8 lv = pChargeCtrl->getNowChargeLevel();
                        updateParam.mSeqId = 1;
                        if (pChargeCtrl->mChargeMax_Gi[lv] > 1.1920929e-7f) {
                            updateParam.mRate = pChargeCtrl->mCharge_Gi[lv] / pChargeCtrl->mChargeMax_Gi[lv];
                        } else {
                            updateParam.mRate = 0.0f;
                        }
                        updateParam.mLv = lv;
                        updateParam.mLvMax = pChargeCtrl->getMaxChargeLevel();
                        return true;
                    } else {
                        const u8 lv = pChargeCtrl->getNowChargeLevel();
                        updateParam.mSeqId = 0xF4240;
                        if (pChargeCtrl->mChargeMax_Gi[lv] > 1.1920929e-7f) {
                            updateParam.mRate = pChargeCtrl->mCharge_Gi[lv] / pChargeCtrl->mChargeMax_Gi[lv];
                        } else {
                            updateParam.mRate = 0.0f;
                        }
                        updateParam.mLv = lv;
                        updateParam.mLvMax = pChargeCtrl->getMaxChargeLevel();
                        return true;
                    }
                } else {
                    return false;
                }
            } else {
                if (pPlayer->mpContextPlayerInfo != nullptr) {
                    if (pPlayer->mpContextPlayerInfo->mCurrentJob_pri == 7) {
                        cpJob07* t0 = pPlayer->mpJob07;
                        if (t0 != nullptr) {
                            if (t0->mIsCanAttitudeOfFury) {
                                if (mRateLast > 0.0f) {
                                    return true;
                                } else {
                                    return false;
                                }
                            } else {
                                const f32 time_max = t0->getAttitudeOfFuryTimerMax();
                                if (time_max > 0.0f) {
                                    updateParam.mRate = t0->getAttitudeOfFuryTimer() / time_max;
                                    return true;
                                } else {
                                    return false;
                                }
                            }
                        } else {
                            return false;
                        }
                    } else {
                        if (pPlayer->mpContextPlayerInfo->mCurrentJob_pri == 2) {
                            if (pPlayer->mpJob02 != nullptr) {
                                const f32 cs06_time = pPlayer->mpJob02->getCS06WaitTimer();
                                if (cs06_time > 0.0f) {
                                    const f32 cs06_time_max = pPlayer->mpJob02->getCS06WaitTimeMax();
                                    if (cs06_time_max > 0.0f) {
                                        updateParam.mRate = cs06_time / cs06_time_max;
                                        return true;
                                    } else {
                                        return false;
                                    }
                                } else {
                                    if (mRateLast > 0.0f) {
                                        return true;
                                    } else {
                                        return false;
                                    }
                                }
                            } else {
                                return false;
                            }
                        } else {
                            return false;
                        }
                    }
                } else {
                    return false;
                }
            }
        } else {
            if (pPlayer->mpContextPlayerInfo != nullptr) {
                if (pPlayer->mpContextPlayerInfo->mCurrentJob_pri == 7) {
                    cpJob07* t0 = pPlayer->mpJob07;
                    if (t0 != nullptr) {
                        if (t0->mIsCanAttitudeOfFury) {
                            if (mRateLast > 0.0f) {
                                return true;
                            } else {
                                return false;
                            }
                        } else {
                            const f32 time_max = t0->getAttitudeOfFuryTimerMax();
                            if (time_max > 0.0f) {
                                updateParam.mRate = t0->getAttitudeOfFuryTimer() / time_max;
                                return true;
                            } else {
                                return false;
                            }
                        }
                    } else {
                        return false;
                    }
                } else {
                    if (pPlayer->mpContextPlayerInfo->mCurrentJob_pri == 2) {
                        if (pPlayer->mpJob02 != nullptr) {
                            const f32 cs06_time = pPlayer->mpJob02->getCS06WaitTimer();
                            if (cs06_time > 0.0f) {
                                const f32 cs06_time_max = pPlayer->mpJob02->getCS06WaitTimeMax();
                                if (cs06_time_max > 0.0f) {
                                    updateParam.mRate = cs06_time / cs06_time_max;
                                    return true;
                                } else {
                                    return false;
                                }
                            } else {
                                if (mRateLast > 0.0f) {
                                    return true;
                                } else {
                                    return false;
                                }
                            }
                        } else {
                            return false;
                        }
                    } else {
                        return false;
                    }
                }
            } else {
                return false;
            }
        }
    } else {
        return false;
    }
}

const MtDTI& uGUIGaugeSkill::getDTI() const {
    return uGUIGaugeSkill::DTI;
}

