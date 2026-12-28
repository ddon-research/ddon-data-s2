#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class CDataCharacterListElement;
class CDataClanHistoryElement;
class CDataClanScoutEntryInviteInfo;
class CDataClanScoutEntryParam;
class CDataClanSearchResult;
class CDataCommunityCharacterBaseInfo;
class CDataCycleContentsRankingRecord;
class HttpClient;
class MtAllocator;
class MtMap;
class cAIConditionTree;
class cAISvUserProcess;
class cAIUserProcessContainer;
class cAIUserProcessReference;
class cArea;
class cGUIExtNetMgr;
class cGUIUtility;
class cHttpClient;
class cItemParam;
class cMenuApplyClan;
class cMenuApplyFriend;
class cMenuApproveClan;
class cMenuApproveFriend;
class cMenuApproveInvitedClan;
class cMenuCancelFriend;
class cMenuClanApproveDirectInvite;
class cMenuClanChangeMaster;
class cMenuClanDirectInvite;
class cMenuClanExpelMember;
class cMenuClanSetMemberRank;
class cMenuEditCommentEntryBoardItem;
class cMenuEditFavoritePawn;
class cMenuEntryBoardInvite;
class cMenuEntryBoardItem;
class cMenuFavoriteFriend;
class cMenuInviteClan;
class cMenuInviteGroupChat;
class cMenuJoinEntryBoardItem;
class cMenuKickGroupChat;
class cMenuLeaveEntryBoardItem;
class cMenuLostPawnRevive;
class cMenuQuickMatch;
class cMenuRemoveFriend;
class cMenuSubMenu;
class cNetGameServer;
class cScenario;
class cTalkStateAppraise;
class cTalkStateAreaMaster;
class cTalkStateClanBaseRelease;
class cTalkStateCreateMyPawn;
class cTalkStateEndQuest;
class cTalkStateGrandMission;
class cTalkStateInn;
class cTalkStateJobMaster;
class cTalkStatePartnerPawn;
class cTalkStatePawnExpeditionReward;
class cTalkStatePawnExpeditionSally;
class cTalkStatePawnQuest;
class cTalkStatePawnRevive;
class cTalkStateRecoverWeak;
class cTalkStateSpecial;
class cWepCateResTbl;
class cZoneContents;
class cpCharacterEdit;
namespace nCaplink { class ChatGroupListGetReqCtx; }
namespace nCaplink { class ChatGroupMemberLeaveReqCtx; }
namespace nCaplink { class ChatGroupMemberListGetReqCtx; }
namespace nCaplink { class ChatGroupRemoveReqCtx; }
namespace nCaplink { class ChatGroupResignReqCtx; }
namespace nCaplink { class ChatLastIdReqCtx; }
namespace nCaplink { class ChatListGetReqCtx; }
namespace nCaplink { class ChatReadReqCtx; }
namespace nCaplink { class ChatSendAns; }
namespace nCaplink { class ContentAchievementGetReqCtx; }
namespace nCaplink { class ContentAchievementListGetReqCtx; }
namespace nCaplink { class ContentAchievementRelationGetReqCtx; }
namespace nCaplink { class ContentInviteListGetReqCtx; }
namespace nCaplink { class ContentInviteTotalGetReqCtx; }
namespace nCaplink { class ContextListener; }
namespace nCaplink { class FriendAttributeReqCtx; }
namespace nCaplink { class FriendEntryCancelReqCtx; }
namespace nCaplink { class FriendEntryRecvListGetReqCtx; }
namespace nCaplink { class FriendEntryReplyReqCtx; }
namespace nCaplink { class FriendListGetReqCtx; }
namespace nCaplink { class FriendReleaseReqCtx; }
namespace nCaplink { class FriendTagContentListGetReqCtx; }
namespace nCaplink { class FriendTagFreeListGetReqCtx; }
namespace nCaplink { class HttpRequestContext; }
namespace nCaplink { class LoginAns; }
namespace nCaplink { class LoginCogKeyAns; }
namespace nCaplink { class Object; }
namespace nCaplink { class ReauthAns; }
namespace nCaplink { class TagListGetReqCtx; }
namespace nCaplink { class UserIgnoreRemoveReqCtx; }
namespace nCaplink { class UserProfileContentListGetReqCtx; }
namespace nCaplink { class UserProfileGetReqCtx; }
namespace nCaplink { class UserSearchReqCtx; }
namespace nQuest { class cOrderCondition; }
namespace nUserSession { class CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC; }
namespace nUserSession { class CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC; }
namespace nUserSession { class CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC; }
namespace nUserSession { class CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC; }
namespace nUserSession { class CPacket_S2C_LOBBY_CHAT_MSG_NOTICE; }
namespace nUserSession { class CPacket_S2C_MAIL_SEND_NTC; }
namespace nUserSession { class CPacket_S2C_SEND_TELL_MSG_NOTICE; }
namespace nUserSession { class CPacket_S2C_SYSTEM_MAIL_SEND_NTC; }
class rAIDynamicLayout;
class rItemList;
class rMovieOnDisk;
class rStageCustomParts;
class rStageCustomPartsEx;
class sAI;
class sBrowser;
class sCaplinkManager;
class sChat;
class sCraftManager;
class sEventManager;
class sGUIExt;
class sMain;
class sNetworkExt;
class sResource;
class sSavedataExt;
class sSceneExt;
class uControlNpc;
class uEnemy;
class uGUIAchievement;
class uGUIAnnounce;
class uGUIBase;
class uGUIBazaarItemSearch;
class uGUIBoxGachaInfo;
class uGUICaplinkChat;
class uGUICaplinkFriendList;
class uGUICaplinkMenuBase;
class uGUICaplinkProfile;
class uGUICaplinkTalk;
class uGUICaplinkTopMenu;
class uGUICaplinkTrophyReceive;
class uGUICaplinkTrophyTop;
class uGUICharacter;
class uGUICharacterEdit;
class uGUIGachaAnnounce;
class uGUIGameMenu;
class uGUIGaugeNpc;
class uGUIJobOrbTree;
class uGUIKeyConfig;
class uGUINewspaper;
class uGUINpcWindow;
class uGUIPawnExpedition;
class uGUIPlace;
class uGUIPointer;
class uGUIPopRmcQuestInfo;
class uGUIPopTopSel;
class uGUIPresetEquip;
class uGUIQuestHistory;
class uGUIQueueAnnounceLvUp;
class uGUIQueueAnnouncePawn;
class uGUIRetry;
class uGUIShopTitle;
class uGUISkill;
class uMaterialControl;
namespace via { namespace module { namespace http_patch { class ClientManager; } } }
namespace via { namespace module { namespace http_patch { class FileListener; } } }

