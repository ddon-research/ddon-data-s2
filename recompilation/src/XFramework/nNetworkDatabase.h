#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "nNetworkMember.h"
#include "nNetworkRoute.h"
#include "nNetworkUtil.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtNetSession;
struct MtNetSessionInfo;
class MtNetUniqueId;
class MtProperty;
class MtPropertyList;
class MtUI;
namespace nNetwork { class Connect; }
namespace nNetwork { class Match; }
namespace nNetwork { class Member; }
namespace nNetwork { class Protocol; }
namespace nNetwork { class ProtocolBroadcast; }
namespace nNetwork { class Route; }
namespace nNetwork { class SearchResultListPtr; }
namespace nNetwork { class Session; }
namespace nNetwork { class SessionDriver; }
namespace nNetwork { class SessionInfoPtr; }
namespace nNetwork { class TagChecker; }
namespace nNetwork { class Transport; }
namespace nNetwork { class VoiceChat; }

// Declarations
namespace nNetwork { class SessionDatabase; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

namespace nNetwork {
    class SessionDatabase : public ::MtObject
    {
        friend class nNetwork::Connect;
        friend class nNetwork::Match;
        friend class nNetwork::Protocol;
        friend class nNetwork::ProtocolBroadcast;
        friend class nNetwork::Session;
        friend class nNetwork::SessionDriver;
        friend class nNetwork::TagChecker;
        friend class nNetwork::Transport;
        friend class nNetwork::VoiceChat;
    public:
        enum
        {
            SESSION_ONLINE = 1,
            SESSION_LOCK = 2,
            SESSION_START = 4,
            SESSION_MATCH = 8,
            SESSION_TERMINATE = 16,
        };
    public:
        class MyDTI;
        struct KeyHistory;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct KeyHistory
        {
        public:
            void init(u32 key);
            void add(u32 key);
            bool test(u32 key) const;
        public:
            u32 mKey[128];  // offset: 0x0
            u32 mHead;  // offset: 0x200
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        SessionDatabase();
        virtual ~SessionDatabase();
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        s32 getSearchResultNum() const;
        const MtNetSession::SearchResult* getSearchResult(u32 index) const;
        const MtNetSession::Ping* getPing(s32) const;
        const MtNetSessionInfo& getSessionInfo() const;
        bool isOnline() const;
        s32 getHostIndex() const;
        s32 getSelfIndex() const;
        const MtNetSession::Member& getMember(s32) const;
        MT_CTSTR getName(s32) const;
        bool isValid(s32 member_index) const;
        bool isHost(s32) const;
        bool isHost() const;
        bool isMySelf(s32 member_index) const;
        bool isNewbie(s32) const;
        bool isMute(s32 member_index) const;
        bool isRestrict(s32 member_index) const;
        u32 getMuteList() const;
        bool isTalking(s32 member_index) const;
        u32 getTalkingList() const;
        bool isGroupMember(s32 member_index, s32 group_index) const;
        u32 getGroupMemberList(u32 group_index) const;
        u32 getGroup(s32 member_index) const;
        u32 getTag(s32 member_index) const;
        u32 getId(s32 member_index) const;
        const u8* getMemberConfig(s32 member_index) const;
        u32 getRtt(s32) const;
        u32 getIqr(s32) const;
        f32 getLossRate(s32) const;
        u32 getQueueDelay(s32) const;
        u32 getBroadcastSendRate() const;
        u32 getBroadcastRecvRate() const;
        s32 getRouteIndex(s32 member_index) const;
        s32 getMemberIndex(s32 route_index) const;
        const nNetwork::Route& getRoute(s32 route_index) const;
        s32 findRoute(const MtNetUniqueId& uniq_id) const;
        s32 findRoute(u32 key) const;
        s32 findDirect(s32 peer_id) const;
        u32 getSelfKey() const;
        bool testKeyHistory(u32 key) const;
        const u8* getSelfConfig() const;
        u32 getAttr() const;
        bool isLock() const;
        bool isStart() const;
        bool isSessionMatch() const;
        bool isSessionTerminate() const;
        bool isEntry(s32 member_index) const;
        bool isEntry() const;
        bool isMatch(s32 member_index) const;
        bool isMatch() const;
        bool isTerminate(s32 member_index) const;
        bool isTerminate() const;
        void setSelfData(s32 member_index, MtNetSession::Member* member);
        void setMemberData(s32 member_index, MtNetSession::Member* member);
        void deleteMemberData(s32 member_index, MtNetSession::Member* member);
        void deleteMemberDataAll();
        void changeHostIndex(s32 member_index, MtNetSession::Member* member);
        void setSearchResult(MtNetSession::SearchResultList* result);
        void clearSearchResult();
        void setBinary(s32 session_index, MtNetSessionInfo::Binary* binary);
        void setPing(s32 session_index, MtNetSession::Ping* ping);
        void updateSessionInfo(MtNetSession* ps, bool update_binary, bool update_slot);
        void setSelfKey(u32 key);
        void setSelfConfig(const void* conf);
        void recSendBroadcast(u32 length);
        void recRecvBroadcast(u32 length);
        void updateBroadcast(u32 delta);
        void setAttr(u32);
        void setOnline(bool f);
        void setLock(bool f);
        void setStart(bool f);
        void setSessionMatch(bool f);
        void setSessionTerminate(bool f);
        void setMatch(s32 member_index, bool f);
        void setTerminate(s32 member_index, bool f);
        void setEntry(s32 member_index, bool f);
        void setMute(s32 member_index, bool f);
        void setTalking(s32 member_index, bool f);
        void setRestrict(s32, bool);
        void setGroup(s32, u32);
        void setGroupMember(s32 member_index, s32 group_index, bool f);
        void setGroupMemberList(s32 group_index, s32* list, u32 num);
        void setTag(s32 member_index, u32 tag);
        u32 incTag();
        void addKeyHistory(u32 key);
        void setMemberConfig(s32 member_index, const u8* conf);
    private:
        MtNetSession::SearchResultList mSearchResultList;  // offset: 0x8
        nNetwork::SearchResultListPtr mSearchResultListPtr;  // offset: 0x5410
        MtNetSessionInfo mSessionInfo;  // offset: 0x6e20
        nNetwork::SessionInfoPtr mSessionInfoPtr;  // offset: 0x7028
        nNetwork::Member mMemberList[16];  // offset: 0x70d8
        nNetwork::Route mRouteList[16];  // offset: 0x81d8
        s32 mHostIndex;  // offset: 0xb858
        s32 mSelfIndex;  // offset: 0xb85c
        u32 mAttribute;  // offset: 0xb860
        u32 mSelfKey;  // offset: 0xb864
        u8 mConfig[64];  // offset: 0xb868
        KeyHistory mKeyHistory;  // offset: 0xb8a8
        nNetwork::Route::Rate mSendBroadcast;  // offset: 0xbaac
        nNetwork::Route::Rate mRecvBroadcast;  // offset: 0xbb04
    public:
        static MyDTI DTI;
    };
}  // namespace nNetwork

inline void* nNetwork::SessionDatabase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void nNetwork::SessionDatabase::addKeyHistory(u32 key) {
    mKeyHistory.add(key);
}

inline u32 nNetwork::SessionDatabase::getGroup(s32 member_index) const {
    return mMemberList[member_index].mGroup;
}

inline u32 nNetwork::SessionDatabase::getId(s32 member_index) const {
    return mMemberList[member_index].mId;
}

inline s32 nNetwork::SessionDatabase::getMemberIndex(s32 route_index) const {
    return mRouteList[route_index].mMemberIndex;
}

inline const nNetwork::Route& nNetwork::SessionDatabase::getRoute(s32 route_index) const {
    return mRouteList[route_index];
}

inline s32 nNetwork::SessionDatabase::getRouteIndex(s32 member_index) const {
    return mMemberList[member_index].getRouteIndex();
}

inline s32 nNetwork::SessionDatabase::getSelfIndex() const {
    return mSelfIndex;
}

inline u32 nNetwork::SessionDatabase::getSelfKey() const {
    return mSelfKey;
}

inline const MtNetSessionInfo& nNetwork::SessionDatabase::getSessionInfo() const {
    return mSessionInfo;
}

inline bool nNetwork::SessionDatabase::isEntry(s32 member_index) const {
    return (mMemberList[member_index].mAttribute & Member::ATTR_ENTRY) != 0;
}

inline bool nNetwork::SessionDatabase::isLock() const {
    return (mAttribute & SESSION_LOCK) != 0;
}

inline bool nNetwork::SessionDatabase::isMatch(s32 member_index) const {
    return (mMemberList[member_index].mAttribute & Member::ATTR_MATCH) != 0;
}

inline bool nNetwork::SessionDatabase::isMute(s32 member_index) const {
    return (mMemberList[member_index].mAttribute & Member::ATTR_MUTE) != 0;
}

inline bool nNetwork::SessionDatabase::isMySelf(s32 member_index) const {
    return mSelfIndex == member_index;
}

inline bool nNetwork::SessionDatabase::isOnline() const {
    return (mAttribute & SESSION_ONLINE) != 0;
}

inline bool nNetwork::SessionDatabase::isRestrict(s32 member_index) const {
    return (mMemberList[member_index].mAttribute & Member::ATTR_RESTRICT) != 0;
}

inline bool nNetwork::SessionDatabase::isSessionMatch() const {
    return (mAttribute & SESSION_MATCH) != 0;
}

inline bool nNetwork::SessionDatabase::isSessionTerminate() const {
    return (mAttribute & SESSION_TERMINATE) != 0;
}

inline bool nNetwork::SessionDatabase::isTerminate(s32 member_index) const {
    return (mMemberList[member_index].mAttribute & Member::ATTR_TERMINATE) != 0;
}

inline void nNetwork::SessionDatabase::recSendBroadcast(u32 length) {
    mSendBroadcast.record(length);
}

inline void nNetwork::SessionDatabase::setEntry(s32 member_index, bool f) {
    // unproven
    if (f) {
        mMemberList[member_index].mAttribute |= Member::ATTR_ENTRY;
    } else {
        mMemberList[member_index].mAttribute &= ~Member::ATTR_ENTRY;
    }
}

inline void nNetwork::SessionDatabase::setTag(s32 member_index, u32 tag) {
    // unproven
    if (member_index >= 0 && member_index < 16) {
        mMemberList[member_index].setTag(tag);
    }
}

inline void nNetwork::SessionDatabase::setTalking(s32 member_index, bool f) {
    // unproven
    if (f) {
        mMemberList[member_index].mAttribute |= Member::ATTR_TALKING;
        mMemberList[member_index].mTalkTime = MtNetTime::getInstance()->getTotalTime() + 250;
    } else {
        mMemberList[member_index].mAttribute &= ~Member::ATTR_TALKING;
    }
}

inline bool nNetwork::SessionDatabase::testKeyHistory(u32 key) const {
    return mKeyHistory.test(key);
}

inline void nNetwork::SessionDatabase::KeyHistory::add(u32 key) {
    // unproven
    mKey[mHead++] = key;
    mHead &= 127;
}

inline bool nNetwork::SessionDatabase::KeyHistory::test(u32 key) const {
    // unproven
    for (u32 i = 0; i < 128; i++) {
        if (mKey[i] == key) {
            return true;
        }
    }
    return false;
}

inline void nNetwork::SessionDatabase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::SessionDatabase::DTI)->memFree(p_addr);
}
