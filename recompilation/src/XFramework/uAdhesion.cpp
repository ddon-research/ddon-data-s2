// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uAdhesion.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cPrim.h"
#include "cPrimTexHandle.h"
#include "cUnit.h"
#include "nPrim.h"
#include "sCollision.h"
#include "sPrimitive.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const f32 FrustumVertices[4][4] = {
    {-0x1p+0f, -0x1p+0f, 0x0p+0f, 0x1p+0f},
    {0x1p+0f, -0x1p+0f, 0x0p+0f, 0x1p+0f},
    {-0x1p+0f, 0x1p+0f, 0x0p+0f, 0x1p+0f},
    {0x1p+0f, 0x1p+0f, 0x0p+0f, 0x1p+0f},
};

void uAdhesion::usage() {
}

const MtDTI& uAdhesion::getDTI() const {
    return uAdhesion::DTI;
}

uAdhesion::uAdhesion() {
    mDrawMode = 7;
    mpAdhesionTriangleStack = nullptr;
    mpAdhesionTriangleNodeArray = nullptr;
    mpAdhesionInfoStackPtr = nullptr;
    mpAdhesionInfoStack = nullptr;
    mpAdhesionInfoArray = nullptr;
    mAdhesionNumber = 0;
    mAdhesionTriangleNumber = 0;
    mpAdhesionTriangleList = nullptr;
    mLightGroup = 3;
    mLevelCorrectionFlag = false;
    mLevelCorrectionAttenuation = 0;
    mLevelCorrectionLevelMin = 0.0f;
    mLevelCorrectionLevelMax = 1.0f;
    mLevelCorrectionColor.x = 0.2126f;
    mLevelCorrectionColor.y = 0.7152f;
    mLevelCorrectionColor.z = 0.0722f;
}

uAdhesion::~uAdhesion() {
    ADHESION_INFO* t0 = mpAdhesionInfoArray;
    MtMemoryAllocator::getAllocator(uAdhesion::DTI)->memFree(static_cast<void*>(t0));
    ADHESION_INFO* * t1 = mpAdhesionInfoStack;
    MtMemoryAllocator::getAllocator(uAdhesion::DTI)->memFree(static_cast<void*>(t1));
    ADHESION_NODE* t2 = mpAdhesionTriangleNodeArray;
    MtMemoryAllocator::getAllocator(uAdhesion::DTI)->memFree(static_cast<void*>(t2));
    ADHESION_NODE* * t3 = mpAdhesionTriangleStack;
    MtMemoryAllocator::getAllocator(uAdhesion::DTI)->memFree(static_cast<void*>(t3));
    mAdhesionNumber = 0;
    mAdhesionTriangleNumber = 0;
    mpAdhesionInfoStack = nullptr;
    mpAdhesionInfoArray = nullptr;
    mpAdhesionTriangleStack = nullptr;
    mpAdhesionTriangleNodeArray = nullptr;
}

void uAdhesion::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLightGroup", &mLightGroup, 0u, 0u);
}

MtUI* uAdhesion::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uAdhesion::draw(cDraw* pdraw) {
    if (mpAdhesionTriangleList == nullptr) {
        return;
    }
    drawTriangleProjection(pdraw, 256);
}

__attribute__((weak)) void uAdhesion::drawTriangleProjection(cDraw* pdraw, s32 Transparency) {
    DDON_STUB("uAdhesion::drawTriangleProjection")
    /* stub */
}

__attribute__((weak)) bool uAdhesion::setAdhesionNumber(u32 ai_num, u32 at_num) {
    DDON_STUB("uAdhesion::setAdhesionNumber")
    return {};
}

__attribute__((weak)) u32 uAdhesion::addAdhesionInfo() {
    DDON_STUB("uAdhesion::addAdhesionInfo")
    return {};
}

__attribute__((weak)) u32 uAdhesion::addAdhesionTriangle(u32 info_id) {
    DDON_STUB("uAdhesion::addAdhesionTriangle")
    return {};
}

__attribute__((weak)) bool uAdhesion::addAdhesionOptimizedTriangle(u32 info_id, const MtMatrix& view_proj, const MtVector3* vertices, const MtVector3& normal, f32 bias) {
    DDON_STUB("uAdhesion::addAdhesionOptimizedTriangle")
    return {};
}

__attribute__((weak)) void uAdhesion::setAdhesionProjection(u32 id, const MtMatrix& view_proj, const MtVector3& dir) {
    DDON_STUB("uAdhesion::setAdhesionProjection")
    /* stub */
}

void uAdhesion::setAdhesionUVRect(u32 id, const MtFloat2& lt, const MtFloat2& rb) {
    ADHESION_INFO* t0 = mpAdhesionInfoArray;
    t0[id].uv_lt = lt;
    t0[id].uv_rb = rb;
}

void uAdhesion::setAdhesionTexture(u32 id, rTexture* tex, rTexture* ntex, rTexture* mtex) {
    ADHESION_INFO* t0 = mpAdhesionInfoArray;
    t0[id].texture = tex;
    t0[id].ntexture = ntex;
    t0[id].mtexture = mtex;
    t0[id].prim_material = (((ntex == nullptr) ? ((t0[id].prim_material >> 32) & 0xFFFFFF7Ful) : ((t0[id].prim_material >> 32) | 128ul)) * 0x100000000ul) | (t0[id].prim_material & 0x3FFFFFFFul);
}

