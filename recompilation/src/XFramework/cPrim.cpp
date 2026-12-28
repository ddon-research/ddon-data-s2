// Reconstructed from the game's DWARF debug information.
#include <new>
#include <algorithm>
#include <string.h>
#include "cPrim.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "cDraw.h"
#include "cPrimBuffer.h"
#include "cPrimObj.h"
#include "cPrimTagList.h"
#include "cPrimTexHandle.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawIndexBuffer.h"
#include "nDrawMaterial.h"
#include "nDrawRasterizerState.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nPrim.h"
#include "rModel.h"
#include "sPrimitive.h"
#include "sScene.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using s32 = int;
namespace nPrim { extern const s32 DEPTH_BACK; }
using s32 = int;
namespace nPrim { extern const s32 DEPTH_AUTO_CALC; }

inline cPrim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPrim::MyDTI cPrim::DTI("cPrim", &::cPrimObj::DTI, 784ul, 0u, 0u);

MtObject* cPrim::MyDTI::newInstance() const {
    return new (16u) cPrim;
}

void* cPrim::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cPrim::DTI)->memAlloc(sz, align, cPrim::DTI.mID);
}

cPrim::cPrim() : mpPrimTagList(nullptr), mpPrimBuffer(nullptr), mCurrentStack(0), mpModel(nullptr), mDispLevel(0), mSubPriority(0), mModelMaterial(0xffffffffu), mCurrentTexHandle(0), m2DModelDepth(0), mModelPriorityBias(0), mpMetaData(nullptr), mMetaDataChanged(false) {
    initPrim();
}

cPrim::~cPrim() {
    if (mpPrimBuffer != nullptr) {
        delete mpPrimBuffer;
        mpPrimBuffer = nullptr;
    }
    if (mpPrimTagList == nullptr) {
        return;
    }
    delete mpPrimTagList;
    mpPrimTagList = nullptr;
}

MtUI* cPrim::createUI(MtProperty& prop) {
    return nullptr;
}

void cPrim::createProperty(MtPropertyList& prop_list) {
    mpPrimTagList->createProperty(prop_list);
    mpPrimBuffer->createProperty(prop_list);
}

void cPrim::clear() {
    mpPrimBuffer->resetBuffer();
    mTexHandle.clear();
    mCurrentTexHandle = 0;
    mCurrentStack = 0;
    mMetaDataChanged = false;
    mpMetaData = nullptr;
    mMetaData.clear();
    memset(&mTexture, 0, sizeof(mTexture));
}

void cPrim::sortTags(uintptr param) {
    cPrimTagList::IndexTag* p_tag = mpPrimTagList->getIndexTags(0);
    cPrimTagList::IndexTag* p_work = reinterpret_cast<cPrimTagList::IndexTag*>(param);
    s32 len = mpPrimTagList->getNumOfTags();
    if (len < 2) {
        return;
    }
    s32 mm = 1;
    do {
        s32 lenmm = len - mm;
        s32 mm2 = mm * 2;
        for (s32 ii = 0; ii < lenmm; ii += mm2) {
            s32 lt = ii;
            s32 md = ii + mm;
            s32 rt = ii + mm2;
            if (rt > len) {
                rt = len;
            }
            mergeTag(p_tag, p_work, lt, md, rt);
        }
        mm *= 2;
    } while (len > mm);
}

void cPrim::mergeTag(cPrimTagList::IndexTag* in_data, cPrimTagList::IndexTag* temp, s32 lt, s32 md, s32 rt) {
    s32 di = lt;
    s32 dj = md;
    s32 kk = lt;
    bool end = false;
    for (s32 ii = lt; ii < md; ii++) {
        temp[ii] = in_data[ii];
    }
    for (s32 jj = md; jj < rt; jj++) {
        temp[jj] = in_data[jj];
    }
    while (!end) {
        if (temp[dj].depth > temp[di].depth) {
            in_data[kk] = temp[dj];
            dj++;
            kk++;
            if (dj == rt) {
                end = true;
            }
        } else {
            in_data[kk] = temp[di];
            di++;
            kk++;
            if (di == md) {
                end = true;
                di = dj;
            }
        }
    }
    for (; kk < rt; kk++) {
        in_data[kk] = temp[di];
        di++;
    }
}

void cPrim::setCDraw(cDraw* p_draw) {
    mStack[mCurrentStack - 1].p_draw = p_draw;
    mpModel = nullptr;
    const MtMatrix& vm = p_draw->getViewMat();
    mViewVec = MtVector4(-vm.m[0].z, -vm.m[1].z, -vm.m[2].z, -vm.m[3].z);
    mViewMatrix = vm;
}

s32 cPrim::push(bool use_vscr) {
    u32 t0 = mCurrentStack;
    if (t0 <= 5u) {
        mpPrimTagList->push();
        mStack[t0].p_draw = nullptr;
        mStack[t0].p_model = nullptr;
        mStack[t0].use_vscr = use_vscr;
        mCurrentStack = mCurrentStack + 1u;
        return 0;
    } else {
        return 9;
    }
}

s32 cPrim::pop() {
    if (mCurrentStack != 0) {
        mpPrimTagList->pop();
        mCurrentStack = mCurrentStack - 1u;
        return 0;
    } else {
        return 10;
    }
}

s32 cPrim::setModel(cDraw* p_draw, rModel* p_model, const MtSphere& boundary, u32 light_group, u32 shadow_group, s32 priority_bias, const cPrim::SmoothEdge& smooth_edge) {
    if ((p_draw->mContext.drawmode & 520u) != 0) {
        if (p_model != mpModel) {
            mpModel = p_model;
            if (p_model->mpIndexBuffer != p_draw->mContext.gstate.pibuf) {
                p_model->mpIndexBuffer->mRefFrame = (nDraw::Resource::mProtectFrame) + (nDraw::Resource::mRenderFrame);
                p_draw->mContext.gstate.pibuf = p_model->mpIndexBuffer;
                p_draw->mContext.gstate.modified = 1;
            }
            mModelMaterial = 0xFFFFFFFF;
        }
    } else {
        mSmoothEdge = smooth_edge;
        setModelCmn(p_draw, p_model, boundary, light_group);
    }
    mModelPriorityBias = priority_bias;
    if (priority_bias > 0x7FFF0000) {
        mModelPriorityBias = 0x7FFF0000;
    } else {
        if (priority_bias <= -2147418113) {
            mModelPriorityBias = -2147418112;
        }
    }
    return 0;
}

void cPrim::setModelCmn(cDraw* p_draw, rModel* p_model, const MtSphere& boundary, const u32 light_group) {
    sScene::getInstance()->setAmbientState(p_draw, light_group, sScene::AMBIENT_SH | sScene::AMBIENT_SHADOW_REGION | sScene::AMBIENT_ENVCUBE, boundary);
    sScene::getInstance()->setLightState(p_draw, light_group, sPrimitive::getInstance()->getPrimModelLtNum(), boundary);
    if (p_model != mpModel) {
        mpModel = p_model;
        p_draw->setIndexBuffer(p_model->mpIndexBuffer, 0);
        mModelMaterial = 0xffffffff;
    }
    if (mSmoothEdge.type != SmoothEdge::NONE) {
        MtVector4 alpha_v(mSmoothEdge.min_v, mSmoothEdge.max_v, 0.0f, 0.0f);
        nDraw::ConstantTable* pct = p_draw->beginConstantBuffer(0x29eu, false);
        if (pct != nullptr) {
            pct->setVectorF(0x400u, &alpha_v.x);
        }
        p_draw->endConstantBuffer(0x29eu);
    }
}

s32 cPrim::drawModel(cDraw* p_draw, u32 primitive_no, const MtMatrix& matrix, const MtColor& color, u32 intensity, const nPrim::Material& material, u32 volume, f32 envmap_power, const cPrim::UVOffset& uvoffset, u32 shadow_group) {
    if ((p_draw->mContext.drawmode & (nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST)) != 0) {
        p_draw->setFunction(0x6ACu, 0xC922F6ADu);
        drawModelShadowCast(p_draw, primitive_no, matrix, shadow_group);
    } else {
        drawModelCmn(p_draw, primitive_no, matrix, color, intensity, material, volume, envmap_power, uvoffset);
    }
    return 0;
}

void cPrim::drawModelShadowCast(cDraw* p_draw, u32 primitive_no, const MtMatrix& matrix, u32 shadow_group) {
    p_draw->setFunction(0x50Au, 0xD3D3750Bu);
    nDraw::ConstantTable* pct = p_draw->beginConstantBuffer(0x173u, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xE00u, matrix.transpose());
    }
    p_draw->endConstantBuffer(0x173u);
    p_draw->setFunction(0x61Cu, 0x61Cu);
    const rModel::PRIMITIVE_INFO* pprim = mpModel->mPrimitiveInfo;
    nDraw::VertexBuffer* pvbuf = mpModel->mpVertexBuffer;
    const rModel::PRIMITIVE_INFO* pp = &pprim[primitive_no];
    nDraw::Material* pm = const_cast<nDraw::Material*>(mpModel->getMaterial(pp->material_no));
    if (pp->bridge) {
        return;
    }
    p_draw->beginMaterial(pm);
    p_draw->setFunction(0x58Cu, 0x58Cu);
    p_draw->setTexture(0x377u, nullptr);
    p_draw->setInputLayout(pp->inputlayout, 0u);
    p_draw->setPrimitiveTopology(static_cast<nDraw::PRIMITIVE_TOPOLOGY>(pp->topology));
    p_draw->setVertexBuffer(0u, pvbuf, pp->vertex_stride, pp->vertex_base);
    p_draw->beginDraw();
    p_draw->setDrawPriority(pp->alphapri);
    p_draw->drawIndexed(pp->index_num, pp->index_ofs, pp->index_base);
    p_draw->endDraw();
    p_draw->endMaterial();
}

