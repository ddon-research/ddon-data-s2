// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGaugeEnemyBoss.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cBlowShrinkInfo.h"
#include "cCharacterData.h"
#include "cContextInterface.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpOcdCtrl.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rScheduler.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sOmManager.h"
#include "../../XFramework/sUnit.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIGaugeEnemy.h"
#include "../../XFramework/uScheduler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIGaugeEnemyBoss::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeEnemyBoss::MyDTI uGUIGaugeEnemyBoss::DTI("uGUIGaugeEnemyBoss", &::uGUIBase::DTI, 8304ul, 0u, 0u);

MtObject* uGUIGaugeEnemyBoss::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeEnemyBoss;
}

void* uGUIGaugeEnemyBoss::operator new(size_t sz, u32 align) {
    return uGUIGaugeEnemyBoss::getAllocator()->memAlloc(sz, align, uGUIGaugeEnemyBoss::DTI.getID());
}

uGUIGaugeEnemyBoss::uGUIGaugeEnemyBoss() : uGUIBase(0u, false) {
    memset(&mData, 0, sizeof(mData));
    mpGUIRes = nullptr;
    mpSdlRes = nullptr;
    mpScheduler = nullptr;
    for (u32 i = 0; i < 27; i++) {
        OcdInfo& ocd_info = mGoodOcdInfos[i];
        ocd_info.mFrame = 0.0f;
        ocd_info.mIconAnim = nGUIExt::OCD_ICON_ANIM_NONE;
    }
    for (u32 i = 0; i < 31; i++) {
        OcdInfo& ocd_info = mBadOcdInfos[i];
        ocd_info.mFrame = 0.0f;
        ocd_info.mIconAnim = nGUIExt::OCD_ICON_ANIM_NONE;
    }
    mpCharacter = nullptr;
    memset(&mGaugeInfo, 0, sizeof(mGaugeInfo));
    mDelayWaitTime = 15.0f;
    mDelayDecreaseTime = 30.0f;
    mSpacingLvAndLvNum = 0.0f;
    mSpacingLvNumAndName = 0.0f;
    mOmCtrledType = -1;
    mForceUpdate = false;
    mIsInitDisp = false;
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIGaugeEnemyBoss"), 0u, false);
}

uGUIGaugeEnemyBoss::~uGUIGaugeEnemyBoss() {
    if (mpSdlRes != nullptr) {
        mpSdlRes->release();
        mpSdlRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGaugeEnemyBoss::loadResource() {
    if (mpGUIRes == nullptr) {
        u32 t0 = getArcTag(0u);
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(t0, rArchiveListArray::convSearchId("RES_ID_GAUGE_ENEMY00_GUI"), 129u, 1474016572l))) != nullptr) {
            if (mpSdlRes == nullptr) {
                u32 t1 = getArcTag(0u);
                if ((mpSdlRes = static_cast<rScheduler*>(uiCreateResource(t1, rArchiveListArray::convSearchId("RES_ID_ANGER_BREAK_SDL"), 129u, 0l))) != nullptr) {
                    uScheduler* t2 = new (16u) uScheduler;
                    if ((mpScheduler = t2) != nullptr) {
                        t2->setData(mpSdlRes);
                        mpScheduler->setPause(true);
                        mpScheduler->mLoop = false;
                        sUnit::getInstance()->addBottom(LINE_25, static_cast<cUnit*>(mpScheduler), u64(0));
                    }
                    return true;
                } else {
                    return false;
                }
            } else {
                return true;
            }
        } else {
            return false;
        }
    } else {
        if (mpSdlRes == nullptr) {
            u32 t1 = getArcTag(0u);
            if ((mpSdlRes = static_cast<rScheduler*>(uiCreateResource(t1, rArchiveListArray::convSearchId("RES_ID_ANGER_BREAK_SDL"), 129u, 0l))) != nullptr) {
                uScheduler* t2 = new (16u) uScheduler;
                if ((mpScheduler = t2) != nullptr) {
                    t2->setData(mpSdlRes);
                    mpScheduler->setPause(true);
                    mpScheduler->mLoop = false;
                    sUnit::getInstance()->addBottom(LINE_25, static_cast<cUnit*>(mpScheduler), u64(0));
                }
                return true;
            } else {
                return false;
            }
        } else {
            return true;
        }
    }
}

