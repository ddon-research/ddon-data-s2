// Reconstructed from the game's DWARF debug information.
#include <new>
#include <algorithm>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "nNetMsgData.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemory.h"
#include "cNetMsgBase.h"
#include "nLayout.h"
#include "../../XFramework/nNetworkCoder.h"
#include "nOcdMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nNetMsgData { namespace CtrlAction { nNetMsgData::CtrlAction::stMsgCtrlActionData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec, bool isSameVer); } }
namespace nNetMsgData { namespace CtrlAction { void popActionNo(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receiveMsgActBow(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receivePktShlShot(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
using u32 = unsigned int;
namespace nNetMsgData { namespace CtrlAction { void receiveMsgOmRelease(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec, u32 msgId); } }
namespace nNetMsgData { namespace CtrlAction { void receiveMsgWallClimb(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receivePktCliffHang(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receivePktCondition(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receivePktEnemyClimb(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receiveMsgMasterParam(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receiveMsgSlaveDamage(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receiveMsgCatchRequest(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receiveMsgShlStickParam(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receiveMsgSlaveDamageSv(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receiveMsgCustomSkillSync(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receiveMsgEnemyStatusCtrl(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void receiveMsgShlRequestFromSlave(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void popPos(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlAction { void freeData(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData); } }
namespace nNetMsgData { namespace GameNormal { nNetMsgData::GameNormal::stMsgGameNormalData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameNormal { void receiveMsgGameSetEmDie(nNetMsgData::GameNormal::stMsgGameNormalData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameNormal { void receiveMsgGameFreeMarker(nNetMsgData::GameNormal::stMsgGameNormalData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameNormal { void receiveMsgGamePawnMessage(nNetMsgData::GameNormal::stMsgGameNormalData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameNormal { void freeData(nNetMsgData::GameNormal::stMsgGameNormalData* pData); } }
namespace nNetMsgData { namespace ToolNormal { nNetMsgData::ToolNormal::stMsgToolNormalData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace ToolNormal { void freeData(nNetMsgData::ToolNormal::stMsgToolNormalData* pData); } }
namespace nNetMsgData { namespace SetBase { nNetMsgData::SetBase::stMsgSetBaseData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace SetBase { void freeData(nNetMsgData::SetBase::stMsgSetBaseData* pData); } }
namespace nNetMsgData { namespace CtrlBase { nNetMsgData::CtrlBase::stMsgCtrlBaseData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace CtrlBase { void freeData(nNetMsgData::CtrlBase::stMsgCtrlBaseData* pData); } }
namespace nNetMsgData { namespace GameBase { nNetMsgData::GameBase::stMsgGameBaseData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameBase { void freeData(nNetMsgData::GameBase::stMsgGameBaseData* pData); } }
namespace nNetMsgData { namespace GameEasy { nNetMsgData::GameEasy::stMsgGameEasyData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameEasy { void receiveMsgGameEasyPRTSet(nNetMsgData::GameEasy::stMsgGameEasyData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameEasy { void receiveMsgGameEasyPRTInfo(nNetMsgData::GameEasy::stMsgGameEasyData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameEasy { void receiveMsgGameEasyAreaRelease(nNetMsgData::GameEasy::stMsgGameEasyData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameEasy { void freeData(nNetMsgData::GameEasy::stMsgGameEasyData* pData); } }
namespace nNetMsgData { namespace ToolBase { nNetMsgData::ToolBase::stMsgToolBaseData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace ToolBase { void freeData(nNetMsgData::ToolBase::stMsgToolBaseData* pData); } }
namespace nNetMsgData { namespace ToolEasy { nNetMsgData::ToolEasy::stMsgToolEasyData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace ToolEasy { void receiveMsgDamageProfileNode(nNetMsgData::ToolEasy::stMsgToolEasyData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace ToolEasy { void receiveMsgDamageProfileStart(nNetMsgData::ToolEasy::stMsgToolEasyData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace ToolEasy { void freeData(nNetMsgData::ToolEasy::stMsgToolEasyData* pData); } }
namespace nNetMsgData { namespace SetNormal { nNetMsgData::SetNormal::stMsgSetNormalData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace SetNormal { void receiveMsgSetMasterInfo(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace SetNormal { void receiveMsgSetChangeMaster(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace SetNormal { void receiveMsgSetCreateContext(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace SetNormal { void receiveMsgSetRequestCreateContext(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace SetNormal { void freeData(nNetMsgData::SetNormal::stMsgSetNormalData* pData); } }

u32 nNetMsgData::createIncludePacketCtrl(u32 msgId) {
    switch (msgId - 1u) {
        case 0:
        {
            return 0x801021;
        }
        case 1:
        {
            return 0x801029;
        }
        case 2:
        {
            return 4145;
        }
        case 3:
        {
            return 0x801029;
        }
        case 4:
        {
            return 4145;
        }
        case 5:
        {
            return 4136;
        }
        case 6:
        {
            return 4144;
        }
        case 7:
        {
            return 20521;
        }
        case 8:
        {
            return 4137;
        }
        case 9:
        {
            return 0x801029;
        }
        case 10:
        {
            return 2089;
        }
        case 11:
        {
            return 1065;
        }
        case 15:
        {
            return 1;
        }
        case 16:
        {
            return 1;
        }
        case 18:
        {
            return 0x801029;
        }
        case 19:
        {
            return 0x20029;
        }
        case 20:
        {
            return 0x809021;
        }
        case 21:
        {
            return 0x809001;
        }
        case 22:
        {
            return 0x809001;
        }
        case 23:
        {
            return 32;
        }
        case 24:
        {
            return 4096;
        }
        case 26:
        {
            return 32929;
        }
        case 27:
        {
            return 2080;
        }
        case 28:
        {
            return 97;
        }
        case 29:
        {
            return 4096;
        }
        case 31:
        {
            return 4137;
        }
        case 32:
        {
            return 1;
        }
        case 33:
        {
            return 1;
        }
        case 34:
        {
            return 8192;
        }
        case 35:
        {
            return 16384;
        }
        case 39:
        {
            return 0x40000;
        }
        case 41:
        {
            return 4096;
        }
        case 43:
        {
            return 4137;
        }
        case 45:
        {
            return 0x10000;
        }
        case 46:
        {
            return 0x100000;
        }
        case 47:
        {
            return 0x200000;
        }
        case 48:
        {
            return 0x400000;
        }
        case 51:
        {
            return 0x81029;
        }
        case 55:
        {
            return 4265;
        }
        default:
        {
            return 0;
        }
    }
}

bool nNetMsgData::isIncludePacket(u32 bit, u32 includePacket) {
    return (bit & includePacket) != 0;
}

void nNetMsgData::popNetPos(nNetMsgData::stNetPos& dstPos, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(dstPos.x, dec);
    }
    if (isnan(dstPos.x) || !isfinite(dstPos.x)) {
        dstPos.x = 0.0;
    }
    dstPos.x = 10000000000.0 < dstPos.x ? 10000000000.0 : dstPos.x;
    dstPos.x = -10000000000.0 > dstPos.x ? -10000000000.0 : dstPos.x;
    if (!dec.isDrain()) {
        pop(dstPos.y, dec);
    }
    if (isnan(dstPos.y) || !isfinite(dstPos.y)) {
        dstPos.y = 0.0f;
    }
    dstPos.y = 10000000000.0f < dstPos.y ? 10000000000.0f : dstPos.y;
    dstPos.y = -10000000000.0f > dstPos.y ? -10000000000.0f : dstPos.y;
    if (!dec.isDrain()) {
        pop(dstPos.z, dec);
    }
    if (isnan(dstPos.z) || !isfinite(dstPos.z)) {
        dstPos.z = 0.0;
    }
    dstPos.z = 10000000000.0 < dstPos.z ? 10000000000.0 : dstPos.z;
    dstPos.z = -10000000000.0 > dstPos.z ? -10000000000.0 : dstPos.z;
}

void nNetMsgData::popNormalPos(nNetMsgData::stVector3& dstPos, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(dstPos.x, dec);
    }
    if (isnan(dstPos.x) || !isfinite(dstPos.x)) {
        dstPos.x = 0.0f;
    }
    dstPos.x = std::max(std::min(dstPos.x, 1.0e10f), -1.0e10f);
    if (!dec.isDrain()) {
        pop(dstPos.y, dec);
    }
    if (isnan(dstPos.y) || !isfinite(dstPos.y)) {
        dstPos.y = 0.0f;
    }
    dstPos.y = std::max(std::min(dstPos.y, 1.0e10f), -1.0e10f);
    if (!dec.isDrain()) {
        pop(dstPos.z, dec);
    }
    if (isnan(dstPos.z) || !isfinite(dstPos.z)) {
        dstPos.z = 0.0f;
    }
    dstPos.z = std::max(std::min(dstPos.z, 1.0e10f), -1.0e10f);
}

void nNetMsgData::Head::serialize(nNetMsgData::Head::stMsgHead* pHead, nNetwork::Coder& cod) {
    cod.writeU32(static_cast<u32>(pHead->mSessionId));
    cod.writeU32(pHead->mRpcId);
    cod.writeU32(pHead->mMsgIdFull);
    cod.writeU32(pHead->mSearchId);
}

void nNetMsgData::Head::deserializeCore(nNetMsgData::Head::stMsgHead* pHead, nNetwork::Decoder& dec) {
    pHead->mMsgIdFull = 0;
    pHead->mSearchId = 0;
    pHead->mSessionId = 0;
    pHead->mRpcId = 0;
    pHead->mSessionId = static_cast<s32>(dec.readU32());
    pHead->mRpcId = dec.readU32();
    pHead->mMsgIdFull = dec.readU32();
    pHead->mSearchId = dec.readU32();
}

nNetMsgData::Head::stMsgHead* nNetMsgData::Head::deserialize(nNetwork::Decoder& dec) {
    nNetMsgData::Head::stMsgHead* pData = static_cast<nNetMsgData::Head::stMsgHead*>(::MtMemory::mpAllocatorType[7]->memAlloc(16ul, 16u));
    if (pData != nullptr) {
        pData->mMsgIdFull = 0;
        pData->mSearchId = 0;
        pData->mSessionId = 0;
        pData->mRpcId = 0;
        pData->mSessionId = static_cast<s32>(dec.readU32());
        pData->mRpcId = dec.readU32();
        pData->mMsgIdFull = dec.readU32();
        pData->mSearchId = dec.readU32();
        return pData;
    } else {
        return nullptr;
    }
}

void nNetMsgData::Head::freeData(nNetMsgData::Head::stMsgHead* pData) {
    if (pData == nullptr) {
        return;
    }
    ::MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pData));
}

u8 nNetMsgData::Head::stMsgHead::getMsgId() const {
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 8);
}

nNetMsgData::Base::stMsgBaseData* nNetMsgData::Base::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    nNetMsgData::Base::stMsgBaseData* pData = static_cast<nNetMsgData::Base::stMsgBaseData*>(::MtMemory::mpAllocatorType[7]->memAlloc(1ul, 16u));
    if (pData != nullptr) {
        pData->mDummy = 0;
        return pData;
    } else {
        return nullptr;
    }
}

void nNetMsgData::Base::freeData(nNetMsgData::Base::stMsgBaseData* pData) {
    if (pData == nullptr) {
        return;
    }
    ::MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pData));
}

nNetMsgData::CtrlBase::stMsgCtrlBaseData* nNetMsgData::CtrlBase::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    stMsgCtrlBaseData* pData = static_cast<stMsgCtrlBaseData*>(::MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(sizeof(stMsgCtrlBaseData), 16));
    if (pData == nullptr) {
        return nullptr;
    }
    pData->mUniqueId = 0;
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mUniqueId, dec);
    }
    return pData;
}

void nNetMsgData::CtrlBase::freeData(nNetMsgData::CtrlBase::stMsgCtrlBaseData* pData) {
    if (pData != nullptr) {
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pData);
    }
}

__attribute__((weak)) nNetMsgData::CtrlAction::stMsgCtrlActionData* nNetMsgData::CtrlAction::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec, bool isSameVer) {
    DDON_STUB("nNetMsgData::CtrlAction::deserialize")
    return nullptr;
}

void nNetMsgData::CtrlAction::receivePktCondition(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (pData->mIsEnemyLarge || pData->mIsEnemy) {
        u32 hp = 0;
        if (!dec.isDrain()) {
            nNetMsgData::pop(hp, dec);
        }
        pData->mHp = hp;
    } else if (pData->mIsHuman) {
        u16 hp = 0;
        if (!dec.isDrain()) {
            nNetMsgData::pop(hp, dec);
        }
        pData->mHp = hp;
    
        u16 whiteHp = 0;
        if (!dec.isDrain()) {
            nNetMsgData::pop(whiteHp, dec);
        }
        pData->mHpWhite = whiteHp;
    
        u32 stamina = 0;
        if (!dec.isDrain()) {
            nNetMsgData::pop(stamina, dec);
        }
        pData->mStamina = stamina;
    } else {
        u16 hp = 0;
        if (!dec.isDrain()) {
            nNetMsgData::pop(hp, dec);
        }
        pData->mHp = hp;
    }
    
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mUseRegionBit, dec);
    }
    
    u32 useNum = 0;
    for (u32 regionNo = 2; regionNo <= 10; ++regionNo) {
        u8 check = (pData->mUseRegionBit >> (regionNo - 1)) & 1;
        bool isUseRegion = check != 0;
        if (isUseRegion) {
            ++useNum;
        }
    }
    
    if (useNum >= 9) {
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mRegionRateBit, dec);
        }
    } else if (useNum >= 5) {
        u32 TempBit = 0;
        if (!dec.isDrain()) {
            nNetMsgData::pop(TempBit, dec);
        }
        pData->mRegionRateBit = TempBit;
    } else {
        u16 TempBit = 0;
        if (!dec.isDrain()) {
            nNetMsgData::pop(TempBit, dec);
        }
        pData->mRegionRateBit = TempBit;
    }
    
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mCommonWork, dec);
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mCustomWork, dec);
    }
    
    if (pData->mIsCharacter) {
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mOcdActiveMsgNum, dec);
        }
        pData->mOcdActiveMsgNum = (pData->mOcdActiveMsgNum > 75) ? 75 : pData->mOcdActiveMsgNum;
        for (u32 i = 0; i < pData->mOcdActiveMsgNum; ++i) {
            nObjCondition::stOcdActiveMsg msg;
            msg.mOcdUIDMsg = 0;
            msg.mOcdActiveLvMsg = 0;
            if (!dec.isDrain()) {
                nNetMsgData::pop(msg.mOcdUIDMsg, dec);
            }
            if (!dec.isDrain()) {
                nNetMsgData::pop(msg.mOcdActiveLvMsg, dec);
            }
            nNetMsgData::decomposeOcdActiveMsg(pData->mOcdActiveMsgArray[i], msg);
            pData->mOcdActiveMsgArray[i].mBank = (pData->mOcdActiveMsgArray[i].mBank == 7) ? 6 : pData->mOcdActiveMsgArray[i].mBank;
            pData->mOcdActiveMsgArray[i].mIndex = pData->mOcdActiveMsgArray[i].mIndex;
        }
    }
    
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mEnchantRate, dec);
    }
    if (isnan(pData->mEnchantRate) || !isfinite(pData->mEnchantRate)) {
        pData->mEnchantRate = 0.0f;
    }
    
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mAilmentDamage, dec);
    }
    if (isnan(pData->mAilmentDamage) || !isfinite(pData->mAilmentDamage)) {
        pData->mAilmentDamage = 0.0f;
    }
    
    if (pData->mIsEnemy) {
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mShakeEndurance, dec);
        }
        if (isnan(pData->mShakeEndurance) || !isfinite(pData->mShakeEndurance)) {
            pData->mShakeEndurance = 0.0f;
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mRageShrinkEndurance, dec);
        }
        if (isnan(pData->mRageShrinkEndurance) || !isfinite(pData->mRageShrinkEndurance)) {
            pData->mRageShrinkEndurance = 0.0f;
        }
    }
}

void nNetMsgData::CtrlAction::receivePktCliffHang(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    popNetPos(pData->mCliffPos, dec);
    if (!dec.isDrain()) {
        pop(pData->mCliffNormal.x, dec);
    }
    if (isnan(pData->mCliffNormal.x) || !isfinite(pData->mCliffNormal.x)) {
        pData->mCliffNormal.x = 0.0f;
    }
    if (!dec.isDrain()) {
        pop(pData->mCliffNormal.y, dec);
    }
    if (isnan(pData->mCliffNormal.y) || !isfinite(pData->mCliffNormal.y)) {
        pData->mCliffNormal.y = 0.0f;
    }
    if (!dec.isDrain()) {
        pop(pData->mCliffNormal.z, dec);
    }
    if (isnan(pData->mCliffNormal.z) || !isfinite(pData->mCliffNormal.z)) {
        pData->mCliffNormal.z = 0.0f;
    }
    popNetPos(pData->mCliffStartPos, dec);
    popNetPos(pData->mCliffStartOldPos, dec);
}

void nNetMsgData::CtrlAction::receivePktEnemyClimb(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mClimbEnemyUId, dec);
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mJointNo, dec);
    }
    nNetMsgData::popNormalPos(pData->mJointOffset, dec);
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mNodeIndex, dec);
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mGeomIndex, dec);
    }
}

void nNetMsgData::CtrlAction::receivePktShlShot(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(pData->mReceiveNum, dec);
    }
    pData->mReceiveNum = pData->mReceiveNum > 8 ? 8 : pData->mReceiveNum;
    pData->mpShlShot = nullptr;
    if (pData->mReceiveNum != 0) {
        pData->mpShlShot = static_cast<stShlShot*>(memAlloc(sizeof(stShlShot) * pData->mReceiveNum, 16));
        for (u32 i = 0; i < pData->mReceiveNum; i++) {
            stShlShot shlShot;
            if (!dec.isDrain()) { pop(shlShot.mIndex, dec); } else { shlShot.mIndex = 0; }
            shlShot.mIndex = shlShot.mIndex > 8 ? 8 : shlShot.mIndex;
            if (!dec.isDrain()) { pop(shlShot.mShlStatus, dec); }
            if (!dec.isDrain()) { pop(shlShot.mShlGroup, dec); }
            if (!dec.isDrain()) { pop(shlShot.mShlIndex, dec); }
            if (shlShot.mShlStatus & 0x40) { if (!dec.isDrain()) { pop(shlShot.mUid, dec); } }
            if (shlShot.mShlStatus & 1) { popNetPos(shlShot.mPos, dec); }
            if (shlShot.mShlStatus & 2) { popNetPos(shlShot.mTargetPos, dec); }
            if (shlShot.mShlStatus & 4) { if (!dec.isDrain()) { pop(shlShot.mId, dec); } }
            if (shlShot.mShlStatus & 8) {
                if (!dec.isDrain()) { pop(shlShot.mDir.x, dec); }
                if (isnan(shlShot.mDir.x) || !isfinite(shlShot.mDir.x)) { shlShot.mDir.x = 0; }
                if (!dec.isDrain()) { pop(shlShot.mDir.y, dec); }
                if (isnan(shlShot.mDir.y) || !isfinite(shlShot.mDir.y)) { shlShot.mDir.y = 0; }
                if (!dec.isDrain()) { pop(shlShot.mDir.z, dec); }
                if (isnan(shlShot.mDir.z) || !isfinite(shlShot.mDir.z)) { shlShot.mDir.z = 0; }
            }
            if (shlShot.mShlStatus & 0x100) { if (!dec.isDrain()) { pop(shlShot.mShlLockOnId, dec); } }
            if (pData->mpShlShot != nullptr) { pData->mpShlShot[i] = shlShot; }
        }
    }
}

void nNetMsgData::CtrlAction::receiveMsgEnemyStatusCtrl(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(pData->mEnemyStatusGroupNoNum, dec);
    }
    if (pData->mEnemyStatusGroupNoNum >= 16) {
        pData->mEnemyStatusGroupNoNum = 0;
    }
    for (u32 i = 0; i < pData->mEnemyStatusGroupNoNum; i++) {
        if (!dec.isDrain()) {
            pop(pData->mEnemyStatusGroupNo[i], dec);
        }
        if (!dec.isDrain()) {
            pop(pData->mEnemyStatusSubGroupNo[i], dec);
        }
    }
    if (!dec.isDrain()) {
        pop(pData->mEnemyBitCtrlCollision, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mEnemyCtrlRegionSelectNo, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mEnemyBitCtrlParts, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mEnemyBitCtrlWorkRate, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mEnemyBitCtrlScale, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mEnemyBitCtrlMontage, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mEnemyBitCtrlSyncBit, dec);
    }
}

void nNetMsgData::CtrlAction::receiveMsgWallClimb(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    popNetPos(pData->mWallClimbPos, dec);
    if (!dec.isDrain()) {
        pop(pData->mWallClimbNormal.x, dec);
    }
    if (isnan(pData->mWallClimbNormal.x) || !isfinite(pData->mWallClimbNormal.x)) {
        pData->mWallClimbNormal.x = 0.0f;
    }
    if (!dec.isDrain()) {
        pop(pData->mWallClimbNormal.y, dec);
    }
    if (isnan(pData->mWallClimbNormal.y) || !isfinite(pData->mWallClimbNormal.y)) {
        pData->mWallClimbNormal.y = 0.0f;
    }
    if (!dec.isDrain()) {
        pop(pData->mWallClimbNormal.z, dec);
    }
    if (isnan(pData->mWallClimbNormal.z) || !isfinite(pData->mWallClimbNormal.z)) {
        pData->mWallClimbNormal.z = 0.0f;
    }
    popNetPos(pData->mWallClimbLandPos, dec);
}

void nNetMsgData::CtrlAction::receiveMsgSlaveDamage(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mAtkUID, dec);
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mAtkParamUID, dec);
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mdfdNodeUID, dec);
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mAtkAdjustUniqueId, dec);
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mDamageDir.x, dec);
    }
    if (isnan(pData->mDamageDir.x) || !isfinite(pData->mDamageDir.x)) {
        pData->mDamageDir.x = 0.0f;
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mDamageDir.y, dec);
    }
    if (isnan(pData->mDamageDir.y) || !isfinite(pData->mDamageDir.y)) {
        pData->mDamageDir.y = 0.0f;
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mDamageDir.z, dec);
    }
    if (isnan(pData->mDamageDir.z) || !isfinite(pData->mDamageDir.z)) {
        pData->mDamageDir.z = 0.0f;
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mAttackAttr, dec);
    }
    if (nLayout::getUniqueIDKind(pData->mAtkUID) == nLayout::U_SHL) {
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mShlOwnerUID, dec);
        }
    }
}

void nNetMsgData::CtrlAction::receiveMsgCatchRequest(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        dec >> pData->mCatchRequestUid;
    }
    if (!dec.isDrain()) {
        dec >> pData->mCatchRequestType;
    }
    if (!dec.isDrain()) {
        dec >> pData->mCatchJointNo;
    }
    popNormalPos(pData->mCatchHitPos, dec);
}

void nNetMsgData::CtrlAction::receiveMsgActBow(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetUpdateFlag, dec); }
    if (pData->mBowNetUpdateFlag & 1) {
        if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataUp.mType, dec); }
        if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataUp.mActNo, dec); }
        pData->mBowNetDataUp.mActNo = pData->mBowNetDataUp.mActNo > 6 ? 6 : pData->mBowNetDataUp.mActNo;
        if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataUp.mSkillType, dec); }
        if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataUp.mBowNetBit, dec); }
        if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowArrowType, dec); }
        if (pData->mBowNetUpdateFlag & 16) {
            if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataUp.mShlShotNum, dec); }
            for (u32 i = 0; i < pData->mBowNetDataUp.mShlShotNum; i++) {
                if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataUp.mTargetUId[i], dec); }
                if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataUp.mLockOnId[i], dec); }
            }
        }
        if (pData->mBowNetUpdateFlag & 32) {
            if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataUp.mArrowNum, dec); }
            pData->mBowNetDataUp.mIsArrowNum = true;
        }
    }
    if (pData->mBowNetUpdateFlag & 2) {
        if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataLow.mType, dec); }
        if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataLow.mActNo, dec); }
        pData->mBowNetDataLow.mActNo = pData->mBowNetDataLow.mActNo > 7 ? 7 : pData->mBowNetDataLow.mActNo;
        if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataLow.mSkillType, dec); }
        if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataLow.mBowNetBit, dec); }
        if (pData->mBowNetUpdateFlag & 32) {
            if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataLow.mArrowNum, dec); }
        }
    }
    if ((pData->mBowNetUpdateFlag & 36) == 36) {
        if (!dec.isDrain()) { nNetMsgData::pop(pData->mBowNetDataUp.mArrowNum, dec); }
    }
    if (pData->mBowNetUpdateFlag & 8) {
        nNetMsgData::popNetPos(pData->mBowNetAimPos, dec);
    }
}

