// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <algorithm>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "cInstancing.h"
#include "../MT/MtCRC.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "nDrawConstantTable.h"
#include "nDrawMaterial.h"
#include "nDrawResource.h"
#include "rModel.h"
#include "rTexture.h"
#include "rVertices.h"
#include "sCamera.h"
#include "sGrass.h"
#include "sMain.h"
#include "sRender.h"
#include "sScene.h"
#include "uBaseModel.h"
#include "uCoord.h"
#include "../DD_ONLINE/prog/uOmSwingModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

s32 cInstancingCulling::mListCount;

MtAllocator* cInstancingCulling::mpAllocator;

MtObject* cInstancingCulling::MyDTI::newInstance() const {
    return nullptr;
}

cInstancingCulling::~cInstancingCulling() {
    if (mpBillboardTexture == nullptr) {
        return;
    }
    mpBillboardTexture->release();
    mpBillboardTexture = nullptr;
}

void cInstancingCulling::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mUseBillboard", &mUseBillboard, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVSwitchEnable", &mUVSwitchEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBillboardSize", &mBillboardSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLodBillboardDistance", &mLodBillboardDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBillboardPattern", &mBillboardPattern, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpBillboardTexture", "resource", static_cast<void*>(&mpBillboardTexture), 0u, 0u);
}

MtUI* cInstancingCulling::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cInstancingCulling::updateLODParam(rModel::MODEL_INFO* pmi) {
    mLODDistance[0] = 0.0f;
    mLODDistance[1] = static_cast<float>(pmi->middist);
    mLODDistance[2] = static_cast<float>(pmi->lowdist);
    mLODDistance[3] = mLodBillboardDistance + static_cast<float>(pmi->lowdist);
}

void cInstancingCulling::beginRecord(cDraw* pdraw) {
    mRecord[pdraw->mJobThreadIndex].vb_buf = nullptr;
}

void cInstancingCulling::endRecord(cDraw* pdraw) {
    if (mRecord[pdraw->getJobThreadIndex()].vb_buf == nullptr) {
        // workaround
        VisibleList* p_list = &mList[pdraw->getConstantBuffer(577)->getScalarI(0)];
        __builtin_memcpy(&mRecord[pdraw->getJobThreadIndex()], p_list, sizeof(VisibleList));
    }
}

__attribute__((weak)) bool cInstancingCulling::begin(cDraw* pdraw, uBaseModel::LOD_TYPE lod, bool use_record) {
    DDON_STUB("cInstancingCulling::begin")
    return {};
}

__attribute__((weak)) bool cInstancingCulling::culling(cDraw* pdraw, cInstancingCulling::VisibleList* p_list, uBaseModel::LOD_TYPE lod) {
    DDON_STUB("cInstancingCulling::culling")
    return {};
}

__attribute__((weak)) void cInstancingCulling::end(cDraw* pdraw) {
    DDON_STUB("cInstancingCulling::end")
    /* stub */
}

s32 cInstancingCulling::compare(const void* p_src1, const void* p_src2) {
    if ((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(p_src2) + 0)) >= (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(p_src1) + 0))) {
        return -1;
    } else {
        return 1;
    }
}

__attribute__((weak)) void cInstancingCulling::drawInstance(cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp, const nDraw::Material* p_material) {
    DDON_STUB("cInstancingCulling::drawInstance")
    /* stub */
}

