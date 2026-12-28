// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIGaugeExp.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cPlayPointInfo.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIGaugeExp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeExp::MyDTI uGUIGaugeExp::DTI("uGUIGaugeExp", &::uGUIBase::DTI, 2368ul, 0u, 0u);

inline uGUIGaugeExp::cGaugeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGaugeExp::cGaugeInfo::MyDTI uGUIGaugeExp::cGaugeInfo::DTI("uGUIGaugeExp::cGaugeInfo", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* uGUIGaugeExp::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeExp;
}

void* uGUIGaugeExp::operator new(size_t sz, u32 align) {
    return uGUIGaugeExp::getAllocator()->memAlloc(sz, align, uGUIGaugeExp::DTI.getID());
}

uGUIGaugeExp::uGUIGaugeExp() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mGaugeType = 0;
    mIsLevelMax = false;
    mpOBJ_msg_fix_gauge_m_p = nullptr;
    mpOBJ_msg_fix_gauge_m_xp = nullptr;
    mpOBJ_msg_fix_gauge_m_num02 = nullptr;
    mpOBJ_msg_fix_gauge_m_num01 = nullptr;
    mpOBJ_msg_fix_gauge_m_lv = nullptr;
    mpOBJ_msg_fix_gauge_f_exp = nullptr;
    mpINST_msg_fix_gauge = nullptr;
    mpINST_PL_gauge00 = nullptr;
    mpInstNull = nullptr;
    mBaseF = mBaseF | 32u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIGaugeExp"), 0u, false);
}

uGUIGaugeExp::~uGUIGaugeExp() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGaugeExp::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GAUGE_EXP_GUI"), 129u, 1471327649l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIGaugeExp::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(7u), true);
    setPlay(true);
    cGUIInstance* t0 = getInstance(2u, false);
    mpInstNull = static_cast<cGUIInstNull*>(t0);
    setInstNull(static_cast<cGUIInstNull*>(t0), true);
    mpINST_PL_gauge00 = static_cast<cGUIInstNull*>(getInstance(12u, false));
    cGUIInstance* t1 = getInstance(5u, false);
    mpINST_msg_fix_gauge = static_cast<cGUIInstAnimation*>(t1);
    mpOBJ_msg_fix_gauge_f_exp = static_cast<cGUIObjTexture*>(getObjectFromId(t1, 28u));
    cGUIInstAnimation* t2 = mpINST_msg_fix_gauge;
    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgHud(), 44u);
    cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(t2), 38u);
    mpOBJ_msg_fix_gauge_m_lv = static_cast<cGUIObjMessage*>(t4);
    setObjectMessage(t4, t3, 0u, false);
    mpOBJ_msg_fix_gauge_m_num01 = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_fix_gauge), 31u));
    mpOBJ_msg_fix_gauge_m_num02 = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_fix_gauge), 62u));
    cGUIInstAnimation* t5 = mpINST_msg_fix_gauge;
    MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 14u);
    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(t5), 60u);
    mpOBJ_msg_fix_gauge_m_xp = static_cast<cGUIObjMessage*>(t7);
    setObjectMessage(t7, t6, 0u, false);
    mpOBJ_msg_fix_gauge_m_p = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(mpINST_msg_fix_gauge), 27u));
    setInstanceVisible(static_cast<cGUIInstance*>(mpINST_PL_gauge00), false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeExp::updateInit);
}

void uGUIGaugeExp::updateInit() {
    mGaugeType = 0;
    mGaugeInfo.mExpLatest = 0xFFFFFFFFFFFFFFFFul;
    mGaugeInfo.mLvLatest = 0xFFFF;
    mGaugeInfo.mJobIdLatest = 0xFF;
    mGaugeInfo.mPlayPointLatest = 0xFFFFFFFF;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGaugeExp::updateWait);
}

void uGUIGaugeExp::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGaugeExp::updateWait() {
    updateGaugeType();
    if (mGaugeType == GAUGE_TYPE_NONE) {
        return setInstanceVisible(mpINST_PL_gauge00, false);
    }
    
    setInstanceVisible(mpINST_PL_gauge00, true);
    switch (mGaugeType) {
    case GAUGE_TYPE_EXP_DISABLE_PP:
        updateExpGauge();
        break;
    case GAUGE_TYPE_EXP_ENABLE_PP:
        updateExpGauge();
        break;
    case GAUGE_TYPE_PP:
        updatePp();
        break;
    }
    
    MtVector4 color_scale(1.0f, 1.0f, 1.0f,
        static_cast<f32>(reinterpret_cast<const u8*>(sGame::getInstance())[0x2388]) / 100.0f);
    if (mpInstNull != nullptr) {
        mpInstNull->setColorScale(color_scale);
    }
}