void uGUIGaugeEnemyBoss::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_HUD), true);
    setPlay(true);
    changeFlow(3);
    getCastInstance(mData.mpINST_fix_icon, 19);
    getCastInstance(mData.mpINST_fix_icon_quest, 41);
    const u32 inst_ids[2] = {14, 35};
    for (u32 i = 0; i < 2; i++) {
        mData.mTargetIcons[i].setup(this, inst_ids[i], 1000007);
    }
    mData.mHateIcon.setup(this, 42, 43);
    getCastObject(mData.mpOBJ_msg_name_m_lv, 4, 4);
    getCastObjectMessage(mData.mpOBJ_msg_name_m_lang, 4, 7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 1));
    getCastObject(mData.mpOBJ_msg_name_m_name, 4, 2);
    getCastInstance(mData.mpINST_fix_gauge, 2);
    getCastInstance(mData.mpINST_fix_anger, 36);
    const u32 life_ids[2] = {4, 61};
    for (u32 i = 0; i < 2; i++) {
        getCastObject(mData.mpOBJ_fix_gauge_f_life[i], 2, life_ids[i]);
    }
    const u32 anger_ids[4] = {43, 26, 28, 72};
    for (u32 i = 0; i < 4; i++) {
        getCastObject(mData.mpOBJ_fix_anger_f_anger[i], 36, anger_ids[i]);
    }
    getCastObject(mData.mpOBJ_fix_anger_f_delay, 36, 15);
    const u32 effect_ids[3] = {66, 67, 70};
    for (u32 i = 0; i < 3; i++) {
        getCastObject(mData.mpOBJ_fix_anger_effect[i], 36, effect_ids[i]);
    }
    setSequenceId(mData.mpINST_fix_anger, 1, false);
    const f32 x_offset = getVariableInitParamS32FromId(8);
    const f32 y_offset = getVariableInitParamS32FromId(9);
    cGUIInstNull* inst_null_jyoutai;
    getCastInstance(inst_null_jyoutai, 8);
    if (inst_null_jyoutai != nullptr) {
        mData.mpINST_Null_jyoutais[0] = inst_null_jyoutai;
        cGUIInstance* const inst_fix_status = inst_null_jyoutai->getInstanceFromId(7);
        mStatusIcons[0].setup(inst_fix_status);
        for (u32 i = 1; i < OCD_ICON_NUM; i++) {
            cGUIInstNull* inst_null_jyoutai_copy;
            getCastDupliInstance(inst_null_jyoutai_copy, inst_null_jyoutai);
            if (inst_null_jyoutai_copy != nullptr) {
                mData.mpINST_Null_jyoutais[i] = inst_null_jyoutai_copy;
                cGUIInstance* const inst_fix_status = inst_null_jyoutai_copy->getDuplicateInstanceFromId(7);
                mStatusIcons[i].setup(inst_fix_status);
                const u32 column = i % OCD_ICON_COLUMN_NUM;
                const u32 row = i / OCD_ICON_COLUMN_NUM;
                inst_null_jyoutai_copy->setPositionX(inst_null_jyoutai_copy->getPositionX() + x_offset * column);
                inst_null_jyoutai_copy->setPositionY(inst_null_jyoutai_copy->getPositionY() + y_offset * row);
                inst_null_jyoutai_copy->setExecuteTree(true);
            }
        }
    }
    mQuestIcon.setup(this, mData.mpINST_fix_icon_quest);
    mShakeIcon.setup(this, getInstance(39, false), getInstance(40, false));
    mRageShrinkIcon.setup(this, 44, 45);
    mSpacingLvAndLvNum = getVariableInitParamS32FromId(5);
    mSpacingLvNumAndName = getVariableInitParamS32FromId(4);
    cGUIUtility::setVisible(getInstNullDesign(), false);
}

