#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtProperty;
class MtPropertyList;
class MtUI;
namespace nNetwork { class Match; }
namespace nNetwork { class Session; }
namespace nNetwork { class SessionDatabase; }
namespace nNetwork { class SessionDriver; }
namespace nNetwork { class VoiceChat; }

// Declarations
namespace nNetwork { class Member; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

namespace nNetwork {
    class Member : public ::MtObject
    {
        friend class nNetwork::Match;
        friend class nNetwork::Session;
        friend class nNetwork::SessionDatabase;
        friend class nNetwork::SessionDriver;
        friend class nNetwork::VoiceChat;
    public:
        enum
        {
            ATTR_NONE = 0,
            ATTR_SELF = 1,
            ATTR_ENTRY = 2,
            ATTR_MATCH = 4,
            ATTR_TERMINATE = 8,
            ATTR_MUTE = 16,
            ATTR_TALKING = 32,
            ATTR_RESTRICT = 64,
        };
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        Member();
        virtual ~Member();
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
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void clear();
        const MtNetSession::Member& getInfo() const;
        MtNetSession::Member& getInfo();
        bool isValid() const;
        bool isHost() const;
        bool isPrivate() const;
        MT_CTSTR getName() const;
        bool isSelf() const;
        void setSelf(bool f);
        bool isEntry() const;
        void setEntry(bool f);
        bool isMatch() const;
        void setMatch(bool f);
        bool isTerminate() const;
        void setTerminate(bool f);
        bool isMute() const;
        void setMute(bool f);
        bool isTalking() const;
        void setTalking(bool f);
        bool isRestrict() const;
        void setRestrict(bool f);
        bool isNewbie() const;
        void setNewbie(bool f);
        u32 getGroup() const;
        void setGroup(u32 group_attr);
        bool isGroup(u32 group_index) const;
        void setGroup(u32 group_index, bool f);
        s32 getRouteIndex() const;
        void setRouteIndex(s32 index);
        u32 getId() const;
        void setId(u32 id);
        u32 getTag() const;
        void setTag(u32 tag);
        u32 incTag();
        const u8* getConfig() const;
        void setConfig(const void* bin);
    private:
        void dbgDrop();
        void dbgMute();
        void dbgRestrict();
        void setName(MT_CTSTR name);
    private:
        u32 mId;  // offset: 0x8
        u32 mTag;  // offset: 0xc
        s32 mRouteIndex;  // offset: 0x10
        union
        {
        public:
            u32 mConfiguration;  // offset: 0x0
            struct
            {
            public:
                u32 mAttribute : 16;  // offset: 0x0
                u32 mGroup : 16;  // offset: 0x0
            };  // offset: 0x0
        };  // offset: 0x14
        MtNetTime::Total mTalkTime;  // offset: 0x18
        MtNetTime::Total mJoinTime;  // offset: 0x20
        u8 mConfig[64];  // offset: 0x28
        MtNetSession::Member mInfo;  // offset: 0x68
    public:
        static const u32 TALKING_TIMEOUT = 250;
        static MyDTI DTI;
    };
}  // namespace nNetwork

inline nNetwork::Member::~Member() {
}

inline void* nNetwork::Member::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MT_CTSTR nNetwork::Member::getName() const {
    return &this->mInfo.mName[0];
}

inline void nNetwork::Member::setSelf(bool f) {
    this->mConfiguration = !f ? (this->mConfiguration & 0xFFFFFFFEu) : (this->mConfiguration | 1u);
}

inline void nNetwork::Member::setEntry(bool f) {
    this->mConfiguration = !f ? (this->mConfiguration & 0xFFFFFFFDu) : (this->mConfiguration | 2u);
}

inline void nNetwork::Member::setMatch(bool f) {
    this->mConfiguration = !f ? (this->mConfiguration & 0xFFFFFFFBu) : (this->mConfiguration | 4u);
}

inline void nNetwork::Member::setTerminate(bool f) {
    this->mConfiguration = !f ? (this->mConfiguration & 0xFFFFFFF7u) : (this->mConfiguration | 8u);
}

inline void nNetwork::Member::setMute(bool f) {
    this->mConfiguration = !f ? (this->mConfiguration & 0xFFFFFFEFu) : (this->mConfiguration | 16u);
}

inline void nNetwork::Member::setRestrict(bool f) {
    this->mConfiguration = !f ? (this->mConfiguration & 0xFFFFFFBFu) : (this->mConfiguration | 64u);
}

inline u32 nNetwork::Member::getGroup() const {
    return this->mGroup;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

#include <string.h>
inline const u8* nNetwork::Member::getConfig() const {
    return mConfig;
}

inline s32 nNetwork::Member::getRouteIndex() const {
    return this->mRouteIndex;
}

inline u32 nNetwork::Member::getTag() const {
    return mTag;
}

inline void nNetwork::Member::setConfig(const void* bin) {
    memcpy(mConfig, bin, sizeof(mConfig));
}

inline void nNetwork::Member::setTag(u32 tag) {
    // unproven
    mTag = tag;
}

inline void nNetwork::Member::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::Member::DTI)->memFree(p_addr);
}
