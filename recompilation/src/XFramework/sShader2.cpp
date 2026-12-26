// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sShader2.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCRC.h"
#include "../MT/MtCipher.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDebug.h"
#include "../MT/MtFile.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cArea.h"
#include "cResource.h"
#include "cSystem.h"
#include "../PS4ENV/src/d3d11typesPS4.h"
#include "nDraw.h"
#include "nDrawBlendState.h"
#include "nDrawDepthStencilState.h"
#include "nDrawInputLayout.h"
#include "nDrawRasterizerState.h"
#include "nDrawResource.h"
#include "nDrawSamplerState.h"
#include "nDrawShader.h"
#include "../PS4ENV/src/nShaderDesc.h"
#include "../PS4ENV/src/nShaderObject.h"
#include "rArchive.h"
#include "rShader2.h"
#include "rShaderCache.h"
#include "rShaderPackage.h"
#include "sArea.h"
#include "sRender.h"
#include "sResource.h"
#include "sUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using s32 = int;
static __attribute__((used)) s32 compareForShader2(const void* pIndex1, const void* pIndex2) {
    DDON_STUB("compareForShader2")
    return {};
}

const MtDTI& sShader2::getDTI() const {
    return sShader2::DTI;
}

void* sShader2::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sShader2::DTI)->memAlloc(sz, align, sShader2::DTI.mID);
}

sShader2::~sShader2() {
    if (mpRootShaderPackage != nullptr) {
        mpRootShaderPackage->release();
        mpRootShaderPackage = nullptr;
    }
    if (mpSegmentShaderPackage != nullptr) {
        mpSegmentShaderPackage->release();
        mpSegmentShaderPackage = nullptr;
    }
    for (u32 i = 0; i < MAX_EXTEND_PACKAGE; ++i) {
        if (mpExtendShaderPackage[i] != nullptr) {
            mpExtendShaderPackage[i]->release();
            mpExtendShaderPackage[i] = nullptr;
        }
    }
    while (mShaderQueryReadPt < mShaderQueryWritePt) {
        SHADER_QUERY* pquery = &mShaderQuery[mShaderQueryReadPt & (MAX_SHADER_QUERY - 1)];
        if (pquery->pcache != nullptr) {
            pquery->pcache->release();
            pquery->pcache = nullptr;
        }
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pquery->pshaderkey);
        pquery->pshaderkey = nullptr;
        ++mShaderQueryReadPt;
    }
    for (u32 i = 0; i < mObjectNum; ++i) {
        const nDraw::OBJECT* pobj = mpObjects[i];
        if (pobj == nullptr) {
            continue;
        }
        switch (pobj->type) {
        case nDraw::OT_SAMPLER:
        case nDraw::OT_BLEND:
        case nDraw::OT_DEPTHSTENCIL:
        case nDraw::OT_RASTERIZER:
        case nDraw::OT_INPUTLAYOUT:
        case nDraw::OT_SAMPLERCMP: {
            nDraw::SHADER_STATE* pstate = &mShaderStates[i];
            nDraw::Resource* pres = static_cast<nDraw::Resource*>(pstate->pvalue);
            if (pres != nullptr) {
                pres->release();
            }
            break;
        }
        default:
            break;
        }
    }
    for (u32 i = 0; i < mCacheNum; ++i) {
        sShader2* t1;
        t1->freeShaderCache(&mCaches[i]);
    }
    for (u32 i = 0; i < mShaderNum; ++i) {
        MtMemoryAllocator::getAllocator(sShader2::DTI)->memFree(mShaders[i].pshader);
        mShaders[i].pshader = nullptr;
    }
    if (mpNullMaterial != nullptr) {
        // workaround
        reinterpret_cast<nDraw::Resource*>(mpNullMaterial)->release();
        mpNullMaterial = nullptr;
    }
    if (mpShader != nullptr) {
        mpShader->release();
        mpShader = nullptr;
    }
    mpObjects = nullptr;
    mObjectNum = 0;
    MtMemoryAllocator::getAllocator(sShader2::DTI)->memFree(mObjectInfos);
    MtMemoryAllocator::getAllocator(sShader2::DTI)->memFree(mObjectIndices);
    MtMemoryAllocator::getAllocator(sShader2::DTI)->memFree(mpRemapObjectHandleSearchAccessTable);
    mpInstance = nullptr;
}

static auto ddon_emit_0x01ba73c0 __attribute__((used)) = &sShader2::isDynamicShaderLoading;

void sShader2::setDynamicShaderLoading(bool v) {
    if (mDynamicShaderLoading == v) {
        return;
    }
    mDynamicShaderLoading = v;
    if (mShaderNum == 0) {
        mShaderNum = 0;
        return;
    }
    u32 i = 0;
    do {
        MtMemoryAllocator::getAllocator(sShader2::DTI)->memFree(static_cast<void*>(mShaders[i].pshader));
        mShaders[i].pshader = nullptr;
        i += 1u;
    } while (i < mShaderNum);
    mShaderNum = 0;
}

