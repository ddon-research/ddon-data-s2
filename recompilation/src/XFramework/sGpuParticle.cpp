// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sGpuParticle.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cBlendState.h"
#include "cDraw.h"
#include "cResource.h"
#include "cSystem.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawIndexBuffer.h"
#include "nDrawResource.h"
#include "nDrawVertexBuffer.h"
#include "nPrim.h"
#include "sScene.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sGpuParticle::getDTI() const {
    return sGpuParticle::DTI;
}

void* sGpuParticle::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sGpuParticle::DTI)->memAlloc(sz, align, sGpuParticle::DTI.mID);
}

__attribute__((weak)) void sGpuParticle::begin() {
    DDON_STUB("sGpuParticle::begin")
    /* stub */
}

__attribute__((weak)) void sGpuParticle::end() {
    DDON_STUB("sGpuParticle::end")
    /* stub */
}

__attribute__((weak)) void sGpuParticle::reset() {
}

__attribute__((weak)) void sGpuParticle::move() {
}

MtUI* sGpuParticle::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sGpuParticle::createProperty(MtPropertyList& prop_list) {
    prop_list << MtProperty(static_cast<MtObject*>(this), "mContextCount", &mContextCount, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mContextDrawNum", &mContextDrawNum, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mVBSize", &mVBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mTotalVBSize", &mTotalVBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mUsedVBSize", &mUsedVBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mTempVBSize", &mTempVBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mUsedTempVBSize", &mUsedTempVBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mIBSize", &mIBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mTotalIBSize", &mTotalIBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mUsedIBSize", &mUsedIBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mTempIBSize", &mTempIBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mUsedTempIBSize", &mUsedTempIBSize, 3u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mReductionDist", &mReductionDist, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mAutoReduction", &mAutoReduction, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNearStart", &mNearStart, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mNearEnd", &mNearEnd, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFarStart", &mFarStart, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mFarEnd", &mFarEnd, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mAlphaClip", &mAlphaClip, 0u, 0u);
    prop_list << MtProperty(static_cast<MtObject*>(this), "mDrawParticle", &mDrawParticle, 0u, 0u);
}

__attribute__((weak)) sGpuParticle::Context* sGpuParticle::createContextParticle(u32 max_num) {
    DDON_STUB("sGpuParticle::createContextParticle")
    return nullptr;
}

__attribute__((weak)) sGpuParticle::Context* sGpuParticle::createContextPoint(u32 max_num) {
    DDON_STUB("sGpuParticle::createContextPoint")
    return nullptr;
}

__attribute__((weak)) sGpuParticle::Context* sGpuParticle::createContextLine(u32 max_num) {
    DDON_STUB("sGpuParticle::createContextLine")
    return nullptr;
}

__attribute__((weak)) sGpuParticle::Context* sGpuParticle::createContextPolyline(u32 max_num) {
    DDON_STUB("sGpuParticle::createContextPolyline")
    return nullptr;
}

__attribute__((weak)) sGpuParticle::Context* sGpuParticle::createContextInfParticle(u32 max_num) {
    DDON_STUB("sGpuParticle::createContextInfParticle")
    return nullptr;
}

__attribute__((weak)) void sGpuParticle::destroyContext(sGpuParticle::Context* p_context) {
    DDON_STUB("sGpuParticle::destroyContext")
    /* stub */
}

__attribute__((weak)) void* sGpuParticle::allocVertexBuffer(u32 size, u32* offset) {
    DDON_STUB("sGpuParticle::allocVertexBuffer")
    return nullptr;
}

__attribute__((weak)) s32 sGpuParticle::allocBuffer(void* * p_vb, u32 vb_size, u32* vb_offset, u16* * p_ib, u32 ib_size, u32* ib_offset) {
    DDON_STUB("sGpuParticle::allocBuffer")
    return {};
}

__attribute__((weak)) s32 sGpuParticle::allocTempBuffer(void* * p_vb, u32 vb_size, u16* * p_ib, u32 ib_size) {
    DDON_STUB("sGpuParticle::allocTempBuffer")
    return {};
}