void cInstancingCulling::drawBillboard(cDraw* pdraw) {
    const u32 DISABLE_MODE = nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW0_CAST | nDraw::MODE_MOTIONBLUR | nDraw::MODE_SHADOW1_RECV | nDraw::MODE_SHADOW1_CAST | nDraw::MODE_OUTLINE;
    if ((pdraw->getDrawMode() & DISABLE_MODE) != 0 || !mUseBillboard) {
        return;
    }
    
    u32 index = pdraw->getConstantBuffer(577)->getScalarI(0);
    const VisibleList& list = mList[index];
    if (list.vb_buf == nullptr) {
        return;
    }
    const LOD& lod = list.lod[3][SOLID];
    const u32 instance_offset = lod.offset;
    const u32 instance_count = lod.count;
    if (instance_count == 0) {
        return;
    }
    
    f32 width = mBillboardSize.x * 0.5f;
    f32 height = mBillboardSize.y;
    MtVector4 BB[4];
    MtVector3 BD;
    
    MtVector3 ray = pdraw->getCameraDir();
    f32 pitch = asinf(ray.normalizeFast().y);
    pitch = std::max(std::min(-pitch, 1.2f), -1.2f);
    MtMatrix rot;
    rot.setRotateX(pitch);
    rot *= pdraw->getViewInverseMat();
    
    if (pdraw->isClockwise()) {
        BB[0] = MtVector4(-width, 0.0f, 0.0f, 0.0f).transformNormal(rot);
        BB[1] = MtVector4(width, 0.0f, 0.0f, 0.0f).transformNormal(rot);
        BB[2] = MtVector4(-width, height, 0.0f, 0.0f).transformNormal(rot);
        BB[3] = MtVector4(width, height, 0.0f, 0.0f).transformNormal(rot);
    } else {
        BB[0] = MtVector4(width, 0.0f, 0.0f, 0.0f).transformNormal(rot);
        BB[1] = MtVector4(-width, 0.0f, 0.0f, 0.0f).transformNormal(rot);
        BB[2] = MtVector4(width, height, 0.0f, 0.0f).transformNormal(rot);
        BB[3] = MtVector4(-width, height, 0.0f, 0.0f).transformNormal(rot);
    }
    BB[0].w = 1.0f;
    BB[1].w = 1.0f;
    BB[2].w = 1.0f;
    BB[3].w = 1.0f;
    BD = MtVector3(BB[0] - BB[1]).normalize();
    
    nDraw::ConstantTable* pctGrass = pdraw->beginConstantBuffer(0x2f8u, true);
    if (pctGrass != nullptr) {
        pctGrass->setVectorArrayF(0x4c00u, BB[0], 4);
        pctGrass->setVectorF(0x800u, BD);
        pdraw->endConstantBuffer(0x2f8u);
    }
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x2f5u, true);
    if (pctGrass != nullptr) {
        pct->setScalarF(0x9000u, static_cast<f32>(mBillboardPattern));
        pct->setScalarF(0xa000u, 1.0f / static_cast<f32>(mBillboardPattern));
        pct->setScalarF(0xb000u, 0.5f / static_cast<f32>(mBillboardPattern) + 0.5f);
        pdraw->endConstantBuffer(0x2f5u);
    }
    
    pdraw->setDrawPass(nDraw::PASS_ALPHA_MASK, false);
    pdraw->setDrawPriority(10000);
    pdraw->setDepthStencilState(0x1b9u, 0);
    pdraw->setRasterizerState(0x1d1u);
    pdraw->setBlendState(0x185u, MtColor::White);
    pdraw->setAlphaTest(true, nDraw::CMP_GREATER_EQUAL, 128, true);
    pdraw->setTexture(0x29f233cbu, (mpBillboardTexture != nullptr) ? mpBillboardTexture->getHandle() : nullptr);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLELIST);
    pdraw->setInputLayout(0x8771a00fu, 3);
    pdraw->setInputLayout(0xb6d3f05fu, 0);
    sGrass::getInstance()->setIndexBuffer(pdraw);
    sGrass::getInstance()->set4VertexBuffer(pdraw);
    pdraw->setVertexBuffer(3, list.vb_buf, 64, list.vb_offset);
    pdraw->setTechnique(0xc5357b41u, 2, 0u);
    
    const MtSphere IDENTITY(MtVector3::Max, 1.1920929e-07f);
    sScene::getInstance()->setFogState(pdraw, 1);
    sScene::getInstance()->setLightState(pdraw, 0, 0, IDENTITY);
    sScene::getInstance()->setAmbientState(pdraw, 0, 0, IDENTITY);
    
    pdraw->setFunction(0x985u, 0xd9d44986u);
    pdraw->setFunction(0x988u, 0x5e2df989u);
    pdraw->setFunction(0x98bu, 0x3679698cu);
    pdraw->setFunction(0x98eu, 0x8151698fu);
    pdraw->setFunction(0x9a3u, 0x9a3u);
    pdraw->setFunction(0x9adu, 0x708419aeu);
    pdraw->setFunction(0x55cu, 0x55cu);
    pdraw->setFunction(0x9a9u, 0x39d249aeu);
    pdraw->setFunction(0x9a4u, 0x9a4u);
    if (mUVSwitchEnable) {
        pdraw->setFunction(0x997u, 0x997u);
    } else {
        pdraw->setFunction(0x997u, 0xc024f996u);
    }
    
    pdraw->beginDraw();
    pdraw->drawIndexedInstanced(6, instance_count, 0, 0, instance_offset);
    pdraw->endDraw();
    pdraw->setFunction(0x997u, 0x997u);
}

