// Reconstructed from the game's DWARF debug information.
#include <new>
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
#include "../MT/MtString.h"
#include "cResource.h"
#include "cSystem.h"
#include "nDraw.h"
#include "nDrawBlendState.h"
#include "nDrawInputLayout.h"
#include "nDrawMaterialNull.h"
#include "nDrawRasterizerState.h"
#include "nDrawSamplerState.h"
#include "nDrawShader.h"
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

const MtDTI& sShader2::getDTI() const {
    return sShader2::DTI;
}

void* sShader2::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sShader2::DTI)->memAlloc(sz, align, sShader2::DTI.mID);
}

sShader2::sShader2(MT_CTSTR shader_path, bool isLoadRootShader, MT_CTSTR RootShaderName, MtStream* pMFXStream, MtStream* pRootStream) {
    DDON_STUB("sShader2::sShader2")
    /* stub */
}

__attribute__((noinline)) sShader2::~sShader2() {
    DDON_STUB("sShader2::~sShader2")
    /* stub */
}

static auto ddon_emit_0x01ba73c0 __attribute__((used)) = &sShader2::isDynamicShaderLoading;

void sShader2::setDynamicShaderLoading(bool v) {
    // Approximate from the ELF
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

__attribute__((weak)) MT_CTSTR sShader2::getProfile(nDraw::FEATURE_LV flv) {
    DDON_STUB("sShader2::getProfile")
    return {};
}

MT_CTSTR sShader2::getReferenceShaderPrefix() {
    return "rf";
}

__attribute__((weak)) SO_HANDLE sShader2::remapObjectHandle(SO_HANDLE handle) const {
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
    // Approximate from the ELF
    return index | ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mObjectInfos[index]) + 0)) * 4096u);
}

__attribute__((weak)) const nDraw::SHADER* sShader2::requestShader(SO_HANDLE technique, u32 tech_pass, const nDraw::SHADER_STATE* states, const SO_HANDLE* layouts, u32 encode_targets, SO_HANDLE dummy_technique) {
    DDON_STUB("sShader2::requestShader")
    return nullptr;
}

__attribute__((weak)) void sShader2::reloadShaders() {
    DDON_STUB("sShader2::reloadShaders")
    /* stub */
}

__attribute__((weak)) u32 sShader2::calcShaderID(const nDraw::PASS* ppass, const nDraw::SHADER_STATE* states, const SO_HANDLE* layouts, u32 encode_targets, u32* phigh_id) {
    DDON_STUB("sShader2::calcShaderID")
    return {};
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

__attribute__((weak)) bool sShader2::verifyShaderKey(const nDraw::SHADER_KEY* pskey) {
    DDON_STUB("sShader2::verifyShaderKey")
    return {};
}

__attribute__((weak)) const nDraw::SHADER* sShader2::createShader(u64 id, nDraw::SHADER_CODE* pvshader, nDraw::SHADER_CODE* pgshader, nDraw::SHADER_CODE* ppshader, nDraw::SHADER_INPUT* pinput, nDraw::SHADER_CODE* phshader, nDraw::SHADER_CODE* pdshader, nDraw::SHADER_CODE* pcshader, bool segmentation) {
    DDON_STUB("sShader2::createShader")
    return nullptr;
}

__attribute__((weak)) nDraw::SHADER_KEY* sShader2::createShaderKey(u64 id, SO_HANDLE technique, u32 tech_pass, const nDraw::SHADER_STATE* states, const SO_HANDLE* layouts, u32 encode_targets) {
    DDON_STUB("sShader2::createShaderKey")
    return nullptr;
}

__attribute__((weak)) void sShader2::createShaderObjectKey(SO_HANDLE handle, const nDraw::SHADER_STATE* states, nDraw::SHADER_KEY* pskey) {
    DDON_STUB("sShader2::createShaderObjectKey")
    /* stub */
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

__attribute__((weak)) nDraw::HInputLayout sShader2::addInputLayout(nDraw::SHADER_INPUT* pinput, nDraw::SHADER_CODE* pshader, bool segmentation) {
    DDON_STUB("sShader2::addInputLayout")
    return {};
}

__attribute__((weak)) u32* sShader2::addShaderCRC(SO_HANDLE handle, const nDraw::SHADER_STATE* states, u32* pcrc) {
    DDON_STUB("sShader2::addShaderCRC")
    return nullptr;
}

__attribute__((weak)) void sShader2::initObjectTable() {
    DDON_STUB("sShader2::initObjectTable")
    /* stub */
}

__attribute__((weak)) u32* sShader2::addOutputObjectsCRC(sShader2::CONTEXT* pcontext, const nDraw::OBJECT* pobj, u32* pcrc) {
    DDON_STUB("sShader2::addOutputObjectsCRC")
    return nullptr;
}

__attribute__((weak)) void sShader2::changeShaderSegment(cArea* parea) {
    DDON_STUB("sShader2::changeShaderSegment")
    /* stub */
}

__attribute__((weak)) void sShader2::initShader(rShader2* pshader) {
    DDON_STUB("sShader2::initShader")
    /* stub */
}

__attribute__((weak)) rShaderPackage* sShader2::loadShaderPackage(MT_CTSTR segment, MtStream* p_stream) {
    DDON_STUB("sShader2::loadShaderPackage")
    return nullptr;
}

__attribute__((weak)) void sShader2::freeShaderCache(sShader2::SHADER_CACHE* pcache) {
    DDON_STUB("sShader2::freeShaderCache")
    /* stub */
}

__attribute__((weak)) void sShader2::onUpdateShaderPackage() {
    DDON_STUB("sShader2::onUpdateShaderPackage")
    /* stub */
}

inline sShader2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShader2::MyDTI sShader2::DTI("sShader2", &::cSystem::DTI, 0xC75C0ul, 0u, 0u);

sShader2* sShader2::mpInstance;

__attribute__((weak)) MtObject* sShader2::MyDTI::newInstance() const {
    DDON_STUB("sShader2::MyDTI::newInstance")
    return nullptr;
}