void uAdhesion::setAdhesionColor(u32 id, const MtColor& col) {
    mpAdhesionInfoArray[id].col.rgba = col.rgba;
}

void uAdhesion::setAdhesionNormal(u32 id, u32 binormal_flag, u32 tangent_flag) {
    mpAdhesionInfoArray[id].binormal_flag = binormal_flag;
    mpAdhesionInfoArray[id].tangent_flag = tangent_flag;
}

void uAdhesion::setAdhesionSpecular(u32 id, f32 i, u32 ef, f32 p, f32 fresnel_scale, f32 fresnel_bias, f32 fresnel_exponent) {
    // Approximate from the ELF
    mpAdhesionInfoArray[id].envmap_intensity = i;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mpAdhesionInfoArray[id]) + 172) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mpAdhesionInfoArray[id]) + 172)) & 0xFFFFFFF0u) | ((ef <= 3u) ? (ef & 15u) : 3u);
    mpAdhesionInfoArray[id].specular_pow = static_cast<unsigned int>(static_cast<long>(p));
    mpAdhesionInfoArray[id].fresnel_scale = fresnel_scale;
    mpAdhesionInfoArray[id].fresnel_bias = fresnel_bias;
    mpAdhesionInfoArray[id].fresnel_exponent = fresnel_exponent;
}

void uAdhesion::setAdhesionPrimMaterial(u32 id, u64 material) {
    mpAdhesionInfoArray[id].prim_material = material;
}

void uAdhesion::setAdhesionPrimIntensity(u32 id, u32 intensity) {
    mpAdhesionInfoArray[id].prim_intensity = intensity;
}

void uAdhesion::setAdhesionPrimVolume(u32 id, u32 volume) {
    mpAdhesionInfoArray[id].prim_volume = volume;
}

void uAdhesion::setAdhesionPrimZofs(u32 id, s32 zofs) {
    mpAdhesionInfoArray[id].prim_zofs = zofs;
}

void uAdhesion::removeAllAdhesion() {
    // Approximate from the ELF
    if (mpAdhesionTriangleNodeArray != nullptr) {
        mpAdhesionTriangleStackPtr = mpAdhesionTriangleStack;
        if (mAdhesionTriangleNumber != 0) {
            mpAdhesionTriangleStackPtr = &mpAdhesionTriangleStack[1];
            *mpAdhesionTriangleStack = mpAdhesionTriangleNodeArray;
            if (mAdhesionTriangleNumber > 1u) {
                u32 v0_0 = mAdhesionTriangleNumber - 1u;
                for (unsigned int i0_1 = 112;;) {
                    ADHESION_NODE* * t0 = mpAdhesionTriangleStackPtr;
                    mpAdhesionTriangleStackPtr = &t0[1];
                    *t0 = reinterpret_cast<ADHESION_NODE*>(reinterpret_cast<char*>(mpAdhesionTriangleNodeArray) + i0_1);
                    if ((v0_0 - 1u) != 0) {
                        v0_0 += 0xFFFFFFFFu;
                        i0_1 = i0_1 + 112u;
                    } else {
                        break;
                    }
                }
            }
        }
        mpAdhesionTriangleList = nullptr;
    }
    if (mpAdhesionInfoArray != nullptr) {
        mpAdhesionInfoStackPtr = mpAdhesionInfoStack;
        u32 v3_4 = mAdhesionNumber;
        if (v3_4 != 0) {
            ADHESION_INFO* * v3_0 = mpAdhesionInfoStack;
            unsigned int i3_1 = 0;
            ADHESION_INFO* v3_2 = mpAdhesionInfoArray;
            for (unsigned int i3_5 = 0;;) {
                mpAdhesionInfoStackPtr = &v3_0[1];
                *v3_0 = reinterpret_cast<ADHESION_INFO*>(reinterpret_cast<char*>(v3_2) + i3_5);
                if ((i3_1 + 1u) >= v3_4) {
                    break;
                } else {
                    v3_0 = mpAdhesionInfoStackPtr;
                    i3_1 += 1u;
                    v3_2 = mpAdhesionInfoArray;
                    i3_5 = i3_5 + 208u;
                }
            }
        }
    }
}

__attribute__((weak)) MtVector3 uAdhesion::computeActualPositionWithRotation(const MtVector4& dest_eq, const MtVector4& src_eq, const MtVector3& src_position) {
    DDON_STUB("uAdhesion::computeActualPositionWithRotation")
    __builtin_unreachable();
}

void uAdhesion::setLightGroup(u32 g) {
    mLightGroup = g;
}

inline uAdhesion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAdhesion::MyDTI uAdhesion::DTI("uAdhesion", &::cUnit::DTI, 168ul, 0u, 0u);

MtObject* uAdhesion::MyDTI::newInstance() const {
    return new (16u) uAdhesion;
}

