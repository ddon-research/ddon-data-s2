// Reconstructed from the game's DWARF debug information.
#include <new>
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

__attribute__((weak)) void nNetMsgData::popNormalPos(nNetMsgData::stVector3& dstPos, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::popNormalPos")
    /* stub */
}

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

void nNetMsgData::decomposeOcdActiveMsg(nObjCondition::stOcdActiveInfo& dstInfo, const nObjCondition::stOcdActiveMsg& srcMsg) {
    const u8 t0 = srcMsg.mOcdUIDMsg;
    dstInfo.mBank = static_cast<u8>(static_cast<unsigned long>(t0) >> 5);
    dstInfo.mIndex = t0 & 31;
    const u8 t1 = srcMsg.mOcdActiveLvMsg;
    dstInfo.mActiveLv = static_cast<u8>(static_cast<unsigned long>(t1) >> 4);
    dstInfo.mImmuneLv = t1 & 15;
}

void nNetMsgData::composeOcdActiveMsg(nObjCondition::stOcdActiveMsg& dstMsg, const nObjCondition::stOcdActiveInfo& srcInfo) {
    const u8 t0 = srcInfo.mActiveLv;
    const u8 t1 = srcInfo.mImmuneLv;
    dstMsg.mOcdUIDMsg = static_cast<unsigned char>(srcInfo.mIndex | (srcInfo.mBank * 32));
    dstMsg.mOcdActiveLvMsg = static_cast<unsigned char>(t1 | (t0 * 16));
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

__attribute__((weak)) nNetMsgData::CtrlAction::stMsgCtrlActionData* nNetMsgData::CtrlAction::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec, bool isSameVer) {
    DDON_STUB("nNetMsgData::CtrlAction::deserialize")
    return nullptr;
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receivePktCondition(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receivePktCondition")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receivePktCliffHang(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receivePktCliffHang")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receivePktEnemyClimb(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receivePktEnemyClimb")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receivePktShlShot(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receivePktShlShot")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgEnemyStatusCtrl(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgEnemyStatusCtrl")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgWallClimb(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgWallClimb")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgSlaveDamage(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgSlaveDamage")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgCatchRequest(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgCatchRequest")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgActBow(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgActBow")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgMasterParam(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgMasterParam")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgOmRelease(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec, u32 msgId) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgOmRelease")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgShlStickParam(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgShlStickParam")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgCustomSkillSync(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgCustomSkillSync")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgSlaveDamageSv(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgSlaveDamageSv")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::receiveMsgShlRequestFromSlave(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::receiveMsgShlRequestFromSlave")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::freeData(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData) {
    DDON_STUB("nNetMsgData::CtrlAction::freeData")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::popPos(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::popPos")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::CtrlAction::popActionNo(nNetMsgData::CtrlAction::stMsgCtrlActionData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlAction::popActionNo")
    /* stub */
}

__attribute__((weak)) nNetMsgData::CtrlBase::stMsgCtrlBaseData* nNetMsgData::CtrlBase::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::CtrlBase::deserialize")
    return nullptr;
}

__attribute__((weak)) void nNetMsgData::CtrlBase::freeData(nNetMsgData::CtrlBase::stMsgCtrlBaseData* pData) {
    DDON_STUB("nNetMsgData::CtrlBase::freeData")
    /* stub */
}

__attribute__((weak)) nNetMsgData::GameBase::stMsgGameBaseData* nNetMsgData::GameBase::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameBase::deserialize")
    return nullptr;
}

__attribute__((weak)) void nNetMsgData::GameBase::freeData(nNetMsgData::GameBase::stMsgGameBaseData* pData) {
    DDON_STUB("nNetMsgData::GameBase::freeData")
    /* stub */
}

__attribute__((weak)) nNetMsgData::GameEasy::stMsgGameEasyData* nNetMsgData::GameEasy::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameEasy::deserialize")
    return nullptr;
}

__attribute__((weak)) void nNetMsgData::GameEasy::receiveMsgGameEasyPRTSet(nNetMsgData::GameEasy::stMsgGameEasyData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameEasy::receiveMsgGameEasyPRTSet")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::GameEasy::receiveMsgGameEasyPRTInfo(nNetMsgData::GameEasy::stMsgGameEasyData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameEasy::receiveMsgGameEasyPRTInfo")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::GameEasy::receiveMsgGameEasyAreaRelease(nNetMsgData::GameEasy::stMsgGameEasyData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameEasy::receiveMsgGameEasyAreaRelease")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::GameEasy::freeData(nNetMsgData::GameEasy::stMsgGameEasyData* pData) {
    DDON_STUB("nNetMsgData::GameEasy::freeData")
    /* stub */
}

