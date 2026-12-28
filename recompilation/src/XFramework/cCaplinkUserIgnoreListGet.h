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
namespace nCaplink { class cIgnoreUserInfo; }
class uGUICaplinkFriendList;

// Declarations
namespace nCaplink { class UserIgnoreListGetAns; }
namespace nCaplink { class UserIgnoreListGetReqCtx; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using __uint64_t = long unsigned int;
using f64 = double;
using s32 = int;
using s64 = __int64_t;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

namespace nCaplink {
    class UserIgnoreListGetAns : public nCaplink::ContextListener
    {
        friend class ::uGUICaplinkFriendList;
    public:
        UserIgnoreListGetAns();
        virtual void init();  // vtable slot 6
        void setTotal(s32 total);
        void setIgnoreUserInfoTbl(MtArray& entry_list);
        s32 getIgnoreUserTotal() const;
        u32 getIgnoreUserCount() const;
        nCaplink::cIgnoreUserInfo* getIgnoreUserInfo(s32 index) const;
    private:
        s32 mTotal;  // offset: 0x20
        MtArray mIgnoreUserInfoTbl;  // offset: 0x28
    };
}  // namespace nCaplink

namespace nCaplink {
    class UserIgnoreListGetReqCtx : public nCaplink::HttpRequestContext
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
            void setParent(nCaplink::UserIgnoreListGetReqCtx* parent);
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
            bool mbMessage;  // offset: 0xe
            bool mbIgnoreAt;  // offset: 0xf
            bool mbCode;  // offset: 0x10
            bool mbDetailMessage;  // offset: 0x11
            MtString mUniqueId;  // offset: 0x18
            MtString mNickname;  // offset: 0x20
            MtString mIcon;  // offset: 0x28
            MtString mMessage;  // offset: 0x30
            MtString mIgnoreAt;  // offset: 0x38
            nCaplink::UserIgnoreListGetReqCtx* mpParent;  // offset: 0x40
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
        UserIgnoreListGetReqCtx();
        UserIgnoreListGetReqCtx(s32 offset, s32 count);
        virtual void update();  // vtable slot 8
        virtual void request();  // vtable slot 9
        void setTotal(s32 total);
        void addIgnoreUserInfo(nCaplink::cIgnoreUserInfo* info);
    private:
        s32 mOffset;  // offset: 0x68
        s32 mCount;  // offset: 0x6c
        s32 mTotal;  // offset: 0x70
        MtArray mIgnoreUserInfoTbl;  // offset: 0x78
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::UserIgnoreListGetReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::UserIgnoreListGetReqCtx::UserIgnoreListGetReqCtx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "cCaplinkDataDef.h"

inline u32 nCaplink::UserIgnoreListGetAns::getIgnoreUserCount() const {
    // unproven
    return mIgnoreUserInfoTbl.length();
}

inline nCaplink::cIgnoreUserInfo* nCaplink::UserIgnoreListGetAns::getIgnoreUserInfo(s32 index) const {
    return static_cast<nCaplink::cIgnoreUserInfo*>(mIgnoreUserInfoTbl.at(index));
}

__attribute__((used)) inline void nCaplink::UserIgnoreListGetAns::init() {
    nCaplink::ContextListener::init();
    mIgnoreUserInfoTbl.setAutoDelete(true);
    mIgnoreUserInfoTbl.deleteAll(true);
    mTotal = 0;
}

inline void nCaplink::UserIgnoreListGetAns::setIgnoreUserInfoTbl(MtArray& entry_list) {
    for (u32 i = 0; i < entry_list.length(); i++) {
        nCaplink::cIgnoreUserInfo* info = new (16u) nCaplink::cIgnoreUserInfo(*static_cast<nCaplink::cIgnoreUserInfo*>(entry_list[i]));
        if (info != nullptr) {
            mIgnoreUserInfoTbl.add(info);
        }
    }
}

inline void nCaplink::UserIgnoreListGetAns::setTotal(s32 total) {
    mTotal = total;
}

inline nCaplink::UserIgnoreListGetReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void nCaplink::UserIgnoreListGetReqCtx::JsonParser::setParent(nCaplink::UserIgnoreListGetReqCtx* parent) {
    mpParent = parent;
    mbArray = false;
}

inline void nCaplink::UserIgnoreListGetReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::UserIgnoreListGetReqCtx::DTI)->memFree(p_addr);
}