MtObject* cInstancingDirect::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* cInstancingDynamic::MyDTI::newInstance() const {
    return nullptr;
}

cInstancingDynamic::~cInstancingDynamic() {
    if (mpClusterRoot != nullptr) {
        delete mpClusterRoot;
        mpClusterRoot = nullptr;
    }
}

void cInstancingDynamic::release() {
    if (mpClusterRoot != nullptr) {
        delete mpClusterRoot;
        mpClusterRoot = nullptr;
    }
}

void cInstancingDynamic::createProperty(MtPropertyList& s) {
    this->cInstancingCulling::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mUseLodFade", &mUseLodFade, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseFastCulling", &mUseFastCulling, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPartsLevel", &mPartsLevel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mClusterSize", &mClusterSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDebug", &mDebug, 0u, 0u);
}

bool cInstancingDynamic::setupInstancing(const MtOBB& obb, const MtMatrix& world_matrix, const MtMatrix& quant_matrix) {
    if (getInstanceNum() == 0) {
        return false;
    }
    u32 crc = MtCRC::getHashBlock32(reinterpret_cast<const u32*>(&world_matrix), sizeof(MtMatrix), 0xFFFFFFFFu);
    crc = MtCRC::getHashBlock32(reinterpret_cast<const u32*>(&obb), sizeof(MtOBB), crc);
    if (crc == mCRC) {
        return false;
    }
    mReferenceOBB = obb;
    mReferenceWorldMatrix = world_matrix;
    mCRC = crc;
    updateAABB();
    return true;
}

void cInstancingDynamic::updateAABB() {
    const MtMatrix& world_matrix = mReferenceWorldMatrix;
    const MtOBB& obb = mReferenceOBB;
    Cluster* p_cluster = mpClusterRoot;
    while (p_cluster != nullptr) {
        MtAABB cluster_aabb = MtAABB::Empty;
        for (u32 i = 0; i < p_cluster->mInstanceNum; i++) {
            MtAABB aabb;
            MtMatrix mat = getInstanceMatrix(p_cluster->mpInstances[i].index);
            MtMatrix world_mat = mat * world_matrix;
            obb.transform(world_mat).getBoundingAABB(aabb);
            p_cluster->mpInstances[i].aabb = aabb;
            cluster_aabb.inflate(aabb);
        }
        p_cluster->mAABB = cluster_aabb;
        p_cluster = p_cluster->mpNext;
    }
}

void cInstancingDynamic::setVisible(u32 index, bool enable) {
    Cluster* p_cluster = mpClusterRoot;
    while (p_cluster != nullptr) {
        Cluster* p_next = p_cluster->mpNext;
        __builtin_prefetch(p_next, 0, 3);
        for (u32 t0 = 0; t0 < p_cluster->mInstanceNum; t0++) {
            if (p_cluster->mpInstances[t0].index == index) {
                p_cluster->mpInstances[t0].visiblity = enable;
                return;
            }
        }
        p_cluster = p_next;
    }
}

void cInstancingDynamic::entryInstance(u32 index, bool fadein) {
    const MtMatrix& world_matrix = mReferenceWorldMatrix;
    const MtOBB& obb = mReferenceOBB;
    MtMatrix mat = getInstanceMatrix(index);
    MtVector3 pos = mat.m[3];
    MtAABB aabb;
    obb.transform(mat * world_matrix).getBoundingAABB(aabb);
    cInstancingDynamic::Cluster* p_cluster = mpClusterRoot;
    while (p_cluster != nullptr) {
        cInstancingDynamic::Cluster* p_next = p_cluster->getNext();
        __builtin_prefetch(p_next, 0, 3);
        if (p_cluster->intersect(pos)) {
            p_cluster->add(index, aabb, fadein);
            return;
        }
        p_cluster = p_next;
    }
    cInstancingDynamic::Cluster* tmp = new cInstancingDynamic::Cluster();
    tmp->setArea(pos, mClusterSize);
    tmp->add(index, aabb, fadein);
    tmp->setNext(mpClusterRoot);
    mpClusterRoot = tmp;
}

