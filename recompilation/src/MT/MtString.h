#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class CDataCharacterListElement;
class CDataClanHistoryElement;
class CDataClanScoutEntryInviteInfo;
class CDataClanSearchResult;
class MtAllocator;
class MtDataWriter;
class cAISvUserProcess;
class cAIUserProcessContainer;
class cGUIExtNetMgr;
class cGUIUtility;
class cMenuLostPawnRevive;
class cMenuSubMenu;
class cNetGameServer;
class cScenario;
namespace nCaplink { class ChatGroupMemberLeaveReqCtx; }
namespace nCaplink { class ChatGroupRemoveReqCtx; }
namespace nCaplink { class ChatGroupResignReqCtx; }
namespace nCaplink { class ChatLastIdReqCtx; }
namespace nCaplink { class ChatReadReqCtx; }
namespace nCaplink { class ContentAchievementGetReqCtx; }
namespace nCaplink { class ContentAchievementListGetReqCtx; }
namespace nCaplink { class ContentAchievementRelationGetReqCtx; }
namespace nCaplink { class ContentInviteTotalGetReqCtx; }
namespace nCaplink { class ContextListener; }
namespace nCaplink { class FriendAttributeReqCtx; }
namespace nCaplink { class FriendEntryCancelReqCtx; }
namespace nCaplink { class FriendEntryReplyReqCtx; }
namespace nCaplink { class FriendReleaseReqCtx; }
namespace nCaplink { class UserIgnoreRemoveReqCtx; }
namespace nCaplink { class UserProfileGetReqCtx; }
namespace nUserSession { class CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC; }
namespace nUserSession { class CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC; }
namespace nUserSession { class CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC; }
namespace nUserSession { class CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC; }
namespace nUserSession { class CPacket_S2C_LOBBY_CHAT_MSG_NOTICE; }
namespace nUserSession { class CPacket_S2C_MAIL_SEND_NTC; }
namespace nUserSession { class CPacket_S2C_SEND_TELL_MSG_NOTICE; }
namespace nUserSession { class CPacket_S2C_SYSTEM_MAIL_SEND_NTC; }
class rItemList;
class sAI;
class sBrowser;
class sCaplinkManager;
class sMain;
class sResource;
class sSavedataExt;
class sSceneExt;
class uGUIAnnounce;
class uGUIBase;
class uGUICaplinkChat;
class uGUICaplinkFriendList;
class uGUICaplinkProfile;
class uGUICaplinkTalk;
class uGUICaplinkTopMenu;
class uGUICaplinkTrophyReceive;
class uGUICaplinkTrophyTop;
class uGUIGameMenu;
class uGUIGaugeNpc;
class uGUIKeyConfig;
class uGUINewspaper;
class uGUIPlace;
class uGUIPresetEquip;
class uGUIShopTitle;
class uGUISkill;
namespace via { namespace module { namespace http_patch { class ClientManager; } } }

// Declarations
class MtString;
template <int _size> class MtStringEx;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using MT_STR = MT_CHAR*;
using s32 = int;
using u32 = unsigned int;
using u8 = unsigned char;

// Functions the classes below befriend, declared first
namespace nDDOIO { void writeData(MtDataWriter& w, const MtString& data); }

