// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "cCharacterData.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Community.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/PacketData/Search.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEquipData.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetSerializer.h"
#include "../../generated/shared/nAbility.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cCharacterData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCharacterData::MyDTI cCharacterData::DTI("cCharacterData", &::MtObject::DTI, 13128ul, 0u, 0u);

MtObject* cCharacterData::MyDTI::newInstance() const {
    return new (16u) cCharacterData;
}

void* cCharacterData::operator new[](size_t sz, u32 align) {
    return cCharacterData::getAllocator()->memAlloc(sz, align, cCharacterData::DTI.getID());
}

void cCharacterData::operator delete[](void* p_addr) {
    cCharacterData::getAllocator()->memFree(p_addr);
}

cCharacterData::cCharacterData() {
    mCharData.mpEquipData = nullptr;
    setDefaultCharacterData(false);
    mLastQuickSetting = 0u;
}

__attribute__((weak)) void cCharacterData::setDefaultCharacterData(bool bAddItem) {
    DDON_STUB("cCharacterData::setDefaultCharacterData")
    /* stub */
}

cCharacterData::~cCharacterData() {
    if (mCharData.mpEquipData == nullptr) {
        return;
    }
    delete mCharData.mpEquipData;
    mCharData.mpEquipData = nullptr;
}

void cCharacterData::createProperty(MtPropertyList& s) {
}

MtUI* cCharacterData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cCharacterData::stSearchFilterSetting::setDefaultData() {
    memset(mSettingName, 0, sizeof(mSettingName));
    snprintf(mSettingName, sizeof(mSettingName), "設定名 PS3なら変更可能");
    mSex = SEX_ALL;
    mJobSetting = false;
    mJob = JOB_ALL;
    mRankSetting = false;
    mRankMin = 1;
    mRankMax = 1;
    mSkillSetting = false;
    mSkillBit = SKILL_ATTR_ALL;
    mOrbSetting = false;
    mOrbMin = 0;
    mOrbMax = 0;
    mCommunity = COMMUNITY_NONE;
    mPlayPurpose1 = 1;
    mPlayPurpose2 = 1;
    mPlayStyle = 1;
    mPartyNum = 3;
    mPawnNum = 2;
    mAchivement = ACHIVEMENT_NONE;
    mPersona = 0;
    mCraftRankSetting = false;
    mCraftRankMin = 1;
    mCraftRankMax = 1;
    for (u32 i = 0; i < 10; i++) {
        mCraftSkillSetting[i] = false;
        mCraftSkillMin[i] = 1;
        mCraftSkillMax[i] = 1;
    }
    mQuickPartyNum = 4;
    mQuickPawnJoin = true;
    mQuickPartyBalance = true;
    mQuickLevelBalance = true;
    mClanNameType = CLAN_NAME_TYPE_FULL;
    memset(mClanName, 0, sizeof(mClanName));
    mClanMotto = 0;
    mClanDay = 0;
    mClanHour = 0;
    mClanFeature = 0;
    mMemberNumSetting = false;
    mMemberNumMin = 1;
    mMemberNumMax = 1;
    mItemRankSetting = false;
    mItemRankMin = 0;
    mItemRankMax = 0;
    memset(&mCharacterName, 0, sizeof(mCharacterName));
    memset(mPawnName, 0, sizeof(mPawnName));
    mPasswordNG = true;
    mIgnoreName = false;
}

__attribute__((weak)) void cCharacterData::copyData(const cCharacterData& src) {
    DDON_STUB("cCharacterData::copyData")
    /* stub */
}

__attribute__((weak)) bool cCharacterData::serialize(BitWriter& w) const {
    DDON_STUB("cCharacterData::serialize")
    return {};
}

