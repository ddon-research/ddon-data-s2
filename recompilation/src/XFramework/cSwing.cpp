// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "cSwing.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "rSwingModel.h"
#include "rTexture.h"
#include "sScene.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cSwing::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSwing::MyDTI cSwing::DTI("cSwing", &::MtObject::DTI, 24ul, 0u, 0u);

inline cSwingModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSwingModel::MyDTI cSwingModel::DTI("cSwingModel", &::cSwing::DTI, 56ul, 0u, 0u);

MtObject* cSwing::MyDTI::newInstance() const {
    return new (16u) cSwing;
}

cSwing::cSwing() {
    mWindMask = 0xFFFFFFFF;
    mWindGroup = 1;
    mFrequencyFactor = 1.0f;
    mWeight = 1.0f;
}

cSwing::~cSwing() {
}

void cSwing::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mWindMask", reinterpret_cast<MT_MFUNC>(&::cSwing::getWindMask), reinterpret_cast<MT_MFUNC>(&::cSwing::setWindMask), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mWindGroup", reinterpret_cast<MT_MFUNC>(&::cSwing::getWindGroup), reinterpret_cast<MT_MFUNC>(&::cSwing::setWindGroup), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFrequencyFactor", &mFrequencyFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWeight", &mWeight, 0u, 0u);
}

u32 cSwing::getWindMask() const {
    return mWindMask;
}

void cSwing::setWindMask(u32 mask) {
    mWindMask = mask;
}

u32 cSwing::getWindGroup() const {
    return mWindGroup;
}

void cSwing::setWindGroup(u32 group) {
    mWindGroup = group;
}

MtUI* cSwing::getUI(MtProperty& prop) {
    return nullptr;
}

MtUI* cSwing::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cSwing::applyWind(cDraw* p_draw, MtAABB& boundary, u32 max_wind) {
    sScene* t0 = sScene::mpInstance;
    u32 t1 = mWindMask;
    u32 t2 = mWindGroup;
    f32 t3 = getFrequencyFactor();
    f32 t4 = getWeight();
    t0->setWindState(p_draw, max_wind, boundary, t1, t2, t3, t4, getWeight());
}

f32 cSwing::getFrequencyFactor() const {
    return mFrequencyFactor;
}

f32 cSwing::getWeight() const {
    return mWeight;
}

MtObject* cSwingModel::MyDTI::newInstance() const {
    return new (16u) cSwingModel;
}

cSwingModel::cSwingModel() {
    mpAfterSwing = nullptr;
    mpSwing = nullptr;
    mShadowDepthBias = 1000.0f;
    mpDepthBiasTexture = nullptr;
}

cSwingModel::~cSwingModel() {
    if (mpSwing != nullptr) {
        mpSwing->release();
        mpSwing = nullptr;
    }
    if (mpAfterSwing != nullptr) {
        mpAfterSwing->release();
        mpAfterSwing = nullptr;
    }
    if (mpDepthBiasTexture == nullptr) {
        return;
    }
    mpDepthBiasTexture->release();
    mpDepthBiasTexture = nullptr;
}

void cSwingModel::createProperty(MtPropertyList& s) {
    this->cSwing::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpSwing", "resource", reinterpret_cast<MT_MFUNC>(&::cSwingModel::getSwing), reinterpret_cast<MT_MFUNC>(&::cSwingModel::setSwing), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpAfterSwing", "resource", reinterpret_cast<MT_MFUNC>(&::cSwingModel::getAfterSwing), reinterpret_cast<MT_MFUNC>(&::cSwingModel::setAfterSwing), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mShadowDepthBias", &mShadowDepthBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDepthBiasTexture", "resource", static_cast<void*>(&mpDepthBiasTexture), 0u, 0u);
}

rSwingModel* cSwingModel::getSwing() {
    return mpSwing;
}

void cSwingModel::setSwing(rSwingModel* p_resource) {
    if (p_resource != nullptr) {
        p_resource->addRef();
    }
    if (mpSwing != nullptr) {
        mpSwing->release();
        mpSwing = nullptr;
    }
    mpSwing = p_resource;
}

rSwingModel* cSwingModel::getAfterSwing() {
    return mpAfterSwing;
}

void cSwingModel::setAfterSwing(rSwingModel* p_resource) {
    if (p_resource != nullptr) {
        p_resource->addRef();
    }
    if (mpAfterSwing != nullptr) {
        mpAfterSwing->release();
        mpAfterSwing = nullptr;
    }
    mpAfterSwing = p_resource;
}

MtUI* cSwingModel::getUI(MtProperty& prop) {
    return nullptr;
}