__attribute__((weak)) void sShader2::move() {
    DDON_STUB("sShader2::move")
    /* stub */
}

void sShader2::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "ClearShader", static_cast<MT_MFUNC>(&::sShader2::reloadShaders), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mpShader", "resource", static_cast<void*>(&mpShader), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShaderNum", &mShaderNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCacheNum", &mCacheNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mDynamicShaderLoading", reinterpret_cast<MT_MFUNC>(&::sShader2::isDynamicShaderLoading), reinterpret_cast<MT_MFUNC>(&::sShader2::setDynamicShaderLoading), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mTraceHLSLCode", &mTraceHLSLCode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTracePreHLSLCode", &mTracePreHLSLCode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTracePreAssemblyCode", &mTracePreAssemblyCode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseReferenceShader", &mUseReferenceShader, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConflictSIDNum", &mConflictSIDNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDuplicatedShader", &mDuplicatedShader, 1u, 0u);
}

MtUI* sShader2::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

nDraw::FEATURE_LV sShader2::getFeatureLevel() {
    if ((sRender::mpInstance) != nullptr) {
        return (sRender::mpInstance)->mFeatureLevel;
    } else {
        return nDraw::FEATURE_LV_PS4;
    }
}

MT_CTSTR sShader2::getProfile(nDraw::FEATURE_LV flv) {
    nDraw::FEATURE_LV v0_3;
    if (flv != nDraw::FEATURE_LV_CURRENT) {
        v0_3 = flv;
    } else {
        v0_3 = getFeatureLevel();
    }
    if (static_cast<unsigned int>(v0_3) <= 12) {
        return [](unsigned int x) -> const char* { switch (x) { case 0u: return "DX9_64"; case 1u: return "DX9_64"; case 2u: return "DX9_64"; case 3u: return "DX10_64"; case 4u: return "DX101_64"; case 5u: return "DX11_64"; case 6u: return "X360"; case 7u: return "PS3"; case 8u: return "Undefined"; case 9u: return "VITA"; case 10u: return "CAFE"; case 11u: return "PS4"; case 12u: return "XB1"; default: return "DX9_64"; } }(v0_3);
    }
    return "Undefined";
}

MT_CTSTR sShader2::getReferenceShaderPrefix() {
    return "rf";
}

SO_HANDLE sShader2::remapObjectHandle(SO_HANDLE handle) const {
    if (mObjectNum == 0) {
        return 0;
    }
    u32 id = handle & 0xfffff000u;
    if (mObjectNum <= 2) {
        for (u32 i = 0; i < mObjectNum; ++i) {
            if ((mObjectInfos[i].id << 12) == id) {
                return id | i;
            }
        }
        return 0;
    }
    u32 NowLeft = 0;
    u32 NowRight = mObjectNum - 1;
    bool loop = true;
    while (loop) {
        const u32 NowCenter = (NowLeft + NowRight) >> 1;
        const u32 NowIndex = mpRemapObjectHandleSearchAccessTable[NowCenter];
        const nDraw::OBJECT_INFO* pObjectInfo = &mObjectInfos[NowIndex];
        const SO_HANDLE NowHandle = pObjectInfo->id << 12;
        if (NowHandle == id) {
            return id | NowIndex;
        }
        if (NowLeft >= NowRight) {
            break;
        }
        if (NowHandle < id) {
            NowLeft = NowCenter + 1;
        } else {
            if (NowCenter == 0) {
                break;
            }
            NowRight = NowCenter - 1;
        }
    }
    return 0;
}

SO_HANDLE sShader2::getObjectHandle(u32 index) {
    return index | ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mObjectInfos[index]) + 0)) * 4096u);
}