void cPrim::drawModelCmn(cDraw* p_draw, u32 primitive_no, const MtMatrix& matrix, const MtColor& color, u32 intensity, const nPrim::Material& material, u32 volume, f32 envmap_power, const cPrim::UVOffset& uvoffset) {
    p_draw->setFunction(0x6ac, 0x7aacd6af);
    p_draw->setFunction(0x50a, 0xd3d3750b);
    nDraw::ConstantTable* pct = p_draw->beginConstantBuffer(0x173, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xE00u, matrix.transpose());
    }
    p_draw->endConstantBuffer(0x173);
    p_draw->setFunction(0x5db, 0x5db);
    pct = p_draw->beginConstantBuffer(0x23a, false);
    pct->setScalarF(0x2001, 0.0f);
    p_draw->endConstantBuffer(0x23a);
    const rModel::PRIMITIVE_INFO* pprim = mpModel->getPrimitives();
    nDraw::VertexBuffer* pvbuf = mpModel->getVertexBuffer();
    u32 spri = mSubPriority & 0xfff;
    bool fog_enable = (material.attribute & nPrim::Material::ATTR_NOFOG) == 0;
    bool refract = (material.attribute & nPrim::Material::ATTR_REFRACT) != 0;
    bool blur = (material.attribute & nPrim::Material::ATTR_BLUR) != 0;
    bool a_refract = (material.attribute & nPrim::Material::ATTR_REFRACT_ALPHA) != 0;
    bool uv_displace = (material.attribute & nPrim::Material::ATTR_REFRACT_UV) != 0;
    bool use_primfc = false;
    bool lv_corr = (material.attribute & nPrim::Material::ATTR_LV_CORRECTION) != 0;
    bool alpha_corr = (material.attribute & nPrim::Material::ATTR_ALPHA_CORRECTION) != 0;
    bool symmetry = (material.attribute & nPrim::Material::ATTR_SYMMETRY) != 0;
    nDraw::PASS_TYPE override_pass = nDraw::MAX_PASS;
    if (blur || refract || a_refract) {
        override_pass = nDraw::PASS_DISTORTION;
    } else if (color.a < 0xff || volume != 0 || mSmoothEdge.type != SmoothEdge::NONE || lv_corr || alpha_corr || uv_displace) {
        override_pass = nDraw::PASS_TRANSPARENT;
    } else {
        override_pass = nDraw::MAX_PASS;
    }
    p_draw->setOverrideDrawPass(override_pass);
    const rModel::PRIMITIVE_INFO* pp = &pprim[primitive_no];
    nDraw::Material* pm = const_cast<nDraw::Material*>(mpModel->getMaterial(pp->material_no));
    p_draw->setFunction(0x58c, 0x58c);
    p_draw->setTexture(0x377, nullptr);
    p_draw->setTransparency(color.a / 255.0f);
    p_draw->beginMaterial(pm);
    p_draw->setFunction(0x50a, 0xd3d3750b);
    nDraw::ConstantTable* pctmat = p_draw->duplicateConstantBuffer(0x20e);
    if (blur || refract || a_refract || uv_displace) {
        pct = p_draw->beginConstantBuffer(0x29f, false);
        if (pct != nullptr) {
            pct->setScalarF(0x1, intensity / 256.0f);
        }
        p_draw->endConstantBuffer(0x29f);
        if (pctmat != nullptr) {
            const f32 div_v = 1.0f / 255.0f;
            MtVector4 scale(color.r * div_v, color.g * div_v, color.b * div_v, 1.0f);
            pctmat->setVectorF(0x801, &scale.x);
        }
    } else {
        if (pctmat != nullptr) {
            const f32 div_v = 1.0f / 255.0f;
            f32 power = intensity / 256.0f;
            MtVector4 scale(power * (color.r * div_v), power * (color.g * div_v), power * (color.b * div_v), 1.0f);
            pctmat->setVectorF(0x801, &scale.x);
        }
    }
    if (uvoffset.offset_num >= 1) {
        f32* pcbuf = reinterpret_cast<f32*>(pctmat) + 8;
        pcbuf[3] = uvoffset.offset[0].x;
        pcbuf[7] = uvoffset.offset[0].y;
    }
    if (uvoffset.offset_num >= 2) {
        f32* pcbuf = reinterpret_cast<f32*>(pctmat) + 16;
        pcbuf[3] = uvoffset.offset[1].x;
        pcbuf[7] = uvoffset.offset[1].y;
    }
    if (uvoffset.offset_num >= 3) {
        f32* pcbuf = reinterpret_cast<f32*>(pctmat) + 24;
        pcbuf[3] = uvoffset.offset[2].x;
        pcbuf[7] = uvoffset.offset[2].y;
    }
    p_draw->setInputLayout(pp->inputlayout, 0);
    p_draw->setPrimitiveTopology(static_cast<nDraw::PRIMITIVE_TOPOLOGY>(pp->topology));
    p_draw->setVertexBuffer(0, pvbuf, pp->vertex_stride, pp->vertex_base);
    if (blur || refract || a_refract || mSmoothEdge.type != SmoothEdge::NONE || volume != 0 || lv_corr || alpha_corr || uv_displace) {
        p_draw->setFunction(0x5e1, 0xb09d07ee);
        use_primfc = true;
    }
    if (color.a < 0xff || volume != 0 || p_draw->getDrawPass() == nDraw::PASS_TRANSPARENT || blur || refract || a_refract || mSmoothEdge.type != SmoothEdge::NONE || lv_corr || alpha_corr || uv_displace) {
        const MtVector3 pos(matrix.m[3].x, matrix.m[3].y, matrix.m[3].z);
        const MtMatrix& view = p_draw->getViewMat();
        f32 vd = -(pos.x * view.m[0].z + pos.y * view.m[1].z + pos.z * view.m[2].z + view.m[3].z);
        s32 zofs = static_cast<s32>(vd) > 0x7fff ? 0x7fff : static_cast<s32>(vd);
        u32 tpri = (0x7fff - (zofs > 0 ? zofs : 0)) << 12;
        bool z_write = (material.attribute & nPrim::Material::ATTR_ZWRITE) != 0;
        bool z_test = (material.attribute & nPrim::Material::ATTR_NOZTEST) == 0;
        SO_HANDLE ds = 0x7d2f61bb;
        if (z_write && z_test) { ds = 0xb81391b9; }
        else if (!z_test) { ds = z_write ? 0xa967c1bc : 0xeab421b8; }
        s32 pri = static_cast<s32>(tpri) + mModelPriorityBias;
        pri = pri > 0x7fff000 ? 0x7fff000 : pri;
        tpri = pri < 0 ? 0 : pri;
        if (blur) {
            nDraw::Scene* p_scn = p_draw->getScene();
            nDraw::Texture* p_tex = nullptr;
            if (p_scn != nullptr) {
                p_tex = p_scn->getTexture(nDraw::PASS_DISTORTION);
            }
            if (p_tex != nullptr) {
                p_draw->setTexture(0x890f83ab, p_tex);
            }
            if (p_draw->getFunction(0xffbd0582) != 0xffbd0582) {
                p_draw->setFunction(0x7d7, 0x591427d8);
            } else {
                p_draw->setFunction(0x7d7, 0x7d7);
            }
            p_draw->setFunction(0x7d9, 0xb7ce47da);
        } else if (refract) {
            nDraw::Scene* p_scn = p_draw->getScene();
            nDraw::Texture* p_tex = nullptr;
            if (p_scn != nullptr) {
                p_tex = p_scn->getTexture(nDraw::PASS_DISTORTION);
            }
            if (p_tex != nullptr) {
                p_draw->setTexture(0x890f83ab, p_tex);
            }
            if (p_draw->getFunction(0xffbd0582) != 0xffbd0582) {
                p_draw->setFunction(0x7d7, 0x591427d8);
            } else {
                p_draw->setFunction(0x7d7, 0x7d7);
            }
            p_draw->setFunction(0x7d9, 0xe97757db);
        } else if (a_refract) {
            nDraw::Scene* p_scn = p_draw->getScene();
            nDraw::Texture* p_tex = nullptr;
            if (p_scn != nullptr) {
                p_tex = p_scn->getTexture(nDraw::PASS_DISTORTION);
            }
            if (p_tex != nullptr) {
                p_draw->setTexture(0x890f83ab, p_tex);
            }
            p_draw->setFunction(0x7d9, 0x081357dc);
        } else if (uv_displace) {
            p_draw->setFunction(0x7d9, 0x34f917dd);
        } else {
            p_draw->setFunction(0x7d9, 0x7d9);
        }
        p_draw->setDrawPriority(tpri | spri);
        p_draw->setDepthStencilState(ds, 0);
    } else {
        if (p_draw->getDrawPass() == nDraw::PASS_OVERLAP) {
            p_draw->setDrawPriority(pp->alphapri << 9);
            p_draw->setDepthStencilState(0x1bb, 0);
        } else {
            p_draw->setDrawPriority(spri);
            p_draw->setDepthStencilState(0x1b9, 0);
        }
    }
    if (fog_enable) {
        static const SO_HANDLE fog_table[34] = {
            0x08a9f7ec, 0x00000000, 0xdc2dd7ed, 0xdc2dd7ed, 0xdc2dd7ed, 0x08a9f7ec, 0x08a9f7ec, 0xdc2dd7ed, 0xdc2dd7ed, 0xdc2dd7ed, 0x00000000, 0x00000000,
            0xdc2dd7ed, 0xdc2dd7ed, 0xdc2dd7ed, 0xdc2dd7ed, 0x00000000, 0x08a9f7ec, 0x00000000, 0xdc2dd7ed, 0xdc2dd7ed, 0xdc2dd7ed, 0x08a9f7ec, 0x08a9f7ec,
            0xdc2dd7ed, 0xdc2dd7ed, 0xdc2dd7ed, 0x00000000, 0x00000000, 0xdc2dd7ed, 0xdc2dd7ed, 0xdc2dd7ed, 0xdc2dd7ed, 0x00000000,
        };
        sScene::mpInstance->setFogState(p_draw, 1);
        if (fog_table[material.bs_idx] != 0) {
            p_draw->setFunction(0xb37ad4db, fog_table[material.bs_idx]);
        }
    } else {
        sScene::mpInstance->setFogState(p_draw, 0);
    }
    nPrim::setAlphaBlendState(p_draw, material);
    if (p_draw->getDrawPass() != nDraw::PASS_ALPHA_MASK) {
        p_draw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
    }
    if (volume != 0) {
        nDraw::Scene* p_scn = p_draw->getScene();
        if (p_scn != nullptr) {
            nDraw::Texture* p_tex = p_scn->getDepthTexture();
            p_draw->setTexture(0x377b633a, p_tex);
        } else {
            p_draw->setTexture(0x377b633a, nullptr);
        }
        p_draw->setFunction(0x7e3, 0xdd3137e4);
        if (pctmat != nullptr) {
            pctmat->setScalarF(0x7001, static_cast<f32>(volume));
        }
    } else {
        p_draw->setTexture(0x377b633a, nullptr);
        p_draw->setFunction(0x7e3, 0x7e3);
    }
    switch (mSmoothEdge.type) {
        case SmoothEdge::DEFAULT:
            p_draw->setFunction(0x7de, 0xa2bc77df);
            break;
        case SmoothEdge::INVERSE:
            p_draw->setFunction(0x7de, 0xd82f87e0);
            break;
        case SmoothEdge::VERTEX_NORMAL:
            p_draw->setFunction(0x7de, 0x0c2257e1);
            break;
        case SmoothEdge::VERTEX_NORMAL_INVERSE:
            p_draw->setFunction(0x7de, 0x64bd47e2);
            break;
        default:
            p_draw->setFunction(0x7de, 0x7de);
            break;
    }
    if (pctmat != nullptr) {
        MtVector3 rgb = pctmat->getVector3F(0x4801);
        rgb.x *= envmap_power;
        rgb.y *= envmap_power;
        rgb.z *= envmap_power;
        pctmat->setVectorF(0x4801, &rgb.x);
    }
    if ((alpha_corr || lv_corr) && mMetaData.p_data[6] != nullptr) {
        nPrim::MetaDataLvCorrection* pdata = static_cast<nPrim::MetaDataLvCorrection*>(mMetaData.p_data[6]);
        MtFloat3 lv_val(pdata->lv_min, pdata->lv_max, static_cast<f32>(pdata->atten));
        pct = p_draw->beginConstantBuffer(0x29b, false);
        if (pct != nullptr) {
            pct->setVectorF(0x801, &pdata->color_const.x);
            pct->setVectorF(0x4801, &lv_val.x);
        }
        p_draw->endConstantBuffer(0x29b);
        if (lv_corr) {
            if (pdata->atten > 0) {
                p_draw->setFunction(0x7e5, 0x5c2e77e8);
            } else if (pdata->atten < 0) {
                p_draw->setFunction(0x7e5, 0x8706a7e7);
            } else {
                p_draw->setFunction(0x7e5, 0x3e7c47e6);
            }
        } else if (alpha_corr) {
            if (pdata->atten > 0) {
                p_draw->setFunction(0x7e5, 0x72da07eb);
            } else if (pdata->atten < 0) {
                p_draw->setFunction(0x7e5, 0xa9f2d7ea);
            } else {
                p_draw->setFunction(0x7e5, 0x671027e9);
            }
        }
    } else {
        p_draw->setFunction(0x7e5, 0x7e5);
    }
    if (symmetry) {
        const nDraw::RasterizerState* p_rs = pm->getRasterizerState();
        u32 cull_mode = p_rs->getDesc()->cull_mode;
        switch (cull_mode) {
            case 1:
                p_draw->setRasterizerState(0x1c2);
                break;
            case 2:
                p_draw->setRasterizerState(0x1cf);
                break;
        }
        p_draw->setFunction(0x61c, 0x261fc622);
    } else {
        p_draw->setFunction(0x61c, 0x61c);
    }
    p_draw->beginDraw();
    p_draw->drawIndexed(pp->index_num, pp->index_ofs, pp->index_base);
    p_draw->endDraw();
    p_draw->endMaterial();
    if (use_primfc) {
        p_draw->setFunction(0x5e1, 0x5e1);
    }
    p_draw->setOverrideDrawPass(nDraw::MAX_PASS);
}