MtUI* cSwingModel::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cSwingModel::initContext(cSwingModel::SWING_CONTEXT& context) {
    context.p_depth_bias_texture = nullptr;
    context.state[1].use_high_precision = false;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&context) + 73) = 0;
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(&context) + 77) = 0;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&context) + 79) = 0;
    context.state[1].current_base = 0;
    context.state[1].current_stride = 0;
    context.state[1].p_current_quant = nullptr;
    context.state[1].p_quant = nullptr;
    context.state[1].p_vb = nullptr;
    context.state[0].use_high_precision = false;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&context) + 33) = 0;
    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(&context) + 37) = 0;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&context) + 39) = 0;
    context.state[0].current_base = 0;
    context.state[0].current_stride = 0;
    context.state[0].p_current_quant = nullptr;
    context.state[0].p_quant = nullptr;
    context.state[0].p_vb = nullptr;
    rSwingModel* p_swing = mpSwing;
    if (p_swing != nullptr) {
        context.state[0].p_vb = p_swing->mpVertexBuffer;
        context.state[0].p_quant = p_swing->mpPrimQuantInfo;
        context.state[0].use_high_precision = p_swing->mHighPrecisionMode;
        rSwingModel* p_after_swing = mpAfterSwing;
        if (p_after_swing != nullptr) {
            context.state[1].p_vb = p_after_swing->mpVertexBuffer;
            context.state[1].p_quant = p_after_swing->mpPrimQuantInfo;
            context.state[1].use_high_precision = p_after_swing->mHighPrecisionMode;
        }
    } else {
        rSwingModel* p_after_swing = mpAfterSwing;
        if (p_after_swing != nullptr) {
            context.state[1].p_vb = p_after_swing->mpVertexBuffer;
            context.state[1].p_quant = p_after_swing->mpPrimQuantInfo;
            context.state[1].use_high_precision = p_after_swing->mHighPrecisionMode;
        }
    }
}

void cSwingModel::updateQuant(cSwingModel::SWING_CONTEXT& context, u32 prim) {
    if (context.state[0].p_quant != nullptr) {
        context.state[0].p_current_quant = &context.state[0].p_quant[prim];
    } else {
        context.state[0].p_current_quant = nullptr;
    }
    if (context.state[1].p_quant != nullptr) {
        context.state[1].p_current_quant = &context.state[1].p_quant[prim];
    } else {
        context.state[1].p_current_quant = nullptr;
    }
}

void cSwingModel::apply(cDraw* p_draw, cSwingModel::SWING_CONTEXT& context) {
    static const SO_HANDLE IA_GRASS_SWING[2] = { 0x1a6a100au, 0x7335800bu };
    static const SO_HANDLE IA_GRASS_SWING_HP[2] = { 0xf367f00cu, 0x2001e00du };
    static const SO_HANDLE GRASS_SWING[3] = { 0x64f1a5f5u, 0x5bb9b605u, 0xda106606u };
    u32 vbc = 1;
    const rSwingModel::PRIMITIVE_QUANT_INFO* p_pqi = context.state[0].p_current_quant;
    const rSwingModel::PRIMITIVE_QUANT_INFO* p_pqi2 = context.state[1].p_current_quant;
    if (p_pqi != nullptr) {
        SWING_CONTEXT::VERTEX_STATE& state = context.state[0];
        state.current_stride = p_pqi->vertex_stride;
        if (p_pqi->vertex_stride != 0) {
            p_draw->setFunction(0x61cu, 0xafad161eu);
            p_draw->setInputLayout(state.use_high_precision ? 0xf367f00cu : 0x1a6a100au, vbc);
            p_draw->setVertexBuffer(vbc, state.p_vb, p_pqi->vertex_stride, p_pqi->vertex_base);
            state.current_base = p_pqi->vertex_base;
            ++vbc;
        }
    }
    if (p_pqi2 != nullptr) {
        SWING_CONTEXT::VERTEX_STATE& state = context.state[1];
        state.current_stride = p_pqi2->vertex_stride;
        if (p_pqi2->vertex_stride != 0) {
            const u32 no = vbc - 1;
            const SO_HANDLE input_layout = state.use_high_precision ? IA_GRASS_SWING_HP[no] : IA_GRASS_SWING[no];
            p_draw->setFunction(0x61cu, 0xafad161eu);
            p_draw->setInputLayout(input_layout, vbc);
            p_draw->setVertexBuffer(vbc, state.p_vb, p_pqi2->vertex_stride, p_pqi2->vertex_base);
            ++vbc;
            state.current_base = p_pqi2->vertex_base;
        }
    }
    p_draw->setFunction(0x64f1a5f5u, GRASS_SWING[vbc - 1]);
    for (u32 count = vbc; count < 3; ++count) {
        p_draw->setVertexBuffer(count, nullptr, 0, 0);
        p_draw->setInputLayout(0, count);
    }
    bool default_swing = !(p_draw->getDrawMode() & nDraw::MODE_SHADOW0_CAST) && !(p_draw->getDrawMode() & nDraw::MODE_SHADOW1_CAST);
    setBillboardEnable(p_draw, p_pqi->billboard_flag, false, p_pqi->billboard_fix_axis, default_swing);
}