const nDraw::SHADER* sShader2::requestShader(SO_HANDLE technique, u32 tech_pass, const nDraw::SHADER_STATE* states, const SO_HANDLE* layouts, u32 encode_targets, SO_HANDLE dummy_technique) {
    const nDraw::TECHNIQUE* ptech = static_cast<const nDraw::TECHNIQUE*>(getObject(technique));
    const nDraw::PASS* ppass = &ptech->passes[tech_pass];
    const nDraw::SHADER* pshader;
    if (mDynamicShaderLoading) {
        u32 id_h;
        u32 id_l = calcShaderID(ppass, states, layouts, encode_targets, &id_h);
        u64 id = (static_cast<u64>(id_h) << 32) | id_l;
        pshader = getShader(id);
        if (pshader != nullptr) {
            return pshader;
        }
        MT_CTSTR segment = ptech->segmentation ? mCurrentSegment : nullptr;
        MT_CHAR path[64];
        getShaderCachePath(path, segment, id);
        if (mUseReferenceShader) {
            nDraw::SHADER_STATE backup[8];
            for (u32 i = 0; i < mReferenceFunctionNum; i++) {
                const u32 index = mReferenceFunction[i].target_index;
                backup[i] = states[index];
                const_cast<nDraw::SHADER_STATE*>(states)[index] = mReferenceFunction[i].reference_state;
            }
            u32 ref_id_h = 0;
            u32 ref_id_l = calcShaderID(ppass, states, layouts, encode_targets, &ref_id_h);
            const u64 ref_id = (static_cast<u64>(ref_id_h) << 32) | ref_id_l;
            if (ref_id != id) {
                pshader = getShader(ref_id);
                if (pshader != nullptr) {
                    return pshader;
                }
            }
            for (u32 i = 0; i < mReferenceFunctionNum; i++) {
                const_cast<nDraw::SHADER_STATE*>(states)[mReferenceFunction[i].target_index] = backup[i];
            }
        }
        if (dummy_technique != 0) {
            ptech = static_cast<const nDraw::TECHNIQUE*>(getObject(dummy_technique));
            ppass = ptech->passes;
            id_l = calcShaderID(ppass, states, layouts, encode_targets, &id_h);
            id = (static_cast<u64>(id_h) << 32) | id_l;
            pshader = getShader(id);
            if (pshader != nullptr) {
                return pshader;
            }
            segment = ptech->segmentation ? mCurrentSegment : nullptr;
            getShaderCachePath(path, segment, id);
            technique = dummy_technique;
            tech_pass = 0;
        }
        lock();
        pshader = getShader(id);
        if (pshader != nullptr) {
            unlock();
            return pshader;
        }
        rShaderCache* pcache = static_cast<rShaderCache*>(sResource::getInstance()->create(rShaderCache::DTI, path, sResource::MODE_BLOCKING));
        if (pcache == nullptr) {
            nDraw::SHADER_KEY* pskey = createShaderKey(id, technique, tech_pass, states, layouts, encode_targets);
            MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pskey);
            pshader = nullptr;
        } else {
            while (!pcache->isUsage()) {
                ::sceKernelUsleep(1000u);
            }
            pshader = createShader(pcache->getID(), pcache->getVSCode(), pcache->getGSCode(), pcache->getPSCode(), pcache->getInput(), pcache->getHSCode(), pcache->getDSCode(), pcache->getCSCode(), ptech->segmentation);
            pcache->release();
        }
        unlock();
    } else {
        u32 id32 = calcShaderID(ppass, states, layouts, encode_targets, nullptr);
        pshader = getShader(id32);
        if (pshader != nullptr) {
            return pshader;
        }
        u32 id_h;
        u32 id_l = calcShaderID(ppass, states, layouts, encode_targets, &id_h);
        u64 id = (static_cast<u64>(id_h) << 32) | id_l;
        pshader = getShader(id);
        if (pshader != nullptr) {
            return pshader;
        }
        if (mUseReferenceShader) {
            nDraw::SHADER_STATE backup[8];
            for (u32 i = 0; i < mReferenceFunctionNum; i++) {
                const u32 index = mReferenceFunction[i].target_index;
                backup[i] = states[index];
                const_cast<nDraw::SHADER_STATE*>(states)[index] = mReferenceFunction[i].reference_state;
            }
            u32 ref_id_h = 0;
            u32 ref_id_l = calcShaderID(ppass, states, layouts, encode_targets, &ref_id_h);
            const u64 ref_id = (static_cast<u64>(ref_id_h) << 32) | ref_id_l;
            if (ref_id != id) {
                pshader = getShader(ref_id);
                if (pshader != nullptr) {
                    return pshader;
                }
            }
            for (u32 i = 0; i < mReferenceFunctionNum; i++) {
                const_cast<nDraw::SHADER_STATE*>(states)[mReferenceFunction[i].target_index] = backup[i];
            }
        }
        if (dummy_technique != 0) {
            ptech = static_cast<const nDraw::TECHNIQUE*>(getObject(dummy_technique));
            ppass = ptech->passes;
            id_l = calcShaderID(ppass, states, layouts, encode_targets, &id_h);
            id = (static_cast<u64>(id_h) << 32) | id_l;
            pshader = getShader(id);
            if (pshader != nullptr) {
                return pshader;
            }
        }
    }
    return pshader;
}

void sShader2::reloadShaders() {
    if (sRender::getInstance()->isParallelRendering()) {
        return;
    }
    char path[512];
    sprintf(path, "%s\\sc\\%s", sResource::getInstance()->getNativePath(), getProfile(getFeatureLevel()));
    MtFile::removeDirectoryEx(path);
    while (mShaderQueryReadPt < mShaderQueryWritePt) {
        SHADER_QUERY* pquery = &mShaderQuery[mShaderQueryReadPt & 0x3ffu];
        if (pquery->pcache != nullptr) {
            pquery->pcache->release();
            pquery->pcache = nullptr;
        }
        MtMemory::getAllocator(7)->memFree(pquery->pshaderkey);
        pquery->pshaderkey = nullptr;
        mShaderQueryReadPt++;
    }
    mShaderQueryReadPt = 0;
    mShaderQueryWritePt = 0;
    for (u32 i = 0; i < mCacheNum; i++) {
        freeShaderCache(&mCaches[i]);
    }
    for (u32 i = 0; i < mShaderNum; i++) {
        getAllocator()->memFree(mShaders[i].pshader);
        mShaders[i].pshader = nullptr;
    }
    memset(mCaches, 0, sizeof(mCaches));
    memset(mShaders, 0, sizeof(mShaders));
    mCacheNum = 0;
    mShaderNum = 0;
}