void uGUIGaugeEnemyBoss::kill() {
    this->uGUIBase::kill();
    if (mpSdlRes != nullptr) {
        mpSdlRes->release();
        mpSdlRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGaugeEnemyBoss::setCharacter(uCharacter* pCharacter) {
    if (pCharacter != nullptr) {
        if (!pCharacter->isEnemy() && !pCharacter->isHumanEnemy()) {
            return;
        }
        mOmCtrledType = sOmManager::getInstance()->isCtrledEM(pCharacter);
        if (mpCharacter != pCharacter) {
            for (u32 i = 0; i < 27; i++) {
                mGoodOcdInfos[i].mFrame = 0.0f;
                mGoodOcdInfos[i].mIconAnim = nGUIExt::OCD_ICON_ANIM_NONE;
            }
            for (u32 i = 0; i < 31; i++) {
                mBadOcdInfos[i].mFrame = 0.0f;
                mBadOcdInfos[i].mIconAnim = nGUIExt::OCD_ICON_ANIM_NONE;
            }
            memset(&mGaugeInfo, 0, sizeof(mGaugeInfo));
            mData.mHateIcon.resetEvaluationPoint();
            mData.mHateIcon.updateEvaluationPoint(pCharacter);
            mIsInitDisp = true;
        }
    }
    mpCharacter = pCharacter;
}

void uGUIGaugeEnemyBoss::changeFlow(u32 flowId) {
    setFlowAndInit(flowId, false);
    if (flowId != 7) {
        if (flowId == 8) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemyBoss::updateDead);
        } else {
            if (flowId == 15) {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemyBoss::updateDamage);
            } else {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemyBoss::updateWait);
            }
        }
    } else {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemyBoss::updateDamage);
    }
}

void uGUIGaugeEnemyBoss::updateDamage() {
    bool t0 = mIsInitDisp;
    if (!t0) {
        uCharacter* t1 = mpCharacter;
        if (t1 != nullptr) {
            unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 16);
            if (t1->isEnable()) {
                if (t1->getHp(0u) != 0) {
                    if (isEndFlowAnimation(false)) {
                        unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                        unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 728);
                        changeFlow(3u);
                        updateDisp();
                        cGUIInstNull* t11 = getInstNullDesign();
                        if (t11 != nullptr) {
                            bool t12 = mIsInitDisp;
                            t11->setVisible(!t12);
                        }
                    } else {
                        updateDisp();
                        cGUIInstNull* t11 = getInstNullDesign();
                        if (t11 != nullptr) {
                            bool t12 = mIsInitDisp;
                            t11->setVisible(!t12);
                        }
                    }
                } else {
                    unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                    unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 728);
                    changeFlow(8u);
                    updateDisp();
                    cGUIInstNull* t11 = getInstNullDesign();
                    if (t11 != nullptr) {
                        bool t12 = mIsInitDisp;
                        t11->setVisible(!t12);
                    }
                }
            } else {
                unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
                unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 728);
                changeFlow(8u);
                updateDisp();
                cGUIInstNull* t11 = getInstNullDesign();
                if (t11 != nullptr) {
                    bool t12 = mIsInitDisp;
                    t11->setVisible(!t12);
                }
            }
        } else {
            unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
            unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 728);
            changeFlow(8u);
            updateDisp();
            cGUIInstNull* t11 = getInstNullDesign();
            if (t11 != nullptr) {
                bool t12 = mIsInitDisp;
                t11->setVisible(!t12);
            }
        }
    } else {
        unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
        unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0)) + 728);
        changeFlow(3u);
        updateDisp();
        cGUIInstNull* t11 = getInstNullDesign();
        if (t11 != nullptr) {
            bool t12 = mIsInitDisp;
            t11->setVisible(!t12);
        }
    }
}

void uGUIGaugeEnemyBoss::updateDead() {
    if (mIsInitDisp) {
        changeFlow(3u);
        updateDisp();
        if (getInstNullDesign() != nullptr) {
            getInstNullDesign()->setVisible(!mIsInitDisp);
        }
    } else {
        if (isEndFlowAnimation(false)) {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemyBoss::updateExit);
            updateDisp();
            if (getInstNullDesign() != nullptr) {
                getInstNullDesign()->setVisible(!mIsInitDisp);
            }
        } else {
            updateDisp();
            if (getInstNullDesign() != nullptr) {
                getInstNullDesign()->setVisible(!mIsInitDisp);
            }
        }
    }
}