// Declarations
class MtString;
template <int _size> class MtStringEx;

// Type aliases from DWARF
using CClanScoutEntryParam = CDataClanScoutEntryParam;
using CCommunityCharacterBaseInfo = CDataCommunityCharacterBaseInfo;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using MT_STR = MT_CHAR*;
using s32 = int;
using u32 = unsigned int;
using u8 = unsigned char;

// Functions the classes below befriend, declared first
namespace nNet { void clearBaseInfo(CCommunityCharacterBaseInfo& info); }
namespace nNet { void resetClanScoutEntryParam(CClanScoutEntryParam& param); }

class MtString
{
    friend class CDataCharacterListElement;
    friend class CDataClanHistoryElement;
    friend class CDataClanScoutEntryInviteInfo;
    friend class CDataClanSearchResult;
    friend class CDataCommunityCharacterBaseInfo;
    friend class CDataCycleContentsRankingRecord;
    friend class HttpClient;
    friend class MtMap;
    friend class cAIConditionTree;
    friend class cAISvUserProcess;
    friend class cAIUserProcessContainer;
    friend class cAIUserProcessReference;
    friend class cArea;
    friend class cGUIExtNetMgr;
    friend class cGUIUtility;
    friend class cHttpClient;
    friend class cItemParam;
    friend class cMenuApplyClan;
    friend class cMenuApplyFriend;
    friend class cMenuApproveClan;
    friend class cMenuApproveFriend;
    friend class cMenuApproveInvitedClan;
    friend class cMenuCancelFriend;
    friend class cMenuClanApproveDirectInvite;
    friend class cMenuClanChangeMaster;
    friend class cMenuClanDirectInvite;
    friend class cMenuClanExpelMember;
    friend class cMenuClanSetMemberRank;
    friend class cMenuEditCommentEntryBoardItem;
    friend class cMenuEditFavoritePawn;
    friend class cMenuEntryBoardInvite;
    friend class cMenuEntryBoardItem;
    friend class cMenuFavoriteFriend;
    friend class cMenuInviteClan;
    friend class cMenuInviteGroupChat;
    friend class cMenuJoinEntryBoardItem;
    friend class cMenuKickGroupChat;
    friend class cMenuLeaveEntryBoardItem;
    friend class cMenuLostPawnRevive;
    friend class cMenuQuickMatch;
    friend class cMenuRemoveFriend;
    friend class cMenuSubMenu;
    friend class cNetGameServer;
    friend class cScenario;
    friend class cTalkStateAppraise;
    friend class cTalkStateAreaMaster;
    friend class cTalkStateClanBaseRelease;
    friend class cTalkStateCreateMyPawn;
    friend class cTalkStateEndQuest;
    friend class cTalkStateGrandMission;
    friend class cTalkStateInn;
    friend class cTalkStateJobMaster;
    friend class cTalkStatePartnerPawn;
    friend class cTalkStatePawnExpeditionReward;
    friend class cTalkStatePawnExpeditionSally;
    friend class cTalkStatePawnQuest;
    friend class cTalkStatePawnRevive;
    friend class cTalkStateRecoverWeak;
    friend class cTalkStateSpecial;
    friend class cWepCateResTbl;
    friend class cZoneContents;
    friend class nCaplink::ChatGroupListGetReqCtx;
    friend class nCaplink::ChatGroupMemberLeaveReqCtx;
    friend class nCaplink::ChatGroupMemberListGetReqCtx;
    friend class nCaplink::ChatGroupRemoveReqCtx;
    friend class nCaplink::ChatGroupResignReqCtx;
    friend class nCaplink::ChatLastIdReqCtx;
    friend class nCaplink::ChatListGetReqCtx;
    friend class nCaplink::ChatReadReqCtx;
    friend class nCaplink::ChatSendAns;
    friend class nCaplink::ContentAchievementGetReqCtx;
    friend class nCaplink::ContentAchievementListGetReqCtx;
    friend class nCaplink::ContentAchievementRelationGetReqCtx;
    friend class nCaplink::ContentInviteListGetReqCtx;
    friend class nCaplink::ContentInviteTotalGetReqCtx;
    friend class nCaplink::ContextListener;
    friend class nCaplink::FriendAttributeReqCtx;
    friend class nCaplink::FriendEntryCancelReqCtx;
    friend class nCaplink::FriendEntryRecvListGetReqCtx;
    friend class nCaplink::FriendEntryReplyReqCtx;
    friend class nCaplink::FriendListGetReqCtx;
    friend class nCaplink::FriendReleaseReqCtx;
    friend class nCaplink::FriendTagContentListGetReqCtx;
    friend class nCaplink::FriendTagFreeListGetReqCtx;
    friend class nCaplink::HttpRequestContext;
    friend class nCaplink::LoginAns;
    friend class nCaplink::LoginCogKeyAns;
    friend class nCaplink::Object;
    friend class nCaplink::ReauthAns;
    friend class nCaplink::TagListGetReqCtx;
    friend class nCaplink::UserIgnoreRemoveReqCtx;
    friend class nCaplink::UserProfileContentListGetReqCtx;
    friend class nCaplink::UserProfileGetReqCtx;
    friend class nCaplink::UserSearchReqCtx;
    friend void nNet::clearBaseInfo(CCommunityCharacterBaseInfo& info);
    friend void nNet::resetClanScoutEntryParam(CClanScoutEntryParam& param);
    friend class nQuest::cOrderCondition;
    friend class nUserSession::CPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC;
    friend class nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC;
    friend class nUserSession::CPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC;
    friend class nUserSession::CPacket_S2C_GROUP_CHAT_SEND_MSG_NTC;
    friend class nUserSession::CPacket_S2C_LOBBY_CHAT_MSG_NOTICE;
    friend class nUserSession::CPacket_S2C_MAIL_SEND_NTC;
    friend class nUserSession::CPacket_S2C_SEND_TELL_MSG_NOTICE;
    friend class nUserSession::CPacket_S2C_SYSTEM_MAIL_SEND_NTC;
    friend class rAIDynamicLayout;
    friend class rItemList;
    friend class rMovieOnDisk;
    friend class rStageCustomParts;
    friend class rStageCustomPartsEx;
    friend class sAI;
    friend class sBrowser;
    friend class sCaplinkManager;
    friend class sChat;
    friend class sCraftManager;
    friend class sGUIExt;
    friend class sMain;
    friend class sNetworkExt;
    friend class sResource;
    friend class sSavedataExt;
    friend class sSceneExt;
    friend class uControlNpc;
    friend class uEnemy;
    friend class uGUIAnnounce;
    friend class uGUIBase;
    friend class uGUIBazaarItemSearch;
    friend class uGUIBoxGachaInfo;
    friend class uGUICaplinkFriendList;
    friend class uGUICaplinkMenuBase;
    friend class uGUIGaugeNpc;
    friend class uGUINewspaper;
    friend class uGUIPointer;
    friend class uGUIPopTopSel;
    friend class uGUIPresetEquip;
    friend class uGUISkill;
    friend class uMaterialControl;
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
    friend class cGUIUtility;
    friend class cpCharacterEdit;
    friend class sCaplinkManager;
    friend class sEventManager;
    friend class sGUIExt;
    friend class uGUIAchievement;
    friend class uGUIAnnounce;
    friend class uGUIBase;
    friend class uGUICaplinkChat;
    friend class uGUICaplinkFriendList;
    friend class uGUICaplinkProfile;
    friend class uGUICaplinkTalk;
    friend class uGUICaplinkTopMenu;
    friend class uGUICaplinkTrophyReceive;
    friend class uGUICaplinkTrophyTop;
    friend class uGUICharacter;
    friend class uGUICharacterEdit;
    friend class uGUIGachaAnnounce;
    friend class uGUIGameMenu;
    friend class uGUIGaugeNpc;
    friend class uGUIJobOrbTree;
    friend class uGUIKeyConfig;
    friend class uGUINpcWindow;
    friend class uGUIPawnExpedition;
    friend class uGUIPlace;
    friend class uGUIPopRmcQuestInfo;
    friend class uGUIPopTopSel;
    friend class uGUIQuestHistory;
    friend class uGUIQueueAnnounceLvUp;
    friend class uGUIQueueAnnouncePawn;
    friend class uGUIRetry;
    friend class uGUIShopTitle;
    friend class uGUISkill;
    friend class via::module::http_patch::ClientManager;
    friend class via::module::http_patch::FileListener;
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
MT_CTSTR MtStringEx<_size>::format(MT_CTSTR format, ...) {
    if (format != nullptr && mStr != format) {
        __builtin_va_list marker;
        __builtin_va_start(marker, format);
        __builtin_vsnprintf(mStr, _size - 1, format, marker);
        mLength = __builtin_strlen(mStr);
    }
    return mStr;
}

template <int _size>
inline MT_CTSTR MtStringEx<_size>::copy(MT_CTSTR str) {
    if (str == nullptr) {
        this->mStr[0] = 0;
        this->mLength = 0;
    } else if (this->mStr != str) {
        s32 len = __builtin_strlen(str);
        this->mLength = len <= _size - 1 ? len : _size - 1;
        if (this->mLength != 0) {
            __builtin_memcpy(this->mStr, str, this->mLength);
            this->mStr[this->mLength] = 0;
        } else {
            this->mStr[0] = 0;
        }
    }
    return this->mStr;
}

template <int _size>
inline MT_CTSTR MtStringEx<_size>::operator=(MT_CTSTR str) {
    return copy(str);
}

template <int _size>
inline MT_CTSTR MtStringEx<_size>::operator=(const MtString& str) {
    return copy(str);
}

template <int _size>
inline MT_CTSTR MtStringEx<_size>::ptr() const {
    return mStr;
}

template <int _size>
inline MtStringEx<_size>::MtStringEx() {
    this->mStr[0] = 0;
    this->mLength = 0;
}

template <int _size>
inline MtStringEx<_size>::MtStringEx(MT_CTSTR str) {
    copy(str);
}

template <int _size>
inline MtStringEx<_size>::MtStringEx(const MtString& str) {
    // unproven
    copy(str);
}

template <int _size>
inline bool MtStringEx<_size>::operator==(MT_CTSTR str) const {
    return compare(str) == 0;
}

template <int _size>
inline MtStringEx<_size>::operator const char *() const {
    return ptr();
}

template <int _size>
inline s32 MtStringEx<_size>::compare(MT_CTSTR str) const {
    if (ptr() == str) {
        return 0;
    }
    if (str != nullptr) {
        return __builtin_strcmp(ptr(), str);
    }
    return mLength;
}

template <int _size>
inline u32 MtStringEx<_size>::length() const {
    return mLength;
}

template <int _size>
inline void MtStringEx<_size>::concat(MT_CTSTR str) {
    if (str != nullptr && mStr != str) {
        const s32 len = __builtin_strlen(str);
        const s32 rest = _size - 1 - mLength;
        const s32 srcLen = rest > len ? len : rest;
        if (srcLen > 0) {
            __builtin_memcpy(&mStr[mLength], str, srcLen);
            mLength += srcLen;
            mStr[mLength] = '\0';
        }
    }
}

template <int _size>
inline void MtStringEx<_size>::operator+=(MT_CTSTR str) {
    concat(str);
}

template <int _size>
inline void MtStringEx<_size>::operator+=(MtString str) {
    concat(static_cast<MT_CTSTR>(str));
}

template <int _s1>
MtString::MtString(const MtStringEx<_s1>& str) {
    create(str.ptr());
}

#include <sce_atomic.h>
#include <string.h>
inline MtString::MtString(MT_CTSTR str) : value(nullptr) {
    create(str);
}

inline MtString::MtString(const MtString& str) {
    value = str.value;
    if (value != nullptr) {
        sceAtomicIncrement32(&value->ref);
    }
}

inline s32 MtString::compare(MT_CTSTR a, MT_CTSTR b) {
    return strcmp(a, b);
}

inline s32 MtString::compare(MT_CTSTR a, MT_CTSTR b, u32 n) {
    return strncmp(a, b, n);
}

inline s32 MtString::compare(MT_CTSTR str) const {
    // unproven
    if (value != nullptr) {
        return strcmp(str, reinterpret_cast<MT_CTSTR>(value->str));
    }
    return static_cast<unsigned char>(*str);
}

inline s32 MtString::compare(const MtString& str) const {
    if (value == str.value) {
        return 0;
    }
    if (value == nullptr) {
        return -1;
    }
    if (str.value == nullptr) {
        return 1;
    }
    const s32 diff = value->length - str.value->length;
    if (diff != 0) {
        return diff;
    }
    return compare(value, str.value);
}

inline void MtString::concat(const MtString& str) {
    if (str.value != nullptr) {
        if (value != nullptr) {
            STRING* p = concat(value, str.value);
            release();
            value = p;
        } else {
            value = str.value;
            sceAtomicIncrement32(&value->ref);
        }
    }
}

inline void MtString::copy(MT_STR a, MT_CTSTR b) {
    // unproven
    strcpy(a, b);
}

inline void MtString::copy(MT_STR a, MT_CTSTR b, const u32 max) {
    // unproven
    strncpy(a, b, max);
    a[max - 1] = '\0';
}

inline const MtString& MtString::copy(MT_CTSTR str) {
    // unproven
    if (ptr() != str) {
        release();
        create(str);
    }
    return *this;
}

inline const MtString& MtString::copy(const MtString& str) {
    // unproven
    if (value != str.value) {
        release();
        value = str.value;
        if (value != nullptr) {
            sceAtomicIncrement32(&value->ref);
        }
    }
    return *this;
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

inline u32 MtString::length(MT_CTSTR s) {
    // unproven
    return static_cast<u32>(strlen(s));
}

inline u32 MtString::length() const {
    return (value == nullptr) ? 0u : value->length;
}

inline MtString::operator const char *() const {
    return ptr();
}

inline bool MtString::operator!=(MT_CTSTR str) const {
    return compare(str) != 0;
}

inline bool MtString::operator!=(const MtString& str) const {
    return compare(str) != 0;
}

inline MtString MtString::operator+(MT_CTSTR str) {
    MtString t(*this);
    t.concat(str);
    return t;
}

inline MtString MtString::operator+(const MtString& str) {
    // unproven
    MtString result(*this);
    result += str;
    return result;
}

inline void MtString::operator+=(MT_CHAR c) {
    concat(c);
}

inline void MtString::operator+=(MT_CTSTR str) {
    this->concat(str);
}

inline void MtString::operator+=(const MtString& str) {
    concat(str);
}

inline bool MtString::operator<(const MtString& str) const {
    // unproven
    return compare(str) < 0;
}

inline const MtString& MtString::operator=(MT_CTSTR str) {
    if (ptr() != str) {
        release();
        create(str);
    }
    return *this;
}

inline bool MtString::operator==(MT_CTSTR str) const {
    return strcmp(ptr(), str) == 0;
}

inline bool MtString::operator==(const MtString& str) const {
    return compare(str) == 0;
}

inline void MtString::release() {
    if (value != nullptr) {
        if (sceAtomicDecrement32(&value->ref) == 1) {
            mpAllocator->memFree(value);
        }
        value = nullptr;
    }
}

inline MT_CTSTR MtString::strstr(MT_CTSTR from, MT_CTSTR key) {
    return ::strstr(from, key);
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
