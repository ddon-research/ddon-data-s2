// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "cNetLoginServer.h"
#include "Protocol/LoginSession/C2L.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/CharacterCommon.h"
#include "Protocol/PacketData/CharacterParam.h"
#include "../../generated/shared/Error.h"
#include "Protocol/PacketData/GP.h"
#include "Protocol/PacketData/Item.h"
#include "Protocol/LoginSession/L2C.h"
#include "Protocol/PacketData/Message.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtBigInt.h"
#include "../../MT/MtCipher.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetDevice.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Server.h"
#include "Protocol/PacketData/ServerSetting.h"
#include "cCharacterData.h"
#include "cEquipData.h"
#include "cNetGameServer.h"
#include "cPacket.h"
#include "cSeedServerConnection.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "nDialog.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "sDDOMain.h"
#include "sDialogBase.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sHttpClient.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cNetLoginServer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cNetLoginServer::MyDTI cNetLoginServer::DTI("cNetLoginServer", &::MtObject::DTI, 8704ul, 0u, 0u);

inline cNetLoginServer::cCtrlFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cNetLoginServer::cCtrlFlow::MyDTI cNetLoginServer::cCtrlFlow::DTI("cNetLoginServer::cCtrlFlow", &::MtObject::DTI, 40ul, 0u, 0u);

inline cSeedLoginSvConnection::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSeedLoginSvConnection::MyDTI cSeedLoginSvConnection::DTI("cSeedLoginSvConnection", &::cSeedServerConnection::DTI, 400ul, 0u, 0u);

