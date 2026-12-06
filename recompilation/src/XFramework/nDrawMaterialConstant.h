#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "nDrawMaterial.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;

// Declarations
namespace nDraw { class MaterialConstant; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nDraw {
    class MaterialConstant : public nDraw::Material
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        MaterialConstant();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    protected:
        virtual ~MaterialConstant();
    public:
        static MyDTI DTI;
    };
}  // namespace nDraw

inline void* nDraw::MaterialConstant::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nDraw::MaterialConstant::MaterialConstant() : nDraw::Material(0x56870B2Bu) {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* nDraw::MaterialConstant::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::MaterialConstant::DTI)->memAlloc(sz, align, ::nDraw::MaterialConstant::DTI.::MtDTI::mID);
}

inline void nDraw::MaterialConstant::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nDraw::MaterialConstant::DTI)->memFree(p_addr);
}