sGpuParticle::sGpuParticle(u32 vb_size, u32 ib_size) {
    DDON_STUB("sGpuParticle::sGpuParticle")
    /* stub */
}

sGpuParticle::~sGpuParticle() {
    DDON_STUB("sGpuParticle::~sGpuParticle")
    /* stub */
}

inline sGpuParticle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGpuParticle::MyDTI sGpuParticle::DTI("sGpuParticle", &::cSystem::DTI, 288ul, 0u, 0u);

sGpuParticle* sGpuParticle::mpInstance;

__attribute__((weak)) MtObject* sGpuParticle::MyDTI::newInstance() const {
    // workaround
    return new (16u) sGpuParticle(u32{}, u32{});
}

s32 sGpuParticle::Context::setTexture(cDraw* p_draw, rTexture* p_tex, const MtPoint& base_pos, u32 size, u32 row_num, u32 total_num) {
    u32 t0 = p_draw->mJobThreadIndex;
    mDrawCtx[t0].p_texture = p_tex;
    mDrawCtx[t0].tex_basepos.x = base_pos.x;
    mDrawCtx[t0].tex_basepos.y = base_pos.y;
    mDrawCtx[t0].tex_size = size;
    mDrawCtx[t0].tex_row = row_num;
    mDrawCtx[t0].tex_total = total_num;
    return 0;
}

sGpuParticle::Context::~Context() {
    if (mpNext != nullptr) {
        mpNext->mpPrev = mpPrev;
    }
    if (mpPrev == nullptr) {
        return;
    }
    mpPrev->mpNext = mpNext;
}

void sGpuParticle::Context::update(cDraw* p_draw) {
    u32 t0 = p_draw->mJobThreadIndex;
    mDrawCtx[t0].p_texture = nullptr;
    mDrawCtx[t0].used = 0;
    mDrawCtx[t0].p_idx_buffer = nullptr;
    mDrawCtx[t0].p_vtx_buffer = nullptr;
    mDrawCtx[t0].buffer_state = UNALLOCATED;
    mDrawCtx[t0].p_temp_ib = nullptr;
    mDrawCtx[t0].p_temp_vb = nullptr;
    mDrawCtx[t0].temp_ib_size = 0;
    mDrawCtx[t0].temp_vb_size = 0;
    mDrawCtx[t0].drawn = 0;
}

