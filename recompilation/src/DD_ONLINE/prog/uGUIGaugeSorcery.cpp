// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <system_error>
#include "uGUIGaugeSorcery.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "cpChantCommand.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sPlayerManager.h"
#include "uDDOModel.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
void SetChildSequenceId(cGUIObjChildAnimationRoot* pOBJ_msg_fix_base_fix_font, uGUIGaugeSorcery::FontTexObjs& fontTexObjs, u32 id, bool isReset);

static const SuccessCountSeqId SuccessCountSeqIds[4] = {
    {1, 1000002},
    {5, 1000003},
    {10, 1000004},
    {20, 1000005},
};

const MtDTI& uGUIGaugeSorcery::getDTI() const {
    return uGUIGaugeSorcery::DTI;
}

void* uGUIGaugeSorcery::operator new(size_t sz, u32 align) {
    return uGUIGaugeSorcery::getAllocator()->memAlloc(sz, align, uGUIGaugeSorcery::DTI.getID());
}

uGUIGaugeSorcery::uGUIGaugeSorcery() : uGUIBase(0u, false) {
    mState = static_cast<uGUIGaugeSorcery::STATE>(0);
    mGaugeMouseInputMode = false;
    mpGUIRes = nullptr;
    mpINST_Null = nullptr;
    mpINST_Null_all = nullptr;
    mpINST_Null_cursor = nullptr;
    mpINST_cursor = nullptr;
    mpINST_msg_fix_base = nullptr;
    mpOBJ_msg_fix_base_m_btn = nullptr;
    mpOBJ_msg_fix_base_Null_rate = nullptr;
    mpOBJ_msg_fix_base_m_stock = nullptr;
    mpOBJ_msg_fix_base_m_stock01 = nullptr;
    mpOBJ_msg_fix_base_arrow = nullptr;
    mpOBJ_msg_fix_base_fix_font = nullptr;
    mFontTexObjs.elems[0] = nullptr;
    mFontTexObjs.elems[1] = nullptr;
    mFontTexObjs.elems[2] = nullptr;
    mpOBJ_msg_fix_base_fix_gauge = nullptr;
    mpOBJ_fix_gauge_f_gauge00 = nullptr;
    mpOBJ_fix_gauge_f_gauge01 = nullptr;
    mpINST_ef_base = nullptr;
    mpOBJ_ef_base_ColorAdjust = nullptr;
    mPoints.elems[0].mpINST_Null = nullptr;
    mPoints.elems[0].mpINST_point = nullptr;
    mPoints.elems[0].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[1].mpINST_Null = nullptr;
    mPoints.elems[1].mpINST_point = nullptr;
    mPoints.elems[1].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[2].mpINST_Null = nullptr;
    mPoints.elems[2].mpINST_point = nullptr;
    mPoints.elems[2].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[3].mpINST_Null = nullptr;
    mPoints.elems[3].mpINST_point = nullptr;
    mPoints.elems[3].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[4].mpINST_Null = nullptr;
    mPoints.elems[4].mpINST_point = nullptr;
    mPoints.elems[4].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[5].mpINST_Null = nullptr;
    mPoints.elems[5].mpINST_point = nullptr;
    mPoints.elems[5].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[6].mpINST_Null = nullptr;
    mPoints.elems[6].mpINST_point = nullptr;
    mPoints.elems[6].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[7].mpINST_Null = nullptr;
    mPoints.elems[7].mpINST_point = nullptr;
    mPoints.elems[7].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[8].mpINST_Null = nullptr;
    mPoints.elems[8].mpINST_point = nullptr;
    mPoints.elems[8].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[9].mpINST_Null = nullptr;
    mPoints.elems[9].mpINST_point = nullptr;
    mPoints.elems[9].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[10].mpINST_Null = nullptr;
    mPoints.elems[10].mpINST_point = nullptr;
    mPoints.elems[10].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[11].mpINST_Null = nullptr;
    mPoints.elems[11].mpINST_point = nullptr;
    mPoints.elems[11].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[12].mpINST_Null = nullptr;
    mPoints.elems[12].mpINST_point = nullptr;
    mPoints.elems[12].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[13].mpINST_Null = nullptr;
    mPoints.elems[13].mpINST_point = nullptr;
    mPoints.elems[13].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[14].mpINST_Null = nullptr;
    mPoints.elems[14].mpINST_point = nullptr;
    mPoints.elems[14].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[15].mpINST_Null = nullptr;
    mPoints.elems[15].mpINST_point = nullptr;
    mPoints.elems[15].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[16].mpINST_Null = nullptr;
    mPoints.elems[16].mpINST_point = nullptr;
    mPoints.elems[16].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[17].mpINST_Null = nullptr;
    mPoints.elems[17].mpINST_point = nullptr;
    mPoints.elems[17].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[18].mpINST_Null = nullptr;
    mPoints.elems[18].mpINST_point = nullptr;
    mPoints.elems[18].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[19].mpINST_Null = nullptr;
    mPoints.elems[19].mpINST_point = nullptr;
    mPoints.elems[19].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[20].mpINST_Null = nullptr;
    mPoints.elems[20].mpINST_point = nullptr;
    mPoints.elems[20].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[21].mpINST_Null = nullptr;
    mPoints.elems[21].mpINST_point = nullptr;
    mPoints.elems[21].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[22].mpINST_Null = nullptr;
    mPoints.elems[22].mpINST_point = nullptr;
    mPoints.elems[22].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[23].mpINST_Null = nullptr;
    mPoints.elems[23].mpINST_point = nullptr;
    mPoints.elems[23].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[24].mpINST_Null = nullptr;
    mPoints.elems[24].mpINST_point = nullptr;
    mPoints.elems[24].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[25].mpINST_Null = nullptr;
    mPoints.elems[25].mpINST_point = nullptr;
    mPoints.elems[25].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[26].mpINST_Null = nullptr;
    mPoints.elems[26].mpINST_point = nullptr;
    mPoints.elems[26].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[27].mpINST_Null = nullptr;
    mPoints.elems[27].mpINST_point = nullptr;
    mPoints.elems[27].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[28].mpINST_Null = nullptr;
    mPoints.elems[28].mpINST_point = nullptr;
    mPoints.elems[28].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[29].mpINST_Null = nullptr;
    mPoints.elems[29].mpINST_point = nullptr;
    mPoints.elems[29].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[30].mpINST_Null = nullptr;
    mPoints.elems[30].mpINST_point = nullptr;
    mPoints.elems[30].mpOBJ_point_ColorAdjust00 = nullptr;
    mPoints.elems[31].mpINST_Null = nullptr;
    mPoints.elems[31].mpINST_point = nullptr;
    mPoints.elems[31].mpOBJ_point_ColorAdjust00 = nullptr;
    mGaugeCursorOffset = MtVector2::Zero;
    mGaugeLimitLength = 0.0f;
    mBonusRateStep = static_cast<uGUIGaugeSorcery::BONUS_RATE_STEP>(0);
    mBaseF |= 32u;
    mEndType = 1u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUIGaugeSorcery"), 0u, false);
}

