// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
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
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nNet.h"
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

const MtDTI& cCharacterData::getDTI() const {
    return cCharacterData::DTI;
}

void* cCharacterData::operator new[](size_t sz, u32 align) {
    return cCharacterData::getAllocator()->memAlloc(sz, align, cCharacterData::DTI.getID());
}

void cCharacterData::operator delete[](void* p_addr) {
    cCharacterData::getAllocator()->memFree(p_addr);
}

cCharacterData::cCharacterData() {
    DDON_STUB("cCharacterData::cCharacterData")
    /* stub */
}

cCharacterData::~cCharacterData() {
    // Approximate from the ELF
    if (mCharData.mpEquipData == nullptr) {
        return;
    }
    delete mCharData.mpEquipData;
    mCharData.mpEquipData = nullptr;
}

__attribute__((weak)) void cCharacterData::createProperty(MtPropertyList& s) {
}

MtUI* cCharacterData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) bool cCharacterData::serialize(BitWriter& w) const {
    DDON_STUB("cCharacterData::serialize")
    return {};
}

__attribute__((weak)) bool cCharacterData::deserialize(BitReader& r) {
    DDON_STUB("cCharacterData::deserialize")
    return {};
}

__attribute__((weak)) void cCharacterData::setDefaultCharacterData(bool bAddItem) {
    DDON_STUB("cCharacterData::setDefaultCharacterData")
    /* stub */
}

__attribute__((weak)) void cCharacterData::setServerMessageSet() {
    DDON_STUB("cCharacterData::setServerMessageSet")
    /* stub */
}

__attribute__((weak)) void cCharacterData::setMesseageSetPacket(CharacterMsgSetVec& list) {
    DDON_STUB("cCharacterData::setMesseageSetPacket")
    /* stub */
}

void cCharacterData::setInviteWait(bool flag, bool sendFlag) {
    mCharData.mMatchProfile.mInviteWait = flag;
}

__attribute__((weak)) void cCharacterData::setRefPawnHistry(u32 pawnId, const cCharacterData::stPawnData* pPawnData) {
    DDON_STUB("cCharacterData::setRefPawnHistry")
    /* stub */
}

__attribute__((weak)) bool cCharacterData::existNewPawnHistry(u32 pawnId, u64 lastDate) {
    DDON_STUB("cCharacterData::existNewPawnHistry")
    return {};
}

__attribute__((weak)) bool cCharacterData::marshalPawnHistry() {
    DDON_STUB("cCharacterData::marshalPawnHistry")
    return {};
}

__attribute__((weak)) void cCharacterData::copyData(const cCharacterData& src) {
    DDON_STUB("cCharacterData::copyData")
    /* stub */
}

void cCharacterData::setKeyboardSetting(MT_CTSTR titleStr, MT_CTSTR defStr, s32 size) {
    sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_JAPANESE, titleStr, defStr, size);
}

inline cCharacterData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCharacterData::MyDTI cCharacterData::DTI("cCharacterData", &::MtObject::DTI, 13128ul, 0u, 0u);

__attribute__((weak)) MtObject* cCharacterData::MyDTI::newInstance() const {
    return new (16u) cCharacterData;
}

__attribute__((weak)) bool cCharacterData::stOptionData::serialize(BitWriter& w) const {
    DDON_STUB("cCharacterData::stOptionData::serialize")
    return {};
}

__attribute__((weak)) bool cCharacterData::stOptionData::deserialize(BitReader& r, u32 version, u32 releaseVersion) {
    DDON_STUB("cCharacterData::stOptionData::deserialize")
    return {};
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

void cCharacterData::SCM::stSCMPlt::init() {
    mExecType = 0;
    mF32Data = 0.0f;
    mMenuId = 0;
    this->mU32Data = 0;
}

__attribute__((weak)) void cCharacterData::stSearchFilterSetting::setDefaultData() {
    DDON_STUB("cCharacterData::stSearchFilterSetting::setDefaultData")
    /* stub */
}

__attribute__((weak)) void cCharacterData::stSearchFilterSetting::setSearchFilter(s32 filterType) {
    DDON_STUB("cCharacterData::stSearchFilterSetting::setSearchFilter")
    /* stub */
}

__attribute__((weak)) void cCharacterData::stSearchFilterSetting::initSearchFilter(s32 filterType) {
    DDON_STUB("cCharacterData::stSearchFilterSetting::initSearchFilter")
    /* stub */
}

__attribute__((weak)) void cCharacterData::stSearchFilterSetting::addSearchType(MtTypedArray<CDataCommonU8>& List, u8 type) {
    CDataCommonU8* pNew = new (16u) CDataCommonU8;
    if (pNew != nullptr) {
        pNew->m_ucvalue = type;
        List.add(pNew);
    }
}

__attribute__((weak)) void cCharacterData::stMatchProfile::setServer() {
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

__attribute__((weak)) void cCharacterData::stPawnData::setDefaultData() {
    DDON_STUB("cCharacterData::stPawnData::setDefaultData")
    /* stub */
}

