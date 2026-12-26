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
class MtPropertyList;
class MtString;

// Declarations
class ObjectString;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class ObjectString : public MtObject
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
    ObjectString();
    virtual ~ObjectString();
    explicit ObjectString(MT_CTSTR);
    explicit ObjectString(const MtString&);
    ObjectString(const ObjectString&);
    const ObjectString& operator=(const ObjectString&);
    const ObjectString& operator=(const char*);
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    operator MtString();
    MT_CTSTR c_str() const;
    MtString getString() const;
    void setString(MtString);
    void setString(MT_CTSTR);
private:
    MtString mString;  // offset: 0x8
public:
    static MyDTI DTI;
};

inline void* ObjectString::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline ObjectString::ObjectString() {
}

inline ObjectString::~ObjectString() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* ObjectString::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::ObjectString::DTI)->memAlloc(sz, align, ::ObjectString::DTI.::MtDTI::getID());
}

inline void ObjectString::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::ObjectString::DTI)->memFree(p_addr);
}