void cInstancingDynamic::Cluster::add(u32 index, const MtAABB& aabb, bool fadein) {
    if (mInstanceNum >= mInstanceReserve) {
        mInstanceReserve = mInstanceReserve * 2 + 1;
        resize(mInstanceReserve);
    }
    Instance* p_instance = &mpInstances[mInstanceNum];
    p_instance->aabb = aabb;
    p_instance->index = index;
    p_instance->visiblity = 1u;
    p_instance->initialized = 0u;
    p_instance->fade_limit = fadein ? 0u : cInstancingCulling::FADE_LEVEL;
    mAABB.inflate(aabb);
    mInstanceNum++;
}

void cInstancingDynamic::exitInstance(u32 index) {
    MtMatrix mat = getInstanceMatrix(index);
    MtVector3 pos;
    pos = mat.m[3];
    Cluster* p_cluster = mpClusterRoot;
    Cluster* p_prev = p_cluster;
    while (p_cluster != nullptr) {
        Cluster* p_next = p_cluster->getNext();
        __builtin_prefetch(p_next, 0, 3);
        if (p_cluster->del(index)) {
            if (p_cluster->getInstanceNum() == 0) {
                if (p_cluster == mpClusterRoot) {
                    mpClusterRoot = p_next;
                } else {
                    p_prev->setNext(p_next);
                }
                p_cluster->setNext(nullptr);
                delete p_cluster;
                return;
            }
        }
        p_prev = p_cluster;
        p_cluster = p_next;
    }
    mCRC = 0;
}

bool cInstancingDynamic::Cluster::del(u32 index) {
    for (u32 i = 0; i < mInstanceNum; ++i) {
        if (mpInstances[i].index == index) {
            --mInstanceNum;
            for (; i < mInstanceNum; ++i) {
                mpInstances[i] = mpInstances[i + 1];
            }
            return true;
        }
    }
    return false;
}

void cInstancingDynamic::exitInstaceFilter(u32 filter, u32 mask) {
    Cluster* p_cluster = mpClusterRoot;
    Cluster* p_prev = p_cluster;
    while (p_cluster != nullptr) {
        Cluster* p_next = p_cluster->getNext();
        __builtin_prefetch(p_next, 0, 3);
        if (p_cluster->delFilter(filter, mask) && p_cluster->getInstanceNum() == 0) {
            if (p_cluster == mpClusterRoot) {
                mpClusterRoot = p_cluster->getNext();
            } else {
                p_prev->setNext(p_cluster->getNext());
            }
            p_cluster->setNext(nullptr);
            delete p_cluster;
        } else {
            p_prev = p_cluster;
        }
        p_cluster = p_next;
    }
}

bool cInstancingDynamic::Cluster::delFilter(u32 filter, u32 mask) {
    s32 delete_begin = -1;
    u32 temp = mInstanceNum;
    for (u32 i = 0; i < mInstanceNum; ++i) {
        if (((mpInstances[i].index ^ filter) & mask) == 0) {
            if (delete_begin == -1) {
                delete_begin = i;
            }
        } else if (delete_begin != -1) {
            u32 delete_num = i - delete_begin;
            mInstanceNum -= delete_num;
            for (u32 replace = delete_begin; replace < mInstanceNum; ++replace) {
                mpInstances[replace] = mpInstances[replace + delete_num];
            }
            delete_begin = -1;
            i = delete_begin;
        }
    }
    if (delete_begin != -1) {
        u32 delete_num = mInstanceNum - delete_begin;
        mInstanceNum -= delete_num;
        for (u32 replace = delete_begin; replace < mInstanceNum; ++replace) {
            mpInstances[replace] = mpInstances[replace + delete_num];
        }
    }
    return temp != mInstanceNum;
}

__attribute__((weak)) void cInstancingDynamic::culling(cDraw* pdraw, u32& list_num, cInstancingCulling::VisibleList* p_list, uBaseModel::LOD_TYPE lod, cInstancingCulling::InstanceInfo* p_instance) {
    DDON_STUB("cInstancingDynamic::culling")
    /* stub */
}

u32 cInstancingDynamic::getInstancingSize(cDraw* pdraw) {
    const bool fade_enable = mUseLodFade && ((reinterpret_cast<const cDraw::CONTEXT*>(reinterpret_cast<const char*>(pdraw) + 0x108)->drawmode & 1u) != 0);
    return getInstanceNum() * (fade_enable ? 12u : 4u);
}