bool cCharacterData::deserialize(BitReader& r) {
    mCharData.mVersion = r.readU32();
    if (mCharData.mVersion >= 9) {
        mCharData.mReleaseVersion = r.readU32();
    }
    if (mCharData.mVersion >= 2) {
        for (u32 i = 0; i < 16; i++) {
            mCharData.mCheckPawnHistory[i].deserialize(r, mCharData.mVersion);
        }
    }
    deserializeQuestEtcF(r, mCharData.mVersion);
    mCharData.mTutorialGuide.readData(r, CHARACTER_DATA_VERSION, mCharData.mVersion);
    mCharData.mJobMasterInfo.readData(r, CHARACTER_DATA_VERSION, mCharData.mVersion);
    if (mCharData.mVersion >= stAreaMasterInfo::AREAMASTER_TALK_INIT_VERSION) {
        mCharData.mAreaMasterInfo.readData(r, CHARACTER_DATA_VERSION, mCharData.mVersion);
    } else {
        for (u32 i = 0; i < stAreaMasterInfo::AREAMASTER_TALK_NUM; i++) {
            if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mAreaMasterTalk.isOn(i)) {
                mCharData.mAreaMasterInfo.onAreaMasterTalked(i);
            }
        }
    }
    mCharData.mEnteredLandInfo.readData(r, CHARACTER_DATA_VERSION, mCharData.mVersion);
    if (mCharData.mVersion >= 15) {
        mCharData.mIsAppraiseTalked = r.readBool();
    }
    if (mCharData.mVersion >= 7) {
        mCharData.mOption.deserialize(r, mCharData.mVersion, mCharData.mReleaseVersion);
    }
    if (mCharData.mVersion >= 10) {
        for (u32 i = 0; i < 2; i++) {
            mCharData.mChatCstmCh[i].deserialize(r, mCharData.mVersion, mCharData.mReleaseVersion);
        }
    }
    mCharData.mVersion = CHARACTER_DATA_VERSION;
    return true;
}

bool cCharacterData::stTutorialGuide::writeData(BitWriter& w, u32 SaveVersion) const {
    w.writeU32(mFinishTutorial[0]);
    w.writeU32(mFinishTutorial[1]);
    w.writeU32(mFinishTutorial[2]);
    w.writeU32(mFinishTutorial[3]);
    w.writeU32(mFinishTutorial[4]);
    w.writeU32(mFinishTutorial[5]);
    w.writeU32(mFinishTutorial[6]);
    w.writeU32(mFinishTutorial[7]);
    w.writeU32(mFinishTutorial[8]);
    w.writeU32(mFinishTutorial[9]);
    w.writeU32(mFinishTutorial[10]);
    w.writeU32(mFinishTutorial[11]);
    w.writeU32(mFinishTutorial[12]);
    w.writeU32(mFinishTutorial[13]);
    w.writeU32(mFinishTutorial[14]);
    w.writeU32(mFinishTutorial[15]);
    w.writeU32(mLatestTutorial[0]);
    w.writeU32(mLatestTutorial[1]);
    w.writeU32(mLatestTutorial[2]);
    w.writeU32(mLatestTutorial[3]);
    w.writeU32(mLatestTutorial[4]);
    return true;
}