u32 sShader2::calcShaderID(const nDraw::PASS* ppass, const nDraw::SHADER_STATE* states, const SO_HANDLE* layouts, u32 encode_targets, u32* phigh_id) {
    const u32 MAX_CRC = 256;
    u32 crc[MAX_CRC];
    u32* pcrc = crc;
    for (u32 i = 0; i < 4; i++) {
        if (layouts[i] != 0) {
            *pcrc++ = (layouts[i] & 0xfffff000) | i;
        }
    }
    *pcrc++ = encode_targets;
    if (ppass->vs_handle != 0) {
        pcrc = addShaderCRC(ppass->vs_handle, states, pcrc);
    }
    if (ppass->hs_handle != 0) {
        pcrc = addShaderCRC(ppass->hs_handle, states, pcrc);
    }
    if (ppass->ds_handle != 0) {
        pcrc = addShaderCRC(ppass->ds_handle, states, pcrc);
    }
    if (ppass->gs_handle != 0) {
        pcrc = addShaderCRC(ppass->gs_handle, states, pcrc);
    }
    if (ppass->ps_handle != 0) {
        pcrc = addShaderCRC(ppass->ps_handle, states, pcrc);
    }
    if (ppass->cs_handle != 0) {
        pcrc = addShaderCRC(ppass->cs_handle, states, pcrc);
    }
    u32 crc_num = pcrc - crc;
    if (phigh_id != nullptr) {
        *phigh_id = MtCRC::getHashBlock32(crc, crc_num * sizeof(u32), 0xffffffff);
    }
    return calcShaderHash(crc, crc_num * sizeof(u32), 0x811c9dc5);
}

__attribute__((weak)) void sShader2::calcShaderVersion(const nDraw::SHADER_KEY* pskey, u32* hash, nDraw::FEATURE_LV flv) {
    DDON_STUB("sShader2::calcShaderVersion")
    /* stub */
}

__attribute__((weak)) nDraw::HVertexShader sShader2::createVertexShader(nDraw::SHADER_CODE* pshader, bool asEs) {
    DDON_STUB("sShader2::createVertexShader")
    return {};
}

__attribute__((weak)) nDraw::HPixelShader sShader2::createPixelShader(nDraw::SHADER_CODE* pshader) {
    DDON_STUB("sShader2::createPixelShader")
    return {};
}

__attribute__((weak)) nDraw::HGeometryShader sShader2::createGeometryShader(nDraw::SHADER_CODE* pshader) {
    DDON_STUB("sShader2::createGeometryShader")
    return {};
}

__attribute__((weak)) nDraw::HInputLayout sShader2::createInputLayout(nDraw::SHADER_INPUT* pinput, nDraw::SHADER_CODE* pshader) {
    DDON_STUB("sShader2::createInputLayout")
    return {};
}

__attribute__((weak)) MtString sShader2::convertToString(MT_CTSTR path, const nDraw::SHADER_KEY* pskey) {
    DDON_STUB("sShader2::convertToString")
    __builtin_unreachable();
}

bool sShader2::verifyShaderKey(const nDraw::SHADER_KEY* pskey) {
    const nDraw::OBJECT** pobjects = mpObjects;
    const nDraw::SHADER_STATE* shaderstates = mShaderStates;
    
    for (u32 i = 0; i < sizeof(pskey->layouts) / sizeof(pskey->layouts[0]); ++i) {
        if (pskey->layouts[i] && !shaderstates[pskey->layouts[i] & 0xfffu].pvalue) {
            return false;
        }
    }
    
    const nDraw::OBJECT* pobj = pobjects[pskey->technique & 0xfffu];
    if (pobj->type != nDraw::OT_TECHNIQUE) {
        return false;
    }
    const char* ptech = reinterpret_cast<const char*>(pobj);
    const size_t t1 = pskey->tech_pass;
    if (t1 >= *reinterpret_cast<const u16*>(ptech + 0x28)) {
        return false;
    }
    
    nDraw::SHADER_STATE* states = static_cast<nDraw::SHADER_STATE*>(
        MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(sizeof(mShaderStates), 0x10));
    __builtin_memcpy(states, shaderstates, sizeof(mShaderStates));
    
    for (u32 i = 0; i < pskey->key_num; ++i) {
        const nDraw::SHADER_OBJECT_KEY* pkey = &pskey->keys[i];
        SO_HANDLE handle = pkey->handle;
        const nDraw::OBJECT* pobj = pobjects[handle & 0xfffu];
        if (pobj->type == nDraw::OT_FUNCTION) {
            SO_HANDLE function_handle = pkey->hdata;
            states[handle & 0xfffu].pvalue = shaderstates[function_handle & 0xfffu].pvalue;
            states[handle & 0xfffu].crc = ((handle ^ function_handle) & 0xfffff000u) |
                                         (function_handle & 0xfffu);
        } else if (pobj->type == nDraw::OT_TEXTURE) {
            states[handle & 0xfffu].crc = pkey->hdata;
        }
    }
    
    const nDraw::PASS* ppass = reinterpret_cast<const nDraw::PASS*>(
        reinterpret_cast<const char (*)[0x30]>(ptech + 0x30)[t1]);
    u32 id_h;
    u32 id_l = calcShaderID(ppass, states, pskey->layouts, pskey->encode_targets, &id_h);
    u64 sid = (static_cast<u64>(id_h) << 32) | id_l;
    MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(states);
    return pskey->id == sid;
}