void cSwingModel::setBillboardEnable(cDraw* pdraw, bool use_billboard, bool rotation, bool fix_y_axis, bool default_swing) {
    if (use_billboard) {
        pdraw->setFunction(0x600u, 0xf9a1a603u);
        if (fix_y_axis) {
            pdraw->setFunction(0x601u, 0x3e83e602u);
        } else {
            pdraw->setFunction(0x601u, 0x601u);
        }
        if (default_swing) {
            pdraw->setFunction(0x5fcu, 0x5fcu);
        } else {
            pdraw->setFunction(0x5fcu, 0x758a05fdu);
        }
        if (mpDepthBiasTexture != nullptr && pdraw->mContext.technique == 0x17e15b30u && (mShadowDepthBias < -1.1920929e-07f || mShadowDepthBias > 1.1920929e-07f)) {
            pdraw->setTexture(0xeebd13a6u, mpDepthBiasTexture->mpTexture);
            nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x25fu, false);
            if (pct != nullptr) {
                pct->setScalarF(0, mShadowDepthBias);
                pdraw->endConstantBuffer(0x25fu);
            }
            switch (pdraw->mContext.pass) {
            case nDraw::PASS_SOLID:
                pdraw->setTechnique(0x17e15b30u, 2, 0x53e9bb1bu);
                break;
            case nDraw::PASS_ALPHA_MASK:
            case nDraw::PASS_TRANSPARENT:
                pdraw->setTechnique(0x17e15b30u, 3, 0x53e9bb1bu);
                break;
            }
        }
    } else {
        pdraw->setFunction(0x600u, 0x600u);
        pdraw->setTexture(0xeebd13a6u, nullptr);
    }
}

void cSwingModel::applyWind(cDraw* p_draw, MtAABB& boundary, cSwingModel::SWING_CONTEXT& context) {
    rSwingModel::PRIMITIVE_QUANT_INFO* p_pqi = const_cast<rSwingModel::PRIMITIVE_QUANT_INFO*>(context.state[0].p_current_quant);
    rSwingModel::PRIMITIVE_QUANT_INFO* p_pqi2 = const_cast<rSwingModel::PRIMITIVE_QUANT_INFO*>(context.state[1].p_current_quant);
    if (p_pqi->vertex_stride == 0 && p_pqi2 != nullptr) {
        if (p_pqi2->vertex_stride != 0) {
            p_pqi = p_pqi2;
            p_pqi2 = nullptr;
        }
    }
    if (p_pqi->vertex_stride == 0) {
        nDraw::ConstantTable* pct = p_draw->beginConstantBuffer(0x20du, false);
        if (pct != nullptr) {
            pct->setVectorF(0xc00u, &static_cast<const MtVector4&>(MtVector4(0.0f, 0.0f, 0.0f, 0.0f)).x);
            pct->setScalarF(0x64000u, 0.0f);
            p_draw->endConstantBuffer(0x20du);
        }
        p_draw->setFunction(0x4a3u, 0x4a3u);
    } else {
        if (p_pqi->no_wind) {
            sScene::getInstance()->setWindState(p_draw, 0, MtAABB::Zero, 0, 0xffffffffu, 1.0f, 1.0f, 1.0f);
        } else {
            sScene::getInstance()->setWindState(p_draw, 8, boundary, mWindMask, mWindGroup, mpSwing->mFrequencyFactor, 1.0f, 1.0f);
        }
        if (p_pqi2 != nullptr && p_pqi2->vertex_stride != 0) {
            nDraw::ConstantTable* pct = p_draw->beginConstantBuffer(0x23du, false);
            if (pct != nullptr) {
                pct->setVectorF(0x800u, &p_pqi->quant_scale.x);
                pct->setVectorF(0x4800u, &p_pqi->quant_offset.x);
                pct->setVectorF(0x8800u, &p_pqi2->quant_scale.x);
                pct->setVectorF(0xc800u, &p_pqi2->quant_offset.x);
                p_draw->endConstantBuffer(0x23du);
            }
        } else {
            nDraw::ConstantTable* pct = p_draw->beginConstantBuffer(0x23cu, false);
            if (pct != nullptr) {
                pct->setVectorF(0x800u, &p_pqi->quant_scale.x);
                pct->setVectorF(0x4800u, &p_pqi->quant_offset.x);
                p_draw->endConstantBuffer(0x23cu);
            }
        }
    }
}