uGUIGaugeSorcery::~uGUIGaugeSorcery() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGaugeSorcery::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GAUGE_MAGIC_GUI"), 129u, 1453949766l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIGaugeSorcery::setup() {
    DDON_STUB("uGUIGaugeSorcery::setup")
    /* stub */
}

void uGUIGaugeSorcery::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGaugeSorcery::move() {
    this->uGUIBase::move();
}

void uGUIGaugeSorcery::updatePtr() {
}

const MtVector2 uGUIGaugeSorcery::getGaugeMouseChantInfo() {
    if (getGaugeMouseInputMode()) {
        MtVector2 vec = sInputManager::getInstance()->getMouseMove();
        addGaugeCursorOffset(vec);
        MtVector2 offset = getGaugeCursorOffset();
        if (mGaugeLimitLength != 0.0f) {
            f32 mvX = offset.x / mGaugeLimitLength;
            f32 mvY = -offset.y / mGaugeLimitLength;
            const MtVector2 v(mvX, mvY);
            return v;
        }
    }
    return MtVector2::Zero;
}

void uGUIGaugeSorcery::updateInit() {
    stPoint& point = mPoints[0];
    if (point.mpINST_point != nullptr) {
        MtVector3 pos(point.mpINST_point->getPosition());
        mGaugeLimitLength = pos.length();
    }
    setNextFunc(&uGUIGaugeSorcery::updateWait);
}

__attribute__((weak)) void uGUIGaugeSorcery::updateWait() {
    DDON_STUB("uGUIGaugeSorcery::updateWait")
    /* stub */
}