MtVector4 cInstancingDynamic::getInstanceColor(u32 index, f32 fade) {
    return MtVector4(0.0f, 0.0f, 0.0f, fade);
}

cInstancingDynamic::Cluster::~Cluster() {
    if (mpInstances != nullptr) {
        delete[] mpInstances;
        mpInstances = nullptr;
    }
    if (mpNext != nullptr) {
        delete mpNext;
        mpNext = nullptr;
    }
}

MtObject* cInstancingFromNulls::MyDTI::newInstance() const {
    return new (16u) cInstancingFromNulls;
}

void cInstancingFromNulls::release() {
    if (mpNulls != nullptr) {
        mpNulls->release();
        mpNulls = nullptr;
    }
    if (mpInstanceMatrices3x4 != nullptr) {
        delete mpInstanceMatrices3x4;
        mpInstanceMatrices3x4 = nullptr;
    }
    if (mpClusterRoot != nullptr) {
        delete mpClusterRoot;
        mpClusterRoot = nullptr;
    }
}

void cInstancingFromNulls::createProperty(MtPropertyList& s) {
    this->cInstancingDynamic::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpNulls", "resource", reinterpret_cast<MT_MFUNC>(&::cInstancingFromNulls::getNulls), reinterpret_cast<MT_MFUNC>(&::cInstancingFromNulls::setNulls), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

rNulls* cInstancingFromNulls::getNulls() {
    return mpNulls;
}

void cInstancingFromNulls::setNulls(rNulls* p_nulls) {
    if (mpNulls == p_nulls) {
        return;
    }
    if (p_nulls != nullptr) {
        p_nulls->addRef();
    }
    if (mpNulls != nullptr) {
        mpNulls->release();
        mpNulls = nullptr;
    }
    mpNulls = p_nulls;
    if (mpNulls != nullptr) {
        exitInstaceFilter(0, 0);
        if (mpInstanceMatrices3x4 != nullptr) {
            delete[] mpInstanceMatrices3x4;
            mpInstanceMatrices3x4 = nullptr;
        }
        mInstanceNum = mpNulls->getNullCount();
        mpInstanceMatrices3x4 = new MtFloat3x4[mInstanceNum];
        for (u32 index = 0; index < mInstanceNum; index++) {
            mpInstanceMatrices3x4[index] = MtFloat3x4(mpNulls->getMatrix(index));
            entryInstance(index, false);
        }
    }
}

MtUI* cInstancingFromNulls::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

u32 cInstancingFromNulls::getInstanceNum() {
    return mInstanceNum;
}

MtMatrix cInstancingFromNulls::getInstanceMatrix(u32 index) {
    MtMatrix mat;
    mat.m[0].x = mpInstanceMatrices3x4[index].m[0][0];
    mat.m[0].y = mpInstanceMatrices3x4[index].m[1][0];
    mat.m[0].z = mpInstanceMatrices3x4[index].m[2][0];
    mat.m[0].w = 0.0f;
    mat.m[1].x = mpInstanceMatrices3x4[index].m[0][1];
    mat.m[1].y = mpInstanceMatrices3x4[index].m[1][1];
    mat.m[1].z = mpInstanceMatrices3x4[index].m[2][1];
    mat.m[1].w = 0.0f;
    mat.m[2].x = mpInstanceMatrices3x4[index].m[0][2];
    mat.m[2].y = mpInstanceMatrices3x4[index].m[1][2];
    mat.m[2].z = mpInstanceMatrices3x4[index].m[2][2];
    mat.m[2].w = 0.0f;
    mat.m[3].x = mpInstanceMatrices3x4[index].m[0][3];
    mat.m[3].y = mpInstanceMatrices3x4[index].m[1][3];
    mat.m[3].z = mpInstanceMatrices3x4[index].m[2][3];
    mat.m[3].w = 1.0f;
    return mat;
}

MtFloat3x4& cInstancingFromNulls::getInstanceMatrix3x4(u32 index) {
    return mpInstanceMatrices3x4[index];
}

MtObject* cInstancingFromMatrices::MyDTI::newInstance() const {
    return new (16u) cInstancingFromMatrices;
}

cInstancingFromMatrices::cInstancingFromMatrices() {
    mAreaCount = 0;
    mFadeInFrame = 0.0f;
    mFadeOutFrame = 0.0f;
    mInstanceNum = 0;
}

void cInstancingFromMatrices::move() {
    for (s32 i = static_cast<s32>(mAreaCount) - 1; i >= 0; --i) {
        const u32 id = mAreaHolder[i];
        Area& area = mArea[id];
        if (area.mFadeOut != 0 && mFadeOutFrame != 0.0f) {
            f32 fade = area.mFade;
            fade -= sMain::getInstance()->getDeltaTime() / mFadeOutFrame;
            if (fade <= 0.0f) {
                area.mFadeOut = 0;
                delInstanceProcess(id);
                continue;
            }
            area.setFadeParam(fade);
            fadeInstaceFilter(id << 8, 0xFF00u, static_cast<u8>(fade * static_cast<f32>(FADE_LEVEL)));
        } else if (area.mFadeIn != 0 && mFadeInFrame != 0.0f) {
            f32 fade = area.mFade;
            fade += sMain::getInstance()->getDeltaTime() / mFadeInFrame;
            fade = fade > 1.0f ? 1.0f : fade;
            if (fade == 1.0f) {
                area.mFadeIn = 0;
            }
            area.setFadeParam(fade);
            fadeInstaceFilter(id << 8, 0xFF00u, static_cast<u8>(fade * static_cast<f32>(FADE_LEVEL)));
        }
    }
}

void cInstancingFromMatrices::delInstanceProcess(u32 user_id) {
    exitInstaceFilter(static_cast<unsigned short>(user_id * 256u), 0xFF00u);
    MtFloat3x4* t1 = mArea[user_id].mpInstanceMatrices;
    if (t1 != nullptr) {
        ::operator delete[](static_cast<void*>(t1));
        mArea[user_id].mpInstanceMatrices = nullptr;
    }
    mArea[user_id].mEmpty = 1;
    u32 v0_2 = mAreaCount;
    if (v0_2 != 0) {
        unsigned int i0_0 = 0;
        unsigned int v2_0;
        u32 v2_1;
        u32 offset;
        for (;;) {
            unsigned char t3 = mAreaHolder[i0_0];
            if (t3 != user_id) {
                if ((i0_0 + 1u) < v0_2) {
                    i0_0 = i0_0 + 1u;
                } else {
                    return;
                }
            } else {
                mAreaCount = v0_2 - 1u;
                if (i0_0 >= (v0_2 - 1u)) {
                    offset = mArea[mAreaHolder[i0_0]].mInstanceIndexOffset;
                } else {
                    v2_0 = i0_0;
                    v2_1 = mArea[mAreaHolder[i0_0]].mInstanceIndexOffset;
                    for (;;) {
                        unsigned char t4 = mAreaHolder[v2_0 + 1u];
                        mAreaHolder[v2_0] = t4;
                        unsigned int t5 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mArea[t4]) + 0);
                        mArea[t4].mInstanceIndexOffset = v2_1;
                        if ((v2_0 + 1u) < mAreaCount) {
                            v2_0 += 1u;
                            v2_1 = v2_1 + mArea[t4].mInstanceNum;
                        } else {
                            offset = v2_1 + mArea[t4].mInstanceNum;
                            goto loop_101fa10_end;
                        }
                    }
                }
                break;
            }
        }
        loop_101fa10_end:;
        mInstanceNum = offset;
    }
}