void uGUIGaugeEnemyBoss::updateWait() {
    if (mpCharacter == nullptr || !mpCharacter->isEnable() || mpCharacter->getHp(0u) == 0) {
        changeFlow(8u);
    } else if (!mIsInitDisp) {
        if (static_cast<u32>(reinterpret_cast<const uGUIGaugeEnemy::RageShrinkIcon::STATE&>(mRageShrinkIcon)) <= uGUIGaugeEnemy::RageShrinkIcon::STATE_RAGE &&
            (static_cast<u32>(mRageShrinkIcon.checkState(mpCharacter, false)) & ~1u) == uGUIGaugeEnemy::RageShrinkIcon::STATE_CHANCE) {
            changeFlow(15u);
        } else if (mpCharacter != nullptr && mpCharacter->isEnable() &&
                   static_cast<f32>(mpCharacter->getHp(0u)) < mGaugeInfo.mHpLast) {
            changeFlow(7u);
        }
    }
    updateDisp();
    if (mpInstNullDesign != nullptr) {
        mpInstNullDesign->setVisible(!mIsInitDisp);
    }
}

void uGUIGaugeEnemyBoss::move() {
    this->uGUIBase::move();
}

void uGUIGaugeEnemyBoss::draw(cDraw* pDraw) {
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
            this->uGUIBase::draw(pDraw);
        }
    } else {
        this->uGUIBase::draw(pDraw);
    }
}

void uGUIGaugeEnemyBoss::updatePtr() {
    if (mpCharacter == nullptr) {
        return;
    }
    if (mpCharacter->isEnable()) {
        return;
    }
    mpCharacter = nullptr;
}

void uGUIGaugeEnemyBoss::updateExit() {
    end();
}

__attribute__((weak)) void uGUIGaugeEnemyBoss::updateDisp() {
    DDON_STUB("uGUIGaugeEnemyBoss::updateDisp")
    /* stub */
}

