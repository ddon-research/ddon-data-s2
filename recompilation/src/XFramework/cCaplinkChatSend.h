#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtString.h"
#include "cCaplinkContext.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
namespace nCaplink { class ChatSendAns; }
namespace nCaplink { class ChatSendReqCtx; }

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
    class ChatSendAns : public nCaplink::ContextListener
    {
    public:
        ChatSendAns();
        virtual void init();  // vtable slot 6
        void setChatId(s32 chat_id);
        void setChatMessage(MT_CTSTR message);
        s32 getChatId() const;
        MT_CTSTR getChatMessage() const;
    private:
        s32 mChatId;  // offset: 0x20
        MtString mChatMessage;  // offset: 0x28
    };
}  // namespace nCaplink

namespace nCaplink {
    class ChatSendReqCtx : public nCaplink::HttpRequestContext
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
            void setParent(nCaplink::ChatSendReqCtx* parent);
            virtual void fieldName(MT_CTSTR chars, const u32 length);  // vtable slot 6
            virtual void string(MT_CTSTR chars, const u32 length);  // vtable slot 7
            virtual void number(u64 value);  // vtable slot 8
            virtual void number(s64 value);  // vtable slot 9
            virtual void number(f64 value);  // vtable slot 10
        private:
            bool mbChatId;  // offset: 0x9
            bool mbChatMessage;  // offset: 0xa
            bool mbCode;  // offset: 0xb
            bool mbDetailMessage;  // offset: 0xc
            s32 mChatId;  // offset: 0x10
            MtString mChatMessage;  // offset: 0x18
            nCaplink::ChatSendReqCtx* mpParent;  // offset: 0x20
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
        ChatSendReqCtx();
        ChatSendReqCtx(s32 chat_type, MT_CTSTR id, MT_CTSTR message, s32 stamp_id, MT_CTSTR image, MT_CTSTR position);
        virtual void update();  // vtable slot 8
        virtual void request();  // vtable slot 9
        void setChatId(s32);
        void setChatMessage(MT_CTSTR);
    private:
        s32 mChatType;  // offset: 0x68
        MtString mUniqueId;  // offset: 0x70
        MtString mMessage;  // offset: 0x78
        s32 mStampId;  // offset: 0x80
        MtString mImage;  // offset: 0x88
        MtString mPosition;  // offset: 0x90
        s32 mChatId;  // offset: 0x98
        MtString mChatMessage;  // offset: 0xa0
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::ChatSendReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::ChatSendReqCtx::ChatSendReqCtx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

__attribute__((used)) inline void nCaplink::ChatSendAns::init() {
    nCaplink::ContextListener::init();
    mChatId = 0;
    mChatMessage = "";
}

inline void nCaplink::ChatSendAns::setChatId(s32 chat_id) {
    mChatId = chat_id;
}

inline void nCaplink::ChatSendAns::setChatMessage(MT_CTSTR message) {
    mChatMessage = message;
}

inline nCaplink::ChatSendReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void nCaplink::ChatSendReqCtx::JsonParser::setParent(nCaplink::ChatSendReqCtx* parent) {
    mpParent = parent;
}

inline void nCaplink::ChatSendReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::ChatSendReqCtx::DTI)->memFree(p_addr);
}
