// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cEffect.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "cDraw.h"
#include "cUnit.h"
#include "sCamera.h"
#include "sUnit.h"
#include "uCamera.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nEffect { MtVector3 getCameraPos(cDraw* pDraw); }
namespace nEffect { MtMatrix getViewInverseMat(cDraw* pDraw); }
namespace nEffect { MtVector4 getViewInversePos(cDraw* pDraw); }

bool cSynchronization::isRelation() const {
    if (mpParent != nullptr) {
        if ((mpParent->mBeFlag - 1u) > 1u) {
            return false;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

void cSynchronization::updateDraw(cUnit* pUnit) {
    if (mpParent->isDraw() && sUnit::getInstance()->mMoveLine[mpParent->mMoveLine].mDraw) {
        pUnit->setDraw(true);
    } else {
        pUnit->setDraw(false);
    }
    pUnit->setDrawMode(mDrawMode);
    u32 drawView = mDrawView;
    if (mCullingFlag) {
        for (u32 ctr = 0; ctr < 8; ctr++) {
            if (drawView & (1u << ctr)) {
                uCamera* pCamera = sCamera::getInstance()->getViewport(static_cast<sCamera::VIEWPORT_NO>(ctr))->getCamera();
                if (pCamera == nullptr || (mCullingPos - pCamera->mWorldCameraPos).lengthSq() > mCullingDistSq) {
                    drawView &= ~(1u << ctr);
                }
            }
        }
    }
    pUnit->setDrawView(mBoundaryParam.updateDrawView(drawView));
}

u32 cSynchronization::BoundaryParam::updateDrawView(u32 DrawView) {
    if ((mRadiusEnable | mBoxEnable | mDistanceEnable) && mType != 2) {
        u32 drawView = 1;
        for (u32 ctr = 0; ctr < 8; ctr++) {
            if (DrawView & drawView) {
                if (isBoundaryCulling(ctr)) {
                    DrawView &= ~drawView;
                }
            }
            drawView <<= 1;
        }
    }
    return DrawView;
}

bool cSynchronization::BoundaryParam::isBoundaryCulling(u32 ViewportNo) {
    if (mDistanceEnable) {
        uCamera* pCamera = sCamera::getInstance()->getViewport(static_cast<sCamera::VIEWPORT_NO>(ViewportNo))->getCamera();
        if (pCamera != nullptr) {
            if ((mPos - pCamera->mWorldCameraPos).lengthSq() > mDistanceSQ) {
                return true;
            }
        }
    }
    if (mRadiusEnable) {
        if (sCamera::getInstance()->isDispSphere(static_cast<sCamera::VIEWPORT_NO>(ViewportNo), MtSphere(mPos, mRadius))) {
            return false;
        }
    }
    if (mBoxEnable) {
        if (sCamera::getInstance()->isDispAABB(static_cast<sCamera::VIEWPORT_NO>(ViewportNo), mBox)) {
            return false;
        }
    }
    if (mRadiusEnable || mBoxEnable) {
        return true;
    }
    return false;
}

__attribute__((weak)) MtMatrix nEffect::getViewInverseMat(cDraw* pDraw) {
    DDON_STUB("nEffect::getViewInverseMat")
    __builtin_unreachable();
}

MtVector4 nEffect::getViewInversePos(cDraw* pDraw) {
    return pDraw->getViewInverseMat().m[3];
}

__attribute__((weak)) MtVector3 nEffect::getCameraPos(cDraw* pDraw) {
    DDON_STUB("nEffect::getCameraPos")
    __builtin_unreachable();
}

