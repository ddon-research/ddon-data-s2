#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtString.h"
#include "cAIObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtString;
class cAISvUserProcess;

// Declarations
class cAICopiableParameter;
class cAIUserProcess;
class cAIUserProcessCallback;
class cAIUserProcessContainer;
class cAIUserProcessReference;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cAICopiableParameter : public cAIResource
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
    cAICopiableParameter();
    virtual ~cAICopiableParameter() {}
    virtual void copy(cAICopiableParameter* pParam);  // vtable slot 6
public:
    static const u32 MD_ST_ACTIVE = 1;
    static const u32 MD_ST_COMMON_MASK = 65535;
    static MyDTI DTI;
};

class cAIUserProcess : public cAIObject
{
    friend class cAIUserProcessContainer;
public:
    enum EXAMINE_RESULT
    {
        EXR_FAIL = 0,
        EXR_PASS = 1,
        EXR_PASS_CALLER = 2,
    };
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
    cAIUserProcess(MT_CTSTR n, const MtDTI* pOwnerDTI, const MtDTI* pParamDTI);
    virtual ~cAIUserProcess();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setName(MT_CTSTR n);
    MtString& getName();
    const MtDTI* getOwnerDTI();
    const MtDTI* getParamDTI();
    s32 callProcessWithExamine(MtObject* pOwner, MtObject* pParam, MtObject* pCaller, bool permitsCaller);
    void setOwnerName(MT_CTSTR n);
    MT_CTSTR getOwnerName();
    virtual s32 process(MtObject* pOwner, MtObject* pParam, MtObject* pCaller);  // vtable slot 6
    virtual EXAMINE_RESULT examine(MtObject* pOwner, MtObject* pParam, MtObject* pCaller, bool permitsCaller);  // vtable slot 7
protected:
    MtString mName;  // offset: 0x8
    const MtDTI* mpOwnerDTI;  // offset: 0x10
    const MtDTI* mpParamDTI;  // offset: 0x18
private:
    cAIUserProcess* mpPrev;  // offset: 0x20
    cAIUserProcess* mpNext;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cAIUserProcessCallback : public cAIUserProcess
{
public:
    class MyDTI;
public:
    using CALLBACK_FUNC = u32(MtObject::*)(MtObject*, MtObject*);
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
    cAIUserProcessCallback(MT_CTSTR n, const MtDTI* pOwnerDTI, CALLBACK_FUNC pfunc, const MtDTI* pParamDTI);
    virtual ~cAIUserProcessCallback();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual s32 process(MtObject* pOwner, MtObject* pParam, MtObject* pCaller);  // vtable slot 6
protected:
    CALLBACK_FUNC mpFunc;  // offset: 0x30
public:
    static MyDTI DTI;
};

class cAIUserProcessContainer : public cAIObject
{
    friend class cAISvUserProcess;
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
    cAIUserProcessContainer(MT_CTSTR n);
    virtual ~cAIUserProcessContainer();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setName(MT_CTSTR n);
    MtString& getName();
    void addProcess(cAIUserProcess* pProc);
    void removeProcess(cAIUserProcess* pProc);
    void eraseProcess(cAIUserProcess* pProcess);
    void eraseProcessAll();
    u32 getProcessNum();
    void setProcessNum(u32 num);
    cAIUserProcess* getProcess(u32 index);
    cAIUserProcess* searchProcess(MT_CTSTR n);
    void setProcess(cAIUserProcess* pc, u32 index);
protected:
    MtString mName;  // offset: 0x8
    cAIUserProcess* mpProcessListTop;  // offset: 0x10
    cAIUserProcess* mpProcessListBottom;  // offset: 0x18
private:
    cAIUserProcessContainer* mpPrev;  // offset: 0x20
    cAIUserProcessContainer* mpNext;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cAIUserProcessReference : public cAIResource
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
    cAIUserProcessReference();
    virtual ~cAIUserProcessReference();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setContainerName(MT_CTSTR);
    MtString& getContainerName();
    void setCategoryName(MT_CTSTR);
    MtString& getCategoryName();
    cAIUserProcessContainer* getProcessContainer();
protected:
    MtString mContainerName;  // offset: 0x8
    MtString mCategoryName;  // offset: 0x10
public:
    static MyDTI DTI;
};

inline void* cAICopiableParameter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAICopiableParameter::cAICopiableParameter() {
}

inline void* cAIUserProcess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIUserProcess::~cAIUserProcess() {
}

inline void* cAIUserProcessCallback::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIUserProcessCallback::~cAIUserProcessCallback() {
}

inline void* cAIUserProcessContainer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIUserProcessContainer::~cAIUserProcessContainer() {
    eraseProcessAll();
}

inline void* cAIUserProcessReference::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIUserProcessReference::cAIUserProcessReference() {
}

inline cAIUserProcessReference::~cAIUserProcessReference() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline cAIUserProcess::cAIUserProcess(MT_CTSTR n, const MtDTI* pOwnerDTI, const MtDTI* pParamDTI) : mName(n) {
    mpOwnerDTI = pOwnerDTI;
    mpParamDTI = pParamDTI;
    mpPrev = nullptr;
    mpNext = nullptr;
}

inline const MtDTI* cAIUserProcess::getOwnerDTI() {
    return mpOwnerDTI;
}

inline cAIUserProcessCallback::cAIUserProcessCallback(MT_CTSTR n, const MtDTI* pOwnerDTI, cAIUserProcessCallback::CALLBACK_FUNC pfunc, const MtDTI* pParamDTI) : cAIUserProcess(nullptr, nullptr, nullptr) {
    // unproven
    mpFunc = pfunc;
    mName = n;
    mpOwnerDTI = pOwnerDTI;
    mpParamDTI = pParamDTI;
}

inline cAIUserProcessContainer::cAIUserProcessContainer(MT_CTSTR n) : mName(n) {
    mpProcessListTop = nullptr;
    mpProcessListBottom = nullptr;
    mpPrev = nullptr;
    mpNext = nullptr;
}

inline void cAIUserProcessContainer::setName(MT_CTSTR n) {
    mName = n;
}

inline void cAICopiableParameter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAICopiableParameter::DTI)->memFree(p_addr);
}

inline void cAIUserProcess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIUserProcess::DTI)->memFree(p_addr);
}

inline void cAIUserProcessCallback::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIUserProcessCallback::DTI)->memFree(p_addr);
}

inline void cAIUserProcessContainer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIUserProcessContainer::DTI)->memFree(p_addr);
}

inline void* cAIUserProcessReference::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIUserProcessReference::DTI)->memAlloc(sz, align, ::cAIUserProcessReference::DTI.::MtDTI::mID);
}

inline void cAIUserProcessReference::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIUserProcessReference::DTI)->memFree(p_addr);
}
