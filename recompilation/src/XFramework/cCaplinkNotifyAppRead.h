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
namespace nCaplink { class NotifyAppReadAns; }
namespace nCaplink { class NotifyAppReadReqCtx; }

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
    class NotifyAppReadAns : public nCaplink::ContextListener
    {
    public:
        NotifyAppReadAns();
        virtual void init();  // vtable slot 6
    };
}  // namespace nCaplink

namespace nCaplink {
    class NotifyAppReadReqCtx : public nCaplink::HttpRequestContext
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
            void setParent(nCaplink::NotifyAppReadReqCtx* parent);
            virtual void fieldName(MT_CTSTR chars, const u32 length);  // vtable slot 6
            virtual void string(MT_CTSTR chars, const u32 length);  // vtable slot 7
            virtual void number(u64 value);  // vtable slot 8
            virtual void number(s64 value);  // vtable slot 9
            virtual void number(f64 value);  // vtable slot 10
        private:
            bool mbCode;  // offset: 0x9
            bool mbDetailMessage;  // offset: 0xa
            s32 mChatId;  // offset: 0xc
            MtString mChatMessage;  // offset: 0x10
            nCaplink::NotifyAppReadReqCtx* mpParent;  // offset: 0x18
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
        NotifyAppReadReqCtx();
        NotifyAppReadReqCtx(s32 notify_id);
        virtual void update();  // vtable slot 8
        virtual void request();  // vtable slot 9
    private:
        s32 mNotifyId;  // offset: 0x68
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::NotifyAppReadReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::NotifyAppReadReqCtx::NotifyAppReadReqCtx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline nCaplink::NotifyAppReadAns::NotifyAppReadAns() {
    // unproven
}

__attribute__((used)) inline void nCaplink::NotifyAppReadAns::init() {
    ContextListener::init();
}

inline nCaplink::NotifyAppReadReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void nCaplink::NotifyAppReadReqCtx::JsonParser::setParent(nCaplink::NotifyAppReadReqCtx* parent) {
    mpParent = parent;
}

inline void nCaplink::NotifyAppReadReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::NotifyAppReadReqCtx::DTI)->memFree(p_addr);
}
