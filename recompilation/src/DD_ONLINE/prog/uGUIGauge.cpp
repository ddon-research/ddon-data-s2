// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIGauge.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cAcquirementData.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cGUIVariable.h"
#include "cOcdParamRes.h"
#include "../../XFramework/cResource.h"
#include "cState.h"
#include "../../XFramework/cUnit.h"
#include "cpJob03.h"
#include "cpJob04.h"
#include "cpJob05.h"
#include "cpJob06.h"
#include "cpJob07.h"
#include "cpJob09.h"
#include "cpStateManager.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "sTalkManager.h"
#include "uDDOModel.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u8 ELEMENT_DISP_FIX_FRAMES[7] = {
    5,
    5,
    0,
    1,
    2,
    4,
    3,
};

static const u32 STOCK_GAUGE_SEQ_IDS[7] = {
    1000013,
    1000014,
    1000015,
    1000016,
    1000017,
    1000018,
    1000019,
};

static const u8 ELEMENT_STOCK_GAUGE_FIX_FRAME_BASES[7] = {
    50,
    50,
    0,
    10,
    20,
    40,
    30,
};

static const s32 OnlineStatusStringIds[13] = {
    -1,
    -1,
    -1,
    8,
    -1,
    -1,
    -1,
    9,
    -1,
    -1,
    -1,
    -1,
    -1,
};

static const f32 JobIndex2Frame[10] = {
    0x0p+0f,
    0x1p+0f,
    0x1p+1f,
    0x1.8p+1f,
    0x1p+2f,
    0x1.4p+2f,
    0x1.8p+2f,
    0x1.cp+2f,
    0x1p+3f,
    0x1.2p+3f,
};

static const f32 RoleIndex2Frame[3] = {
    0x0p+0f,
    0x1p+1f,
    0x1p+0f,
};

static __attribute__((used)) bool IsUseAuraNormalHeal(cpJob04& job04) {
    if (!job04.checkFeildBitFlg(4u)) {
        return job04.checkShiftBitFlg(4u);
    } else {
        return true;
    }
}

static __attribute__((used)) bool IsUseAuraNormalSaint(cpJob04& job04) {
    if (!job04.checkFeildBitFlg(32u)) {
        return job04.checkShiftBitFlg(32u);
    } else {
        return true;
    }
}

static __attribute__((used)) bool IsUseAuraCustomAttack(cpJob04& job04) {
    if (!job04.checkFeildBitFlg(1u)) {
        return job04.checkShiftBitFlg(1u);
    } else {
        return true;
    }
}

static __attribute__((used)) bool IsUseAuraCustomDefence(cpJob04& job04) {
    if (!job04.checkFeildBitFlg(2u)) {
        return job04.checkShiftBitFlg(2u);
    } else {
        return true;
    }
}

static __attribute__((used)) bool IsUseAuraCustomIron(cpJob04& job04) {
    if (!job04.checkFeildBitFlg(16u)) {
        return job04.checkShiftBitFlg(16u);
    } else {
        return true;
    }
}

static __attribute__((used)) bool IsUseAuraCustomSolace(cpJob04& job04) {
    if (!job04.checkFeildBitFlg(64u)) {
        return job04.checkShiftBitFlg(64u);
    } else {
        return true;
    }
}

const MtDTI& uGUIGauge::getDTI() const {
    return uGUIGauge::DTI;
}

void* uGUIGauge::operator new(size_t sz, u32 align) {
    return uGUIGauge::getAllocator()->memAlloc(sz, align, uGUIGauge::DTI.getID());
}

uGUIGauge::uGUIGauge() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mVisibleState = true;
    mPartyMengerGaugeInstX = 0.0f;
    memset(&mStockGauges, 0, sizeof(mStockGauges));
    memset(&mStockGaugeOffsets, 0, sizeof(mStockGaugeOffsets));
    memset(&mAuras, 0, sizeof(mAuras));
    memset(&mActiveAuras, 0, sizeof(mActiveAuras));
    memset(&mGaugePtrs, 0, sizeof(mGaugePtrs));
    mpINST_Null = nullptr;
    mpINST_Null_all = nullptr;
    mpINST_move = nullptr;
    mpOBJ_move_Null = nullptr;
    mpINST_PT_gauge00 = nullptr;
    mpOBJ_msg_fix_gauge_Null_element = nullptr;
    mINST_fix_elelment_gauge_x = 0.0f;
    mpOBJ_msg_fix_gauge_Null_hunter = nullptr;
    mpOBJ_msg_fix_gauge_m_num03 = nullptr;
    mpOBJ_msg_fix_gauge_m_num04 = nullptr;
    mpOBJ_msg_fix_gauge_m_ctgry = nullptr;
    mpINST_msg_job04 = nullptr;
    mAuraBaseX = 0.0f;
    mAuraOffsetX = 0.0f;
    mpOBJ_msg_fix_gauge_Null_alche = nullptr;
    mpOBJ_msg_fix_gauge_m_num05 = nullptr;
    mpOBJ_msg_fix_gauge_m_ctgry00 = nullptr;
    mpOBJ_msg_fix_gauge_f_joutai_icon = nullptr;
    mpOBJ_msg_fix_gauge_m_num06 = nullptr;
    mpOBJ_msg_fix_gauge_m_skill = nullptr;
    mpINST_revival_flash = nullptr;
    mpOBJ_msg_fix_gauge_f_ability_line00 = nullptr;
    mpOBJ_msg_fix_gauge_f_ability_line01 = nullptr;
    mCurseHpRate = 1.0f;
    mTireStamina = 0.0f;
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIGauge"), 0u, false);
}