void uGUIGaugeEnemyBoss::updateIconStatus() {
    static const u32 ocd_id_bases[2] = {1, 4097};
    static const u32 ocd_id_nums[2] = {27, 31};
    OcdInfo* const ocd_infos_ptrs[2] = {mGoodOcdInfos, mBadOcdInfos};
    const u32 category_num = 2;
    cpOcdCtrl* const ocd_ctrl = mpCharacter->getOcdCtrlPtr();
    const f32 delta_time = getDeltaTime();
    u32 ocd_id_bitmaps[2] = {};
    u32 accumulating_ocd_id_bitmaps[2] = {};
    for (u32 i = 0; i < category_num; i++) {
        u32 ocd_id_bitmap = 0;
        u32 accumulating_ocd_id_bitmap = 0;
        const u32 ocd_id_base = ocd_id_bases[i];
        const u32 ocd_id_num = ocd_id_nums[i];
        for (u32 ocd_id_index = 0; ocd_id_index < ocd_id_num; ocd_id_index++) {
            const u32 ocd_id = ocd_id_base + ocd_id_index;
            const u32 disp_ocd_id = cGUIUtility::GetDispOcdId(ocd_id);
            if (cGUIUtility::IsValidOcdId(disp_ocd_id) && mpCharacter->isAbnormalConditionActive(ocd_id)) {
                const u32 disp_ocd_id_index = disp_ocd_id - ocd_id_base;
                ocd_id_bitmap |= 1U << disp_ocd_id_index;
            } else if (cGUIUtility::IsValidAccumulationOcdId(ocd_id) && ocd_ctrl != nullptr) {
                const f32 ocd_accumulation = ocd_ctrl->getOcdAccumulation(ocd_id);
                if (ocd_accumulation > 0.0f) {
                    accumulating_ocd_id_bitmap |= 1U << ocd_id_index;
                }
            }
        }
        ocd_id_bitmaps[i] = ocd_id_bitmap;
        accumulating_ocd_id_bitmaps[i] = accumulating_ocd_id_bitmap;
    }
    u32 icon_num = 0;
    for (u32 i = 0; i < category_num; i++) {
        const u32 ocd_id_bitmap = ocd_id_bitmaps[i];
        const u32 accumulating_ocd_id_bitmap = accumulating_ocd_id_bitmaps[i];
        const u32 all_ocd_bitmap = ocd_id_bitmap | accumulating_ocd_id_bitmap;
        if (all_ocd_bitmap != 0) {
            OcdInfo* const ocd_infos_ptr = ocd_infos_ptrs[i];
            const u32 ocd_id_base = ocd_id_bases[i];
            const u32 ocd_id_num = ocd_id_nums[i];
            for (u32 ocd_id_index = 0; ocd_id_index < ocd_id_num; ocd_id_index++) {
                OcdInfo& ocd_info = ocd_infos_ptr[ocd_id_index];
                f32 frame = -1.0f;
                nGUIExt::OCD_ICON_ANIM ocd_icon_anim = nGUIExt::OCD_ICON_ANIM_NONE;
                const u32 ocd_id_mask = 1U << ocd_id_index;
                const u32 ocd_id = ocd_id_base + ocd_id_index;
                if (ocd_id_bitmap & ocd_id_mask) {
                    if (ocd_info.mIconAnim == nGUIExt::OCD_ICON_ANIM_ACCUMULATING) {
                        frame = 0.0f;
                        ocd_icon_anim = nGUIExt::OCD_ICON_ANIM_OCCURRED;
                        mStatusIcons[icon_num].setOccurred(ocd_id, frame);
                    } else if (ocd_info.mIconAnim == nGUIExt::OCD_ICON_ANIM_OCCURRED) {
                        frame = ocd_info.mFrame + delta_time;
                        ocd_icon_anim = nGUIExt::OCD_ICON_ANIM_OCCURRED;
                        mStatusIcons[icon_num].setOccurred(ocd_id, frame);
                    } else {
                        frame = 0.0f;
                        mStatusIcons[icon_num].set(ocd_id);
                    }
                } else if ((accumulating_ocd_id_bitmap & ocd_id_mask) && ocd_ctrl != nullptr) {
                    const f32 ocd_accumulation = ocd_ctrl->getOcdAccumulation(ocd_id);
                    if (ocd_accumulation > 0.0f) {
                        const f32 ocd_endurance_max = ocd_ctrl->getOcdEnduranceMax(ocd_id);
                        mStatusIcons[icon_num].set(ocd_id, ocd_accumulation, ocd_endurance_max);
                        frame = 0.0f;
                        ocd_icon_anim = nGUIExt::OCD_ICON_ANIM_ACCUMULATING;
                    }
                }
                if (frame >= 0.0f) {
                    cGUIInstNull* const inst_null_jyoutais = mData.mpINST_Null_jyoutais[icon_num];
                    setInstanceVisible(inst_null_jyoutais, true);
                    setInstanceExecute(inst_null_jyoutais, true);
                    const f32 icon_alpha = ocd_icon_anim == nGUIExt::OCD_ICON_ANIM_ACCUMULATING ? uGUIGaugeEnemy::OCD_ICON_ACCUMULATING_ALPHA : 1.0f;
                    const MtVector4 icon_color_scale(1.0f, 1.0f, 1.0f, icon_alpha);
                    cGUIUtility::setColorScale(inst_null_jyoutais, icon_color_scale);
                    icon_num++;
                }
                ocd_info.mFrame = frame;
                ocd_info.mIconAnim = ocd_icon_anim;
            }
        }
    }
    for (u32 i = icon_num; i < 58; i++) {
        setInstanceVisible(mData.mpINST_Null_jyoutais[i], false);
        setInstanceExecute(mData.mpINST_Null_jyoutais[i], false);
    }
}

const MtDTI& uGUIGaugeEnemyBoss::getDTI() const {
    return uGUIGaugeEnemyBoss::DTI;
}