void nNetMsgData::CtrlAction::receiveMsgMasterParam(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    for (u32 i = 0; i < 9; i++) {
        pData->mRegionHp[i] = 0;
    }
    if (!dec.isDrain()) {
        pop(pData->mUseRegionBit, dec);
    }
    if (pData->mIsEnemyLarge) {
        for (u32 regionNo = 0; regionNo < 9; regionNo++) {
            u8 check = regionNo;
            bool isUseRegion = (pData->mUseRegionBit & (1 << (check + 1))) != 0;
            if (isUseRegion) {
                u32 hp = 0;
                if (!dec.isDrain()) {
                    pop(hp, dec);
                }
                pData->mRegionHp[regionNo] = hp;
            }
        }
    } else if (pData->mIsEnemy) {
        for (u32 regionNo = 0; regionNo < 9; regionNo++) {
            u8 check = regionNo;
            bool isUseRegion = (pData->mUseRegionBit & (1 << (check + 1))) != 0;
            if (isUseRegion) {
                u32 hp = 0;
                if (!dec.isDrain()) {
                    pop(hp, dec);
                }
                pData->mRegionHp[regionNo] = hp;
            }
        }
    } else {
        for (u32 regionNo = 0; regionNo < 9; regionNo++) {
            u8 check = regionNo;
            bool isUseRegion = (pData->mUseRegionBit & (1 << (check + 1))) != 0;
            if (isUseRegion) {
                u16 hp = 0;
                if (!dec.isDrain()) {
                    pop(hp, dec);
                }
                pData->mRegionHp[regionNo] = hp;
            }
        }
    }
}

