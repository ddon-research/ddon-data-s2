#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtString.h"
#include "cAIObject.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtStream;
class MtString;

// Declarations
class rAI;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class rAI : public cResource
{
public:
    class MyDTI;
    class TaskPerformanceInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class TaskPerformanceInfo : public cAIResource
    {
    public:
        class MyDTI;
        class LOD;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class LOD : public cAIResource
        {
        public:
            class MyDTI;
        public:
            class MyDTI : public MtDTI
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
            LOD(bool pm, f32 pi, u32 olmt);
            virtual ~LOD() {}
            virtual void createProperty(MtPropertyList& s);  // vtable slot 4
            void setEnablePerformanceManage(bool);
            bool enablePerformanceManage();
            void setPerformanceIndicator(f32);
            f32 getPerformanceIndicator();
            void setOverloadManageType(u32);
            u32 getOverloadManageType();
        private:
            bool mEnablePerformanceManage;  // offset: 0x8
            f32 mPerformanceIndicator;  // offset: 0xc
            u32 mOverloadManageType;  // offset: 0x10
        public:
            static MyDTI DTI;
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
        TaskPerformanceInfo();
        virtual ~TaskPerformanceInfo();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void setDTIName(MT_CTSTR);
        MT_CTSTR getDTIName();
        void setPerformanceIndicator(f32);
        f32 getPerformanceIndicator();
        void setAllowTime(f32);
        f32 getAllowTime();
        void setOverloadManageType(u32);
        u32 getOverloadManageType();
        bool createLODList(u32 num);
        LOD* getLOD(u32 level);
        void setLOD(LOD* pLod, u32 level);
        LOD* createLOD(u32 level);
        u32 getLODNum();
    private:
        void setName(MtString&);
        void destroyLODList();
        void setLODNum(u32 num);
    private:
        MtString mDTIName;  // offset: 0x8
        u32 mOverloadManageType;  // offset: 0x10
        f32 mPerformanceIndicator;  // offset: 0x14
        f32 mAllowTime;  // offset: 0x18
        u32 mLODNum;  // offset: 0x1c
        LOD* * mpLODList;  // offset: 0x20
    public:
        static MyDTI DTI;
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
    rAI();
    virtual ~rAI();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual void clear();  // vtable slot 15
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool createTaskPerformanceInfoList(u32 num);
    TaskPerformanceInfo* getTaskPerformanceInfo(u32 index);
    TaskPerformanceInfo* createTaskPerformanceInfo(u32 index);
    u32 getTaskPerformanceInfoNum();
    void setTaskPerformanceIndicator(f32);
    f32 getTaskPerformanceIndicator();
protected:
    void destroyTaskPerformanceInfoList();
    void setTaskPerformanceInfo(TaskPerformanceInfo* pInfo, u32 index);
    void setTaskPerformanceInfoNum(u32 num);
protected:
    u32 mTaskPerformanceInfoNum;  // offset: 0x70
    TaskPerformanceInfo* * mpTaskPerformanceInfoList;  // offset: 0x78
    f32 mTaskPerformanceIndicator;  // offset: 0x80
public:
    static const u32 DATA_VERSION = 1;
    static MyDTI DTI;
};

inline void* rAI::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAI::rAI() {
    this->mTaskPerformanceInfoNum = 0;
    this->mpTaskPerformanceInfoList = nullptr;
    this->::cResource::mAttr = 18;
}

inline u32 rAI::getTaskPerformanceInfoNum() {
    return this->mTaskPerformanceInfoNum;
}

inline void* rAI::TaskPerformanceInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAI::TaskPerformanceInfo::TaskPerformanceInfo() {
    this->mOverloadManageType = 0;
    this->mPerformanceIndicator = 1.0f;
    this->mAllowTime = 3.4028235e38f;
    this->mLODNum = 0;
    this->mpLODList = nullptr;
}

inline u32 rAI::TaskPerformanceInfo::getLODNum() {
    return this->mLODNum;
}

inline void* rAI::TaskPerformanceInfo::LOD::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rAI::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline rAI::TaskPerformanceInfo::LOD::LOD(bool pm, f32 pi, u32 olmt) {
    mEnablePerformanceManage = pm;
    mPerformanceIndicator = pi;
    mOverloadManageType = olmt;
}

inline MtAllocator* rAI::TaskPerformanceInfo::LOD::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rAI::TaskPerformanceInfo::LOD::DTI);
}

inline void* rAI::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAI::DTI)->memAlloc(sz, align, ::rAI::DTI.::MtDTI::mID);
}

inline void* rAI::TaskPerformanceInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAI::TaskPerformanceInfo::DTI)->memAlloc(sz, align, ::rAI::TaskPerformanceInfo::DTI.::MtDTI::mID);
}

inline void rAI::TaskPerformanceInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAI::TaskPerformanceInfo::DTI)->memFree(p_addr);
}

inline void rAI::TaskPerformanceInfo::LOD::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAI::TaskPerformanceInfo::LOD::DTI)->memFree(p_addr);
}