void uGUIGaugeExp::updateGaugeType() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isSpUIF(sGUIExt::SPUIF_DOGMAORB)) {
        mGaugeType = GAUGE_TYPE_NONE;
        return;
    }
    cPlayPointInfo* pInfo = sGame::getInstance()->getPlayPointInfo();
    if (!pInfo) {
        return;
    }
    cPlayPointInfo::cPlayPoint* pMyPP = pInfo->getMyPlayPoint();
    if (!pMyPP) {
        return;
    }
    u16 lv = 0;
    const cContextInstHm* const context = sContextManager::getInstance()->getContextMyPlayer();
    if (context) {
        const cContextPlayerInfo* const player_info = cContextInterface::getContextPlayerInfo(const_cast<cContextInstHm*>(context));
        if (player_info) {
            const u8 job_id = cContextInterface::getJob(context);
            const nJobParam::cJobInfo& job_info = player_info->getJobInfo(job_id);
            lv = job_info.getLv();
        }
    }
    bool isEnablePP = sQuestManagerExt::getInstance()->isEnablePlayPoint() && lv >= pInfo->getPlayPointJobLevel();
    mIsLevelMax = lv >= sGame::getInstance()->getPlayerLvMax();
    switch (mGaugeType) {
    case GAUGE_TYPE_EXP_DISABLE_PP:
        if (pMyPP->mExpMode == 2) {
            setupType(GAUGE_TYPE_PP);
        } else if (isEnablePP) {
            setupType(GAUGE_TYPE_EXP_ENABLE_PP);
        }
        break;
    case GAUGE_TYPE_EXP_ENABLE_PP:
        if (pMyPP->mExpMode == 2) {
            setupType(GAUGE_TYPE_PP);
        } else if (!isEnablePP) {
            setupType(GAUGE_TYPE_EXP_DISABLE_PP);
        }
        break;
    case GAUGE_TYPE_PP:
        if (pMyPP->mExpMode == 1) {
            setupType(GAUGE_TYPE_EXP_DISABLE_PP);
        }
        break;
    case GAUGE_TYPE_NONE:
        if (pMyPP->mExpMode == 1) {
            if (isEnablePP) {
                setupType(GAUGE_TYPE_EXP_ENABLE_PP);
            } else {
                setupType(GAUGE_TYPE_EXP_DISABLE_PP);
            }
        } else if (pMyPP->mExpMode == 2) {
            setupType(GAUGE_TYPE_PP);
        }
        break;
    }
}

void uGUIGaugeExp::updatePp() {
    if (mpOBJ_msg_fix_gauge_f_exp == nullptr) {
        return;
    }
    cPlayPointInfo* pInfo = sGame::getInstance()->getPlayPointInfo();
    if (pInfo == nullptr) {
        return;
    }
    cPlayPointInfo::cPlayPoint* pPlayPoint = pInfo->getMyPlayPoint();
    if (pPlayPoint == nullptr) {
        return;
    }
    u32 limit = pInfo->getPlayPointLimit();
    u32 point = pPlayPoint->mPlayPoint;
    if (mGaugeInfo.mJobIdLatest == pPlayPoint->mJobId && mGaugeInfo.mPlayPointLatest == point) {
        return;
    }
    if (point >= limit) {
        point = limit;
    }
    const f32 frame = static_cast<f32>(point) / static_cast<f32>(limit) * 99.0f;
    cGUIUtility::setCurrentFrame(mpOBJ_msg_fix_gauge_f_exp, frame, true);
    MtStringEx<16> str;
    str.format("%u/%u", point, limit);
    setObjectMessage(mpOBJ_msg_fix_gauge_m_num02, str, 0, false);
    mGaugeInfo.mJobIdLatest = pPlayPoint->mJobId;
    mGaugeInfo.mPlayPointLatest = pPlayPoint->mPlayPoint;
}

void uGUIGaugeExp::setupExpEnablePP() {
    if (mpINST_msg_fix_gauge != nullptr) {
        mpINST_msg_fix_gauge->setSequenceId(0xF4245u);
        play(0.0f);
        cGUIObjMessage* t0 = mpOBJ_msg_fix_gauge_m_p;
        if (t0 != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 14u), 0u, false);
        }
        if (mpOBJ_msg_fix_gauge_f_exp != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpOBJ_msg_fix_gauge_f_exp) + 84) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpOBJ_msg_fix_gauge_f_exp) + 84)) | 8;
        }
        if (mpOBJ_msg_fix_gauge_m_num01 != nullptr) {
            mpOBJ_msg_fix_gauge_m_num01->setVisible(true);
        }
        if (mpOBJ_msg_fix_gauge_m_num02 != nullptr) {
            mpOBJ_msg_fix_gauge_m_num02->setVisible(false);
        }
    } else {
        cGUIObjMessage* t0 = mpOBJ_msg_fix_gauge_m_p;
        if (t0 != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 14u), 0u, false);
        }
        if (mpOBJ_msg_fix_gauge_f_exp != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpOBJ_msg_fix_gauge_f_exp) + 84) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpOBJ_msg_fix_gauge_f_exp) + 84)) | 8;
        }
        if (mpOBJ_msg_fix_gauge_m_num01 != nullptr) {
            mpOBJ_msg_fix_gauge_m_num01->setVisible(true);
        }
        if (mpOBJ_msg_fix_gauge_m_num02 != nullptr) {
            mpOBJ_msg_fix_gauge_m_num02->setVisible(false);
        }
    }
}

