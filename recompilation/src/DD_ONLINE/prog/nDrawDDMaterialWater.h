#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/nDraw.h"
#include "../../XFramework/nDrawMaterialStdEst.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cDraw;
namespace nDraw { class DepthStencilState; }

// Declarations
namespace nDraw { class DDMrlStdEstScrWater; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nDraw {
    class DDMrlStdEstScrWater : public nDraw::MaterialStdEst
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
        DDMrlStdEstScrWater();
        virtual u32 setDrawState(cDraw* pdraw, nDraw::PASS_TYPE overrideDrawPass);  // vtable slot 13
        virtual bool beginDraw(cDraw* pdraw, u32 pass);  // vtable slot 14
        virtual void endDraw(cDraw* pdraw, u32 pass);  // vtable slot 15
        const nDraw::DepthStencilState* getDepthStencilStateOrg() const;
    protected:
        virtual ~DDMrlStdEstScrWater();
    private:
        const nDraw::DepthStencilState* mpDepthStencilStateOrg;  // offset: 0xd0
    public:
        static MyDTI DTI;
    };
}  // namespace nDraw

inline void* nDraw::DDMrlStdEstScrWater::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nDraw::DDMrlStdEstScrWater::DDMrlStdEstScrWater() {
    this->::nDraw::Material::mTechnique = 0x8CD93B55;
    this->mpDepthStencilStateOrg = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* nDraw::DDMrlStdEstScrWater::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::DDMrlStdEstScrWater::DTI)->memAlloc(sz, align, ::nDraw::DDMrlStdEstScrWater::DTI.::MtDTI::getID());
}

inline void nDraw::DDMrlStdEstScrWater::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nDraw::DDMrlStdEstScrWater::DTI)->memFree(p_addr);
}