__attribute__((weak)) const nDraw::SHADER* sShader2::createShader(u64 id, nDraw::SHADER_CODE* pvshader, nDraw::SHADER_CODE* pgshader, nDraw::SHADER_CODE* ppshader, nDraw::SHADER_INPUT* pinput, nDraw::SHADER_CODE* phshader, nDraw::SHADER_CODE* pdshader, nDraw::SHADER_CODE* pcshader, bool segmentation) {
    DDON_STUB("sShader2::createShader")
    return nullptr;
}

nDraw::SHADER_KEY* sShader2::createShaderKey(u64 id, SO_HANDLE technique, u32 tech_pass, const nDraw::SHADER_STATE* states, const SO_HANDLE* layouts, u32 encode_targets) {
    const char* ptech = reinterpret_cast<const char*>(mpObjects[technique & 0xfffu]);
    const size_t t2 = tech_pass;
    const auto* t1 = reinterpret_cast<const SO_HANDLE (*)[0x30 / sizeof(SO_HANDLE)]>(ptech + 0x30);
    u32 keynum = 0;
    const auto& ppass = t1[t2];
    if (ppass[1])
        calcShaderObjectKey(ppass[1], states, keynum);
    if (ppass[3])
        calcShaderObjectKey(ppass[3], states, keynum);
    if (ppass[4])
        calcShaderObjectKey(ppass[4], states, keynum);
    if (ppass[2])
        calcShaderObjectKey(ppass[2], states, keynum);
    if (ppass[0])
        calcShaderObjectKey(ppass[0], states, keynum);
    if (ppass[5])
        calcShaderObjectKey(ppass[5], states, keynum);
    
    u32 keysize = static_cast<u32>(sizeof(nDraw::SHADER_KEY)) + keynum * static_cast<u32>(sizeof(nDraw::SHADER_OBJECT_KEY));
    nDraw::SHADER_KEY* pskey = static_cast<nDraw::SHADER_KEY*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(keysize, 16));
    memset(pskey, 0, keysize);
    pskey->id = id;
    pskey->size = 0;
    pskey->version = 9;
    pskey->encode_targets = encode_targets;
    pskey->technique = technique;
    pskey->tech_pass = static_cast<u16>(tech_pass);
    pskey->key_num = 0;
    for (u32 i = 0; i < sizeof(pskey->layouts) / sizeof(pskey->layouts[0]); ++i)
        pskey->layouts[i] = layouts[i];
    
    if (ppass[1])
        createShaderObjectKey(ppass[1], states, pskey);
    if (ppass[3])
        createShaderObjectKey(ppass[3], states, pskey);
    if (ppass[4])
        createShaderObjectKey(ppass[4], states, pskey);
    if (ppass[2])
        createShaderObjectKey(ppass[2], states, pskey);
    if (*reinterpret_cast<const SO_HANDLE*>(t1 + t2))
        createShaderObjectKey(*reinterpret_cast<const SO_HANDLE*>(t1 + t2), states, pskey);
    if (ppass[5])
        createShaderObjectKey(ppass[5], states, pskey);
    
    pskey->size = static_cast<u32>(sizeof(nDraw::SHADER_KEY)) + pskey->key_num * static_cast<u32>(sizeof(nDraw::SHADER_OBJECT_KEY));
    return pskey;
}

