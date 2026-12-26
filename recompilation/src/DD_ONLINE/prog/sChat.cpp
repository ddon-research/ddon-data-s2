// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sChat.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtTime.h"
#include "cCharacterData.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cSystem.h"
#include "nCharacterData.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "sAIPawnTalkMgr.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sChat::getDTI() const {
    return sChat::DTI;
}

void* sChat::operator new(size_t sz, u32 align) {
    return sChat::getAllocator()->memAlloc(sz, align, sChat::DTI.getID());
}

sChat::sChat() {
    sChat::mpInstance = this;
    resetLog();
    clearTellChat();
    mInputRno = INPUT_RNO_IDLE;
    mChatArea = CHAT_AREA_SAY;
    mIsChatEnable = false;
    mTimer = 0.0f;
    mDispWaitTimer = 30.0f;
    mSpeakerDispType = DISP_TYPE_NAME;
    mNextLogId = 0;
    mNoSendSecond = 10.0f;
    mSendMsgOld = "";
    setShoutIntervalTime(10);
}

sChat::~sChat() {
}

MtUI* sChat::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sChat::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mChatArea", &mChatArea, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpeakerDispType", &mSpeakerDispType, 0u, 0u);
}

void sChat::move() {
    f32 t0 = sMain::getInstance()->mDeltaTime;
    f32 t1 = sMain::getInstance()->mFps;
    mNoSendSecond = mNoSendSecond + (t0 / t1);
    f32 shout_wait_time = mShoutWaitTime;
    if (shout_wait_time > 0.0f) {
        mShoutWaitTime = !((shout_wait_time - (t0 / t1)) > 0.0f) ? 0.0f : (shout_wait_time - (t0 / t1));
    }
}

void sChat::reset() {
}

void sChat::init() {
    mIsChatEnable = true;
    mShoutWaitTime = 0.0f;
}

__attribute__((weak)) void sChat::final() {
    DDON_STUB("sChat::final")
    /* stub */
}

void sChat::clearMsgQueue(sChat::stMsgQueue& MsgQue) {
    MsgQue.logId = 0;
    MsgQue.characterId = 0;
    MsgQue.filterGroup = CHAT_FILTER_GROUP_NONE;
    MsgQue.attr = 0;
    MsgQue.mFirstName = "";
    MsgQue.mLastName = "";
    MsgQue.mClanName = "";
    memset(MsgQue.onlineID, 0, sizeof(MsgQue.onlineID));
    memset(MsgQue.msg, 0, sizeof(MsgQue.msg));
    for (u32 i = 0; i < 3; i++) {
        MsgQue.mAnalyzerMsg[i] = "";
        MsgQue.mAnalyzerNum[i] = 0;
    }
    MsgQue.pFilterGroupPrev = nullptr;
    MsgQue.pFilterGroupNext = nullptr;
}

bool sChat::checkChatOk() {
    return mIsChatEnable;
}

void sChat::setKeyboardSetting(MT_CTSTR pMsgDefault) {
    sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_JAPANESE, "", (pMsgDefault == nullptr) ? "" : pMsgDefault, 32);
}

inline void sChat::setOutputText_utf8(MT_CTSTR msg, u32 size) {
    memcpy(static_cast<void*>(&mOutputText_utf8[0]), static_cast<const void*>(msg), (size <= 6143u) ? size : 6143u);
    mOutputText_utf8[(size <= 6143u) ? size : 6143u] = 0;
}

__attribute__((weak)) bool sChat::sendMessage(MT_CTSTR message) {
    DDON_STUB("sChat::sendMessage")
    return {};
}

void sChat::sendFixedMessage(u32 fixedPhrase) {
    MT_CHAR sendStr[20];
    snprintf(sendStr, sizeof(sendStr), " %d", fixedPhrase);
    sendStr[0] = FIXED_MESSAGE_TAG;
    sendMessage(sendStr);
}

__attribute__((weak)) void sChat::sendPawnMessage(s32 pawnIndex, u32 msgNo) {
    DDON_STUB("sChat::sendPawnMessage")
    /* stub */
}