s32 cPrim::draw2DModelCmn(cDraw* p_draw, u32 primitive_no, const MtMatrix& matrix, const MtColor& color, u32 intensity, const nPrim::Material& material, u32 volume, f32 envmap_power, const cPrim::UVOffset& uvoffset, u32 depth, bool clear_z) {
    p_draw->setFunction(0x6ac, 0x7aacd6af);
    p_draw->setFunction(0x50a, 0xd3d3750b);
    nDraw::ConstantTable* pct = p_draw->beginConstantBuffer(0x173, false);
    if (pct != nullptr) {
        pct->setMatrixF(0xE00u, matrix.transpose());
    }
    p_draw->endConstantBuffer(0x173);
    const rModel::PRIMITIVE_INFO* pprim = mpModel->getPrimitives();
    nDraw::VertexBuffer* pvbuf = mpModel->getVertexBuffer();
    u32 spri = mSubPriority & 0xfff;
    bool lv_corr = (material.attribute & nPrim::Material::ATTR_LV_CORRECTION) != 0;
    bool alpha_corr = (material.attribute & nPrim::Material::ATTR_ALPHA_CORRECTION) != 0;
    bool symmetry = (material.attribute & nPrim::Material::ATTR_SYMMETRY) != 0;
    bool use_primfc = false;
    p_draw->setIndexBuffer(mpModel->getIndexBuffer(), 0);
    p_draw->setOverrideDrawPass(nDraw::PASS_SCREEN);
    const rModel::PRIMITIVE_INFO* pp = &pprim[primitive_no];
    nDraw::Material* pmat = const_cast<nDraw::Material*>(mpModel->getMaterial(pp->material_no));
    p_draw->setFunction(0x58c, 0x58c);
    p_draw->setTexture(0x377, nullptr);
    p_draw->setTransparency(color.a / 255.0f);
    p_draw->beginMaterial(pmat);
    p_draw->setFunction(0x50a, 0xd3d3750b);
    nDraw::ConstantTable* pctmat = p_draw->duplicateConstantBuffer(0x20e);
    if (pctmat != nullptr) {
        const f32 div_v = 1.0f / 255.0f;
        f32 power = intensity / 256.0f;
        MtVector4 scale(power * (color.r * div_v), power * (color.g * div_v), power * (color.b * div_v), 1.0f);
        pctmat->setVectorF(0x801, &scale.x);
    }
    p_draw->setTexture(0x33a, nullptr);
    if (pctmat != nullptr) {
        if (uvoffset.offset_num >= 1) {
            f32* pcbuf = reinterpret_cast<f32*>(pctmat) + 8;
            pcbuf[3] = uvoffset.offset[0].x;
            pcbuf[7] = uvoffset.offset[0].y;
        }
        if (uvoffset.offset_num >= 2) {
            f32* pcbuf = reinterpret_cast<f32*>(pctmat) + 16;
            pcbuf[3] = uvoffset.offset[1].x;
            pcbuf[7] = uvoffset.offset[1].y;
        }
        if (uvoffset.offset_num >= 3) {
            f32* pcbuf = reinterpret_cast<f32*>(pctmat) + 24;
            pcbuf[3] = uvoffset.offset[2].x;
            pcbuf[7] = uvoffset.offset[2].y;
        }
    }
    p_draw->setInputLayout(pp->inputlayout, 0);
    p_draw->setPrimitiveTopology(static_cast<nDraw::PRIMITIVE_TOPOLOGY>(pp->topology));
    p_draw->setVertexBuffer(0, pvbuf, pp->vertex_stride, pp->vertex_base);
    if (alpha_corr || lv_corr || mSmoothEdge.type != SmoothEdge::NONE) {
        p_draw->setFunction(0x5e1, 0xb09d07ee);
        p_draw->setFunction(0x7d9, 0x7d9);
        p_draw->setFunction(0x7e3, 0x7e3);
        use_primfc = true;
    }
    if (color.a < 0xff || mSmoothEdge.type != SmoothEdge::NONE || lv_corr || alpha_corr) {
        if (depth == ::nPrim::DEPTH_AUTO_CALC) {
            const MtVector3 pos(matrix.m[3].x, matrix.m[3].y, matrix.m[3].z);
            const MtMatrix& view = p_draw->getViewMat();
            f32 vd = -(pos.x * view.m[0].z + pos.y * view.m[1].z + pos.z * view.m[2].z + view.m[3].z);
            s32 zofs = static_cast<s32>(vd) > 0x7fff ? 0x7fff : static_cast<s32>(vd);
            u32 tpri = 0x7fff - (zofs > 0 ? zofs : 0);
            p_draw->setDrawPriority(spri | ((tpri & 0xf) << 12) | (nDraw::PASS_TRANSPARENT << 16));
        } else {
            nPrim::DepthOrder priority;
            priority.depth = 0x7fff - (depth > 0x7fff ? 0x7fff : depth);
            priority.subpri = nDraw::PASS_TRANSPARENT;
            p_draw->setDrawPriority(priority);
        }
        p_draw->setDepthStencilState(0x1bb, 0);
    } else {
        switch (p_draw->getDrawPass()) {
            case nDraw::PASS_OVERLAP:
                if (depth == ::nPrim::DEPTH_AUTO_CALC) {
                    u32 tpri = (nDraw::PASS_OVERLAP << 16) | (pp->alphapri << 9);
                    p_draw->setDrawPriority(tpri);
                } else {
                    nPrim::DepthOrder priority;
                    priority.depth = 0x7fff - (depth > 0x7fff ? 0x7fff : depth);
                    priority.subpri = nDraw::PASS_OVERLAP;
                    p_draw->setDrawPriority(priority);
                }
                p_draw->setDepthStencilState(0x1bb, 0);
                break;
            case nDraw::PASS_ALPHA_MASK:
                if (depth == ::nPrim::DEPTH_AUTO_CALC) {
                    u32 tpri = nDraw::PASS_ALPHA_MASK << 16;
                    p_draw->setDrawPriority(tpri);
                } else {
                    nPrim::DepthOrder priority;
                    priority.depth = 0x7fff - (depth > 0x7fff ? 0x7fff : depth);
                    priority.subpri = nDraw::PASS_ALPHA_MASK;
                    p_draw->setDrawPriority(priority);
                }
                p_draw->setDepthStencilState(0x1b9, 0);
                break;
            case nDraw::PASS_TRANSPARENT:
                if (depth == ::nPrim::DEPTH_AUTO_CALC) {
                    const MtVector3 pos(matrix.m[3].x, matrix.m[3].y, matrix.m[3].z);
                    const MtMatrix& view = p_draw->getViewMat();
                    f32 vd = -(pos.x * view.m[0].z + pos.y * view.m[1].z + pos.z * view.m[2].z + view.m[3].z);
                    s32 zofs = static_cast<s32>(vd) > 0x7fff ? 0x7fff : static_cast<s32>(vd);
                    u32 tpri = 0x7fff - (zofs > 0 ? zofs : 0);
                    p_draw->setDrawPriority(spri | ((tpri & 0xf) << 12) | (nDraw::PASS_TRANSPARENT << 16));
                } else {
                    nPrim::DepthOrder priority;
                    priority.depth = 0x7fff - (depth > 0x7fff ? 0x7fff : depth);
                    priority.subpri = nDraw::PASS_TRANSPARENT;
                    p_draw->setDrawPriority(priority);
                }
                p_draw->setDepthStencilState(0x1bb, 0);
                break;
            default:
                if (depth == ::nPrim::DEPTH_AUTO_CALC) {
                    p_draw->setDrawPriority(nDraw::PASS_SOLID << 16);
                } else {
                    nPrim::DepthOrder priority;
                    priority.depth = 0x7fff - (depth > 0x7fff ? 0x7fff : depth);
                    priority.subpri = nDraw::PASS_SOLID;
                    p_draw->setDrawPriority(priority);
                }
                p_draw->setDepthStencilState(0x1b9, 0);
                break;
        }
    }
    if (clear_z) {
        p_draw->clear(0x30, MtColorF::Zero, 1.0f, 0);
    }
    switch (mSmoothEdge.type) {
        case SmoothEdge::DEFAULT:
            p_draw->setFunction(0x7de, 0xa2bc77df);
            break;
        case SmoothEdge::INVERSE:
            p_draw->setFunction(0x7de, 0xd82f87e0);
            break;
        case SmoothEdge::VERTEX_NORMAL:
            p_draw->setFunction(0x7de, 0x0c2257e1);
            break;
        case SmoothEdge::VERTEX_NORMAL_INVERSE:
            p_draw->setFunction(0x7de, 0x64bd47e2);
            break;
        default:
            p_draw->setFunction(0x7de, 0x7de);
            break;
    }
    if ((alpha_corr || lv_corr) && mMetaData.p_data[6] != nullptr) {
        nPrim::MetaDataLvCorrection* pdata = static_cast<nPrim::MetaDataLvCorrection*>(mMetaData.p_data[6]);
        MtFloat3 lv_val(pdata->lv_min, pdata->lv_max, static_cast<f32>(pdata->atten));
        pct = p_draw->beginConstantBuffer(0x29b, false);
        if (pct != nullptr) {
            pct->setVectorF(0x801, &pdata->color_const.x);
            pct->setVectorF(0x4801, &lv_val.x);
        }
        p_draw->endConstantBuffer(0x29b);
        if (lv_corr) {
            if (pdata->atten > 0) {
                p_draw->setFunction(0x7e5, 0x5c2e77e8);
            } else if (pdata->atten < 0) {
                p_draw->setFunction(0x7e5, 0x8706a7e7);
            } else {
                p_draw->setFunction(0x7e5, 0x3e7c47e6);
            }
        } else if (alpha_corr) {
            if (pdata->atten > 0) {
                p_draw->setFunction(0x7e5, 0x72da07eb);
            } else if (pdata->atten < 0) {
                p_draw->setFunction(0x7e5, 0xa9f2d7ea);
            } else {
                p_draw->setFunction(0x7e5, 0x671027e9);
            }
        }
    } else {
        p_draw->setFunction(0x7e5, 0x7e5);
    }
    sScene::mpInstance->setFogState(p_draw, 0);
    nPrim::setAlphaBlendState(p_draw, material);
    if (p_draw->getDrawPass() != nDraw::PASS_ALPHA_MASK) {
        p_draw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
    }
    if (symmetry) {
        const nDraw::RasterizerState* p_rs = pmat->getRasterizerState();
        u32 cull_mode = p_rs->getDesc()->cull_mode;
        switch (cull_mode) {
            case 1:
                p_draw->setRasterizerState(0x1c2);
                break;
            case 2:
                p_draw->setRasterizerState(0x1cf);
                break;
        }
        p_draw->setFunction(0x61c, 0x261fc622);
    } else {
        p_draw->setFunction(0x61c, 0x61c);
    }
    p_draw->beginDraw();
    p_draw->drawIndexed(pp->index_num, pp->index_ofs, pp->index_base);
    p_draw->endDraw();
    p_draw->endMaterial();
    if (use_primfc) {
        p_draw->setFunction(0x5e1, 0x5e1);
    }
    p_draw->setOverrideDrawPass(nDraw::MAX_PASS);
    return 0;
}

