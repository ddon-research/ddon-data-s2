#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cResource.h"
#include "nGraphComponent.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataWriter;
class MtObject;
class MtStream;
namespace nGraphComponent { class List; }
class uGraphPatch;

// Declarations
class rGraphPatch;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rGraphPatch : public cResource
{
    friend class uGraphPatch;
public:
    class MyDTI;
    struct Hdr;
    struct Comp;
    struct Conn;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Hdr
    {
    public:
        Hdr(u32 mgc, u32 ver, u32 n_comp, u32 n_conn);
        void write(MtDataWriter& dw);
    public:
        u32 magic;  // offset: 0x0
        u32 version;  // offset: 0x4
        u32 component_num;  // offset: 0x8
        u32 connection_num;  // offset: 0xc
    };
public:
    struct Comp
    {
    public:
        Comp(u32 idti);
        void write(MtDataWriter& dw);
    public:
        u32 dti;  // offset: 0x0
    };
public:
    struct Conn
    {
    public:
        Conn();
        Conn(u32 t0o, u32 t0p, u32 t1o, u32 t1p);
        void write(MtDataWriter& dw);
    public:
        u32 t0obj;  // offset: 0x0
        u32 t0port;  // offset: 0x4
        u32 t1obj;  // offset: 0x8
        u32 t1port;  // offset: 0xc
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
    rGraphPatch();
    virtual ~rGraphPatch();
    virtual bool create();  // vtable slot 9
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void clear();  // vtable slot 15
    virtual bool convert(MtStream& out);  // vtable slot 13
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    nGraphComponent::List& getComponentList();
protected:
    nGraphComponent::List mComponentList;  // offset: 0x70
public:
    static MyDTI DTI;
protected:
    static u32 GRAPH_PATCH_VERSION;
};

inline void* rGraphPatch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rGraphPatch::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rGraphPatch::DTI);
}

inline nGraphComponent::List& rGraphPatch::getComponentList() {
    return mComponentList;
}

inline rGraphPatch::Comp::Comp(u32 idti) : dti(idti) {
}

inline void rGraphPatch::Comp::write(MtDataWriter& dw) {
    dw.write(this, sizeof(*this));
}

inline rGraphPatch::Conn::Conn() : t0obj(0), t0port(0), t1obj(0), t1port(0) {
}

inline rGraphPatch::Conn::Conn(u32 t0o, u32 t0p, u32 t1o, u32 t1p) : t0obj(t0o), t0port(t0p), t1obj(t1o), t1port(t1p) {
}

inline void rGraphPatch::Conn::write(MtDataWriter& dw) {
    dw.write(this, sizeof(*this));
}

inline rGraphPatch::Hdr::Hdr(u32 mgc, u32 ver, u32 n_comp, u32 n_conn) : magic(mgc), version(ver), component_num(n_comp), connection_num(n_conn) {
}

inline void rGraphPatch::Hdr::write(MtDataWriter& dw) {
    dw.write(this, sizeof(*this));
}

inline void rGraphPatch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rGraphPatch::DTI)->memFree(p_addr);
}