class MtString
{
    friend class CDataCharacterListElement;
    friend class CDataClanHistoryElement;
    friend class CDataClanScoutEntryInviteInfo;
    friend class CDataClanSearchResult;
    friend class cAISvUserProcess;
    friend class cAIUserProcessContainer;
    friend class cGUIExtNetMgr;
    friend class cGUIUtility;
    friend class cMenuLostPawnRevive;
    friend class cMenuSubMenu;
    friend class cNetGameServer;
    friend class cScenario;
    friend class nCaplink::ChatGroupMemberLeaveReqCtx;
    friend class nCaplink::ChatGroupRemoveReqCtx;
    friend class nCaplink::ChatGroupResignReqCtx;
    friend class nCaplink::ChatLastIdReqCtx;
    friend class nCaplink::ChatReadReqCtx;
    friend class nCaplink::ContentAchievementGetReqCtx;
    friend class nCaplink::ContentAchievementListGetReqCtx;
    friend class nCaplink::ContentAchievementRelationGetReqCtx;
    friend class nCaplink::ContentInviteTotalGetReqCtx;
    friend class nCaplink::ContextListener;
    friend class nCaplink::FriendAttributeReqCtx;
    friend class nCaplink::FriendEntryCancelReqCtx;
    friend class nCaplink::FriendEntryReplyReqCtx;
    friend class nCaplink::FriendReleaseReqCtx;
    friend class nCaplink::UserIgnoreRemoveReqCtx;
    friend class nCaplink::UserProfileGetReqCtx;
    friend void nDDOIO::writeData(MtDataWriter& w, const MtString& data);
    friend class nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC;
    friend class nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC;
    friend class nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC;
    friend class nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC;
    friend class nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE;
    friend class nUserSession::CPacket_S2C_MAIL_SEND_NTC;
    friend class nUserSession::CPacket_S2C_SEND_TELL_MSG_NOTICE;
    friend class nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC;
    friend class rItemList;
    friend class sAI;
    friend class sBrowser;
    friend class sMain;
    friend class sResource;
    friend class sSavedataExt;
    friend class sSceneExt;
    friend class uGUIAnnounce;
    friend class uGUIBase;
    friend class uGUIGaugeNpc;
    friend class uGUINewspaper;
    friend class uGUIPresetEquip;
    friend class uGUISkill;
    friend class via::module::http_patch::ClientManager;
public:
    struct STRING;
public:
    struct STRING
    {
    public:
        s32 ref;  // offset: 0x0
        u32 length;  // offset: 0x4
        u8 str[1];  // offset: 0x8
    };
public:
    static void setAllocator(MtAllocator* pa);
    static MtAllocator* getAllocator();
    static u32 length(MT_CTSTR s);
    static void copy(MT_STR a, MT_CTSTR b);
    static void copy(MT_STR a, MT_CTSTR b, const u32 max);
    static void concatenate(MT_STR a, MT_CTSTR b, const u32 max);
    static s32 compare(MT_CTSTR a, MT_CTSTR b);
    static s32 compare(MT_CTSTR a, MT_CTSTR b, u32 n);
    static s32 icompare(MT_CTSTR a, MT_CTSTR b);
    static s32 icompare(MT_CTSTR, MT_CTSTR, u32);
    static MT_CTSTR strstr(MT_CTSTR from, MT_CTSTR key);
    static MT_CTSTR stristr(MT_CTSTR from, MT_CTSTR key);
    MtString();
    MtString(MT_CTSTR str);
    MtString(const MtString& str);
    ~MtString();
    u32 length() const;
    MT_CTSTR ptr() const;
    const MtString& copy(MT_CTSTR str);
    const MtString& copy(const MtString& str);
    s32 compare(MT_CTSTR str) const;
    s32 compare(const MtString& str) const;
    s32 icompare(const MtString& str) const;
    void concat(MT_CHAR c);
    void concat(MT_CTSTR str);
    void concat(const MtString& str);
    const MtString& format(MT_CTSTR format, ...);
    operator const char *() const;
    const MtString& operator=(MT_CTSTR str);
    const MtString& operator=(const MtString& str);
    void operator+=(MT_CHAR c);
    void operator+=(MT_CTSTR str);
    void operator+=(const MtString& str);
    MtString operator+(MT_CTSTR str);
    MtString operator+(const MtString& str);
    bool operator==(MT_CTSTR str) const;
    bool operator==(const MtString& str) const;
    bool operator!=(MT_CTSTR str) const;
    bool operator!=(const MtString& str) const;
    bool operator<(MT_CTSTR) const;
    bool operator<(const MtString& str) const;
    bool operator>(MT_CTSTR) const;
    bool operator>(const MtString& str) const;
    bool operator<=(MT_CTSTR) const;
    bool operator<=(const MtString&) const;
    bool operator>=(MT_CTSTR) const;
    bool operator>=(const MtString&) const;
protected:
    void create(MT_CTSTR str);
    void release();
    s32 compare(STRING* a, STRING* b) const;
    STRING* concat(STRING* a, STRING* b);
public:
    template <int _s1> MtString(const MtStringEx<_s1>& str);
protected:
    STRING* value;  // offset: 0x0
private:
    static MtAllocator* mpAllocator;
};

