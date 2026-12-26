#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "nCastUtility.h"
#include "nShlBase.h"
#include "sUnitManager.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class cCustomShlLimit;
class cShlLimit;
class rCustimShlLimit;
class rShlLimit;
class rShlParamList;
class uDDOModel;
class uShlBase;

// Declarations
class sShlManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class sShlManager : public sUnitManager
{
public:
    enum
    {
        SHL_CNT_MENBER_NUM = 15,
    };
public:
    class MyDTI;
    class cShlLimitCtrl;
    class cShlLimitCnt;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cShlLimitCtrl : public MtObject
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
        cShlLimitCtrl();
        virtual ~cShlLimitCtrl();
    public:
        uShlBase* mpShl;  // offset: 0x8
        nShlBase::LIMIT_ID mLimitId;  // offset: 0x10
        static MyDTI DTI;
    };
public:
    class cShlLimitCnt : public MtObject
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
        cShlLimitCnt();
        virtual ~cShlLimitCnt();
    public:
        uDDOModel* mpOwner;  // offset: 0x8
        u32 mShlCnt;  // offset: 0x10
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
    sShlManager();
    virtual ~sShlManager();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 7
    static sShlManager* getInstance();
    estUnitType<uDDOModel, void> createUnit(rShlParamList* pr, s32 group, s32 index, u32 unique_id, uDDOModel* pOwner, uDDOModel* pCpOwner, bool isOnline);
    u32 getShlUniqueId();
    void releaseResource();
private:
    void moveShlLimit();
    bool checkFollowLimitCount(uDDOModel* pOwner);
    bool checkShlLimitCount(cShlLimit* pLimit, uDDOModel* pOwner);
    void clearLimitCount();
    void killLimitShl(cShlLimit* pLimit, uDDOModel* pOwner, MtTypedArray<uShlBase> ar);
    void progCustomLimit(cCustomShlLimit* pLimit, uShlBase* pAddShl, MtTypedArray<uShlBase> ar);
    bool checkCustomShlLimitId(uShlBase* pShl, s32 limit_id);
public:
    rShlParamList* createShlParamList(MT_CTSTR relativePath, u32 groupNo);
    void makeArcPath(MT_CHAR* outPath, MT_CTSTR resPath, u32 groupNo);
    void makeArcPathFromFullPath(MT_CHAR* outPath, MT_CTSTR fullPath, u32 groupNo);
    void makeAltPath(MT_CHAR* outPath, MT_CTSTR resPath, u32 groupNo);
    void makeAltPathFromFullPath(MT_CHAR* outPath, MT_CTSTR fullPath, u32 groupNo);
    void makeSearchNameShlParamList(MT_CHAR* outName);
    void makeSearchNameEpvCom(MT_CHAR* outName);
    void makeSearchNameSeCom(MT_CHAR* outName);
    void makeSearchNameEpvGr(MT_CHAR* outName, u32 no);
    void makeSearchNameSeGr(MT_CHAR* outName, u32 no);
    void makeSearchNameColGr(MT_CHAR* outName);
    void makeSearchNameModelIn(MT_CHAR* outName, u32 index);
    void searchShlFromShlId(nShlBase::SHL_ID id, MtTypedArray<uShlBase>* pAr, uDDOModel* pOwner);
    void createShlLimitResource();
    void deleteShlFromOwner(uDDOModel* pOwner);
private:
    rShlLimit* mprShlLimit;  // offset: 0xa0
    rCustimShlLimit* mprCustomShlLimit;  // offset: 0xa8
    u32 mShlShotCnt[8];  // offset: 0xb0
    MtTypedArray<cShlLimitCtrl> mLimitShlArray;  // offset: 0xd0
    cShlLimitCnt mShlLimitCount[15];  // offset: 0xf0
    static sShlManager* mpInstance;
public:
    static MyDTI DTI;
};

inline void* sShlManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sShlManager* sShlManager::getInstance() {
    return ::sShlManager::mpInstance;
}

inline void sShlManager::clearLimitCount() {
    this->mShlLimitCount[0].mShlCnt = 0;
    this->mShlLimitCount[0].mpOwner = nullptr;
    this->mShlLimitCount[1].mShlCnt = 0;
    this->mShlLimitCount[1].mpOwner = nullptr;
    this->mShlLimitCount[2].mShlCnt = 0;
    this->mShlLimitCount[2].mpOwner = nullptr;
    this->mShlLimitCount[3].mShlCnt = 0;
    this->mShlLimitCount[3].mpOwner = nullptr;
    this->mShlLimitCount[4].mShlCnt = 0;
    this->mShlLimitCount[4].mpOwner = nullptr;
    this->mShlLimitCount[5].mShlCnt = 0;
    this->mShlLimitCount[5].mpOwner = nullptr;
    this->mShlLimitCount[6].mShlCnt = 0;
    this->mShlLimitCount[6].mpOwner = nullptr;
    this->mShlLimitCount[7].mShlCnt = 0;
    this->mShlLimitCount[7].mpOwner = nullptr;
    this->mShlLimitCount[8].mShlCnt = 0;
    this->mShlLimitCount[8].mpOwner = nullptr;
    this->mShlLimitCount[9].mShlCnt = 0;
    this->mShlLimitCount[9].mpOwner = nullptr;
    this->mShlLimitCount[10].mShlCnt = 0;
    this->mShlLimitCount[10].mpOwner = nullptr;
    this->mShlLimitCount[11].mShlCnt = 0;
    this->mShlLimitCount[11].mpOwner = nullptr;
    this->mShlLimitCount[12].mShlCnt = 0;
    this->mShlLimitCount[12].mpOwner = nullptr;
    this->mShlLimitCount[13].mShlCnt = 0;
    this->mShlLimitCount[13].mpOwner = nullptr;
    this->mShlLimitCount[14].mShlCnt = 0;
    this->mShlLimitCount[14].mpOwner = nullptr;
}

inline void* sShlManager::cShlLimitCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sShlManager::cShlLimitCtrl::cShlLimitCtrl() {
    this->mpShl = nullptr;
    this->mLimitId = static_cast<nShlBase::LIMIT_ID>(-1);
}

inline sShlManager::cShlLimitCtrl::~cShlLimitCtrl() {
    return;
}

inline void* sShlManager::cShlLimitCnt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sShlManager::cShlLimitCnt::cShlLimitCnt() {
    this->mpOwner = nullptr;
    this->mShlCnt = 0;
}

inline sShlManager::cShlLimitCnt::~cShlLimitCnt() {
    return;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* sShlManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sShlManager::DTI);
}

inline void sShlManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sShlManager::DTI)->memFree(p_addr);
}

inline void* sShlManager::cShlLimitCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sShlManager::cShlLimitCtrl::DTI)->memAlloc(sz, align, ::sShlManager::cShlLimitCtrl::DTI.::MtDTI::getID());
}

inline void sShlManager::cShlLimitCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sShlManager::cShlLimitCtrl::DTI)->memFree(p_addr);
}

inline void* sShlManager::cShlLimitCnt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sShlManager::cShlLimitCnt::DTI)->memAlloc(sz, align, ::sShlManager::cShlLimitCnt::DTI.::MtDTI::getID());
}

inline void sShlManager::cShlLimitCnt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sShlManager::cShlLimitCnt::DTI)->memFree(p_addr);
}