void uGUIGaugeExp::setupPp() {
    if (mpINST_msg_fix_gauge != nullptr) {
        mpINST_msg_fix_gauge->setSequenceId(0xF4244u);
        play(0.0f);
        cGUIObjMessage* t0 = mpOBJ_msg_fix_gauge_m_p;
        if (t0 != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 118u), 0u, false);
        }
        if (mpOBJ_msg_fix_gauge_f_exp != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpOBJ_msg_fix_gauge_f_exp) + 84) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpOBJ_msg_fix_gauge_f_exp) + 84)) | 8;
        }
        if (mpOBJ_msg_fix_gauge_m_num01 != nullptr) {
            mpOBJ_msg_fix_gauge_m_num01->setVisible(false);
        }
        if (mpOBJ_msg_fix_gauge_m_num02 != nullptr) {
            mpOBJ_msg_fix_gauge_m_num02->setVisible(true);
        }
    } else {
        cGUIObjMessage* t0 = mpOBJ_msg_fix_gauge_m_p;
        if (t0 != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 118u), 0u, false);
        }
        if (mpOBJ_msg_fix_gauge_f_exp != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpOBJ_msg_fix_gauge_f_exp) + 84) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpOBJ_msg_fix_gauge_f_exp) + 84)) | 8;
        }
        if (mpOBJ_msg_fix_gauge_m_num01 != nullptr) {
            mpOBJ_msg_fix_gauge_m_num01->setVisible(false);
        }
        if (mpOBJ_msg_fix_gauge_m_num02 != nullptr) {
            mpOBJ_msg_fix_gauge_m_num02->setVisible(true);
        }
    }
}

void uGUIGaugeExp::updateExpGauge() {
    if (mpOBJ_msg_fix_gauge_f_exp == nullptr) {
        return;
    }
    const cContextInstHm *const context = sContextManager::getInstance()->getContextMyPlayer();
    if (context == nullptr) {
        return;
    }
    const cContextPlayerInfo *const player_info = cContextInterface::getContextPlayerInfo(const_cast<cContextInstHm*>(context));
    if (player_info == nullptr) {
        return;
    }
    const u8 job_id = cContextInterface::getJob(context);
    const nJobParam::cJobInfo &job_info = player_info->getJobInfo(job_id);
    const u64 exp = job_info.getExp();
    const u16 lv = job_info.getLv();
    if (mGaugeInfo.mExpLatest == exp && mGaugeInfo.mLvLatest == lv && mGaugeInfo.mJobIdLatest == job_id) {
        return;
    }
    setExpGauge(mpOBJ_msg_fix_gauge_f_exp, nullptr, &job_info, false);
    bool is_visible_next = false;
    if (!mIsLevelMax) {
        if (mpOBJ_msg_fix_gauge_m_num01 != nullptr) {
            MtStringEx<64> str;
            const u32 exp_need = cContextPlayerInfo::getNeedExp(job_info.getLv());
            const u32 exp_next = exp_need > exp ? exp_need - exp : 0;
            if (exp_next != 0) {
                str.format("%u", exp_next);
                setObjectMessage(mpOBJ_msg_fix_gauge_m_num01, str, 0, false);
                is_visible_next = true;
                if (mpOBJ_msg_fix_gauge_m_lv != nullptr) {
                    const f32 num_width = mpOBJ_msg_fix_gauge_m_num01->getMessageWidth();
                    const f32 lv_x = mpOBJ_msg_fix_gauge_m_num01->getPositionX() - num_width;
                    mpOBJ_msg_fix_gauge_m_lv->setPositionX(lv_x);
                }
            }
        }
    }
    cGUIUtility::setVisible(mpOBJ_msg_fix_gauge_m_lv, is_visible_next);
    cGUIUtility::setVisible(mpOBJ_msg_fix_gauge_m_num01, is_visible_next);
    mGaugeInfo.mExpLatest = exp;
    mGaugeInfo.mLvLatest = lv;
    mGaugeInfo.mJobIdLatest = job_id;
}

MtObject* uGUIGaugeExp::cGaugeInfo::MyDTI::newInstance() const {
    return new (16u) uGUIGaugeExp::cGaugeInfo;
}

void uGUIGaugeExp::cGaugeInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mExpLatest", &mExpLatest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLvLatest", &mLvLatest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJobIdLatest", &mJobIdLatest, 0u, 0u);
}

const MtDTI& uGUIGaugeExp::cGaugeInfo::getDTI() const {
    return uGUIGaugeExp::cGaugeInfo::DTI;
}

const MtDTI& uGUIGaugeExp::getDTI() const {
    return uGUIGaugeExp::DTI;
}

