// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawMaterialNull.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "nDraw.h"
#include "nDrawMaterial.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::MaterialNull::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::MaterialNull::MyDTI nDraw::MaterialNull::DTI("nDraw::MaterialNull", &::nDraw::Material::DTI, 208ul, 0u, 0u);

MtObject* nDraw::MaterialNull::MyDTI::newInstance() const {
    return new (16u) ::nDraw::MaterialNull;
}

void* nDraw::MaterialNull::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::MaterialNull::DTI)->memAlloc(sz, align, ::nDraw::MaterialNull::DTI.mID);
}

void nDraw::MaterialNull::setState(cDraw* pdraw) {
    const nDraw::SHADER_STATE* v1_0;
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 23824)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24632))) {
        v1_0 = pdraw->mDefaultStates;
    } else {
        if ((pdraw->mES & 128u) != 0) {
            u32 t0 = pdraw->mStateCuePt;
            pdraw->mStateCue[t0].index = 1489;
            pdraw->mStateCue[t0].layout = 0;
            unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24632);
            pdraw->mStateCue[t0].state = pdraw->mContext.states[1489];
            pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
        }
        const nDraw::SHADER_STATE* v0_0 = pdraw->mDefaultStates;
        unsigned long v0_1 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 23824);
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24632) = v0_1;
        pdraw->mContext.states[1489].crc = 1489;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
        v1_0 = v0_0;
    }
    const nDraw::SHADER_STATE* v3_0;
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v1_0) + 23840)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24648))) {
        v3_0 = v1_0;
    } else {
        const nDraw::SHADER_STATE* v2_0;
        unsigned long v2_1;
        if ((pdraw->mES & 128u) == 0) {
            v2_0 = v1_0;
            v2_1 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v1_0) + 23840);
        } else {
            u32 t2 = pdraw->mStateCuePt;
            pdraw->mStateCue[t2].index = 1490;
            pdraw->mStateCue[t2].layout = 0;
            unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24648);
            pdraw->mStateCue[t2].state = pdraw->mContext.states[1490];
            pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
            v2_0 = pdraw->mDefaultStates;
            v2_1 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 23840);
        }
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24648) = v2_1;
        pdraw->mContext.states[1490].crc = 1490;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
        v3_0 = v2_0;
    }
    const nDraw::SHADER_STATE* v5_0;
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v3_0) + 23856)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24664))) {
        v5_0 = v3_0;
    } else {
        const nDraw::SHADER_STATE* v4_0;
        unsigned long v4_1;
        if ((pdraw->mES & 128u) == 0) {
            v4_0 = v3_0;
            v4_1 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v3_0) + 23856);
        } else {
            u32 t4 = pdraw->mStateCuePt;
            pdraw->mStateCue[t4].index = 1491;
            pdraw->mStateCue[t4].layout = 0;
            unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24664);
            pdraw->mStateCue[t4].state = pdraw->mContext.states[1491];
            pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
            v4_0 = pdraw->mDefaultStates;
            v4_1 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 23856);
        }
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24664) = v4_1;
        pdraw->mContext.states[1491].crc = 1491;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
        v5_0 = v4_0;
    }
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v5_0) + 23872)) != (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24680))) {
        unsigned long v6_0;
        if ((pdraw->mES & 128u) == 0) {
            v6_0 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v5_0) + 23872);
        } else {
            u32 t6 = pdraw->mStateCuePt;
            pdraw->mStateCue[t6].index = 1492;
            pdraw->mStateCue[t6].layout = 0;
            unsigned long t7 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24680);
            pdraw->mStateCue[t6].state = pdraw->mContext.states[1492];
            pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
            v6_0 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 23872);
        }
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24680) = v6_0;
        pdraw->mContext.states[1492].crc = 1492;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
    }
    this->::nDraw::Material::setState(pdraw);
}

nDraw::MaterialNull::MaterialNull() : nDraw::Material(0x4AF70B19u) {
}

nDraw::MaterialNull::~MaterialNull() {
}

void nDraw::MaterialNull::createProperty(MtPropertyList& s) {
    this->::nDraw::Material::createProperty(s);
}

MtUI* nDraw::MaterialNull::createUI(MtProperty& prop) {
    return this->::nDraw::Material::createUI(prop);
}

const MtDTI& nDraw::MaterialNull::getDTI() const {
    return nDraw::MaterialNull::DTI;
}

