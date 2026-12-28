#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
class rAIFSM;

// Declarations
class cFSMRelate;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cFSMRelate : public MtObject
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
    cFSMRelate();
    virtual ~cFSMRelate();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    MT_CTSTR getName() const;
    u8 getFSMType() const;
protected:
    rAIFSM* getFSMResource();
    void setFSMResource(rAIFSM* pr);
protected:
    MtString mFSMName;  // offset: 0x8
    u8 mFSMType;  // offset: 0x10
public:
    static MyDTI DTI;
};

inline void* cFSMRelate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cFSMRelate::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(cFSMRelate::DTI)->memFree(p_addr);
}

inline MT_CTSTR cFSMRelate::getName() const {
    return mFSMName.ptr();
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtMemoryAllocator.h"

inline u8 cFSMRelate::getFSMType() const {
    return mFSMType;
}

inline MtAllocator* cFSMRelate::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cFSMRelate::DTI);
}