BOOL cSeedLoginSvConnection::OnPacket_L2C_NONE(CPacket* pPacket) {
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_PING_RES(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_PING_RES packet;
    if (packet.ReadPacket(pPacket) == 0) {
        return 0;
    }
    s32 tmpErr = packet.Error() ? packet.Error() : packet.Result();
    cNetLoginServer* t1 = getManager();
    t1->mErrorCode[cNetLoginServer::COM_PING] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        t1->mStatus[cNetLoginServer::COM_PING] = sNetworkExt::NET_STAT_ERROR;
        if (!t1->mIsNgErrorDialog[cNetLoginServer::COM_PING]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        t1->mStatus[cNetLoginServer::COM_PING] = sNetworkExt::NET_STAT_SUCCESS;
    }
    t1 = getManager();
    if (packet.Result() == 0) {
        MtNetTime::Total t2 = MtNetTime::mInstance.getTotalTime() - t1->mLastSendPingTime;
        t1->mAverageRTT = (t1->mAverageRTT + t2) >> 1;
        if (t2 > t1->mMaxRTT) {
            t1->mMaxRTT = t2;
        }
    }
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_LOGIN_RES(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_LOGIN_RES packet;
    if (packet.ReadPacket(pPacket) == 0) {
        return 0;
    }
    s32 tmpErr = packet.Error() ? packet.Error() : packet.m_nResult;
    cNetLoginServer* t1 = getManager();
    t1->mErrorCode[cNetLoginServer::COM_LOGIN] = static_cast<nError::ERROR_CODE>(tmpErr);
    t1->mStatus[cNetLoginServer::COM_LOGIN] = tmpErr != 0 ? sNetworkExt::NET_STAT_ERROR : sNetworkExt::NET_STAT_SUCCESS;
    if (packet.m_nResult == 0) {
        // workaround
        mGuardData.mIsLoginSuccess = true;
        memset(mGuardData.mSessionKey, 0, sizeof(mGuardData.mSessionKey));
        // workaround
        memcpy(static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->mGuardData.mReqLogin_OneTimeToken, packet.OnetimeToken(), sizeof(cNetLoginServer::cGuardData::mReqLogin_OneTimeToken));
    }
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_LOGOUT_RES(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_LOGOUT_RES packet;
    
    if (!packet.ReadPacket(pPacket)) {
        return 0;
    }
    
    s32 tmpErr = packet.Error() ? packet.Error() : packet.Result();
    getManager()->mErrorCode[cNetLoginServer::COM_LOGOUT] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        getManager()->mStatus[cNetLoginServer::COM_LOGOUT] = sNetworkExt::NET_STAT_ERROR;
        if (!getManager()->mIsNgErrorDialog[cNetLoginServer::COM_LOGOUT]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        getManager()->mStatus[cNetLoginServer::COM_LOGOUT] = sNetworkExt::NET_STAT_SUCCESS;
    }
    
    if (packet.Result() == 0) {
        mGuardData.mIsLoginSuccess = false;
        __builtin_memset(mGuardData.mSessionKey, 0, sizeof(mGuardData.mSessionKey));
        getManager()->mStatus[cNetLoginServer::COM_LOGIN] = sNetworkExt::NET_STAT_NONE;
    }
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_GET_GAME_SERVER_LIST_RES(CPacket* pPacket) {
    if (mpGetGameServerListPacket != nullptr) {
        delete mpGetGameServerListPacket;
        mpGetGameServerListPacket = nullptr;
    }
    nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES& packet = *new (16u) nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES;
    mpGetGameServerListPacket = &packet;
    if (packet.ReadPacket(pPacket) == 0) {
        if (mpGetGameServerListPacket != nullptr) {
            delete mpGetGameServerListPacket;
            mpGetGameServerListPacket = nullptr;
        }
        return 0;
    }
    s32 tmpErr = packet.Error() ? packet.Error() : packet.Result();
    cNetLoginServer* t1 = getManager();
    t1->mErrorCode[cNetLoginServer::COM_GET_GAME_SERVER_LIST] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        t1->mStatus[cNetLoginServer::COM_GET_GAME_SERVER_LIST] = sNetworkExt::NET_STAT_ERROR;
        if (!t1->mIsNgErrorDialog[cNetLoginServer::COM_GET_GAME_SERVER_LIST]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        t1->mStatus[cNetLoginServer::COM_GET_GAME_SERVER_LIST] = sNetworkExt::NET_STAT_SUCCESS;
    }
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_GET_GAME_SESSION_KEY_RES(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_GET_GAME_SESSION_KEY_RES packet;
    if (packet.ReadPacket(pPacket) == 0) {
        return 0;
    }
    s32 tmpErr = packet.Error() ? packet.Error() : packet.m_nResult;
    cNetLoginServer* t1 = getManager();
    t1->mErrorCode[cNetLoginServer::COM_GET_GAME_SESSION_KEY] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        t1->mStatus[cNetLoginServer::COM_GET_GAME_SESSION_KEY] = sNetworkExt::NET_STAT_ERROR;
        if (!t1->mIsNgErrorDialog[cNetLoginServer::COM_GET_GAME_SESSION_KEY]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        t1->mStatus[cNetLoginServer::COM_GET_GAME_SESSION_KEY] = sNetworkExt::NET_STAT_SUCCESS;
    }
    // workaround
    memcpy(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLoginData.mSessionKey, packet.SessionKey(), sizeof(cNetGameServer::LoginData::mSessionKey));
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_LOGIN_SERVER_CERT_NOTICE(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_LOGIN_SERVER_CERT_NOTICE packet;
    if (packet.ReadPacket(pPacket) == 0) {
        return false;
    }
    u32 hash[5];
    getManager()->getCipher()->getSHA1(packet.m_ucOpenModulo, sizeof(packet.m_ucOpenModulo) + sizeof(packet.m_ucOpenExpo), hash);
    if (memcmp(hash, packet.m_unOpenHash, sizeof(hash)) != 0) {
        return false;
    }
    MtBigInt n;
    MtBigInt e;
    n.getFromBuffer(packet.m_ucOpenModulo, sizeof(packet.m_ucOpenModulo));
    e.getFromBuffer(packet.m_ucOpenExpo, sizeof(packet.m_ucOpenExpo));
    getManager()->getCipher()->setKeys(n, e);
    getManager()->setIsReceivedOpenKey(true);
    return true;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_CLIENT_CHALLENGE_RES(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_CLIENT_CHALLENGE_RES packet;
    if (packet.ReadPacket(pPacket) != 0) {
        s32 tmpErr = packet.Error() ? packet.Error() : packet.Result();
        getManager()->recvResult(6, nullptr, nullptr, tmpErr, true, false);
        if (packet.Result() != 0) {
            return 1;
        }
        if (packet.PasswordSrcSize() != 16) {
            return 0;
        }
        u32 enc_ret_size = packet.PasswordEncSize();
        size_t enc_al8_len = (enc_ret_size + 7) & ~size_t(7);
        void* inbuf = MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(enc_al8_len, 16);
        MtMemory::clear(inbuf, enc_al8_len);
        MtMemory::copy(inbuf, packet.PasswordEnc(), packet.PasswordEncSize());
        void* outbuf = MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(enc_ret_size, 16);
        getManager()->getCipher()->decryptBF(static_cast<u8*>(inbuf), static_cast<u8*>(outbuf), enc_ret_size);
        if (memcmp(outbuf, "0123456789abcdef", packet.PasswordSrcSize()) != 0) {
            return 0;
        }
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(outbuf);
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(inbuf);
        return 1;
    }
    return 0;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_GET_ERROR_MESSAGE_LIST_RES(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_RES packet;
    s32& t2 = reinterpret_cast<s32&>(reinterpret_cast<char*>(&packet)[0xc]);
    
    if (!packet.ReadPacket(pPacket)) {
        return 0;
    }
    
    s32 tmpErr = packet.Error() ? packet.Error() : t2;
    getManager()->mErrorCode[cNetLoginServer::COM_GET_ERROR_MESSAGE_LIST] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        getManager()->mStatus[cNetLoginServer::COM_GET_ERROR_MESSAGE_LIST] = sNetworkExt::NET_STAT_ERROR;
        if (!getManager()->mIsNgErrorDialog[cNetLoginServer::COM_GET_ERROR_MESSAGE_LIST]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        getManager()->mStatus[cNetLoginServer::COM_GET_ERROR_MESSAGE_LIST] = sNetworkExt::NET_STAT_SUCCESS;
    }
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC(CPacket* pPacket) {
    mpGetErrorMessageListPacket->ReadPacket(pPacket);
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_GET_LOGIN_SETTING_RES(CPacket* pPacket) {
    if (mpGetGameSettingPacket != nullptr) {
        delete mpGetGameSettingPacket;
        mpGetGameSettingPacket = nullptr;
    }
    nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES& packet = *new (16u) nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES;
    mpGetGameSettingPacket = &packet;
    if (packet.ReadPacket(pPacket) == 0) {
        if (mpGetGameSettingPacket != nullptr) {
            delete mpGetGameSettingPacket;
            mpGetGameSettingPacket = nullptr;
        }
        return 0;
    }
    s32 tmpErr = packet.Error() ? packet.Error() : packet.Result();
    getManager()->mErrorCode[cNetLoginServer::COM_GET_GAME_SETTING] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        getManager()->mStatus[cNetLoginServer::COM_GET_GAME_SETTING] = sNetworkExt::NET_STAT_ERROR;
        if (!getManager()->mIsNgErrorDialog[cNetLoginServer::COM_GET_GAME_SETTING]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        getManager()->mStatus[cNetLoginServer::COM_GET_GAME_SETTING] = sNetworkExt::NET_STAT_SUCCESS;
    }
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_GP_COURSE_GET_INFO_RES(CPacket* pPacket) {
    sGame* t0 = sGame::getInstance();
    t0->clearChargeCourse();
    if (t0->mPacketGPCourseInfo.ReadPacket(pPacket) != 0) {
        if (t0->mPacketGPCourseInfo.m_usError == 0) {
            getManager()->mErrorCode[11] = static_cast<nError::ERROR_CODE>(t0->mPacketGPCourseInfo.m_unResult);
            if (t0->mPacketGPCourseInfo.m_unResult != 0) {
                getManager()->mStatus[11] = sNetworkExt::NET_STAT_ERROR;
                if (!getManager()->mIsNgErrorDialog[11]) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(static_cast<s32>(t0->mPacketGPCourseInfo.m_unResult));
                }
            } else {
                getManager()->mStatus[11] = sNetworkExt::NET_STAT_SUCCESS;
            }
        } else {
            getManager()->mErrorCode[11] = static_cast<nError::ERROR_CODE>(t0->mPacketGPCourseInfo.m_usError);
            getManager()->mStatus[11] = sNetworkExt::NET_STAT_ERROR;
            if (!getManager()->mIsNgErrorDialog[11]) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(t0->mPacketGPCourseInfo.m_usError);
            }
        }
        sGame::getInstance()->initChargeCourse();
        return 1;
    } else {
        return 0;
    }
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_GET_CHARACTER_LIST_RES(CPacket* pPacket) {
    if (mpGetCharacterListPacket != nullptr) {
        delete mpGetCharacterListPacket;
        mpGetCharacterListPacket = nullptr;
    }
    
    nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES& packet =
        *new (16u) nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES;
    // workaround
    auto* t1 = reinterpret_cast<unsigned char*>(&packet);
    alignas(nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES) unsigned char t2[sizeof(packet)];
    new (static_cast<void*>(t2)) nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES;
    reinterpret_cast<u16&>(t1[0x8]) = 0;
    reinterpret_cast<s32&>(t1[0xc]) = 0;
    reinterpret_cast<u32&>(t1[0x18]) = 0;
    reinterpret_cast<u32&>(t1[0x1c]) = 0;
    reinterpret_cast<bool&>(t1[0x20]) = false;
    reinterpret_cast<MtObject**&>(t1[0x28]) = nullptr;
    __builtin_memcpy(t1 + 0x10, t2 + 0x10, sizeof(void*));
    reinterpret_cast<bool&>(t1[0x30]) = false;
    mpGetCharacterListPacket = &packet;
    
    if (packet.ReadPacket(pPacket)) {
        s32 tmpErr = packet.Error() ? packet.Error() : packet.Result();
        getManager()->mErrorCode[cNetLoginServer::COM_GET_CHAR_LIST] = static_cast<nError::ERROR_CODE>(tmpErr);
        if (tmpErr != 0) {
            getManager()->mStatus[cNetLoginServer::COM_GET_CHAR_LIST] = sNetworkExt::NET_STAT_ERROR;
            if (!getManager()->mIsNgErrorDialog[cNetLoginServer::COM_GET_CHAR_LIST]) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
            }
        } else {
            getManager()->mStatus[cNetLoginServer::COM_GET_CHAR_LIST] = sNetworkExt::NET_STAT_SUCCESS;
        }
    
        if (packet.Result() == 0) {
            // workaround
            auto& t3 = reinterpret_cast<MtTypedArray<CDataCharacterListInfo>&>(t1[0x10]);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setCharacterList(t3);
        }
        return 1;
    }
    
    if (mpGetCharacterListPacket != nullptr) {
        delete mpGetCharacterListPacket;
        mpGetCharacterListPacket = nullptr;
    }
    return 0;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_DECIDE_CHARACTER_ID_RES(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_DECIDE_CHARACTER_ID_RES packet;
    if (packet.ReadPacket(pPacket) == 0) {
        return 0;
    }
    s32 tmpErr = packet.Error() ? packet.Error() : packet.m_nResult;
    cNetLoginServer* t6 = getManager();
    t6->mErrorCode[cNetLoginServer::COM_DECIDE_CHAR_ID] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        t6->mStatus[cNetLoginServer::COM_DECIDE_CHAR_ID] = sNetworkExt::NET_STAT_ERROR;
        if (!t6->mIsNgErrorDialog[cNetLoginServer::COM_DECIDE_CHAR_ID]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        t6->mStatus[cNetLoginServer::COM_DECIDE_CHAR_ID] = sNetworkExt::NET_STAT_SUCCESS;
    }
    getManager()->mLoginWaitNum = packet.WaitNum();
    getManager()->mStatus[cNetLoginServer::COM_DECIDE_CHAR_WAIT] = sNetworkExt::NET_STAT_NONE;
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_DECIDE_CANCEL_CHARACTER_RES(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_DECIDE_CANCEL_CHARACTER_RES packet;
    s32& t2 = reinterpret_cast<s32&>(reinterpret_cast<char*>(&packet)[0xc]);
    
    if (!packet.ReadPacket(pPacket)) {
        return 0;
    }
    
    s32 tmpErr = packet.Error() ? packet.Error() : t2;
    getManager()->mErrorCode[cNetLoginServer::COM_DECIDE_CANCEL_CHAR] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        getManager()->mStatus[cNetLoginServer::COM_DECIDE_CANCEL_CHAR] = sNetworkExt::NET_STAT_ERROR;
        if (!getManager()->mIsNgErrorDialog[cNetLoginServer::COM_DECIDE_CANCEL_CHAR]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        getManager()->mStatus[cNetLoginServer::COM_DECIDE_CANCEL_CHAR] = sNetworkExt::NET_STAT_SUCCESS;
    }
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_LOGIN_WAIT_NUM_NTC(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_LOGIN_WAIT_NUM_NTC packet;
    if (packet.ReadPacket(pPacket) == 0) {
        return 0;
    }
    getManager()->mLoginWaitNum = packet.WaitNum();
    cNetLoginServer* t1 = getManager();
    t1->mCreateCharacterUpdateTime = MtNetTime::mInstance.getTotalTime();
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_CREATE_CHARACTER_DATA_RES(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_RES packet;
    if (packet.ReadPacket(pPacket) == 0) {
        return 0;
    }
    s32 tmpErr = packet.Error() ? packet.Error() : packet.m_nResult;
    cNetLoginServer* t6 = getManager();
    t6->mErrorCode[cNetLoginServer::COM_CREATE_CHAR] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        t6->mStatus[cNetLoginServer::COM_CREATE_CHAR] = sNetworkExt::NET_STAT_ERROR;
        if (!t6->mIsNgErrorDialog[cNetLoginServer::COM_CREATE_CHAR]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        t6->mStatus[cNetLoginServer::COM_CREATE_CHAR] = sNetworkExt::NET_STAT_SUCCESS;
    }
    cNetLoginServer* t7 = getManager();
    t7->mLoginWaitNum = packet.WaitNum();
    t7->mCreateCharacterUpdateTime = MtNetTime::mInstance.getTotalTime();
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_CREATE_CHARACTER_DATA_NTC(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_CREATE_CHARACTER_DATA_NTC packet;
    if (packet.ReadPacket(pPacket) == 0) {
        return 0;
    }
    if (packet.Result() != 0) {
        getManager()->mStatus[cNetLoginServer::COM_CREATE_CHAR] = sNetworkExt::NET_STAT_ERROR;
        getManager()->mErrorCode[cNetLoginServer::COM_CREATE_CHAR] = static_cast<nError::ERROR_CODE>(packet.Result());
        getManager()->reqErrorDialog(cNetLoginServer::COM_CREATE_CHAR, packet.Result());
    }
    cNetLoginServer* t1 = getManager();
    t1->mLoginWaitNum = 0;
    t1->mIsWaitCreateCharacter = false;
    t1->setNewCharacterId(packet.CharacterID());
    t1->mCreateCharacterUpdateTime = MtNetTime::mInstance.getTotalTime();
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_DELETE_CHARACTER_INFO_RES(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_DELETE_CHARACTER_INFO_RES packet;
    if (!packet.ReadPacket(pPacket)) {
        return 0;
    }
    
    // workaround
    s32 tmpErr = packet.Error() ? packet.Error() : *static_cast<const s32*>(static_cast<const void*>(&static_cast<const char*>(static_cast<const void*>(&packet))[0xc]));
    getManager()->mErrorCode[cNetLoginServer::COM_DELETE_CHAR] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        getManager()->mStatus[cNetLoginServer::COM_DELETE_CHAR] = sNetworkExt::NET_STAT_ERROR;
        if (!getManager()->mIsNgErrorDialog[cNetLoginServer::COM_DELETE_CHAR]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        getManager()->mStatus[cNetLoginServer::COM_DELETE_CHAR] = sNetworkExt::NET_STAT_SUCCESS;
    }
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_NEXT_CONNECT_SERVER_NTC(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC* ptr = new (16u) nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC;
    nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC& packet = *ptr;
    if (packet.ReadPacket(pPacket) == 0) {
        delete ptr;
        return 0;
    }
    if (packet.Result() != 0) {
        s32 tmpErr = packet.Error() ? packet.Error() : packet.Result();
        cNetLoginServer* t1 = getManager();
        t1->mErrorCode[cNetLoginServer::COM_DECIDE_CHAR_WAIT] = static_cast<nError::ERROR_CODE>(tmpErr);
        if (tmpErr != 0) {
            t1->mStatus[cNetLoginServer::COM_DECIDE_CHAR_WAIT] = sNetworkExt::NET_STAT_ERROR;
            if (!t1->mIsNgErrorDialog[cNetLoginServer::COM_DECIDE_CHAR_WAIT]) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
            }
        } else {
            t1->mStatus[cNetLoginServer::COM_DECIDE_CHAR_WAIT] = sNetworkExt::NET_STAT_SUCCESS;
        }
        delete ptr;
        return 1;
    }
    if (packet.m_ucCounter != getManager()->mDecideCharReqHandle) {
        delete ptr;
        return 1;
    }
    if (mpNextConnectServerPacket != nullptr) {
        delete mpNextConnectServerPacket;
        mpNextConnectServerPacket = nullptr;
    }
    mpNextConnectServerPacket = ptr;
    cNetLoginServer* t2 = getManager();
    t2->setIsWaitDecideCharacter(false);
    s32 tmpErr = packet.Error() ? packet.Error() : packet.Result();
    t2->mErrorCode[cNetLoginServer::COM_DECIDE_CHAR_WAIT] = static_cast<nError::ERROR_CODE>(tmpErr);
    if (tmpErr != 0) {
        t2->mStatus[cNetLoginServer::COM_DECIDE_CHAR_WAIT] = sNetworkExt::NET_STAT_ERROR;
        if (!t2->mIsNgErrorDialog[cNetLoginServer::COM_DECIDE_CHAR_WAIT]) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
        }
    } else {
        t2->mStatus[cNetLoginServer::COM_DECIDE_CHAR_WAIT] = sNetworkExt::NET_STAT_SUCCESS;
    }
    return 1;
}

BOOL cSeedLoginSvConnection::OnPacket_L2C_EJECTION_NTC(CPacket* pPacket) {
    nLoginSession::CPacket_L2C_EJECTION_NTC packet;
    BOOL ret = 0;
    if (packet.ReadPacket(pPacket) != 0) {
        getManager()->reqSpecialFreeMsg(packet.Message(), true, false);
        ret = 1;
    }
    return ret;
}

MtObject* cNetLoginServer::MyDTI::newInstance() const {
    return new (16u) cNetLoginServer;
}

void* cNetLoginServer::operator new(size_t sz, u32 align) {
    return cNetLoginServer::getAllocator()->memAlloc(sz, align, cNetLoginServer::DTI.getID());
}

MtObject* cNetLoginServer::cCtrlFlow::MyDTI::newInstance() const {
    return new (16u) cNetLoginServer::cCtrlFlow;
}

MtObject* cSeedLoginSvConnection::MyDTI::newInstance() const {
    return new (16u) cSeedLoginSvConnection;
}

cNetLoginServer::cNetLoginServer() {
    MT_CHAR InitKey[32];
    memset(InitKey, 0, sizeof(InitKey));
    setSvAddrPrivate(InitKey);
    setSvPort(59595u);
    mpConnection = new (16u) cSeedLoginSvConnection(this);
    memset(mStatus, 0, sizeof(mStatus));
    memset(mErrorCode, 0, sizeof(mErrorCode));
    clearComTimerAll();
    mErrorDialogHandle = 0xffffffffu;
    memset(mIsNgErrorDialog, 0, sizeof(mIsNgErrorDialog));
    setIsNgErrorDialog(COM_PING, true);
    allClearFlow();
    clearAll();
    setLoginOnetimeTokenPrivate(InitKey);
    mCipher.initializeBF();
    mIsReceivedOpenKey = false;
    mNewCharacterId = 0u;
    mDecideCharacterId = 0u;
}

void cNetLoginServer::clearAll() {
    mLoginWaitNum = 0;
    mDecideCharReqHandle = 0;
    mIsWaitCreateCharacter = false;
    mIsWaitDecideCharacter = false;
    mMaxRTT = 0;
    mAverageRTT = 0;
    mLastSendPingTime = 0;
    mCharacterInfoForCreate.m_CharacterJobDataList.mAutoDelete = true;
    mCharacterInfoForCreate.m_CharacterEquipDataList.mAutoDelete = true;
    mCharacterInfoForCreate.m_CharacterEquipViewDataList.mAutoDelete = true;
    mCharacterInfoForCreate.m_MsgSetList.mAutoDelete = true;
    mCharacterInfoForCreate.m_ShortCutList.mAutoDelete = true;
    mCharacterInfoForCreate.m_CommunicationShortCutList.mAutoDelete = true;
    mCreateCharacterUpdateTime = 0;
}

cNetLoginServer::~cNetLoginServer() {
    if (mpConnection == nullptr) {
        return;
    }
    delete mpConnection;
    mpConnection = nullptr;
}

void cNetLoginServer::reqErrorDialog(u32 comId, s32 errNo) {
    if (!mIsNgErrorDialog[comId]) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(errNo);
    }
}

bool cNetLoginServer::isDispErrorDialog() {
    if (sDialogBase::getInstance() != nullptr) {
        nDialog::stInfo* t0 = sDialogBase::getInstance()->getInfo(mErrorDialogHandle);
        if (t0 != nullptr) {
            if (t0->state != nDialog::STATE_NONE) {
                if (t0->state == nDialog::STATE_END) {
                    if (t0->result != nDialog::RLT_CONTINUE) {
                        return false;
                    }
                }
                return true;
            }
        }
        return false;
    } else {
        return false;
    }
}

void cNetLoginServer::updateComTimer() {
    for (u32 i = 0; i < COM_NUM; i++) {
        if (mStatus[i] == sNetworkExt::NET_STAT_REQ) {
            if (mComTimer[i] >= 0.0f) {
                mComTimer[i] += sMain::getInstance()->getDeltaTime();
                f32 timeout = sMain::getInstance()->getFps() * 45.0f;
                f32 indicator = sMain::getInstance()->getFps() * 2.0f;
                if (mComTimer[i] > timeout) {
                    mStatus[i] = sNetworkExt::NET_STAT_ERROR;
                    if (i == COM_LOGOUT) {
                        disconnect(false);
                    } else {
                        reqSpecialError(33001, 13, true, false);
                    }
                } else if (mComTimer[i] > indicator) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqDispCommIndicator();
                }
            }
        }
    }
}

void cNetLoginServer::disconnect(bool isAbort) {
    if (isAbort || isConnectServer()) {
        for (u32 t1 = 0; t1 < 18; t1++) {
            mStatus[t1] = sNetworkExt::NET_STAT_NONE;
        }
        setCommnadStatusReqToError();
        if (mpConnection != nullptr) {
            mpConnection->disconnect(cSeedServerConnection::CONN_DISCONNECTED);
        }
    }
}

void cNetLoginServer::reqSpecialError(s32 errCode, s32 msgNo, bool isDisconnect, bool isReturnLauncher) {
    MtNetError error;
    error.mNo = errCode;
    error.mNative = 0;
    error.mCause = 0;
    if (msgNo < 0) {
        msgNo = 9;
    }
    reqSpecialErrorCore(msgNo, 0, &error, isDisconnect, isReturnLauncher);
    mErrorCode[COM_DROP] = (nError::ERROR_CODE)errCode;
}

void cNetLoginServer::move() {
    if (mpConnection != nullptr) {
        mpConnection->move();
    }
    updateRTT();
    updateComTimer();
}

void cNetLoginServer::updateRTT() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->mpConnection == nullptr) {
        return;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->mpConnection->mConnStatus != cSeedServerConnection::CONN_CONNECTED) {
        return;
    }
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->mpConnection->isLoginSuccess()) {
        return;
    }
    MtNetTime::Total total_time = MtNetTime::mInstance.getTotalTime();
    if ((mLastSendPingTime + 10000ul) < total_time) {
        mStatus[3] = sNetworkExt::NET_STAT_ERROR;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(3);
        mErrorCode[3] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
        if (mpConnection != nullptr) {
            if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                if (mpConnection->isLoginSuccess()) {
                    if (mpConnection->Send_C2L_PING_REQ() != 0) {
                        mStatus[3] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(3);
                        mComTimer[3] = -1.0f;
                        mLastSendPingTime = MtNetTime::mInstance.getTotalTime();
                    }
                }
            }
        }
    }
}

bool cNetLoginServer::reqConnectServer() {
    mFlow[1].mFTimer = 0.0f;
    mFlow[1].mError.mCause = 0;
    mFlow[1].mError.mNative = 0;
    mFlow[1].mCommand = 0;
    mFlow[1].mError.mNo = 0;
    mFlow[1].mRno0 = 0;
    mFlow[1].mRno1 = 0;
    mFlow[1].mIsCallback = true;
    mFlow[1].mRno0 = 0;
    return true;
}

__attribute__((weak)) s32 cNetLoginServer::connectServerFlow() {
    DDON_STUB("cNetLoginServer::connectServerFlow")
    return {};
}

bool cNetLoginServer::clientChallenge() {
    if (mpConnection == nullptr) {
        return false;
    }
    if (!sendStartBeforeLogin(COM_CLIENT_CHALLENGE)) {
        return false;
    }
    u8 commonKeySrcSize = 48;
    u8 commonKeyEnc[259] = {};
    u8 passwordSrcSize = 16;
    u8 passwordEncSize = 0;
    u8 passwordEnc[62] = {};
    static const u8 cc[65] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    MT_CHAR CommonKey[56];
    getCommonKey(CommonKey);
    for (s32 i = 0; i < commonKeySrcSize; i++) {
        CommonKey[i] = cc[MtRandom::getInstance().randomU32() & 63];
    }
    CommonKey[commonKeySrcSize] = '\0';
    mpConnection->setCommonKey(CommonKey);
    u32 enc_ret_size = getCipher()->getPlainBufferSizePKCS1v15();
    if (enc_ret_size < commonKeySrcSize) {
        return false;
    }
    if (getCipher()->mBlockSize_Guard > sizeof(commonKeyEnc)) {
        return false;
    }
    getCipher()->encryptRSA_PKCS1v15(reinterpret_cast<const u8*>(CommonKey), commonKeyEnc, commonKeySrcSize);
    getCipher()->setKeyString(CommonKey);
    const u32 pas_str_len = 16;
    const u32 pas_al8_len = 16;
    void* inbuf = MtMemory::getAllocator(7)->memAlloc(pas_al8_len, 16);
    memset(inbuf, 0, pas_al8_len);
    memcpy(inbuf, "0123456789abcdef", pas_str_len);
    void* outbuf = MtMemory::getAllocator(7)->memAlloc(pas_al8_len, 16);
    {
        u32 enc_ret_size = getCipher()->encryptBF(static_cast<u8*>(inbuf), static_cast<u8*>(outbuf), pas_al8_len);
        if (enc_ret_size > pas_al8_len) {
            MtMemory::getAllocator(7)->memFree(outbuf);
            MtMemory::getAllocator(7)->memFree(inbuf);
            return false;
        }
        passwordEncSize = static_cast<u8>(enc_ret_size);
        memcpy(passwordEnc, outbuf, enc_ret_size);
    }
    MtMemory::getAllocator(7)->memFree(outbuf);
    MtMemory::getAllocator(7)->memFree(inbuf);
    mpConnection->Send_C2L_CLIENT_CHALLENGE_REQ(commonKeySrcSize, commonKeyEnc, passwordSrcSize, passwordEncSize, passwordEnc);
    return sendEnd(COM_CLIENT_CHALLENGE);
}

bool cNetLoginServer::isConnectServer() {
    if (mpConnection != nullptr) {
        return mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED;
    } else {
        return false;
    }
}

bool cNetLoginServer::isLogin() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            return mpConnection->isLoginSuccess();
        }
    }
    return false;
}

s32 cSeedLoginSvConnection::Send_C2L_LOGIN_REQ(const char* in_strOnetimeToken, u8 in_Platform) {
    nLoginSession::CPacket_C2L_LOGIN_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket, in_strOnetimeToken, in_Platform) != 0) {
        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
        return 1;
    }
    return 0;
}

bool cNetLoginServer::logout() {
    if (!isLogin()) {
        disconnect(false);
        mStatus[COM_LOGOUT] = sNetworkExt::NET_STAT_SUCCESS;
        return true;
    }
    if (!sendStartBeforeLogin(COM_LOGOUT)) {
        return false;
    }
    if (mpConnection->Send_C2L_LOGOUT_REQ() == 0) {
        return false;
    }
    return sendEnd(COM_LOGOUT);
}

s32 cSeedLoginSvConnection::Send_C2L_LOGOUT_REQ() {
    nLoginSession::CPacket_C2L_LOGOUT_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket) != 0) {
        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
        return 1;
    }
    return 0;
}

bool cNetLoginServer::getGameSessionKey() {
    mStatus[8] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(8);
    mErrorCode[8] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2L_GET_GAME_SESSION_KEY_REQ() != 0) {
                    mStatus[8] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(8);
                    mComTimer[8] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

s32 cSeedLoginSvConnection::Send_C2L_GET_GAME_SESSION_KEY_REQ() {
    nLoginSession::CPacket_C2L_GET_GAME_SESSION_KEY_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket) != 0) {
        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
        return 1;
    }
    return 0;
}