__attribute__((weak)) void sGpuParticle::Context::update() {
    if (mNewMaxCapacity != 0) {
        mMaxCapacity = mNewMaxCapacity;
        mNewMaxCapacity = 0;
    }
    mDrawCtx[0].p_texture = nullptr;
    mDrawCtx[0].used = 0;
    mDrawCtx[0].p_idx_buffer = nullptr;
    mDrawCtx[0].p_vtx_buffer = nullptr;
    mDrawCtx[0].buffer_state = UNALLOCATED;
    mDrawCtx[0].p_temp_ib = nullptr;
    mDrawCtx[0].p_temp_vb = nullptr;
    mDrawCtx[0].temp_ib_size = 0;
    mDrawCtx[0].temp_vb_size = 0;
    mDrawCtx[0].drawn = 0;
    mDrawCtx[1].p_texture = nullptr;
    mDrawCtx[1].used = 0;
    mDrawCtx[1].p_idx_buffer = nullptr;
    mDrawCtx[1].p_vtx_buffer = nullptr;
    mDrawCtx[1].buffer_state = UNALLOCATED;
    mDrawCtx[1].p_temp_ib = nullptr;
    mDrawCtx[1].p_temp_vb = nullptr;
    mDrawCtx[1].temp_ib_size = 0;
    mDrawCtx[1].temp_vb_size = 0;
    mDrawCtx[1].drawn = 0;
    mDrawCtx[2].p_texture = nullptr;
    mDrawCtx[2].used = 0;
    mDrawCtx[2].p_idx_buffer = nullptr;
    mDrawCtx[2].p_vtx_buffer = nullptr;
    mDrawCtx[2].buffer_state = UNALLOCATED;
    mDrawCtx[2].p_temp_ib = nullptr;
    mDrawCtx[2].p_temp_vb = nullptr;
    mDrawCtx[2].temp_ib_size = 0;
    mDrawCtx[2].temp_vb_size = 0;
    mDrawCtx[2].drawn = 0;
    mDrawCtx[3].p_texture = nullptr;
    mDrawCtx[3].used = 0;
    mDrawCtx[3].p_idx_buffer = nullptr;
    mDrawCtx[3].p_vtx_buffer = nullptr;
    mDrawCtx[3].buffer_state = UNALLOCATED;
    mDrawCtx[3].p_temp_ib = nullptr;
    mDrawCtx[3].p_temp_vb = nullptr;
    mDrawCtx[3].temp_ib_size = 0;
    mDrawCtx[3].temp_vb_size = 0;
    mDrawCtx[3].drawn = 0;
    mDrawCtx[4].p_texture = nullptr;
    mDrawCtx[4].used = 0;
    mDrawCtx[4].p_idx_buffer = nullptr;
    mDrawCtx[4].p_vtx_buffer = nullptr;
    mDrawCtx[4].buffer_state = UNALLOCATED;
    mDrawCtx[4].p_temp_ib = nullptr;
    mDrawCtx[4].p_temp_vb = nullptr;
    mDrawCtx[4].temp_ib_size = 0;
    mDrawCtx[4].temp_vb_size = 0;
    mDrawCtx[4].drawn = 0;
    mDrawCtx[5].p_texture = nullptr;
    mDrawCtx[5].used = 0;
    mDrawCtx[5].p_idx_buffer = nullptr;
    mDrawCtx[5].p_vtx_buffer = nullptr;
    mDrawCtx[5].buffer_state = UNALLOCATED;
    mDrawCtx[5].p_temp_ib = nullptr;
    mDrawCtx[5].p_temp_vb = nullptr;
    mDrawCtx[5].temp_ib_size = 0;
    mDrawCtx[5].temp_vb_size = 0;
    mDrawCtx[5].drawn = 0;
}

__attribute__((weak)) void sGpuParticle::Context::setFogFunc(cDraw* p_draw, bool fog_enable, u32 bs_idx) {
    DDON_STUB("sGpuParticle::Context::setFogFunc")
    /* stub */
}

sGpuParticle::PacketBuffer::PacketBuffer(u32 vb_size, u32 ib_size, u32 tvb_size, u32 tib_size) {
    DDON_STUB("sGpuParticle::PacketBuffer::PacketBuffer")
    /* stub */
}

sGpuParticle::PacketBuffer::~PacketBuffer() {
    DDON_STUB("sGpuParticle::PacketBuffer::~PacketBuffer")
    /* stub */
}

s32 sGpuParticle::ContextInfParticle::allocateParticle(cDraw* p_draw) {
    return 1;
}

s32 sGpuParticle::ContextInfParticle::setParticle(cDraw* p_draw, const sGpuParticle::Particle& particle) {
    return 1;
}

s32 sGpuParticle::ContextInfParticle::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 num, const nPrim::Material& material, s32 depth) {
    return this->sGpuParticle::ContextInfParticle::drawParticleArray(p_draw, pass, 0u, num, material, depth);
}

__attribute__((weak)) s32 sGpuParticle::ContextInfParticle::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 start, u32 num, const nPrim::Material& material, s32 depth) {
    DDON_STUB("sGpuParticle::ContextInfParticle::drawParticleArray")
    return {};
}

__attribute__((weak)) s32 sGpuParticle::ContextInfParticle::setParticle(const sGpuParticle::ContextInfParticle::Particle& particle) {
    DDON_STUB("sGpuParticle::ContextInfParticle::setParticle")
    return {};
}

s32 sGpuParticle::ContextInfParticle::setTexture(cDraw* p_draw, rTexture* p_tex, const MtPoint& base_pos, u32 size, u32 row_num, u32 total_num) {
    return 1;
}

__attribute__((noinline)) sGpuParticle::ContextInfParticle::~ContextInfParticle() {
    DDON_STUB("sGpuParticle::ContextInfParticle::~ContextInfParticle")
    /* stub */
}