void uGUIGaugeSorcery::updateDisp(cpChantCommand& chantCommand) {
    updateBonusRate(chantCommand);
    const s32 now_word_no = chantCommand.getNowWordNo();
    s32 t0 = chantCommand.getNowWord();
    if (t0 > 0) {
        if (mFontTexObjs.elems[0] != nullptr) {
            mFontTexObjs.elems[0]->cGUIObject::setCurrentFrame(static_cast<float>(t0 - 1), true);
        }
        if (mFontTexObjs.elems[1] != nullptr) {
            mFontTexObjs.elems[1]->cGUIObject::setCurrentFrame(static_cast<float>(t0 - 1), true);
        }
        if (mFontTexObjs.elems[2] != nullptr) {
            mFontTexObjs.elems[2]->cGUIObject::setCurrentFrame(static_cast<float>(t0 - 1), true);
            const s32 now_point_no = chantCommand.getNowPointNo();
            uGUIGaugeSorcery::UpdatePoints(mPoints, chantCommand.getPointNum(), now_point_no, now_word_no, chantCommand);
        } else {
            const s32 now_point_no = chantCommand.getNowPointNo();
            uGUIGaugeSorcery::UpdatePoints(mPoints, chantCommand.getPointNum(), now_point_no, now_word_no, chantCommand);
        }
    } else {
        const s32 now_point_no = chantCommand.getNowPointNo();
        uGUIGaugeSorcery::UpdatePoints(mPoints, chantCommand.getPointNum(), now_point_no, now_word_no, chantCommand);
    }
}

__attribute__((weak)) void uGUIGaugeSorcery::UpdatePoints(uGUIGaugeSorcery::Points& points, s32 pointNum, s32 nowPointNo, s32 wordNo, cpChantCommand& chantCommand) {
    DDON_STUB("uGUIGaugeSorcery::UpdatePoints")
    /* stub */
}

__attribute__((weak)) void uGUIGaugeSorcery::updateBonusRate(cpChantCommand& chantCommand) {
    DDON_STUB("uGUIGaugeSorcery::updateBonusRate")
    /* stub */
}

__attribute__((weak)) void uGUIGaugeSorcery::changeBonusRate(cpChantCommand& chantCommand) {
    DDON_STUB("uGUIGaugeSorcery::changeBonusRate")
    /* stub */
}

void uGUIGaugeSorcery::setState(uGUIGaugeSorcery::STATE state) {
    void SetChildSequenceId(cGUIObjChildAnimationRoot* pInst, FontTexObjs& fontTexObjs, u32 uSeqId, bool bReset);
    if (mState == state) {
        return;
    }
    switch (state) {
    case STATE_NONE:
        static_cast<sGUIExt*>(sGUI::getInstance())->setGaugeSkillVisible(true);
        break;
    case STATE_WAIT:
        if (mState == STATE_NONE) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setGaugeSkillVisible(false);
            setPlay(true);
            setPlayingFlow(getFlow(6), true);
            RemovePoints(mPoints);
        }
        if (mState == STATE_CHANT) {
            RemovePoints(mPoints);
        }
        break;
    case STATE_CHANT:
        if (mState == STATE_WAIT || mState == STATE_PAUSE) {
            setSequenceId(mpINST_ef_base, 1, true);
            setSequenceId(mpOBJ_msg_fix_base_fix_gauge, 1, true);
            SetChildSequenceId(mpOBJ_msg_fix_base_fix_font, mFontTexObjs, 1, false);
        }
        break;
    case STATE_TIMEOUT:
        setSequenceId(mpINST_ef_base, 1000006, true);
        fixBonusRate();
        RemovePoints(mPoints);
        break;
    case STATE_PAUSE:
        RemovePoints(mPoints);
        break;
    case STATE_SUCCESS:
        break;
    case STATE_END:
        setPlayingFlow(getFlow(9), true);
        RemovePoints(mPoints);
        break;
    }
    mState = state;
}

inline uGUIGaugeSorcery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeSorcery::MyDTI uGUIGaugeSorcery::DTI("uGUIGaugeSorcery", &::uGUIBase::DTI, 3216ul, 0u, 0u);

MtObject* uGUIGaugeSorcery::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeSorcery;
}