void sShader2::createShaderObjectKey(SO_HANDLE handle, const nDraw::SHADER_STATE* states, nDraw::SHADER_KEY* pskey) {
    auto hasKey = [](const nDraw::SHADER_KEY* pkeys, SO_HANDLE key) -> bool {
        for (u32 i = 0; i < pkeys->key_num; i++) {
            if (pkeys->keys[i].handle == key) {
                return true;
            }
        }
        return false;
    };
    const nDraw::OBJECT_INFO* info = mObjectInfos;
    const nDraw::OBJECT_INFO* pinfo = &info[handle & 0xFFFu];
    const u16* indices = pinfo->indices;
    for (u32 i = 0; i < pinfo->function_num; i++) {
        u16 index = *indices++;
        SO_HANDLE handle = states[index].crc;
        if (handle >= 0x1000u && info[index].id != info[handle & 0xFFFu].id) {
            if (!hasKey(pskey, (info[index].id << 12) | index)) {
                nDraw::SHADER_OBJECT_KEY* pkey = &pskey->keys[pskey->key_num++];
                pkey->handle = (info[index].id << 12) | index;
                pkey->hdata = (info[handle & 0xFFFu].id << 12) | (handle & 0xFFFu);
            }
        }
        createShaderObjectKey(handle, states, pskey);
    }
    for (u32 i = 0; i < pinfo->object_num; i++) {
        u16 index = *indices++;
        if (states[index].crc != 0) {
            const nDraw::OBJECT* pobj = mpObjects[index];
            if (pobj->type == nDraw::OT_TEXTURE) {
                if (!hasKey(pskey, (info[index].id << 12) | index)) {
                    nDraw::SHADER_OBJECT_KEY* pkey = &pskey->keys[pskey->key_num++];
                    pkey->handle = (info[index].id << 12) | index;
                    pkey->hdata = states[index].crc;
                }
            }
        }
    }
}

void sShader2::calcShaderObjectKey(SO_HANDLE handle, const nDraw::SHADER_STATE* states, u32& key_num) {
    // Approximate from the ELF
    const nDraw::OBJECT_INFO* info = mObjectInfos;
    unsigned int v1_0;
    const u16* v1_3;
    if ((info[handle & 4095u].function_num & 63u) == 0) {
        v1_0 = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(&info[handle & 4095u]) + 0);
        v1_3 = info[handle & 4095u].indices;
    } else {
        const u16* p0_3 = info[handle & 4095u].indices;
        for (unsigned int i0_9 = 0;;) {
            const u32 t0 = states[*p0_3].crc;
            if (t0 > 4095u) {
                if (((info[t0 & 4095u].id ^ info[*p0_3].id) & 0xFFFFFu) != 0) {
                    key_num = (key_num) + 1u;
                }
            }
            calcShaderObjectKey(t0, states, key_num);
            if ((i0_9 + 1u) < info[handle & 4095u].function_num) {
                p0_3 += 1;
                i0_9 += 1u;
            } else {
                v1_0 = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(&info[handle & 4095u]) + 0);
                v1_3 = &p0_3[1];
                break;
            }
        }
    }
    if (v1_0 > 0x3FFFFFFu) {
        unsigned int v2_0 = v1_0;
        for (unsigned int i2_1 = 0;;) {
            if (states[v1_3[i2_1]].crc != 0) {
                if ((mpObjects[v1_3[i2_1]]->type & 63u) == 1) {
                    key_num = (key_num) + 1u;
                    if ((i2_1 + 1u) < info[handle & 4095u].object_num) {
                        v2_0 = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(&info[handle & 4095u]) + 0);
                        i2_1 = i2_1 + 1u;
                    } else {
                        break;
                    }
                } else {
                    if ((i2_1 + 1u) < (v2_0 >> 26)) {
                        i2_1 = i2_1 + 1u;
                    } else {
                        break;
                    }
                }
            } else {
                if ((i2_1 + 1u) < (v2_0 >> 26)) {
                    i2_1 = i2_1 + 1u;
                } else {
                    break;
                }
            }
        }
    }
}

__attribute__((weak)) u32 sShader2::createParam(nDraw::SHADER* pshader, nDraw::SHADER_CODE* pcode, nDraw::SHADER_PARAMINFO* pinfo, nDraw::SHADER_PARAM* params, nDraw::SHADER_TYPE shader_type) {
    DDON_STUB("sShader2::createParam")
    return {};
}

__attribute__((weak)) nDraw::HVertexShader sShader2::addVertexShader(nDraw::SHADER_CODE* pshader, bool segmentation, bool asEs) {
    DDON_STUB("sShader2::addVertexShader")
    return {};
}

__attribute__((weak)) nDraw::HPixelShader sShader2::addPixelShader(nDraw::SHADER_CODE* pshader, bool segmentation) {
    DDON_STUB("sShader2::addPixelShader")
    return {};
}

__attribute__((weak)) nDraw::HGeometryShader sShader2::addGeometryShader(nDraw::SHADER_CODE* pshader, bool segmentation) {
    DDON_STUB("sShader2::addGeometryShader")
    return {};
}

