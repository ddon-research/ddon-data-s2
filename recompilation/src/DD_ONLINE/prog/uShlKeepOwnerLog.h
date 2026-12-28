#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "uShlBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
class cDraw;
class cShlParamBakuensen;
class uDDOModel;
class uShlBakuensen;

namespace nShlKeepLog {
    enum KEEP_LOG_PHASE
    {
        MODE_INVALID = 0,
        MODE_STOP = 1,
        MODE_KEEP_LOG = 2,
        MODE_END = 3,
        MODE_NUM = 4,
    };
}  // namespace nShlKeepLog

// Declarations
class cShlLogNode;
class cShlParamKeepLog;
class uShlKeepOwnerLog;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class cShlLogNode : public MtObject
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
    cShlLogNode();
    virtual ~cShlLogNode();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void updatePtr();  // vtable slot 6
    virtual void updateEfcHandle() {}  // vtable slot 7
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 8
    void setPos(const MtVector3&);
    void setDir(const MtVector3&);
    void setOwnerUnit(uDDOModel* pModel, uShlKeepOwnerLog* pOwnerShl);
    virtual void init();  // vtable slot 9
    virtual void final();  // vtable slot 10
    virtual void keepLog();  // vtable slot 11
    const MtVector3& getPos() const;
    const MtVector3& getDir() const;
protected:
    MtVector3 mPos;  // offset: 0x10
    MtVector3 mDir;  // offset: 0x20
    uDDOModel* mpModel;  // offset: 0x30
    uShlKeepOwnerLog* mpOwnerShl;  // offset: 0x38
public:
    static MyDTI DTI;
};

class cShlParamKeepLog : public cShlParamBase
{
    friend class cShlParamBakuensen;
    friend class uShlKeepOwnerLog;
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
    virtual MtDTI& getShlDTI() const;  // vtable slot 6
    cShlParamKeepLog();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void copy(const cShlParamBase* pParamBase);  // vtable slot 11
private:
    u32 mLogOptionFlag;  // offset: 0x160
    u32 mLogNodeNumMax;  // offset: 0x164
    u32 mExecuteAttrFlag;  // offset: 0x168
    f32 mExeLogTime;  // offset: 0x16c
    f32 mExeLogDistance;  // offset: 0x170
    u32 mWaitAttrFlag;  // offset: 0x174
    u64 mWaitObjStatus;  // offset: 0x178
public:
    static MyDTI DTI;
};

class uShlKeepOwnerLog : public uShlBase
{
    friend class uShlBakuensen;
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
    const cShlParamKeepLog* getShlParam() const;
    virtual const MtDTI* getLogNodeDTI() = 0;  // vtable slot 186
    uShlKeepOwnerLog();
    virtual ~uShlKeepOwnerLog();
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    virtual void updateEfcHandle();  // vtable slot 58
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
protected:
    virtual void initSub();  // vtable slot 177
    virtual void updateSub();  // vtable slot 175
    void changeLogPhase(nShlKeepLog::KEEP_LOG_PHASE phase);
    void addLogNode();
    cShlLogNode* findTopNode();
    void eraseTopNode();
    cShlLogNode* findLastNode();
    void eraseLastNode();
private:
    void updateLog();
    bool isLogAble();
    void checkLogExecute();
    bool checkLogWait();
    void resetLogParam();
    void requestTrace();
    void clearRequestTrace();
    bool isLogOptionOn(u32 option);
    bool isExecuteAttrOn(u32 attr);
    bool isWaitAttrOn(u32 attr);
protected:
    MtTypedArray<cShlLogNode> mLogNodeArray;  // offset: 0x2ab0
private:
    nShlKeepLog::KEEP_LOG_PHASE mLogPhase;  // offset: 0x2ad0
    f32 mKeepLogTimer;  // offset: 0x2ad4
    MtVector3 mKeepLogPosLast;  // offset: 0x2ae0
    bool mIsKeepLogReqest;  // offset: 0x2af0
public:
    static MyDTI DTI;
};