bool cNetLoginServer::getErrorMessageList() {
    if (mpConnection != nullptr) {
        mpConnection->clearGetErrorMessageListPacket();
    }
    if (sendStart(COM_GET_ERROR_MESSAGE_LIST)) {
        if (mpConnection->Send_C2L_GET_ERROR_MESSAGE_LIST_REQ() != 0) {
            return sendEnd(COM_GET_ERROR_MESSAGE_LIST);
        }
    }
    return false;
}

s32 cSeedLoginSvConnection::Send_C2L_GET_ERROR_MESSAGE_LIST_REQ() {
    nLoginSession::CPacket_C2L_GET_ERROR_MESSAGE_LIST_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket) != 0) {
        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
        return 1;
    }
    return 0;
}

bool cNetLoginServer::getGameSetting() {
    mStatus[10] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(10);
    mErrorCode[10] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2L_GET_LOGIN_SETTING_REQ() != 0) {
                    mStatus[10] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(10);
                    mComTimer[10] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

s32 cSeedLoginSvConnection::Send_C2L_GET_LOGIN_SETTING_REQ() {
    nLoginSession::CPacket_C2L_GET_LOGIN_SETTING_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket) != 0) {
        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
        return 1;
    }
    return 0;
}

bool cNetLoginServer::getGPCourseInfo() {
    mStatus[11] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(11);
    mErrorCode[11] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2L_GP_COURSE_GET_INFO_REQ() != 0) {
                    mStatus[11] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(11);
                    mComTimer[11] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

s32 cSeedLoginSvConnection::Send_C2L_GP_COURSE_GET_INFO_REQ() {
    nLoginSession::CPacket_C2L_GP_COURSE_GET_INFO_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket) != 0) {
        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
        return 1;
    }
    return 0;
}

