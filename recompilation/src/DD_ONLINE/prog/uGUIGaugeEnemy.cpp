// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIGaugeEnemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cBlowShrinkInfo.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEvaluation.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpHpDamageCtrl.h"
#include "cpOcdCtrl.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rEvaluationTable.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sAIPawnSys.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIGaugeEnemyBoss.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIGaugeEnemy::getDTI() const {
    return uGUIGaugeEnemy::DTI;
}

void* uGUIGaugeEnemy::operator new(size_t sz, u32 align) {
    return uGUIGaugeEnemy::getAllocator()->memAlloc(sz, align, uGUIGaugeEnemy::DTI.getID());
}

__attribute__((weak)) void uGUIGaugeEnemy::SetTargetIcons(uGUIGaugeEnemy::TargetIcons& targetIcons, uCharacter* character) {
    DDON_STUB("uGUIGaugeEnemy::SetTargetIcons")
    /* stub */
}

void uGUIGaugeEnemy::SetQuestIcon(cGUIInstAnimation* pINST_fix_icon, s32 omCtrledType, uGUIBase::cReferenceUIIconQuest& questIcon, uCharacter* character) {
    const bool is_valid_om_ctrled_type = omCtrledType == 1 || omCtrledType == 2;
    if (character != nullptr && !is_valid_om_ctrled_type) {
        nQuest::cQuestMarker* pMarker = nullptr;
        const u32 scheduleId = sQuestManagerExt::getInstance()->getQuestTargetEmScheduleId(character, &pMarker);
        questIcon.setSdlId(scheduleId, 1, pMarker);
    } else {
        questIcon.setVisible(false);
        questIcon.setExecute(false);
    }
    if (pINST_fix_icon != nullptr) {
        bool is_visible = false;
        f32 icon_frame = -1.0f;
        if (is_valid_om_ctrled_type) {
            switch (omCtrledType) {
                case 1:
                    icon_frame = 2.0f;
                    break;
                case 2:
                    icon_frame = 7.0f;
                    break;
            }
        }
        if (icon_frame >= 0.0f) {
            pINST_fix_icon->setCurrentFrame(icon_frame, true);
            is_visible = true;
        }
        pINST_fix_icon->setVisible(is_visible);
        pINST_fix_icon->setExecute(is_visible);
    }
}

__attribute__((weak)) void uGUIGaugeEnemy::SetHateIcon(uGUIGaugeEnemy::HateIcon& hateIcon, uCharacter* character, const uGUIGaugeEnemy::TargetIcons& targetIcons, f32 deltaTime) {
    DDON_STUB("uGUIGaugeEnemy::SetHateIcon")
    /* stub */
}

bool uGUIGaugeEnemy::IsDispAngerGauge(const uEnemy* enemy) {
    if (enemy != nullptr) {
        if (enemy->isShakedActionEnemy() && ((enemy->mObjStatus & 0x80020000ul) == 0)) {
            return enemy->isStatusRage();
        }
    }
    return false;
}