bool cCharacterData::stOptionData::serialize(BitWriter& w) const {
    w.writeBool(mIsCamRevise);
    w.writeBool(mIsCamDrama);
    w.writeU8(mCamRangeMagic);
    w.writeU8(mCamRangeBow);
    w.writeU8(mCamPosType);
    w.writeBool(mIsMenuWindowOffAuto);
    w.writeU8(mDefaultRimWarpTabPos);
    w.writeBool(mIsPartyBattleBGM);
    w.writeU32(mPlayerIdlingEmotion);
    w.writeU8(mPlayerIdlingEmotionTime);
    w.writeBool(mIsRotMiniMap);
    w.writeU8(mAlphaMiniMap);
    w.writeBool(mIsMapDispName);
    w.writeBool(mIsDispCharges);
    w.writeBool(mIsTutorialAnnounce);
    w.writeBool(mIsMatchingAnnounce);
    w.writeU8(mAlphaHUDCmn);
    w.writeBool(mIsQuestActiveAuto);
    w.writeBool(mIsDispQuestGuide);
    w.writeBool(mIsQuestGuideAuto);
    w.writeU8(mQuestGuidePrio);
    w.writeBool(mIsDyingFilterDisp);
    w.writeBool(mIsMailBoxDispWarning);
    w.writeU8(mHeaderDispType);
    mHeaderNameDispParty.serialize(w);
    mHeaderNameDispOther.serialize(w);
    w.writeBool(mIsHeaderNameNpcName);
    w.writeBool(mIsHeaderNameNpcClass);
    w.writeBool(mIsHeaderNameOmName);
    mChatLogNameDisp.serialize(w);
    w.writeBool(mIsChatLogTimeStamp);
    w.writeU8(mAlphaChat);
    for (u32 i = 0; i < 12; i++) {
        w.writeU8(mChatChFilterColor[i]);
        w.writeU8(mChatChFilterSE[i]);
    }
    w.writeBool(mIsClockDispPing);
    w.writeBool(mIsClockDispTime);
    w.writeU8(mClockDispType);
    w.writeBool(mIsClockDispCh);
    w.writeBool(mIsEngageDisp);
    w.writeBool(mIsAchievementDispAnnounce);
    w.writeBool(mIsRewardBoxDispWarning);
    w.writeBool(mIsMiniMapAutoScale);
    return true;
}

void cCharacterData::stTutorialGuide::readData(BitReader& r, u32 CurrentVersion, u32 LoadVersion) {
    if (LoadVersion > 4u) {
        mFinishTutorial[0] = r.readU32();
        mFinishTutorial[1] = r.readU32();
        mFinishTutorial[2] = r.readU32();
        mFinishTutorial[3] = r.readU32();
        mFinishTutorial[4] = r.readU32();
        mFinishTutorial[5] = r.readU32();
        mFinishTutorial[6] = r.readU32();
        mFinishTutorial[7] = r.readU32();
        mFinishTutorial[8] = r.readU32();
        mFinishTutorial[9] = r.readU32();
        mFinishTutorial[10] = r.readU32();
        mFinishTutorial[11] = r.readU32();
        mFinishTutorial[12] = r.readU32();
        mFinishTutorial[13] = r.readU32();
        mFinishTutorial[14] = r.readU32();
        mFinishTutorial[15] = r.readU32();
        mLatestTutorial[0] = r.readU32();
        mLatestTutorial[1] = r.readU32();
        mLatestTutorial[2] = r.readU32();
        mLatestTutorial[3] = r.readU32();
        mLatestTutorial[4] = r.readU32();
    }
}

