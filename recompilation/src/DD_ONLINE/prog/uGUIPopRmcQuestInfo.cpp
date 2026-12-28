// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIPopRmcQuestInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPopRmcQuestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopRmcQuestInfo::MyDTI uGUIPopRmcQuestInfo::DTI("uGUIPopRmcQuestInfo", &::uGUIBase::DTI, 4704ul, 0u, 0u);

MtObject* uGUIPopRmcQuestInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPopRmcQuestInfo;
}

void* uGUIPopRmcQuestInfo::operator new(size_t sz, u32 align) {
    return uGUIPopRmcQuestInfo::getAllocator()->memAlloc(sz, align, uGUIPopRmcQuestInfo::DTI.getID());
}

uGUIPopRmcQuestInfo::uGUIPopRmcQuestInfo() : uGUIBase(0u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpInstNull(nullptr) {
    mIsRequest = false;
    mQuestType = static_cast<nQuest::QUEST_TYPE>(5);
    mEndType = 1u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUIPopRmcQuestInfo"), 0u, false);
}

uGUIPopRmcQuestInfo::~uGUIPopRmcQuestInfo() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopRmcQuestInfo::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIPopRmcQuestInfo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_BNSINFO_GUI"), 129u, 1419228881l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUEST_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPopRmcQuestInfo::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(10), true);
    setPlay(true);
    applyCast<cGUIInstNull*, cGUIInstance*>(mpInstNull, getInstance(3, false));
    setInstNull(mpInstNull, true);
    cGUIUtility::setVisible(mpInstNull, false);
    mVar.mBaseSize = getVariableInitParamS32FromId(5);
    mVar.mOneLineOffset = getVariableInitParamS32FromId(6);
    mVar.mChargeSize = getVariableInitParamS32FromId(7);
    setObjectMessageFromId(272, 11, getMsg(44), 0, false);
    for (u32 i = 0; i < 6; i++) {
        uGUIPopRmcQuestInfo::stBonusItem& bonus = mMain.mItem[i];
        if (i == 0) {
            applyCast<cGUIInstNull*, cGUIInstance*>(bonus.mpInstNull, getInstance(309, false));
            applyCast<cGUIInstAnimation*, cGUIInstance*>(bonus.mpInstAnim, getInstance(304, false));
            bonus.mCharge.setup(this, getInstance(312, false), 0);
        } else {
            applyCast<cGUIInstNull*, cGUIInstance*>(bonus.mpInstNull, ManageDuplicateAuto(mMain.mItem[0].mpInstNull));
            if (bonus.mpInstNull != nullptr) {
                setInstanceExecuteTree(bonus.mpInstNull, true);
                applyCast<cGUIInstAnimation*, cGUIInstance*>(bonus.mpInstAnim, bonus.mpInstNull->getDuplicateInstanceFromId(304));
                bonus.mCharge.setup(this, bonus.mpInstNull->getDuplicateInstanceFromId(312), 0);
            }
        }
        applyCast<cGUIObjMessage*, cGUIObject*>(bonus.mpObjMsgBonus, getObjectFromId(bonus.mpInstAnim, 4));
        applyCast<cGUIObjMessage*, cGUIObject*>(bonus.mpObjMsgExp, getObjectFromId(bonus.mpInstAnim, 7));
        applyCast<cGUIObjPolygon*, cGUIObject*>(bonus.mpObjPolyLine, getObjectFromId(bonus.mpInstAnim, 2));
        bonus.mCharge.setSizeWFix(static_cast<f32>(mVar.mChargeSize));
    }
    mMain.mLineBasePos = cGUIUtility::getPosY(mMain.mItem[0].mpObjPolyLine);
    cGUIObjPolygon* pObjPolyMask;
    applyCast<cGUIObjPolygon*, cGUIObject*>(pObjPolyMask, getObjectFromId(307, 3));
    mMain.mHeightMax = static_cast<s32>(cGUIUtility::getSize(pObjPolyMask).y);
    setNextFunc<uGUIPopRmcQuestInfo>(&uGUIPopRmcQuestInfo::updateInit);
}

void uGUIPopRmcQuestInfo::updateInit() {
    if (mIsRequest) {
        setScheduleId(mData.getScheduleId(), mQuestType);
    }
    mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIPopRmcQuestInfo::updateWait);
}

void uGUIPopRmcQuestInfo::kill() {
    this->uGUIBase::kill();
}

