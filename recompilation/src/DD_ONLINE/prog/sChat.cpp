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
#include "uGUIChat.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void sChat::setOutputText_utf8(MT_CTSTR msg, u32 size) {
    memcpy(static_cast<void*>(&mOutputText_utf8[0]), static_cast<const void*>(msg), (size <= 6143u) ? size : 6143u);
    mOutputText_utf8[(size <= 6143u) ? size : 6143u] = 0;
}

inline sChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sChat::MyDTI sChat::DTI("sChat", &::cSystem::DTI, 0x1E7E8ul, 0u, 0u);

sChat* sChat::mpInstance;

MtObject* sChat::MyDTI::newInstance() const {
    return new (16u) sChat;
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

bool sChat::checkChatOk() {
    return mIsChatEnable;
}

void sChat::setKeyboardSetting(MT_CTSTR pMsgDefault) {
    sKeyboardInterface::getInstance()->setKeyboardSetting(sKeyboardInterface::KEYBOARD_TYPE_JAPANESE, "", (pMsgDefault == nullptr) ? "" : pMsgDefault, 32);
}

void sChat::init() {
    mIsChatEnable = true;
    mShoutWaitTime = 0.0f;
}

void sChat::final() {
    if (mInputRno == INPUT_RNO_MOVE) {
        sKeyboardInterface::getInstance()->requestClose(true);
    }
    mInputRno = INPUT_RNO_IDLE;
    mIsChatEnable = false;
    mNoSendSecond = 10.0f;
    mSendMsgOld = "";
    mChatArea = CHAT_AREA_SAY;
    resetLog();
    clearTellChat();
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

bool sChat::sendMessage(MT_CTSTR message) {
    mOutputTextLength = 0;
    if (message == nullptr) { return false; }
    if (*message == '\0') { return false; }
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->mChatMacro.exec(message)) { return true; }
    const MtString& send_msg = static_cast<sGUIExt*>(sGUI::getInstance())->mChatMacro.mDstStrChatMacro;
    mOutputTextLength = send_msg.length();
    if (mOutputTextLength == 0) { return false; }
    if (mNoSendSecond < 1.0f) { return false; }
    const s32 chat_area = getChatArea();
    if (chat_area == CHAT_AREA_SHOUT || chat_area == CHAT_AREA_SAY) {
        if (chat_area == CHAT_AREA_SHOUT && mShoutWaitTime > 0.0f) {
            const MT_CTSTR msg_not_speak_a_while = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 245);
            sChat::getInstance()->addMessage(msg_not_speak_a_while, CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, false, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
            return false;
        }
        if (mNoSendSecond < 10.0f) {
            if (mSendMsgOld == send_msg) {
                sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 141), CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, false, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
                return false;
            }
        }
        mSendMsgOld = send_msg;
    } else {
        mSendMsgOld = "";
    }
    mNoSendSecond = 0.0f;
    sChat::getInstance()->setOutputText_utf8(send_msg, mOutputTextLength);
    switch (chat_area) {
    case CHAT_AREA_PARTY:
    case CHAT_AREA_PARTY_L:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionPlayerMemberNum(false) <= 1) {
            sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 9), CHAT_FILTER_GROUP_PARTY, sGame::getInstance()->getCharData()->getFirstName(), false, nullptr, nullptr, 0, 0, 1, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), sGame::getInstance()->getCharData()->getLastName(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanNickname(), nullptr, 0);
        } else {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->sendChatParty(getOutputText_utf8());
        }
        break;
    case CHAT_AREA_SHOUT:
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->sendChatLobby(getOutputText_utf8(), nChatMsgType::CHAT_MSG_TYPE_SHOUT);
        mShoutWaitTime = static_cast<f32>(mShoutIntervalTime);
        break;
    case CHAT_AREA_TELL:
        if (mTellCharacter.m_unCharacterID != 0) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->sendChatTell(mTellCharacter, getOutputText_utf8());
        }
        break;
    case CHAT_AREA_GROUP_00:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGroupChatMemberListRef().length() != 0) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->sendChatGroup(getOutputText_utf8());
        }
        break;
    case CHAT_AREA_CLAN:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
            sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 7), CHAT_FILTER_GROUP_CLAN, sGame::getInstance()->getCharData()->getFirstName(), false, nullptr, nullptr, 0, 0, 1, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), sGame::getInstance()->getCharData()->getLastName(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanNickname(), nullptr, 0);
        } else {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->sendChatClan(getOutputText_utf8());
        }
        break;
    case CHAT_AREA_ENTRYBOARD:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryBoardItem()) {
            sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 8), CHAT_FILTER_GROUP_ENTRYBOARD, sGame::getInstance()->getCharData()->getFirstName(), false, nullptr, nullptr, 0, 0, 1, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), sGame::getInstance()->getCharData()->getLastName(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanNickname(), nullptr, 0);
        } else {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->sendChatEntryBoard(getOutputText_utf8());
        }
        break;
    default:
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->sendChatLobby(getOutputText_utf8(), nChatMsgType::CHAT_MSG_TYPE_SAY);
        break;
    }
    return true;
}