void nNetMsgData::CtrlAction::receiveMsgOmRelease(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec, u32 msgId) {
    popNetPos(pData->mOmReleasePos, dec);
    if (!dec.isDrain()) {
        pop<f32>(pData->mOmReleaseAngle, dec);
    }
    if (isnan(pData->mOmReleaseAngle) || !isfinite(pData->mOmReleaseAngle)) {
        pData->mOmReleaseAngle = 0.0f;
    }
    if (msgId == 0x22) {
        if (!dec.isDrain()) {
            pop<f32>(pData->mOmReleaseQuatW, dec);
        }
        if (isnan(pData->mOmReleaseQuatW) || !isfinite(pData->mOmReleaseQuatW)) {
            pData->mOmReleaseQuatW = 0.0f;
        }
        if (!dec.isDrain()) {
            pop<f32>(pData->mOmReleaseQuatX, dec);
        }
        if (isnan(pData->mOmReleaseQuatX) || !isfinite(pData->mOmReleaseQuatX)) {
            pData->mOmReleaseQuatX = 0.0f;
        }
        if (!dec.isDrain()) {
            pop<f32>(pData->mOmReleaseQuatY, dec);
        }
        if (isnan(pData->mOmReleaseQuatY) || !isfinite(pData->mOmReleaseQuatY)) {
            pData->mOmReleaseQuatY = 0.0f;
        }
        if (!dec.isDrain()) {
            pop<f32>(pData->mOmReleaseQuatZ, dec);
        }
        if (isnan(pData->mOmReleaseQuatZ) || !isfinite(pData->mOmReleaseQuatZ)) {
            pData->mOmReleaseQuatZ = 0.0f;
        }
    }
}