s32 sGpuParticle::ContextParticle::allocateParticle(cDraw* p_draw) {
    // Approximate from the ELF
    u32 t0 = p_draw->mJobThreadIndex;
    if (mDrawCtx[t0].buffer_state == UNALLOCATED) {
        u32 t1 = mMaxCapacity;
        s32 t2 = (sGpuParticle::mpInstance)->sGpuParticle::allocBuffer(&mDrawCtx[t0].p_vtx_buffer, t1 * 128u, &mDrawCtx[t0].vtx_buffer_ofs, &mDrawCtx[t0].p_idx_buffer, t1 * 10u, &mDrawCtx[t0].idx_buffer_ofs);
        if (t2 == 0) {
            if (mDrawCtx[t0].p_temp_vb != nullptr) {
                if (mDrawCtx[t0].p_temp_ib != nullptr) {
                    if (mDrawCtx[t0].temp_vb_size >= (t1 * 128u)) {
                        if (mDrawCtx[t0].temp_ib_size < (t1 * 10u)) {
                            s32 t3 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&mDrawCtx[t0].p_temp_vb, t1 * 128u, &mDrawCtx[t0].p_temp_ib, t1 * 10u);
                            mDrawCtx[t0].temp_vb_size = t1 * 128u;
                            mDrawCtx[t0].temp_ib_size = t1 * 10u;
                            if (t3 != 0) {
                                mDrawCtx[t0].buffer_state = NO_MEMORY;
                                return t3;
                            } else {
                                mDrawCtx[t0].p_current_ptr = mDrawCtx[t0].p_temp_vb;
                                mDrawCtx[t0].p_current_idx = mDrawCtx[t0].p_temp_ib;
                                mDrawCtx[t0].buffer_state = READY;
                                mDrawCtx[t0].used = 0;
                                return 0;
                            }
                        } else {
                            mDrawCtx[t0].p_current_ptr = mDrawCtx[t0].p_temp_vb;
                            mDrawCtx[t0].p_current_idx = mDrawCtx[t0].p_temp_ib;
                            mDrawCtx[t0].buffer_state = READY;
                            mDrawCtx[t0].used = 0;
                            return 0;
                        }
                    } else {
                        s32 t3 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&mDrawCtx[t0].p_temp_vb, t1 * 128u, &mDrawCtx[t0].p_temp_ib, t1 * 10u);
                        mDrawCtx[t0].temp_vb_size = t1 * 128u;
                        mDrawCtx[t0].temp_ib_size = t1 * 10u;
                        if (t3 != 0) {
                            mDrawCtx[t0].buffer_state = NO_MEMORY;
                            return t3;
                        } else {
                            mDrawCtx[t0].p_current_ptr = mDrawCtx[t0].p_temp_vb;
                            mDrawCtx[t0].p_current_idx = mDrawCtx[t0].p_temp_ib;
                            mDrawCtx[t0].buffer_state = READY;
                            mDrawCtx[t0].used = 0;
                            return 0;
                        }
                    }
                } else {
                    s32 t3 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&mDrawCtx[t0].p_temp_vb, t1 * 128u, &mDrawCtx[t0].p_temp_ib, t1 * 10u);
                    mDrawCtx[t0].temp_vb_size = t1 * 128u;
                    mDrawCtx[t0].temp_ib_size = t1 * 10u;
                    if (t3 != 0) {
                        mDrawCtx[t0].buffer_state = NO_MEMORY;
                        return t3;
                    } else {
                        mDrawCtx[t0].p_current_ptr = mDrawCtx[t0].p_temp_vb;
                        mDrawCtx[t0].p_current_idx = mDrawCtx[t0].p_temp_ib;
                        mDrawCtx[t0].buffer_state = READY;
                        mDrawCtx[t0].used = 0;
                        return 0;
                    }
                }
            } else {
                s32 t3 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&mDrawCtx[t0].p_temp_vb, t1 * 128u, &mDrawCtx[t0].p_temp_ib, t1 * 10u);
                mDrawCtx[t0].temp_vb_size = t1 * 128u;
                mDrawCtx[t0].temp_ib_size = t1 * 10u;
                if (t3 != 0) {
                    mDrawCtx[t0].buffer_state = NO_MEMORY;
                    return t3;
                } else {
                    mDrawCtx[t0].p_current_ptr = mDrawCtx[t0].p_temp_vb;
                    mDrawCtx[t0].p_current_idx = mDrawCtx[t0].p_temp_ib;
                    mDrawCtx[t0].buffer_state = READY;
                    mDrawCtx[t0].used = 0;
                    return 0;
                }
            }
        } else {
            mDrawCtx[t0].buffer_state = NO_MEMORY;
            return t2;
        }
    } else {
        return 1;
    }
}

