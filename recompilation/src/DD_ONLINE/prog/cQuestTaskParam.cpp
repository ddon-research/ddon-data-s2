// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cQuestTaskParam.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Quest.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cQuestTaskParam::getDTI() const {
    return cQuestTaskParam::DTI;
}

nQuest::QUEST_TYPE cQuestTaskParam::getQuestType() const {
    return static_cast<nQuest::QUEST_TYPE>(mQuestType);
}

cQuestTaskParam& cQuestTaskParam::setQuestType(nQuest::QUEST_TYPE questType) {
    mQuestType = static_cast<u8>(questType);
    mEnableCancel = static_cast<unsigned char>(questType) != 0;
    return *this;
}

cQuestTaskParam& cQuestTaskParam::setDistributionParams(const CQuestList& param) {
    return setDistributionParams(param.m_unBaseLevel, param.m_usContentJoinItemRank, param.m_unOrderNpcId, 0, MtTime(param.m_ullEndDistributionDate), param.m_QuestOrderConditionParamList, param.m_unBaseExp, param.m_unBaseGold, param.m_unBaseRim, param.m_FixedRewardItemList, param.m_FixedRewardSelectItemList);
}

cQuestTaskParam& cQuestTaskParam::setDistributionParams(const CQuestOrderList& param) {
    return setDistributionParams(param.m_unBaseLevel, param.m_usContentJoinItemRank, param.m_unOrderNpcId, param.m_unAreaId, MtTime(param.m_ullEndDistributionDate), param.m_QuestOrderConditionParamList, param.m_unBaseExp, param.m_unBaseGold, param.m_unBaseRim, param.m_FixedRewardItemList, param.m_FixedRewardSelectItemList);
}

__attribute__((weak)) cQuestTaskParam& cQuestTaskParam::setDistributionParams(u32 baseLevel, u32 itemRankAvg, u32 orderNpcId, u32 areaId, const MtTime& endDistributionData, const QuestOrderConditionParamVec& orderConditionList, u32 exp, u32 gold, u32 rim, const RewardItemVec& fixedRewardItemList, const RewardItemVec& selectRewardItemList) {
    DDON_STUB("cQuestTaskParam::setDistributionParams")
    __builtin_unreachable();
}

cQuestTaskParam& cQuestTaskParam::setSetQuestDetail(const CSetQuestDetail& detail) {
    mAreaPoint = detail.m_unBaseAreaPoint;
    mUndiscoveryExp = (mExp * (detail.m_usUndiscoveryExpRatio - 100)) / 100u;
    mUndiscoveryGold = (mGold * (detail.m_usUndiscoveryGoldRatio - 100)) / 100u;
    mUndiscoveryRim = (mRim * (detail.m_usUndiscoveryRimRatio - 100)) / 100u;
    mRandomRewardNum = detail.m_ucRandomRewardNum;
    mChargeRewardNum = detail.m_ucChargeRewardNum;
    mProgressBonusNum = detail.m_ucProgressBonusNum;
    const u32 t0 = detail.m_unClearCount;
    const u8 t1 = detail.m_ucRepeatRewardCompleteNum;
    const u8 t2 = detail.m_ucRepeatRewardValue;
    mRepeatBonus.mType = detail.m_usRepeatRewardType;
    mRepeatBonus.mParam = t2;
    mRepeatBonus.mNum = t1 - (t0 % (t1 + 1));
    mClearNum = static_cast<unsigned short>(t0);
    mIsDiscovery = detail.m_bIsDiscovery;
    return *this;
}

cQuestTaskParam& cQuestTaskParam::setLightQuestDetail(const CLightQuestDetail& detail) {
    mAreaId = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&detail) + 8);
    mAreaPoint = detail.m_unBaseAreaPoint;
    mClearNum = *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(&detail) + 24);
    mOrderLimit = *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(&detail) + 20);
    mGetCP = detail.m_unGetCP;
    mBoardType = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&detail) + 28);
    return *this;
}

cQuestTaskParam& cQuestTaskParam::setQuestLogDetail(const u32& clearNum) {
    mClearNum = static_cast<u16>(clearNum);
    return *this;
}

bool cQuestTaskParam::hasHint() const {
    return mHasHint;
}

void cQuestTaskParam::buyHint() {
    mHasHint = true;
}

bool cQuestTaskParam::isEnableCancel() const {
    return mEnableCancel;
}

cQuestTaskParam& cQuestTaskParam::setEnableCancel(bool isEnableCancel) {
    mEnableCancel = isEnableCancel;
    return *this;
}