bool cNetLoginServer::getCharacterList() {
    mStatus[12] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(12);
    mErrorCode[12] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2L_GET_CHARACTER_LIST_REQ() != 0) {
                    mStatus[12] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(12);
                    mComTimer[12] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

s32 cSeedLoginSvConnection::Send_C2L_GET_CHARACTER_LIST_REQ() {
    nLoginSession::CPacket_C2L_GET_CHARACTER_LIST_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket) != 0) {
        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
        return 1;
    }
    return 0;
}

bool cNetLoginServer::sendGetCharacterInfo(cCharacterData* pCharData, s32 id) {
    return true;
}

bool cNetLoginServer::decideCharacterId(u32 characterId) {
    if (!sendStart(COM_DECIDE_CHAR_ID)) {
        return false;
    }
    setDecideCharacterId(characterId);
    setLoginWaitNum(0);
    setIsWaitDecideCharacter(true);
    u8 rotationServerNo = 0;
    rotationServerNo = static_cast<u8>(sHttpClient::getInstance()->getConnectServerNo());
    u32 waitNum = 0;
    mDecideCharReqHandle++;
    if (mpConnection->Send_C2L_DECIDE_CHARACTER_ID_REQ(characterId, nNet::getClientVersion(), 1, rotationServerNo, waitNum, mDecideCharReqHandle) == 0) {
        return false;
    }
    return sendEnd(COM_DECIDE_CHAR_ID);
}