s32 cPrim::begin2DModel(cDraw* p_draw, rModel* p_model, const MtSphere& boundary, const u32 light_group, const cPrim::PrimCamera& cam, u32 depth) {
    mCurrent2DView.setLookAtRH(cam.pos, cam.target, cam.up);
    mCurrent2DProj.setPerspectiveFovRH(cam.near_v, cam.far_v, cam.fov * 0.017453294f, 1.0f);
    mSave2DView = p_draw->getViewMat();
    mSave2DProj = p_draw->getProjMat();
    mSave2DViewport = p_draw->getViewport();
    m2DModelDepth = depth;
    return setModel(p_draw, p_model, boundary, light_group, 0, 0, SmoothEdge());
}

s32 cPrim::end2DModel(cDraw* p_draw) {
    p_draw->setupScene(mSave2DView, mSave2DProj, mSave2DViewport, 100);
    
    // workaround
    cDraw::TARGET_STATE& t1 = *reinterpret_cast<cDraw::TARGET_STATE*>(reinterpret_cast<u8*>(p_draw) + 0x108);
    if (mSave2DViewport.r != t1.scissor.r ||
        mSave2DViewport.t != t1.scissor.t ||
        mSave2DViewport.l != t1.scissor.l ||
        mSave2DViewport.b != t1.scissor.b) {
        t1.scissor = mSave2DViewport;
        t1.rscissor = mSave2DViewport;
        t1.rscissor.l /= 2;
        t1.rscissor.t /= 2;
        t1.rscissor.r /= 2;
        t1.rscissor.b /= 2;
        t1.modified = 1;
    }
    return 0;
}

s32 cPrim::draw2DModel(cDraw* p_draw, const MtRect& rect, u32 primitive_no, const MtMatrix& matrix, const MtColor& color, u32 intensity, const nPrim::Material& material, u32 volume, f32 envmap_power, const cPrim::UVOffset& uvoffset, bool clear_z) {
    p_draw->setupScene(mCurrent2DView, mCurrent2DProj, rect, 100.0f);
    p_draw->setScissorRect(rect);
    draw2DModelCmn(p_draw, primitive_no, matrix, color, intensity, material, volume, envmap_power, uvoffset, m2DModelDepth, clear_z);
    return 0;
}

const MtDTI& cPrim::getDTI() const {
    return cPrim::DTI;
}

s32 cPrim::drawPolyStripFT(const nPrim::Vertex* p_array, const u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume, bool norm_tg) {
    if (p_array[vnum - 1].col.a == 0) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    nPrim::Material mat(material);
    mat.tex_handle = mCurrentTexHandle;
    mat.type = nPrim::Material::TYPE_POLYGON;
    if (order == nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(p_array[0].pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = nPrim::DEPTH_BACK < order ? nPrim::DEPTH_BACK : order;
    u32 vb_size = sizeof(nPrim::VertexFormat) * vnum;
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    u32 zz = static_cast<s32>(static_cast<f32>(zofs + 0x8000));
    u32 n[3];
    u32 t[3];
    if (norm_tg) {
        n[0] = static_cast<s32>(p_array[0].normal.x * 127.5f);
        n[1] = static_cast<s32>(p_array[0].normal.y * 127.5f);
        n[2] = static_cast<s32>(p_array[0].normal.z * 127.5f);
        t[0] = static_cast<s32>(p_array[0].tangent.x * 127.5f);
        t[1] = static_cast<s32>(p_array[0].tangent.y * 127.5f);
        t[2] = static_cast<s32>(p_array[0].tangent.z * 127.5f);
    }
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[ui].pos = p_array[ui].pos;
        temp_vf[ui].color = p_array[vnum - 1].col.rgba;
        temp_vf[ui].u = static_cast<s32>(p_array[ui].tex_coord.u * 4096.0f);
        temp_vf[ui].v = static_cast<s32>(p_array[ui].tex_coord.v * 4096.0f);
        temp_vf[ui].zofs = zz;
        temp_vf[ui].intensity = static_cast<s32>(static_cast<f32>(p_array[ui].hdr_intensity));
        if (norm_tg) {
            temp_vf[ui].poly_normal_x = n[0];
            temp_vf[ui].poly_normal_y = n[1];
            temp_vf[ui].poly_normal_z = n[2];
            temp_vf[ui].poly_binormal = static_cast<s32>(static_cast<f32>(p_array[0].binormal));
            temp_vf[ui].poly_tangent_x = t[0];
            temp_vf[ui].poly_tangent_y = t[1];
            temp_vf[ui].poly_tangent_z = t[2];
        }
        temp_vf[ui].poly_volume = static_cast<s32>(static_cast<f32>(static_cast<s32>(volume - 128)));
    }
    mpPrimBuffer->endWrite(true);
    u32 inum = (vnum + 3) & ~1u;
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    return mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), temp_vb, nullptr, vnum, inum));
}

s32 cPrim::drawCloudParticle(const MtVector3& gen_pos, const MtVector3& pos0, const MtVector3& pos1, const MtVector3& pos2, const MtVector3& pos3, f32 alpha, const nPrim::Rect& rect, const nPrim::Material& material, s32 depth) {
    extern const s32 elf_DEPTH_BACK __asm__("_ZN5nPrim10DEPTH_BACKE");
    extern const s32 elf_DEPTH_AUTO_CALC __asm__("_ZN5nPrim15DEPTH_AUTO_CALCE");
    if (alpha == 0.0f) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    if (depth == elf_DEPTH_AUTO_CALC) {
        order = calcDepthOrder((pos0 + pos1 + pos2 + pos3) * 0.25f);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = elf_DEPTH_BACK <= order ? elf_DEPTH_BACK : order;
    nPrim::Material mat = material;
    mat.tex_handle = mCurrentTexHandle;
    nPrim::CloudVertexFormat vv[4];
    vv[0].gen_pos = vv[1].gen_pos = vv[2].gen_pos = vv[3].gen_pos = gen_pos;
    vv[0].pos = pos0;
    vv[1].pos = pos1;
    vv[2].pos = pos2;
    vv[3].pos = pos3;
    vv[0].u = rect.x;
    vv[0].v = rect.y;
    vv[1].u = rect.x + rect.w;
    vv[1].v = rect.y;
    vv[2].u = rect.x;
    vv[2].v = rect.y + rect.h;
    vv[3].u = rect.x + rect.w;
    vv[3].v = rect.y + rect.h;
    vv[0].alpha = vv[1].alpha = vv[2].alpha = vv[3].alpha = alpha;
    mat.attribute |= nPrim::Material::ATTR_CLOUD;
    return writeToBuffer(vv, sizeof(vv), mat, nPrim::Material::TYPE_CLOUD, order, 4, 6);
}

s32 cPrim::drawCloudBillboard(const MtVector3& gen_pos, const MtVector3& local_pos, f32 size, f32 asp, f32 alpha, const nPrim::Rect& rect, const nPrim::Material& material, s32 depth) {
    extern const s32 elf_DEPTH_BACK __asm__("_ZN5nPrim10DEPTH_BACKE");
    extern const s32 elf_DEPTH_AUTO_CALC __asm__("_ZN5nPrim15DEPTH_AUTO_CALCE");
    if (alpha == 0.0f) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    if (depth == elf_DEPTH_AUTO_CALC) {
        order = calcDepthOrder(gen_pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = elf_DEPTH_BACK <= order ? elf_DEPTH_BACK : order;
    nPrim::Material mat = material;
    mat.tex_handle = mCurrentTexHandle;
    nPrim::CloudBillboardVertexFormat vv[4];
    vv[0].gen_pos = vv[1].gen_pos = vv[2].gen_pos = vv[3].gen_pos = gen_pos;
    vv[0].alpha = vv[1].alpha = vv[2].alpha = vv[3].alpha = static_cast<s32>(alpha * 32767.0f);
    f32 max_pos = std::max(std::max(fabsf(local_pos.x), fabsf(local_pos.y)), fabsf(local_pos.z));
    s32 pos_scale = 256;
    MtVector3 lp = local_pos;
    if (max_pos > 32767.0f) {
        f32 s = max_pos / 32767.0f;
        lp *= 1.0f / s;
        pos_scale = static_cast<s32>(s * 256.0f);
    }
    vv[0].pos_x = vv[1].pos_x = vv[2].pos_x = vv[3].pos_x = static_cast<s32>(lp.x);
    vv[0].pos_y = vv[1].pos_y = vv[2].pos_y = vv[3].pos_y = static_cast<s32>(lp.y);
    vv[0].pos_z = vv[1].pos_z = vv[2].pos_z = vv[3].pos_z = static_cast<s32>(lp.z);
    vv[0].pos_scale = vv[1].pos_scale = vv[2].pos_scale = vv[3].pos_scale = pos_scale;
    s16 s_asp = static_cast<s32>(asp * 256.0f);
    vv[0].asp = -s_asp;
    vv[1].asp = s_asp;
    vv[2].asp = s_asp;
    vv[3].asp = -s_asp;
    vv[0].size = size;
    vv[1].size = size;
    vv[2].size = -size;
    vv[3].size = -size;
    vv[0].u = rect.x;
    vv[0].v = rect.y;
    vv[1].u = rect.x + rect.w;
    vv[1].v = rect.y;
    vv[2].u = rect.x;
    vv[2].v = rect.y + rect.h;
    vv[3].u = rect.x + rect.w;
    vv[3].v = rect.y + rect.h;
    mat.attribute |= nPrim::Material::ATTR_CLOUD;
    return writeToBuffer(vv, sizeof(vv), mat, nPrim::Material::TYPE_CLOUD_BILLBOARD, order, 4, 6);
}

s32 cPrim::writeToBuffer(void* p_vb, u32 vb_size, const nPrim::Material& material, u32 prim_type, s32 order, u32 vtx_cnt, u32 idx_cnt) {
    void* v_addr;
    void* i_addr;
    s32 err = 0;
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    memcpy(temp_vb, p_vb, vb_size);
    mpPrimBuffer->endWrite(true);
    v_addr = temp_vb;
    i_addr = nullptr;
    nPrim::DepthOrder dp;
    nPrim::Material mat(material);
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    mat.type = prim_type;
    err = mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), v_addr, i_addr, vtx_cnt, idx_cnt));
    return err;
}