bool cQuestTaskParam::isTutorialGuide() const {
    return mIsTutorialGuide;
}

cQuestTaskParam& cQuestTaskParam::setTutorialGuide(bool isTutorialGuide) {
    mIsTutorialGuide = isTutorialGuide;
    return *this;
}

cQuestTaskParam& cQuestTaskParam::setRandomRewardNum(u32 num) {
    mRandomRewardNum = static_cast<unsigned char>(num);
    return *this;
}

cQuestTaskParam& cQuestTaskParam::setChargeRewardNum(u32 num) {
    mChargeRewardNum = static_cast<unsigned char>(num);
    return *this;
}

cQuestTaskParam& cQuestTaskParam::setProgressBonusNum(u32 num) {
    mProgressBonusNum = static_cast<unsigned char>(num);
    return *this;
}

cQuestTaskParam& cQuestTaskParam::setAreaId(u32 areaId) {
    mAreaId = static_cast<unsigned char>(areaId);
    return *this;
}

void cQuestTaskParam::resetParam() {
    if (mKeyItemPoint.mLength != 0) {
        u32 v0_0 = mKeyItemPoint.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mKeyItemPoint.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mKeyItemPoint.mpArray[i0_3];
                v1_0 = mKeyItemPoint.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mKeyItemPoint.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mKeyItemPoint.mpArray));
    }
    mKeyItemPoint.mpArray = nullptr;
    mKeyItemPoint.mBufsiz = 0;
    mKeyItemPoint.mLength = 0;
    if (mRandomValue.mLength != 0) {
        u32 v3_0 = mRandomValue.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mRandomValue.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mRandomValue.mpArray[i3_3];
                v4_0 = mRandomValue.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mRandomValue.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRandomValue.mpArray));
    }
    mRandomValue.mpArray = nullptr;
    mRandomValue.mBufsiz = 0;
    mRandomValue.mLength = 0;
    if (mTimer.mLength != 0) {
        u32 v6_0 = mTimer.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mTimer.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mTimer.mpArray[i6_3];
                v7_0 = mTimer.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTimer.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTimer.mpArray));
    }
    mTimer.mpArray = nullptr;
    mTimer.mBufsiz = 0;
    mTimer.mLength = 0;
}

void cQuestTaskParam::setKeyItemPoint(u32 idx, u32 pt) {
    bool isFind = false;
    const u32 keyItemNum = mKeyItemPoint.length();
    for (u32 i = 0; i < keyItemNum; i++) {
        cQuestPoint* pPt = mKeyItemPoint[i];
        if (pPt->mIdx == idx) {
            isFind = true;
            pPt->mValue = pt;
            break;
        }
    }
    if (!isFind) {
        cQuestPoint* pKeyItemPoint = new (16) cQuestPoint(idx, pt);
        if (pKeyItemPoint != nullptr) {
            mKeyItemPoint.add(pKeyItemPoint);
        }
    }
}

u32 cQuestTaskParam::getKeyItemPoint(u32 idx) const {
    if (mKeyItemPoint.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mKeyItemPoint.mpArray[i]) + 8)) == idx) {
                return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mKeyItemPoint.mpArray[i]) + 12);
            }
            i += 1u;
        } while (i < mKeyItemPoint.mLength);
    }
    return 0;
}

void cQuestTaskParam::setRandom(u32 idx, s32 value) {
    const u32 randNum = mRandomValue.length();
    for (u32 i = 0; i < randNum; i++) {
        if (mRandomValue[i]->mIdx == idx) {
            return;
        }
    }
    cQuestPoint* pRndValue = new (16) cQuestPoint(idx, value);
    if (pRndValue != nullptr) {
        mRandomValue.add(pRndValue);
    }
}

bool cQuestTaskParam::hasRandom(u32 idx) const {
    if (mRandomValue.mLength != 0) {
        u32 i = 0;
        do {
            cQuestPoint* pRndValue = static_cast<cQuestPoint*>(mRandomValue.mpArray[i]);
            if (pRndValue->mIdx == idx) {
                return true;
            }
            i += 1u;
        } while (i < mRandomValue.mLength);
    }
    return false;
}

s32 cQuestTaskParam::getRandom(u32 idx) const {
    if (mRandomValue.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mRandomValue.mpArray[i]) + 8)) == idx) {
                return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mRandomValue.mpArray[i]) + 12));
            }
            i += 1u;
        } while (i < mRandomValue.mLength);
    }
    return 0;
}

