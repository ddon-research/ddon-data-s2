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

using u32 = unsigned int;
namespace nGUIActionPalette { u32 getMsgIdxNormalSkill(uHuman* pPlayer, u32 uMsgIdx); }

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

static bool IsUseAuraNormalHeal(cpJob04& job04);
static bool IsUseAuraNormalSaint(cpJob04& job04);
static bool IsUseAuraCustomAttack(cpJob04& job04);
static bool IsUseAuraCustomDefence(cpJob04& job04);
static bool IsUseAuraCustomIron(cpJob04& job04);
static bool IsUseAuraCustomSolace(cpJob04& job04);

inline uGUIGauge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGauge::MyDTI uGUIGauge::DTI("uGUIGauge", &::uGUIBase::DTI, 7072ul, 0u, 0u);

inline uGUIGauge::cGaugeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGauge::cGaugeInfo::MyDTI uGUIGauge::cGaugeInfo::DTI("uGUIGauge::cGaugeInfo", &::MtObject::DTI, 200ul, 0u, 0u);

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

MtObject* uGUIGauge::MyDTI::newInstance() const {
    return new (16u) uGUIGauge;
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

void uGUIGauge::initStockGauge(uGUIGauge::StockGauge& stockGauge, cGUIInstAnimation* instAnimation) {
    if (instAnimation != nullptr) {
        stockGauge.mpINST_fix_elelment_gauge = instAnimation;
        stockGauge.mpOBJ_fix_elelment_gauge_Null_flash = static_cast<cGUIObjNull*>(instAnimation->getObjectFromId(42));
        cGUIUtility::setVisible(stockGauge.mpOBJ_fix_elelment_gauge_Null_flash, false);
        stockGauge.mpOBJ_fix_elelment_gauge_mask_full = static_cast<cGUIObjPolygon*>(instAnimation->getObjectFromId(82));
        cGUIUtility::setVisible(stockGauge.mpOBJ_fix_elelment_gauge_mask_full, false);
        cGUIObjChildAnimationRoot* const pl_gauge_base = static_cast<cGUIObjChildAnimationRoot*>(instAnimation->getObjectFromId(28));
        if (pl_gauge_base != nullptr) {
            stockGauge.mpOBJ_fix_elelment_gauge_pl_gauge_base = pl_gauge_base;
            stockGauge.mpOBJ_pl_gauge_base_Null_gauge = static_cast<cGUIObjNull*>(pl_gauge_base->getChildAnimationObjectFromId(2));
            stockGauge.mpOBJ_pl_gauge_base_Null_gather_light = static_cast<cGUIObjNull*>(pl_gauge_base->getChildAnimationObjectFromId(28));
            cGUIUtility::setVisible(stockGauge.mpOBJ_pl_gauge_base_Null_gather_light, false);
            stockGauge.mpOBJ_pl_gauge_base_ColorAdjust = static_cast<cGUIObjColorAdjust*>(pl_gauge_base->getChildAnimationObjectFromId(31));
            stockGauge.mpOBJ_pl_gauge_base_gather_light = static_cast<cGUIObjTexture*>(pl_gauge_base->getChildAnimationObjectFromId(30));
        }
    }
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

void uGUIGauge::updateInit() {
    for (u32 gauge_id = 0; gauge_id < 8; gauge_id++) {
        initMemberGauge(gauge_id);
    }
    const s32 self_index = sGame::getInstance()->getSelfMemberIndex();
    setGauge(0, self_index);
    u32 gauge_index_base = 1;
    for (u32 i = 0; i < 8; i++) {
        const cContextInstHm* const context = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (context == nullptr) {
            continue;
        }
        const s32 member_index = cContextInterface::getMemberIndex(context);
        if (member_index == self_index) {
            gauge_index_base--;
            continue;
        }
        if (i + gauge_index_base < 8) {
            setGauge(i + gauge_index_base, member_index);
        }
    }
    setNextFunc<uGUIGauge>(&uGUIGauge::updateWait);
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

__attribute__((weak)) void uGUIGauge::updateWait() {
    DDON_STUB("uGUIGauge::updateWait")
    /* stub */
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

__attribute__((weak)) void uGUIGauge::updateHunterArrow(uHuman* human) {
    DDON_STUB("uGUIGauge::updateHunterArrow")
    /* stub */
}

void uGUIGauge::updateAura(uHuman* human) {
    if (human == nullptr) {
        return;
    }
    const nHuman::JOB_ENUM job_enum = human->getJob();
    if (job_enum != nHuman::JOB_ID_04) {
        return;
    }
    cpJob04 *const job = human->mpJob04;
    if (job == nullptr) {
        return;
    }
    for (u32 i = 0; i < AuraGroupNum; i++) {
        Aura& aura = mAuras[i];
        const AuraType aura_type = aura.mAuraType;
        if (aura_type == AuraTypeInvalid) {
            continue;
        }
        cGUIInstAnimation *const inst_msg_job04 = aura.mpINST_msg_job04;
        if (inst_msg_job04 == nullptr) {
            continue;
        }
        const u32 seq_id = inst_msg_job04->getSequenceId();
        if (seq_id == 3 && isEndAnimation(inst_msg_job04)) {
            mActiveAuras[aura_type] = nullptr;
            aura.mAuraType = AuraTypeInvalid;
            inst_msg_job04->setVisible(false);
            inst_msg_job04->setExecute(false);
        }
    }
    for (s32 aura_type = 0; aura_type < AuraTypeNum; aura_type++) {
        const AuraParam& aura_param = AuraParams[aura_type];
        Aura* aura = mActiveAuras[aura_type];
        const IsUseAuraFunc is_use_aura_func = aura_param.mIsUseAuraFunc;
        if (is_use_aura_func != nullptr && is_use_aura_func(*job)) {
            if (aura == nullptr) {
                const AuraGroup aura_group = aura_param.mGroup;
                aura = getUnusedAura(aura_group);
                if (aura != nullptr) {
                    aura->mAuraType = static_cast<AuraType>(aura_type);
                    MT_CTSTR skill_name = nullptr;
                    if (aura_group == AuraGroup_Normal) {
                        const u32 msg_index = ::nGUIActionPalette::getMsgIdxNormalSkill(human, aura_param.mId);
                        skill_name = static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillNameFromMsgIndex(4, msg_index);
                    } else if (aura_group == AuraGroup_Custom) {
                        skill_name = static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(4, aura_param.mId);
                    }
                    cGUIUtility::setMessage(aura->mpOBJ_msg_job04_m_txt, skill_name);
                    cGUIInstAnimation *const inst_msg_job04 = aura->mpINST_msg_job04;
                    if (inst_msg_job04 != nullptr) {
                        inst_msg_job04->setVisible(true);
                        inst_msg_job04->setExecute(true);
                        inst_msg_job04->setSequenceId(2);
                        inst_msg_job04->gotoAndPlay(0.0f, false);
                    }
                    mActiveAuras[aura_type] = aura;
                }
            }
        } else if (aura != nullptr) {
            cGUIInstAnimation *const inst_msg_job04 = aura->mpINST_msg_job04;
            if (inst_msg_job04 != nullptr) {
                const u32 seq_id = inst_msg_job04->getSequenceId();
                if (seq_id == 2 && isEndAnimation(inst_msg_job04)) {
                    inst_msg_job04->setSequenceId(3);
                    inst_msg_job04->gotoAndPlay(0.0f, false);
                }
            }
        }
    }
    s32 aura_index = 0;
    for (s32 aura_type = 0; aura_type < AuraTypeNum; aura_type++) {
        Aura *const aura = mActiveAuras[aura_type];
        if (aura != nullptr) {
            const AuraParam& aura_param = AuraParams[aura_type];
            cGUIUtility::setCurrentFrame(aura->mpOBJ_msg_job04_icon, static_cast<f32>(aura_param.mIconFrame), true);
            const f32 pos_x = static_cast<f32>(aura_index) * mAuraOffsetX + mAuraBaseX;
            cGUIUtility::setPosX(aura->mpINST_msg_job04, pos_x);
            aura_index++;
        }
    }
}

bool uGUIGauge::updateAlchemyMedal(uHuman* human) {
    bool is_visible = false;
    if (human != nullptr) {
        const nHuman::JOB_ENUM job_enum = human->getJob();
        if (job_enum == nHuman::JOB_ID_09) {
            cpJob09* const job = human->mpJob09;
            if (job != nullptr) {
                MtStringEx<16> str_num(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 26));
                const char* medal_name = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 34);
                u32 frame = 2;
                const u32 medal_equip_index = job->getMedalIndex();
                if (medal_equip_index > 0 && medal_equip_index <= 2) {
                    str_num = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 41);
                    medal_name = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 6);
                    cpJob09::stMedalItemInfo medal_item_info;
                    if (job->getMedalEquipItemInfo(medal_item_info, medal_equip_index)) {
                        str_num.format("%u", medal_item_info.disp_num);
                        medal_name = medal_item_info.param->getItemName();
                        frame = medal_item_info.joutai_icon_frame;
                    }
                }
                setObjectMessage(mpOBJ_msg_fix_gauge_m_num05, str_num, 0, false);
                setObjectMessage(mpOBJ_msg_fix_gauge_m_ctgry00, medal_name, 0, false);
                cGUIUtility::setCurrentFrame(mpOBJ_msg_fix_gauge_f_joutai_icon, frame, true);
                is_visible = true;
            }
        }
    }
    return is_visible;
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

void uGUIGauge::updateName(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, const cContextInstHm& contextInstHm, bool isMyPlayer, bool isPawn) {
    nGUIExt::NAME_TYPE name_type = nGUIExt::NAME_TYPE_FULL_FULL;
    if (!isMyPlayer) {
        cCharacterData* const character_data = sGame::getInstance()->getCharData();
        const cCharacterData::stOptionData& option_data = character_data->getOptionData();
        const cCharacterData::stOptionData::stNameDisp& name_disp_party = option_data.mHeaderNameDispParty;
        name_type = cGUIUtility::ConvertNameDispToNameType(name_disp_party.mType, false);
    }
    const CHAR_NAME& name = cContextInterface::getName(&contextInstHm);
    CHAR_NAME& name_latest = gaugeInfo.mName;
    if (strcmp(name.getFirstName(), name_latest.getFirstName()) != 0 ||
        strcmp(name.getLastName(), name_latest.getLastName()) != 0 ||
        gaugeInfo.mNameType != name_type) {
        MtString disp_name;
        if (isMyPlayer) {
            cGUIUtility::makeCharName(disp_name, name_type, name.getFirstName(), name.getLastName(), nullptr);
        } else if (isPawn) {
            disp_name = name.getFirstName();
        } else {
            cGUIUtility::TruncateCharName(disp_name, name_type, name.getFirstName(), name.getLastName(), nullptr);
        }
        cGUIObjMessage* const obj_message = gaugePtr.mpNameObj;
        if (obj_message != nullptr) {
            obj_message->setVisible(true);
            obj_message->setMessage(disp_name, disp_name.length());
        }
        name_latest.setName(name);
        gaugeInfo.mNameType = name_type;
    }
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

void uGUIGauge::updateReviveNum(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, const cContextInstHm& contextInstHm, bool isMyPlayer, bool isPawn) {
    if (!isPawn) {
        const u32 revive_num = cContextInterface::getReviveStock(&contextInstHm);
        cGUIUtility::setCurrentFrame(gaugePtr.mpReviveNumObj, static_cast<f32>(revive_num), true);
        const u32 revive_num_latest = gaugeInfo.mReviveNumLatest;
        if (revive_num != revive_num_latest) {
            gaugeInfo.mReviveNumLatest = revive_num;
            if (gaugeInfo.mUpdateEnd) {
                u32 num_begin;
                u32 num_end;
                u32 seq_id;
                if (revive_num > revive_num_latest) {
                    seq_id = 1000021;
                    if (isMyPlayer) {
                        static const u32 increase_seq_ids[3] = {1000007, 1000023, 1000024};
                        if (revive_num_latest < 3) {
                            const u32 increase_seq_id = increase_seq_ids[revive_num_latest];
                            cGUIInstAnimation* const inst_lost_flash = gaugePtr.mpLostFlashInst[0];
                            if (inst_lost_flash != nullptr) {
                                inst_lost_flash->setVisible(true);
                                inst_lost_flash->setExecute(true);
                                inst_lost_flash->setSequenceId(increase_seq_id);
                                inst_lost_flash->gotoAndPlay(0.0f, false);
                            }
                            cGUIInstAnimation* const inst_revival_flash = mpINST_revival_flash;
                            if (inst_revival_flash != nullptr) {
                                inst_revival_flash->setVisible(true);
                                inst_revival_flash->setExecute(true);
                                inst_revival_flash->setSequenceId(increase_seq_id);
                                inst_revival_flash->gotoAndPlay(0.0f, false);
                            }
                        }
                    } else {
                        num_begin = revive_num_latest;
                        num_end = revive_num;
                    }
                } else {
                    seq_id = isMyPlayer ? 1 : 1000020;
                    num_begin = revive_num;
                    num_end = revive_num_latest;
                }
                if (!(revive_num > revive_num_latest && isMyPlayer)) {
                    for (u32 j = num_begin; j < num_end && j < 3; ++j) {
                        cGUIInstAnimation* const lost_flash_inst = gaugePtr.mpLostFlashInst[j];
                        if (lost_flash_inst != nullptr) {
                            lost_flash_inst->setVisible(true);
                            lost_flash_inst->setExecute(true);
                            lost_flash_inst->setSequenceId(seq_id);
                            lost_flash_inst->gotoAndPlay(0.0f, false);
                        }
                    }
                }
            }
        }
    }
    cGUIUtility::setVisible(gaugePtr.mpReviveNumNullObj, !isPawn);
    const s32 null_f_pawn_frame = isPawn;
    cGUIUtility::setCurrentFrame(gaugePtr.mpOBJ_msg_fix_gaugesml_Null_f_pawn, static_cast<f32>(null_f_pawn_frame), true);
}

__attribute__((weak)) void uGUIGauge::updateAbilityLine(const cContextInstHm& contextInstHm, const cContextPlayerInfo& contextPlayerInfo, f32 hpMaxRate, bool isMyPlayer, bool isDead) {
    DDON_STUB("uGUIGauge::updateAbilityLine")
    /* stub */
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

void uGUIGauge::updateJob(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, u8 jobId, u32 seqId) {
    const bool is_change_seq_id = cGUIUtility::getSequenceId(gaugePtr.mpINST_msg_fix_classicon) != seqId;
    if (gaugeInfo.mJobLatest != jobId || is_change_seq_id) {
        if (is_change_seq_id) {
            cGUIUtility::setSequenceId(gaugePtr.mpINST_msg_fix_classicon, seqId, false);
        }
        f32 job_frame = 0.0f;
        f32 role_frame = 0.0f;
        if (jobId >= nHuman::JOB_ID_TOP && jobId < nHuman::JOB_ID_END) {
            const u8 job_index = jobId - 1;
            if (job_index < 10) {
                job_frame = JobIndex2Frame[job_index];
            }
            const u32 role_id = sGame::getInstance()->getFromJobToRole(static_cast<nHuman::JOB_ENUM>(jobId));
            if (role_id >= 1 && role_id <= 3) {
                const u32 role_index = role_id - 1;
                if (role_index < 3) {
                    role_frame = RoleIndex2Frame[role_index];
                }
            }
        }
        cGUIUtility::setCurrentFrame(gaugePtr.mpOBJ_msg_fix_classicon_f_icon_job, job_frame, true);
        cGUIUtility::setCurrentFrame(gaugePtr.mpOBJ_msg_fix_classicon_f_classicon, role_frame, true);
    }
}

void uGUIGauge::addGauge(s32 memberIndex) {
    u32 new_gauge_id = 8;
    for (u32 gauge_id = 1; gauge_id < 8; gauge_id++) {
        cGaugeInfo& gauge_info = mTblGaugeInfo[gauge_id];
        if (gauge_info.mEnable) {
            if (gauge_info.mMemberIndex == memberIndex) {
                return;
            }
        } else if (new_gauge_id >= 8) {
            new_gauge_id = gauge_id;
        }
    }
    if (new_gauge_id < 8) {
        cGaugeInfo* const gauge_info = setGauge(new_gauge_id, memberIndex);
        if (mpINST_move) {
            const f32 move_frame = static_cast<f32>(mpINST_move->getFrameCount());
            gauge_info->mMoveFrame = move_frame;
            setMemberGaugePosition(mGaugePtrs[new_gauge_id].mpInst, move_frame);
        }
    }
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

bool uGUIGauge::IsEndObjectAnimation(cGUIObject* object) {
    bool is_end = true;
    if (object) {
        const u32 frame_count = object->getFrameCount();
        if (frame_count && static_cast<f32>(frame_count - 1) > object->getCurrentFrame()) {
            is_end = false;
        } else {
            cGUIObject* child = object->getChild();
            while (child) {
                if (!IsEndObjectAnimation(child)) {
                    is_end = false;
                    break;
                }
                child = child->getNext();
            }
        }
    }
    return is_end;
}

MtObject* uGUIGauge::cGaugeInfo::MyDTI::newInstance() const {
    return new (16u) cGaugeInfo;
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

void uGUIGauge::IOcdIcon::setOcdIcon(u32 iconIndex, u32 ocdId, nGUIExt::OCD_ICON_ANIM iconAnim, f32 animFrame) {
    cGUIInstAnimation* const inst = mGaugePtr.mpOcdInst[iconIndex];
    if (inst == nullptr) {
        return;
    }
    struct OcdAnimSeq {
        u32 mOcdId;
        u32 mSeqId;
    };
    static const OcdAnimSeq OcdAnimSeqs[] = {
        { nObjCondition::OCD_HUMAN_WEAKENING, 1 },
        { nObjCondition::OCD_HUMAN_GOLD_STONE_BUFF, 1000026 },
    };
    const f32 icon_frame = uGUIBase::cReferenceUIIconStatus::GetIconFrameFromOcdId(ocdId);
    for (u32 i = 0; i < sizeof(OcdAnimSeqs) / sizeof(OcdAnimSeqs[0]); i++) {
        const OcdAnimSeq& ocd_anim_seq = OcdAnimSeqs[i];
        if (ocd_anim_seq.mOcdId == ocdId) {
            mIsFlashing = true;
            cGUIObjTexture* const obj_tex = mGaugePtr.mpOcdObj[iconIndex];
            const bool is_icon_frame_diffrent = obj_tex != nullptr && obj_tex->getCurrentFrame() != icon_frame;
            if (!inst->isVisible() || is_icon_frame_diffrent) {
                cGUIInstAnimation* const flash_inst = mGaugePtr.mpDeathFlashInst;
                if (flash_inst != nullptr) {
                    flash_inst->setVisible(true);
                    flash_inst->setExecute(true);
                    flash_inst->setSequenceId(ocd_anim_seq.mSeqId);
                    flash_inst->gotoAndPlay(0.0f, false);
                }
            }
            break;
        }
    }
    inst->setCurrentFrame(icon_frame, true);
    inst->setVisible(true);
    inst->setExecute(true);
}

const MtDTI& uGUIGauge::cGaugeInfo::getDTI() const {
    return uGUIGauge::cGaugeInfo::DTI;
}

const MtDTI& uGUIGauge::getDTI() const {
    return uGUIGauge::DTI;
}