bool cNetLoginServer::cancelDecideCharacterId() {
    mStatus[15] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(15);
    mErrorCode[15] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2L_DECIDE_CANCEL_CHARACTER_REQ() != 0) {
                    mStatus[15] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(15);
                    mComTimer[15] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

s32 cSeedLoginSvConnection::Send_C2L_DECIDE_CANCEL_CHARACTER_REQ() {
    nLoginSession::CPacket_C2L_DECIDE_CANCEL_CHARACTER_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket) != 0) {
        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
        return 1;
    }
    return 0;
}

bool cNetLoginServer::deleteCharacter(s32 id) {
    mStatus[16] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(16);
    mErrorCode[16] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->mGuardData.mIsLoginSuccess) {
                if (id > -1) {
                    if (mpConnection->Send_C2L_DELETE_CHARACTER_INFO_REQ(static_cast<u32>(id)) != 0) {
                        mStatus[16] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(16);
                        mComTimer[16] = 0.0f;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

s32 cSeedLoginSvConnection::Send_C2L_DELETE_CHARACTER_INFO_REQ(u32 in_CharacterID) {
    nLoginSession::CPacket_C2L_DELETE_CHARACTER_INFO_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket, in_CharacterID) != 0) {
        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
        return 1;
    }
    return 0;
}

__attribute__((weak)) bool cNetLoginServer::createCharacter(cCharacterData* pCharData) {
    DDON_STUB("cNetLoginServer::createCharacter")
    return {};
}

s32 cSeedLoginSvConnection::Send_C2L_CREATE_CHARACTER_DATA_REQ(const CCharacterInfo& in_CharacterInfo, u32 in_WaitNum, u8 in_RotationServerID) {
    nLoginSession::CPacket_C2L_CREATE_CHARACTER_DATA_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket, in_CharacterInfo, in_WaitNum, in_RotationServerID) != 0) {
        Send((char*)sendPacket.Data(), sendPacket.Size());
        return 1;
    }
    return 0;
}

