// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uLightShaft.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "rTexture.h"
#include "uCoord.h"
#include "uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const f32 FrustumVertex[8][4] = {
    {-0x1p+0f, -0x1p+0f, 0x0p+0f, 0x1p+0f},
    {0x1p+0f, -0x1p+0f, 0x0p+0f, 0x1p+0f},
    {0x1p+0f, 0x1p+0f, 0x0p+0f, 0x1p+0f},
    {-0x1p+0f, 0x1p+0f, 0x0p+0f, 0x1p+0f},
    {0x1p+0f, -0x1p+0f, 0x1p+0f, 0x1p+0f},
    {-0x1p+0f, -0x1p+0f, 0x1p+0f, 0x1p+0f},
    {-0x1p+0f, 0x1p+0f, 0x1p+0f, 0x1p+0f},
    {0x1p+0f, 0x1p+0f, 0x1p+0f, 0x1p+0f},
};

static const u32 FaceVertices[6][4] = {
    {0, 1, 2, 3},
    {4, 5, 6, 7},
    {5, 0, 3, 6},
    {1, 4, 7, 2},
    {1, 0, 5, 4},
    {3, 2, 7, 6},
};

static const u32 SideConnection[12][2] = {
    {0, 1},
    {1, 2},
    {2, 3},
    {3, 0},
    {4, 5},
    {5, 6},
    {6, 7},
    {7, 4},
    {0, 5},
    {1, 4},
    {2, 7},
    {3, 6},
};

MtObject* uLightShaft::MyDTI::newInstance() const {
    return new (16u) uLightShaft;
}

void uLightShaft::usage() {
}

uLightShaft::uLightShaft() : mNumPlane(16), mPosition(0.0f, 200.0f, 0.0f), mLookAt(0.0f, 0.0f, 0.0f), mLSNear(10.0f), mLSFar(200.0f), mLSFov(30.0f), mLSAspect(1.0f), mpShadowTargetModel(nullptr) {
    setDrawMode(1);
    mpCookieTexture = nullptr;
    mpVertexBuffer = static_cast<MtVector4*>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(0xc000, 16));
    mpPositionParent = nullptr;
    mPositionParentNo = -1;
    mpLookAtParent = nullptr;
    mLookAtParentNo = -1;
    mDecayStart = 150.0f;
    mColor = MtVector4::One;
    mRegion = MtVector4(0.0f, 0.0f, 1.0f, 1.0f);
}

uLightShaft::~uLightShaft() {
    if (mpCookieTexture != nullptr) {
        mpCookieTexture->release();
        mpCookieTexture = nullptr;
    }
    MtMemoryAllocator::getAllocator(uLightShaft::DTI)->memFree(static_cast<void*>(mpVertexBuffer));
}

void uLightShaft::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mNumPlane", &mNumPlane, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLSNear", &mLSNear, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLSFar", &mLSFar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLSFov", &mLSFov, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLSAspect", &mLSAspect, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCookieTexture", "resource", static_cast<void*>(&mpCookieTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPosition", &mPosition, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLookAt", &mLookAt, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpPositionParent", reinterpret_cast<MtObject* *>(&mpPositionParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPositionParentNo", &mPositionParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpLookAtParent", reinterpret_cast<MtObject* *>(&mpLookAtParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLookAtParentNo", &mLookAtParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDecayStart", &mDecayStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRegion", &mRegion, 0u, 0u);
}

MtUI* uLightShaft::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uLightShaft::draw(cDraw* pdraw) {
    if (!(pdraw->mContext.drawmode & 1)) {
        return;
    }
    MtVector3 at = mLookAt;
    MtVector3 pos = mPosition;
    if (mpPositionParent) {
        MtMatrix wmat = mpPositionParent->getWorldMatrix(mPositionParentNo);
        pos = MtVector3(pos.transform(wmat));
    }
    if (mpLookAtParent) {
        MtMatrix wmat = mpLookAtParent->getWorldMatrix(mLookAtParentNo);
        at = MtVector3(at.transform(wmat));
    }
    MtVector3 dir = at - pos;
    MtVector3 up;
    if (fabsf(dir.x) < 0.0001f && fabsf(dir.z) < 0.0001f) {
        up = MtVector3(0.0f, 0.0f, 1.0f);
    } else {
        up = MtVector3(0.0f, 1.0f, 0.0f);
    }
    MtMatrix ls_view, ls_proj;
    ls_view.setLookAtRH(pos, at, up);
    ls_proj.setPerspectiveFovRH(mLSNear, mLSFar > mLSNear ? mLSFar : mLSNear + 1.0f, mLSFov / 180.0f * 3.1415925f, mLSAspect);
    MtMatrix ls_mat = ls_view * ls_proj;
    MtMatrix vmi_ls_mat = ls_mat.inverse();
    MtVector3 frustum[8];
    for (int i = 0; i < 8; ++i) {
        MtVector4 vec = MtVector4(FrustumVertex[i][0], FrustumVertex[i][1], FrustumVertex[i][2], FrustumVertex[i][3]).transform(vmi_ls_mat);
        vec *= 1.0f / vec.w;
        frustum[i] = MtVector3(vec);
    }
    drawFrustum(pdraw, frustum, ls_mat, dir);
}

__attribute__((weak)) void uLightShaft::drawFrustum(cDraw* pdraw, const MtVector3* pfrustum, const MtMatrix& ls_mat, const MtVector3& ls_dir) {
    DDON_STUB("uLightShaft::drawFrustum")
    /* stub */
}