nDraw::HInputLayout sShader2::addInputLayout(nDraw::SHADER_INPUT* pinput, nDraw::SHADER_CODE* pshader, bool segmentation) {
    if (pshader == nullptr) {
        return nullptr;
    }
    u32 crc = MtCRC::getHashBlock32(&pshader->crc, sizeof(pshader->crc), pinput->crc);
    for (u32 i = 0; i < mCacheNum; i++) {
        SHADER_CACHE* pcache = &mCaches[i];
        if (pcache->type != SHADER_CACHE_IA) {
            continue;
        }
        if (pcache->crc == crc && pcache->segment == segmentation) {
            return pcache->pshader.ia;
        }
    }
    nDraw::HInputLayout pia = createInputLayout(pinput, pshader);
    SHADER_CACHE* pcache = &mCaches[mCacheNum++];
    pcache->crc = crc;
    pcache->type = SHADER_CACHE_IA;
    pcache->shared = 0;
    pcache->pshader.ia = pia;
    pcache->segment = segmentation;
    return pia;
}

__attribute__((weak)) u32* sShader2::addShaderCRC(SO_HANDLE handle, const nDraw::SHADER_STATE* states, u32* pcrc) {
    DDON_STUB("sShader2::addShaderCRC")
    return nullptr;
}

__attribute__((weak)) void sShader2::initObjectTable() {
    DDON_STUB("sShader2::initObjectTable")
    /* stub */
}

u32* sShader2::addOutputObjectsCRC(sShader2::CONTEXT* pcontext, const nDraw::OBJECT* pobj, u32* pcrc) {
    if (pobj == nullptr) {
        return pcrc;
    }
    
    const u32 n = pcontext->output_num;
    for (u32 i = 0; i < n; ++i) {
        if (pcontext->poutputs[i] == pobj) {
            return pcrc;
        }
    }
    
    if (pobj->type == nDraw::OT_FUNCTION) {
        const nDraw::FUNCTION* pfunc = reinterpret_cast<const nDraw::FUNCTION*>(pobj);
        // workaround
        if ((*reinterpret_cast<const volatile u64*>(reinterpret_cast<const char*>(pfunc) + 0x28) & 0x3ff00000000ULL) != 0) {
            u32 i = 0;
            do {
                const u32 index = (*reinterpret_cast<const u16* const*>(reinterpret_cast<const char*>(pfunc) + 0x50))[i];
                const nDraw::OBJECT* psobj = pcontext->pobjects[index];
                if (psobj->type == nDraw::OT_FUNCTION && pcontext->states != nullptr) {
                    if (pcontext->states[index].pvalue != nullptr) {
                        psobj = static_cast<const nDraw::OBJECT*>(pcontext->states[index].pvalue);
                    }
                }
                pcrc = addOutputObjectsCRC(pcontext, psobj, pcrc);
                ++i;
            } while (i < (*reinterpret_cast<const u32*>(reinterpret_cast<const char*>(pfunc) + 0x2c) & 0x3ffu));
        }
    }
    
    *pcrc++ = pobj->hash;
    return pcrc;
}

__attribute__((weak)) void sShader2::changeShaderSegment(cArea* parea) {
    DDON_STUB("sShader2::changeShaderSegment")
    /* stub */
}

__attribute__((weak)) void sShader2::initShader(rShader2* pshader) {
    DDON_STUB("sShader2::initShader")
    /* stub */
}

rShaderPackage* sShader2::loadShaderPackage(MT_CTSTR segment, MtStream* p_stream) {
    nDraw::FEATURE_LV flv = getFeatureLevel();
    MT_CHAR spath[1024];
    MT_CHAR apath[1024];
    if (segment != nullptr) {
        sprintf(spath, "sc\\%s\\%s", getProfile(flv), segment);
        sprintf(apath, "sa\\%s\\%s", getProfile(flv), segment);
    } else {
        sprintf(spath, "sc\\%s\\%s", getProfile(flv), mRootShaderName);
        sprintf(apath, "sa\\%s\\%s", getProfile(flv), mRootShaderName);
    }
    if (p_stream == nullptr) {
        MT_CHAR fullpath[1024];
        sResource::getInstance()->getFullPath(fullpath, rArchive::DTI, apath);
        if (MtFile::isExist(fullpath)) {
            rArchive* parc = static_cast<rArchive*>(sResource::getInstance()->create(rArchive::DTI, apath, sResource::MODE_BLOCKING));
            rShaderPackage* package = static_cast<rShaderPackage*>(sResource::getInstance()->create(rShaderPackage::DTI, spath, sResource::MODE_BLOCKING));
            if (parc != nullptr) {
                parc->release();
            }
            return package;
        }
        return nullptr;
    } else {
        MT_CHAR fullpath[1024];
        sResource::getInstance()->getFullPath(fullpath, rArchive::DTI, apath);
        rArchive* parc = static_cast<rArchive*>(sResource::getInstance()->create(*p_stream, rArchive::DTI, apath, cResource::QUALITY_HIGHEST));
        rShaderPackage* package = static_cast<rShaderPackage*>(sResource::getInstance()->create(rShaderPackage::DTI, spath, sResource::MODE_BLOCKING));
        if (parc != nullptr) {
            parc->release();
        }
        return package;
    }
}