void uGUIGaugeEnemy::CenteringName(cGUIObjMessage* pOBJ_msg_name_m_lang, cGUIObjMessage* pOBJ_msg_name_m_lv, cGUIObjMessage* pOBJ_msg_name_m_name, f32 spacingLvAndLvNum, f32 spacingLvNumAndName) {
    const f32 WIDTH_OBJ_msg_name_lang = pOBJ_msg_name_m_lang != nullptr ? pOBJ_msg_name_m_lang->getMessageWidth() : 0.0f;
    const f32 WIDTH_OBJ_msg_name_m_lv = pOBJ_msg_name_m_lv != nullptr ? pOBJ_msg_name_m_lv->getMessageWidth() : 0.0f;
    const f32 WIDTH_OBJ_msg_name_m_name = pOBJ_msg_name_m_name != nullptr ? pOBJ_msg_name_m_name->getMessageWidth() : 0.0f;
    const f32 total_width = WIDTH_OBJ_msg_name_lang + WIDTH_OBJ_msg_name_m_lv + WIDTH_OBJ_msg_name_m_name + spacingLvAndLvNum + spacingLvNumAndName;
    const f32 total_width_half = total_width * 0.5f;
    if (pOBJ_msg_name_m_lang != nullptr) {
        const f32 x = -total_width_half;
        pOBJ_msg_name_m_lang->setPositionX(x);
    }
    if (pOBJ_msg_name_m_lv != nullptr) {
        f32 x = WIDTH_OBJ_msg_name_lang + spacingLvAndLvNum - total_width_half;
        const u32 layout_h = pOBJ_msg_name_m_lv->getLayout() & 0xf;
        if (layout_h == nGUI::LETTER_HALIGN_RIGHT) {
            x += WIDTH_OBJ_msg_name_m_lv;
        } else if (layout_h == nGUI::LETTER_HALIGN_CENTER) {
            x += WIDTH_OBJ_msg_name_m_lv * 0.5f;
        }
        pOBJ_msg_name_m_lv->setPositionX(x);
    }
    if (pOBJ_msg_name_m_name != nullptr) {
        const f32 x = WIDTH_OBJ_msg_name_lang + spacingLvAndLvNum + WIDTH_OBJ_msg_name_m_lv + spacingLvNumAndName - total_width_half;
        pOBJ_msg_name_m_name->setPositionX(x);
        pOBJ_msg_name_m_name->setLetterHAlign(nGUI::LETTER_HALIGN_LEFT);
    }
}

uGUIGaugeEnemy::~uGUIGaugeEnemy() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGaugeEnemy::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GAUGE_ENEMY01_GUI"), 129u, 1474016577l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIGaugeEnemy::setup() {
    DDON_STUB("uGUIGaugeEnemy::setup")
    /* stub */
}

void uGUIGaugeEnemy::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGaugeEnemy::move() {
    this->uGUIBase::move();
    mWorldOffset = MtVector3::Zero;
}

void uGUIGaugeEnemy::moveAfter() {
    this->uGUIBase::moveAfter();
    if (((mBeFlag & 7u) == 2) && ((mUnitAttr & 18u) == 18)) {
        setPriority(mPrioIssueIdx, true);
    }
}

void uGUIGaugeEnemy::draw(cDraw* pDraw) {
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mEventBusy) {
            this->uGUIBase::draw(pDraw);
        }
    } else {
        this->uGUIBase::draw(pDraw);
    }
}

void uGUIGaugeEnemy::updatePtr() {
    if (mpCharacter == nullptr) {
        return;
    }
    if (mpCharacter->isEnable()) {
        return;
    }
    mpCharacter = nullptr;
}

void uGUIGaugeEnemy::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mWorldOffset = offset;
}

void uGUIGaugeEnemy::setCharacter(uCharacter* pCharacter) {
    if (pCharacter != nullptr) {
        if ((pCharacter->uDDOModel::mUnitId & 1026u) != 0) {
            mOmCtrledType = sOmManager::getInstance()->isCtrledEM(pCharacter);
            mpCharacter = pCharacter;
        }
    } else {
        mpCharacter = pCharacter;
    }
}

void uGUIGaugeEnemy::startForceDisp() {
    mForceDispTime = 8.0f;
}

