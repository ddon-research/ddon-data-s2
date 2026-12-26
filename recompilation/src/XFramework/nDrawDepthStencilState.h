#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "nDrawResource.h"
#include "../generated/shared/regs.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
namespace sce { namespace Gnm { class DepthStencilControl; } }
namespace sce { namespace Gnm { class StencilControl; } }
namespace sce { namespace Gnm { class StencilOpControl; } }

// Declarations
namespace nDraw { struct DEPTHSTENCIL_DESC; }
namespace nDraw { class DepthStencilState; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nDraw {
    struct DEPTHSTENCIL_DESC
    {
    public:
        u32 depth_enable : 1;  // offset: 0x0
        u32 depth_wmask : 1;  // offset: 0x0
        u32 depth_func : 4;  // offset: 0x0
        u32 stencil_enable : 1;  // offset: 0x0
        u32 stencil_rmask : 8;  // offset: 0x0
        u32 stencil_wmask : 8;  // offset: 0x0
        u32 fface_op_fail : 4;  // offset: 0x0
        u32 fface_op_dfail : 4;  // offset: 0x0
        u32 fface_op_pass : 4;  // offset: 0x4
        u32 fface_func : 4;  // offset: 0x4
        u32 bface_op_fail : 4;  // offset: 0x4
        u32 bface_op_dfail : 4;  // offset: 0x4
        u32 bface_op_pass : 4;  // offset: 0x4
        u32 bface_func : 4;  // offset: 0x4
    };
}  // namespace nDraw

namespace nDraw {
    class DepthStencilState : public nDraw::Resource
    {
    public:
        class MyDTI;
        struct DEPTHSTENCIL_STATES;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct DEPTHSTENCIL_STATES
        {
        public:
            sce::Gnm::DepthStencilControl dsControl;  // offset: 0x0
            sce::Gnm::StencilControl sControl;  // offset: 0x4
            sce::Gnm::StencilOpControl sOpControl;  // offset: 0x8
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
        DepthStencilState(const nDraw::DEPTHSTENCIL_DESC* pdesc);
        const DEPTHSTENCIL_STATES* getHandle() const;
        const nDraw::DEPTHSTENCIL_DESC* getDesc() const;
    private:
        virtual ~DepthStencilState();
    protected:
        nDraw::DEPTHSTENCIL_DESC mDesc;  // offset: 0x14
    private:
        DEPTHSTENCIL_STATES mDepthStencilStates;  // offset: 0x1c
    public:
        static MyDTI DTI;
    };
}  // namespace nDraw

inline void* nDraw::DepthStencilState::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline const nDraw::DepthStencilState::DEPTHSTENCIL_STATES* nDraw::DepthStencilState::getHandle() const {
    return &mDepthStencilStates;
}

inline void nDraw::DepthStencilState::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nDraw::DepthStencilState::DTI)->memFree(p_addr);
}