void nNetMsgData::CtrlAction::receiveMsgShlStickParam(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(pData->mStickCreateControl, dec);
    }
    if (pData->mStickCreateControl == 1) {
        if (!dec.isDrain()) {
            pop(pData->mStickShlUniqueId, dec);
        }
    }
    if (!dec.isDrain()) {
        pop(pData->mStickUniqueId, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mStickJointNo, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mStickShlGroup, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mStickShlIndex, dec);
    }
    popNormalPos(pData->mStickJointOffset, dec);
    if (!dec.isDrain()) {
        pop(pData->mStickDirection.x, dec);
    }
    if (isnan(pData->mStickDirection.x) || !isfinite(pData->mStickDirection.x)) {
        pData->mStickDirection.x = 0.0f;
    }
    if (!dec.isDrain()) {
        pop(pData->mStickDirection.y, dec);
    }
    if (isnan(pData->mStickDirection.y) || !isfinite(pData->mStickDirection.y)) {
        pData->mStickDirection.y = 0.0f;
    }
    if (!dec.isDrain()) {
        pop(pData->mStickDirection.z, dec);
    }
    if (isnan(pData->mStickDirection.z) || !isfinite(pData->mStickDirection.z)) {
        pData->mStickDirection.z = 0.0f;
    }
}