s32 cSeedLoginSvConnection::Send_C2L_PING_REQ() {
    nLoginSession::CPacket_C2L_PING_REQ sendStream;
    CPacket sendPacket;
    if (sendStream.WritePacket(&sendPacket) != 0) {
        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
        return 1;
    }
    return 0;
}

bool cNetLoginServer::isCreateCharacterTimeOut() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                MtNetTime::Total now_time = MtNetTime::mInstance.getTotalTime();
                return (mCreateCharacterUpdateTime + 60000ul) < now_time;
            }
        }
    }
    return true;
}

void cNetLoginServer::reqSpecialErrorCore(s32 msgNo, MT_CTSTR pMsg, MtNetError* pErr, bool isLogout, bool isReturnLauncher) {
    if (isLogout) {
        disconnect(false);
    }
    void (*pFunc)();
    if (isReturnLauncher) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->setIsToLauncher(true);
        pFunc = &sDialogBase::callbackReturnLauncher;
    } else {
        pFunc = &sDialogBase::callbackReturnTitle;
    }
    if (sGame::getInstance()->isPlayerEditNow()) {
        msgNo = sDialogBase::getInstance()->convReturnMsgNo(msgNo);
        pFunc = &sDialogBase::callbackOffline;
    }
    mErrorDialogHandle = sDialogBase::getInstance()->request(static_cast<nDialog::MSG_NO>(msgNo), nDialog::DLOG_TYPE_OK, nDialog::DLOG_ATTR_NETWORK_ERROR, nDialog::DLOG_PRIO_HIGH, pErr, nullptr, nullptr, pFunc, nullptr, nullptr, nullptr);
    if (mErrorDialogHandle != 0xffffffffu && msgNo == -1) {
        sDialogBase::getInstance()->setFreeMessage(mErrorDialogHandle, pMsg);
    }
}

