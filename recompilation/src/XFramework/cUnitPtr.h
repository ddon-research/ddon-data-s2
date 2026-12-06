#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtSynchronize.h"

// Forward declarations
class MtCriticalSection;

// Declarations
class cUnitPtrBase;
class cUnitPtrHolder;

// Type aliases from DWARF
using u32 = unsigned int;

class cUnitPtrBase
{
    friend class cUnitPtrHolder;
public:
    cUnitPtrBase();
    virtual ~cUnitPtrBase() {}
    virtual void updatePointer() = 0;  // vtable slot 2
private:
    cUnitPtrBase* getPrev();
    cUnitPtrBase* getNext();
    void setPrev(cUnitPtrBase* pBase);
    void setNext(cUnitPtrBase* pBase);
private:
    cUnitPtrBase* mpNext;  // offset: 0x8
    cUnitPtrBase* mpPrev;  // offset: 0x10
};

class cUnitPtrHolder
{
public:
    cUnitPtrHolder();
    ~cUnitPtrHolder();
    static cUnitPtrHolder& getInstance();
    void update();
    void doRegister(cUnitPtrBase* pPointer);
    void doUnregister(cUnitPtrBase* pPointer);
    void gatherTLS(MtCriticalSection* pSection, cUnitPtrBase* pBase);
private:
    cUnitPtrBase* getTop();
    cUnitPtrBase* getTail();
    void setTop(cUnitPtrBase* pPointer);
    void setTail(cUnitPtrBase* pPointer);
private:
    cUnitPtrBase* mpHead;  // offset: 0x0
    cUnitPtrBase* mpTail;  // offset: 0x8
    MtCriticalSection mBufferCS;  // offset: 0x10
    cUnitPtrBase* mpThreadLocalHead[32];  // offset: 0x18
    MtCriticalSection* mpThreadLocalCS[32];  // offset: 0x118
    u32 mThreadLocalIndex;  // offset: 0x218
    static const u32 NUM_TLS_CS = 32;
};

inline cUnitPtrBase::cUnitPtrBase() {
}
