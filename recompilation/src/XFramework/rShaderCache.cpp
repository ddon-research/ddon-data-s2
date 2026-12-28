// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rShaderCache.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cResource.h"
#include "nDrawShader.h"
#include "sShader2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rShaderCache::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rShaderCache::MyDTI rShaderCache::DTI("rShaderCache", &::cResource::DTI, 120ul, 0u, 0u);

MtObject* rShaderCache::MyDTI::newInstance() const {
    return new (16u) rShaderCache;
}

rShaderCache::~rShaderCache() {
    MtMemoryAllocator::getAllocator(rShaderCache::DTI)->memFree(static_cast<void*>(mpHeader));
}

bool rShaderCache::load(MtStream& in) {
    u32 bufsize = in.getLength();
    HEADER* phdr = static_cast<HEADER*>(MtMemoryAllocator::getAllocator(rShaderCache::DTI)->memAlloc(bufsize, 16));
    in.read(phdr, bufsize);
    if (phdr->magic == 0x484353 && phdr->major_version == 0x4035 && phdr->minor_version == MINOR_VERSION) {
        phdr->vs.pcode = phdr->vs.pcode ? reinterpret_cast<char*>(phdr) + reinterpret_cast<uintptr>(phdr->vs.pcode) : nullptr;
        phdr->ps.pcode = phdr->ps.pcode ? reinterpret_cast<char*>(phdr) + reinterpret_cast<uintptr>(phdr->ps.pcode) : nullptr;
        phdr->gs.pcode = phdr->gs.pcode ? reinterpret_cast<char*>(phdr) + reinterpret_cast<uintptr>(phdr->gs.pcode) : nullptr;
        phdr->hs.pcode = phdr->hs.pcode ? reinterpret_cast<char*>(phdr) + reinterpret_cast<uintptr>(phdr->hs.pcode) : nullptr;
        phdr->ds.pcode = phdr->ds.pcode ? reinterpret_cast<char*>(phdr) + reinterpret_cast<uintptr>(phdr->ds.pcode) : nullptr;
        phdr->cs.pcode = phdr->cs.pcode ? reinterpret_cast<char*>(phdr) + reinterpret_cast<uintptr>(phdr->cs.pcode) : nullptr;
        for (u32 i = 0; i < 4; i++) {
            phdr->ia.layouts[i] = sShader2::getInstance()->remapObjectHandle(phdr->ia.layouts[i]);
        }
        if (remappingShaderKey(&phdr->shader_key)) {
            nDraw::FEATURE_LV flv = sShader2::getInstance() ? sShader2::getInstance()->getFeatureLevel() : nDraw::FEATURE_LV_9_3;
            u32 hash[5];
            sShader2::getInstance()->calcShaderVersion(&phdr->shader_key, hash, flv);
            if (hash[0] == phdr->hash[0] && hash[1] == phdr->hash[1] && hash[2] == phdr->hash[2] && hash[3] == phdr->hash[3] && hash[4] == phdr->hash[4]) {
                mpHeader = phdr;
                return true;
            }
        }
    }
    MtMemoryAllocator::getAllocator(rShaderCache::DTI)->memFree(phdr);
    return false;
}

bool rShaderCache::remappingShaderKey(nDraw::SHADER_KEY* pskey) {
    pskey->technique = sShader2::getInstance()->remapObjectHandle(pskey->technique);
    for (u32 i = 0; i < 4; i++) {
        SO_HANDLE handle = pskey->layouts[i];
        if (handle != 0) {
            pskey->layouts[i] = sShader2::getInstance()->remapObjectHandle(handle);
            if (pskey->layouts[i] == 0) {
                return false;
            }
        } else {
            pskey->layouts[i] = 0;
        }
    }
    if (pskey->technique == 0 || pskey->version != 9) {
        return false;
    }
    for (u32 i = 0; i < pskey->key_num; i++) {
        pskey->keys[i].handle = sShader2::getInstance()->remapObjectHandle(pskey->keys[i].handle);
        const nDraw::OBJECT* pobj = sShader2::getInstance()->getObject(pskey->keys[i].handle);
        if (pobj == nullptr) {
            return false;
        }
        switch (pobj->type) {
        case nDraw::OT_CBUFFER:
            pskey->keys[i].pdata = pskey->keys[i].pdata != nullptr ? reinterpret_cast<char*>(pskey) + reinterpret_cast<uintptr>(pskey->keys[i].pdata) : nullptr;
            break;
        case nDraw::OT_TEXTURE:
            break;
        case nDraw::OT_FUNCTION: {
            SO_HANDLE hfunc = sShader2::getInstance()->remapObjectHandle(pskey->keys[i].hdata);
            if (hfunc == 0) {
                return false;
            }
            pskey->keys[i].hdata = hfunc;
            break;
        }
        default:
            return false;
        }
    }
    if (!sShader2::getInstance()->verifyShaderKey(pskey)) {
        MtString strkey = sShader2::getInstance()->convertToString("invalid", pskey);
        return false;
    }
    return true;
}

const MtDTI& rShaderCache::getDTI() const {
    return rShaderCache::DTI;
}

MT_CTSTR rShaderCache::getExt() const {
    return "sch";
}