__attribute__((weak)) s32 sGpuParticle::ContextParticle::setParticle(cDraw* p_draw, const sGpuParticle::Particle& particle) {
    DrawCtx* p_ctx = &mDrawCtx[p_draw->mJobThreadIndex];
    if (p_ctx->used >= mMaxCapacity) {
        return 1;
    }
    
    Particle* t_particle = static_cast<Particle*>(p_ctx->p_current_ptr);
    t_particle[0] = particle;
    t_particle[0].texcoord_scale[0] = -32767;
    t_particle[0].texcoord_scale[1] = -32767;
    t_particle[1] = particle;
    t_particle[1].texcoord_scale[0] = 32767;
    t_particle[1].texcoord_scale[1] = -32767;
    t_particle[2] = particle;
    t_particle[2].texcoord_scale[0] = -32767;
    t_particle[2].texcoord_scale[1] = 32767;
    t_particle[3] = particle;
    t_particle[3].texcoord_scale[0] = 32767;
    t_particle[3].texcoord_scale[1] = 32767;
    
    t_particle += 4;
    ++p_ctx->used;
    p_ctx->p_current_ptr = t_particle;
    return 0;
}

__attribute__((weak)) s32 sGpuParticle::ContextParticle::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 num, const nPrim::Material& material, s32 depth) {
    DDON_STUB("sGpuParticle::ContextParticle::drawParticleArray")
    return {};
}

sGpuParticle::ContextParticle::~ContextParticle() {
    // Approximate from the ELF
}

s32 sGpuParticle::ContextPoint::setTexture(cDraw* p_draw, rTexture* p_tex, const MtPoint& base_pos, u32 size, u32 row_num, u32 total_num) {
    return 0;
}

__attribute__((weak)) s32 sGpuParticle::ContextPoint::allocateParticle(cDraw* p_draw) {
    DDON_STUB("sGpuParticle::ContextPoint::allocateParticle")
    return {};
}

__attribute__((weak)) s32 sGpuParticle::ContextPoint::setParticle(cDraw* p_draw, const sGpuParticle::Particle& particle) {
    DDON_STUB("sGpuParticle::ContextPoint::setParticle")
    return {};
}

__attribute__((weak)) s32 sGpuParticle::ContextPoint::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 num, const nPrim::Material& material, s32 depth) {
    DDON_STUB("sGpuParticle::ContextPoint::drawParticleArray")
    return {};
}

sGpuParticle::ContextPoint::~ContextPoint() {
    // Approximate from the ELF
}

s32 sGpuParticle::ContextLine::setTexture(cDraw* p_draw, rTexture* p_tex, const MtPoint& base_pos, u32 size, u32 row_num, u32 total_num) {
    return 0;
}

__attribute__((weak)) s32 sGpuParticle::ContextLine::allocateParticle(cDraw* p_draw) {
    DDON_STUB("sGpuParticle::ContextLine::allocateParticle")
    return {};
}

s32 sGpuParticle::ContextLine::setParticle(cDraw* p_draw, const sGpuParticle::Particle& particle) {
    return 1;
}

__attribute__((weak)) s32 sGpuParticle::ContextLine::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 num, const nPrim::Material& material, s32 depth) {
    DDON_STUB("sGpuParticle::ContextLine::drawParticleArray")
    return {};
}

sGpuParticle::ContextLine::~ContextLine() {
    // Approximate from the ELF
}

