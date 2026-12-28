// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetMsgBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cNetBase.h"
#include "../../XFramework/cRemoteCall.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nNetMsgData.h"
#include "../../XFramework/nNetworkCoder.h"
#include "../../generated/shared/nSound.constants.h"
#include "sContextManager.h"
#include "uControl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* nNetMsg::cNetMsgBase::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* nNetMsg::cNetMsgReceiveInfo::MyDTI::newInstance() const {
    return new (16u) nNetMsg::cNetMsgReceiveInfo;
}

MtObject* nNetMsg::cCoder::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cCoder;
}

MtObject* nNetMsg::cDecoder::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cDecoder;
}

void* nNetMsg::cDecoder::operator new(size_t sz, u32 align) {
    return ::nNetMsg::cDecoder::getAllocator()->memAlloc(sz, align, ::nNetMsg::cDecoder::DTI.getID());
}

void nNetMsg::cNetMsgReceiveInfo::createProperty(MtPropertyList& s) {
    this->::MtNetObject::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mQuat", &mQuat, 0u, 0u);
}

nNetMsg::cNetMsgBase::cNetMsgBase() {
    setAttribute(0u);
    mpStream = nullptr;
    mIncludePacket = 0u;
    mMsgGroup = 0xffu;
    mMsgId = 0xffu;
    mCharacterId = 0u;
    mSessionInstanceIndex = 0u;
    mpNetBase = nullptr;
}

nNetMsg::cNetMsgBase::~cNetMsgBase() {
    mpStream = nullptr;
}

nNetMsg::cCoder::~cCoder() {
    if (mpCod == nullptr) {
        return;
    }
    delete mpCod;
    mpCod = nullptr;
}

nNetMsg::cNetMsgBase* nNetMsg::cNetMsgBase::createNetMsg(u32 msgId, nNetBase::cNetBase* pNetMsg) {
    const MtDTI* pDti;
    nNetMsg::cNetMsgBase* pMsg = nullptr;
    u32 id = (static_cast<u8>(msgId >> 24) << 24) + (static_cast<u8>(msgId >> 16) << 16) + (static_cast<u8>(msgId >> 8) << 8);
    pDti = MtDTI::from(id);
    if (pDti != nullptr) {
        MtObject* pMtObject = pDti->newInstance();
        if (pMtObject != nullptr) {
            pMsg = static_cast<nNetMsg::cNetMsgBase*>(pMtObject->cast(nNetMsg::cNetMsgBase::DTI));
            if (pMsg != nullptr) {
                pMsg->mpNetBase = pNetMsg;
                pMsg->setMsgGroup(static_cast<u8>(msgId >> 24));
                pMsg->setMsgId(static_cast<u8>(msgId));
                switch (static_cast<u8>(msgId >> 24)) {
                    case 64: {
                        bool isPl = false;
                        if (pNetMsg != nullptr) {
                            isPl = sContextManager::getInstance()->isPlayerRPCID(pNetMsg->getRpcId());
                        }
                        if (isPl) {
                            pMsg->setSessionInstanceIndex(2);
                        } else {
                            pMsg->setSessionInstanceIndex(0);
                        }
                        break;
                    }
                    case 65:
                        switch (static_cast<u8>(msgId >> 16)) {
                            case 0:
                                switch (static_cast<u8>(msgId)) {
                                    case 1:
                                        pMsg->setSessionInstanceIndex(2);
                                        break;
                                    default:
                                        pMsg->setSessionInstanceIndex(0);
                                        break;
                                }
                                break;
                            case 1:
                                pMsg->setSessionInstanceIndex(0);
                                break;
                        }
                        break;
                    default:
                        pMsg->setSessionInstanceIndex(0);
                        break;
                }
            }
        }
    }
    return pMsg;
}

bool nNetMsg::cNetMsgBase::sendMessageCore() {
    MtMemoryStream* t1 = mpStream;
    mCod.mpCod = new nNetwork::Coder(*t1);
    return true;
}

bool nNetMsg::cNetMsgBase::receiveMessageCore() {
    MtMemoryStream* t0 = mpStream;
    mDec.mpDec = new ::nNetwork::Decoder(*t0);
    nNetMsgData::Base::stMsgBaseData* t2 = ::nNetMsgData::Base::deserialize(*mpMsgHead, mDec);
    if ((mpMsgBaseData = t2) != nullptr) {
        ::nNetMsgData::Base::freeData(mpMsgBaseData);
        return true;
    } else {
        return false;
    }
}

void nNetMsg::cNetMsgBase::pushUniqueId(u32 uniqueId) {
    // workaround
    nLayout::stUniqueID* pUid = reinterpret_cast<nLayout::stUniqueID*>(&uniqueId);
    if (pUid->mKind == nLayout::U_PL) {
        cContextInstHm* pInst = sContextManager::getInstance()->getContextPlayerIndex(pUid->mMemberIndex, true);
        if (pInst != nullptr && sContextManager::getInstance()->isPartyMember(pInst)) {
            nLayout::stUniqueID sendId(nLayout::U_PL, cContextInterface::getMemberIndex(pInst), false);
            uniqueId = sendId.mUniqueId;
        } else {
            uniqueId = 0x80000FF1;
        }
    }
    push(uniqueId);
}

u32 nNetMsg::cNetMsgBase::popUniqueId(u32 uniqueId) {
    if ((uniqueId & 7u) == 1) {
        return ::cContextInterface::getUniqueId(static_cast<const cContextInstance*>(::sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(static_cast<s32>((uniqueId >> 4) & 0xFFFFFu))), static_cast<const cContextCharacter*>(nullptr));
    } else {
        return uniqueId;
    }
}

const MtDTI& nNetMsg::cNetMsgReceiveInfo::getDTI() const {
    return nNetMsg::cNetMsgReceiveInfo::DTI;
}

const MtDTI& nNetMsg::cNetMsgBase::getDTI() const {
    return nNetMsg::cNetMsgBase::DTI;
}

const MtDTI& nNetMsg::cCoder::getDTI() const {
    return nNetMsg::cCoder::DTI;
}

const MtDTI& nNetMsg::cDecoder::getDTI() const {
    return nNetMsg::cDecoder::DTI;
}

inline nNetMsg::cNetMsgBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgBase::MyDTI nNetMsg::cNetMsgBase::DTI("cNetMsgBase", &::cRemoteCall::DTI, 104ul, 0u, 1u);

inline nNetMsg::cNetMsgReceiveInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgReceiveInfo::MyDTI nNetMsg::cNetMsgReceiveInfo::DTI("cNetMsgReceiveInfo", &::MtNetObject::DTI, 112ul, 0u, 0u);

inline nNetMsg::cCoder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cCoder::MyDTI nNetMsg::cCoder::DTI("nNetMsg::cCoder", &::MtObject::DTI, 16ul, 0u, 0u);

inline nNetMsg::cDecoder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cDecoder::MyDTI nNetMsg::cDecoder::DTI("nNetMsg::cDecoder", &::MtObject::DTI, 16ul, 0u, 0u);