bool cCharacterData::stOptionData::deserialize(BitReader& r, u32 version, u32 releaseVersion) {
    mIsCamRevise = r.readBool();
    if (version >= 11) {
        mIsCamDrama = r.readBool();
    }
    if (version >= 17) {
        mCamRangeMagic = r.readU8();
        mCamRangeBow = r.readU8();
    }
    mCamPosType = r.readU8();
    mIsMenuWindowOffAuto = r.readBool();
    if (version >= 19) {
        mDefaultRimWarpTabPos = r.readU8();
    }
    mIsPartyBattleBGM = r.readBool();
    mPlayerIdlingEmotion = r.readU32();
    mPlayerIdlingEmotionTime = r.readU8();
    mIsRotMiniMap = r.readBool();
    mAlphaMiniMap = r.readU8();
    mIsMapDispName = r.readBool();
    mIsDispCharges = r.readBool();
    if (version >= 12) {
        mIsTutorialAnnounce = r.readBool();
        mIsMatchingAnnounce = r.readBool();
    }
    mAlphaHUDCmn = r.readU8();
    if (version >= 8) {
        mIsQuestActiveAuto = r.readBool();
    }
    mIsDispQuestGuide = r.readBool();
    mIsQuestGuideAuto = r.readBool();
    mQuestGuidePrio = r.readU8();
    mIsDyingFilterDisp = r.readBool();
    mIsMailBoxDispWarning = r.readBool();
    mHeaderDispType = r.readU8();
    if (releaseVersion < 2) {
        if (mHeaderDispType == 1) {
            mHeaderDispType = 4;
        }
    }
    mHeaderNameDispParty.deserialize(r, version);
    mHeaderNameDispOther.deserialize(r, version);
    mIsHeaderNameNpcName = r.readBool();
    mIsHeaderNameNpcClass = r.readBool();
    mIsHeaderNameOmName = r.readBool();
    mChatLogNameDisp.deserialize(r, version);
    mIsChatLogTimeStamp = r.readBool();
    mAlphaChat = r.readU8();
    for (u32 i = 0; i < 12; i++) {
        mChatChFilterColor[i] = r.readU8();
        mChatChFilterSE[i] = r.readU8();
    }
    mIsClockDispPing = r.readBool();
    mIsClockDispTime = r.readBool();
    mClockDispType = r.readU8();
    mIsClockDispCh = r.readBool();
    mIsEngageDisp = r.readBool();
    mIsAchievementDispAnnounce = r.readBool();
    mIsRewardBoxDispWarning = r.readBool();
    if (version >= 18) {
        mIsMiniMapAutoScale = r.readBool();
    }
    return true;
}

void cCharacterData::setInviteWait(bool flag, bool sendFlag) {
    mCharData.mMatchProfile.mInviteWait = flag;
}

void cCharacterData::setKeyboardSetting(MT_CTSTR titleStr, MT_CTSTR defStr, s32 size) {
    sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_JAPANESE, titleStr, defStr, size);
}

void cCharacterData::setRefPawnHistry(u32 pawnId, const cCharacterData::stPawnData* pPawnData) {
    if (pPawnData == nullptr) {
        return;
    }
    u64 saveDate = 0;
    for (u32 i = 0; i < pPawnData->mCardPawnRentalListNum; i++) {
        const stCardPawnRental& info = pPawnData->mCardPawnRentalList[i];
        if (saveDate < info.mReturnDate) {
            saveDate = info.mReturnDate;
        }
    }
    setRefPawnHistry(pawnId, saveDate);
}

bool cCharacterData::existNewPawnHistry(u32 pawnId, u64 lastDate) {
    if (lastDate == 0) {
        return false;
    }
    stCheckPawnHistoryData* pData = getPawnHistryData(pawnId);
    if (pData != nullptr && pData->mPawnId == pawnId && pData->mCheckDate >= lastDate) {
        return false;
    }
    return true;
}

bool cCharacterData::marshalPawnHistry() {
    bool isChange = false;
    for (u32 i = 0; i < 16; i++) {
        const u32 pawnId = mCharData.mCheckPawnHistory[i].mPawnId;
        if (pawnId != 0) {
            cPawnListParam* pParam = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnListParamMyPawn(pawnId);
            if (pParam == nullptr) {
                mCharData.mCheckPawnHistory[i].setDefaultData();
                isChange = true;
            }
        }
    }
    return isChange;
}

void cCharacterData::setServerMessageSet() {
    CharacterMsgSetVec list;
    list.setAutoDelete(true);
    setMesseageSetPacket(list);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setMessageSetList(list);
}

void cCharacterData::setMesseageSetPacket(CharacterMsgSetVec& list) {
    list.deleteAll(true);
    for (s32 i = 0; i < 6; i++) {
        const nCharacterData::stMessageSet& msgSet = mCharData.mMessageSet[i];
        CDataCharacterMsgSet* pMessageSet = new (16u) CDataCharacterMsgSet;
        u32 messageSetNo = i + 1;
        if (pMessageSet != nullptr) {
            pMessageSet->m_unSetNo = messageSetNo;
            pMessageSet->m_wstrMsgSetName = msgSet.setName;
            pMessageSet->m_CharacterMessageList.setAutoDelete(true);
            for (u32 j = 0; j < 10; j++) {
                u32 messageNo = j + 1;
                CDataCharacterMessage* pMessage = new (16u) CDataCharacterMessage;
                if (pMessage != nullptr) {
                    pMessage->m_unMessageNo = messageNo;
                    pMessage->m_wstrMessage = msgSet.message[j];
                    pMessage->m_unEmotion = msgSet.mEmotion[j];
                    pMessage->m_bEmotoChat = msgSet.mEmotToChat[j];
                    pMessageSet->m_CharacterMessageList.add(pMessage);
                }
            }
            list.add(pMessageSet);
        }
    }
}