void sShader2::freeShaderCache(sShader2::SHADER_CACHE* pcache) {
    if (pcache->shared == 0) {
        switch (pcache->type) {
        case SHADER_CACHE_VS:
            if (pcache->pshader.vs != nullptr) {
                ((*reinterpret_cast<void (***)(nDraw::HVertexShader)>(pcache->pshader.vs))[1])(pcache->pshader.vs);
            }
            break;
        case SHADER_CACHE_PS:
            if (pcache->pshader.ps != nullptr) {
                ((*reinterpret_cast<void (***)(nDraw::HPixelShader)>(pcache->pshader.ps))[1])(pcache->pshader.ps);
            }
            break;
        case SHADER_CACHE_GS:
            if (pcache->pshader.gs != nullptr) {
                ((*reinterpret_cast<void (***)(nDraw::HGeometryShader)>(pcache->pshader.gs))[1])(pcache->pshader.gs);
            }
            break;
        case SHADER_CACHE_IA:
            if (pcache->pshader.ia == nullptr) {
                break;
            }
            if (reinterpret_cast<void* const*>(pcache->pshader.ia)[1] != nullptr) {
                MtMemoryAllocator::getAllocator(sShader2::DTI)->memFree(
                    reinterpret_cast<void* const*>(pcache->pshader.ia)[1]);
            }
        case SHADER_CACHE_SS:
            MtMemoryAllocator::getAllocator(sShader2::DTI)->memFree(pcache->pshader.ss);
            break;
        }
    }
    pcache->type = SHADER_CACHE_UNUSED;
    pcache->shared = 0;
    pcache->pshader.ss = nullptr;
    pcache->crc = 0;
}

__attribute__((weak)) void sShader2::onUpdateShaderPackage() {
    DDON_STUB("sShader2::onUpdateShaderPackage")
    /* stub */
}

inline sShader2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShader2::MyDTI sShader2::DTI("sShader2", &::cSystem::DTI, 0xC75C0ul, 0u, 0u);

sShader2* sShader2::mpInstance;

MtObject* sShader2::MyDTI::newInstance() const {
    return new (16u) sShader2(static_cast<MT_CTSTR>(nullptr), true, "root", static_cast<MtStream*>(nullptr), static_cast<MtStream*>(nullptr));
}

inline u32 sShader2::calcShaderHash(u32* pbuf, u32 bytes, u32 hash) {
    for (u32 i = 0; i < bytes / sizeof(u32); i++) {
        u32 word = pbuf[i] ^ 0x14da14da;
        u32 byte0 = word & 0xff;
        u32 byte1 = (word >> 8) & 0xff;
        u32 byte2 = (word >> 16) & 0xff;
        u32 byte3 = word >> 24;
        hash = (hash * 0x1000193) ^ byte0;
        hash = (hash * 0x1000193) ^ byte1;
        hash = (hash * 0x1000193) ^ byte2;
        hash = (hash * 0x1000193) ^ byte3;
    }
    return hash;
}

inline const nDraw::SHADER* sShader2::getShader(u32 id) {
    for (u32 i = 0; i < mConflictSIDNum; i++) {
        if (mConflictSID[i] == id) {
            return nullptr;
        }
    }
    if (mpRootShaderPackage != nullptr) {
        const nDraw::SHADER* pshader = mpRootShaderPackage->getShader(id);
        if (pshader != nullptr) {
            return pshader;
        }
    }
    if (mpSegmentShaderPackage != nullptr) {
        const nDraw::SHADER* pshader = mpSegmentShaderPackage->getShader(id);
        if (pshader != nullptr) {
            return pshader;
        }
    }
    for (u32 i = 0; i < 4; i++) {
        if (mpExtendShaderPackage[i] != nullptr) {
            const nDraw::SHADER* pshader = mpExtendShaderPackage[i]->getShader(id);
            if (pshader != nullptr) {
                return pshader;
            }
        }
    }
    return nullptr;
}

inline const nDraw::SHADER* sShader2::getShader(u64 id) {
    if (mpRootShaderPackage != nullptr) {
        const nDraw::SHADER* pshader = mpRootShaderPackage->getShader(id);
        if (pshader != nullptr) {
            return pshader;
        }
    }
    if (mpSegmentShaderPackage != nullptr) {
        const nDraw::SHADER* pshader = mpSegmentShaderPackage->getShader(id);
        if (pshader != nullptr) {
            return pshader;
        }
    }
    for (u32 i = 0; i < 4; i++) {
        if (mpExtendShaderPackage[i] != nullptr) {
            const nDraw::SHADER* pshader = mpExtendShaderPackage[i]->getShader(id);
            if (pshader != nullptr) {
                return pshader;
            }
        }
    }
    return nullptr;
}

inline void sShader2::getShaderCachePath(MT_STR path, MT_CTSTR segment, u64 id) {
    const nDraw::FEATURE_LV flv = getFeatureLevel();
    sprintf(path, "sc\\%s\\%s\\%08x%08x", getProfile(flv), segment != nullptr ? segment : mRootShaderName, static_cast<u32>(id >> 32), static_cast<u32>(id));
}