s32 cPrim::draw2DPolyStripFT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 depth) {
    if (p_array[vnum - 1].col.a == 0) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    nPrim::Material mat(material);
    mat.tex_handle = mCurrentTexHandle;
    mat.type = nPrim::Material::TYPE_2D_POLYGON;
    if (order == nPrim::DEPTH_AUTO_CALC) {
        order = nPrim::calcDepthOrder2D(p_array[0].pos.z, mViewVec);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = nPrim::DEPTH_BACK < order ? nPrim::DEPTH_BACK : order;
    u32 vb_size = sizeof(nPrim::VertexFormat) * vnum;
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    u32 zz = 32768;
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[ui].pos = p_array[ui].pos;
        temp_vf[ui].color = p_array[vnum - 1].col.rgba;
        temp_vf[ui].u = static_cast<s32>(p_array[ui].tex_coord.u * 4096.0f);
        temp_vf[ui].v = static_cast<s32>(p_array[ui].tex_coord.v * 4096.0f);
        temp_vf[ui].zofs = zz;
        temp_vf[ui].intensity = 256;
    }
    mpPrimBuffer->endWrite(true);
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    return mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), temp_vb, nullptr, vnum, (vnum + 3) & ~1u));
}

s32 cPrim::draw2DStretchSpriteEx(const nPrim::FRect& dest, f32 z, const MtPoint& center_pos, const nPrim::Rect& rect, const MtColor& color, const nPrim::Material& material, u32 rot, s32 depth, u32 hdr_intensity) {
    extern const s32 elf_DEPTH_BACK __asm__("_ZN5nPrim10DEPTH_BACKE");
    extern const s32 elf_DEPTH_AUTO_CALC __asm__("_ZN5nPrim15DEPTH_AUTO_CALCE");
    if (static_cast<u32>(color) < 0x1000000) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    nPrim::Material mat = material;
    mat.tex_handle = mCurrentTexHandle;
    if (depth == elf_DEPTH_AUTO_CALC) {
        order = nPrim::calcDepthOrder2D(z, mViewVec);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = elf_DEPTH_BACK <= order ? elf_DEPTH_BACK : order;
    nPrim::VertexFormat vv[4];
    s32 w1 = -center_pos.x;
    s32 w2 = rect.w - center_pos.x;
    s32 h1 = -center_pos.y;
    s32 h2 = rect.h - center_pos.y;
    f32 sx = dest.fw / rect.w;
    f32 sy = dest.fh / rect.h;
    f32 w0 = center_pos.x * sx + dest.fx;
    f32 h0 = center_pos.y * sy + dest.fy;
    f32 cos_i = MtMath::mTfsin[(rot + 1024) & 4095];
    f32 sin_i = MtMath::mTfsin[rot & 4095];
    f32 w1c = w1 * sx * cos_i;
    f32 w1s = w1 * sx * sin_i;
    f32 h1c = h1 * sy * cos_i;
    f32 h1s = h1 * sy * sin_i;
    f32 w2c = w2 * sx * cos_i;
    f32 w2s = w2 * sx * sin_i;
    f32 h2c = h2 * sy * cos_i;
    f32 h2s = h2 * sy * sin_i;
    vv[0].pos = MtVector3(w0 + (w1c - h1s), h0 + (h1c + w1s), z);
    vv[1].pos = MtVector3(w0 + (w2c - h1s), h0 + (h1c + w2s), z);
    vv[2].pos = MtVector3(w0 + (w1c - h2s), h0 + (h2c + w1s), z);
    vv[3].pos = MtVector3(w0 + (w2c - h2s), h0 + (h2c + w2s), z);
    vv[0].color = vv[1].color = vv[2].color = vv[3].color = color;
    applyTexCoordAttr(vv, mat, rect);
    vv[0].zofs = vv[1].zofs = vv[2].zofs = vv[3].zofs = 0x8000;
    vv[0].intensity = vv[1].intensity = vv[2].intensity = vv[3].intensity = static_cast<s32>(static_cast<f32>(hdr_intensity));
    vv[0].spr_scale = vv[1].spr_scale = vv[2].spr_scale = vv[3].spr_scale = 256;
    vv[0].spr_rot = vv[1].spr_rot = vv[2].spr_rot = vv[3].spr_rot = 0;
    vv[0].spr_w = vv[1].spr_w = vv[2].spr_w = vv[3].spr_w = 0;
    vv[0].spr_h = vv[1].spr_h = vv[2].spr_h = vv[3].spr_h = 0;
    vv[0].spr_aspect_ratio = vv[1].spr_aspect_ratio = vv[2].spr_aspect_ratio = vv[3].spr_aspect_ratio = 16;
    mat.attribute |= nPrim::Material::ATTR_TEXELCOORD;
    return writeToBuffer(vv, sizeof(vv), mat, nPrim::Material::TYPE_2D_SPRITE, order, 4, 6);
}

s32 cPrim::draw2DPolyLineGT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Rect& rect, const nPrim::Material& material, s32 zofs, s32 depth) {
    s32 order = depth;
    nPrim::Material mat = material;
    mat.tex_handle = getCurrentTexHandle();
    mat.type = nPrim::Material::TYPE_2D_POLYLINE;
    if (order == ::nPrim::DEPTH_AUTO_CALC) {
        order = nPrim::calcDepthOrder2D(p_array[0].pos.z, mViewVec);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = ::nPrim::DEPTH_BACK <= order ? ::nPrim::DEPTH_BACK : order;
    void* v_addr;
    void* i_addr = nullptr;
    s32 err = nPrim::PRIM_ERR_NONE;
    u32 cv_num = vnum * 2;
    u32 vb_size = cv_num * sizeof(nPrim::VertexFormat);
    MtVector4 tc1, tc2, dv;
    applyTexCoordAttr(&tc1, &tc2, mat, rect);
    dv = (tc2 - tc1) * (1.0f / (vnum - 1));
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    v_addr = temp_vb;
    u32 zz = convertToZOffset(zofs);
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[0].pos = temp_vf[1].pos = p_array[ui].pos;
        temp_vf[0].color = temp_vf[1].color = p_array[ui].col;
        temp_vf[0].u = static_cast<s32>(tc1.x);
        temp_vf[0].v = static_cast<s32>(tc1.y);
        temp_vf[1].u = static_cast<s32>(tc1.z);
        temp_vf[1].v = static_cast<s32>(tc1.w);
        temp_vf[0].zofs = temp_vf[1].zofs = zz;
        temp_vf[0].polyline_w = convertToPolyLineW(-p_array[ui].scale);
        temp_vf[1].polyline_w = convertToPolyLineW(p_array[ui].scale);
        temp_vf[0].intensity = temp_vf[1].intensity = convertToUShort(p_array[ui].hdr_intensity);
        temp_vf[0].polyline_volume = temp_vf[1].polyline_volume = convertToVolumeBlend(0);
        MtVector3 tangent;
        if (ui == 0) {
            tangent = MtVector3(p_array[ui + 1].pos.x - p_array[ui].pos.x, p_array[ui + 1].pos.y - p_array[ui].pos.y, 0.0f);
        } else if (ui == vnum - 1) {
            tangent = MtVector3(p_array[ui].pos.x - p_array[ui - 1].pos.x, p_array[ui].pos.y - p_array[ui - 1].pos.y, 0.0f);
        } else {
            tangent = MtVector3(p_array[ui + 1].pos.x - p_array[ui - 1].pos.x, p_array[ui + 1].pos.y - p_array[ui - 1].pos.y, 0.0f);
        }
        tangent = tangent.normalize();
        temp_vf[0].polyline_tangent_x = temp_vf[1].polyline_tangent_x = convertToPolyLineTangent(tangent.x);
        temp_vf[0].polyline_tangent_y = temp_vf[1].polyline_tangent_y = convertToPolyLineTangent(tangent.y);
        temp_vf[0].polyline_tangent_z = temp_vf[1].polyline_tangent_z = 0;
        tc1 += dv;
        temp_vf += 2;
    }
    mpPrimBuffer->endWrite(true);
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    mat.enableAttribute(nPrim::Material::ATTR_TEXELCOORD);
    err = mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), v_addr, i_addr, cv_num, cv_num + 2));
    return err;
}

s32 cPrim::draw2DLineStripGT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 depth) {
    s32 order = depth;
    nPrim::Material mat(material);
    mat.tex_handle = mCurrentTexHandle;
    mat.type = nPrim::Material::TYPE_2D_LINE;
    if (order == ::nPrim::DEPTH_AUTO_CALC) {
        order = nPrim::calcDepthOrder2D(p_array[0].pos.z, mViewVec);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = ::nPrim::DEPTH_BACK < order ? ::nPrim::DEPTH_BACK : order;
    u32 vb_size = sizeof(nPrim::VertexFormat) * vnum;
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    u32 zz = 0x8000;
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[ui].pos = p_array[ui].pos;
        temp_vf[ui].color = p_array[ui].col.rgba;
        temp_vf[ui].zofs = zz;
        temp_vf[ui].intensity = static_cast<s32>(static_cast<f32>(p_array[ui].hdr_intensity));
        temp_vf[ui].u = static_cast<s32>(p_array[ui].tex_coord.u * 4096.0f);
        temp_vf[ui].v = static_cast<s32>(p_array[ui].tex_coord.v * 4096.0f);
    }
    mpPrimBuffer->endWrite(true);
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    u32 i_cnt = vnum + 2;
    return mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), temp_vb, nullptr, vnum, i_cnt));
}

s32 cPrim::draw2DLineStripG(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 depth) {
    s32 order = depth;
    nPrim::Material mat(material);
    mat.tex_handle = 0;
    mat.type = nPrim::Material::TYPE_2D_LINE;
    if (order == nPrim::DEPTH_AUTO_CALC) {
        order = nPrim::calcDepthOrder2D(p_array[0].pos.z, mViewVec);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = nPrim::DEPTH_BACK < order ? nPrim::DEPTH_BACK : order;
    u32 vb_size = sizeof(nPrim::VertexFormat) * vnum;
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    u32 zz = 0x8000;
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[ui].pos = p_array[ui].pos;
        temp_vf[ui].color = p_array[ui].col.rgba;
        temp_vf[ui].zofs = zz;
        temp_vf[ui].intensity = static_cast<s32>(static_cast<f32>(p_array[ui].hdr_intensity));
    }
    mpPrimBuffer->endWrite(true);
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    u32 i_cnt = vnum + 2;
    return mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), temp_vb, nullptr, vnum, i_cnt));
}