__attribute__((weak)) nNetMsgData::GameNormal::stMsgGameNormalData* nNetMsgData::GameNormal::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameNormal::deserialize")
    return nullptr;
}

__attribute__((weak)) void nNetMsgData::GameNormal::receiveMsgGamePawnMessage(nNetMsgData::GameNormal::stMsgGameNormalData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameNormal::receiveMsgGamePawnMessage")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::GameNormal::receiveMsgGameSetEmDie(nNetMsgData::GameNormal::stMsgGameNormalData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameNormal::receiveMsgGameSetEmDie")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::GameNormal::receiveMsgGameFreeMarker(nNetMsgData::GameNormal::stMsgGameNormalData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::GameNormal::receiveMsgGameFreeMarker")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::GameNormal::freeData(nNetMsgData::GameNormal::stMsgGameNormalData* pData) {
    DDON_STUB("nNetMsgData::GameNormal::freeData")
    /* stub */
}

__attribute__((weak)) nNetMsgData::SetBase::stMsgSetBaseData* nNetMsgData::SetBase::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::SetBase::deserialize")
    return nullptr;
}

__attribute__((weak)) void nNetMsgData::SetBase::freeData(nNetMsgData::SetBase::stMsgSetBaseData* pData) {
    DDON_STUB("nNetMsgData::SetBase::freeData")
    /* stub */
}

__attribute__((weak)) nNetMsgData::SetNormal::stMsgSetNormalData* nNetMsgData::SetNormal::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::SetNormal::deserialize")
    return nullptr;
}

__attribute__((weak)) void nNetMsgData::SetNormal::receiveMsgSetChangeMaster(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::SetNormal::receiveMsgSetChangeMaster")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::SetNormal::receiveMsgSetMasterInfo(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::SetNormal::receiveMsgSetMasterInfo")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::SetNormal::receiveMsgSetRequestCreateContext(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::SetNormal::receiveMsgSetRequestCreateContext")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::SetNormal::receiveMsgSetCreateContext(nNetMsgData::SetNormal::stMsgSetNormalData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::SetNormal::receiveMsgSetCreateContext")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::SetNormal::freeData(nNetMsgData::SetNormal::stMsgSetNormalData* pData) {
    DDON_STUB("nNetMsgData::SetNormal::freeData")
    /* stub */
}

__attribute__((weak)) nNetMsgData::ToolBase::stMsgToolBaseData* nNetMsgData::ToolBase::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::ToolBase::deserialize")
    return nullptr;
}

__attribute__((weak)) void nNetMsgData::ToolBase::freeData(nNetMsgData::ToolBase::stMsgToolBaseData* pData) {
    DDON_STUB("nNetMsgData::ToolBase::freeData")
    /* stub */
}

__attribute__((weak)) nNetMsgData::ToolEasy::stMsgToolEasyData* nNetMsgData::ToolEasy::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::ToolEasy::deserialize")
    return nullptr;
}

__attribute__((weak)) void nNetMsgData::ToolEasy::receiveMsgDamageProfileStart(nNetMsgData::ToolEasy::stMsgToolEasyData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::ToolEasy::receiveMsgDamageProfileStart")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::ToolEasy::receiveMsgDamageProfileNode(nNetMsgData::ToolEasy::stMsgToolEasyData* pData, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::ToolEasy::receiveMsgDamageProfileNode")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::ToolEasy::freeData(nNetMsgData::ToolEasy::stMsgToolEasyData* pData) {
    DDON_STUB("nNetMsgData::ToolEasy::freeData")
    /* stub */
}

__attribute__((weak)) nNetMsgData::ToolNormal::stMsgToolNormalData* nNetMsgData::ToolNormal::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::ToolNormal::deserialize")
    return nullptr;
}

__attribute__((weak)) void nNetMsgData::ToolNormal::freeData(nNetMsgData::ToolNormal::stMsgToolNormalData* pData) {
    DDON_STUB("nNetMsgData::ToolNormal::freeData")
    /* stub */
}

