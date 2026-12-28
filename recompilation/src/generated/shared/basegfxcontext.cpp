// Reconstructed from the game's DWARF debug information.
#include <new>
#include <gnm/error.h>
#include "basegfxcontext.h"
#include "constantcommandbuffer.h"
#include "constants.h"
#include "dispatchcommandbuffer.h"
#include "dispatchdraw.h"
#include "drawcommandbuffer.h"
#include "regs.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void* sce::Gnmx::BaseGfxContext::allocateFromCommandBuffer(uint32_t sizeInBytes, sce::Gnm::EmbeddedDataAlignment alignment) {
    return m_dcb.allocateFromCommandBuffer(sizeInBytes, alignment);
}

void sce::Gnmx::BaseGfxContext::setBorderColorTableAddr(void* tableAddr) {
    return m_dcb.setBorderColorTableAddr(tableAddr);
}

void sce::Gnmx::BaseGfxContext::waitForGraphicsWrites(uint32_t baseAddr256, uint32_t sizeIn256ByteBlocks, uint32_t targetMask, sce::Gnm::CacheAction cacheAction, uint32_t extendedCacheMask, sce::Gnm::StallCommandBufferParserMode commandBufferStallMode) {
    return m_dcb.waitForGraphicsWrites(baseAddr256, sizeIn256ByteBlocks, targetMask, cacheAction, extendedCacheMask, commandBufferStallMode);
}

void sce::Gnmx::BaseGfxContext::setPrimitiveType(sce::Gnm::PrimitiveType primType) {
    SCE_GNM_ASSERT_MSG_INLINE(primType == sce::Gnm::kPrimitiveTypeTriList || (m_dispatchDrawFlags & kDispatchDrawFlagInDispatchDraw) == 0, "setPrimitiveType can't be called between beginDispatchDraw and endDispatchDraw");
    return m_dcb.setPrimitiveType(primType);
}