void cSwingModel::setup(cDraw* pdraw, const MtAABB& aabb) {
    static const SO_HANDLE swing_handles[5] = { 0x668b45f6u, 0xe35e5f7u, 0x8bd125f8u, 0xc26fd5f9u, 0x668b45f6u };
    if (mpSwing == nullptr) {
        return;
    }
    SO_HANDLE adjustNormalTangent = mpSwing->mAdjustNormalTangent ? 0x73e6a5f4u : 0x48ad85f3u;
    SO_HANDLE adjustPosition = mpSwing->mAdjustPosition ? 0x15d0f5f1u : 0x179275f2u;
    SO_HANDLE swingOrigin = mpSwing->mUseWorldPosition ? 0x517e55fbu : 0xae6a55fau;
    SO_HANDLE movingMode = swing_handles[mpSwing->mSwingMode];
    
    pdraw->setFunction(0x668b45f6u, movingMode);
    pdraw->setFunction(0x73e6a5f4u, adjustNormalTangent);
    pdraw->setFunction(0x15d0f5f1u, adjustPosition);
    pdraw->setFunction(0xae6a55fau, swingOrigin);
    
    pdraw->setFunction(0x498u, 0x498u);
    
    setupBillboard(pdraw);
    
    sScene::getInstance()->setWindState(pdraw, 8, aabb, mWindMask, mWindGroup, mpSwing->mFrequencyFactor, 1.0f, 1.0f);
}

void cSwingModel::setupBillboard(cDraw* pdraw) {
    MtMatrix rot;
    bool compute_view_inverse = true;
    if (pdraw->getDrawMode() & (nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST)) {
        const MtFloat3& inverse_shadow_light = pdraw->getConstantBuffer(0x259u)->getVector3F(0x5800u);
        const MtVector3 isl(inverse_shadow_light);
        if (isl.lengthSq() > 1.1920929e-07f) {
            MtVector3 up(0.0f, 1.0f, 0.0f);
            if (__builtin_fabsf(isl.y) > 0.9999f) {
                up = MtVector3(0.0f, 0.0f, 1.0f);
            }
            MtVector3 za = isl.normalize();
            MtVector3 xa = up.outerProduct(za);
            xa = xa.normalize();
            MtVector3 ya = za.outerProduct(xa);
            rot.m[0][0] = -xa.x;
            rot.m[1][0] = ya.x;
            rot.m[2][0] = -za.x;
            rot.m[0][1] = -xa.y;
            rot.m[1][1] = ya.y;
            rot.m[2][1] = -za.y;
            rot.m[0][2] = -xa.z;
            rot.m[1][2] = ya.z;
            rot.m[2][2] = -za.z;
            rot.m[0][3] = 0.0f;
            rot.m[1][3] = 0.0f;
            rot.m[2][3] = 0.0f;
            rot.m[3].x = 0.0f;
            rot.m[3].y = 0.0f;
            rot.m[3].z = 0.0f;
            rot.m[3].w = 1.0f;
            compute_view_inverse = false;
        }
    }
    if (compute_view_inverse) {
        f32 pitch = -asinf(pdraw->getCameraDir().y);
        rot.setRotateX(pitch);
        rot *= pdraw->getViewInverseMat();
    }
    MtVector3 billboard[2];
    MtVector3 billboard_direction;
    billboard[0] = MtVector3(-1.0f, -1.0f, 0.0f).transformNormal(rot);
    billboard[1] = MtVector3(1.0f, -1.0f, 0.0f).transformNormal(rot);
    billboard_direction = (billboard[0] - billboard[1]).normalize();
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x23fu, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xF00u, &rot.m[0].x);
        pct->setVectorF(0x10800u, &billboard_direction.x);
        pdraw->endConstantBuffer(0x23fu);
    }
}

void cSwingModel::setDepthBias(f32 depth_bias) {
    mShadowDepthBias = depth_bias;
}

void cSwingModel::setDepthBiasTexture(rTexture* p_depth_bias_texture) {
    if (mpDepthBiasTexture != nullptr) {
        mpDepthBiasTexture->release();
        mpDepthBiasTexture = nullptr;
    }
    mpDepthBiasTexture = p_depth_bias_texture;
    if (p_depth_bias_texture == nullptr) {
        return;
    }
    p_depth_bias_texture->addRef();
}

f32 cSwingModel::getFrequencyFactor() const {
    if (mpSwing != nullptr) {
        return mpSwing->mFrequencyFactor;
    }
    return mFrequencyFactor;
}

f32 cSwingModel::getWeight() const {
    return mWeight;
}

const MtDTI& cSwingModel::getDTI() const {
    return cSwingModel::DTI;
}

const MtDTI& cSwing::getDTI() const {
    return cSwing::DTI;
}

