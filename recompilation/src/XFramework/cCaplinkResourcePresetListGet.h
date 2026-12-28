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
namespace nCaplink { class cResourceInfo; }
class sCaplinkManager;

// Declarations
namespace nCaplink { class ResourcePresetListGetAns; }
namespace nCaplink { class ResourcePresetListGetReqCtx; }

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
    class ResourcePresetListGetAns : public nCaplink::ContextListener
    {
        friend class ::sCaplinkManager;
    public:
        ResourcePresetListGetAns();
        virtual void init();  // vtable slot 6
        void setTotal(s32 total);
        void setResourceInfoTbl(MtArray& entry_list);
        s32 getTotal() const;
        u32 getCount() const;
        nCaplink::cResourceInfo* getResourceInfo(s32 index) const;
    private:
        s32 mTotal;  // offset: 0x20
        MtArray mResourceInfoTbl;  // offset: 0x28
    };
}  // namespace nCaplink

namespace nCaplink {
    class ResourcePresetListGetReqCtx : public nCaplink::HttpRequestContext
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
            void setParent(nCaplink::ResourcePresetListGetReqCtx* parent);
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
            bool mbResourceId;  // offset: 0xb
            bool mbResourceCategoryId;  // offset: 0xc
            bool mbResourceType;  // offset: 0xd
            bool mbResourceTag;  // offset: 0xe
            bool mbResourceUrl;  // offset: 0xf
            bool mbAlive;  // offset: 0x10
            bool mbCode;  // offset: 0x11
            bool mbDetailMessage;  // offset: 0x12
            s32 mResourceId;  // offset: 0x14
            s32 mResourceCategoryId;  // offset: 0x18
            s8 mResourceType;  // offset: 0x1c
            MtString mResourceTag;  // offset: 0x20
            MtString mResourceUrl;  // offset: 0x28
            s8 mAlive;  // offset: 0x30
            nCaplink::ResourcePresetListGetReqCtx* mpParent;  // offset: 0x38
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
        ResourcePresetListGetReqCtx();
        ResourcePresetListGetReqCtx(s8 resource_type, s32 offset, s32 count);
        virtual void update();  // vtable slot 8
        virtual void request();  // vtable slot 9
        void setTotal(s32 total);
        void addResourceInfo(nCaplink::cResourceInfo* info);
    private:
        s8 mResourceType;  // offset: 0x68
        s32 mOffset;  // offset: 0x6c
        s32 mCount;  // offset: 0x70
        s32 mTotal;  // offset: 0x74
        MtArray mResourceInfoTbl;  // offset: 0x78
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::ResourcePresetListGetReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCaplink::ResourcePresetListGetReqCtx::ResourcePresetListGetReqCtx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "cCaplinkDataDef.h"

inline u32 nCaplink::ResourcePresetListGetAns::getCount() const {
    return mResourceInfoTbl.length();
}

inline nCaplink::cResourceInfo* nCaplink::ResourcePresetListGetAns::getResourceInfo(s32 index) const {
    return static_cast<nCaplink::cResourceInfo*>(mResourceInfoTbl.at(index));
}

__attribute__((used)) inline void nCaplink::ResourcePresetListGetAns::init() {
    nCaplink::ContextListener::init();
    mResourceInfoTbl.setAutoDelete(true);
    mResourceInfoTbl.deleteAll(true);
}

inline void nCaplink::ResourcePresetListGetAns::setResourceInfoTbl(MtArray& entry_list) {
    for (u32 i = 0; i < entry_list.length(); i++) {
        nCaplink::cResourceInfo* info = new (16u) nCaplink::cResourceInfo(*static_cast<nCaplink::cResourceInfo*>(entry_list[i]));
        if (info != nullptr) {
            mResourceInfoTbl.add(info);
        }
    }
}

inline void nCaplink::ResourcePresetListGetAns::setTotal(s32 total) {
    mTotal = total;
}

inline nCaplink::ResourcePresetListGetReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void nCaplink::ResourcePresetListGetReqCtx::JsonParser::setParent(nCaplink::ResourcePresetListGetReqCtx* parent) {
    mpParent = parent;
    mbArray = false;
}

inline void nCaplink::ResourcePresetListGetReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::ResourcePresetListGetReqCtx::DTI)->memFree(p_addr);
}
