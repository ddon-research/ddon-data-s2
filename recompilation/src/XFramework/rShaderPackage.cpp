// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rShaderPackage.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "nDraw.h"
#include "nDrawShader.h"
#include "../PS4ENV/src/nShaderObject.h"
#include "sShader2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rShaderPackage::getDTI() const {
    return rShaderPackage::DTI;
}

__attribute__((weak)) bool rShaderPackage::load(MtStream& in) {
    DDON_STUB("rShaderPackage::load")
    return {};
}

MT_CTSTR rShaderPackage::getExt() const {
    return "spkg";
}

const nDraw::SHADER* rShaderPackage::getShader(u64 id) const {
    // Approximate from the ELF
    if (id != 0) {
        CORE* v0_0 = mpCore;
        if (v0_0->ptable[id & 4095ul] != nullptr) {
            for (SHADER_TABLE* v0_1 = v0_0->ptable[id & 4095ul];;) {
                if (id == v0_1->id) {
                    return &v0_0->shaders[v0_1->index];
                } else {
                    if (v0_1->next == 0) {
                        break;
                    } else {
                        if ((&v0_0->tables[v0_1->next]) != nullptr) {
                            v0_1 = &v0_0->tables[v0_1->next];
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    return nullptr;
}

const nDraw::SHADER* rShaderPackage::getShader(u32 id) const {
    // Approximate from the ELF
    if (id != 0) {
        CORE* v0_0 = mpCore;
        if (v0_0->ptable[id & 4095u] != nullptr) {
            for (SHADER_TABLE* v0_1 = v0_0->ptable[id & 4095u];;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1) + 0)) == id) {
                    if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1) + 12)) > -1) {
                        return &v0_0->shaders[v0_1->index];
                    } else {
                        return nullptr;
                    }
                } else {
                    if (v0_1->next == 0) {
                        return nullptr;
                    } else {
                        if ((&v0_0->tables[v0_1->next]) != nullptr) {
                            v0_1 = &v0_0->tables[v0_1->next];
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
    return nullptr;
}

void rShaderPackage::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "ShaderNum", &mHeader.shader_num, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "VertexShaderNum", &mHeader.vs_num, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "PixelShaderNum", &mHeader.ps_num, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "GeometryShaderNum", &mHeader.gs_num, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "InputLayoutNum", &mHeader.ia_num, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShaderTableNum", &mHeader.table_num, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "BodySize", &mHeader.body_size, 1u, 0u);
}

__attribute__((noinline)) rShaderPackage::~rShaderPackage() {
    if (mpCore != nullptr) {
        for (u32 i = 0; i < mHeader.vs_num; ++i) {
            nDraw::HVertexShader pvs = static_cast<nDraw::HVertexShader>(mpCore->vs_list[i].pcode);
            if (pvs != nullptr) {
                (*reinterpret_cast<void (***)(nDraw::HVertexShader)>(pvs))[1](pvs);
            }
        }
    
        for (u32 i = 0; i < mHeader.ia_num; ++i) {
            nDraw::HInputLayout pia = static_cast<nDraw::HInputLayout>(mpCore->ia_list[i].playout);
            if (pia != nullptr) {
                if (reinterpret_cast<void**>(pia)[1] != nullptr) {
                    MtMemoryAllocator::getAllocator(sShader2::DTI)->memFree(reinterpret_cast<void**>(pia)[1]);
                }
                MtMemoryAllocator::getAllocator(sShader2::DTI)->memFree(pia);
            }
        }
    
        for (u32 i = 0; i < mHeader.ps_num; ++i) {
            nDraw::HPixelShader pps = static_cast<nDraw::HPixelShader>(mpCore->ps_list[i].pcode);
            if (pps != nullptr) {
                (*reinterpret_cast<void (***)(nDraw::HPixelShader)>(pps))[1](pps);
            }
        }
    
        for (u32 i = 0; i < mHeader.gs_num; ++i) {
            nDraw::HGeometryShader pgs = static_cast<nDraw::HGeometryShader>(mpCore->gs_list[i].pcode);
            if (pgs != nullptr) {
                (*reinterpret_cast<void (***)(nDraw::HGeometryShader)>(pgs))[1](pgs);
            }
        }
    
        MtMemoryAllocator::getAllocator(rShaderPackage::DTI)->memFree(mpCore);
    }
}

inline rShaderPackage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rShaderPackage::MyDTI rShaderPackage::DTI("rShaderPackage", &::cResource::DTI, 168ul, 0u, 0u);

MtObject* rShaderPackage::MyDTI::newInstance() const {
    return new (16u) rShaderPackage;
}

