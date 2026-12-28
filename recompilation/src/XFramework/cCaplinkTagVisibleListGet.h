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
namespace nCaplink { class cTagVisibleInfo; }

// Declarations
namespace nCaplink { class TagVisibleListGetAns; }
namespace nCaplink { class TagVisibleListGetReqCtx; }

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
    class TagVisibleListGetAns : public nCaplink::ContextListener
    {
    public:
        TagVisibleListGetAns();
        virtual void init();  // vtable slot 6
        void setTotal(s32 total);
        void setTagVisibleInfoTbl(MtArray& entry_list);
        u32 getTagVisibleTotal() const;
        u32 getTagVisibleCount() const;
        nCaplink::cTagVisibleInfo* getTagVisibleInfo(s32) const;
    private:
        s32 mTotal;  // offset: 0x20
        MtArray mTagVisibleInfoTbl;  // offset: 0x28
    };
}  // namespace nCaplink

namespace nCaplink {
    class TagVisibleListGetReqCtx : public nCaplink::HttpRequestContext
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
            void setParent(nCaplink::TagVisibleListGetReqCtx* parent);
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
            bool mbTagId;  // offset: 0xb
            bool mbTagName;  // offset: 0xc
            bool mbVisible;  // offset: 0xd
            bool mbCode;  // offset: 0xe
            bool mbDetailMessage;  // offset: 0xf
            s32 mTagId;  // offset: 0x10
            MtString mTagName;  // offset: 0x18
            s8 mVisible;  // offset: 0x20
            nCaplink::TagVisibleListGetReqCtx* mpParent;  // offset: 0x28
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
        TagVisibleListGetReqCtx();
        virtual void update();  // vtable slot 8
        virtual void request();  // vtable slot 9
        void setTotal(s32 total);
        void addTagVisibleInfo(nCaplink::cTagVisibleInfo* info);
    private:
        s32 mTotal;  // offset: 0x68
        MtArray mTagVisibleInfoTbl;  // offset: 0x70
    public:
        static MyDTI DTI;
    };
}  // namespace nCaplink

inline void* nCaplink::TagVisibleListGetReqCtx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "cCaplinkDataDef.h"

inline void nCaplink::TagVisibleListGetAns::setTagVisibleInfoTbl(MtArray& entry_list) {
    for (u32 i = 0; i < entry_list.length(); i++) {
        nCaplink::cTagVisibleInfo* entry = static_cast<nCaplink::cTagVisibleInfo*>(entry_list[i]);
        if (entry != nullptr) {
            nCaplink::cTagVisibleInfo* info = new (16u) nCaplink::cTagVisibleInfo(*entry);
            if (info != nullptr) {
                mTagVisibleInfoTbl.add(info);
            }
        }
    }
}

inline void nCaplink::TagVisibleListGetAns::setTotal(s32 total) {
    mTotal = total;
}

inline void nCaplink::TagVisibleListGetReqCtx::addTagVisibleInfo(nCaplink::cTagVisibleInfo* info) {
    // unproven
    mTagVisibleInfoTbl.add(info);
}

inline MtAllocator* nCaplink::TagVisibleListGetReqCtx::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nCaplink::TagVisibleListGetReqCtx::DTI);
}

inline nCaplink::TagVisibleListGetReqCtx::JsonParser::JsonParser() {
    // unproven
}

inline void nCaplink::TagVisibleListGetReqCtx::JsonParser::setParent(nCaplink::TagVisibleListGetReqCtx* parent) {
    mpParent = parent;
    mbArray = false;
}

inline void nCaplink::TagVisibleListGetReqCtx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCaplink::TagVisibleListGetReqCtx::DTI)->memFree(p_addr);
}