void sChat::addMessage(const MT_CHAR* msg, s32 filterGroup, MT_CTSTR name, bool isUTF8, MT_CTSTR pAnalizerMsg0, MT_CTSTR pAnalizerMsg1, s32 pAnalizerNum0, s32 pAnalizerNum1, u32 msgAttr, u32 characterId, MT_CTSTR pLastName, MT_CTSTR pClanName, MT_CTSTR pAnalizerMsg2, s32 pAnalizerNum2) {
    stMsgQueue queue;
    clearMsgQueue(queue);
    u32 size = static_cast<u32>(strlen(msg));
    if (size > 255) {
        size = 255;
    }
    memcpy(queue.msg, msg, size);
    if (pAnalizerMsg0) {
        queue.mAnalyzerMsg[0] = pAnalizerMsg0;
    }
    if (pAnalizerMsg1) {
        queue.mAnalyzerMsg[1] = pAnalizerMsg1;
    }
    if (pAnalizerMsg2) {
        queue.mAnalyzerMsg[2] = pAnalizerMsg2;
    }
    queue.mAnalyzerNum[0] = pAnalizerNum0;
    queue.mAnalyzerNum[1] = pAnalizerNum1;
    queue.mAnalyzerNum[2] = pAnalizerNum2;
    queue.filterGroup = filterGroup;
    queue.attr = msgAttr;
    queue.characterId = characterId;
    if (name) {
        snprintf(queue.onlineID, sizeof(queue.onlineID), name);
        queue.mFirstName = name;
        queue.mLastName = pLastName;
        queue.mClanName = pClanName;
    } else if (filterGroup == CHAT_FILTER_GROUP_SERVER_SYSTEM) {
        queue.mFirstName = "SERVER INFO";
    } else if (filterGroup == CHAT_FILTER_GROUP_LOCAL_SYSTEM) {
        queue.mFirstName = "LOCAL INFO";
    }
    addMsgQueue(queue);
}

void sChat::sendFixedMessage(u32 fixedPhrase) {
    MT_CHAR sendStr[20];
    snprintf(sendStr, sizeof(sendStr), " %d", fixedPhrase);
    sendStr[0] = FIXED_MESSAGE_TAG;
    sendMessage(sendStr);
}

void sChat::sendPawnMessage(s32 pawnIndex, u32 msgNo) {
    MT_CHAR sendStr[20];
    snprintf(sendStr, sizeof(sendStr), " %d %u", pawnIndex, msgNo);
    sendStr[0] = 8;
    mOutputTextLength = strlen(sendStr);
    if (mOutputTextLength == 0) {
        return;
    }
    sChat::getInstance()->setOutputText_utf8(sendStr, mOutputTextLength);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->sendChatParty(getOutputText_utf8());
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

bool sChat::analyzeMessage(MT_CHAR* dstMsg, MT_CTSTR srcMsg, u32 size, s32 memberIndex, s32 type) {
    struct Local {
        static inline MT_CTSTR getFixedPhrase(u32 fixedPhrase) {
            if (sGUI::getInstance() != nullptr) {
                rGUIMessage* pMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgTmpMsg();
                if (pMsg != nullptr) {
                    const rGUIMessage::INDEX* pIndex = pMsg->getIndex(fixedPhrase);
                    if (pIndex != nullptr) {
                        return pMsg->getMessage(pIndex->index);
                    }
                }
            }
            return "";
        }
    };
    switch (*srcMsg) {
    case 7: {
        s32 fixedMsgNo = -1;
        srcMsg++;
        sscanf(srcMsg, "%d", &fixedMsgNo);
        if (fixedMsgNo >= 0 && fixedMsgNo <= 244) {
            snprintf(dstMsg, size, Local::getFixedPhrase(fixedMsgNo));
            bool is_request_voice = true;
            if (type != 4) {
                is_request_voice = sGame::getInstance()->isMySelfPartyMemberIndex(memberIndex);
            }
            if (is_request_voice) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestPresetChatVoice(static_cast<sGUIExt*>(sGUI::getInstance())->getTmpMessageVoiceId(fixedMsgNo), memberIndex);
            }
        } else {
            *dstMsg = '\0';
        }
        break;
    }
    case 8: {
        s32 pawnIndex = -1;
        u32 msgNo = -1;
        srcMsg++;
        sscanf(srcMsg, "%d %u", &pawnIndex, &msgNo);
        sAIPawnTalkMgr::getInstance()->receivePawnTalk(pawnIndex, msgNo);
        return true;
    }
    default:
        static_cast<sGUIExt*>(sGUI::getInstance())->replaceNGWord(nGUIExt::NG_WORD_CHAT, dstMsg, srcMsg, size);
        break;
    }
    return false;
}

