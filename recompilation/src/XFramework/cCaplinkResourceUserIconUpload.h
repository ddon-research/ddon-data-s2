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
namespace nCaplink { class ResourceUserIconUploadAns; }
namespace nCaplink { class ResourceUserIconUploadReqCtx; }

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
    class ResourceUserIconUploadAns : public nCaplink::ContextListener
    {
    public:
        ResourceUserIconUploadAns();
        virtual void init();  // vtable slot 6
        s32 getIconId() const;
        MT_CTSTR getIconUrl() const;
        s32 getIcon_s_Id() const;
        MT_CTSTR getIcon_s_Url() const;
        void setIconId(s32 icon_id);
        void setIconUrl(MT_CTSTR icon_url);
        void setIcon_s_Id(s32 icon_s_id);
        void setIcon_s_Url(MT_CTSTR icon_s_url);
    private:
        s32 mIconId;  // offset: 0x20
        MtString mIconUrl;  // offset: 0x28
        s32 mIcon_s_Id;  // offset: 0x30
        MtString mIcon_s_Url;  // offset: 0x38
    };
}  // namespace nCaplink

namespace nCaplink {
    class ResourceUserIconUploadReqCtx : public nCaplink::HttpRequestContext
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
            void setParent(nCaplink::ResourceUserIconUploadReqCtx* parent);
            virtual void fieldName(MT_CTSTR chars, const u32 length);  // vtable slot 6
            virtual void string(MT_CTSTR chars, const u32 length);  // vtable slot 7
            virtual void number(u64 value);  // vtable slot 8
            virtual void number(s64 value);  // vtable slot 9
            virtual void number(f64 value);  // vtable slot 10
        private:
            bool mbIconId;  // offset: 0x9
            bool mbIconUrl;  // offset: 0xa
            bool mbIcon_s_Id;  // offset: 0xb
            bool mbIcon_s_Url;  // offset: 0xc
            bool mbCode;  // offset: 0xd
            bool mbDetailMessage;  // offset: 0xe
            nCaplink::ResourceUserIconUploadReqCtx* mpParent;  // offset: 0x10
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
        ResourceUserIconUploadReqCtx();
        ResourceUserIconUploadReqCtx(MT_CTSTR data, MT_CTSTR data_s);
        virtual void update();  // vtable slot 8
        virtual void request();  // vtable slot 9
        void setIconId(s32 icon_id);
        void setIconUrl(MT_CTSTR icon_url);
        void setIcon_s_Id(s32 icon_s_id);
        void setIcon_s_Url(MT_CTSTR icon_s_url);
    private:
        MtString mData;  // offset: 0x68
        MtString mData_s;  // offset: 0x70
        s32 mIconId;  // offset: 0x78
        MtString mIconUrl;  // offset: 0x80
        s32 mIcon_s_Id;  // offset: 0x88
        MtString mIcon_s_Url;  // offset: 0x90
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::ResourceUserIconUploadReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::ResourceUserIconUploadReqCtx::ResourceUserIconUploadReqCtx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void nCaplink::ResourceUserIconUploadAns::setIconId(s32 icon_id) {
    mIconId = icon_id;
}

inline void nCaplink::ResourceUserIconUploadAns::setIconUrl(MT_CTSTR icon_url) {
    mIconUrl = icon_url;
}

inline void nCaplink::ResourceUserIconUploadAns::setIcon_s_Id(s32 icon_s_id) {
    mIcon_s_Id = icon_s_id;
}

inline void nCaplink::ResourceUserIconUploadAns::setIcon_s_Url(MT_CTSTR icon_s_url) {
    mIcon_s_Url = icon_s_url;
}

inline void nCaplink::ResourceUserIconUploadReqCtx::setIconUrl(MT_CTSTR icon_url) {
    mIconUrl = icon_url;
}

inline void nCaplink::ResourceUserIconUploadReqCtx::setIcon_s_Url(MT_CTSTR icon_s_url) {
    mIcon_s_Url = icon_s_url;
}

inline nCaplink::ResourceUserIconUploadReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void nCaplink::ResourceUserIconUploadReqCtx::JsonParser::setParent(nCaplink::ResourceUserIconUploadReqCtx* parent) {
    mpParent = parent;
}

inline void* nCaplink::ResourceUserIconUploadReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ResourceUserIconUploadReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ResourceUserIconUploadReqCtx::DTI.::MtDTI::mID);
}

inline void nCaplink::ResourceUserIconUploadReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::ResourceUserIconUploadReqCtx::DTI)->memFree(p_addr);
}