void cInstancingFromMatrices::release() {
    if (mpClusterRoot != nullptr) {
        delete mpClusterRoot;
        mpClusterRoot = nullptr;
    }
}

u32 cInstancingFromMatrices::getInstanceNum() {
    return mInstanceNum;
}

MtMatrix cInstancingFromMatrices::getInstanceMatrix(u32 index) {
    MtMatrix mat;
    mat.m[0].x = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[0][0];
    mat.m[0].y = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[1][0];
    mat.m[0].z = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[2][0];
    mat.m[0].w = 0.0f;
    mat.m[1].x = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[0][1];
    mat.m[1].y = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[1][1];
    mat.m[1].z = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[2][1];
    mat.m[1].w = 0.0f;
    mat.m[2].x = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[0][2];
    mat.m[2].y = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[1][2];
    mat.m[2].z = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[2][2];
    mat.m[2].w = 0.0f;
    mat.m[3].x = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[0][3];
    mat.m[3].y = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[1][3];
    mat.m[3].z = mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)].m[2][3];
    mat.m[3].w = 1.0f;
    return mat;
}

MtFloat3x4& cInstancingFromMatrices::getInstanceMatrix3x4(u32 index) {
    return mArea[(index >> 8) & 255u].mpInstanceMatrices[static_cast<unsigned char>(index)];
}