void sChat::addMsgQueue(sChat::stMsgQueue& queue) {
    lock();
    if (static_cast<u32>(mQueueIndex) >= QUEUE_SIZE_MAX) {
        mQueueIndex = 0;
    }
    mQueueHead = mQueueIndex;
    removeMsgFilterGroup(mMsgArray[mQueueIndex]);
    queue.logId = mNextLogId;
    mNextLogId = (mNextLogId + 1) & 0x7fffffff;
    queue.mTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime();
    mMsgArray[mQueueIndex] = queue;
    mMsgArray[mQueueIndex].pFilterGroupNext = nullptr;
    mMsgArray[mQueueIndex].pFilterGroupPrev = nullptr;
    addMsgFilterGroup(mMsgArray[mQueueIndex]);
    mQueueIndex++;
    if (!(queue.attr & MSG_ATTR_ERROR)) {
        if (queue.filterGroup == CHAT_FILTER_GROUP_SAY) {
            if (sGame::getInstance()->isMySelfCharacterId(queue.characterId)) {
                sQuestManagerExt::getInstance()->checkSayMessage(queue.msg);
            }
        } else if (queue.filterGroup == CHAT_FILTER_GROUP_TELL) {
            if (!sGame::getInstance()->isMySelfCharacterId(queue.characterId)) {
                addTellCharacterHistory(queue.characterId, queue.mFirstName, queue.mLastName, queue.mClanName, false);
            }
        }
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->noticeChatLogAdd(queue.filterGroup) && !static_cast<sGUIExt*>(sGUI::getInstance())->isChatForbid()) {
        bool is_my_message = false;
        switch (queue.filterGroup) {
        case CHAT_FILTER_GROUP_SHOUT:
        case CHAT_FILTER_GROUP_SAY:
        case CHAT_FILTER_GROUP_PARTY:
        case CHAT_FILTER_GROUP_PARTY_L:
        case CHAT_FILTER_GROUP_CLAN:
        case CHAT_FILTER_GROUP_CLAN_NTC:
        case CHAT_FILTER_GROUP_GROUP_01:
        case CHAT_FILTER_GROUP_GROUP_02:
        case CHAT_FILTER_GROUP_GROUP_03:
        case CHAT_FILTER_GROUP_GROUP_04:
        case CHAT_FILTER_GROUP_GROUP_05:
        case CHAT_FILTER_GROUP_GROUP_06:
        case CHAT_FILTER_GROUP_GROUP_07:
        case CHAT_FILTER_GROUP_GROUP_08:
        case CHAT_FILTER_GROUP_ENTRYBOARD:
            if (queue.characterId) {
                is_my_message = sGame::getInstance()->isMySelfCharacterId(queue.characterId);
            }
            break;
        case CHAT_FILTER_GROUP_TELL:
            if (queue.attr & MSG_ATTR_MY_TELL) {
                is_my_message = true;
            }
            break;
        default:
            break;
        }
        if (!is_my_message) {
            u32 uSEId = static_cast<sGUIExt*>(sGUI::getInstance())->getChatSEIdFromCFG(queue.filterGroup);
            if (uSEId) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, uSEId);
            }
        }
    }
    setChatView();
    unlock();
}

__attribute__((weak)) void sChat::addTellCharacterHistory(u32 characterId, MT_CTSTR firstName, MT_CTSTR lastName, MT_CTSTR clanName, bool isLock) {
    DDON_STUB("sChat::addTellCharacterHistory")
    /* stub */
}