void SetChildSequenceId(cGUIObjChildAnimationRoot* pOBJ_msg_fix_base_fix_font, uGUIGaugeSorcery::FontTexObjs& fontTexObjs, u32 id, bool isReset) {
    cGUIObjTexture* t0 = fontTexObjs.elems[0];
    if (t0 != nullptr) {
        f32 t1 = t0->getCurrentFrame();
        if (pOBJ_msg_fix_base_fix_font != nullptr) {
            pOBJ_msg_fix_base_fix_font->setChildSequenceId(id);
            pOBJ_msg_fix_base_fix_font->setCurrentFrame(0.0f, false);
            cGUIObjTexture* t5 = fontTexObjs.elems[0];
            if (t5 != nullptr) {
                t5->setCurrentFrame(t1, true);
                cGUIObjTexture* t8 = fontTexObjs.elems[1];
                if (t8 != nullptr) {
                    t8->setCurrentFrame(t1, true);
                    cGUIObjTexture* t11 = fontTexObjs.elems[2];
                    if (t11 != nullptr) {
                        t11->setCurrentFrame(t1, true);
                    }
                } else {
                    cGUIObjTexture* t11 = fontTexObjs.elems[2];
                    if (t11 != nullptr) {
                        t11->setCurrentFrame(t1, true);
                    }
                }
            } else {
                cGUIObjTexture* t8 = fontTexObjs.elems[1];
                if (t8 != nullptr) {
                    t8->setCurrentFrame(t1, true);
                    cGUIObjTexture* t11 = fontTexObjs.elems[2];
                    if (t11 != nullptr) {
                        t11->setCurrentFrame(t1, true);
                    }
                } else {
                    cGUIObjTexture* t11 = fontTexObjs.elems[2];
                    if (t11 != nullptr) {
                        t11->setCurrentFrame(t1, true);
                    }
                }
            }
        } else {
            t0->setCurrentFrame(t1, true);
            cGUIObjTexture* t8 = fontTexObjs.elems[1];
            if (t8 != nullptr) {
                t8->setCurrentFrame(t1, true);
                cGUIObjTexture* t11 = fontTexObjs.elems[2];
                if (t11 != nullptr) {
                    t11->setCurrentFrame(t1, true);
                }
            } else {
                cGUIObjTexture* t11 = fontTexObjs.elems[2];
                if (t11 != nullptr) {
                    t11->setCurrentFrame(t1, true);
                }
            }
        }
    } else {
        float t2 = -1.0f;
        if (pOBJ_msg_fix_base_fix_font != nullptr) {
            pOBJ_msg_fix_base_fix_font->setChildSequenceId(id);
            pOBJ_msg_fix_base_fix_font->setCurrentFrame(0.0f, false);
            cGUIObjTexture* t5 = fontTexObjs.elems[0];
            if (t5 != nullptr) {
                t5->setCurrentFrame(t2, true);
                cGUIObjTexture* t8 = fontTexObjs.elems[1];
                if (t8 != nullptr) {
                    t8->setCurrentFrame(t2, true);
                    cGUIObjTexture* t11 = fontTexObjs.elems[2];
                    if (t11 != nullptr) {
                        t11->setCurrentFrame(t2, true);
                    }
                } else {
                    cGUIObjTexture* t11 = fontTexObjs.elems[2];
                    if (t11 != nullptr) {
                        t11->setCurrentFrame(t2, true);
                    }
                }
            } else {
                cGUIObjTexture* t8 = fontTexObjs.elems[1];
                if (t8 != nullptr) {
                    t8->setCurrentFrame(t2, true);
                    cGUIObjTexture* t11 = fontTexObjs.elems[2];
                    if (t11 != nullptr) {
                        t11->setCurrentFrame(t2, true);
                    }
                } else {
                    cGUIObjTexture* t11 = fontTexObjs.elems[2];
                    if (t11 != nullptr) {
                        t11->setCurrentFrame(t2, true);
                    }
                }
            }
        } else {
            cGUIObjTexture* t8 = fontTexObjs.elems[1];
            if (t8 != nullptr) {
                t8->setCurrentFrame(t2, true);
                cGUIObjTexture* t11 = fontTexObjs.elems[2];
                if (t11 != nullptr) {
                    t11->setCurrentFrame(t2, true);
                }
            } else {
                cGUIObjTexture* t11 = fontTexObjs.elems[2];
                if (t11 != nullptr) {
                    t11->setCurrentFrame(t2, true);
                }
            }
        }
    }
}