uGUIGauge::~uGUIGauge() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGauge::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_LIFE_GAUGE00_GUI"), 129u, 1474003742l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIGauge::setup() {
    DDON_STUB("uGUIGauge::setup")
    /* stub */
}

void uGUIGauge::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGauge::move() {
    this->uGUIBase::move();
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mIsPhotoMode) {
        return;
    }
    if (getInstNull() == nullptr) {
        return;
    }
    getInstNull()->setVisible(mVisibleState);
}

__attribute__((weak)) void uGUIGauge::addGauge(s32 memberIndex) {
    DDON_STUB("uGUIGauge::addGauge")
    /* stub */
}

void uGUIGauge::removeGauge(s32 memberIndex) {
    for (u32 gauge_id = 1; gauge_id <= 7u; gauge_id += 1u) {
        if (mTblGaugeInfo[gauge_id].mEnable) {
            if (mTblGaugeInfo[gauge_id].mMemberIndex == memberIndex) {
                mTblGaugeInfo[gauge_id].mEnable = false;
                mTblGaugeInfo[gauge_id].mMemberIndex = -1;
                return;
            }
        }
    }
}

__attribute__((weak)) void uGUIGauge::updateInit() {
    DDON_STUB("uGUIGauge::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIGauge::updateWait() {
    DDON_STUB("uGUIGauge::updateWait")
    /* stub */
}

void uGUIGauge::SetCurrentFrameRecursively(cGUIObject* object, f32 frame, bool changeFixFrame) {
    if (object != nullptr) {
        object->setCurrentFrame(frame, changeFixFrame);
        for (cGUIObject* v0_3 = object->mpChild;;) {
            if (v0_3 == nullptr) {
                break;
            } else {
                uGUIGauge::SetCurrentFrameRecursively(v0_3, frame, changeFixFrame);
                v0_3 = v0_3->mpNext;
            }
        }
    }
}

__attribute__((weak)) bool uGUIGauge::IsEndObjectAnimation(cGUIObject* object) {
    DDON_STUB("uGUIGauge::IsEndObjectAnimation")
    return {};
}

__attribute__((weak)) void uGUIGauge::updateHunterArrow(uHuman* human) {
    DDON_STUB("uGUIGauge::updateHunterArrow")
    /* stub */
}

void uGUIGauge::setupAura() {
    cGUIInstAnimation* inst_msg_job04 = static_cast<cGUIInstAnimation*>(getInstance(206u, false));
    if (inst_msg_job04 == nullptr) {
        return;
    }
    mpINST_msg_job04 = inst_msg_job04;
    mAuraBaseX = inst_msg_job04->mPosition.x;
    mAuraOffsetX = static_cast<float>(getVariableInitParamS32FromId(13u));
    cGUIInstAnimation* inst_msg_job04_copy = static_cast<cGUIInstAnimation*>(ManageDuplicate(static_cast<cGUIInstance*>(inst_msg_job04), inst_msg_job04->getParent()));
    if (inst_msg_job04_copy != nullptr) {
        mAuras.elems[0].mpINST_msg_job04 = inst_msg_job04_copy;
        mAuras.elems[0].mpOBJ_msg_job04_m_txt = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(inst_msg_job04_copy), 5u));
        mAuras.elems[0].mpOBJ_msg_job04_icon = static_cast<cGUIObjTexture*>(getObjectFromId(static_cast<cGUIInstance*>(inst_msg_job04_copy), 6u));
        inst_msg_job04_copy->setVisible(false);
        inst_msg_job04_copy->setExecute(false);
        mAuras.elems[0].mAuraType = AuraTypeInvalid;
        cGUIInstance* t0 = ManageDuplicate(static_cast<cGUIInstance*>(inst_msg_job04), inst_msg_job04->getParent());
        if (t0 != nullptr) {
            mAuras.elems[1].mpINST_msg_job04 = static_cast<cGUIInstAnimation*>(t0);
            mAuras.elems[1].mpOBJ_msg_job04_m_txt = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 5u));
            mAuras.elems[1].mpOBJ_msg_job04_icon = static_cast<cGUIObjTexture*>(getObjectFromId(t0, 6u));
            t0->setVisible(false);
            t0->setExecute(false);
        }
        mAuras.elems[1].mAuraType = AuraTypeInvalid;
        inst_msg_job04->setVisible(false);
        inst_msg_job04->setExecute(false);
    } else {
        mAuras.elems[0].mAuraType = AuraTypeInvalid;
        cGUIInstance* t0 = ManageDuplicate(static_cast<cGUIInstance*>(inst_msg_job04), inst_msg_job04->getParent());
        if (t0 != nullptr) {
            mAuras.elems[1].mpINST_msg_job04 = static_cast<cGUIInstAnimation*>(t0);
            mAuras.elems[1].mpOBJ_msg_job04_m_txt = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 5u));
            mAuras.elems[1].mpOBJ_msg_job04_icon = static_cast<cGUIObjTexture*>(getObjectFromId(t0, 6u));
            t0->setVisible(false);
            t0->setExecute(false);
        }
        mAuras.elems[1].mAuraType = AuraTypeInvalid;
        inst_msg_job04->setVisible(false);
        inst_msg_job04->setExecute(false);
    }
}

