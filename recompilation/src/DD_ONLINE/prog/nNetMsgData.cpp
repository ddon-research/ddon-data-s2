// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "nNetMsgData.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemory.h"
#include "cNetMsgBase.h"
#include "../../XFramework/nNetworkCoder.h"
#include "nOcdMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void nNetMsgData::popNetPos(nNetMsgData::stNetPos& dstPos, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::popNetPos")
    /* stub */
}

__attribute__((weak)) void nNetMsgData::popNormalPos(nNetMsgData::stVector3& dstPos, nNetMsg::cDecoder& dec) {
    DDON_STUB("nNetMsgData::popNormalPos")
    /* stub */
}

__attribute__((weak)) u32 nNetMsgData::createIncludePacketCtrl(u32 msgId) {
    DDON_STUB("nNetMsgData::createIncludePacketCtrl")
    return {};
}

bool nNetMsgData::isIncludePacket(u32 bit, u32 includePacket) {
    return (bit & includePacket) != 0;
}

void nNetMsgData::decomposeOcdActiveMsg(nObjCondition::stOcdActiveInfo& dstInfo, const nObjCondition::stOcdActiveMsg& srcMsg) {
    // Approximate from the ELF
    const u8 t0 = srcMsg.mOcdUIDMsg;
    dstInfo.mBank = static_cast<u8>(static_cast<unsigned long>(t0) >> 5);
    dstInfo.mIndex = t0 & 31;
    const u8 t1 = srcMsg.mOcdActiveLvMsg;
    dstInfo.mActiveLv = static_cast<u8>(static_cast<unsigned long>(t1) >> 4);
    dstInfo.mImmuneLv = t1 & 15;
}

void nNetMsgData::composeOcdActiveMsg(nObjCondition::stOcdActiveMsg& dstMsg, const nObjCondition::stOcdActiveInfo& srcInfo) {
    // Approximate from the ELF
    const u8 t0 = srcInfo.mActiveLv;
    const u8 t1 = srcInfo.mImmuneLv;
    dstMsg.mOcdUIDMsg = static_cast<unsigned char>(static_cast<unsigned long>(srcInfo.mIndex) | static_cast<unsigned long>(static_cast<long>(srcInfo.mBank) * 32));
    dstMsg.mOcdActiveLvMsg = static_cast<unsigned char>(static_cast<unsigned long>(t1) | static_cast<unsigned long>(static_cast<long>(t0) * 16));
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
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 8);
}