void uLightShaft::cutNearClipSide(const MtVector3* pfrustum, uLightShaft::CLIP_DATA* clip_data, const MtVector3& n, f32 d) {
    for (u32 i = 0; i < 12; i++) {
        u32 c0 = SideConnection[i][0];
        u32 c1 = SideConnection[i][1];
        bool b0 = isClippedVertex(c0, clip_data);
        bool b1 = isClippedVertex(c1, clip_data);
        if ((b0 && !b1) || (!b0 && b1)) {
            const MtVector3& p0 = pfrustum[c0];
            const MtVector3& p1 = pfrustum[c1];
            f32 t0 = n.innerProduct(p0) + d;
            f32 t1 = n.innerProduct(p1) + d;
            f32 t = -t0 / (t1 - t0);
            clip_data->cut_point[clip_data->cut_num] = p0 + (p1 - p0) * t;
            clip_data->cut_connection[clip_data->cut_num] = i;
            clip_data->cut_num++;
        }
        if (clip_data->cut_num >= max_cut_num) {
            break;
        }
    }
}

u32 uLightShaft::calcFaceIndexNum(const uLightShaft::CLIP_DATA* clip_data) const {
    u32 index_num = 0;
    if (clip_data->cut_num >= 3) {
        index_num = (clip_data->cut_num - 2) * 3;
    }
    for (u32 i = 0; i < 6; i++) {
        u32 cn = 0;
        for (u32 j = 0; j < 4; j++) {
            for (u32 k = 0; k < clip_data->clip_num; k++) {
                if (clip_data->clip_vertex[k] == FaceVertices[i][j]) {
                    cn++;
                    break;
                }
            }
        }
        switch (cn) {
            case 1:
                index_num += 9;
                break;
            case 3:
                index_num += 3;
                break;
            case 4:
                break;
            default:
                index_num += 6;
                break;
        }
    }
    return index_num;
}

u16* uLightShaft::makeFaceIndex(u16* pi, u32 face, const MtVector3* point, const uLightShaft::CLIP_DATA* clip_data) {
    u32 index[5];
    u32 vn = 0;
    for (u32 i = 0; i < 4; i++) {
        u32 vi = FaceVertices[face][i];
        if (!isClippedVertex(vi, clip_data)) {
            index[vn++] = vi;
        }
    }
    if (vn == 0) {
        return pi;
    }
    if (vn < 4) {
        for (u32 i = 0; i < clip_data->cut_num; i++) {
            u32 cv0 = SideConnection[clip_data->cut_connection[i]][0];
            u32 cv1 = SideConnection[clip_data->cut_connection[i]][1];
            for (u32 j = 0; j < 4; j++) {
                u32 vi0 = FaceVertices[face][j];
                u32 vi1 = FaceVertices[face][(j + 1) & 3];
                if ((cv0 == vi0 && cv1 == vi1) || (cv0 == vi1 && cv1 == vi0)) {
                    index[vn++] = 8 + i;
                    break;
                }
            }
            if (vn >= 5) {
                break;
            }
        }
    }
    MtPlane plane((point[FaceVertices[face][1]] - point[FaceVertices[face][0]]).outerProduct(point[FaceVertices[face][2]] - point[FaceVertices[face][0]]).normalize(), 0.0f);
    return makeIndex(pi, point, index, vn, plane.getNormalFast());
}

u16* uLightShaft::makeIndex(u16* pi, const MtVector3* point, const u32* index, u32 num, const MtVector3& nrm) {
    u32 temp[6];
    memcpy(temp, index, sizeof(u32) * num);
    for (u32 base = 0; base < num - 1; base++) {
        for (u32 current = base + 1; current < num; current++) {
            MtVector3 v0 = point[temp[current]] - point[temp[base]];
            u32 target;
            for (target = base + 1; target < num; target++) {
                if (target != current) {
                    MtVector3 v1 = point[temp[target]] - point[temp[base]];
                    if (nrm.innerProduct(v0.outerProduct(v1)) < 0.0f) {
                        break;
                    }
                }
            }
            if (target == num) {
                u32 t = temp[base + 1];
                temp[base + 1] = temp[current];
                temp[current] = t;
                break;
            }
        }
    }
    u32 tri_num = num - 2;
    for (u32 i = 0; i < tri_num; i++) {
        pi[0] = temp[0];
        pi[1] = temp[i + 1];
        pi[2] = temp[i + 2];
        pi += 3;
    }
    return pi;
}

const MtDTI& uLightShaft::getDTI() const {
    return uLightShaft::DTI;
}

inline uLightShaft::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLightShaft::MyDTI uLightShaft::DTI("uLightShaft", &::cUnit::DTI, 224ul, 0u, 0u);

static const MtFloat2 FrustumUV[8] = {
    MtFloat2(0.0f, 1.0f),
    MtFloat2(1.0f, 1.0f),
    MtFloat2(1.0f, 0.0f),
    MtFloat2(0.0f, 0.0f),
    MtFloat2(1.0f, 1.0f),
    MtFloat2(0.0f, 1.0f),
    MtFloat2(0.0f, 0.0f),
    MtFloat2(1.0f, 0.0f),
};

inline bool uLightShaft::isClippedVertex(u32 vertex_index, const uLightShaft::CLIP_DATA* clip_data) const {
    for (u32 i = 0; i < clip_data->clip_num; i++) {
        if (clip_data->clip_vertex[i] == vertex_index) {
            return true;
        }
    }
    return false;
}

inline void* uLightShaft::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uLightShaft::DTI.::MtDTI::getID());
}