bool uGUIGaugeEnemy::updateScaling() {
    bool is_visible = false;
    cGUIInstNull* const inst_null = mData.mpINST_Null;
    if (inst_null != nullptr && mpCharacter != nullptr && mpCharacter->isEnable()) {
        MtVector4 gauge_screen_pos = nGUI::getScreenPos(mPrioPos - mWorldOffset, sCamera::VIEWPORT_0, nullptr);
        if (gauge_screen_pos.z >= 0.0f) {
            const MtVector4 enemy_screen_pos = nGUI::getScreenPos(mpCharacter->getWorldPos() - mWorldOffset, sCamera::VIEWPORT_0, nullptr);
            if (enemy_screen_pos.z >= 0.0f) {
                sCamera::Viewport* const viewport = sCamera::getInstance()->getViewport(sCamera::VIEWPORT_0);
                const MtRectF viewport_region = viewport->getRegion();
                const f32 valid_region_h = viewport_region.h() * 0.9f;
                const f32 valid_region_t = viewport_region.t + valid_region_h * ((1.0f - 0.9f) * 0.5f);
                inst_null->setPosition(gauge_screen_pos);
                cGUIUtility::setVisible(mData.mpINST_Null_enemy, true);
                cGUIUtility::setExecute(mData.mpINST_Null_enemy, true);
                MtRectF bounding_box;
                if (calcBoundingBox(bounding_box)) {
                    MtRectF name_box, gauge_box;
                    if (mData.mpINST_msg_name != nullptr) {
                        name_box = mData.mpINST_msg_name->getBoundingBox2D();
                    }
                    if (mData.mpINST_fix_gauge != nullptr) {
                        gauge_box = mData.mpINST_fix_gauge->getBoundingBox2D();
                    }
                    if (valid_region_t > name_box.t) {
                        f32 gauge_box_b = gauge_box.b + (valid_region_t - name_box.t);
                        if (gauge_box_b > enemy_screen_pos.y) {
                            gauge_box_b = enemy_screen_pos.y;
                        }
                        const f32 offset_y = gauge_box_b - gauge_box.b;
                        f32 offset_x = 0.0f;
                        const f32 diff_y = enemy_screen_pos.y - gauge_screen_pos.y;
                        if (diff_y >= 1.0f) {
                            const f32 diff_x = enemy_screen_pos.x - gauge_screen_pos.x;
                            offset_x = offset_y * diff_x / diff_y;
                        }
                        gauge_screen_pos.x += offset_x;
                        gauge_screen_pos.y += offset_y;
                        gauge_screen_pos.z = 0.0f;
                        inst_null->setPosition(gauge_screen_pos);
                        bounding_box.offset(MtPointF(offset_x, offset_y));
                    }
                    is_visible = bounding_box.intersect(viewport_region);
                }
            }
        }
    }
    return is_visible;
}

void uGUIGaugeEnemy::updateName() {
    if (mpCharacter == nullptr || !mpCharacter->isEnable()) {
        return;
    }
    
    nGUIExt::StringEnemyName name;
    static_cast<sGUIExt*>(sGUI::getInstance())->getEnemyName(name, mpCharacter);
    
    if (&mNameEnemy != &name) {
        // workaround
        const char* t1 = reinterpret_cast<const char*>(&name) + sizeof(u32);
        const char* t2 = reinterpret_cast<const char*>(&mNameEnemy) + sizeof(u32);
        if (strcmp(t2, t1) != 0) {
            memcpy(&mNameEnemy, &name, sizeof(name));
            setObjectMessage(mData.mpOBJ_msg_name_m_name, t2, 0u, false);
        }
    }
    
    CenteringName(mData.mpOBJ_msg_name_m_lang, mData.mpOBJ_msg_name_m_lv,
                  mData.mpOBJ_msg_name_m_name, mSpacingLvAndLvNum, mSpacingLvNumAndName);
}

void uGUIGaugeEnemy::updateExit() {
    end();
}

void uGUIGaugeEnemy::updateInit() {
    updateDisp();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeEnemy::updateWait);
}

__attribute__((weak)) void uGUIGaugeEnemy::updateWait() {
    DDON_STUB("uGUIGaugeEnemy::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUIGaugeEnemy::updateDisp() {
    DDON_STUB("uGUIGaugeEnemy::updateDisp")
    /* stub */
}

__attribute__((weak)) void uGUIGaugeEnemy::setDispState(bool isVisible, f32 z) {
    DDON_STUB("uGUIGaugeEnemy::setDispState")
    /* stub */
}

inline uGUIGaugeEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeEnemy::MyDTI uGUIGaugeEnemy::DTI("uGUIGaugeEnemy", &::uGUIBase::DTI, 3488ul, 0u, 0u);

MtObject* uGUIGaugeEnemy::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeEnemy;
}