template <int _size>
class MtStringEx
{
    friend class sCaplinkManager;
    friend class uGUIAnnounce;
    friend class uGUIBase;
    friend class uGUICaplinkChat;
    friend class uGUICaplinkFriendList;
    friend class uGUICaplinkProfile;
    friend class uGUICaplinkTalk;
    friend class uGUICaplinkTopMenu;
    friend class uGUICaplinkTrophyReceive;
    friend class uGUICaplinkTrophyTop;
    friend class uGUIGameMenu;
    friend class uGUIGaugeNpc;
    friend class uGUIKeyConfig;
    friend class uGUIPlace;
    friend class uGUIShopTitle;
    friend class uGUISkill;
    friend class via::module::http_patch::ClientManager;
public:
    MtStringEx();
    MtStringEx(MT_CTSTR str);
    MtStringEx(const MtString& str);
    u32 length() const;
    MT_CTSTR ptr() const;
    MT_CTSTR copy(MT_CTSTR str);
    void concat(MT_CTSTR str);
    s32 compare(MT_CTSTR str) const;
    MT_CTSTR format(MT_CTSTR format, ...);
    operator const char *() const;
    MT_CTSTR operator=(MT_CTSTR str);
    MT_CTSTR operator=(const MtString& str);
    void operator+=(MT_CTSTR str);
    void operator+=(MtString str);
    bool operator==(MT_CTSTR str) const;
    void concat(MT_CHAR c);
    void operator+=(MT_CHAR c);
protected:
    u32 mLength;  // offset: 0x0
    char mStr[_size];  // offset: 0x4
};

inline MtString::MtString() {
    this->value = nullptr;
}

inline MT_CTSTR MtString::ptr() const {
    return (this->value == nullptr) ? "" : reinterpret_cast<MT_CTSTR>(this->value->str);
}

// Included after the classes: the generic bodies below need these complete.
#include "MtAllocator.h"

template <int _size>
inline MtStringEx<_size>::MtStringEx() {
    this->mStr[0] = 0;
    this->mLength = 0;
}

#include <sce_atomic.h>
#include <string.h>
inline MtString::MtString(MT_CTSTR str) {
    create(str);
}

inline MtString::MtString(const MtString& str) {
    value = str.value;
    if (value != nullptr) {
        sceAtomicIncrement32(&value->ref);
    }
}

inline void MtString::create(MT_CTSTR str) {
    if (str != nullptr) {
        u32 length = static_cast<u32>(strlen(str));
        if (length != 0u) {
            value = static_cast<STRING*>(mpAllocator->memAlloc(sizeof(STRING) + length, 16u));
            value->ref = 1;
            value->length = length;
            strcpy(reinterpret_cast<char*>(value->str), str);
        } else {
            value = nullptr;
        }
    } else {
        value = nullptr;
    }
}

inline u32 MtString::length() const {
    return (value == nullptr) ? 0u : value->length;
}

inline MtString::operator const char *() const {
    return ptr();
}

inline const MtString& MtString::operator=(MT_CTSTR str) {
    if (ptr() != str) {
        release();
        create(str);
    }
    return *this;
}

inline void MtString::release() {
    if (value != nullptr) {
        if (sceAtomicDecrement32(&value->ref) == 1) {
            mpAllocator->memFree(value);
        }
        value = nullptr;
    }
}

inline const MtString& MtString::operator=(const MtString& str) {
    if (value != str.value) {
        release();
        value = str.value;
        if (value != nullptr) {
            sceAtomicIncrement32(&value->ref);
        }
    }
    return *this;
}

__attribute__((used)) inline MtString::~MtString() {
    release();
}
