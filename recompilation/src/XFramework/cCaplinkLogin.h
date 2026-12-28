#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtString.h"
#include "cCaplinkContext.h"
#include "cCaplinkDataDef.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;
namespace nCaplink { class cUserBaseInfo; }
namespace nCaplink { class cUserProfile; }

// Declarations
namespace nCaplink { class LoginAns; }
namespace nCaplink { class LoginReqCtx; }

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
    class LoginAns : public nCaplink::ContextListener
    {
    public:
        LoginAns();
        virtual void init();  // vtable slot 6
        bool isLogin() const;
        const nCaplink::cUserBaseInfo* getMyInfo() const;
        MT_CTSTR getSystemMessage() const;
        void setLogin(bool flag);
        void setMyInfo(nCaplink::cUserBaseInfo my_info);
        void setMessage(MtString message);
        void setContentId(MT_CTSTR content_id);
    private:
        bool mIsLogin;  // offset: 0x20
        nCaplink::cUserBaseInfo mMyInfo;  // offset: 0x28
        MtString mMessage;  // offset: 0x2a8
        MtString mContentId;  // offset: 0x2b0
    };
}  // namespace nCaplink

namespace nCaplink {
    class LoginReqCtx : public nCaplink::HttpRequestContext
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
            void setParent(nCaplink::LoginReqCtx* parent);
            virtual void fieldName(MT_CTSTR chars, const u32 length);  // vtable slot 6
            virtual void string(MT_CTSTR chars, const u32 length);  // vtable slot 7
            virtual void number(u64 value);  // vtable slot 8
            virtual void number(s64 value);  // vtable slot 9
            virtual void number(f64 value);  // vtable slot 10
        private:
            nCaplink::cUserProfile mTemp;  // offset: 0x10
            bool mbTempKey;  // offset: 0x6b8
            bool mbCommonKey;  // offset: 0x6b9
            bool mbKey;  // offset: 0x6ba
            bool mbCogKey;  // offset: 0x6bb
            bool mbUniqueId;  // offset: 0x6bc
            bool mbNickname;  // offset: 0x6bd
            bool mbMessage;  // offset: 0x6be
            bool mbContentId;  // offset: 0x6bf
            bool mCode;  // offset: 0x6c0
            bool mDetailMessage;  // offset: 0x6c1
            nCaplink::LoginReqCtx* mpParent;  // offset: 0x6c8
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
        LoginReqCtx();
        LoginReqCtx(MT_CTSTR login_id, MT_CTSTR password, MT_CTSTR content_user_id, s32 platform_id);
        virtual void update();  // vtable slot 8
        void setMessage(MT_CTSTR message);
        void setUniqueId(MT_CTSTR unique_id);
        void setNickname(MT_CTSTR nickname);
        void setContentId(MT_CTSTR content_id);
    private:
        void reqCommonKey();
        void reqAuth();
    private:
        MtString mLoginID;  // offset: 0x68
        MtString mPassword;  // offset: 0x70
        MtString mContentUserId;  // offset: 0x78
        MtString mUniqueId;  // offset: 0x80
        MtString mNickname;  // offset: 0x88
        MtString mMessage;  // offset: 0x90
        MtString mContentId;  // offset: 0x98
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::LoginReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::LoginReqCtx::LoginReqCtx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void nCaplink::LoginReqCtx::setContentId(MT_CTSTR content_id) {
    mContentId = content_id;
}

inline void nCaplink::LoginReqCtx::setMessage(MT_CTSTR message) {
    mMessage = message;
}

inline void nCaplink::LoginReqCtx::setNickname(MT_CTSTR nickname) {
    mNickname = nickname;
}

inline void nCaplink::LoginReqCtx::setUniqueId(MT_CTSTR unique_id) {
    mUniqueId = unique_id;
}

inline nCaplink::LoginReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void nCaplink::LoginReqCtx::JsonParser::setParent(nCaplink::LoginReqCtx* parent) {
    // unproven
    mpParent = parent;
}

inline void* nCaplink::LoginReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::LoginReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::LoginReqCtx::DTI.::MtDTI::mID);
}

inline void nCaplink::LoginReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::LoginReqCtx::DTI)->memFree(p_addr);
}