s32 sGpuParticle::ContextPolyline::allocateParticle(cDraw* p_draw) {
    // Approximate from the ELF
    u32 t0 = p_draw->mJobThreadIndex;
    if (mPolyLineCtx[t0].p_ctx->buffer_state == UNALLOCATED) {
        u32 t1 = mMaxCapacity;
        s32 t2 = (sGpuParticle::mpInstance)->sGpuParticle::allocBuffer(&mPolyLineCtx[t0].p_ctx->p_vtx_buffer, t1 * 64u, &mPolyLineCtx[t0].p_ctx->vtx_buffer_ofs, &mPolyLineCtx[t0].p_ctx->p_idx_buffer, (t1 * 4u) + 1024u, &mPolyLineCtx[t0].p_ctx->idx_buffer_ofs);
        DrawCtx* t3 = mPolyLineCtx[t0].p_ctx;
        if (t2 == 0) {
            if (t3->p_temp_vb != nullptr) {
                if (t3->p_temp_ib != nullptr) {
                    if (t3->temp_vb_size >= (t1 * 64u)) {
                        if (t3->temp_ib_size < ((t1 * 4u) + 1024u)) {
                            s32 t4 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&t3->p_temp_vb, t1 * 64u, &t3->p_temp_ib, (t1 * 4u) + 1024u);
                            DrawCtx* t5 = mPolyLineCtx[t0].p_ctx;
                            t5->temp_vb_size = t1 * 64u;
                            t5->temp_ib_size = (t1 * 4u) + 1024u;
                            if (t4 != 0) {
                                t5->buffer_state = NO_MEMORY;
                                return t4;
                            } else {
                                void* t6 = t5->p_temp_vb;
                                u16* t7 = t5->p_temp_ib;
                                u32 t8 = mMaxCapacity;
                                mPolyLineCtx[t0].max_vtx = t8 * 2u;
                                mPolyLineCtx[t0].max_idx = (t8 * 2u) + 512u;
                                t5->p_current_ptr = t6;
                                t5->p_current_idx = t7;
                                t5->buffer_state = READY;
                                t5->used = 0;
                                return 0;
                            }
                        } else {
                            u32 t8 = mMaxCapacity;
                            mPolyLineCtx[t0].max_vtx = t8 * 2u;
                            mPolyLineCtx[t0].max_idx = (t8 * 2u) + 512u;
                            t3->p_current_ptr = t3->p_temp_vb;
                            t3->p_current_idx = t3->p_temp_ib;
                            t3->buffer_state = READY;
                            t3->used = 0;
                            return 0;
                        }
                    } else {
                        s32 t4 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&t3->p_temp_vb, t1 * 64u, &t3->p_temp_ib, (t1 * 4u) + 1024u);
                        DrawCtx* t5 = mPolyLineCtx[t0].p_ctx;
                        t5->temp_vb_size = t1 * 64u;
                        t5->temp_ib_size = (t1 * 4u) + 1024u;
                        if (t4 != 0) {
                            t5->buffer_state = NO_MEMORY;
                            return t4;
                        } else {
                            void* t6 = t5->p_temp_vb;
                            u16* t7 = t5->p_temp_ib;
                            u32 t8 = mMaxCapacity;
                            mPolyLineCtx[t0].max_vtx = t8 * 2u;
                            mPolyLineCtx[t0].max_idx = (t8 * 2u) + 512u;
                            t5->p_current_ptr = t6;
                            t5->p_current_idx = t7;
                            t5->buffer_state = READY;
                            t5->used = 0;
                            return 0;
                        }
                    }
                } else {
                    s32 t4 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&t3->p_temp_vb, t1 * 64u, &t3->p_temp_ib, (t1 * 4u) + 1024u);
                    DrawCtx* t5 = mPolyLineCtx[t0].p_ctx;
                    t5->temp_vb_size = t1 * 64u;
                    t5->temp_ib_size = (t1 * 4u) + 1024u;
                    if (t4 != 0) {
                        t5->buffer_state = NO_MEMORY;
                        return t4;
                    } else {
                        void* t6 = t5->p_temp_vb;
                        u16* t7 = t5->p_temp_ib;
                        u32 t8 = mMaxCapacity;
                        mPolyLineCtx[t0].max_vtx = t8 * 2u;
                        mPolyLineCtx[t0].max_idx = (t8 * 2u) + 512u;
                        t5->p_current_ptr = t6;
                        t5->p_current_idx = t7;
                        t5->buffer_state = READY;
                        t5->used = 0;
                        return 0;
                    }
                }
            } else {
                s32 t4 = (sGpuParticle::mpInstance)->sGpuParticle::allocTempBuffer(&t3->p_temp_vb, t1 * 64u, &t3->p_temp_ib, (t1 * 4u) + 1024u);
                DrawCtx* t5 = mPolyLineCtx[t0].p_ctx;
                t5->temp_vb_size = t1 * 64u;
                t5->temp_ib_size = (t1 * 4u) + 1024u;
                if (t4 != 0) {
                    t5->buffer_state = NO_MEMORY;
                    return t4;
                } else {
                    void* t6 = t5->p_temp_vb;
                    u16* t7 = t5->p_temp_ib;
                    u32 t8 = mMaxCapacity;
                    mPolyLineCtx[t0].max_vtx = t8 * 2u;
                    mPolyLineCtx[t0].max_idx = (t8 * 2u) + 512u;
                    t5->p_current_ptr = t6;
                    t5->p_current_idx = t7;
                    t5->buffer_state = READY;
                    t5->used = 0;
                    return 0;
                }
            }
        } else {
            t3->buffer_state = NO_MEMORY;
            return t2;
        }
    } else {
        return 1;
    }
}