s32 cInstancingFromMatrices::getId() {
    s32 i = 0;
    Area* p2 = &mArea[0];
    do {
        if ((p2->mEmpty & 1u) != 0) {
            return i;
        }
        i += 1;
        p2 += static_cast<int>(1);
    } while ((i + 0) <= 255);
    return -1;
}

void cInstancingFromMatrices::addInstance(u32 user_id, const MtMatrix* instance_matrices, const u32& instance_num, bool fadein) {
    Area& t0 = mArea[user_id];
    t0.create(instance_matrices, instance_num, mInstanceNum);
    mAreaHolder[mAreaCount] = user_id;
    mAreaCount++;
    entry(user_id);
    if (fadein && mFadeInFrame != 0.0f) {
        t0.setFadeParam(0.0f);
        t0.beginFadeIn();
    }
}

void cInstancingFromMatrices::Area::create(const MtMatrix* instance_matrices, const u32& instance_num, u32& current_instance_num) {
    mEmpty = 0;
    mInstanceIndexOffset = current_instance_num;
    mInstanceNum = instance_num;
    mpInstanceMatrices = new MtFloat3x4[instance_num];
    for (u32 i = 0; i < instance_num; ++i) {
        mpInstanceMatrices[i] = instance_matrices[i].transpose3x4();
    }
    current_instance_num += instance_num;
}

void cInstancingFromMatrices::delInstance(u32 user_id) {
    if (mFadeOutFrame == 0.0f) {
        delInstanceProcess(user_id);
        return;
    } else {
        if (mAreaCount != 0) {
            unsigned int i0_0 = 0;
            u32 v0_1 = mAreaCount;
            u32 v1_0;
            for (;;) {
                unsigned char t0 = mAreaHolder[i0_0];
                if (t0 != user_id) {
                    v1_0 = v0_1;
                } else {
                    mArea[t0].mFadeOut = 1;
                    mArea[t0].mFade = 1.0f;
                    v1_0 = mAreaCount;
                }
                if ((i0_0 + 1u) < v1_0) {
                    i0_0 += 1u;
                    v0_1 = v1_0;
                } else {
                    break;
                }
            }
        }
    }
}

const MtDTI& cInstancingCulling::getDTI() const {
    return cInstancingCulling::DTI;
}

void cInstancing::setup() {
}

void cInstancing::move() {
}

const MtMatrix& cInstancingCulling::getWorldMatrix() const {
    return mReferenceWorldMatrix;
}

const MtDTI& cInstancingDynamic::getDTI() const {
    return cInstancingDynamic::DTI;
}

const MtDTI& cInstancingFromNulls::getDTI() const {
    return cInstancingFromNulls::DTI;
}

const MtDTI& cInstancingFromMatrices::getDTI() const {
    return cInstancingFromMatrices::DTI;
}

inline cInstancingCulling::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cInstancingCulling::MyDTI cInstancingCulling::DTI("cInstancingCulling", &::MtObject::DTI, 912ul, 0u, 1u);

inline cInstancingDirect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cInstancingDirect::MyDTI cInstancingDirect::DTI("cInstancingDirect", &::cInstancingCulling::DTI, 1120ul, 0u, 1u);

inline cInstancingDynamic::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cInstancingDynamic::MyDTI cInstancingDynamic::DTI("cInstancingDynamic", &::cInstancingCulling::DTI, 944ul, 0u, 1u);

inline cInstancingFromNulls::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cInstancingFromNulls::MyDTI cInstancingFromNulls::DTI("cInstancingFromNulls", &::cInstancingDynamic::DTI, 960ul, 0u, 0u);

inline cInstancingFromMatrices::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cInstancingFromMatrices::MyDTI cInstancingFromMatrices::DTI("cInstancingFromMatrices", &::cInstancingDynamic::DTI, 5312ul, 0u, 0u);