__attribute__((weak)) void cPrim::applyTexCoordAttr(nPrim::VertexFormat* vv, const nPrim::Material& mat, const nPrim::Rect& rect) const {
    nPrim::Rect trect = rect;
    s32 u1, u2, v1, v2;
    if (mat.transform & nPrim::Material::XFORM_HFLIP) {
        u1 = trect.x + trect.w - 1;
        u2 = trect.x - 1;
    } else {
        u1 = trect.x;
        u2 = trect.x + trect.w;
    }
    if (mat.transform & nPrim::Material::XFORM_VFLIP) {
        v1 = trect.y + trect.h - 1;
        v2 = trect.y - 1;
    } else {
        v1 = trect.y;
        v2 = trect.y + trect.h;
    }
    if (mat.transform & nPrim::Material::XFORM_LROTATE90) {
        vv[0].u = u2 - 1;
        vv[0].v = v1;
        vv[1].u = u2;
        vv[1].v = v2;
        vv[2].u = u1;
        vv[2].v = v1;
        vv[3].u = u1 + 1;
        vv[3].v = v2;
    } else {
        vv[0].u = u1;
        vv[0].v = v1;
        vv[1].u = u2;
        vv[1].v = v1;
        vv[2].u = u1;
        vv[2].v = v2;
        vv[3].u = u2;
        vv[3].v = v2;
    }
}

