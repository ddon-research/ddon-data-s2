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

void uLightShaft::usage() {
}

const MtDTI& uLightShaft::getDTI() const {
    return uLightShaft::DTI;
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

__attribute__((weak)) void uLightShaft::draw(cDraw* pdraw) {
    DDON_STUB("uLightShaft::draw")
    /* stub */
}

MtUI* uLightShaft::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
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

__attribute__((weak)) void uLightShaft::drawFrustum(cDraw* pdraw, const MtVector3* pfrustum, const MtMatrix& ls_mat, const MtVector3& ls_dir) {
    DDON_STUB("uLightShaft::drawFrustum")
    /* stub */
}

__attribute__((weak)) void uLightShaft::cutNearClipSide(const MtVector3* pfrustum, uLightShaft::CLIP_DATA* clip_data, const MtVector3& n, f32 d) {
    DDON_STUB("uLightShaft::cutNearClipSide")
    /* stub */
}

__attribute__((weak)) u32 uLightShaft::calcFaceIndexNum(const uLightShaft::CLIP_DATA* clip_data) const {
    DDON_STUB("uLightShaft::calcFaceIndexNum")
    return {};
}

__attribute__((weak)) u16* uLightShaft::makeFaceIndex(u16* pi, u32 face, const MtVector3* point, const uLightShaft::CLIP_DATA* clip_data) {
    DDON_STUB("uLightShaft::makeFaceIndex")
    return nullptr;
}

__attribute__((weak)) u16* uLightShaft::makeIndex(u16* pi, const MtVector3* point, const u32* index, u32 num, const MtVector3& nrm) {
    DDON_STUB("uLightShaft::makeIndex")
    return nullptr;
}

inline uLightShaft::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLightShaft::MyDTI uLightShaft::DTI("uLightShaft", &::cUnit::DTI, 224ul, 0u, 0u);

__attribute__((weak)) MtObject* uLightShaft::MyDTI::newInstance() const {
    DDON_STUB("uLightShaft::MyDTI::newInstance")
    return nullptr;
}