void uGUIGaugeEnemy::TargetIcon::setup(uGUIBase* base, u32 instId, u32 pawnIconSeqId) {
    if (base == nullptr) {
        return;
    }
    cGUIInstance* t0 = base->getInstance(instId, false);
    mpINST_fix_target = static_cast<cGUIInstAnimation*>(t0);
    mType = TYPE_NONE;
    mPawnIconSeqId = pawnIconSeqId;
    if (mpINST_fix_target == nullptr) {
        return;
    }
    t0->setVisible(false);
    if (mpINST_fix_target == nullptr) {
        return;
    }
    mpINST_fix_target->setExecute(false);
}

void uGUIGaugeEnemy::HateIcon::setup(uGUIBase* base, u32 instId_fix_hate, u32 instId_hate_anim00) {
    if (base != nullptr) {
        mpINST_fix_hate = static_cast<cGUIInstAnimation*>(base->getInstance(instId_fix_hate, false));
        cGUIInstance* t0 = base->getInstance(instId_hate_anim00, false);
        if ((mpINST_hate_anim00 = static_cast<cGUIInstAnimation*>(t0)) != nullptr) {
            t0->setVisible(false);
            if (mpINST_hate_anim00 != nullptr) {
                mpINST_hate_anim00->setExecute(false);
            }
        }
        mLastEvaluationPercent = 0.0f;
        mEvaluationPercent = 0.0f;
        mFrame = 0.0f;
    } else {
        mLastEvaluationPercent = 0.0f;
        mEvaluationPercent = 0.0f;
        mFrame = 0.0f;
    }
}

void uGUIGaugeEnemy::HateIcon::updateEvaluationPoint(uCharacter* character) {
    if (character != nullptr) {
        uPlayer* t0 = sPlayerManager::getInstance()->getMyPlayer();
        if (t0 != nullptr) {
            cEvaluationName::cEvaluation* const evaluation = character->getEvaluation();
            if (evaluation != nullptr) {
                const f32 max_evaluation_point = cEvaluationName::cEvaluation::getCategoryMax(evaluation->getResource(), 5u);
                if (max_evaluation_point > 0.0f) {
                    const f32 evaluation_point = evaluation->getUnitEvaPoint(static_cast<uDDOModel*>(t0), 5u);
                    mLastEvaluationPercent = mEvaluationPercent;
                    mEvaluationPercent = (100.0f * evaluation_point) / max_evaluation_point;
                } else {
                    mLastEvaluationPercent = mEvaluationPercent;
                    mEvaluationPercent = 0.0f;
                }
            } else {
                mLastEvaluationPercent = mEvaluationPercent;
                mEvaluationPercent = 0.0f;
            }
        } else {
            mLastEvaluationPercent = mEvaluationPercent;
            mEvaluationPercent = 0.0f;
        }
    } else {
        mLastEvaluationPercent = mEvaluationPercent;
        mEvaluationPercent = 0.0f;
    }
}

void uGUIGaugeEnemy::HateIcon::resetEvaluationPoint() {
    mLastEvaluationPercent = 0.0f;
    mEvaluationPercent = 0.0f;
    mFrame = 0.0f;
}

uGUIGaugeEnemy::RageShrinkIcon::RageShrinkIcon() {
    mState = STATE_OFF;
    mpOBJ_fix_angericon_f_gauge = nullptr;
    mpINST_angericon = nullptr;
    mpINST_Null_angericon = nullptr;
}