void uGUIPopRmcQuestInfo::setScheduleId(nQuest::SCHEDULE_ID schedule_id, nQuest::QUEST_TYPE quest_type) {
    const nQuest::QUEST_TYPE temp_quest_type = (quest_type == nQuest::QUEST_TYPE_MANAGER_NUM) ? mData.getQuestType() : quest_type;
    if (cGUIUtility::isVisible(mpInstNull) && mData.getScheduleId() == schedule_id && mQuestType == temp_quest_type) {
        return;
    }
    mData = nQuest::cGUIInfoData(schedule_id);
    mQuestType = temp_quest_type;
    if (!mIsAttachedResource) {
        mIsRequest = true;
        return;
    }
    mMain.mCurrent = 0;
    mMain.mTotalNum = 0;
    mMain.mIsChangePage = false;
    if (schedule_id == nQuest::INVALID_SCHEDULE_ID) {
        cGUIUtility::setVisible(mpInstNull, false);
        return;
    }
    if (mQuestType == nQuest::QUEST_TYPE_SET && !sQuestManagerExt::getInstance()->isDiscoverdQuest(schedule_id)) {
        mMain.mType[mMain.mTotalNum++] = TYPE_UNKNOWN;
    }
    const nQuest::REPEAT_BONUS_TYPE repeat_type = mData.getRepeatBonusType();
    if (repeat_type != 0) {
        mMain.mType[mMain.mTotalNum++] = TYPE_REPEAT;
    }
    if (mQuestType == nQuest::QUEST_TYPE_LIGHT) {
        if (mData.isAreaBonus()) {
            mMain.mType[mMain.mTotalNum++] = TYPE_AREA;
        }
    }
    if (mData.isPartyBonus()) {
        mMain.mType[mMain.mTotalNum++] = TYPE_PARTY;
    }
    if (mQuestType == nQuest::QUEST_TYPE_END_CONTENTS) {
        const CEndContentsGroup& group = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroupPacket()->m_EndContentsGroup;
        for (u32 i = 0; i < group.m_TimeGainQuestList.length(); i++) {
            if (group.m_TimeGainQuestList.at(i)->m_Param.m_unQuestScheduleId == schedule_id) {
                const MtTypedArray<CDataRewardItemDetail>& list = group.m_TimeGainQuestList.at(i)->m_RewardItemDetailList;
                bool isDaily = false;
                for (u32 idx = 0; idx < list.length(); idx++) {
                    if (list[idx]->m_ucType == nQuest::QUEST_REWARD_TYPE_FIXED_FIRST) {
                        isDaily = true;
                        break;
                    }
                }
                if (isDaily) {
                    mMain.mType[mMain.mTotalNum++] = TYPE_DAILY;
                }
            }
        }
    }
    if (mData.isProgressBonus()) {
        mMain.mType[mMain.mTotalNum++] = TYPE_PROGRESS_BONUS;
    }
    switch (mQuestType) {
        case nQuest::QUEST_TYPE_MAIN:
            if (cGUIUtility::IsChargeAttributeEnable(0x10)) {
                mMain.mType[mMain.mTotalNum++] = TYPE_OPTION_COURSE;
            }
            break;
        case nQuest::QUEST_TYPE_SET:
            if (cGUIUtility::IsChargeAttributeEnable(0x200000)) {
                mMain.mType[mMain.mTotalNum++] = TYPE_OPTION_COURSE;
            }
            break;
        case nQuest::QUEST_TYPE_LIGHT:
            if (cGUIUtility::IsChargeAttributeEnable(0x400000)) {
                mMain.mType[mMain.mTotalNum++] = TYPE_OPTION_COURSE;
            }
            break;
        case nQuest::QUEST_TYPE_CYCLE_01:
            if (cGUIUtility::IsChargeAttributeEnable(0x80)) {
                mMain.mType[mMain.mTotalNum++] = TYPE_OPTION_COURSE;
            }
            break;
        case nQuest::QUEST_TYPE_CYCLE_04: {
            if (cGUIUtility::IsChargeAttributeEnable(0x80)) {
                mMain.mType[mMain.mTotalNum++] = TYPE_OPTION_COURSE;
            }
            const nQuest::cCycleContentsSituationInfo* pQuestInfo = sQuestManagerExt::getInstance()->getCycleContentsSituationData(schedule_id);
            if (pQuestInfo != nullptr) {
                if (pQuestInfo->getMaxClearTimeBonusRatio() != 0) {
                    mMain.mType[mMain.mTotalNum++] = TYPE_RAID;
                }
            }
            break;
        }
        case nQuest::QUEST_TYPE_END_CONTENTS:
            if (cGUIUtility::IsChargeAttributeEnable(0x800000)) {
                mMain.mType[mMain.mTotalNum++] = TYPE_OPTION_COURSE;
            }
            break;
    }
    if (mMain.mTotalNum == 0) {
        cGUIUtility::setVisible(mpInstNull, false);
        return;
    }
    setupItem();
}