u8 cCharacterData::stOptionData::stNameDisp::GetNameType(u8 nameDispType) {
    static const u8 name_types[5] = {
        0,
        1,
        3,
        2,
        4,
    };
    if (nameDispType <= 4) {
        return name_types[nameDispType];
    } else {
        return 0;
    }
}

nNet::PAWN_SHARE_RANGE cCharacterData::stOptionData::getHeaderShareRange() const {
    static const nNet::PAWN_SHARE_RANGE share_ranges[5] = {
        static_cast<const nNet::PAWN_SHARE_RANGE>(1),
        static_cast<const nNet::PAWN_SHARE_RANGE>(2),
        static_cast<const nNet::PAWN_SHARE_RANGE>(3),
        static_cast<const nNet::PAWN_SHARE_RANGE>(4),
        static_cast<const nNet::PAWN_SHARE_RANGE>(5),
    };
    if (mHeaderDispType <= 4) {
        return share_ranges[mHeaderDispType];
    } else {
        return nNet::PAWN_SHARE_RANGE_ANYONE;
    }
}

void cCharacterData::SCM::stSCMPlt::init() {
    mExecType = 0;
    mF32Data = 0.0f;
    mMenuId = 0;
    this->mU32Data = 0;
}

__attribute__((weak)) void cCharacterData::stSearchFilterSetting::setSearchFilter(s32 filterType) {
    DDON_STUB("cCharacterData::stSearchFilterSetting::setSearchFilter")
    /* stub */
}

void cCharacterData::stSearchFilterSetting::addSearchType(MtTypedArray<CDataCommonU8>& List, u8 type) {
    CDataCommonU8* pNew = new (16u) CDataCommonU8;
    if (pNew != nullptr) {
        pNew->m_ucvalue = type;
        List.add(pNew);
    }
}

void cCharacterData::stSearchFilterSetting::initSearchFilter(s32 filterType) {
    setDefaultData();
    cContextInstHm * pInstHm = sContextManager::getInstance()->getContextMyPlayer();
    const u32 nowLv = cContextInterface::getLv(pInstHm, nullptr);
    const u32 nowItemRank = cContextInterface::getContextEquipConst(pInstHm).getItemRankAverage();
    if (filterType == 5) {
        mRankSetting = true;
        mRankMin = nowLv;
        mRankMax = nowLv;
        mJob = 0;
        u32 job = cContextInterface::getJob(pInstHm);
        setJobSetting(job);
        mItemRankSetting = true;
        mItemRankMin = nowItemRank < 4 ? 1 : nowItemRank - 3;
        mItemRankMax = nowItemRank;
    } else if (filterType == 2) {
        if (mRankMin > nowLv) {
            mRankMin = nowLv;
        }
        if (mRankMax < nowLv) {
            mRankMax = nowLv;
        }
    } else {
        mRankMin = nowLv < 4 ? 1 : nowLv - 3;
        mRankMax = static_cast<s32>(nowLv) >= sGame::getInstance()->mLimitJobLevel - 3 ? sGame::getInstance()->mLimitJobLevel : nowLv + 3;
        mCraftRankMin = 1;
        mCraftRankMax = sGame::getInstance()->mLimitCraftLevel;
        for (u32 i = 0; i < 10; ++i) {
            mCraftSkillMin[i] = 1;
            mCraftSkillMax[i] = sGame::getInstance()->mLimitCraftSkillLevel;
        }
        mItemRankMin = nowItemRank < 4 ? 1 : nowItemRank - 3;
        mItemRankMax = nowItemRank + 3 <= 999 ? nowItemRank + 3 : 999;
        if (filterType == 0) {
            mRankSetting = true;
        }
    }
}

