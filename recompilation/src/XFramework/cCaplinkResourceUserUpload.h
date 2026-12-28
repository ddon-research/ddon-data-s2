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
namespace nCaplink { class ResourceUserUploadAns; }
namespace nCaplink { class ResourceUserUploadReqCtx; }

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
    class ResourceUserUploadAns : public nCaplink::ContextListener
    {
    public:
        ResourceUserUploadAns();
        virtual void init();  // vtable slot 6
        s32 getResourceId() const;
        MT_CTSTR getResourceUrl() const;
        void setResourceId(s32 resource_id);
        void setResourceUrl(MT_CTSTR resource_url);
    private:
        s32 mResourceId;  // offset: 0x20
        MtString mResourceUrl;  // offset: 0x28
    };
}  // namespace nCaplink

namespace nCaplink {
    class ResourceUserUploadReqCtx : public nCaplink::HttpRequestContext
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
            void setParent(nCaplink::ResourceUserUploadReqCtx* parent);
            virtual void fieldName(MT_CTSTR chars, const u32 length);  // vtable slot 6
            virtual void string(MT_CTSTR chars, const u32 length);  // vtable slot 7
            virtual void number(u64 value);  // vtable slot 8
            virtual void number(s64 value);  // vtable slot 9
            virtual void number(f64 value);  // vtable slot 10
        private:
            bool mbResourceId;  // offset: 0x9
            bool mbResourceUrl;  // offset: 0xa
            bool mbCode;  // offset: 0xb
            bool mbDetailMessage;  // offset: 0xc
            nCaplink::ResourceUserUploadReqCtx* mpParent;  // offset: 0x10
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
        ResourceUserUploadReqCtx();
        ResourceUserUploadReqCtx(s8 resource_type, MT_CTSTR data);
        virtual void update();  // vtable slot 8
        virtual void request();  // vtable slot 9
        void setResourceId(s32 resource_id);
        void setResourceUrl(MT_CTSTR resource_url);
    private:
        s8 mResourceType;  // offset: 0x68
        MtString mData;  // offset: 0x70
        s32 mResourceId;  // offset: 0x78
        MtString mResourceUrl;  // offset: 0x80
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::ResourceUserUploadReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::ResourceUserUploadReqCtx::ResourceUserUploadReqCtx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void nCaplink::ResourceUserUploadAns::setResourceId(s32 resource_id) {
    mResourceId = resource_id;
}

inline void nCaplink::ResourceUserUploadAns::setResourceUrl(MT_CTSTR resource_url) {
    mResourceUrl = resource_url;
}

inline void nCaplink::ResourceUserUploadReqCtx::setResourceUrl(MT_CTSTR resource_url) {
    mResourceUrl = resource_url;
}

inline nCaplink::ResourceUserUploadReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void nCaplink::ResourceUserUploadReqCtx::JsonParser::setParent(nCaplink::ResourceUserUploadReqCtx* parent) {
    mpParent = parent;
}

inline void* nCaplink::ResourceUserUploadReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ResourceUserUploadReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ResourceUserUploadReqCtx::DTI.::MtDTI::mID);
}

inline void nCaplink::ResourceUserUploadReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::ResourceUserUploadReqCtx::DTI)->memFree(p_addr);
}