s32 sGpuParticle::ContextPolyline::setParticle(cDraw* p_draw, const sGpuParticle::Particle& particle) {
    return 1;
}

__attribute__((weak)) s32 sGpuParticle::ContextPolyline::setParticle(cDraw* p_draw, const sGpuParticle::Particle* particle, u32 num, const nPrim::Rect& rect) {
    DDON_STUB("sGpuParticle::ContextPolyline::setParticle")
    return {};
}

__attribute__((weak)) s32 sGpuParticle::ContextPolyline::drawParticleArray(cDraw* p_draw, nDraw::PASS_TYPE pass, u32 num, const nPrim::Material& material, s32 depth) {
    DDON_STUB("sGpuParticle::ContextPolyline::drawParticleArray")
    return {};
}

sGpuParticle::ContextPolyline::~ContextPolyline() {
    // Approximate from the ELF
}

void sGpuParticle::ContextPolyline::update(cDraw* p_draw) {
    u32 t0 = p_draw->mJobThreadIndex;
    mDrawCtx[t0].p_texture = nullptr;
    mDrawCtx[t0].used = 0;
    mDrawCtx[t0].p_idx_buffer = nullptr;
    mDrawCtx[t0].p_vtx_buffer = nullptr;
    mDrawCtx[t0].buffer_state = UNALLOCATED;
    mDrawCtx[t0].p_temp_ib = nullptr;
    mDrawCtx[t0].p_temp_vb = nullptr;
    mDrawCtx[t0].temp_ib_size = 0;
    mDrawCtx[t0].temp_vb_size = 0;
    mDrawCtx[t0].drawn = 0;
    DrawCtx* t1 = mPolyLineCtx[t0].p_ctx;
    t1->used = 0;
    t1->p_idx_buffer = nullptr;
    t1->p_vtx_buffer = nullptr;
    t1->buffer_state = UNALLOCATED;
    t1->p_temp_ib = nullptr;
    t1->p_temp_vb = nullptr;
    t1->temp_ib_size = 0;
    t1->temp_vb_size = 0;
    mPolyLineCtx[t0].current_idx = 0;
    mPolyLineCtx[t0].num_vtx = 0;
    mPolyLineCtx[t0].max_vtx = 0;
    mPolyLineCtx[t0].num_idx = 0;
    mPolyLineCtx[t0].max_idx = 0;
}