void nNetMsgData::CtrlAction::receiveMsgCustomSkillSync(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    for (u32 i = 0; i < 2; i++) {
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mCustom1[i], dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mCustom2[i], dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mCustom3[i], dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mCustom4[i], dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mCustom1Lv[i], dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mCustom2Lv[i], dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mCustom3Lv[i], dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mCustom4Lv[i], dec);
        }
    }
}

void nNetMsgData::CtrlAction::receiveMsgSlaveDamageSv(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(pData->mAtkUID, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mAtkParamUID, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mdfdNodeUID, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mAtkAdjustUniqueId, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mAttackAttr, dec);
    }
    if (nLayout::getUniqueIDKind(pData->mAtkUID) == nLayout::U_SHL) {
        if (!dec.isDrain()) {
            pop(pData->mShlOwnerUID, dec);
        }
    }
}

void nNetMsgData::CtrlAction::receiveMsgShlRequestFromSlave(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(pData->mShlRequestShlOwnerUID, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mShlRequestTargetUID, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mShlRequestShotSys, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mShlRequestShotGroup, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mShlRequestShotIndex, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mShlRequestLockOnIndex, dec);
    }
}

void nNetMsgData::CtrlAction::freeData(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData) {
    if (pData) {
        nNetMsgData::memFree(pData->mpShlShot);
        nNetMsgData::memFree(pData);
    }
}

void nNetMsgData::CtrlAction::popPos(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    popNetPos(pData->mPos, dec);
    if (!dec.isDrain()) {
        pop(pData->mMoveSpeed, dec);
    }
    if (isnan(pData->mMoveSpeed) || !isfinite(pData->mMoveSpeed)) {
        pData->mMoveSpeed = 0.0f;
    }
    if (!dec.isDrain()) {
        pop(pData->mMoveAngle, dec);
    }
    if (isnan(pData->mMoveAngle) || !isfinite(pData->mMoveAngle)) {
        pData->mMoveAngle = 0.0f;
    }
}

void nNetMsgData::CtrlAction::popActionNo(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(pData->mActNo, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mActReqPrio, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mActAtkAdjustUniqueId, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mActFreeWork, dec);
    }
}

void nNetMsgData::decomposeOcdActiveMsg(nObjCondition::stOcdActiveInfo& dstInfo, const nObjCondition::stOcdActiveMsg& srcMsg) {
    const u8 t0 = srcMsg.mOcdUIDMsg;
    dstInfo.mBank = static_cast<u8>(static_cast<unsigned long>(t0) >> 5);
    dstInfo.mIndex = t0 & 31;
    const u8 t1 = srcMsg.mOcdActiveLvMsg;
    dstInfo.mActiveLv = static_cast<u8>(static_cast<unsigned long>(t1) >> 4);
    dstInfo.mImmuneLv = t1 & 15;
}

__attribute__((weak)) nNetMsgData::GameBase::stMsgGameBaseData* nNetMsgData::GameBase::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameBase::deserialize")
    return nullptr;
}

void nNetMsgData::GameBase::freeData(nNetMsgData::GameBase::stMsgGameBaseData* pData) {
    if (pData == nullptr) {
        return;
    }
    MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pData);
}