void uGUIGaugeEnemy::RageShrinkIcon::setup(uGUIBase* base, u32 instId_null_angericon, u32 instId_angericon) {
    if (base != nullptr) {
        mpINST_Null_angericon = static_cast<cGUIInstNull*>(base->getInstance(instId_null_angericon, false));
        cGUIInstance* t0 = base->getInstance(instId_angericon, false);
        mpINST_angericon = static_cast<cGUIInstAnimation*>(t0);
        mpOBJ_fix_angericon_f_gauge = static_cast<cGUIObjPolygon*>(base->getObjectFromId(t0, 8u));
        mState = STATE_OFF;
        if (mpINST_Null_angericon != nullptr) {
            mpINST_Null_angericon->setVisible(false);
            if (mpINST_Null_angericon != nullptr) {
                mpINST_Null_angericon->setExecute(false);
            }
        }
    } else {
        mState = STATE_OFF;
        if (mpINST_Null_angericon != nullptr) {
            mpINST_Null_angericon->setVisible(false);
            if (mpINST_Null_angericon != nullptr) {
                mpINST_Null_angericon->setExecute(false);
            }
        }
    }
}

__attribute__((weak)) bool uGUIGaugeEnemy::RageShrinkIcon::update(const uCharacter* character, bool isInit, bool isAngerDamage) {
    DDON_STUB("uGUIGaugeEnemy::RageShrinkIcon::update")
    return {};
}

uGUIGaugeEnemy::RageShrinkIcon::STATE uGUIGaugeEnemy::RageShrinkIcon::checkState(const uCharacter* character, bool isAngerDamage) const {
    if (character != nullptr) {
        if (character->uDDOModel::mIsEnemy) {
            if (static_cast<const uEnemy*>(character)->isActiveRageShrink()) {
                if (static_cast<const uEnemy*>(character)->isActiveShakeChanceTime(nObjCollision::SHAKE_CHANCE_TYPE_SHRINK)) {
                    return static_cast<STATE>(static_cast<unsigned long>(isAngerDamage) | 2);
                } else {
                    return STATE_RAGE;
                }
            } else {
                return STATE_OFF;
            }
        } else {
            return STATE_OFF;
        }
    } else {
        return STATE_OFF;
    }
}

u32 uGUIGaugeEnemy::IOcdIcon::getOcdIconParamNum() const {
    return 2;
}

nGUIExt::OCD_ICON_CATEGORY uGUIGaugeEnemy::IOcdIcon::getOcdIconCategory(u32 paramIndex) const {
    static const nGUIExt::OCD_ICON_CATEGORY categorys[2] = {
        static_cast<const nGUIExt::OCD_ICON_CATEGORY>(0),
        static_cast<const nGUIExt::OCD_ICON_CATEGORY>(1),
    };
    if (paramIndex <= 1u) {
        return categorys[paramIndex];
    } else {
        return nGUIExt::OCD_ICON_CATEGORY_NUM;
    }
}

nGUIExt::OcdIconParam& uGUIGaugeEnemy::IOcdIcon::refOcdIconParam(u32 paramIndex) {
    return mOwner.mStatusInfos.elems[(paramIndex <= 1u) ? paramIndex : 0u].mParam;
}

bool uGUIGaugeEnemy::IOcdIcon::isOcdActive(u32 ocdId) const {
    return mCharacter.isAbnormalConditionActive(ocdId);
}

bool uGUIGaugeEnemy::IOcdIcon::isOcdAccumulating(u32 ocdId) const {
    if (mCharacter.getOcdCtrlPtr() != nullptr) {
        if (mCharacter.getOcdCtrlPtr()->getOcdAccumulation(ocdId) > 0.0f) {
            return true;
        }
    }
    return false;
}

__attribute__((weak)) void uGUIGaugeEnemy::IOcdIcon::setOcdIcon(u32 iconIndex, u32 ocdId, nGUIExt::OCD_ICON_ANIM iconAnim, f32 animFrame) {
    DDON_STUB("uGUIGaugeEnemy::IOcdIcon::setOcdIcon")
    /* stub */
}