bool sChat::sendClanNtcMessage(MT_CTSTR message) {
    if (sGame::getInstance()->mCharData.isClanNtc()) {
        bool t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan();
        if (message != nullptr) {
            if (!!t0) {
                if ((*message) != '\0') {
                    size_t t1 = strlen(message);
                    mOutputTextLength = static_cast<unsigned int>(t1);
                    if (mOutputTextLength != 0) {
                        sChat* t2 = sChat::getInstance();
                        memcpy(static_cast<void*>(&t2->mOutputText_utf8[0]), static_cast<const void*>(message), (static_cast<unsigned int>(t1) <= 6143) ? static_cast<unsigned int>(t1) : 6143u);
                        t2->mOutputText_utf8[(static_cast<unsigned int>(t1) <= 6143) ? static_cast<unsigned int>(t1) : 6143u] = 0;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->sendChatClanNtc(&mOutputText_utf8[0]);
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) bool sChat::analyzeMessage(MT_CHAR* dstMsg, MT_CTSTR srcMsg, u32 size, s32 memberIndex, s32 type) {
    DDON_STUB("sChat::analyzeMessage")
    return {};
}

__attribute__((weak)) void sChat::addMessage(const MT_CHAR* msg, s32 filterGroup, MT_CTSTR name, bool isUTF8, MT_CTSTR pAnalizerMsg0, MT_CTSTR pAnalizerMsg1, s32 pAnalizerNum0, s32 pAnalizerNum1, u32 msgAttr, u32 characterId, MT_CTSTR pLastName, MT_CTSTR pClanName, MT_CTSTR pAnalizerMsg2, s32 pAnalizerNum2) {
    DDON_STUB("sChat::addMessage")
    /* stub */
}

__attribute__((weak)) void sChat::addMsgQueue(sChat::stMsgQueue& queue) {
    DDON_STUB("sChat::addMsgQueue")
    /* stub */
}

u32 sChat::getMsgQueue(sChat::stMsgQueue* * queueArray, u32 filterBit, s32 msgNum, s32 msgStart) {
    // Approximate from the ELF
    unsigned int v0_2 = (static_cast<unsigned int>(msgStart) <= 299) ? static_cast<unsigned int>(msgStart) : 299u;
    s32 index = mQueueHead;
    int i0_4 = 0;
    unsigned int i0_5 = 0;
    unsigned int v1_1;
    unsigned int v1_2;
    s32 i;
    for (;;) {
        if (mMsgArray[index].filterGroup == 23) {
            i = i0_4;
            break;
        } else {
            if (((filterBit >> (mMsgArray[index].filterGroup & 31)) & 1u) == 0) {
                v1_1 = v0_2;
                v1_2 = i0_4;
            } else {
                if (static_cast<int>(v0_2) > 0) {
                    v1_1 = v0_2 - 1u;
                    v1_2 = i0_4;
                } else {
                    queueArray[i0_4] = &mMsgArray[index];
                    if ((i0_4 + 1) >= static_cast<int>((static_cast<unsigned int>(msgNum) <= 300) ? static_cast<unsigned int>(msgNum) : 300u)) {
                        i = i0_4 + 1;
                        break;
                    } else {
                        v1_1 = v0_2;
                        v1_2 = i0_4 + 1;
                    }
                }
            }
        }
        if ((i0_5 + 1u) <= 299u) {
            v0_2 = v1_1;
            index = (index <= 0) ? 299u : static_cast<unsigned int>(index - 1);
            i0_4 = v1_2;
            i0_5 += 1u;
        } else {
            i = v1_2;
            break;
        }
    }
    if (i < static_cast<int>((static_cast<unsigned int>(msgNum) <= 300) ? static_cast<unsigned int>(msgNum) : 300u)) {
        memset(static_cast<void*>(&queueArray[i]), 0, static_cast<size_t>((static_cast<unsigned long>((0xFFFFFFFEu - i) - ((static_cast<unsigned int>(~msgNum) <= 0xFFFFFED3u) ? 0xFFFFFED3u : static_cast<unsigned int>(~msgNum))) * 8) + 8ul));
    }
    return static_cast<u32>(i);
}

bool sChat::checkFilter(s32 filterGroup, s32 filterBit) {
    return ((static_cast<unsigned int>(filterBit) >> (static_cast<unsigned int>(filterGroup) & 31)) & 1u) != 0;
}

void sChat::clearTellChat() {
    mTellCharacter.m_unCharacterID = 0;
    if (mTellCharacter.m_CharacterName.m_wstrFirstName.value != nullptr) {
        if ("" != mTellCharacter.m_CharacterName.m_wstrFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mTellCharacter.m_CharacterName.m_wstrFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mTellCharacter.m_CharacterName.m_wstrFirstName.value));
            }
            mTellCharacter.m_CharacterName.m_wstrFirstName.value = nullptr;
        }
    }
    if (mTellCharacter.m_CharacterName.m_wstrLastName.value != nullptr) {
        if ("" != mTellCharacter.m_CharacterName.m_wstrLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mTellCharacter.m_CharacterName.m_wstrLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mTellCharacter.m_CharacterName.m_wstrLastName.value));
            }
            mTellCharacter.m_CharacterName.m_wstrLastName.value = nullptr;
        }
    }
    if (mTellCharacter.m_wstrClanName.value != nullptr) {
        if ("" != mTellCharacter.m_wstrClanName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mTellCharacter.m_wstrClanName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mTellCharacter.m_wstrClanName.value));
            }
            mTellCharacter.m_wstrClanName.value = nullptr;
        }
    }
    clearTellCharacterHistory();
}