void cCharacterData::stMatchProfile::setServer() {
    CMatchingProfile profile;
    // workaround
    new (&profile.m_wstrComment) MtString;
    profile.m_unObjectiveType2 = 0;
    profile.m_unPlayStyle = 0;
    profile.m_unCurrentJobLevel = 0;
    profile.m_unObjectiveType1 = 0;
    profile.m_bIsJoinParty = true;
    profile.m_unObjectiveType1 = mPlayPurposeMain;
    profile.m_unObjectiveType2 = mPlayPurposeSub;
    profile.m_unPlayStyle = mPlayStyle;
    profile.m_wstrComment = mComment;
    profile.m_bIsJoinParty = mInviteWait;
    profile.m_ucEntryJob = static_cast<u8>(mEntryJob);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setMatchingProfile(profile);
}

const MtDTI& cCharacterData::getDTI() const {
    return cCharacterData::DTI;
}

void cCharacterData::stPawnData::setDefaultData() {
    mVersion = CHARACTER_DATA_VERSION;
    mValid = false;
    mStatus = 0;
    mCurrentJob = nHuman::JOB_ID_01;
    mEquipData.setDefaultData();
    setLv();
    for (u32 i = nHuman::JOB_ID_TOP; i < nHuman::JOB_ID_END; i++) {
        mJobInfo[nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(i))].initJobStatus(static_cast<nHuman::JOB_ENUM>(i));
    }
    mBaseInfo.init();
    memset(&mCustomSkillLv, 0, sizeof(mCustomSkillLv));
    for (u32 i = 0; i < 10; i++) {
        cSkillLvNormal& skills = mNormalSkillLv[i];
        for (u32 j = 0; j < 10; j++) {
            skills[j] = static_cast<nHuman::HM_SKILL_LV>(0);
        }
    }
    for (u32 i = 0; i < 2; i++) {
        mCustomSkillPalletL[i] = nHuman::CUSTOM_SKILL_ID_NONE;
        mCustomSkillPalletR[i] = nHuman::CUSTOM_SKILL_ID_NONE;
    }
    for (u32 i = 0; i < 10; i++) {
        Ability& ability = mAbilityInfoList[i];
        ability.mAbilityId = nAbility::ABILITY_ID_NONE;
        ability.mLevel = 1;
    }
    mMaxAbilityCost = 0;
    for (u32 i = 0; i < 10; i++) {
        mCraftExt[i] = 0;
    }
    mCraftExp = 0;
    mCraftRank = 0;
    mCraftRankLimit = 0;
    mCraftPoint = 0;
    mAdventureCount = 0;
    mCraftCount = 0;
    mCharacterEdit.init();
    mAutoMotion.fill(1);
    mCharacterEdit.mPersonality = 1;
    mCharacterEdit.mSpeechFreq = 1;
    mCardDogmaOrb.setDefaultData();
    mCardJobOrbTree.setDefaultData();
    mCardPawnValue.setDefaultData();
    for (u32 idx = 0; idx < 20; idx++) {
        mCardPawnRentalList[idx].setDefaultData();
    }
    mCardPawnRentalListNum = 0;
    mOwnerInfo.m_unCharacterID = 0;
    mOwnerInfo.m_CharacterName.m_wstrFirstName = "";
    mOwnerInfo.m_CharacterName.m_wstrLastName = "";
    mOwnerInfo.m_wstrClanName = "";
    mComment = "";
    mRentalCost = 0;
    mShareRange = nNet::PAWN_SHARE_RANGE_NOBODY;
    mValidInfoBit = VALID_INFO_NONE;
}

