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

// Declarations
namespace nCaplink { class ReauthAns; }
namespace nCaplink { class ReauthReqCtx; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using __uint64_t = long unsigned int;
using f64 = double;
using s64 = __int64_t;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

namespace nCaplink {
    class ReauthAns : public nCaplink::ContextListener
    {
    public:
        ReauthAns();
        virtual void init();  // vtable slot 6
        const nCaplink::cUserBaseInfo* getMyInfo() const;
        MT_CTSTR getSystemMessage() const;
        void setMyInfo(nCaplink::cUserBaseInfo my_info);
        void setMessage(MtString message);
    private:
        nCaplink::cUserBaseInfo mMyInfo;  // offset: 0x20
        MtString mMessage;  // offset: 0x2a0
    };
}  // namespace nCaplink

namespace nCaplink {
    class ReauthReqCtx : public nCaplink::HttpRequestContext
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
            void setParent(nCaplink::ReauthReqCtx* parent);
            virtual void fieldName(MT_CTSTR chars, const u32 length);  // vtable slot 6
            virtual void string(MT_CTSTR chars, const u32 length);  // vtable slot 7
            virtual void number(u64 value);  // vtable slot 8
            virtual void number(s64 value);  // vtable slot 9
            virtual void number(f64 value);  // vtable slot 10
        private:
            bool mbKey;  // offset: 0x9
            bool mbUniqueId;  // offset: 0xa
            bool mbNickname;  // offset: 0xb
            bool mbMessage;  // offset: 0xc
            bool mCode;  // offset: 0xd
            bool mDetailMessage;  // offset: 0xe
            nCaplink::ReauthReqCtx* mpParent;  // offset: 0x10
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
        ReauthReqCtx();
        ReauthReqCtx(MT_CTSTR content_user_id);
        virtual void update();  // vtable slot 8
        virtual void request();  // vtable slot 9
        void setMessage(MT_CTSTR message);
        void setUniqueId(MT_CTSTR unique_id);
        void setNickname(MT_CTSTR nickname);
    private:
        MtString mContentUserId;  // offset: 0x68
        MtString mUniqueId;  // offset: 0x70
        MtString mNickname;  // offset: 0x78
        MtString mMessage;  // offset: 0x80
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::ReauthReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::ReauthReqCtx::ReauthReqCtx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void nCaplink::ReauthReqCtx::setMessage(MT_CTSTR message) {
    mMessage = message;
}

inline void nCaplink::ReauthReqCtx::setNickname(MT_CTSTR nickname) {
    mNickname = nickname;
}

inline void nCaplink::ReauthReqCtx::setUniqueId(MT_CTSTR unique_id) {
    mUniqueId = unique_id;
}

inline nCaplink::ReauthReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void* nCaplink::ReauthReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ReauthReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ReauthReqCtx::DTI.::MtDTI::mID);
}

inline void nCaplink::ReauthReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::ReauthReqCtx::DTI)->memFree(p_addr);
}