void sChat::setTellChat(u32 characterId, MT_CTSTR firstName, MT_CTSTR lastName, MT_CTSTR clanName) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    addTellCharacterHistory(characterId, firstName, lastName, clanName, false);
    setLastTellCharacterHistory(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->setupChatTell();
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

u32 sChat::getTellCharacterId() {
    return mTellCharacter.m_unCharacterID;
}

void sChat::makeTellCharacterName(MtString& rStr, nGUIExt::NAME_TYPE type) {
    cGUIUtility::makeCharName(rStr, type, mTellCharacter.m_CharacterName.m_wstrFirstName.ptr(), mTellCharacter.m_CharacterName.m_wstrLastName.ptr(), mTellCharacter.m_wstrClanName.ptr());
}

void sChat::clearTellCharacterHistory() {
    for (s32 i = 0; i < 8; i++) {
        CCommunityCharacterBaseInfo& tell_character = mTellCharacterPool[i];
        tell_character.m_unCharacterID = 0;
        tell_character.m_CharacterName.m_wstrFirstName = nullptr;
        tell_character.m_CharacterName.m_wstrLastName = nullptr;
        tell_character.m_wstrClanName = nullptr;
        mTellCharacterEmptyList[i] = &tell_character;
        mTellCharacterHistory[i] = nullptr;
    }
    mTellCharacterHistoryNum = 0;
    mTellCharacterHistoryIndex = -1;
}

__attribute__((weak)) void sChat::addTellCharacterHistory(u32 characterId, MT_CTSTR firstName, MT_CTSTR lastName, MT_CTSTR clanName, bool isLock) {
    DDON_STUB("sChat::addTellCharacterHistory")
    /* stub */
}

__attribute__((weak)) bool sChat::setLastTellCharacterHistory(bool isLock) {
    DDON_STUB("sChat::setLastTellCharacterHistory")
    return {};
}

__attribute__((weak)) bool sChat::setNextTellCharacterHistory(bool isLock) {
    DDON_STUB("sChat::setNextTellCharacterHistory")
    return {};
}

inline sChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sChat::MyDTI sChat::DTI("sChat", &::cSystem::DTI, 0x1E7E8ul, 0u, 0u);

sChat* sChat::mpInstance;

MtObject* sChat::MyDTI::newInstance() const {
    return new (16u) sChat;
}

