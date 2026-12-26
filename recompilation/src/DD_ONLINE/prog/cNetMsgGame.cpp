// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cNetMsgGame.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cGameDataCache.h"
#include "cNetGameServer.h"
#include "cNetMsgBase.h"
#include "cNetSessionManager.h"
#include "cPRTManager.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nNetMsgData.h"
#include "../../XFramework/nNetworkCoder.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "sEventManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* nNetMsg::cNetMsgGameBase::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& nNetMsg::cNetMsgGameEasy::getDTI() const {
    return nNetMsg::cNetMsgGameEasy::DTI;
}

__attribute__((weak)) bool nNetMsg::cNetMsgGameEasy::sendMessage(sGame& rfGame) {
    DDON_STUB("nNetMsg::cNetMsgGameEasy::sendMessage")
    return {};
}

__attribute__((weak)) bool nNetMsg::cNetMsgGameEasy::receiveMessage(sGame& rfGame) {
    DDON_STUB("nNetMsg::cNetMsgGameEasy::receiveMessage")
    return {};
}

MtObject* nNetMsg::cNetMsgGameEasy::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cNetMsgGameEasy;
}

const MtDTI& nNetMsg::cNetMsgGameNormal::getDTI() const {
    return nNetMsg::cNetMsgGameNormal::DTI;
}

__attribute__((weak)) bool nNetMsg::cNetMsgGameNormal::sendMessage(sGame& rfGame) {
    DDON_STUB("nNetMsg::cNetMsgGameNormal::sendMessage")
    return {};
}

__attribute__((weak)) bool nNetMsg::cNetMsgGameNormal::receiveMessage(sGame& rfGame) {
    DDON_STUB("nNetMsg::cNetMsgGameNormal::receiveMessage")
    return {};
}

bool nNetMsg::cNetMsgGameNormal::sendMsgGameSetEmDie(sGame& rfGame) {
    sSetManager* v0_3 = ::sSetManager::getInstance();
    bool b6_0;
    if (v0_3->getEnemyDieNum() != 0) {
        mCod.mpCod->writeU32(v0_3->getEnemyDieNum());
        if (v0_3->mEnemyDie.mLength != 0) {
            u32 v0_0 = v0_3->mEnemyDie.mLength;
            unsigned int i0_10 = 0;
            u32 v1_0;
            for (;;) {
                if (v0_3->mEnemyDie.mpArray[i0_10] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    u32 t0 = static_cast<sSetManager::cEnemyDie*>(v0_3->mEnemyDie.mpArray[i0_10])->mLayoutId.mLayoutID;
                    unsigned short t1 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_3->mEnemyDie.mpArray[i0_10]) + 12);
                    unsigned short t2 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_3->mEnemyDie.mpArray[i0_10]) + 16);
                    mCod.mpCod->writeU16(static_cast<u16>(t0 & 1023u));
                    mCod.mpCod->writeU16(static_cast<u16>((t0 >> 10) & 0xFFFFu));
                    mCod.mpCod->writeU16(t1);
                    mCod.mpCod->writeU16(static_cast<u16>(0));
                    mCod.mpCod->writeU16(t2);
                    v1_0 = v0_3->mEnemyDie.mLength;
                }
                if ((i0_10 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_10 += 1u;
                } else {
                    break;
                }
            }
        }
        sSetManager* v3_12 = ::sSetManager::getInstance();
        u32 v5_0;
        if (v3_12->mEnemyDie.mLength == 0) {
            v5_0 = v3_12->mEnemyDie.mLength;
        } else {
            u32 v3_0 = v3_12->mEnemyDie.mLength;
            unsigned int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                if (v3_12->mEnemyDie.mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete v3_12->mEnemyDie.mpArray[i3_3];
                    v4_0 = v3_12->mEnemyDie.mLength;
                }
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    v5_0 = v4_0;
                    break;
                }
            }
        }
        if (v3_12->mEnemyDie.mpArray != nullptr) {
            ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(v3_12->mEnemyDie.mpArray));
        }
        v3_12->mEnemyDie.mpArray = nullptr;
        v3_12->mEnemyDie.mBufsiz = 0;
        v3_12->mEnemyDie.mLength = 0;
        b6_0 = true;
    } else {
        b6_0 = false;
    }
    return b6_0;
}

__attribute__((weak)) bool nNetMsg::cNetMsgGameNormal::sendMsgGameFreeMarker(sGame& rfGame) {
    DDON_STUB("nNetMsg::cNetMsgGameNormal::sendMsgGameFreeMarker")
    return {};
}

__attribute__((weak)) bool nNetMsg::cNetMsgGameNormal::receiveMsgGameStage(sGame& rfGame) {
    DDON_STUB("nNetMsg::cNetMsgGameNormal::receiveMsgGameStage")
    return {};
}

__attribute__((weak)) bool nNetMsg::cNetMsgGameNormal::receiveMsgGameFreeMarker(sGame& rfGame) {
    DDON_STUB("nNetMsg::cNetMsgGameNormal::receiveMsgGameFreeMarker")
    return {};
}

MtObject* nNetMsg::cNetMsgGameNormal::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cNetMsgGameNormal;
}

inline nNetMsg::cNetMsgGameBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgGameBase::MyDTI nNetMsg::cNetMsgGameBase::DTI("cNetMsgGameBase", &::nNetMsg::cNetMsgBase::DTI, 112ul, 0u, 1u);

inline nNetMsg::cNetMsgGameNormal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgGameNormal::MyDTI nNetMsg::cNetMsgGameNormal::DTI("cNetMsgGameNormal", &::nNetMsg::cNetMsgGameBase::DTI, 120ul, 0x41000000u, 0u);

inline nNetMsg::cNetMsgGameEasy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgGameEasy::MyDTI nNetMsg::cNetMsgGameEasy::DTI("cNetMsgGameEasy", &::nNetMsg::cNetMsgGameBase::DTI, 120ul, 0x41010000u, 0u);

