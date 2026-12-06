// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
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
#include "nJobParam.h"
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

const MtDTI& uGUIGauge::getDTI() const {
    return uGUIGauge::DTI;
}

void* uGUIGauge::operator new(size_t sz, u32 align) {
    return uGUIGauge::getAllocator()->memAlloc(sz, align, uGUIGauge::DTI.getID());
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIGauge::SetCurrentFrameRecursively(cGUIObject* object, f32 frame, bool changeFixFrame) {
    DDON_STUB("uGUIGauge::SetCurrentFrameRecursively")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIGauge::initStockGauge(uGUIGauge::StockGauge& stockGauge, cGUIInstAnimation* instAnimation) {
    DDON_STUB("uGUIGauge::initStockGauge")
    /* stub */
}

__attribute__((weak)) void uGUIGauge::updateStockGauge(uHuman* human) {
    DDON_STUB("uGUIGauge::updateStockGauge")
    /* stub */
}

__attribute__((weak)) void uGUIGauge::updateSorcerer(uHuman* human) {
    DDON_STUB("uGUIGauge::updateSorcerer")
    /* stub */
}

__attribute__((weak)) void uGUIGauge::updateName(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, const cContextInstHm& contextInstHm, bool isMyPlayer, bool isPawn) {
    DDON_STUB("uGUIGauge::updateName")
    /* stub */
}

__attribute__((weak)) void uGUIGauge::updateHp(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, const cContextInstHm& contextInstHm, f32 hpMaxRate, u8 jobId, bool isFlowChange) {
    DDON_STUB("uGUIGauge::updateHp")
    /* stub */
}

__attribute__((weak)) void uGUIGauge::updateReviveNum(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, const cContextInstHm& contextInstHm, bool isMyPlayer, bool isPawn) {
    DDON_STUB("uGUIGauge::updateReviveNum")
    /* stub */
}

__attribute__((weak)) void uGUIGauge::updateAbilityLine(const cContextInstHm& contextInstHm, const cContextPlayerInfo& contextPlayerInfo, f32 hpMaxRate, bool isMyPlayer, bool isDead) {
    DDON_STUB("uGUIGauge::updateAbilityLine")
    /* stub */
}

__attribute__((weak)) bool uGUIGauge::updateLostTimer(uGUIGauge::GaugePtr& gaugePtr, uGUIGauge::cGaugeInfo& gaugeInfo, const cContextInstHm& contextInstHm) {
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

__attribute__((weak)) void uGUIGauge::updateRescueGauge(uGUIGauge::GaugePtr& gaugePtr, const cContextInstHm& contextInstHm) {
    cGUIObjChildAnimationRoot* const gauge_rescue_obj = gaugePtr.mpRescueObj;
    if (gauge_rescue_obj == nullptr) {
        return;
    }
    f32 rescue_rate = 0.0f;
    uHuman* const human = sPlayerManager::getInstance()->getPlayer(&contextInstHm);
    // workaround
    if (human != nullptr && ((*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(human) + 0x10) & 7u) - 1u) <= 1u) {
        cpStateManager* const state_live = human->getStateLivePtr();
        if (state_live != nullptr && state_live->getStateNo() == cState::STATE_INJURED) {
            cStateLiveInjured* const state_injured = static_cast<cStateLiveInjured*>(state_live->mpCurrentState);
            if (state_injured != nullptr) {
                // workaround
                const f32 max_time = *reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(state_injured) + 0x1c);
                if (max_time > 0.0f) {
                    // workaround
                    const f32 now_time = *reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(state_injured) + 0x18);
                    rescue_rate = (max_time - now_time) / max_time;
                }
            }
        }
    }
    const bool is_visible = rescue_rate > 0.0f;
    if (is_visible) {
        // workaround
        const f32 frame = static_cast<f32>(*reinterpret_cast<const u16*>(reinterpret_cast<const u8*>(gauge_rescue_obj) + 0x5c));
        gauge_rescue_obj->setCurrentFrame(rescue_rate * frame, true);
    }
    gauge_rescue_obj->setVisible(is_visible);
}

__attribute__((weak)) void uGUIGauge::updateState(uGUIGauge::GaugePtr& gaugePtr, const cContextInstHm& contextInstHm, bool isDead) {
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

__attribute__((weak)) MtObject* uGUIGauge::MyDTI::newInstance() const {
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

__attribute__((weak)) MtObject* uGUIGauge::cGaugeInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIGauge::cGaugeInfo::MyDTI::newInstance")
    return nullptr;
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

__attribute__((weak)) bool uGUIGauge::IOcdIcon::isOcdActive(u32 ocdId) const {
    DDON_STUB("uGUIGauge::IOcdIcon::isOcdActive")
    return {};
}

bool uGUIGauge::IOcdIcon::isOcdAccumulating(u32 ocdId) const {
    return false;
}

__attribute__((weak)) void uGUIGauge::IOcdIcon::setOcdIcon(u32 iconIndex, u32 ocdId, nGUIExt::OCD_ICON_ANIM iconAnim, f32 animFrame) {
    DDON_STUB("uGUIGauge::IOcdIcon::setOcdIcon")
    /* stub */
}