void cQuestTaskParam::resetRandom(u32 idx) {
    // Approximate from the ELF
    const u32 randNum = mRandomValue.mLength;
    if (randNum != 0) {
        MtObject* * v0_1 = mRandomValue.getBuffer();
        unsigned int i0_2 = 0;
        unsigned int i3_3;
        u32 v6_0;
        unsigned int v7_1;
        u32 v7_2;
        unsigned int v7_3;
        for (;;) {
            MtObject* v3_5 = v0_1[static_cast<int>(i0_2)];
            cQuestPoint* pRndValue = static_cast<cQuestPoint*>(v3_5);
            if (pRndValue->mIdx == idx) {
                i3_3 = 0;
                for (;;) {
                    if (v3_5 == v0_1[i3_3]) {
                        if (!mRandomValue.mAutoDelete) {
                            v6_0 = randNum;
                        } else {
                            if (v3_5 == nullptr) {
                                v6_0 = randNum;
                            } else {
                                delete v3_5;
                                v6_0 = mRandomValue.mLength;
                            }
                        }
                        if ((i3_3 + 1u) < v6_0) {
                            v7_1 = i3_3 + 1u;
                            v7_2 = v6_0;
                            v7_3 = i3_3;
                            for (;;) {
                                mRandomValue.mpArray[v7_3] = mRandomValue.mpArray[v7_1];
                                if (v7_2 != (v7_1 + 1u)) {
                                    v7_3 = v7_1;
                                    v7_1 = v7_1 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                        mRandomValue.mLength = v6_0 - 1u;
                        break;
                    } else {
                        if ((i3_3 + 1u) < randNum) {
                            i3_3 = i3_3 + 1u;
                        } else {
                            break;
                        }
                    }
                }
                if (v3_5 != nullptr) {
                    delete v3_5;
                    return;
                } else {
                    break;
                }
                break;
            }
            if ((i0_2 + 1u) < randNum) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
}

void cQuestTaskParam::setTimer(u32 idx, s32 sec) {
    const u32 timerNum = mTimer.length();
    for (u32 i = 0; i < timerNum; i++) {
        cQuestPoint* pTimer = mTimer[i];
        if (pTimer->mIdx == idx) {
            return;
        }
    }
    cQuestPoint* pTimer = new (16) cQuestPoint(idx, sec);
    if (pTimer != nullptr) {
        mTimer.add(pTimer);
    }
}

s32 cQuestTaskParam::getTimer(u32 idx) const {
    if (mTimer.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mTimer.mpArray[i]) + 8)) == idx) {
                return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mTimer.mpArray[i]) + 12));
            }
            i += 1u;
        } while (i < mTimer.mLength);
    }
    return -1;
}

void cQuestTaskParam::endTimer(u32 idx) {
    const u32 timerNum = mTimer.mLength;
    if (timerNum != 0) {
        MtObject* * v0_1 = mTimer.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 8)) == idx) {
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 12) = 0;
            }
            if (timerNum != (i0_2 + 1u)) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
}