void uGUIGauge::initAura() {
    mAuras.elems[0].mAuraType = AuraTypeInvalid;
    if (mAuras.elems[0].mpINST_msg_job04 != nullptr) {
        mAuras.elems[0].mpINST_msg_job04->setSequenceId(1u);
        if (mAuras.elems[0].mpINST_msg_job04 != nullptr) {
            mAuras.elems[0].mpINST_msg_job04->setVisible(false);
            if (mAuras.elems[0].mpINST_msg_job04 != nullptr) {
                mAuras.elems[0].mpINST_msg_job04->setExecute(false);
            }
        }
    }
    mAuras.elems[1].mAuraType = AuraTypeInvalid;
    if (mAuras.elems[1].mpINST_msg_job04 != nullptr) {
        mAuras.elems[1].mpINST_msg_job04->setSequenceId(1u);
        if (mAuras.elems[1].mpINST_msg_job04 != nullptr) {
            mAuras.elems[1].mpINST_msg_job04->setVisible(false);
            if (mAuras.elems[1].mpINST_msg_job04 != nullptr) {
                mAuras.elems[1].mpINST_msg_job04->setExecute(false);
            }
        }
    }
    mActiveAuras.elems[5] = nullptr;
    mActiveAuras.elems[4] = nullptr;
    mActiveAuras.elems[3] = nullptr;
    mActiveAuras.elems[2] = nullptr;
    mActiveAuras.elems[1] = nullptr;
    mActiveAuras.elems[0] = nullptr;
}

__attribute__((weak)) void uGUIGauge::updateAura(uHuman* human) {
    DDON_STUB("uGUIGauge::updateAura")
    /* stub */
}

__attribute__((weak)) bool uGUIGauge::updateAlchemyMedal(uHuman* human) {
    DDON_STUB("uGUIGauge::updateAlchemyMedal")
    return {};
}

