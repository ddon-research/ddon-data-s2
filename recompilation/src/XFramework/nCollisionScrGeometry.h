#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "nCollision.h"
#include "rCollision.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtPropertyList;
namespace nCollision { class cScrCommonFilter; }

// Declarations
namespace nCollision { class cScrGeometryGroupParam; }
namespace nCollision { class cScrGeometryParam; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nCollision {
    class cScrGeometryGroupParam : public ::MtObject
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
        cScrGeometryGroupParam();
        virtual ~cScrGeometryGroupParam();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        const nCollision::cScrCommonFilter& getScrCommonFilter() const;
        void setScrCommonFilter(const nCollision::cScrCommonFilter&);
    protected:
        nCollision::cScrCommonFilter mScrCommonFilter;  // offset: 0x8
    public:
        static MyDTI DTI;
    };
}  // namespace nCollision

namespace nCollision {
    class cScrGeometryParam : public ::MtObject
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
        cScrGeometryParam();
        virtual ~cScrGeometryParam();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        const rCollision::MaterialInfo& getScrMaterial() const;
        void setScrMaterial(const rCollision::MaterialInfo&);
    protected:
        rCollision::MaterialInfo mScrMaterialInfo;  // offset: 0x10
    public:
        static MyDTI DTI;
    };
}  // namespace nCollision

inline void* nCollision::cScrGeometryGroupParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nCollision::cScrGeometryGroupParam::cScrGeometryGroupParam() {
}

inline void* nCollision::cScrGeometryParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline const nCollision::cScrCommonFilter& nCollision::cScrGeometryGroupParam::getScrCommonFilter() const {
    return mScrCommonFilter;
}

inline MtAllocator* nCollision::cScrGeometryParam::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nCollision::cScrGeometryParam::DTI);
}

inline const rCollision::MaterialInfo& nCollision::cScrGeometryParam::getScrMaterial() const {
    return mScrMaterialInfo;
}

inline void* nCollision::cScrGeometryGroupParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCollision::cScrGeometryGroupParam::DTI)->memAlloc(sz, align, ::nCollision::cScrGeometryGroupParam::DTI.::MtDTI::mID);
}

inline void nCollision::cScrGeometryGroupParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCollision::cScrGeometryGroupParam::DTI)->memFree(p_addr);
}

inline void nCollision::cScrGeometryParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nCollision::cScrGeometryParam::DTI)->memFree(p_addr);
}
