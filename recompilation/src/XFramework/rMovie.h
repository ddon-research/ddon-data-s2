#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtString.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtStream;
class MtString;

// Declarations
class rMovie;
class rMovieOnDisk;
class rMovieOnDiskInterMediate;
class rMovieOnMemory;
class rMovieOnMemoryInterMediate;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rMovie : public cResource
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
    rMovie();
    virtual bool isOnMemory() const;  // vtable slot 16
    virtual bool isOnDisk() const;  // vtable slot 17
    virtual void* getBuffer() const;  // vtable slot 18
    virtual u32 getBufferSize() const;  // vtable slot 19
    virtual const char* getPath() const;  // vtable slot 20
protected:
    virtual ~rMovie();
public:
    static MyDTI DTI;
};

class rMovieOnDisk : public rMovie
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
    rMovieOnDisk();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual void clear();  // vtable slot 15
    virtual bool isOnDisk() const;  // vtable slot 17
    virtual const char* getPath() const;  // vtable slot 20
    virtual MT_CTSTR getExt() const;  // vtable slot 7
protected:
    virtual ~rMovieOnDisk();
private:
    MtString mPath;  // offset: 0x70
public:
    static MyDTI DTI;
};

class rMovieOnDiskInterMediate : public rMovieOnDisk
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
    rMovieOnDiskInterMediate();
protected:
    virtual ~rMovieOnDiskInterMediate();
public:
    static MyDTI DTI;
};

class rMovieOnMemory : public rMovie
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
    rMovieOnMemory();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual void clear();  // vtable slot 15
    virtual bool isOnMemory() const;  // vtable slot 16
    virtual void* getBuffer() const;  // vtable slot 18
    virtual u32 getBufferSize() const;  // vtable slot 19
    virtual MT_CTSTR getExt() const;  // vtable slot 7
protected:
    virtual ~rMovieOnMemory();
private:
    void* mpStreamBuffer;  // offset: 0x70
    u32 mStreamBufferSize;  // offset: 0x78
public:
    static MyDTI DTI;
};

class rMovieOnMemoryInterMediate : public rMovieOnMemory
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
    rMovieOnMemoryInterMediate();
protected:
    virtual ~rMovieOnMemoryInterMediate();
public:
    static MyDTI DTI;
};

inline void* rMovie::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rMovieOnDisk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rMovieOnDiskInterMediate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rMovieOnMemory::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rMovieOnMemoryInterMediate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rMovieOnDiskInterMediate::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rMovieOnDiskInterMediate::DTI);
}

inline MtAllocator* rMovieOnMemory::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rMovieOnMemory::DTI);
}

inline MtAllocator* rMovieOnMemoryInterMediate::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rMovieOnMemoryInterMediate::DTI);
}

inline void rMovieOnDisk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rMovieOnDisk::DTI)->memFree(p_addr);
}

inline void rMovieOnDiskInterMediate::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rMovieOnDiskInterMediate::DTI)->memFree(p_addr);
}

inline void rMovieOnMemory::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rMovieOnMemory::DTI)->memFree(p_addr);
}

inline void rMovieOnMemoryInterMediate::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rMovieOnMemoryInterMediate::DTI)->memFree(p_addr);
}
