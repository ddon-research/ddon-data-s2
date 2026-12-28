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

inline uAdhesion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAdhesion::MyDTI uAdhesion::DTI("uAdhesion", &::cUnit::DTI, 168ul, 0u, 0u);

MtObject* uAdhesion::MyDTI::newInstance() const {
    return new (16u) uAdhesion;
}

void uAdhesion::usage() {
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

__attribute__((weak)) void uAdhesion::drawTriangleProjection(cDraw* pdraw, s32 Transparency) {
    DDON_STUB("uAdhesion::drawTriangleProjection")
    /* stub */
}

void uAdhesion::draw(cDraw* pdraw) {
    if (mpAdhesionTriangleList == nullptr) {
        return;
    }
    drawTriangleProjection(pdraw, 256);
}

bool uAdhesion::setAdhesionNumber(u32 ai_num, u32 at_num) {
    memFree(mpAdhesionInfoArray);
    memFree(mpAdhesionInfoStack);
    memFree(mpAdhesionTriangleNodeArray);
    memFree(mpAdhesionTriangleStack);
    mAdhesionNumber = 0;
    mAdhesionTriangleNumber = 0;
    mpAdhesionInfoStack = nullptr;
    mpAdhesionInfoArray = nullptr;
    mpAdhesionTriangleStack = nullptr;
    mpAdhesionTriangleNodeArray = nullptr;
    if (ai_num != 0) {
        mpAdhesionInfoArray = static_cast<ADHESION_INFO*>(memAlloc(static_cast<u32>(sizeof(ADHESION_INFO) * ai_num)));
        mpAdhesionInfoStack = static_cast<ADHESION_INFO**>(memAlloc(static_cast<u32>(sizeof(ADHESION_INFO*) * ai_num)));
        if ((mpAdhesionInfoArray == nullptr) || (mpAdhesionInfoStack == nullptr)) {
            memFree(mpAdhesionInfoArray);
            memFree(mpAdhesionInfoStack);
            memFree(mpAdhesionTriangleNodeArray);
            memFree(mpAdhesionTriangleStack);
            mAdhesionNumber = 0;
            mAdhesionTriangleNumber = 0;
            mpAdhesionInfoStack = nullptr;
            mpAdhesionInfoArray = nullptr;
            mpAdhesionTriangleStack = nullptr;
            mpAdhesionTriangleNodeArray = nullptr;
            return false;
        }
        mpAdhesionInfoStackPtr = mpAdhesionInfoStack;
        mAdhesionNumber = ai_num;
        for (u32 i = 0; i < ai_num; ++i) {
            *mpAdhesionInfoStackPtr++ = &mpAdhesionInfoArray[i];
        }
    }
    if (at_num != 0) {
        mpAdhesionTriangleNodeArray = static_cast<ADHESION_NODE*>(memAlloc(static_cast<u32>(sizeof(ADHESION_NODE) * at_num)));
        mpAdhesionTriangleStack = static_cast<ADHESION_NODE**>(memAlloc(static_cast<u32>(sizeof(ADHESION_NODE*) * at_num)));
        if ((mpAdhesionTriangleNodeArray == nullptr) || (mpAdhesionTriangleStack == nullptr)) {
            memFree(mpAdhesionInfoArray);
            memFree(mpAdhesionInfoStack);
            memFree(mpAdhesionTriangleNodeArray);
            memFree(mpAdhesionTriangleStack);
            mAdhesionNumber = 0;
            mAdhesionTriangleNumber = 0;
            mpAdhesionInfoStack = nullptr;
            mpAdhesionInfoArray = nullptr;
            mpAdhesionTriangleStack = nullptr;
            mpAdhesionTriangleNodeArray = nullptr;
            return false;
        }
        mpAdhesionTriangleStackPtr = mpAdhesionTriangleStack;
        mAdhesionTriangleNumber = at_num;
        for (u32 i = 0; i < at_num; ++i) {
            *mpAdhesionTriangleStackPtr++ = &mpAdhesionTriangleNodeArray[i];
        }
    }
    return true;
}

u32 uAdhesion::addAdhesionInfo() {
    if (mpAdhesionInfoArray == nullptr) {
        return 0xffffffff;
    }
    ADHESION_INFO* ai = popAdhesionInfo();
    if (ai == nullptr) {
        return 0xffffffff;
    }
    ai->texture = ai->ntexture = ai->mtexture = nullptr;
    ai->col = MtColor::White;
    ai->uv_lt = MtFloat2(0.0f, 0.0f);
    ai->uv_rb = MtFloat2(1.0f, 1.0f);
    ai->envmap_intensity = 0.0f;
    ai->envmap_factor = 1;
    ai->specular_pow = 16;
    ai->fresnel_scale = 0.0f;
    ai->fresnel_bias = 0.0f;
    ai->fresnel_exponent = 5.0f;
    ai->light_group = 0xffffffff;
    ai->sbc_handle = 0xffffffff;
    ai->parts_id = 0xffffffff;
    ai->prim_volume = 0;
    ai->prim_intensity = 256;
    ai->prim_zofs = 0;
    ai->prim_material = 0x8000000020;
    ai->uvclamp = 0;
    ai->uvclamp_range = MtVector4(0.0f, 0.0f, 1.0f, 1.0f);
    ai->binormal_flag = 0;
    ai->tangent_flag = 0;
    return ai - mpAdhesionInfoArray;
}

u32 uAdhesion::addAdhesionTriangle(u32 info_id) {
    if (mpAdhesionTriangleNodeArray == nullptr) {
        return 0xffffffff;
    }
    ADHESION_INFO* ai = &mpAdhesionInfoArray[info_id];
    ADHESION_NODE* at_node = *--mpAdhesionTriangleStackPtr;
    if (mpAdhesionTriangleStackPtr < mpAdhesionTriangleStack) {
        mpAdhesionTriangleStackPtr = mpAdhesionTriangleStack;
        return 0xffffffff;
    }
    if (mpAdhesionTriangleList == nullptr) {
        at_node->next = nullptr;
        at_node->previous = nullptr;
        mpAdhesionTriangleList = at_node;
    } else {
        ADHESION_NODE* t_node = findAdhesionNodeWithTexture(ai->texture, mpAdhesionTriangleList);
        if (t_node != nullptr) {
            ADHESION_NODE* i_node = findAdhesionNodeWithInfo(ai, t_node);
            if (i_node == nullptr) {
                at_node->next = t_node;
                at_node->previous = t_node->previous;
                if (t_node->previous != nullptr) {
                    t_node->previous->next = at_node;
                } else {
                    mpAdhesionTriangleList = at_node;
                }
                t_node->previous = at_node;
            } else {
                at_node->previous = i_node;
                at_node->next = i_node->next;
                if (i_node->next != nullptr) {
                    i_node->next->previous = at_node;
                }
                i_node->next = at_node;
            }
        } else {
            at_node->next = mpAdhesionTriangleList;
            at_node->previous = nullptr;
            mpAdhesionTriangleList->previous = at_node;
            mpAdhesionTriangleList = at_node;
        }
    }
    at_node->adhesion_info = ai;
    return at_node - mpAdhesionTriangleNodeArray;
}

__attribute__((weak)) bool uAdhesion::addAdhesionOptimizedTriangle(u32 info_id, const MtMatrix& view_proj, const MtVector3* vertices, const MtVector3& normal, f32 bias) {
    DDON_STUB("uAdhesion::addAdhesionOptimizedTriangle")
    return {};
}

void uAdhesion::removeAllAdhesion() {
    removeAllAdhesionTriangle();
    if (mpAdhesionInfoArray != nullptr) {
        mpAdhesionInfoStackPtr = mpAdhesionInfoStack;
        for (u32 i = 0; i < mAdhesionNumber; i++) {
            pushAdhesionInfo(&mpAdhesionInfoArray[i]);
        }
    }
}

void uAdhesion::setAdhesionProjection(u32 id, const MtMatrix& view_proj, const MtVector3& dir) {
    MtMatrix reverse = MtMatrix::Identity;
    reverse.m[0].x = 0.5f;
    reverse.m[1].y = -0.5f;
    reverse.m[3].x = 0.5f;
    reverse.m[3].y = 0.5f;
    MtMatrix mat = view_proj * reverse;
    
    ADHESION_INFO* ai = &mpAdhesionInfoArray[id];
    ai->projection = mat;
    ai->dir = -dir.normalize();
    
    MtVector4 tangent = MtVector3(1.0f, 0.0f, 0.0f).transform(view_proj);
    tangent *= 1.0f / tangent.w;
    ai->tangent = tangent;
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
    mpAdhesionInfoArray[id].envmap_intensity = i;
    mpAdhesionInfoArray[id].envmap_factor = ef <= 3 ? ef : 3;
    mpAdhesionInfoArray[id].specular_pow = static_cast<u32>(p);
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

MtVector3 uAdhesion::computeActualPositionWithRotation(const MtVector4& dest_eq, const MtVector4& src_eq, const MtVector3& src_position) {
    MtVector3 n0 = MtVector3(src_eq).normalize();
    MtVector3 n1 = MtVector3(dest_eq).normalize();
    f32 cos_theta = n0.innerProduct(n1);
    if (cos_theta > 0.9999f || cos_theta < -0.9999f) {
        return src_position;
    }
    f32 theta = acosf(cos_theta);
    MtVector3 axis = n0.outerProduct(n1);
    MtVector3 l = n0.outerProduct(axis);
    f32 t = -(n1.innerProduct(src_position) + dest_eq.w) / n1.innerProduct(l);
    MtVector3 point = src_position + l * t;
    MtMatrix mat;
    mat.setRotateAxis(axis, theta);
    MtVector3 pos = src_position - point;
    pos = MtVector3(pos.transform(mat));
    pos += point;
    return pos;
}

void uAdhesion::setLightGroup(u32 g) {
    mLightGroup = g;
}

const MtDTI& uAdhesion::getDTI() const {
    return uAdhesion::DTI;
}

inline uAdhesion::ADHESION_NODE* uAdhesion::findAdhesionNodeWithInfo(const uAdhesion::ADHESION_INFO* ai, uAdhesion::ADHESION_NODE* start_node) const {
    ADHESION_NODE* c_node = start_node;
    ADHESION_NODE* r_node = nullptr;
    while (c_node != nullptr) {
        if (c_node->adhesion_info > ai) {
            break;
        }
        r_node = c_node;
        if (c_node->adhesion_info == ai) {
            break;
        }
        c_node = c_node->next;
    }
    return r_node;
}

inline uAdhesion::ADHESION_NODE* uAdhesion::findAdhesionNodeWithTexture(const rTexture* tex, uAdhesion::ADHESION_NODE* start_node) const {
    ADHESION_NODE* c_node = start_node;
    ADHESION_NODE* r_node = nullptr;
    while (c_node != nullptr) {
        if (c_node->adhesion_info->texture > tex) {
            break;
        }
        r_node = c_node;
        if (c_node->adhesion_info->texture == tex) {
            break;
        }
        c_node = c_node->next;
    }
    return r_node;
}

inline uAdhesion::ADHESION_INFO* uAdhesion::popAdhesionInfo() {
    if (mpAdhesionInfoStackPtr > mpAdhesionInfoStack) {
        return *--mpAdhesionInfoStackPtr;
    }
    return nullptr;
}

inline void uAdhesion::pushAdhesionInfo(uAdhesion::ADHESION_INFO* ai) {
    *mpAdhesionInfoStackPtr++ = ai;
}

inline void uAdhesion::removeAllAdhesionTriangle() {
    if (mpAdhesionTriangleNodeArray != nullptr) {
        mpAdhesionTriangleStackPtr = mpAdhesionTriangleStack;
        for (u32 i = 0; i < mAdhesionTriangleNumber; i++) {
            *mpAdhesionTriangleStackPtr++ = &mpAdhesionTriangleNodeArray[i];
        }
        mpAdhesionTriangleList = nullptr;
    }
}