s32 cPrim::drawParticleEx(const MtVector3& pos, const MtPoint& center_pos, u32 volume, const nPrim::Rect& rect, const MtColor& color, u32 hdr_intensity, f32 scale, f32 aspect_ratio, const nPrim::Material& material, u32 rot, s32 zofs, s32 depth) {
    if (static_cast<u32>(color) < 0x1000000) {
        return nPrim::PRIM_ERR_NONE;
    }
    if (clipParticle(pos)) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    if (depth == ::nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    u32 type = nPrim::Material::TYPE_PARTICLE;
    order = ::nPrim::DEPTH_BACK <= order ? ::nPrim::DEPTH_BACK : order;
    nPrim::Material mat = material;
    mat.tex_handle = getCurrentTexHandle();
    nPrim::VertexFormat vv[4];
    vv[0].pos = vv[1].pos = vv[2].pos = vv[3].pos = pos;
    vv[0].color = vv[1].color = vv[2].color = vv[3].color = color;
    applyTexCoordAttr(vv, mat, rect);
    vv[0].zofs = vv[1].zofs = vv[2].zofs = vv[3].zofs = convertToZOffset(zofs);
    vv[0].intensity = vv[1].intensity = vv[2].intensity = vv[3].intensity = convertToUShort(hdr_intensity);
    vv[0].spr_scale = vv[1].spr_scale = vv[2].spr_scale = vv[3].spr_scale = convertToUShort(scale * 256.0f);
    vv[0].spr_rot = vv[1].spr_rot = vv[2].spr_rot = vv[3].spr_rot = convertToRotation(rot);
    vv[0].spr_volume = vv[1].spr_volume = vv[2].spr_volume = vv[3].spr_volume = convertToVolumeBlend(volume);
    s32 w1 = -center_pos.x;
    s32 w2 = rect.w - center_pos.x;
    s32 h1 = -center_pos.y;
    s32 h2 = rect.h - center_pos.y;
    s32 w1d4 = w1 >> 2;
    s32 w2d4 = w2 >> 2;
    s32 h1d4 = h1 >> 2;
    s32 h2d4 = h2 >> 2;
    vv[0].spr_w = convertToSprSize(w1d4);
    vv[0].spr_h = convertToSprSize(-h1d4);
    vv[1].spr_w = convertToSprSize(w2d4);
    vv[1].spr_h = convertToSprSize(-h1d4);
    vv[2].spr_w = convertToSprSize(w1d4);
    vv[2].spr_h = convertToSprSize(-h2d4);
    vv[3].spr_w = convertToSprSize(w2d4);
    vv[3].spr_h = convertToSprSize(-h2d4);
    vv[0].spr_aspect_ratio = vv[1].spr_aspect_ratio = vv[2].spr_aspect_ratio = vv[3].spr_aspect_ratio = convertToSprRatio(aspect_ratio);
    mat.enableAttribute(nPrim::Material::ATTR_TEXELCOORD);
    return writeToBuffer(vv, sizeof(vv), mat, type, order, 4, 6);
}

s32 cPrim::drawParticle(const MtVector3& pos, u32 volume, const nPrim::Rect& rect, const MtColor& color, u32 hdr_intensity, f32 scale, f32 aspect_ratio, const nPrim::Material& material, u32 rot, s32 zofs, s32 depth) {
    if (static_cast<u32>(color) < 0x1000000) {
        return nPrim::PRIM_ERR_NONE;
    }
    if (clipParticle(pos)) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    u32 type = nPrim::Material::TYPE_PARTICLE;
    if (depth == ::nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = ::nPrim::DEPTH_BACK <= order ? ::nPrim::DEPTH_BACK : order;
    nPrim::Material mat = material;
    mat.tex_handle = getCurrentTexHandle();
    nPrim::VertexFormat vv[4];
    vv[0].pos = vv[1].pos = vv[2].pos = vv[3].pos = pos;
    vv[0].color = vv[1].color = vv[2].color = vv[3].color = color;
    applyTexCoordAttr(vv, mat, rect);
    vv[0].zofs = vv[1].zofs = vv[2].zofs = vv[3].zofs = convertToZOffset(zofs);
    vv[0].intensity = vv[1].intensity = vv[2].intensity = vv[3].intensity = convertToUShort(hdr_intensity);
    vv[0].spr_scale = vv[1].spr_scale = vv[2].spr_scale = vv[3].spr_scale = convertToUShort(scale * 256.0f);
    vv[0].spr_rot = vv[1].spr_rot = vv[2].spr_rot = vv[3].spr_rot = convertToRotation(rot);
    vv[0].spr_volume = vv[1].spr_volume = vv[2].spr_volume = vv[3].spr_volume = convertToVolumeBlend(volume);
    s32 wd8 = rect.w >> 3;
    s32 hd8 = rect.h >> 3;
    vv[0].spr_w = convertToSprSize(-wd8);
    vv[0].spr_h = convertToSprSize(hd8);
    vv[1].spr_w = convertToSprSize(wd8);
    vv[1].spr_h = convertToSprSize(hd8);
    vv[2].spr_w = convertToSprSize(-wd8);
    vv[2].spr_h = convertToSprSize(-hd8);
    vv[3].spr_w = convertToSprSize(wd8);
    vv[3].spr_h = convertToSprSize(-hd8);
    vv[0].spr_aspect_ratio = vv[1].spr_aspect_ratio = vv[2].spr_aspect_ratio = vv[3].spr_aspect_ratio = convertToSprRatio(aspect_ratio);
    mat.enableAttribute(nPrim::Material::ATTR_TEXELCOORD);
    return writeToBuffer(vv, sizeof(vv), mat, type, order, 4, 6);
}

s32 cPrim::drawParticleExNT(const MtVector3& pos, const MtFloat2& center_pos, u32 volume, const nPrim::Rect& rect, const MtFloat2& size, const MtColor& color, u32 hdr_intensity, const nPrim::Material& material, u32 rot, s32 zofs, s32 depth) {
    if (static_cast<u32>(color) < 0x1000000) {
        return nPrim::PRIM_ERR_NONE;
    }
    if (clipParticle(pos)) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    if (depth == ::nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    u32 type = nPrim::Material::TYPE_PARTICLE;
    order = ::nPrim::DEPTH_BACK <= order ? ::nPrim::DEPTH_BACK : order;
    nPrim::Material mat = material;
    mat.tex_handle = getCurrentTexHandle();
    nPrim::VertexFormat vv[4];
    vv[0].pos = vv[1].pos = vv[2].pos = vv[3].pos = pos;
    vv[0].color = vv[1].color = vv[2].color = vv[3].color = color;
    applyTexCoordAttr(vv, mat, rect);
    vv[0].zofs = vv[1].zofs = vv[2].zofs = vv[3].zofs = convertToZOffset(zofs);
    vv[0].intensity = vv[1].intensity = vv[2].intensity = vv[3].intensity = convertToUShort(hdr_intensity);
    vv[0].nt_spr_rot = vv[1].nt_spr_rot = vv[2].nt_spr_rot = vv[3].nt_spr_rot = rot;
    vv[0].nt_spr_volume = vv[1].nt_spr_volume = vv[2].nt_spr_volume = vv[3].nt_spr_volume = convertToVolumeBlendNT(volume);
    s32 w1 = static_cast<s32>(-center_pos.x);
    s32 w2 = static_cast<s32>(size.x - center_pos.x);
    s32 h1 = static_cast<s32>(-center_pos.y);
    s32 h2 = static_cast<s32>(size.y - center_pos.y);
    vv[0].nt_spr_w = convertToNtSpr(w1);
    vv[0].nt_spr_h = convertToNtSpr(-h1);
    vv[1].nt_spr_w = convertToNtSpr(w2);
    vv[1].nt_spr_h = convertToNtSpr(-h1);
    vv[2].nt_spr_w = convertToNtSpr(w1);
    vv[2].nt_spr_h = convertToNtSpr(-h2);
    vv[3].nt_spr_w = convertToNtSpr(w2);
    vv[3].nt_spr_h = convertToNtSpr(-h2);
    mat.disableAttribute(nPrim::Material::ATTR_TEXELCOORD);
    return writeToBuffer(vv, sizeof(vv), mat, type, order, 4, 6);
}

s32 cPrim::drawParticleNT(const MtVector3& pos, u32 volume, const nPrim::Rect& rect, const MtFloat2& size, const MtColor& color, u32 hdr_intensity, const nPrim::Material& material, u32 rot, s32 zofs, s32 depth) {
    if (static_cast<u32>(color) < 0x1000000) {
        return nPrim::PRIM_ERR_NONE;
    }
    if (clipParticle(pos)) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    if (depth == ::nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    u32 type = nPrim::Material::TYPE_PARTICLE;
    order = ::nPrim::DEPTH_BACK <= order ? ::nPrim::DEPTH_BACK : order;
    nPrim::Material mat = material;
    mat.tex_handle = getCurrentTexHandle();
    nPrim::VertexFormat vv[4];
    vv[0].pos = vv[1].pos = vv[2].pos = vv[3].pos = pos;
    vv[0].color = vv[1].color = vv[2].color = vv[3].color = color;
    applyTexCoordAttr(vv, mat, rect);
    vv[0].zofs = vv[1].zofs = vv[2].zofs = vv[3].zofs = convertToZOffset(zofs);
    vv[0].intensity = vv[1].intensity = vv[2].intensity = vv[3].intensity = convertToUShort(hdr_intensity);
    vv[0].nt_spr_rot = vv[1].nt_spr_rot = vv[2].nt_spr_rot = vv[3].nt_spr_rot = rot;
    vv[0].nt_spr_volume = vv[1].nt_spr_volume = vv[2].nt_spr_volume = vv[3].nt_spr_volume = convertToVolumeBlendNT(volume);
    s32 wd8 = static_cast<s32>(size.x) >> 1;
    s32 hd8 = static_cast<s32>(size.y) >> 1;
    vv[0].nt_spr_w = convertToNtSpr(-wd8);
    vv[0].nt_spr_h = convertToNtSpr(hd8);
    vv[1].nt_spr_w = convertToNtSpr(wd8);
    vv[1].nt_spr_h = convertToNtSpr(hd8);
    vv[2].nt_spr_w = convertToNtSpr(-wd8);
    vv[2].nt_spr_h = convertToNtSpr(-hd8);
    vv[3].nt_spr_w = convertToNtSpr(wd8);
    vv[3].nt_spr_h = convertToNtSpr(-hd8);
    mat.disableAttribute(nPrim::Material::ATTR_TEXELCOORD);
    return writeToBuffer(vv, sizeof(vv), mat, type, order, 4, 6);
}

s32 cPrim::drawLensFlare(f32 x, f32 y, f32 z, const MtPoint& center_pos, const nPrim::Rect& rect, const MtColor& color, f32 scale, const nPrim::Material& material, u32 rot, s32 depth, u32 hdr_intensity, u32 occ) {
    extern const s32 elf_DEPTH_BACK __asm__("_ZN5nPrim10DEPTH_BACKE");
    extern const s32 elf_DEPTH_AUTO_CALC __asm__("_ZN5nPrim15DEPTH_AUTO_CALCE");
    if (static_cast<u32>(color) < 0x1000000) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    nPrim::Material mat = material;
    mat.tex_handle = mCurrentTexHandle;
    if (depth == elf_DEPTH_AUTO_CALC) {
        order = nPrim::calcDepthOrder2D(z, mViewVec);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = elf_DEPTH_BACK <= order ? elf_DEPTH_BACK : order;
    nPrim::VertexFormat vv[4];
    s32 w1 = -center_pos.x;
    s32 w2 = rect.w - center_pos.x;
    s32 h1 = -center_pos.y;
    s32 h2 = rect.h - center_pos.y;
    vv[0].pos = vv[1].pos = vv[2].pos = vv[3].pos = MtVector3(x, y, z);
    vv[0].color = vv[1].color = vv[2].color = vv[3].color = color;
    applyTexCoordAttr(vv, mat, rect);
    vv[0].zofs = vv[1].zofs = vv[2].zofs = vv[3].zofs = 0x8000;
    vv[0].intensity = vv[1].intensity = vv[2].intensity = vv[3].intensity = static_cast<s32>(static_cast<f32>(hdr_intensity));
    vv[0].spr_scale = vv[1].spr_scale = vv[2].spr_scale = vv[3].spr_scale = static_cast<s32>(scale * 256.0f);
    vv[0].spr_rot = vv[1].spr_rot = vv[2].spr_rot = vv[3].spr_rot = static_cast<s32>(static_cast<f32>(rot & 0xfff));
    vv[0].spr_volume = vv[1].spr_volume = vv[2].spr_volume = vv[3].spr_volume = static_cast<s32>(static_cast<f32>(static_cast<s32>(occ) - 128));
    s32 w1d4 = w1 >> 2;
    s32 w2d4 = w2 >> 2;
    s32 h1d4 = h1 >> 2;
    s32 h2d4 = h2 >> 2;
    vv[0].spr_w = static_cast<s32>(static_cast<f32>(w1d4));
    vv[0].spr_h = vv[1].spr_h = static_cast<s32>(static_cast<f32>(h1d4));
    vv[1].spr_w = static_cast<s32>(static_cast<f32>(w2d4));
    vv[1].spr_h = static_cast<s32>(static_cast<f32>(h1d4));
    vv[2].spr_w = static_cast<s32>(static_cast<f32>(w1d4));
    vv[2].spr_h = static_cast<s32>(static_cast<f32>(h2d4));
    vv[3].spr_w = static_cast<s32>(static_cast<f32>(w2d4));
    vv[3].spr_h = static_cast<s32>(static_cast<f32>(h2d4));
    vv[0].spr_aspect_ratio = vv[1].spr_aspect_ratio = vv[2].spr_aspect_ratio = vv[3].spr_aspect_ratio = 16;
    mat.attribute |= nPrim::Material::ATTR_TEXELCOORD | nPrim::Material::ATTR_LENS_FLARE;
    return writeToBuffer(vv, sizeof(vv), mat, nPrim::Material::TYPE_2D_SPRITE, order, 4, 6);
}

s32 cPrim::draw2DSpriteEx(f32 x, f32 y, f32 z, const MtPoint& center_pos, const nPrim::Rect& rect, const MtColor& color, f32 scale, const nPrim::Material& material, u32 rot, s32 depth, u32 hdr_intensity) {
    extern const s32 elf_DEPTH_BACK __asm__("_ZN5nPrim10DEPTH_BACKE");
    extern const s32 elf_DEPTH_AUTO_CALC __asm__("_ZN5nPrim15DEPTH_AUTO_CALCE");
    if (static_cast<u32>(color) < 0x1000000) {
        return nPrim::PRIM_ERR_NONE;
    }
    s32 order = depth;
    nPrim::Material mat = material;
    mat.tex_handle = mCurrentTexHandle;
    if (depth == elf_DEPTH_AUTO_CALC) {
        order = nPrim::calcDepthOrder2D(z, mViewVec);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = elf_DEPTH_BACK <= order ? elf_DEPTH_BACK : order;
    nPrim::VertexFormat vv[4];
    s32 w1 = -center_pos.x;
    s32 w2 = rect.w - center_pos.x;
    s32 h1 = -center_pos.y;
    s32 h2 = rect.h - center_pos.y;
    vv[0].pos = vv[1].pos = vv[2].pos = vv[3].pos = MtVector3(x, y, z);
    vv[0].color = vv[1].color = vv[2].color = vv[3].color = color;
    applyTexCoordAttr(vv, mat, rect);
    vv[0].zofs = vv[1].zofs = vv[2].zofs = vv[3].zofs = 0x8000;
    vv[0].intensity = vv[1].intensity = vv[2].intensity = vv[3].intensity = static_cast<s32>(static_cast<f32>(hdr_intensity));
    vv[0].spr_scale = vv[1].spr_scale = vv[2].spr_scale = vv[3].spr_scale = static_cast<s32>(scale * 256.0f);
    vv[0].spr_rot = vv[1].spr_rot = vv[2].spr_rot = vv[3].spr_rot = static_cast<s32>(static_cast<f32>(rot & 0xfff));
    s32 w1d4 = w1 >> 2;
    s32 w2d4 = w2 >> 2;
    s32 h1d4 = h1 >> 2;
    s32 h2d4 = h2 >> 2;
    vv[0].spr_w = static_cast<s32>(static_cast<f32>(w1d4));
    vv[0].spr_h = vv[1].spr_h = static_cast<s32>(static_cast<f32>(h1d4));
    vv[1].spr_w = static_cast<s32>(static_cast<f32>(w2d4));
    vv[1].spr_h = static_cast<s32>(static_cast<f32>(h1d4));
    vv[2].spr_w = static_cast<s32>(static_cast<f32>(w1d4));
    vv[2].spr_h = static_cast<s32>(static_cast<f32>(h2d4));
    vv[3].spr_w = static_cast<s32>(static_cast<f32>(w2d4));
    vv[3].spr_h = static_cast<s32>(static_cast<f32>(h2d4));
    vv[0].spr_aspect_ratio = vv[1].spr_aspect_ratio = vv[2].spr_aspect_ratio = vv[3].spr_aspect_ratio = 16;
    mat.attribute |= nPrim::Material::ATTR_TEXELCOORD;
    return writeToBuffer(vv, sizeof(vv), mat, nPrim::Material::TYPE_2D_SPRITE, order, 4, 6);
}

s32 cPrim::drawLineStripG(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume) {
    s32 order = depth;
    nPrim::Material mat(material);
    mat.tex_handle = 0;
    mat.type = nPrim::Material::TYPE_LINE;
    if (order == ::nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(p_array[0].pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = ::nPrim::DEPTH_BACK < order ? ::nPrim::DEPTH_BACK : order;
    u32 vb_size = sizeof(nPrim::VertexFormat) * vnum;
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    u32 zz = static_cast<s32>(static_cast<f32>(zofs + 0x8000));
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[ui].pos = p_array[ui].pos;
        temp_vf[ui].color = p_array[ui].col.rgba;
        temp_vf[ui].zofs = zz;
        temp_vf[ui].intensity = static_cast<s32>(static_cast<f32>(p_array[ui].hdr_intensity));
        temp_vf[ui].poly_volume = static_cast<s32>(static_cast<f32>(static_cast<s32>(volume - 128)));
    }
    mpPrimBuffer->endWrite(true);
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    u32 i_cnt = vnum + 2;
    return mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), temp_vb, nullptr, vnum, i_cnt));
}

s32 cPrim::drawPolyStripGT(const nPrim::Vertex* p_array, const u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume, bool norm_tg) {
    s32 order = depth;
    nPrim::Material mat(material);
    mat.tex_handle = mCurrentTexHandle;
    mat.type = nPrim::Material::TYPE_POLYGON;
    if (order == ::nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(p_array[0].pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = ::nPrim::DEPTH_BACK < order ? ::nPrim::DEPTH_BACK : order;
    u32 vb_size = sizeof(nPrim::VertexFormat) * vnum;
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    u32 zz = static_cast<s32>(static_cast<f32>(zofs + 0x8000));
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[ui].pos = p_array[ui].pos;
        temp_vf[ui].color = p_array[ui].col.rgba;
        temp_vf[ui].u = static_cast<s32>(p_array[ui].tex_coord.u * 4096.0f);
        temp_vf[ui].v = static_cast<s32>(p_array[ui].tex_coord.v * 4096.0f);
        temp_vf[ui].zofs = zz;
        temp_vf[ui].intensity = static_cast<s32>(static_cast<f32>(p_array[ui].hdr_intensity));
        if (norm_tg) {
            temp_vf[ui].poly_normal_x = static_cast<s32>(p_array[ui].normal.x * 127.5f);
            temp_vf[ui].poly_normal_y = static_cast<s32>(p_array[ui].normal.y * 127.5f);
            temp_vf[ui].poly_normal_z = static_cast<s32>(p_array[ui].normal.z * 127.5f);
            temp_vf[ui].poly_tangent_x = static_cast<s32>(p_array[ui].tangent.x * 127.5f);
            temp_vf[ui].poly_tangent_y = static_cast<s32>(p_array[ui].tangent.y * 127.5f);
            temp_vf[ui].poly_tangent_z = static_cast<s32>(p_array[ui].tangent.z * 127.5f);
            temp_vf[ui].poly_binormal = static_cast<s32>(static_cast<f32>(p_array[ui].binormal));
        }
        temp_vf[ui].poly_volume = static_cast<s32>(static_cast<f32>(static_cast<s32>(volume - 128)));
    }
    mpPrimBuffer->endWrite(true);
    u32 inum = (vnum + 3) & ~1u;
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    return mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), temp_vb, nullptr, vnum, inum));
}

s32 cPrim::drawPolyLineGT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Rect& rect, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume) {
    s32 order = depth;
    nPrim::Material mat = material;
    mat.tex_handle = getCurrentTexHandle();
    mat.type = nPrim::Material::TYPE_POLYLINE;
    if (order == ::nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(p_array[0].pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = ::nPrim::DEPTH_BACK <= order ? ::nPrim::DEPTH_BACK : order;
    void* v_addr;
    void* i_addr = nullptr;
    s32 err = nPrim::PRIM_ERR_NONE;
    u32 cv_num = vnum * 2;
    u32 vb_size = cv_num * sizeof(nPrim::VertexFormat);
    MtVector4 tc1, tc2, dv;
    applyTexCoordAttr(&tc1, &tc2, mat, rect);
    dv = (tc2 - tc1) * (1.0f / (vnum - 1));
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    v_addr = temp_vb;
    u32 zz = convertToZOffset(zofs);
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[0].pos = temp_vf[1].pos = p_array[ui].pos;
        temp_vf[0].color = temp_vf[1].color = p_array[ui].col;
        temp_vf[0].u = static_cast<s32>(tc1.x);
        temp_vf[0].v = static_cast<s32>(tc1.y);
        temp_vf[1].u = static_cast<s32>(tc1.z);
        temp_vf[1].v = static_cast<s32>(tc1.w);
        temp_vf[0].zofs = temp_vf[1].zofs = zz;
        temp_vf[0].polyline_w = convertToPolyLineW(-p_array[ui].scale);
        temp_vf[1].polyline_w = convertToPolyLineW(p_array[ui].scale);
        temp_vf[0].intensity = temp_vf[1].intensity = convertToUShort(p_array[ui].hdr_intensity);
        temp_vf[0].polyline_volume = temp_vf[1].polyline_volume = convertToVolumeBlend(volume);
        MtVector3 tangent;
        if (ui == 0) {
            tangent = MtVector3(p_array[ui + 1].pos) - MtVector3(p_array[ui].pos);
        } else if (ui == vnum - 1) {
            tangent = MtVector3(p_array[ui].pos) - MtVector3(p_array[ui - 1].pos);
        } else {
            MtVector3 v1 = MtVector3(p_array[ui + 1].pos) - MtVector3(p_array[ui].pos);
            MtVector3 v2 = MtVector3(p_array[ui].pos) - MtVector3(p_array[ui - 1].pos);
            tangent = v1 + v2;
        }
        tangent = tangent.normalize();
        temp_vf[0].polyline_tangent_x = temp_vf[1].polyline_tangent_x = convertToPolyLineTangent(tangent.x);
        temp_vf[0].polyline_tangent_y = temp_vf[1].polyline_tangent_y = convertToPolyLineTangent(tangent.y);
        temp_vf[0].polyline_tangent_z = temp_vf[1].polyline_tangent_z = convertToPolyLineTangent(tangent.z);
        tc1 += dv;
        temp_vf += 2;
    }
    mpPrimBuffer->endWrite(true);
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    mat.enableAttribute(nPrim::Material::ATTR_TEXELCOORD);
    err = mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), v_addr, i_addr, cv_num, cv_num + 2));
    return err;
}