void sGpuParticle::ContextPolyline::update() {
    this->sGpuParticle::Context::update();
    DrawCtx* t0 = mPolyLineCtx[0].p_ctx;
    t0->used = 0;
    t0->p_idx_buffer = nullptr;
    t0->p_vtx_buffer = nullptr;
    t0->buffer_state = UNALLOCATED;
    t0->p_temp_ib = nullptr;
    t0->p_temp_vb = nullptr;
    t0->temp_ib_size = 0;
    t0->temp_vb_size = 0;
    mPolyLineCtx[0].current_idx = 0;
    mPolyLineCtx[0].num_vtx = 0;
    mPolyLineCtx[0].max_vtx = 0;
    mPolyLineCtx[0].num_idx = 0;
    mPolyLineCtx[0].max_idx = 0;
    DrawCtx* t1 = mPolyLineCtx[1].p_ctx;
    t1->used = 0;
    t1->p_idx_buffer = nullptr;
    t1->p_vtx_buffer = nullptr;
    t1->buffer_state = UNALLOCATED;
    t1->p_temp_ib = nullptr;
    t1->p_temp_vb = nullptr;
    t1->temp_ib_size = 0;
    t1->temp_vb_size = 0;
    mPolyLineCtx[1].current_idx = 0;
    mPolyLineCtx[1].num_vtx = 0;
    mPolyLineCtx[1].max_vtx = 0;
    mPolyLineCtx[1].num_idx = 0;
    mPolyLineCtx[1].max_idx = 0;
    DrawCtx* t2 = mPolyLineCtx[2].p_ctx;
    t2->used = 0;
    t2->p_idx_buffer = nullptr;
    t2->p_vtx_buffer = nullptr;
    t2->buffer_state = UNALLOCATED;
    t2->p_temp_ib = nullptr;
    t2->p_temp_vb = nullptr;
    t2->temp_ib_size = 0;
    t2->temp_vb_size = 0;
    mPolyLineCtx[2].current_idx = 0;
    mPolyLineCtx[2].num_vtx = 0;
    mPolyLineCtx[2].max_vtx = 0;
    mPolyLineCtx[2].num_idx = 0;
    mPolyLineCtx[2].max_idx = 0;
    DrawCtx* t3 = mPolyLineCtx[3].p_ctx;
    t3->used = 0;
    t3->p_idx_buffer = nullptr;
    t3->p_vtx_buffer = nullptr;
    t3->buffer_state = UNALLOCATED;
    t3->p_temp_ib = nullptr;
    t3->p_temp_vb = nullptr;
    t3->temp_ib_size = 0;
    t3->temp_vb_size = 0;
    mPolyLineCtx[3].current_idx = 0;
    mPolyLineCtx[3].num_vtx = 0;
    mPolyLineCtx[3].max_vtx = 0;
    mPolyLineCtx[3].num_idx = 0;
    mPolyLineCtx[3].max_idx = 0;
    DrawCtx* t4 = mPolyLineCtx[4].p_ctx;
    t4->used = 0;
    t4->p_idx_buffer = nullptr;
    t4->p_vtx_buffer = nullptr;
    t4->buffer_state = UNALLOCATED;
    t4->p_temp_ib = nullptr;
    t4->p_temp_vb = nullptr;
    t4->temp_ib_size = 0;
    t4->temp_vb_size = 0;
    mPolyLineCtx[4].current_idx = 0;
    mPolyLineCtx[4].num_vtx = 0;
    mPolyLineCtx[4].max_vtx = 0;
    mPolyLineCtx[4].num_idx = 0;
    mPolyLineCtx[4].max_idx = 0;
    DrawCtx* t5 = mPolyLineCtx[5].p_ctx;
    t5->used = 0;
    t5->p_idx_buffer = nullptr;
    t5->p_vtx_buffer = nullptr;
    t5->buffer_state = UNALLOCATED;
    t5->p_temp_ib = nullptr;
    t5->p_temp_vb = nullptr;
    t5->temp_ib_size = 0;
    t5->temp_vb_size = 0;
    mPolyLineCtx[5].current_idx = 0;
    mPolyLineCtx[5].num_vtx = 0;
    mPolyLineCtx[5].max_vtx = 0;
    mPolyLineCtx[5].num_idx = 0;
    mPolyLineCtx[5].max_idx = 0;
}

