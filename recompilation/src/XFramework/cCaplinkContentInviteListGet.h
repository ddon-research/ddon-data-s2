#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtString.h"
#include "cCaplinkContext.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtObject;
class MtString;
namespace nCaplink { class cContentInviteUserInfo; }
class uGUICaplinkFriendList;

// Declarations
namespace nCaplink { class ContentInviteListGetAns; }
namespace nCaplink { class ContentInviteListGetReqCtx; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using __uint64_t = long unsigned int;
using f64 = double;
using s32 = int;
using s64 = __int64_t;
using s8 = signed char;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

namespace nCaplink {
    class ContentInviteListGetAns : public nCaplink::ContextListener
    {
        friend class ::uGUICaplinkFriendList;
    public:
        ContentInviteListGetAns();
        virtual void init();  // vtable slot 6
        void setTotal(s32 total);
        void setContentInviteUserInfoTbl(MtArray& entry_list);
        u32 getContentInviteUserTotal() const;
        u32 getContentInviteUserCount() const;
        nCaplink::cContentInviteUserInfo* getContentInviteUserInfo(s32 index) const;
    private:
        s32 mTotal;  // offset: 0x20
        MtArray mContentInviteUserInfoTbl;  // offset: 0x28
    };
}  // namespace nCaplink

namespace nCaplink {
    class ContentInviteListGetReqCtx : public nCaplink::HttpRequestContext
    {
    public:
        class MyDTI;
        class JsonParser;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class JsonParser : public MtJsonReader::Handler
        {
        public:
            JsonParser();
            void setParent(nCaplink::ContentInviteListGetReqCtx* parent);
            virtual void beginArray();  // vtable slot 2
            virtual void endArray();  // vtable slot 3
            virtual void beginObject();  // vtable slot 4
            virtual void endObject();  // vtable slot 5
            virtual void fieldName(MT_CTSTR chars, const u32 length);  // vtable slot 6
            virtual void string(MT_CTSTR chars, const u32 length);  // vtable slot 7
            virtual void number(u64 value);  // vtable slot 8
            virtual void number(s64 value);  // vtable slot 9
            virtual void number(f64 value);  // vtable slot 10
        private:
            bool mbArray;  // offset: 0x9
            bool mbTotal;  // offset: 0xa
            bool mbUniqueId;  // offset: 0xb
            bool mbNickname;  // offset: 0xc
            bool mbIcon;  // offset: 0xd
            bool mbContentId;  // offset: 0xe
            bool mbMessage;  // offset: 0xf
            bool mbAlive;  // offset: 0x10
            bool mbCreateAt;  // offset: 0x11
            bool mbCode;  // offset: 0x12
            bool mbDetailMessage;  // offset: 0x13
            MtString mUniqueId;  // offset: 0x18
            MtString mNickname;  // offset: 0x20
            MtString mIcon;  // offset: 0x28
            MtString mContentId;  // offset: 0x30
            MtString mMessage;  // offset: 0x38
            s8 mAlive;  // offset: 0x40
            MtString mCreateAt;  // offset: 0x48
            nCaplink::ContentInviteListGetReqCtx* mpParent;  // offset: 0x50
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
        ContentInviteListGetReqCtx();
        ContentInviteListGetReqCtx(MT_CTSTR from_datetime, s32 offset, s32 count);
        virtual void update();  // vtable slot 8
        virtual void request();  // vtable slot 9
        void setTotal(s32 total);
        void addContentInviteUserInfo(nCaplink::cContentInviteUserInfo* info);
    private:
        MtString mFromDatetime;  // offset: 0x68
        s32 mOffset;  // offset: 0x70
        s32 mCount;  // offset: 0x74
        s32 mTotal;  // offset: 0x78
        MtArray mContentInviteUserInfoTbl;  // offset: 0x80
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::ContentInviteListGetReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::ContentInviteListGetReqCtx::ContentInviteListGetReqCtx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "cCaplinkDataDef.h"

inline u32 nCaplink::ContentInviteListGetAns::getContentInviteUserCount() const {
    // unproven
    return mContentInviteUserInfoTbl.length();
}

inline nCaplink::cContentInviteUserInfo* nCaplink::ContentInviteListGetAns::getContentInviteUserInfo(s32 index) const {
    return static_cast<nCaplink::cContentInviteUserInfo*>(mContentInviteUserInfoTbl.at(index));
}

__attribute__((used)) inline void nCaplink::ContentInviteListGetAns::init() {
    nCaplink::ContextListener::init();
    mContentInviteUserInfoTbl.setAutoDelete(true);
    mContentInviteUserInfoTbl.deleteAll(true);
}

inline void nCaplink::ContentInviteListGetAns::setContentInviteUserInfoTbl(MtArray& entry_list) {
    for (u32 i = 0; i < entry_list.length(); i++) {
        nCaplink::cContentInviteUserInfo* info = new (16u) nCaplink::cContentInviteUserInfo(*static_cast<nCaplink::cContentInviteUserInfo*>(entry_list[i]));
        if (info != nullptr) {
            mContentInviteUserInfoTbl.add(info);
        }
    }
}

inline void nCaplink::ContentInviteListGetAns::setTotal(s32 total) {
    mTotal = total;
}

inline nCaplink::ContentInviteListGetReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void nCaplink::ContentInviteListGetReqCtx::JsonParser::setParent(nCaplink::ContentInviteListGetReqCtx* parent) {
    mpParent = parent;
    mbArray = false;
}

inline void nCaplink::ContentInviteListGetReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::ContentInviteListGetReqCtx::DTI)->memFree(p_addr);
}
