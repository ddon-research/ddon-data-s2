// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetBase.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "cNetGameServer.h"
#include "cNetMsgBase.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cRemoteCall.h"
#include "../../XFramework/cRemoteProcedure.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNetMsgData.h"
#include "../../XFramework/nNetworkCoder.h"
#include "../../generated/shared/nSound.constants.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sRemoteProcedure.h"
#include "sRemoteProcedureExt.h"
#include "uControl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nNetBase::cNetBase::getDTI() const {
    return nNetBase::cNetBase::DTI;
}

nNetBase::cNetBase::cNetBase() {
    mGroup = 0xFF;
    mId = 0xFF;
    mType = 0xFF;
    mKind = 0xFF;
    mPrio = ::nNetMsg::MSG_PRIO_LOW;
    mAdr = ::nNetMsg::MSG_ADR_LOCAL;
    mCharacterId = 0;
    mLastSendFrame = ::sMain::getInstance()->getFrameTimer();
    mLastSendMsgId = 0;
    mLastRecvMsgId = 0;
}

nNetBase::cNetBase::~cNetBase() {
    remove();
}

void nNetBase::cNetBase::createProperty(MtPropertyList& s) {
    this->::cRemoteProcedure::createProperty(s);
}

MtUI* nNetBase::cNetBase::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetBase::cNetBase::castMsgAddress(nNetMsg::cNetMsgBase* pMsg) {
    switch (mAdr) {
        case ::nNetMsg::MSG_ADR_LOCAL:
        {
            sendLocal(getRpcId(), *pMsg);
            break;
        }
        case ::nNetMsg::MSG_ADR_ALL:
        {
            if (mValid) {
                RPC_ID t0 = getRpcId();
                if (t0 != 0) {
                    static_cast<sRemoteProcedureExt*>(::sRemoteProcedure::getInstance())->sendNetwork(static_cast<MtObject*>(pMsg), 131072, 0u, static_cast<u32>(getPrio()), t0);
                    sendLocal(t0, *pMsg);
                }
            }
            break;
        }
        case ::nNetMsg::MSG_ADR_OTHER:
        {
            if (mValid) {
                if (getRpcId() != 0) {
                    static_cast<sRemoteProcedureExt*>(::sRemoteProcedure::getInstance())->sendNetwork(static_cast<MtObject*>(pMsg), 196608, 0u, static_cast<u32>(getPrio()), getRpcId());
                }
            }
            break;
        }
        case ::nNetMsg::MSG_ADR_PEER:
        {
            if (mValid) {
                RPC_ID t1 = getRpcId();
                if (t1 != 0) {
                    u32 t2 = getCharacterId();
                    nNetMsg::MSG_PRIO t3 = getPrio();
                    bool t4 = ::sGame::getInstance()->isMySelfCharacterId(t2);
                    static_cast<sRemoteProcedureExt*>(::sRemoteProcedure::getInstance())->sendNetwork(static_cast<MtObject*>(pMsg), 0, t2, static_cast<u32>(t3), t1);
                    if (t4) {
                        sendLocal(t1, *pMsg);
                    }
                }
            }
            break;
        }
        case ::nNetMsg::MSG_ADR_SERVER:
        {
            if (mValid) {
                if (getRpcId() != 0) {
                    static_cast<sRemoteProcedureExt*>(::sRemoteProcedure::getInstance())->sendNetwork(static_cast<MtObject*>(pMsg), 262144, 0u, 0u, getRpcId());
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) bool nNetBase::cNetBase::sendLocal(RPC_ID receiver_id, nNetMsg::cNetMsgBase& call) {
    DDON_STUB("nNetBase::cNetBase::sendLocal")
    return {};
}

nNetBase::cNetBase* nNetBase::cNetBase::createNetRpc(u32 rpcType) {
    const MtDTI* t0 = ::MtDTI::from(rpcType * 0x1000000u);
    MtObject* v2_0;
    if (t0 == nullptr) {
        v2_0 = nullptr;
    } else {
        MtObject* v0_2 = t0->newInstance();
        if (v0_2 == nullptr) {
            v2_0 = nullptr;
        } else {
            const MtDTI& t2 = v0_2->getDTI();
            MT_CTSTR v0_1 = ::nNetBase::cNetBase::DTI.mName;
            if (v0_1 != t2.mName) {
                for (const MtDTI* v0_0 = &t2;;) {
                    if (v0_0->mpParent == nullptr) {
                        v2_0 = nullptr;
                        return static_cast<nNetBase::cNetBase*>(v2_0);
                    } else {
                        if (v0_1 != v0_0->mpParent->mName) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
            }
            v2_0 = v0_2;
        }
    }
    return static_cast<nNetBase::cNetBase*>(v2_0);
}

uControl* nNetBase::cNetBase::getOwner() const {
    return nullptr;
}

void nNetBase::cNetBase::sendNetMessage(u32 netMsgId) {
}

void nNetBase::cNetBase::receiveNetMessage(nNetMsg::cNetMsgBase& call, s32 member_index) {
}

bool nNetBase::cNetBase::processRemoteCall(cRemoteCall& rpc, bool isParallel, s32 member_id) {
    if (isParallel) {
        receiveNetMessage(static_cast<nNetMsg::cNetMsgBase&>(rpc), member_id);
        return true;
    }
    if (cRemoteProcedure::processRemoteCall(rpc, false, member_id)) {
        return true;
    }
    return processRemoteCallDefault(rpc, false, member_id);
}

inline nNetBase::cNetBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetBase::cNetBase::MyDTI nNetBase::cNetBase::DTI("cNetBase", &::cRemoteProcedure::DTI, 128ul, 0u, 1u);

MtObject* nNetBase::cNetBase::MyDTI::newInstance() const {
    return nullptr;
}