void cSeedLoginSvConnection::init() {
    this->cSeedServerConnection::mGuardData.mIsEnableCipher = true;
    mpGetGameServerListPacket = new (16u) nLoginSession::CPacket_L2C_GET_GAME_SERVER_LIST_RES;
    mpGetGameSettingPacket = new (16u) nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES;
    mpGetErrorMessageListPacket = new (16u) nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC;
    mpGetCharacterListPacket = new (16u) nLoginSession::CPacket_L2C_GET_CHARACTER_LIST_RES;
    mpNextConnectServerPacket = new (16u) nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC;
}

cSeedLoginSvConnection::~cSeedLoginSvConnection() {
    if (mpGetGameServerListPacket != nullptr) {
        delete mpGetGameServerListPacket;
        mpGetGameServerListPacket = nullptr;
    }
    if (mpGetGameSettingPacket != nullptr) {
        delete mpGetGameSettingPacket;
        mpGetGameSettingPacket = nullptr;
    }
    if (mpGetErrorMessageListPacket != nullptr) {
        delete mpGetErrorMessageListPacket;
        mpGetErrorMessageListPacket = nullptr;
    }
    if (mpGetCharacterListPacket != nullptr) {
        delete mpGetCharacterListPacket;
        mpGetCharacterListPacket = nullptr;
    }
    if (mpNextConnectServerPacket == nullptr) {
        return;
    }
    delete mpNextConnectServerPacket;
    mpNextConnectServerPacket = nullptr;
}

nLoginSession::CPacket_L2C_GET_ERROR_MESSAGE_LIST_NTC* cNetLoginServer::getGetErrorMessageListPacket() {
    return mpConnection->mpGetErrorMessageListPacket;
}

nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES* cNetLoginServer::getGetGameSettingPacket() {
    return mpConnection->mpGetGameSettingPacket;
}

nLoginSession::CPacket_L2C_NEXT_CONNECT_SERVER_NTC* cNetLoginServer::getNextConnectServerPacket() {
    return mpConnection->mpNextConnectServerPacket;
}

__attribute__((weak)) void cNetLoginServer::onConnectionClosed(s32 errCode) {
    DDON_STUB("cNetLoginServer::onConnectionClosed")
    /* stub */
}

void cSeedLoginSvConnection::reqLoginError(s32 errCode) {
    CPacket packet;
    
    if (nPacket::Write(packet, static_cast<u16>(0)) == 0 ||
        nPacket::Write(packet, static_cast<u16>(2)) == 0 ||
        nPacket::Write(packet, static_cast<u16>(0)) == 0 ||
        nPacket::Write(packet, errCode) == 0 ||
        nPacket::Write(packet, "") == 0) {
        return;
    }
    
    *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
    
    unsigned char* t1 = packet.m_pReader + 4;
    if (t1 <= packet.m_pWriter) {
        packet.m_pReader = t1;
    }
    OnPacket_L2C_LOGIN_RES(&packet);
}

void cSeedLoginSvConnection::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpManager", reinterpret_cast<MtObject* *>(&mpManager), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsLoginWithSessionKey", reinterpret_cast<MT_MFUNC>(&::cSeedLoginSvConnection::isLoginWithSessionKeyPrivate), reinterpret_cast<MT_MFUNC>(&::cSeedLoginSvConnection::setLoginWithSessionKeyPrivate), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsLoginSuccess", reinterpret_cast<MT_MFUNC>(&::cSeedLoginSvConnection::isLoginSuccessPrivate), reinterpret_cast<MT_MFUNC>(&::cSeedLoginSvConnection::setLoginSuccessPrivate), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool cSeedLoginSvConnection::isLoginWithSessionKeyPrivate() const {
    return mGuardData.mIsLoginWithSessionKey;
}

bool cSeedLoginSvConnection::isLoginSuccessPrivate() const {
    return mGuardData.mIsLoginSuccess;
}

bool cNetLoginServer::isPrologueCharacter(u32 characterId) {
    u32 num = getGetCharacterListPacket()->m_CharacterList.mLength;
    bool b3_0;
    if (num == 0) {
        b3_0 = false;
    } else {
        MtObject* * v0_3 = getGetCharacterListPacket()->m_CharacterList.mpArray;
        for (unsigned int i0_2 = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_2)]) + 24)) == characterId) {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_2)]) + 368)) == 2) {
                    b3_0 = true;
                    return b3_0;
                }
            }
            if ((i0_2 + 1u) < num) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
        b3_0 = false;
    }
    return b3_0;
}

__attribute__((weak)) void cNetLoginServer::copyRecvCharacterDataFromList(cCharacterData& dst, u32 index) {
    DDON_STUB("cNetLoginServer::copyRecvCharacterDataFromList")
    /* stub */
}

const MtDTI& cSeedLoginSvConnection::getDTI() const {
    return cSeedLoginSvConnection::DTI;
}

void cSeedLoginSvConnection::initialize() {
    this->cSeedServerConnection::initialize();
}