inline cInstancingCulling::cInstancingCulling() {
    // unproven
    mUseBillboard = false;
    mUVSwitchEnable = false;
    mBillboardPattern = 4;
    mBillboardSize = MtVector2(200.0f, 200.0f);
    mLodBillboardDistance = 1000.0f;
    mpBillboardTexture = nullptr;
    mReferenceWorldMatrix = MtMatrix::Identity;
    mReferenceOBB = MtOBB(MtVector3::Zero, MtMatrix::Identity);
    mpAllocator = MtMemory::getAllocator(22);
}

inline void cInstancingCulling::VisibleList::init() {
    // unproven
    vb_buf = nullptr;
    vb_offset = 0;
    memset(lod, 0, sizeof(lod));
}

inline cInstancingDynamic::cInstancingDynamic() {
    // unproven
    mCRC = 0;
    mpClusterRoot = nullptr;
    mClusterSize = 5000.0f;
    mPartsLevel = false;
    mDebug = false;
    mUseFastCulling = true;
    mUseLodFade = true;
    mReferenceWorldMatrix = MtMatrix::Identity;
    mReferenceOBB = MtOBB(MtVector3::Zero, MtMatrix::Identity);
}

inline void cInstancingDynamic::fadeInstaceFilter(u32 filter, u32 mask, u8 fade_limit) {
    Cluster* p_cluster = mpClusterRoot;
    while (p_cluster != nullptr) {
        Cluster* p_next = p_cluster->getNext();
        __builtin_prefetch(p_next, 0, 3);
        p_cluster->fadeFilter(filter, mask, fade_limit);
        p_cluster = p_next;
    }
}

inline cInstancingDynamic::Cluster::Cluster() : mInstanceNum(0), mInstanceReserve(0), mpInstances(nullptr), mpNext(nullptr) {
    mAABB = MtAABB::Empty;
    mpInstances = nullptr;
}

inline void cInstancingDynamic::Cluster::fadeFilter(u32 filter, u32 mask, u8 fade_limit) {
    // unproven
    for (u32 i = 0; i < mInstanceNum; ++i) {
        if (((mpInstances[i].index ^ filter) & mask) == 0) {
            mpInstances[i].fade_limit = fade_limit;
        }
    }
}

inline bool cInstancingDynamic::Cluster::intersect(const MtVector3& pos) {
    // unproven
    if (mUsefulArea.minpos.x > pos.x || mUsefulArea.minpos.z > pos.z || mUsefulArea.maxpos.x < pos.x || mUsefulArea.maxpos.z < pos.z) {
        return false;
    }
    if (mUsefulArea.minpos.y > pos.y || mUsefulArea.maxpos.y < pos.y) {
        return false;
    }
    return true;
}

inline void cInstancingDynamic::Cluster::resize(u32 request_size) {
    Instance* p_new = new Instance[request_size];
    if (mInstanceNum < request_size) {
        memcpy(p_new, mpInstances, sizeof(Instance) * mInstanceNum);
        if (mpInstances != nullptr) {
            delete[] mpInstances;
            mpInstances = nullptr;
        }
        mpInstances = p_new;
    }
    mInstanceReserve = request_size;
}

inline void cInstancingDynamic::Cluster::setArea(const MtVector3& pos, f32 cluster) {
    MtVector3 grid = pos * (1.0f / cluster);
    mUsefulArea.minpos = MtVector3(floorf(grid.x), floorf(grid.y), floorf(grid.z)) * cluster;
    mUsefulArea.maxpos = mUsefulArea.minpos + MtVector3(cluster, cluster, cluster);
}

inline void cInstancingFromMatrices::entry(u32 user_id) {
    AreaInfo t0;
    t0.mIndex = 0;
    t0.mArea = user_id;
    for (u32 i = 0; i < mArea[user_id].getInstanceNum(); i++) {
        t0.mInstance = i;
        entryInstance(t0.mIndex, false);
    }
}

inline void* cInstancingFromMatrices::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(cInstancingFromMatrices::DTI)->memAlloc(sz, align, cInstancingFromMatrices::DTI.getID());
}

inline cInstancingFromNulls::cInstancingFromNulls() {
    // unproven
    mpNulls = nullptr;
    mInstanceNum = 0;
    mpInstanceMatrices3x4 = nullptr;
}

inline void* cInstancingFromNulls::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(cInstancingFromNulls::DTI)->memAlloc(sz, align, cInstancingFromNulls::DTI.getID());
}