void cQuestTaskParam::resetTimer(u32 idx) {
    // Approximate from the ELF
    const u32 timerNum = mTimer.mLength;
    if (timerNum != 0) {
        MtObject* * v0_1 = mTimer.getBuffer();
        unsigned int i0_2 = 0;
        unsigned int i3_3;
        u32 v6_0;
        unsigned int v7_1;
        u32 v7_2;
        unsigned int v7_3;
        for (;;) {
            MtObject* v3_5 = v0_1[static_cast<int>(i0_2)];
            cQuestPoint* pTimer = static_cast<cQuestPoint*>(v3_5);
            if (pTimer->mIdx == idx) {
                i3_3 = 0;
                for (;;) {
                    if (v3_5 == v0_1[i3_3]) {
                        if (!mTimer.mAutoDelete) {
                            v6_0 = timerNum;
                        } else {
                            if (v3_5 == nullptr) {
                                v6_0 = timerNum;
                            } else {
                                delete v3_5;
                                v6_0 = mTimer.mLength;
                            }
                        }
                        if ((i3_3 + 1u) < v6_0) {
                            v7_1 = i3_3 + 1u;
                            v7_2 = v6_0;
                            v7_3 = i3_3;
                            for (;;) {
                                mTimer.mpArray[v7_3] = mTimer.mpArray[v7_1];
                                if (v7_2 != (v7_1 + 1u)) {
                                    v7_3 = v7_1;
                                    v7_1 = v7_1 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                        mTimer.mLength = v6_0 - 1u;
                        break;
                    } else {
                        if ((i3_3 + 1u) < timerNum) {
                            i3_3 = i3_3 + 1u;
                        } else {
                            break;
                        }
                    }
                }
                if (v3_5 != nullptr) {
                    delete v3_5;
                    return;
                } else {
                    break;
                }
                break;
            }
            if ((i0_2 + 1u) < timerNum) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
}

u32 cQuestTaskParam::getOrderConditionNum() const {
    return mOrderConditions.mLength;
}

u32 cQuestTaskParam::getOrderConditionType(u32 Idx) const {
    if (Idx < mOrderConditions.mLength) {
        return static_cast<u32>(static_cast<nQuest::cOrderCondition*>(mOrderConditions.mpArray[Idx])->getConditionType());
    } else {
        return 0;
    }
}

MT_CTSTR cQuestTaskParam::getOrderConditionParamMessage(u32 idx, u32 paramIdx) const {
    if (idx < mOrderConditions.mLength) {
        if (paramIdx == 1) {
            return static_cast<nQuest::cOrderCondition*>(mOrderConditions.mpArray[idx])->getConditionParam2Message();
        } else {
            if (paramIdx == 0) {
                return static_cast<nQuest::cOrderCondition*>(mOrderConditions.mpArray[idx])->getConditionParam1Message();
            } else {
                return "";
            }
        }
    } else {
        return "";
    }
}

nQuest::RET_DISABLE_ORDER_CONDITION_TYPE cQuestTaskParam::getEnableOrderList() const {
    return nQuest::getEnableOrderList(mOrderConditions);
}

bool cQuestTaskParam::loadOrderConditionQuest() {
    bool isLoadNow = false;
    const u32 orderNum = getOrderConditionNum();
    for (u32 i = 0; i < orderNum; i++) {
        nQuest::cOrderCondition* pCondition = mOrderConditions[i];
        isLoadNow |= !pCondition->loadConditionInfo();
    }
    return !isLoadNow;
}

void cQuestTaskParam::resetOrderCondition() {
    if (mOrderConditions.mLength != 0) {
        u32 v0_0 = mOrderConditions.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mOrderConditions.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mOrderConditions.mpArray[i0_3];
                v1_0 = mOrderConditions.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mOrderConditions.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mOrderConditions.mpArray));
    }
    mOrderConditions.mpArray = nullptr;
    mOrderConditions.mBufsiz = 0;
    mOrderConditions.mLength = 0;
}

void cQuestTaskParam::addOrderCondition(u32 Type, s32 Param1, s32 Param2) {
    nQuest::cOrderCondition* pCondition = new (16u) nQuest::cOrderCondition(Type, Param1, Param2);
    mOrderConditions.add(pCondition);
}

void cQuestTaskParam::updateOrderConditionMsg() {
    u32 i = 0;
    if (mOrderConditions.mLength != 0) {
        do {
            if (mOrderConditions.getBuffer()[static_cast<int>(i)] != nullptr) {
                static_cast<nQuest::cOrderCondition*>(mOrderConditions.getBuffer()[static_cast<int>(i)])->updateConditionMessage();
            }
            i += 1u;
        } while (i < mOrderConditions.mLength);
    }
}

cQuestTaskParam& cQuestTaskParam::onTaskState(cQuestTaskParam::TASK_STATE taskState) {
    mTaskStatus |= 1 << taskState;
    return *this;
}

cQuestTaskParam& cQuestTaskParam::offTaskState(cQuestTaskParam::TASK_STATE taskState) {
    mTaskStatus &= ~(1 << taskState);
    return *this;
}

bool cQuestTaskParam::checkTaskState(u32 questState) const {
    return ((mTaskStatus >> (questState & 31u)) & 1u) != 0;
}

bool cQuestTaskParam::isEndDistribution() const {
    if (mEndDistributionData.getTime() != 0) {
        return mEndDistributionData.getTime() < static_cast<sNetworkExt*>(sNetwork::getInstance())->mWorldServerTime.mTime;
    } else {
        return false;
    }
}

const MtTime& cQuestTaskParam::getEndDistributionData() {
    return mEndDistributionData;
}

u32 cQuestTaskParam::getBaseLevel() const {
    return mBaseLevel;
}

bool cQuestTaskParam::isDiscovery() const {
    return mIsDiscovery;
}

cQuestTaskParam& cQuestTaskParam::setDiscovery(bool isDiscovery) {
    mIsDiscovery = isDiscovery;
    return *this;
}

u32 cQuestTaskParam::getNpcId() const {
    return mNpcId;
}

u32 cQuestTaskParam::getClearNum() const {
    return mClearNum;
}

nQuest::REPEAT_BONUS_TYPE cQuestTaskParam::getRepeatBonusType() const {
    return static_cast<nQuest::REPEAT_BONUS_TYPE>(mRepeatBonus.mType);
}

u32 cQuestTaskParam::getRepeatBonusParam() const {
    return mRepeatBonus.mParam;
}

u32 cQuestTaskParam::getNextRepeatBonusNum() const {
    return mRepeatBonus.mNum;
}

u32 cQuestTaskParam::getAreaId() const {
    return mAreaId;
}

u32 cQuestTaskParam::getAreaPoint() const {
    return mAreaPoint;
}

u32 cQuestTaskParam::getExp() const {
    return mExp;
}

u32 cQuestTaskParam::getGold() const {
    return mGold;
}

u32 cQuestTaskParam::getRim() const {
    return mRim;
}

u32 cQuestTaskParam::getUndiscoverItemId() const {
    return mUndiscoveryItemId;
}

u32 cQuestTaskParam::getUndiscoverExp() const {
    return mUndiscoveryExp;
}

u32 cQuestTaskParam::getUndiscoverGold() const {
    return mUndiscoveryGold;
}

u32 cQuestTaskParam::getUndiscoverRim() const {
    return mUndiscoveryRim;
}

u16 cQuestTaskParam::getOrderLimit() const {
    return mOrderLimit;
}

u32 cQuestTaskParam::getCP() const {
    return mGetCP;
}

u32 cQuestTaskParam::getBoardType() const {
    return mBoardType;
}

const nQuest::cFixRewardData* cQuestTaskParam::getSelectReward(u32 idx) const {
    return (idx == 0) ? (&mSelectReward[0]) : static_cast<const nQuest::cFixRewardData*>(nullptr);
}

const nQuest::cRewardData* cQuestTaskParam::getFixReward(u32 idx) const {
    if (idx <= 7u) {
        return &mFixReward[idx];
    } else {
        return nullptr;
    }
}

u32 cQuestTaskParam::getRandomRewardNum() const {
    return mRandomRewardNum;
}

u32 cQuestTaskParam::getChargeRewardNum() const {
    return mChargeRewardNum;
}

u32 cQuestTaskParam::getProgressBonusNum() const {
    return mProgressBonusNum;
}

cQuestTaskParam::cQuestTaskParam() : mTaskStatus(0), mItemRankAvg(0), mAreaPoint(0), mExp(0), mGold(0), mRim(0), mUndiscoveryExp(0), mUndiscoveryGold(0), mUndiscoveryRim(0), mUndiscoveryItemId(0), mNpcId(0), mClearNum(0), mOrderLimit(0), mGetCP(0), mBoardType(1), mQuestType(nQuest::QUEST_TYPE_MANAGER_NUM), mBaseLevel(0), mAreaId(0), mRandomRewardNum(0), mChargeRewardNum(0), mProgressBonusNum(0), mIsDiscovery(false), mHasHint(false), mEnableCancel(false), mIsTutorialGuide(false) {
}

cQuestTaskParam::~cQuestTaskParam() {
    mKeyItemPoint.deleteAll(true);
    mRandomValue.deleteAll(true);
    mTimer.deleteAll(true);
    mOrderConditions.deleteAll(true);
}

void cQuestTaskParam::createProperty(MtPropertyList& s) {
}

MtUI* cQuestTaskParam::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

inline cQuestTaskParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTaskParam::MyDTI cQuestTaskParam::DTI("cQuestTaskParam", &::MtObject::DTI, 496ul, 0u, 0u);

MtObject* cQuestTaskParam::MyDTI::newInstance() const {
    return new (16u) cQuestTaskParam;
}

const MtDTI& cQuestTaskParam::cQuestPoint::getDTI() const {
    return cQuestTaskParam::cQuestPoint::DTI;
}

cQuestTaskParam::cQuestPoint::~cQuestPoint() {
}

void cQuestTaskParam::cQuestPoint::createProperty(MtPropertyList& s) {
}

inline cQuestTaskParam::cQuestPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestTaskParam::cQuestPoint::MyDTI cQuestTaskParam::cQuestPoint::DTI("cQuestTaskParam::cQuestPoint", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cQuestTaskParam::cQuestPoint::MyDTI::newInstance() const {
    return new (16u) cQuestTaskParam::cQuestPoint;
}

template MtTypedArray<cQuestTaskParam::cQuestPoint>::~MtTypedArray();

template MtTypedArray<nQuest::cOrderCondition>::~MtTypedArray();