void cSeedLoginSvConnection::disconnect(cSeedServerConnection::eConnStatus aNextStatus) {
    mGuardData.mIsLoginSuccess = false;
    mGuardData.mSessionKey[0] = 100;
    mGuardData.mSessionKey[1] = 117;
    mGuardData.mSessionKey[2] = 115;
    mGuardData.mSessionKey[3] = 116;
    mGuardData.mSessionKey[4] = 32;
    mGuardData.mSessionKey[5] = 107;
    mGuardData.mSessionKey[6] = 101;
    mGuardData.mSessionKey[7] = 121;
    mGuardData.mSessionKey[56] = 0;
    mGuardData.mSessionKey[57] = 0;
    mGuardData.mSessionKey[58] = 0;
    mGuardData.mSessionKey[59] = 0;
    mGuardData.mSessionKey[60] = 0;
    mGuardData.mSessionKey[61] = 0;
    mGuardData.mSessionKey[62] = 0;
    mGuardData.mSessionKey[63] = 0;
    mGuardData.mSessionKey[48] = 0;
    mGuardData.mSessionKey[49] = 0;
    mGuardData.mSessionKey[50] = 0;
    mGuardData.mSessionKey[51] = 0;
    mGuardData.mSessionKey[52] = 0;
    mGuardData.mSessionKey[53] = 0;
    mGuardData.mSessionKey[54] = 0;
    mGuardData.mSessionKey[55] = 0;
    mGuardData.mSessionKey[40] = 0;
    mGuardData.mSessionKey[41] = 0;
    mGuardData.mSessionKey[42] = 0;
    mGuardData.mSessionKey[43] = 0;
    mGuardData.mSessionKey[44] = 0;
    mGuardData.mSessionKey[45] = 0;
    mGuardData.mSessionKey[46] = 0;
    mGuardData.mSessionKey[47] = 0;
    mGuardData.mSessionKey[32] = 0;
    mGuardData.mSessionKey[33] = 0;
    mGuardData.mSessionKey[34] = 0;
    mGuardData.mSessionKey[35] = 0;
    mGuardData.mSessionKey[36] = 0;
    mGuardData.mSessionKey[37] = 0;
    mGuardData.mSessionKey[38] = 0;
    mGuardData.mSessionKey[39] = 0;
    mGuardData.mSessionKey[24] = 0;
    mGuardData.mSessionKey[25] = 0;
    mGuardData.mSessionKey[26] = 0;
    mGuardData.mSessionKey[27] = 0;
    mGuardData.mSessionKey[28] = 0;
    mGuardData.mSessionKey[29] = 0;
    mGuardData.mSessionKey[30] = 0;
    mGuardData.mSessionKey[31] = 0;
    mGuardData.mSessionKey[16] = 0;
    mGuardData.mSessionKey[17] = 0;
    mGuardData.mSessionKey[18] = 0;
    mGuardData.mSessionKey[19] = 0;
    mGuardData.mSessionKey[20] = 0;
    mGuardData.mSessionKey[21] = 0;
    mGuardData.mSessionKey[22] = 0;
    mGuardData.mSessionKey[23] = 0;
    mGuardData.mSessionKey[8] = 0;
    mGuardData.mSessionKey[9] = 0;
    mGuardData.mSessionKey[10] = 0;
    mGuardData.mSessionKey[11] = 0;
    mGuardData.mSessionKey[12] = 0;
    mGuardData.mSessionKey[13] = 0;
    mGuardData.mSessionKey[14] = 0;
    mGuardData.mSessionKey[15] = 0;
    this->cSeedServerConnection::disconnect(aNextStatus);
}

BOOL cSeedLoginSvConnection::callOnPacketFunc(u32 index, CPacket* pPacket) {
    return (this->*L2C_OnPacketFuncTbl[index])(pPacket);
}

u32 cSeedLoginSvConnection::getOnPacketFuncNum() {
    return 21;
}

void cSeedLoginSvConnection::onConnected(bool result) {
    this->cSeedServerConnection::onConnected(result);
}

void cSeedLoginSvConnection::onDisconnectedByPeer(s32 aMtNetError) {
    mpManager->onConnectionClosed(aMtNetError);
}

void cSeedLoginSvConnection::onSocketError(s32 aMtNetError) {
    mpManager->onConnectionClosed(aMtNetError);
}

void cSeedLoginSvConnection::onHandshakeDone(bool result) {
    this->cSeedServerConnection::onHandshakeDone(result);
}

u32 cSeedLoginSvConnection::getHandShakeSendCommandNo() {
    return 6;
}

u32 cSeedLoginSvConnection::getHandShakeRecvCommandNo() {
    return 6;
}

const MtDTI& cNetLoginServer::getDTI() const {
    return cNetLoginServer::DTI;
}

MtUI* cNetLoginServer::cCtrlFlow::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cNetLoginServer::cCtrlFlow::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mRno0", &mRno0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRno1", &mRno1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mError.mNo", &mError.mNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFTimer", &mFTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsCallback", &mIsCallback, 0u, 0u);
}

const MtDTI& cNetLoginServer::cCtrlFlow::getDTI() const {
    return cNetLoginServer::cCtrlFlow::DTI;
}

template MtTypedArray<CDataErrorMessage>::~MtTypedArray();

static auto ddon_emit_0x01a3eea0 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataCharacterListInfo&) -> int>(&nPacket::Read<CDataCharacterListInfo>);

static auto ddon_emit_0x01a3f460 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataGPCourseInfo&) -> int>(&nPacket::Read<CDataGPCourseInfo>);

static auto ddon_emit_0x01a3f630 __attribute__((used)) = static_cast<auto (*)(CPacket&, CDataLoginSetting&) -> int>(&nPacket::Read<CDataLoginSetting>);

template int nPacket::Read(CPacket&, MtTypedArray<CDataCharacterListInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPCourseInfo>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataGPCourseEffectParam>&);

template int nPacket::Read(CPacket&, MtTypedArray<CDataErrorMessage>&);

static auto ddon_emit_0x01a40000 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataCharacterInfo&) -> int>(&nPacket::Write<CDataCharacterInfo>);

static auto ddon_emit_0x01a405f0 __attribute__((used)) = static_cast<auto (*)(CPacket&, const CDataStatusInfo&) -> int>(&nPacket::Write<CDataStatusInfo>);

template <>
int nPacket::Write<CDataJobPlayPoint>(CPacket& packet, const MtTypedArray<CDataJobPlayPoint>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataJobPlayPoint& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <>
int nPacket::Write<CDataOrbPageStatus>(CPacket& packet, const MtTypedArray<CDataOrbPageStatus>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataOrbPageStatus& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

