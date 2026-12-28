#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtNetRanking.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtNetSessionInfo;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
namespace nNetwork { class SessionDatabase; }

// Declarations
namespace nNetwork { class ScoreOptionPtr; }
namespace nNetwork { class SearchFilterListPtr; }
namespace nNetwork { class SearchFilterPtr; }
namespace nNetwork { class SearchKeyListPtr; }
namespace nNetwork { class SearchKeyPtr; }
namespace nNetwork { class SearchResultListPtr; }
namespace nNetwork { class SearchResultPtr; }
namespace nNetwork { class SessionBinaryPtr; }
namespace nNetwork { class SessionInfoPtr; }
namespace nNetwork { class UpdaterPtr; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nNetwork {
    class ScoreOptionPtr : public ::MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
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
        ScoreOptionPtr();
        ScoreOptionPtr(MtNetRanking::ScoreOption& o);
        virtual ~ScoreOptionPtr() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    private:
        MtNetRanking::ScoreOption* mpScoreOption;  // offset: 0x8
    public:
        static MyDTI DTI;
    };
}  // namespace nNetwork

namespace nNetwork {
    class SearchKeyPtr : public ::MtObject
    {
        friend class nNetwork::SearchFilterListPtr;
        friend class nNetwork::SearchKeyListPtr;
        friend class nNetwork::SearchResultListPtr;
        friend class nNetwork::SessionInfoPtr;
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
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
        SearchKeyPtr();
        virtual ~SearchKeyPtr() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void init(MtNetSessionInfo::SearchKey& key);
        void exportString(MtString& str);
        void trace();
    private:
        MtNetSessionInfo::SearchKey* mpKey;  // offset: 0x8
    public:
        static MyDTI DTI;
    };
}  // namespace nNetwork

namespace nNetwork {
    class SessionBinaryPtr : public ::MtObject
    {
        friend class nNetwork::SearchResultListPtr;
        friend class nNetwork::SessionInfoPtr;
    public:
        SessionBinaryPtr();
        SessionBinaryPtr(MtNetSessionInfo::Binary& bin);
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void exportHex(MtString& str);
        void importHex(MtString& str);
        void exportString(MtString& str);
    private:
        MtNetSessionInfo::Binary* mpBinary;  // offset: 0x8
    };
}  // namespace nNetwork

namespace nNetwork {
    class UpdaterPtr : public ::MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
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
        UpdaterPtr();
        UpdaterPtr(MtNetRanking::Updater& u);
        virtual ~UpdaterPtr() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        const MtNetRanking::Updater* getUpdater() const;
        MtNetRanking::Updater* getUpdater();
    private:
        MtNetRanking::Updater* const mpUpdater;  // offset: 0x8
        nNetwork::ScoreOptionPtr mScoreOptionPtr[8];  // offset: 0x10
    public:
        static MyDTI DTI;
    };
}  // namespace nNetwork

namespace nNetwork {
    class SearchFilterPtr : public ::MtObject
    {
        friend class nNetwork::SearchFilterListPtr;
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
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
        SearchFilterPtr();
        virtual ~SearchFilterPtr() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void init(MtNetSession::SearchKeyFilter& filter);
        void exportString(MtString& str);
        void trace();
    private:
        MtNetSession::SearchKeyFilter* mpFilter;  // offset: 0x8
        nNetwork::SearchKeyPtr mKey;  // offset: 0x10
    public:
        static MyDTI DTI;
    };
}  // namespace nNetwork

namespace nNetwork {
    class SearchKeyListPtr : public ::MtObject
    {
        friend class nNetwork::SearchResultListPtr;
        friend class nNetwork::SessionInfoPtr;
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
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
        SearchKeyListPtr();
        virtual ~SearchKeyListPtr() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        const MtNetSessionInfo::SearchKeyList* getSearchKeyList() const;
        void init(MtNetSessionInfo::SearchKeyList& list);
        void exportString(MtString& str);
        void trace();
    private:
        MtNetSessionInfo::SearchKeyList* mpSearchKeyList;  // offset: 0x8
        nNetwork::SearchKeyPtr mList[8];  // offset: 0x10
    public:
        static MyDTI DTI;
    };
}  // namespace nNetwork

namespace nNetwork {
    class SessionInfoPtr : public ::MtObject
    {
        friend class nNetwork::SearchResultListPtr;
    public:
        SessionInfoPtr();
        virtual ~SessionInfoPtr() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void init(MtNetSessionInfo& info);
    private:
        MtNetSessionInfo* mpSessionInfo;  // offset: 0x8
        nNetwork::SearchKeyListPtr mList;  // offset: 0x10
        nNetwork::SessionBinaryPtr mBinary;  // offset: 0xa0
    };
}  // namespace nNetwork

