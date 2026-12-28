// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGrassReceiver.h"
#include "../MT/MtCollection.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cDraw.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawTexture.h"
#include "sGrass.h"
#include "uGrass.h"
#include "uGrass2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGrassReceiver::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassReceiver::MyDTI uGrassReceiver::DTI("uGrassReceiver", &::cUnit::DTI, 80ul, 0u, 0u);

MtObject* uGrassReceiver::MyDTI::newInstance() const {
    return new (16u) uGrassReceiver;
}

void uGrassReceiver::usage() {
}

uGrassReceiver::~uGrassReceiver() {
    (sGrass::mpInstance)->sGrass::releaseLightMask();
}

void uGrassReceiver::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
}

MtUI* uGrassReceiver::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uGrassReceiver::setup() {
}

void uGrassReceiver::sync() {
    const u32 RECV = nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW1_RECV;
    mUsingPointMap = false;
    MtArray* pgrasslist = sGrass::getInstance()->getGrass();
    for (u32 i = 0; i < pgrasslist->length(); i++) {
        cUnit* p_unit = static_cast<cUnit*>((*pgrasslist)[i]);
        if (!p_unit->isVisible() || !p_unit->isEnable() || !(p_unit->getDrawMode() & RECV)) {
            continue;
        }
        if (p_unit->isKindOf(uGrass::DTI)) {
            uGrass* p_grass = static_cast<uGrass*>(p_unit);
            if (p_grass->usePointMap()) {
                mUsingPointMap = true;
                break;
            }
        }
        if (p_unit->isKindOf(uGrass2::DTI)) {
            uGrass2* p_grass = static_cast<uGrass2*>(p_unit);
            if (!(p_grass->mRenderMode & uGrass2::QL_PER_PIXEL_SHADOW)) {
                mUsingPointMap = true;
                break;
            }
        }
    }
}

void uGrassReceiver::drawPointMap(cDraw* pdraw) {
    const MtMatrix& view = pdraw->getViewMat();
    const MtMatrix& proj = pdraw->getProjMat();
    nDraw::Texture* ptarget = sGrass::getInstance()->getLightMaskMap();
    nDraw::Texture* pdepth = sGrass::getInstance()->getDepthMap();
    if (ptarget == nullptr || pdepth == nullptr) {
        return;
    }
    MtRect rc(0, 0, ptarget->getWidth(), ptarget->getHeight());
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(0xc001u);
    pdraw->beginBranch(nDraw::MODE_SHADOW1_RECV, "draw point map");
    pdraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pdraw->setDrawPriority(1u);
    pdraw->setupScene(view, proj, rc, 100.0f);
    pdraw->setRenderTarget(ptarget->getRenderTargetView(0), pdepth->mpDSView[0], 0, 0);
    pdraw->clear(0x3fu, MtColorF::Zero, 1.0f, 0);
    pdraw->setDepthStencilState(0x1b9u, 3);
    nDraw::ConstantTable* pctGPPS = pdraw->beginConstantBuffer(0x2fcu, false);
    if (pctGPPS != nullptr) {
        pctGPPS->setMatrixF(0x8f00u, &sGrass::getInstance()->getPoinViewProj(pdraw->getDrawView()).m[0].x);
        pctGPPS->setVectorF(0x4c00u, sGrass::getInstance()->getHalfSize());
        pctGPPS->setVectorF(0x1400u, sGrass::getInstance()->getHalfPixel());
        pctGPPS->setScalarF(0u, sGrass::getInstance()->getBias());
        pdraw->endConstantBuffer(0x2fcu);
    }
    MtArray* pgrasslist = sGrass::getInstance()->getGrass();
    for (u32 i = 0; i < pgrasslist->length(); i++) {
        cUnit* p_unit = static_cast<cUnit*>((*pgrasslist)[i]);
        if (p_unit->isEnable() && p_unit->isVisible()) {
            if (p_unit->isKindOf(uGrass::DTI)) {
                uGrass* p_grass = static_cast<uGrass*>(p_unit);
                if (p_grass->usePointMap()) {
                    p_grass->drawPointMap(pdraw);
                }
            }
            if (p_unit->isKindOf(uGrass2::DTI)) {
                uGrass2* p_grass = static_cast<uGrass2*>(p_unit);
                if (p_grass->usingPointLightMaskMap()) {
                    p_grass->drawPoint(pdraw);
                }
            }
        }
    }
    pdraw->endBranch();
}

void uGrassReceiver::draw(cDraw* pdraw) {
    if (!mUsingPointMap) {
        return;
    }
    if (((pdraw->mContext.drawmode & mDrawMode) & 1u) == 0) {
        return;
    }
    drawPointMap(pdraw);
}

const MtDTI& uGrassReceiver::getDTI() const {
    return uGrassReceiver::DTI;
}

inline void* uGrassReceiver::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uGrassReceiver::DTI.::MtDTI::getID());
}

inline uGrassReceiver::uGrassReceiver() {
    sGrass::getInstance()->initLightMask();
    setDrawMode(nDraw::MODE_DEFAULT | nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW1_RECV);
    mUsingPointMap = false;
}

