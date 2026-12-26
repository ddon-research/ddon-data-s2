#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/uMovie.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class uImagePlaneFilter;

// Declarations
class uMovieExt;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uMovieExt : public uMovie
{
public:
    enum RESULT
    {
        RESULT_NONE = 0,
        RESULT_END = 1,
        RESULT_NG = 2,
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
    uMovieExt();
    uMovieExt(MT_CTSTR fname);
    virtual ~uMovieExt();
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
private:
    void initialize(MT_CTSTR fname);
public:
    RESULT getResult();
private:
    uImagePlaneFilter* mpIPF;  // offset: 0x2c8
    MT_CHAR mFileName[64];  // offset: 0x2d0
    RESULT mResult;  // offset: 0x310
public:
    static MyDTI DTI;
};

inline void* uMovieExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uMovieExt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uMovieExt::DTI)->memAlloc(sz, align, ::uMovieExt::DTI.::MtDTI::getID());
}

inline void uMovieExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMovieExt::DTI)->memFree(p_addr);
}