nNetMsgData::GameNormal::stMsgGameNormalData* nNetMsgData::GameNormal::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    nNetMsgData::GameNormal::stMsgGameNormalData* pData = static_cast<nNetMsgData::GameNormal::stMsgGameNormalData*>(nNetMsgData::memAlloc(sizeof(nNetMsgData::GameNormal::stMsgGameNormalData), 16));
    if (pData == nullptr) {
        return nullptr;
    }
    MtMemory::clear(pData, sizeof(nNetMsgData::GameNormal::stMsgGameNormalData));
    switch (head.getMsgId()) {
        case nNetMsgData::nGame::NET_MSG_ID_GAME_STAGE:
        {
            if (!dec.isDrain()) {
                pop(pData->mStageNo, dec);
                if (!dec.isDrain()) {
                    pop(pData->mStartPosNo, dec);
                }
            }
            break;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_REVIVE_STOCK:
        {
            if (!dec.isDrain()) {
                pop(pData->mReviveStock, dec);
            }
            break;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_FLAG:
        {
            if (!dec.isDrain()) {
                pop(pData->mFlagNum, dec);
            }
            pData->mpFlagData = nullptr;
            if (pData->mFlagNum != 0) {
                pData->mpFlagData = static_cast<nNetMsgData::GameNormal::stFlagData*>(nNetMsgData::memAlloc(pData->mFlagNum * sizeof(u32), 16));
            }
            for (s32 i = 0; i < pData->mFlagNum; i++) {
                u32 flagData = 0;
                if (!dec.isDrain()) {
                    pop(flagData, dec);
                }
                if (pData->mpFlagData != nullptr) {
                    static_cast<u32*>(static_cast<void*>(pData->mpFlagData))[i] = flagData;
                }
            }
            break;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_PAWN_MSG:
        {
            ::nNetMsgData::GameNormal::receiveMsgGamePawnMessage(pData, dec);
            break;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_SET_EM_DIE:
        {
            ::nNetMsgData::GameNormal::receiveMsgGameSetEmDie(pData, dec);
            break;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_OPEN_DOOR:
        {
            if (!dec.isDrain()) {
                pop(pData->mDoorNum, dec);
            }
            pData->mpDoorData = nullptr;
            if (pData->mDoorNum != 0) {
                pData->mpDoorData = static_cast<nNetMsgData::GameNormal::stDoorData*>(nNetMsgData::memAlloc(pData->mDoorNum * sizeof(u32), 16));
            }
            for (u32 i = 0; i < pData->mDoorNum; i++) {
                u32 doorData = 0;
                if (!dec.isDrain()) {
                    pop(doorData, dec);
                }
                if (pData->mpDoorData != nullptr) {
                    static_cast<u32*>(static_cast<void*>(pData->mpDoorData))[i] = doorData;
                }
            }
            break;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_FREEMARKER:
        {
            ::nNetMsgData::GameNormal::receiveMsgGameFreeMarker(pData, dec);
            break;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_PAWN_ORDER:
        {
            if (!dec.isDrain()) {
                pop(pData->mPawnOrderMemberIndex, dec);
                if (!dec.isDrain()) {
                    pop(pData->mPawnOrderNo, dec);
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
    return pData;
}

void nNetMsgData::GameNormal::receiveMsgGamePawnMessage(nNetMsgData::GameNormal::stMsgGameNormalData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(pData->mPawnMsgNum, dec);
    }
    pData->mpPawnMsg = nullptr;
    if (pData->mPawnMsgNum) {
        pData->mpPawnMsg = static_cast<stPawnMsg*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(static_cast<u32>(pData->mPawnMsgNum * sizeof(stPawnMsg)), 16));
        for (u32 i = 0; i < pData->mPawnMsgNum; i++) {
            stPawnMsg pawnMsg;
            pawnMsg.mMemberIndex = 0;
            pawnMsg.mMsgNo = 0;
            if (!dec.isDrain()) {
                pop(pawnMsg.mMemberIndex, dec);
            }
            if (!dec.isDrain()) {
                pop(pawnMsg.mMsgNo, dec);
            }
            if (pData->mpPawnMsg) {
                pData->mpPawnMsg[i] = pawnMsg;
            }
        }
    }
}

__attribute__((weak)) void nNetMsgData::GameNormal::receiveMsgGameSetEmDie(nNetMsgData::GameNormal::stMsgGameNormalData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameNormal::receiveMsgGameSetEmDie")
    /* stub */
}

void nNetMsgData::GameNormal::receiveMsgGameFreeMarker(nNetMsgData::GameNormal::stMsgGameNormalData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mFreeMarkerNum, dec);
    }
    pData->mpFreeMarker = nullptr;
    if (pData->mFreeMarkerNum == 0) {
        return;
    }
    u32 size = pData->mFreeMarkerNum * sizeof(nNetMsgData::GameNormal::stFreeMarker);
    pData->mpFreeMarker = static_cast<nNetMsgData::GameNormal::stFreeMarker*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(size, 16u));
    for (u32 i = 0; i < pData->mFreeMarkerNum; i++) {
        nNetMsgData::GameNormal::stFreeMarker freeMarker;
        freeMarker.mPosXFreeMarker = 0.0f;
        freeMarker.mPosYFreeMarker = 0.0f;
        freeMarker.mPosZFreeMarker = 0.0f;
        freeMarker.mStageNoFreeMarker = 0;
        freeMarker.mGroupNoFreeMarker = -1;
        freeMarker.mUpdateIndex = 0;
        if (!dec.isDrain()) {
            nNetMsgData::pop(freeMarker.mPosXFreeMarker, dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(freeMarker.mPosYFreeMarker, dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(freeMarker.mPosZFreeMarker, dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(freeMarker.mStageNoFreeMarker, dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(freeMarker.mGroupNoFreeMarker, dec);
        }
        if (!dec.isDrain()) {
            nNetMsgData::pop(freeMarker.mUpdateIndex, dec);
        }
        if (pData->mpFreeMarker != nullptr) {
            pData->mpFreeMarker[i] = freeMarker;
        }
    }
}

void nNetMsgData::GameNormal::freeData(nNetMsgData::GameNormal::stMsgGameNormalData* pData) {
    if (pData != nullptr) {
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pData->mpFlagData);
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pData->mpPawnMsg);
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pData->mpEmDieData);
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pData->mpDoorData);
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pData->mpFreeMarker);
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pData);
    }
}

nNetMsgData::GameEasy::stMsgGameEasyData* nNetMsgData::GameEasy::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    nNetMsgData::GameEasy::stMsgGameEasyData* pData = static_cast<nNetMsgData::GameEasy::stMsgGameEasyData*>(MtMemory::getAllocator(7)->memAlloc(sizeof(nNetMsgData::GameEasy::stMsgGameEasyData), 16));
    if (pData == nullptr) {
        return nullptr;
    }
    MtMemory::clear(pData, sizeof(nNetMsgData::GameEasy::stMsgGameEasyData));
    if (!dec.isDrain()) {
        pop(pData->mType, dec);
    }
    switch (head.getMsgId()) {
        case nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_PRT_SET: {
            receiveMsgGameEasyPRTSet(pData, dec);
            break;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_PRT_INFO: {
            receiveMsgGameEasyPRTInfo(pData, dec);
            break;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_AREA_RELEASE: {
            receiveMsgGameEasyAreaRelease(pData, dec);
            break;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_EVENT: {
            if (!dec.isDrain()) {
                pop(pData->mReadyBit, dec);
                if (!dec.isDrain()) {
                    pop(pData->mCancelBit, dec);
                }
            }
            if (!dec.isDrain()) {
                pop(pData->mFinishBit, dec);
            }
            return pData;
        }
        case nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_NPC_MESSAGE: {
            if (!dec.isDrain()) {
                pop(pData->mEventMsgType, dec);
                if (!dec.isDrain()) {
                    pop(pData->mEventQstNo, dec);
                }
            }
            if (!dec.isDrain()) {
                pop(pData->mEventMsgGrpNo, dec);
            }
            return pData;
        }
        default: {
            break;
        }
    }
    return pData;
}

__attribute__((weak)) void nNetMsgData::GameEasy::receiveMsgGameEasyPRTSet(nNetMsgData::GameEasy::stMsgGameEasyData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameEasy::receiveMsgGameEasyPRTSet")
    /* stub */
}

void nNetMsgData::GameEasy::receiveMsgGameEasyPRTInfo(nNetMsgData::GameEasy::stMsgGameEasyData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(pData->mPRTUniqueId, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mIsFinalAnswer, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mIsCancel, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mIsAdvance, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mIsReady, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mIsReadyOK, dec);
    }
}

void nNetMsgData::GameEasy::receiveMsgGameEasyAreaRelease(nNetMsgData::GameEasy::stMsgGameEasyData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mAreaReleaseIdNum, dec);
    }
    pData->mAreaReleaseIdNum = pData->mAreaReleaseIdNum > 200 ? 200 : pData->mAreaReleaseIdNum;
    pData->mpAreaReleaseId = nullptr;
    if (pData->mAreaReleaseIdNum > 0) {
        pData->mpAreaReleaseId = static_cast<u32*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(static_cast<u32>(pData->mAreaReleaseIdNum * sizeof(u32)), 16));
        for (u32 i = 0; i < pData->mAreaReleaseIdNum; i++) {
            u32 data = 0;
            if (!dec.isDrain()) {
                nNetMsgData::pop(data, dec);
            }
            if (pData->mpAreaReleaseId != nullptr) {
                pData->mpAreaReleaseId[i] = data;
            }
        }
    }
}

void nNetMsgData::GameEasy::freeData(nNetMsgData::GameEasy::stMsgGameEasyData* pData) {
    if (pData != nullptr) {
        nNetMsgData::memFree(pData->mpPRTData);
        nNetMsgData::memFree(pData->mpAreaReleaseId);
        nNetMsgData::memFree(pData);
    }
}

nNetMsgData::SetBase::stMsgSetBaseData* nNetMsgData::SetBase::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    stMsgSetBaseData* pData = static_cast<stMsgSetBaseData*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(sizeof(stMsgSetBaseData), 16));
    if (pData == nullptr) {
        return nullptr;
    }
    pData->dummy = 0;
    return pData;
}