u32 sChat::getMsgQueue(sChat::stMsgQueue* * queueArray, u32 filterBit, s32 msgNum, s32 msgStart) {
    if (msgStart > sizeof(mMsgArray) / sizeof(mMsgArray[0]) - 1) {
        msgStart = sizeof(mMsgArray) / sizeof(mMsgArray[0]) - 1;
    }
    if (msgNum > sizeof(mMsgArray) / sizeof(mMsgArray[0])) {
        msgNum = sizeof(mMsgArray) / sizeof(mMsgArray[0]);
    }
    s32 index = mQueueHead;
    s32 retNum = 0;
    for (u32 i = 0; i < sizeof(mMsgArray) / sizeof(mMsgArray[0]); i++) {
        stMsgQueue* pMsg = &mMsgArray[index];
        if (pMsg->filterGroup == CHAT_FILTER_GROUP_NONE) {
            break;
        }
        if (checkFilter(pMsg->filterGroup, filterBit)) {
            if (msgStart > 0) {
                msgStart--;
            } else {
                queueArray[retNum] = pMsg;
                retNum++;
                if (retNum >= msgNum) {
                    break;
                }
            }
        }
        index--;
        if (index < 0) {
            index = sizeof(mMsgArray) / sizeof(mMsgArray[0]) - 1;
        }
    }
    for (s32 i = retNum; i < msgNum; i++) {
        queueArray[i] = nullptr;
    }
    return retNum;
}

bool sChat::checkFilter(s32 filterGroup, s32 filterBit) {
    return ((static_cast<unsigned int>(filterBit) >> (static_cast<unsigned int>(filterGroup) & 31)) & 1u) != 0;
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

bool sChat::setLastTellCharacterHistory(bool isLock) {
    if (isLock) {
        lock();
    }
    bool is_change_tell_character = false;
    if (mTellCharacterHistoryNum > 0) {
        const CCommunityCharacterBaseInfo* const last_tell_character = mTellCharacterHistory[0];
        if (last_tell_character != nullptr) {
            const u32 character_id = last_tell_character->m_unCharacterID;
            if (character_id != mTellCharacter.m_unCharacterID) {
                mTellCharacter.m_unCharacterID = character_id;
                mTellCharacter.m_CharacterName.m_wstrFirstName = last_tell_character->m_CharacterName.m_wstrFirstName;
                mTellCharacter.m_CharacterName.m_wstrLastName = last_tell_character->m_CharacterName.m_wstrLastName;
                mTellCharacter.m_wstrClanName = last_tell_character->m_wstrClanName;
                mTellCharacterHistoryIndex = 0;
                is_change_tell_character = true;
            }
        }
    }
    if (isLock) {
        unlock();
    }
    return is_change_tell_character;
}

void sChat::makeTellCharacterName(MtString& rStr, nGUIExt::NAME_TYPE type) {
    cGUIUtility::makeCharName(rStr, type, mTellCharacter.m_CharacterName.m_wstrFirstName.ptr(), mTellCharacter.m_CharacterName.m_wstrLastName.ptr(), mTellCharacter.m_wstrClanName.ptr());
}

bool sChat::setNextTellCharacterHistory(bool isLock) {
    if (isLock) {
        lock();
    }
    bool is_change_tell_character = false;
    const s32 history_num = mTellCharacterHistoryNum;
    if (history_num > 0) {
        const s32 history_index = (mTellCharacterHistoryIndex + 1) % history_num;
        mTellCharacterHistoryIndex = history_index;
        const CCommunityCharacterBaseInfo* const tell_character = mTellCharacterHistory[history_index];
        if (tell_character != nullptr) {
            const u32 character_id = tell_character->m_unCharacterID;
            if (character_id != mTellCharacter.m_unCharacterID) {
                mTellCharacter.m_unCharacterID = character_id;
                mTellCharacter.m_CharacterName.m_wstrFirstName = tell_character->m_CharacterName.m_wstrFirstName;
                mTellCharacter.m_CharacterName.m_wstrLastName = tell_character->m_CharacterName.m_wstrLastName;
                mTellCharacter.m_wstrClanName = tell_character->m_wstrClanName;
                is_change_tell_character = true;
            }
        }
    }
    if (isLock) {
        unlock();
    }
    return is_change_tell_character;
}

u32 sChat::getTellCharacterId() {
    return mTellCharacter.m_unCharacterID;
}

const MtDTI& sChat::getDTI() const {
    return sChat::DTI;
}

