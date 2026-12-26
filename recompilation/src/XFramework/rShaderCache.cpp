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

const MtDTI& rShaderCache::getDTI() const {
    return rShaderCache::DTI;
}

MT_CTSTR rShaderCache::getExt() const {
    return "sch";
}

rShaderCache::~rShaderCache() {
    MtMemoryAllocator::getAllocator(rShaderCache::DTI)->memFree(static_cast<void*>(mpHeader));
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

__attribute__((weak)) bool rShaderCache::load(MtStream& in) {
    DDON_STUB("rShaderCache::load")
    return {};
}

inline rShaderCache::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rShaderCache::MyDTI rShaderCache::DTI("rShaderCache", &::cResource::DTI, 120ul, 0u, 0u);

MtObject* rShaderCache::MyDTI::newInstance() const {
    return new (16u) rShaderCache;
}