void nNetMsgData::SetBase::freeData(nNetMsgData::SetBase::stMsgSetBaseData* pData) {
    if (pData != nullptr) {
        nNetMsgData::memFree(pData);
    }
}

nNetMsgData::SetNormal::stMsgSetNormalData* nNetMsgData::SetNormal::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    nNetMsgData::SetNormal::stMsgSetNormalData* pData = static_cast<nNetMsgData::SetNormal::stMsgSetNormalData*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(sizeof(nNetMsgData::SetNormal::stMsgSetNormalData), 16));
    if (pData == nullptr) {
        return nullptr;
    }
    MtMemory::clear(pData, sizeof(nNetMsgData::SetNormal::stMsgSetNormalData));
    switch (head.getMsgId()) {
        case nNetMsgData::nSetMgr::NET_MSG_ID_SET_REQUEST_MASTER:
            if (!dec.isDrain()) {
                nNetMsgData::pop(pData->mRequestNum, dec);
            }
            pData->mpRequestInfo = nullptr;
            if (pData->mRequestNum != 0) {
                pData->mpRequestInfo = static_cast<nNetMsgData::SetNormal::stMasterRequestInfo*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(static_cast<u32>(sizeof(u32) * pData->mRequestNum), 16));
                for (s32 i = 0; i < pData->mRequestNum; i++) {
                    u32 requestInfo = 0;
                    if (!dec.isDrain()) {
                        nNetMsgData::pop(requestInfo, dec);
                    }
                    if (pData->mpRequestInfo != nullptr) {
                        reinterpret_cast<u32*>(pData->mpRequestInfo)[i] = requestInfo;
                    }
                }
            }
            break;
        case nNetMsgData::nSetMgr::NET_MSG_ID_SET_CHANGE_MASTER:
            ::nNetMsgData::SetNormal::receiveMsgSetChangeMaster(pData, dec);
            break;
        case nNetMsgData::nSetMgr::NET_MSG_ID_SET_RELEASE_MASTER:
            if (!dec.isDrain()) {
                nNetMsgData::pop(pData->mReleaseNum, dec);
            }
            pData->mpReleaseInfo = nullptr;
            if (pData->mReleaseNum != 0) {
                pData->mpReleaseInfo = static_cast<nNetMsgData::SetNormal::stMasterReleaseInfo*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(static_cast<u32>(sizeof(u32) * pData->mReleaseNum), 16));
                for (s32 i = 0; i < pData->mReleaseNum; i++) {
                    u32 releaseInfo = 0;
                    if (!dec.isDrain()) {
                        nNetMsgData::pop(releaseInfo, dec);
                    }
                    if (pData->mpReleaseInfo != nullptr) {
                        reinterpret_cast<u32*>(pData->mpReleaseInfo)[i] = releaseInfo;
                    }
                }
            }
            break;
        case nNetMsgData::nSetMgr::NET_MSG_ID_SET_MASTER_INFO:
            ::nNetMsgData::SetNormal::receiveMsgSetMasterInfo(pData, dec);
            break;
        case nNetMsgData::nSetMgr::NET_MSG_ID_SET_THROW_MASTER:
            if (!dec.isDrain()) {
                nNetMsgData::pop(pData->mThrowUniqueId, dec);
                if (!dec.isDrain()) {
                    nNetMsgData::pop(pData->mThrowIndex, dec);
                }
            }
            break;
        case nNetMsgData::nSetMgr::NET_MSG_ID_SET_REQUEST_CREATE_CONTEXT:
            ::nNetMsgData::SetNormal::receiveMsgSetRequestCreateContext(pData, dec);
            break;
        case nNetMsgData::nSetMgr::NET_MSG_ID_SET_CREATE_CONTEXT:
            ::nNetMsgData::SetNormal::receiveMsgSetCreateContext(pData, dec);
            break;
        default:
            break;
    }
    return pData;
}

void nNetMsgData::SetNormal::receiveMsgSetChangeMaster(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mChangeNum, dec);
    }
    pData->mpChangeInfo = nullptr;
    if (pData->mChangeNum) {
        pData->mpChangeInfo = static_cast<stMasterChangeInfo*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(static_cast<u32>(pData->mChangeNum * sizeof(stMasterChangeInfo)), 16));
        for (s32 i = 0; i < pData->mChangeNum; i++) {
            stMasterChangeInfo changeInfo;
            changeInfo.mUniqueId = 0;
            changeInfo.mMasterIndex = 0;
            if (!dec.isDrain()) {
                nNetMsgData::pop(changeInfo.mUniqueId, dec);
            }
            if (!dec.isDrain()) {
                nNetMsgData::pop(changeInfo.mMasterIndex, dec);
            }
            if (pData->mpChangeInfo) {
                pData->mpChangeInfo[i] = changeInfo;
            }
        }
    }
}

void nNetMsgData::SetNormal::receiveMsgSetMasterInfo(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mInfoNum, dec);
    }
    pData->mpInfo = nullptr;
    if (pData->mInfoNum) {
        pData->mpInfo = static_cast<nNetMsgData::SetNormal::stMasterInfo*>(nNetMsgData::memAlloc(sizeof(nNetMsgData::SetNormal::stMasterInfo) * pData->mInfoNum, 16));
        for (s32 i = 0; i < pData->mInfoNum; i++) {
            nNetMsgData::SetNormal::stMasterInfo masterInfo;
            masterInfo.mUniqueId = 0;
            masterInfo.mMasterIndex = 0;
            if (!dec.isDrain()) {
                nNetMsgData::pop(masterInfo.mUniqueId, dec);
            }
            if (!dec.isDrain()) {
                nNetMsgData::pop(masterInfo.mMasterIndex, dec);
            }
            if (pData->mpInfo) {
                pData->mpInfo[i] = masterInfo;
            }
        }
    }
    if (!dec.isDrain()) {
        nNetMsgData::pop(pData->mTerminateFlag, dec);
    }
}