void uGUIPopRmcQuestInfo::updateWait() {
    if (mMain.mIsChangePage) {
        mMain.mTimer = mMain.mTimer - mDeltaTime;
        if (0.0f >= mMain.mTimer) {
            setupItem();
        }
    }
    for (unsigned int i0_3 = 0; i0_3 <= 5u; i0_3 += 1u) {
        if (mMain.mItem[i0_3].mpInstNull == nullptr) {
            break;
        } else {
            if ((mMain.mItem[i0_3].mpInstNull->mAttr & 1u) == 0) {
                break;
            } else {
                mMain.mItem[i0_3].mCharge.uGUIBase::cReferenceUIChargesInfo::update();
            }
        }
    }
}

void uGUIPopRmcQuestInfo::setupItem() {
    cGUIUtility::setVisible(mpInstNull, true);
    for (u32 i = 0; i < stMain::item_num; i++) {
        stBonusItem& bonus = mMain.mItem[i];
        cGUIUtility::setVisible(bonus.mpInstNull, false);
        setObjectMessage(bonus.mpObjMsgBonus, "", 0, false);
        setObjectMessage(bonus.mpObjMsgExp, "", 0, false);
        bonus.mCharge.deleteData();
        bonus.mCharge.setVisible(false);
        cGUIUtility::setVisible(bonus.mpObjPolyLine, true);
    }
    mMain.mHeight = 0;
    mMain.mTimer = 0.0f;
    bool isContinue = true;
    for (u32 i = 0; i < stMain::item_num && mMain.mCurrent < mMain.mTotalNum; i++, mMain.mCurrent++) {
        stBonusItem& bonus = mMain.mItem[i];
        switch (mMain.mType[mMain.mCurrent]) {
        case TYPE_UNKNOWN: isContinue = setupUnknown(bonus); break;
        case TYPE_REPEAT: isContinue = setupRepeat(bonus); break;
        case TYPE_AREA: isContinue = setupArea(bonus); break;
        case TYPE_PARTY: isContinue = setupParty(bonus); break;
        case TYPE_RAID: isContinue = setupRaid(bonus); break;
        case TYPE_DAILY: isContinue = setupDaily(bonus); break;
        case TYPE_OPTION_COURSE: isContinue = setupOptionCourse(bonus); break;
        case TYPE_PROGRESS_BONUS: isContinue = setupProgressBonus(bonus); break;
        default: isContinue = false; break;
        }
        if (!isContinue) {
            break;
        }
    }
    if (mMain.mCurrent >= mMain.mTotalNum) {
        mMain.mCurrent = 0;
        if (mMain.mIsChangePage) {
            mMain.mTimer = stMain::disp_frame;
        }
    } else {
        mMain.mIsChangePage = true;
        mMain.mTimer = stMain::disp_frame;
    }
}

bool uGUIPopRmcQuestInfo::setupUnknown(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    if (mData.getClearNum() != 0) {
        setObjectMessage(bonus.mpObjMsgBonus, getMsg(96), 0, false);
    } else {
        setObjectMessage(bonus.mpObjMsgBonus, getMsg(52), 0, false);
    }
    if (mData.getDiscoverRewardItemId() != 0) {
        MtString str;
        cGUIUtility::makeItemName(str, mData.getDiscoverRewardItemId(), 0);
        setObjectMessage(bonus.mpObjMsgExp, str.ptr(), 0, false);
    } else if (mData.getDiscoverBonusGold() != 0) {
        setMsgAnalyzerWork(0, static_cast<s32>(mData.getDiscoverBonusGold()));
        setObjectMessage(bonus.mpObjMsgExp, "<VAL GOLD>", 0, false);
    } else if (mData.getDiscoverBonusRim() != 0) {
        setMsgAnalyzerWork(0, static_cast<s32>(mData.getDiscoverBonusRim()));
        setObjectMessage(bonus.mpObjMsgExp, "<VAL RIM>", 0, false);
    } else if (mData.getDiscoverBonusExp() != 0) {
        setMsgAnalyzerWork(0, static_cast<s32>(mData.getDiscoverBonusExp()));
        setObjectMessage(bonus.mpObjMsgExp, "<VAL XP>", 0, false);
    } else {
        setObjectMessage(bonus.mpObjMsgExp, getMsg(92), 0, false);
    }
    return setupBonusPos(bonus);
}

