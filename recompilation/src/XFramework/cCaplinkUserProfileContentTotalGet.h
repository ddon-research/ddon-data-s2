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
namespace nCaplink { class UserProfileContentTotalGetAns; }
namespace nCaplink { class UserProfileContentTotalGetReqCtx; }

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
    class UserProfileContentTotalGetAns : public nCaplink::ContextListener
    {
    public:
        UserProfileContentTotalGetAns();
        virtual void init();  // vtable slot 6
        void setUserProfileContentTotal(s32 total);
        s32 getUserProfileContentTotal() const;
    private:
        s32 mTotal;  // offset: 0x20
    };
}  // namespace nCaplink

namespace nCaplink {
    class UserProfileContentTotalGetReqCtx : public nCaplink::HttpRequestContext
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
            void setParent(nCaplink::UserProfileContentTotalGetReqCtx* parent);
            virtual void fieldName(MT_CTSTR chars, const u32 length);  // vtable slot 6
            virtual void string(MT_CTSTR chars, const u32 length);  // vtable slot 7
            virtual void number(u64 value);  // vtable slot 8
            virtual void number(s64 value);  // vtable slot 9
            virtual void number(f64 value);  // vtable slot 10
        private:
            bool mbTotal;  // offset: 0x9
            bool mbCode;  // offset: 0xa
            bool mbDetailMessage;  // offset: 0xb
            nCaplink::UserProfileContentTotalGetReqCtx* mpParent;  // offset: 0x10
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
        UserProfileContentTotalGetReqCtx();
        UserProfileContentTotalGetReqCtx(MT_CTSTR unique_id);
        virtual void update();  // vtable slot 8
        virtual void request();  // vtable slot 9
        void setTotal(s32 total);
    private:
        MtString mUniqueId;  // offset: 0x68
        s32 mTotal;  // offset: 0x70
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline nCaplink::UserProfileContentTotalGetAns::UserProfileContentTotalGetAns() {
}

inline void* nCaplink::UserProfileContentTotalGetReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::UserProfileContentTotalGetReqCtx::UserProfileContentTotalGetReqCtx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void nCaplink::UserProfileContentTotalGetAns::setUserProfileContentTotal(s32 total) {
    mTotal = total;
}

inline nCaplink::UserProfileContentTotalGetReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void nCaplink::UserProfileContentTotalGetReqCtx::JsonParser::setParent(nCaplink::UserProfileContentTotalGetReqCtx* parent) {
    mpParent = parent;
}

inline void* nCaplink::UserProfileContentTotalGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::UserProfileContentTotalGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::UserProfileContentTotalGetReqCtx::DTI.::MtDTI::mID);
}

inline void nCaplink::UserProfileContentTotalGetReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::UserProfileContentTotalGetReqCtx::DTI)->memFree(p_addr);
}