void uGUIGauge::initStockGauge(uGUIGauge::StockGauge& stockGauge, cGUIInstAnimation* instAnimation) {
    // Approximate from the ELF
    if (instAnimation != nullptr) {
        stockGauge.mpINST_fix_elelment_gauge = instAnimation;
        if (instAnimation->mpObjRoot != nullptr) {
            cGUIObject* t0 = instAnimation->mpObjRoot->getObjectFromId(42u);
            if ((stockGauge.mpOBJ_fix_elelment_gauge_Null_flash = static_cast<cGUIObjNull*>(t0)) == nullptr) {
                if (instAnimation->mpObjRoot != nullptr) {
                    cGUIObject* t1 = instAnimation->mpObjRoot->getObjectFromId(82u);
                    if ((stockGauge.mpOBJ_fix_elelment_gauge_mask_full = static_cast<cGUIObjPolygon*>(t1)) == nullptr) {
                        if (instAnimation->mpObjRoot != nullptr) {
                            cGUIObjChildAnimationRoot* const pl_gauge_base = static_cast<cGUIObjChildAnimationRoot*>(instAnimation->mpObjRoot->getObjectFromId(28u));
                            if (pl_gauge_base != nullptr) {
                                stockGauge.mpOBJ_fix_elelment_gauge_pl_gauge_base = pl_gauge_base;
                                if (pl_gauge_base->mpChildRoot != nullptr) {
                                    cGUIObject* t2 = pl_gauge_base->mpChildRoot->getObjectFromId(2u);
                                    cGUIObjRoot* t3 = pl_gauge_base->mpChildRoot;
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gauge = static_cast<cGUIObjNull*>(t2);
                                    if (t3 != nullptr) {
                                        cGUIObject* t4 = t3->getObjectFromId(28u);
                                        if ((stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = static_cast<cGUIObjNull*>(t4)) != nullptr) {
                                            t4->setVisible(false);
                                        }
                                        if (pl_gauge_base->mpChildRoot != nullptr) {
                                            cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                            cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                            if (t6 == nullptr) {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                            } else {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                            }
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                        if (pl_gauge_base->mpChildRoot != nullptr) {
                                            cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                            cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                            if (t6 == nullptr) {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                            } else {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                            }
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        }
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gauge = nullptr;
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                }
                            }
                        }
                    } else {
                        t1->setVisible(false);
                        if (instAnimation->mpObjRoot != nullptr) {
                            cGUIObjChildAnimationRoot* const pl_gauge_base = static_cast<cGUIObjChildAnimationRoot*>(instAnimation->mpObjRoot->getObjectFromId(28u));
                            if (pl_gauge_base != nullptr) {
                                stockGauge.mpOBJ_fix_elelment_gauge_pl_gauge_base = pl_gauge_base;
                                if (pl_gauge_base->mpChildRoot != nullptr) {
                                    cGUIObject* t2 = pl_gauge_base->mpChildRoot->getObjectFromId(2u);
                                    cGUIObjRoot* t3 = pl_gauge_base->mpChildRoot;
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gauge = static_cast<cGUIObjNull*>(t2);
                                    if (t3 == nullptr) {
                                        stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                        if (pl_gauge_base->mpChildRoot != nullptr) {
                                            cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                            cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                            if (t6 == nullptr) {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                            } else {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                            }
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        }
                                    } else {
                                        cGUIObject* t4 = t3->getObjectFromId(28u);
                                        if ((stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = static_cast<cGUIObjNull*>(t4)) != nullptr) {
                                            t4->setVisible(false);
                                        }
                                        if (pl_gauge_base->mpChildRoot != nullptr) {
                                            cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                            cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                            if (t6 == nullptr) {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                            } else {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                            }
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        }
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gauge = nullptr;
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    stockGauge.mpOBJ_fix_elelment_gauge_mask_full = nullptr;
                    if (instAnimation->mpObjRoot != nullptr) {
                        cGUIObjChildAnimationRoot* const pl_gauge_base = static_cast<cGUIObjChildAnimationRoot*>(instAnimation->mpObjRoot->getObjectFromId(28u));
                        if (pl_gauge_base != nullptr) {
                            stockGauge.mpOBJ_fix_elelment_gauge_pl_gauge_base = pl_gauge_base;
                            if (pl_gauge_base->mpChildRoot != nullptr) {
                                cGUIObject* t2 = pl_gauge_base->mpChildRoot->getObjectFromId(2u);
                                cGUIObjRoot* t3 = pl_gauge_base->mpChildRoot;
                                stockGauge.mpOBJ_pl_gauge_base_Null_gauge = static_cast<cGUIObjNull*>(t2);
                                if (t3 != nullptr) {
                                    cGUIObject* t4 = t3->getObjectFromId(28u);
                                    if ((stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = static_cast<cGUIObjNull*>(t4)) != nullptr) {
                                        t4->setVisible(false);
                                    }
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                }
                            } else {
                                stockGauge.mpOBJ_pl_gauge_base_Null_gauge = nullptr;
                                stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                if (pl_gauge_base->mpChildRoot != nullptr) {
                                    cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                    cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                    if (t6 == nullptr) {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                    stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                }
                            }
                        }
                    }
                }
            } else {
                t0->setVisible(false);
                if (instAnimation->mpObjRoot != nullptr) {
                    cGUIObject* t1 = instAnimation->mpObjRoot->getObjectFromId(82u);
                    if ((stockGauge.mpOBJ_fix_elelment_gauge_mask_full = static_cast<cGUIObjPolygon*>(t1)) == nullptr) {
                        if (instAnimation->mpObjRoot != nullptr) {
                            cGUIObjChildAnimationRoot* const pl_gauge_base = static_cast<cGUIObjChildAnimationRoot*>(instAnimation->mpObjRoot->getObjectFromId(28u));
                            if (pl_gauge_base != nullptr) {
                                stockGauge.mpOBJ_fix_elelment_gauge_pl_gauge_base = pl_gauge_base;
                                if (pl_gauge_base->mpChildRoot != nullptr) {
                                    cGUIObject* t2 = pl_gauge_base->mpChildRoot->getObjectFromId(2u);
                                    cGUIObjRoot* t3 = pl_gauge_base->mpChildRoot;
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gauge = static_cast<cGUIObjNull*>(t2);
                                    if (t3 == nullptr) {
                                        stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                        if (pl_gauge_base->mpChildRoot != nullptr) {
                                            cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                            cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                            if (t6 == nullptr) {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                            } else {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                            }
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        }
                                    } else {
                                        cGUIObject* t4 = t3->getObjectFromId(28u);
                                        if ((stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = static_cast<cGUIObjNull*>(t4)) != nullptr) {
                                            t4->setVisible(false);
                                        }
                                        if (pl_gauge_base->mpChildRoot != nullptr) {
                                            cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                            cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                            if (t6 == nullptr) {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                            } else {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                            }
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        }
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gauge = nullptr;
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                }
                            }
                        }
                    } else {
                        t1->setVisible(false);
                        if (instAnimation->mpObjRoot != nullptr) {
                            cGUIObjChildAnimationRoot* const pl_gauge_base = static_cast<cGUIObjChildAnimationRoot*>(instAnimation->mpObjRoot->getObjectFromId(28u));
                            if (pl_gauge_base != nullptr) {
                                stockGauge.mpOBJ_fix_elelment_gauge_pl_gauge_base = pl_gauge_base;
                                if (pl_gauge_base->mpChildRoot == nullptr) {
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gauge = nullptr;
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                } else {
                                    cGUIObject* t2 = pl_gauge_base->mpChildRoot->getObjectFromId(2u);
                                    cGUIObjRoot* t3 = pl_gauge_base->mpChildRoot;
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gauge = static_cast<cGUIObjNull*>(t2);
                                    if (t3 == nullptr) {
                                        stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                        if (pl_gauge_base->mpChildRoot != nullptr) {
                                            cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                            cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                            if (t6 == nullptr) {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                            } else {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                            }
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        }
                                    } else {
                                        cGUIObject* t4 = t3->getObjectFromId(28u);
                                        if ((stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = static_cast<cGUIObjNull*>(t4)) != nullptr) {
                                            t4->setVisible(false);
                                        }
                                        if (pl_gauge_base->mpChildRoot != nullptr) {
                                            cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                            cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                            if (t6 == nullptr) {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                            } else {
                                                stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                            }
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    stockGauge.mpOBJ_fix_elelment_gauge_mask_full = nullptr;
                    if (instAnimation->mpObjRoot != nullptr) {
                        cGUIObjChildAnimationRoot* const pl_gauge_base = static_cast<cGUIObjChildAnimationRoot*>(instAnimation->mpObjRoot->getObjectFromId(28u));
                        if (pl_gauge_base != nullptr) {
                            stockGauge.mpOBJ_fix_elelment_gauge_pl_gauge_base = pl_gauge_base;
                            if (pl_gauge_base->mpChildRoot != nullptr) {
                                cGUIObject* t2 = pl_gauge_base->mpChildRoot->getObjectFromId(2u);
                                cGUIObjRoot* t3 = pl_gauge_base->mpChildRoot;
                                stockGauge.mpOBJ_pl_gauge_base_Null_gauge = static_cast<cGUIObjNull*>(t2);
                                if (t3 != nullptr) {
                                    cGUIObject* t4 = t3->getObjectFromId(28u);
                                    if ((stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = static_cast<cGUIObjNull*>(t4)) != nullptr) {
                                        t4->setVisible(false);
                                    }
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                }
                            } else {
                                stockGauge.mpOBJ_pl_gauge_base_Null_gauge = nullptr;
                                stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                if (pl_gauge_base->mpChildRoot != nullptr) {
                                    cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                    cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                    if (t6 == nullptr) {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                    stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            stockGauge.mpOBJ_fix_elelment_gauge_Null_flash = nullptr;
            if (instAnimation->mpObjRoot != nullptr) {
                cGUIObject* t1 = instAnimation->mpObjRoot->getObjectFromId(82u);
                if ((stockGauge.mpOBJ_fix_elelment_gauge_mask_full = static_cast<cGUIObjPolygon*>(t1)) == nullptr) {
                    if (instAnimation->mpObjRoot != nullptr) {
                        cGUIObjChildAnimationRoot* const pl_gauge_base = static_cast<cGUIObjChildAnimationRoot*>(instAnimation->mpObjRoot->getObjectFromId(28u));
                        if (pl_gauge_base != nullptr) {
                            stockGauge.mpOBJ_fix_elelment_gauge_pl_gauge_base = pl_gauge_base;
                            if (pl_gauge_base->mpChildRoot != nullptr) {
                                cGUIObject* t2 = pl_gauge_base->mpChildRoot->getObjectFromId(2u);
                                cGUIObjRoot* t3 = pl_gauge_base->mpChildRoot;
                                stockGauge.mpOBJ_pl_gauge_base_Null_gauge = static_cast<cGUIObjNull*>(t2);
                                if (t3 != nullptr) {
                                    cGUIObject* t4 = t3->getObjectFromId(28u);
                                    if ((stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = static_cast<cGUIObjNull*>(t4)) != nullptr) {
                                        t4->setVisible(false);
                                    }
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                }
                            } else {
                                stockGauge.mpOBJ_pl_gauge_base_Null_gauge = nullptr;
                                stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                if (pl_gauge_base->mpChildRoot != nullptr) {
                                    cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                    cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                    if (t6 == nullptr) {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                    stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                }
                            }
                        }
                    }
                } else {
                    t1->setVisible(false);
                    if (instAnimation->mpObjRoot != nullptr) {
                        cGUIObjChildAnimationRoot* const pl_gauge_base = static_cast<cGUIObjChildAnimationRoot*>(instAnimation->mpObjRoot->getObjectFromId(28u));
                        if (pl_gauge_base != nullptr) {
                            stockGauge.mpOBJ_fix_elelment_gauge_pl_gauge_base = pl_gauge_base;
                            if (pl_gauge_base->mpChildRoot != nullptr) {
                                cGUIObject* t2 = pl_gauge_base->mpChildRoot->getObjectFromId(2u);
                                cGUIObjRoot* t3 = pl_gauge_base->mpChildRoot;
                                stockGauge.mpOBJ_pl_gauge_base_Null_gauge = static_cast<cGUIObjNull*>(t2);
                                if (t3 != nullptr) {
                                    cGUIObject* t4 = t3->getObjectFromId(28u);
                                    if ((stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = static_cast<cGUIObjNull*>(t4)) != nullptr) {
                                        t4->setVisible(false);
                                    }
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                    if (pl_gauge_base->mpChildRoot != nullptr) {
                                        cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                        cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                        if (t6 == nullptr) {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                        } else {
                                            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                        }
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    }
                                }
                            } else {
                                stockGauge.mpOBJ_pl_gauge_base_Null_gauge = nullptr;
                                stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                if (pl_gauge_base->mpChildRoot != nullptr) {
                                    cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                    cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                    if (t6 == nullptr) {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                    stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                }
                            }
                        }
                    }
                }
            } else {
                stockGauge.mpOBJ_fix_elelment_gauge_mask_full = nullptr;
                if (instAnimation->mpObjRoot != nullptr) {
                    cGUIObjChildAnimationRoot* const pl_gauge_base = static_cast<cGUIObjChildAnimationRoot*>(instAnimation->mpObjRoot->getObjectFromId(28u));
                    if (pl_gauge_base != nullptr) {
                        stockGauge.mpOBJ_fix_elelment_gauge_pl_gauge_base = pl_gauge_base;
                        if (pl_gauge_base->mpChildRoot != nullptr) {
                            cGUIObject* t2 = pl_gauge_base->mpChildRoot->getObjectFromId(2u);
                            cGUIObjRoot* t3 = pl_gauge_base->mpChildRoot;
                            stockGauge.mpOBJ_pl_gauge_base_Null_gauge = static_cast<cGUIObjNull*>(t2);
                            if (t3 != nullptr) {
                                cGUIObject* t4 = t3->getObjectFromId(28u);
                                if ((stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = static_cast<cGUIObjNull*>(t4)) != nullptr) {
                                    t4->setVisible(false);
                                }
                                if (pl_gauge_base->mpChildRoot != nullptr) {
                                    cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                    cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                    if (t6 == nullptr) {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                    stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                }
                            } else {
                                stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                                if (pl_gauge_base->mpChildRoot != nullptr) {
                                    cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                    cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                    if (t6 == nullptr) {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                    } else {
                                        stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                    }
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                    stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                }
                            }
                        } else {
                            stockGauge.mpOBJ_pl_gauge_base_Null_gauge = nullptr;
                            stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = nullptr;
                            if (pl_gauge_base->mpChildRoot != nullptr) {
                                cGUIObject* t5 = pl_gauge_base->mpChildRoot->getObjectFromId(31u);
                                cGUIObjRoot* t6 = pl_gauge_base->mpChildRoot;
                                stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(t5);
                                if (t6 == nullptr) {
                                    stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                                } else {
                                    stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(t6->getObjectFromId(30u));
                                }
                            } else {
                                stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = nullptr;
                                stockGauge.mpOBJ_pl_gauge_base_gather_light = nullptr;
                            }
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIGauge::updateStockGauge(uHuman* human) {
    DDON_STUB("uGUIGauge::updateStockGauge")
    /* stub */
}

void uGUIGauge::updateSorcerer(uHuman* human) {
    if (human == nullptr) {
        return;
    }
    const nHuman::JOB_ENUM job_enum = human->getJob();
    if (job_enum == nHuman::JOB_ID_06) {
        cpJob06* const job = human->mpJob06;
        if (job != nullptr && job->isExistIceBarrett()) {
            MtStringEx<32> tmp;
            tmp.format("%u", job->getIceRemainingBullets());
            cGUIUtility::setMessage(mpOBJ_msg_fix_gauge_m_num06, tmp);
            if (mpOBJ_msg_fix_gauge_m_skill != nullptr && mpOBJ_msg_fix_gauge_m_skill->getMessageWidth() <= 0.0f) {
                cAcquirement::cCustomSkillData* custom_skill_data = static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(6);
                if (custom_skill_data != nullptr) {
                    const MT_CTSTR job06_cs13_name = static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(6, 13);
                    cGUIUtility::setMessage(mpOBJ_msg_fix_gauge_m_skill, job06_cs13_name);
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIGauge::updateName(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, const cContextInstHm& contextInstHm, bool isMyPlayer, bool isPawn) {
    DDON_STUB("uGUIGauge::updateName")
    /* stub */
}

void uGUIGauge::updateHp(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, const cContextInstHm& contextInstHm, f32 hpMaxRate, u8 jobId, bool isFlowChange) {
    cGUIUtility::setVisible(gaugePtr.mpHpWhiteObj, true);
    cGUIUtility::setVisible(gaugePtr.mpHpValueObj, true);
    const HP_DATATYPE hp = cContextInterface::getHp(&contextInstHm, nullptr, 0);
    const HP_DATATYPE hp_latest = gaugeInfo.mHpLatest;
    const HP_DATATYPE hp_max = static_cast<HP_DATATYPE>(cContextInterface::getHpMax(&contextInstHm, nullptr, 0) / hpMaxRate);
    const HP_DATATYPE hp_max_latest = gaugeInfo.mHpMaxLatest;
    const HP_DATATYPE hp_white = cContextInterface::getHpWhite(&contextInstHm, nullptr);
    const HP_DATATYPE hp_white_latest = gaugeInfo.mHpWhiteLatest;
    if (hp_max > 0.0f && (jobId != gaugeInfo.mJobLatest || hp != hp_latest || hp_max != hp_max_latest || hp_white != hp_white_latest || isFlowChange)) {
        cGUIObjMessage* const obj_msg_hp_value = gaugePtr.mpHpValueObj;
        if (obj_msg_hp_value != nullptr) {
            MtStringEx<128> value_str;
            value_str.format("%llu", hp);
            obj_msg_hp_value->setMessage(value_str.ptr(), value_str.length());
        }
        const f32 hp_rate = static_cast<f32>(static_cast<f64>(hp) / static_cast<f64>(hp_max));
        if (hp_rate * 100.0f > 30.0f) {
            cGUIUtility::setVisible(gaugePtr.mpHpObj, true);
            cGUIUtility::setVisible(gaugePtr.mpHpDyingObj, false);
            setStatusGauge(gaugePtr.mpHpObj, nullptr, hp_rate, 1.0f, true);
        } else {
            cGUIUtility::setVisible(gaugePtr.mpHpObj, false);
            cGUIUtility::setVisible(gaugePtr.mpHpDyingObj, true);
            setStatusGauge(gaugePtr.mpHpDyingObj, nullptr, hp_rate, 1.0f, true);
        }
        const f32 hp_white_rate = static_cast<f32>(static_cast<f64>(hp_white) / static_cast<f64>(hp_max));
        setStatusGauge(gaugePtr.mpHpWhiteObj, nullptr, hp_white_rate, 1.0f, true);
        if (jobId != gaugeInfo.mJobLatest) {
            gaugeInfo.mHpLatest = gaugeInfo.mHpWhiteLatest = gaugeInfo.mHpMaxLatest = 0xffffffffffffffff;
        } else {
            gaugeInfo.mHpLatest = hp;
            gaugeInfo.mHpMaxLatest = hp_max;
            gaugeInfo.mHpWhiteLatest = hp_white;
        }
    }
    cGUIUtility::SetCurseGaugeObj(gaugePtr.mpHpCurseObj, hpMaxRate);
}

__attribute__((weak)) void uGUIGauge::updateReviveNum(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, const cContextInstHm& contextInstHm, bool isMyPlayer, bool isPawn) {
    DDON_STUB("uGUIGauge::updateReviveNum")
    /* stub */
}

__attribute__((weak)) void uGUIGauge::updateAbilityLine(const cContextInstHm& contextInstHm, const cContextPlayerInfo& contextPlayerInfo, f32 hpMaxRate, bool isMyPlayer, bool isDead) {
    DDON_STUB("uGUIGauge::updateAbilityLine")
    /* stub */
}

bool uGUIGauge::updateLostTimer(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, const cContextInstHm& contextInstHm) {
    bool is_down = false;
    const u32 state_live = cContextInterface::getStateLive(&contextInstHm, nullptr);
    if (state_live == cState::STATE_INJURED) {
        f32 rate = 0.0f;
        const sGUIExt::cLifeGaugeWork* const life_gauge_work =
            static_cast<sGUIExt*>(sGUI::getInstance())->refLifeGaugeWork(gaugeInfo.mMemberIndex);
        if (life_gauge_work) {
            rate = life_gauge_work->getLostTimerRate();
        }
        if (gaugePtr.mpTimerObj) {
            u16 t1;
            // workaround
            memcpy(&t1, reinterpret_cast<const u8*>(gaugePtr.mpTimerObj) + 0x5c, sizeof t1);
            const f32 gauge_frame_count = t1;
            const f32 frame = (1.0f - rate) * gauge_frame_count;
            gaugePtr.mpTimerObj->setCurrentFrame(frame, true);
        }
        gaugeInfo.mLostTimerRateLatest = rate;
        is_down = true;
    } else {
        if (state_live != gaugeInfo.mStateLiveLatest && gaugePtr.mpTimerObj) {
            u16 t2;
            // workaround
            memcpy(&t2, reinterpret_cast<const u8*>(gaugePtr.mpTimerObj) + 0x5c, sizeof t2);
            const f32 gauge_frame_count = t2;
            gaugePtr.mpTimerObj->setCurrentFrame(gauge_frame_count, true);
        }
        gaugeInfo.mLostTimerRateLatest = -1.0f;
    }
    if (gaugePtr.mpTimerObj) {
        gaugePtr.mpTimerObj->setVisible(is_down);
    }
    gaugeInfo.mStateLiveLatest = state_live;
    return is_down;
}

void uGUIGauge::updateRescueGauge(uGUIGauge::GaugePtr& gaugePtr, const cContextInstHm& contextInstHm) {
    cGUIObjChildAnimationRoot* const gauge_rescue_obj = gaugePtr.mpRescueObj;
    if (gauge_rescue_obj == nullptr) {
        return;
    }
    uHuman* const human = sPlayerManager::getInstance()->getPlayer(&contextInstHm);
    if (human != nullptr) {
        if (human->isEnable()) {
            cpStateManager* const state_live = human->getStateLivePtr();
            if (state_live != nullptr) {
                if (state_live->getStateNo() == 513) {
                    cStateLiveInjured* const state_injured = static_cast<cStateLiveInjured*>(state_live->mpCurrentState);
                    if (state_injured != nullptr) {
                        const f32 max_time = state_injured->getMaxResPawnTime();
                        if (max_time > 0.0f) {
                            if (((max_time - state_injured->getNowResPawnTime()) / max_time) > 0.0f) {
                                gauge_rescue_obj->setCurrentFrame(((max_time - state_injured->getNowResPawnTime()) / max_time) * static_cast<float>(gauge_rescue_obj->mFrameCount), true);
                                gauge_rescue_obj->setVisible(true);
                            } else {
                                gauge_rescue_obj->setVisible(false);
                            }
                        } else {
                            gauge_rescue_obj->setVisible(false);
                        }
                    } else {
                        gauge_rescue_obj->setVisible(false);
                    }
                } else {
                    gauge_rescue_obj->setVisible(false);
                }
            } else {
                gauge_rescue_obj->setVisible(false);
            }
        } else {
            gauge_rescue_obj->setVisible(false);
        }
    } else {
        gauge_rescue_obj->setVisible(false);
    }
}

void uGUIGauge::updateState(uGUIGauge::GaugePtr& gaugePtr, const cContextInstHm& contextInstHm, bool isDead) {
    MT_CTSTR state_str = nullptr;
    if (cContextInterface::isSessionLost(&contextInstHm)) {
        state_str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 0x21u);
    } else if (!isDead) {
        if (cGUIUtility::IsPartyEntry(&contextInstHm)) {
            state_str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 7u);
        } else {
            const u8 online_status = cContextInterface::getOnlineStatus(&contextInstHm);
            if (online_status < sizeof(OnlineStatusStringIds) / sizeof(*OnlineStatusStringIds)) {
                const s32 online_status_string_id = OnlineStatusStringIds[online_status];
                if (online_status_string_id != -1) {
                    state_str = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
                        static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), online_status_string_id);
                }
            }
        }
    }
    
    const bool is_state_visible = state_str != nullptr;
    if (cGUIObjMessage* const t1 = gaugePtr.mpOBJ_msg_state_m_state) {
        if (is_state_visible) {
            t1->setMessage(state_str, strlen(state_str));
        } else {
            // workaround
            void (**t2)(cGUIObjMessage*);
            memcpy(&t2, t1, sizeof(t2));
            t2[25](t1);
        }
    }
    if (gaugePtr.mpINST_msg_state) {
        gaugePtr.mpINST_msg_state->setVisible(is_state_visible);
    }
    if (gaugePtr.mpINST_msg_state) {
        gaugePtr.mpINST_msg_state->setExecute(is_state_visible);
    }
    if (gaugePtr.mpHpValueObj) {
        gaugePtr.mpHpValueObj->setVisible(!is_state_visible);
    }
}

__attribute__((weak)) void uGUIGauge::updateJob(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, u8 jobId, u32 seqId) {
    DDON_STUB("uGUIGauge::updateJob")
    /* stub */
}

inline uGUIGauge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGauge::MyDTI uGUIGauge::DTI("uGUIGauge", &::uGUIBase::DTI, 7072ul, 0u, 0u);

MtObject* uGUIGauge::MyDTI::newInstance() const {
    return new (16u) uGUIGauge;
}

const MtDTI& uGUIGauge::cGaugeInfo::getDTI() const {
    return uGUIGauge::cGaugeInfo::DTI;
}

void uGUIGauge::cGaugeInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnable", &mEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpdate", &mUpdate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpdateEnd", &mUpdateEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMemberIndex", &mMemberIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLvLatest", &mLvLatest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJobLatest", &mJobLatest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHpLatest", &mHpLatest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHpMaxLatest", &mHpMaxLatest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStLatest", &mStLatest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStMaxLatest", &mStMaxLatest, 0u, 0u);
}

inline uGUIGauge::cGaugeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGauge::cGaugeInfo::MyDTI uGUIGauge::cGaugeInfo::DTI("uGUIGauge::cGaugeInfo", &::MtObject::DTI, 200ul, 0u, 0u);

MtObject* uGUIGauge::cGaugeInfo::MyDTI::newInstance() const {
    return new (16u) cGaugeInfo;
}

u32 uGUIGauge::IOcdIcon::getOcdIconParamNum() const {
    return 3;
}

nGUIExt::OCD_ICON_CATEGORY uGUIGauge::IOcdIcon::getOcdIconCategory(u32 paramIndex) const {
    static const nGUIExt::OCD_ICON_CATEGORY categorys[3] = {
        static_cast<const nGUIExt::OCD_ICON_CATEGORY>(2),
        static_cast<const nGUIExt::OCD_ICON_CATEGORY>(0),
        static_cast<const nGUIExt::OCD_ICON_CATEGORY>(1),
    };
    if (paramIndex <= 2u) {
        return categorys[paramIndex];
    } else {
        return nGUIExt::OCD_ICON_CATEGORY_NUM;
    }
}

nGUIExt::OcdIconParam& uGUIGauge::IOcdIcon::refOcdIconParam(u32 paramIndex) {
    return mGaugeInfo.mStatusInfos[paramIndex].mParam;
}

bool uGUIGauge::IOcdIcon::isOcdActive(u32 ocdId) const {
    return cContextInterface::isOcdActive(&mContextInstHm, nullptr, ocdId);
}

bool uGUIGauge::IOcdIcon::isOcdAccumulating(u32 ocdId) const {
    return false;
}

__attribute__((weak)) void uGUIGauge::IOcdIcon::setOcdIcon(u32 iconIndex, u32 ocdId, nGUIExt::OCD_ICON_ANIM iconAnim, f32 animFrame) {
    DDON_STUB("uGUIGauge::IOcdIcon::setOcdIcon")
    /* stub */
}