void nNetMsgData::SetNormal::receiveMsgSetRequestCreateContext(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(pData->mRequestCreateContextInfoNum, dec);
    }
    pData->mpRequestCreateContextInfo = nullptr;
    if (pData->mRequestCreateContextInfoNum > 0) {
        pData->mpRequestCreateContextInfo = static_cast<stCreateContext*>(memAlloc(sizeof(stCreateContext) * pData->mRequestCreateContextInfoNum, 16));
        for (s32 i = 0; i < pData->mRequestCreateContextInfoNum; i++) {
            if (!dec.isDrain()) {
                pop(pData->mpRequestCreateContextInfo[i].mId, dec);
            }
            if (!dec.isDrain()) {
                pop(pData->mpRequestCreateContextInfo[i].mUniqueId, dec);
            }
            if (!dec.isDrain()) {
                pop(pData->mpRequestCreateContextInfo[i].mStageNo, dec);
            }
            if (!dec.isDrain()) {
                pop(pData->mpRequestCreateContextInfo[i].mEncountArea, dec);
            }
        }
    }
}

__attribute__((weak)) void nNetMsgData::SetNormal::receiveMsgSetCreateContext(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::SetNormal::receiveMsgSetCreateContext")
    /* stub */
}

void nNetMsgData::SetNormal::freeData(nNetMsgData::SetNormal::stMsgSetNormalData* pData) {
    if (pData != nullptr) {
        nNetMsgData::memFree(pData->mpRequestInfo);
        nNetMsgData::memFree(pData->mpChangeInfo);
        nNetMsgData::memFree(pData->mpReleaseInfo);
        nNetMsgData::memFree(pData->mpInfo);
        nNetMsgData::memFree(pData->mpRequestCreateContextInfo);
        nNetMsgData::memFree(pData);
    }
}

nNetMsgData::ToolBase::stMsgToolBaseData* nNetMsgData::ToolBase::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    stMsgToolBaseData* pData = static_cast<stMsgToolBaseData*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(sizeof(stMsgToolBaseData), 16));
    if (pData == nullptr) {
        return nullptr;
    }
    pData->dummy = 0;
    return pData;
}

void nNetMsgData::ToolBase::freeData(nNetMsgData::ToolBase::stMsgToolBaseData* pData) {
    if (pData != nullptr) {
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pData);
    }
}

nNetMsgData::ToolNormal::stMsgToolNormalData* nNetMsgData::ToolNormal::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    stMsgToolNormalData* pData = static_cast<stMsgToolNormalData*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(sizeof(stMsgToolNormalData), 16));
    if (pData == nullptr) {
        return nullptr;
    }
    pData->dummy = 0;
    return pData;
}

void nNetMsgData::ToolNormal::freeData(nNetMsgData::ToolNormal::stMsgToolNormalData* pData) {
    if (pData != nullptr) {
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pData);
    }
}

nNetMsgData::ToolEasy::stMsgToolEasyData* nNetMsgData::ToolEasy::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    stMsgToolEasyData* pData = static_cast<stMsgToolEasyData*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(sizeof(stMsgToolEasyData), 16));
    if (pData == nullptr) {
        return nullptr;
    }
    MtMemory::clear(pData, sizeof(stMsgToolEasyData));
    switch (head.getMsgId()) {
    case nTool::NET_MSG_ID_TOOL_EASY_DIP:
        if (!dec.isDrain()) {
            nNetMsgData::pop(pData->mDipData, sizeof(pData->mDipData), dec);
        }
        break;
    case nTool::NET_MSG_ID_TOOL_EASY_DAMAGE_PROFILE_START:
        receiveMsgDamageProfileStart(pData, dec);
        break;
    case nTool::NET_MSG_ID_TOOL_EASY_DAMAGE_PROFILE_END:
        if (!dec.isDrain()) {
            dec >> pData->mDpsHandle;
        }
        break;
    case nTool::NET_MSG_ID_TOOL_EASY_DAMAGE_PROFILE_NODE:
        receiveMsgDamageProfileNode(pData, dec);
        break;
    }
    return pData;
}

void nNetMsgData::ToolEasy::receiveMsgDamageProfileStart(nNetMsgData::ToolEasy::stMsgToolEasyData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) {
        pop(pData->mDpsHandle, dec);
    }
    if (!dec.isDrain()) {
        pop(pData->mProfileTargetID, dec);
    }
    for (u32 i = 0; i < 8; ++i) {
        if (!dec.isDrain()) {
            pop(pData->mProfileAttckerID[i], dec);
        }
    }
}

void nNetMsgData::ToolEasy::receiveMsgDamageProfileNode(nNetMsgData::ToolEasy::stMsgToolEasyData* pData, nNetMsg::cDecoder& dec) {
    if (!dec.isDrain()) { pop(pData->mDpsHandle, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileTargetUID, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileAttackerUID, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileUnitState, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileRegionNo_HP, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileRegionNo_SH, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileDamage, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileShrink, dec); }
    if (isnan(pData->mProfileShrink) || !isfinite(pData->mProfileShrink)) { pData->mProfileShrink = 0.0f; }
    if (!dec.isDrain()) { pop(pData->mProfileBlow, dec); }
    if (isnan(pData->mProfileBlow) || !isfinite(pData->mProfileBlow)) { pData->mProfileBlow = 0.0f; }
    if (!dec.isDrain()) { pop(pData->mProfileShake, dec); }
    if (isnan(pData->mProfileShake) || !isfinite(pData->mProfileShake)) { pData->mProfileShake = 0.0f; }
    if (!dec.isDrain()) { pop(pData->mProfileDown, dec); }
    if (isnan(pData->mProfileDown) || !isfinite(pData->mProfileDown)) { pData->mProfileDown = 0.0f; }
    if (!dec.isDrain()) { pop(pData->mProfileIsShrink, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileIsBlow, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileIsShake, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileIsDown, dec); }
    if (!dec.isDrain()) { pop(pData->mProfileIsToMain, dec); }
}

__attribute__((weak)) void nNetMsgData::ToolEasy::freeData(nNetMsgData::ToolEasy::stMsgToolEasyData* pData) {
    DDON_STUB("nNetMsgData::ToolEasy::freeData")
    /* stub */
}

void nNetMsgData::composeOcdActiveMsg(nObjCondition::stOcdActiveMsg& dstMsg, const nObjCondition::stOcdActiveInfo& srcInfo) {
    const u8 t0 = srcInfo.mActiveLv;
    const u8 t1 = srcInfo.mImmuneLv;
    dstMsg.mOcdUIDMsg = static_cast<unsigned char>(srcInfo.mIndex | (srcInfo.mBank * 32));
    dstMsg.mOcdActiveLvMsg = static_cast<unsigned char>(t1 | (t0 * 16));
}