namespace nNetwork {
    class SearchFilterListPtr : public ::MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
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
        SearchFilterListPtr();
        virtual ~SearchFilterListPtr() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        const MtNetSession::SearchKeyFilterList* getFilterList() const;
        void init(MtNetSession::SearchKeyFilterList& list);
        void exportString(MtString& str);
        void trace();
    private:
        MtNetSession::SearchKeyFilterList* mpList;  // offset: 0x8
        nNetwork::SearchFilterPtr mList[8];  // offset: 0x10
    public:
        static MyDTI DTI;
    };
}  // namespace nNetwork

namespace nNetwork {
    class SearchResultPtr : public ::MtObject
    {
        friend class nNetwork::SearchResultListPtr;
        friend class nNetwork::SessionDatabase;
    public:
        SearchResultPtr();
        virtual ~SearchResultPtr() {}
        void setPing(MtNetSession::Ping* ping);
        const MtNetSession::Ping* getPing() const;
        void setBinary(MtNetSessionInfo::Binary* binary);
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void init(MtNetSession::SearchResult& result);
    private:
        MtNetSession::SearchResult* mpSearchResult;  // offset: 0x8
        nNetwork::SessionInfoPtr mInfo;  // offset: 0x10
        MT_CTSTR mName;  // offset: 0xc0
        MtNetSession::Ping mPing;  // offset: 0xc8
    };
}  // namespace nNetwork

namespace nNetwork {
    class SearchResultListPtr : public ::MtObject
    {
        friend class nNetwork::SessionDatabase;
    public:
        SearchResultListPtr();
        virtual ~SearchResultListPtr() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        u32 getNum() const;
        void setNum(u32 num);
        nNetwork::SearchResultPtr* getSearchResultPtr(u32 index);
        const nNetwork::SearchResultPtr* getSearchResultPtr(u32) const;
        void setSearchResultPtr(nNetwork::SearchResultPtr* pptr, u32 index);
        void init(MtNetSession::SearchResultList& list);
    private:
        MtNetSession::SearchResultList* mpSearchResultList;  // offset: 0x8
        nNetwork::SearchResultPtr mResult[32];  // offset: 0x10
    };
}  // namespace nNetwork

inline void* nNetwork::ScoreOptionPtr::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetwork::ScoreOptionPtr::ScoreOptionPtr() {
    this->mpScoreOption = nullptr;
}

inline void* nNetwork::SearchFilterListPtr::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nNetwork::SearchFilterPtr::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nNetwork::SearchKeyListPtr::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nNetwork::SearchKeyPtr::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetwork::SearchKeyPtr::SearchKeyPtr() {
    this->mpKey = nullptr;
}

inline void* nNetwork::UpdaterPtr::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline nNetwork::SearchFilterListPtr::SearchFilterListPtr() : mpList(nullptr) {
}

inline nNetwork::SearchFilterPtr::SearchFilterPtr() : mpFilter(nullptr) {
}

inline nNetwork::SearchKeyListPtr::SearchKeyListPtr() : mpSearchKeyList(nullptr) {
}

inline nNetwork::SearchResultListPtr::SearchResultListPtr() : mpSearchResultList(nullptr) {
    // unproven
}

inline nNetwork::SearchResultPtr::SearchResultPtr() : mpSearchResult(nullptr) {
    // unproven
    mPing.mRtt = 0;
}

inline nNetwork::SessionBinaryPtr::SessionBinaryPtr() {
    // unproven
    mpBinary = nullptr;
}

inline nNetwork::SessionBinaryPtr::SessionBinaryPtr(MtNetSessionInfo::Binary& bin) {
    // unproven
    mpBinary = &bin;
}

inline nNetwork::SessionInfoPtr::SessionInfoPtr() : mpSessionInfo(nullptr) {
    // unproven
}

inline nNetwork::UpdaterPtr::UpdaterPtr() : mpUpdater(nullptr) {
    // unproven
}

inline MtAllocator* nNetwork::UpdaterPtr::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nNetwork::UpdaterPtr::DTI);
}

inline void* nNetwork::ScoreOptionPtr::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::ScoreOptionPtr::DTI)->memAlloc(sz, align, ::nNetwork::ScoreOptionPtr::DTI.::MtDTI::mID);
}

inline void nNetwork::ScoreOptionPtr::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::ScoreOptionPtr::DTI)->memFree(p_addr);
}

inline void nNetwork::SearchFilterListPtr::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::SearchFilterListPtr::DTI)->memFree(p_addr);
}

inline void nNetwork::SearchFilterPtr::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::SearchFilterPtr::DTI)->memFree(p_addr);
}

inline void nNetwork::SearchKeyListPtr::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::SearchKeyListPtr::DTI)->memFree(p_addr);
}

inline void* nNetwork::SearchKeyPtr::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::SearchKeyPtr::DTI)->memAlloc(sz, align, ::nNetwork::SearchKeyPtr::DTI.::MtDTI::mID);
}

inline void nNetwork::SearchKeyPtr::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::SearchKeyPtr::DTI)->memFree(p_addr);
}

inline void nNetwork::UpdaterPtr::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::UpdaterPtr::DTI)->memFree(p_addr);
}
