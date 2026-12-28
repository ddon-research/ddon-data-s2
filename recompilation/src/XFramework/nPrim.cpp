// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPrim.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "sPrimitive.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nPrim::PrimVertex::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPrim::PrimVertex::MyDTI nPrim::PrimVertex::DTI("nPrim::PrimVertex", &::MtObject::DTI, 96ul, 0u, 0u);

MtObject* nPrim::PrimVertex::MyDTI::newInstance() const {
    return new (16u) PrimVertex(ENABLE_ALL);
}

s32 nPrim::calcDepthOrder(const MtVector3& pos, const MtVector4& v_vec, f32 pers_rt) {
    return static_cast<s32>((static_cast<int>(static_cast<long>(pers_rt * (v_vec.w + (((v_vec.x * pos.x) + (v_vec.y * pos.y)) + (v_vec.z * pos.z))))) <= 32765) ? static_cast<unsigned int>(static_cast<long>(pers_rt * (v_vec.w + (((v_vec.x * pos.x) + (v_vec.y * pos.y)) + (v_vec.z * pos.z))))) : 32765u);
}

s32 nPrim::calcDepthOrder2D(f32, const MtVector4&) {
    return 0;
}

void nPrim::PrimVertex::createProperty(MtPropertyList& prop_list) {
    if (attr & 1) {
        prop_list << MtProperty(static_cast<MtObject*>(this), "mPos", &pos, 0u, 0u);
    }
    if (attr & 2) {
        prop_list << MtProperty(static_cast<MtObject*>(this), "mColor", &col, 0u, 0u);
    }
    if (attr & 4) {
        prop_list << MtProperty(static_cast<MtObject*>(this), "mScale", &scale, 0u, 0u);
    }
    if (attr & 8) {
        prop_list << MtProperty(static_cast<MtObject*>(this), "mHdrIntensity", &hdr_intensity, 0u, 0u);
    }
    if (attr & 16) {
        prop_list << MtProperty(static_cast<MtObject*>(this), "mBinormal", &binormal, 0u, 0u);
    }
    if (attr & 32) {
        prop_list << MtProperty(static_cast<MtObject*>(this), "mTexCoordU", &tex_u, 0u, 0u);
        prop_list << MtProperty(static_cast<MtObject*>(this), "mTexCoordV", &tex_v, 0u, 0u);
    }
    if (attr & 64) {
        prop_list << MtProperty(static_cast<MtObject*>(this), "mNormal", &normal, 0u, 0u);
    }
    if (attr & 128) {
        prop_list << MtProperty(static_cast<MtObject*>(this), "mTangent", &tangent, 0u, 0u);
    }
}

MtUI* nPrim::PrimVertex::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nPrim::setAlphaBlendState(cDraw* p_draw, const nPrim::Material& material) {
    if (sPrimitive::getInstance() == nullptr) {
        return;
    }
    cBlendState::eDefaultBState bs = static_cast<cBlendState::eDefaultBState>(material.bs_idx);
    p_draw->setBlendState(sPrimitive::getInstance()->getPrimBlendState()->getBlendStateHandle(bs), MtColor::White);
}

s32 nPrim::beginBranch(cDraw* p_draw, cDraw* sub_draw, u32 nsub_draw, bool use_vscr) {
    return (sPrimitive::mpInstance)->beginBranch(p_draw, sub_draw, nsub_draw, use_vscr);
}

s32 nPrim::endBranch(cDraw* p_draw, cDraw* sub_draw, u32 nsub_draw) {
    return (sPrimitive::mpInstance)->endBranch(p_draw, sub_draw, nsub_draw);
}

const MtDTI& nPrim::PrimVertex::getDTI() const {
    return nPrim::PrimVertex::DTI;
}

inline void* nPrim::PrimVertex::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nPrim::PrimVertex::DTI)->memAlloc(sz, align, ::nPrim::PrimVertex::DTI.getID());
}