bool uGUIPopRmcQuestInfo::setupArea(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    setObjectMessage(bonus.mpObjMsgBonus,
                     static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 54u),
                     0u, false);
    
    MtString mTempStr;
    mTempStr.format("%.1f", static_cast<f32>(mData.getAreaBonusRate()) / 100.0f);
    setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getAreaNameFromId(mData.getAreaId()));
    setMsgAnalyzerWork(1u, mTempStr.ptr());
    
    setObjectMessage(bonus.mpObjMsgExp,
                     static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 94u),
                     0u, false);
    return setupBonusPos(bonus);
}

bool uGUIPopRmcQuestInfo::setupParty(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    bool t0 = mData.hasReceived();
    cGUIObjMessage* t1 = bonus.mpObjMsgBonus;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, static_cast<u32>(t0 + 83)), 0u, false);
    u32 t2 = mData.getPartyBonusRate();
    MtStringEx<32> str;
    str.format("%.1f", static_cast<double>(static_cast<float>(t2) / 100.0f));
    setMsgAnalyzerWork(0u, &str.mStr[0]);
    if (mData.isPartyBonusOrb()) {
        setMsgAnalyzerWork(1u, static_cast<s32>(mData.getPartyBonusOrbNum()));
        cGUIObjMessage* t3 = bonus.mpObjMsgExp;
        setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 86u), 0u, false);
        return setupBonusPos(bonus);
    } else {
        cGUIObjMessage* t4 = bonus.mpObjMsgExp;
        setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 85u), 0u, false);
        return setupBonusPos(bonus);
    }
}

bool uGUIPopRmcQuestInfo::setupRaid(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    const nQuest::cCycleContentsSituationInfo* pQuestInfo = sQuestManagerExt::getInstance()->getCycleContentsSituationData(mData.getScheduleId());
    if (pQuestInfo != nullptr) {
        u32 ratio = pQuestInfo->getMaxClearTimeBonusRatio();
        setObjectMessage(bonus.mpObjMsgBonus, getMsg(97), 0, false);
        MtStringEx<32> str;
        if (ratio == 0) {
            str.format("%.1f", 0.0f);
        } else if (ratio % 10 != 0) {
            str.format("%.2f", ratio / 100.0f);
        } else {
            str.format("%.1f", ratio / 100.0f);
        }
        setMsgAnalyzerWork(0, str);
        setObjectMessage(bonus.mpObjMsgExp, getMsg(98), 0, false);
    }
    return setupBonusPos(bonus);
}

bool uGUIPopRmcQuestInfo::setupOptionCourse(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    const u32 disp_flag = 66;
    bonus.mCharge.addData(0, disp_flag, getMsg(78));
    MtString str;
    switch (mQuestType) {
    case nQuest::QUEST_TYPE_CYCLE_01:
    case nQuest::QUEST_TYPE_CYCLE_04:
        cGUIUtility::GetChargeEffectFromAttribute(str, 0x80);
        break;
    case nQuest::QUEST_TYPE_MAIN:
        cGUIUtility::GetChargeEffectFromAttribute(str, 0x10);
        break;
    case nQuest::QUEST_TYPE_SET:
        cGUIUtility::GetChargeEffectFromAttribute(str, 0x200000);
        break;
    case nQuest::QUEST_TYPE_LIGHT:
        cGUIUtility::GetChargeEffectFromAttribute(str, 0x400000);
        break;
    case nQuest::QUEST_TYPE_END_CONTENTS:
        cGUIUtility::GetChargeEffectFromAttribute(str, 0x800000);
        break;
    default:
        break;
    }
    setObjectMessage(bonus.mpObjMsgExp, str.ptr(), 0, false);
    return setupBonusPos(bonus);
}

bool uGUIPopRmcQuestInfo::setupBonusPos(uGUIPopRmcQuestInfo::stBonusItem& bonus) {
    const u32 line_num = cGUIUtility::getMsgLineNum(bonus.mpObjMsgExp);
    const s32 line_height = line_num * mVar.mOneLineOffset;
    const s32 height = mVar.mBaseSize + line_height;
    
    if (mMain.mHeight + height < mMain.mHeightMax) {
        cGUIUtility::setVisible(bonus.mpInstNull, true);
        cGUIUtility::setPosY(bonus.mpInstNull, static_cast<f32>(mMain.mHeight));
    
        cGUIUtility::setPosY(bonus.mpObjPolyLine, mMain.mLineBasePos + static_cast<f32>(line_height));
    
        mMain.mHeight += height;
        return true;
    }
    
    bonus.mCharge.deleteData();
    setObjectMessage(bonus.mpObjMsgBonus, "", 0u, false);
    setObjectMessage(bonus.mpObjMsgExp, "", 0u, false);
    return false;
}

const MtDTI& uGUIPopRmcQuestInfo::getDTI() const {
    return uGUIPopRmcQuestInfo::DTI;
}