s32 cPrim::drawPolyLineGT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume, f32 texofs) {
    s32 order = depth;
    nPrim::Material mat = material;
    mat.tex_handle = getCurrentTexHandle();
    mat.type = nPrim::Material::TYPE_POLYLINE;
    if (order == ::nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(p_array[0].pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = ::nPrim::DEPTH_BACK <= order ? ::nPrim::DEPTH_BACK : order;
    void* v_addr;
    void* i_addr = nullptr;
    s32 err = nPrim::PRIM_ERR_NONE;
    u32 cv_num = vnum * 2;
    u32 vb_size = cv_num * sizeof(nPrim::VertexFormat);
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    v_addr = temp_vb;
    u32 zz = convertToZOffset(zofs);
    applyNormPolylineTexCoord(temp_vf, mat, p_array, vnum, texofs);
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[0].pos = temp_vf[1].pos = p_array[ui].pos;
        temp_vf[0].color = temp_vf[1].color = p_array[ui].col;
        temp_vf[0].zofs = temp_vf[1].zofs = zz;
        temp_vf[0].polyline_w = convertToPolyLineW(-p_array[ui].scale);
        temp_vf[1].polyline_w = convertToPolyLineW(p_array[ui].scale);
        temp_vf[0].intensity = temp_vf[1].intensity = convertToUShort(p_array[ui].hdr_intensity);
        temp_vf[0].polyline_volume = temp_vf[1].polyline_volume = convertToVolumeBlend(volume);
        MtVector3 tangent;
        if (ui == 0) {
            tangent = MtVector3(p_array[ui + 1].pos) - MtVector3(p_array[ui].pos);
        } else if (ui == vnum - 1) {
            tangent = MtVector3(p_array[ui].pos) - MtVector3(p_array[ui - 1].pos);
        } else {
            MtVector3 v1 = MtVector3(p_array[ui + 1].pos) - MtVector3(p_array[ui].pos);
            MtVector3 v2 = MtVector3(p_array[ui].pos) - MtVector3(p_array[ui - 1].pos);
            tangent = v1 + v2;
        }
        tangent = tangent.normalize();
        temp_vf[0].polyline_tangent_x = temp_vf[1].polyline_tangent_x = convertToPolyLineTangent(tangent.x);
        temp_vf[0].polyline_tangent_y = temp_vf[1].polyline_tangent_y = convertToPolyLineTangent(tangent.y);
        temp_vf[0].polyline_tangent_z = temp_vf[1].polyline_tangent_z = convertToPolyLineTangent(tangent.z);
        temp_vf += 2;
    }
    mpPrimBuffer->endWrite(true);
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    mat.disableAttribute(nPrim::Material::ATTR_TEXELCOORD);
    err = mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), v_addr, i_addr, cv_num, cv_num + 2));
    return err;
}

__attribute__((weak)) void cPrim::applyNormPolylineTexCoord(nPrim::VertexFormat* vtx, const nPrim::Material& mat, const nPrim::Vertex* i_vtx, u32 num, f32 texofs) const {
    nPrim::VertexFormat* p_vtx = vtx;
    s32 vofs = static_cast<s32>(texofs * 256.0f) + 32769;
    for (u32 ui = 0; ui < num; ui++) {
        if (mat.transform & nPrim::Material::XFORM_HFLIP) {
            s32 vv = static_cast<s32>(i_vtx[ui].tex_coord.v * 256.0f) - 32767;
            p_vtx[0].v = vofs;
            p_vtx[1].v = vv;
        } else {
            s32 vv = static_cast<s32>(i_vtx[ui].tex_coord.v * 256.0f) - 32767;
            p_vtx[0].v = vv;
            p_vtx[1].v = vofs;
        }
        if (mat.transform & nPrim::Material::XFORM_VFLIP) {
            s32 uu = static_cast<s32>(i_vtx[num - ui - 1].tex_coord.u * 256.0f) + 32769;
            p_vtx[0].u = uu;
            p_vtx[1].u = uu;
        } else {
            s32 uu = static_cast<s32>(i_vtx[ui].tex_coord.u * 256.0f) + 32769;
            p_vtx[0].u = uu;
            p_vtx[1].u = uu;
        }
        if (mat.transform & nPrim::Material::XFORM_LROTATE90) {
            s32 temp_u = p_vtx[0].u;
            s32 temp_v = p_vtx[0].v;
            p_vtx[0].u = p_vtx[1].v;
            p_vtx[0].v = p_vtx[1].u;
            p_vtx[1].u = temp_v;
            p_vtx[1].v = temp_u;
        }
        p_vtx += 2;
    }
}

s32 cPrim::drawPolyStripG(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume) {
    s32 order = depth;
    nPrim::Material mat(material);
    mat.tex_handle = 0;
    mat.type = nPrim::Material::TYPE_POLYGON;
    if (order == ::nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(p_array[0].pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = ::nPrim::DEPTH_BACK < order ? ::nPrim::DEPTH_BACK : order;
    u32 vb_size = sizeof(nPrim::VertexFormat) * vnum;
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    u32 zz = static_cast<s32>(static_cast<f32>(zofs + 0x8000));
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[ui].pos = p_array[ui].pos;
        temp_vf[ui].color = p_array[ui].col.rgba;
        temp_vf[ui].zofs = zz;
        temp_vf[ui].intensity = static_cast<s32>(static_cast<f32>(p_array[ui].hdr_intensity));
        temp_vf[ui].poly_volume = static_cast<s32>(static_cast<f32>(static_cast<s32>(volume - 128)));
    }
    mpPrimBuffer->endWrite(true);
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    return mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), temp_vb, nullptr, vnum, (vnum + 3) & ~1u));
}

s32 cPrim::drawLineStripGT(const nPrim::Vertex* p_array, u32 vnum, const nPrim::Material& material, s32 zofs, s32 depth, u32 volume) {
    s32 order = depth;
    nPrim::Material mat(material);
    mat.tex_handle = mCurrentTexHandle;
    mat.type = nPrim::Material::TYPE_LINE;
    if (order == ::nPrim::DEPTH_AUTO_CALC) {
        order = calcDepthOrder(p_array[0].pos);
    }
    if (order < 0) {
        return nPrim::PRIM_DRAW_ERR_DEPTH;
    }
    order = ::nPrim::DEPTH_BACK < order ? ::nPrim::DEPTH_BACK : order;
    u32 vb_size = sizeof(nPrim::VertexFormat) * vnum;
    void* temp_vb = mpPrimBuffer->beginWrite(vb_size);
    if (temp_vb == nullptr) {
        return nPrim::PRIM_ERR_VB_MAX;
    }
    nPrim::VertexFormat* temp_vf = static_cast<nPrim::VertexFormat*>(temp_vb);
    u32 zz = static_cast<s32>(static_cast<f32>(zofs + 0x8000));
    for (u32 ui = 0; ui < vnum; ui++) {
        temp_vf[ui].pos = p_array[ui].pos;
        temp_vf[ui].color = p_array[ui].col.rgba;
        temp_vf[ui].zofs = zz;
        temp_vf[ui].intensity = static_cast<s32>(static_cast<f32>(p_array[ui].hdr_intensity));
        temp_vf[ui].poly_volume = static_cast<s32>(static_cast<f32>(static_cast<s32>(volume - 128)));
        temp_vf[ui].u = static_cast<s32>(p_array[ui].tex_coord.u * 4096.0f);
        temp_vf[ui].v = static_cast<s32>(p_array[ui].tex_coord.v * 4096.0f);
    }
    mpPrimBuffer->endWrite(true);
    nPrim::DepthOrder dp;
    dp.depth = order;
    dp.disp_lv = mDispLevel;
    dp.subpri = mSubPriority;
    u32 i_cnt = vnum + 2;
    return mpPrimTagList->addTag(cPrimTagList::PrimTag(mat, dp, mpPrimBuffer, getMetaData(mat), temp_vb, nullptr, vnum, i_cnt));
}

inline void cPrim::initPrim() {
    mpPrimBuffer = new (16u) cPrimBuffer();
    mpPrimTagList = new (16u) cPrimTagList();
    clear();
}