inline void* cShlLogNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cShlParamKeepLog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uShlKeepOwnerLog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uShlKeepOwnerLog::requestTrace() {
    this->mIsKeepLogReqest = true;
}

inline void uShlKeepOwnerLog::clearRequestTrace() {
    this->mIsKeepLogReqest = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline const MtVector3& cShlLogNode::getPos() const {
    return mPos;
}

inline void* cShlLogNode::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cShlLogNode::DTI)->memAlloc(sz, align, ::cShlLogNode::DTI.::MtDTI::getID());
}

inline void cShlLogNode::setOwnerUnit(uDDOModel* pModel, uShlKeepOwnerLog* pOwnerShl) {
    mpModel = pModel;
    mpOwnerShl = pOwnerShl;
}

inline void uShlKeepOwnerLog::checkLogExecute() {
    bool isTraceExecute = false;
    if (mIsKeepLogReqest) {
        if (isLogAble()) {
            isTraceExecute = true;
        }
    }
    if (isTraceExecute) {
        addLogNode();
        resetLogParam();
    }
    clearRequestTrace();
}

inline bool uShlKeepOwnerLog::checkLogWait() {
    bool isTraceWait = false;
    if (isWaitAttrOn(1)) {
        u64 ownerOST = mpOwner->getObjStatus();
        u64 checkOST = getShlParam()->mWaitObjStatus;
        if ((ownerOST & checkOST) != 0) {
            isTraceWait = true;
        }
    }
    return isTraceWait;
}

inline void uShlKeepOwnerLog::eraseTopNode() {
    if (mLogNodeArray.length() != 0) {
        mLogNodeArray.erase(0);
    }
}

inline bool uShlKeepOwnerLog::isExecuteAttrOn(u32 attr) {
    u32 exeAttr = getShlParam()->mExecuteAttrFlag;
    return (exeAttr & attr) != 0;
}

inline bool uShlKeepOwnerLog::isLogAble() {
    return !checkLogWait();
}

inline bool uShlKeepOwnerLog::isLogOptionOn(u32 option) {
    u32 LogOption = getShlParam()->mLogOptionFlag;
    return (LogOption & option) != 0;
}

inline bool uShlKeepOwnerLog::isWaitAttrOn(u32 attr) {
    u32 waitAttr = getShlParam()->mWaitAttrFlag;
    return (waitAttr & attr) != 0;
}

inline void uShlKeepOwnerLog::resetLogParam() {
    const cShlParamKeepLog* pParam = getShlParam();
    if (pParam == nullptr) {
        return;
    }
    if (mpOwner == nullptr) {
        return;
    }
    mKeepLogTimer = pParam->mExeLogTime;
    mKeepLogPosLast = mpOwner->mPos;
}

inline void uShlKeepOwnerLog::updateLog() {
    if (isExecuteAttrOn(1)) {
        mKeepLogTimer -= mpOwner->getDeltaTime();
        if (mKeepLogTimer < 0.0f) {
            requestTrace();
        }
    }
    if (isExecuteAttrOn(2)) {
        f32 moveDis = (mpOwner->mPos - mKeepLogPosLast).length();
        f32 traceDis = getShlParam()->mExeLogDistance;
        if (moveDis > traceDis) {
            requestTrace();
        }
    }
}

inline void cShlLogNode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cShlLogNode::DTI)->memFree(p_addr);
}

inline void* cShlParamKeepLog::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cShlParamKeepLog::DTI)->memAlloc(sz, align, ::cShlParamKeepLog::DTI.::MtDTI::getID());
}

inline void cShlParamKeepLog::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cShlParamKeepLog::DTI)->memFree(p_addr);
}

inline void uShlKeepOwnerLog::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uShlKeepOwnerLog::DTI)->memFree(p_addr);
}

inline const cShlParamKeepLog* uShlKeepOwnerLog::getShlParam() const {
    return static_cast<const cShlParamKeepLog*>(this->::uShlBase::mpShlParam2);
}
