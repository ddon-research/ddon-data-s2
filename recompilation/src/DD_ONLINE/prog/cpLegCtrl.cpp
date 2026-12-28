// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cpLegCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpIKCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rLegCtrl.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "uCameraGame.h"
#include "uCharacter.h"
#include "uCnsLegCtrl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpLegCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpLegCtrl::MyDTI cpLegCtrl::DTI("cpLegCtrl", &::cpComponent::DTI, 912ul, 0u, 0u);

MtObject* cpLegCtrl::MyDTI::newInstance() const {
    return new (16u) cpLegCtrl;
}

void* cpLegCtrl::operator new(size_t sz, u32 align) {
    return cpLegCtrl::getAllocator()->memAlloc(sz, align, cpLegCtrl::DTI.getID());
}

cpLegCtrl::cpLegCtrl() {
    mpIKCtrl = nullptr;
    for (u32 i = 0; i < 5u; i++) {
        mOrgMat[i] = MtMatrix::Identity;
        mFinalMat[i] = MtMatrix::Identity;
        mGroundRate[i] = 0.0f;
    }
    mDiffMax = 20.0f;
    mDiffMin = -20.0f;
    mCOGMin = -20.0f;
    mFootDiffMax = 20.0f;
    mFootDiffMin = -20.0f;
    mDiffSpeed = 2.0f;
    mPitchSpeed = 2.0f;
    mFootDiffSpeed = 100.0f;
    mResetDiffSpeed = 5.0f;
    mResetFootDiffSpeed = 5.0f;
    mDiff = 0.0f;
    mPitch = 0.0f;
    mRFootDiff = 0.0f;
    mLFootDiff = 0.0f;
    mRArmDiff = 0.0f;
    mLArmDiff = 0.0f;
    mHandBlend = 1.0f;
    mHandHeight = 10.0f;
    mHandToe = 10.0f;
    mHandHeel = 5.0f;
    mFootBlend = 1.0f;
    mFootHeight = 1.0f;
    mFootToe = 10.0f;
    mFootHeel = 5.0f;
    mCheckHeight = 100.0f;
    mCheckHeightHand = 100.0f;
    mpResource = nullptr;
    mpCnsLegCtrlCenter = nullptr;
    mLegType = 0u;
    mIsLand = false;
    mQuality = QUALITY_LOW;
    mEnableRate = 0.0f;
    mpModel = nullptr;
    mCheckHeightPitchT = 100.0f;
    mCheckHeightPitchU = 800.0f;
}

cpLegCtrl::~cpLegCtrl() {
    if (mpCnsLegCtrlCenter != nullptr) {
        mpCnsLegCtrlCenter->remove();
        if (mpCnsLegCtrlCenter != nullptr) {
            delete mpCnsLegCtrlCenter;
            mpCnsLegCtrlCenter = nullptr;
        }
    }
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

void cpLegCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uCharacter*>(pOwner);
}

void cpLegCtrl::setResource(rLegCtrl* pRes) {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    if (pRes == nullptr) {
        return;
    }
    mpResource = pRes;
    pRes->addRef();
    if (mpCnsLegCtrlCenter == nullptr) {
        return;
    }
    mpCnsLegCtrlCenter->remove();
    if (mpCnsLegCtrlCenter == nullptr) {
        return;
    }
    delete mpCnsLegCtrlCenter;
    mpCnsLegCtrlCenter = nullptr;
}

void cpLegCtrl::setActive(bool active) {
    mActive = active;
}

void cpLegCtrl::enableConstraint(bool enable) {
    if (mIsLand) {
        if (mpCnsLegCtrlCenter != nullptr) {
            if (mActive) {
                mpCnsLegCtrlCenter->mEnable = enable;
            } else {
                if (0.0f > mDiff) {
                    mpCnsLegCtrlCenter->mEnable = enable;
                } else {
                    mpCnsLegCtrlCenter->mEnable = false;
                }
            }
        }
    } else {
        if (mpCnsLegCtrlCenter != nullptr) {
            mpCnsLegCtrlCenter->mEnable = false;
        }
    }
}

__attribute__((weak)) bool cpLegCtrl::updateLegCtrl() {
    DDON_STUB("cpLegCtrl::updateLegCtrl")
    return {};
}

cpLegCtrl::LEG_IK_QUALITY cpLegCtrl::calcLegIkQuality() const {
    uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
    LEG_IK_QUALITY quality = QUALITY_LOW;
    MtSphere sp = mpModel->getBoundingSphere();
    f32 NearLimit = 3000.0f;
    f32 FarLimit = 7000.0f;
    if (!(sp.r > 500.0f)) {
        NearLimit = 1000.0f;
        FarLimit = 3000.0f;
    }
    if (pCam != nullptr) {
        MtVector3 dir = pCam->getCameraPos() - mpModel->getWorldPos();
        f32 dist = dir.length();
        if (dist < NearLimit) {
            quality = QUALITY_HIGH;
        } else if (dist < FarLimit) {
            quality = QUALITY_MIDDLE;
        } else {
            quality = QUALITY_LOW;
        }
        if (sp.r < 500.0f) {
            MtVector3 pos = mpModel->getWorldPos().transformCoord(pCam->getViewMat());
            if (pos.z > 100.0f) {
                quality = QUALITY_LOW;
            }
        }
    }
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isFsmEvent()) {
        if (quality != QUALITY_HIGH) {
            quality = QUALITY_HIGH;
        }
    }
    return quality;
}

__attribute__((weak)) void cpLegCtrl::adjustFoot(MtMatrix& wmat, f32& current_diff, f32& ground_rate, bool IsHand) {
    DDON_STUB("cpLegCtrl::adjustFoot")
    /* stub */
}

f32 cpLegCtrl::adjustPitchLight() {
    MtVector3 p0;
    MtVector3 p1;
    MtLineSegment sg;
    sCollision::TriangleInfo tri;
    sCollision::Param param(0x7fffffffu, 0x3fffffffu, nullptr, 0, 10, nullptr, true, 1, 0, true);
    u32 hit;
    f32 h0;
    f32 h1;
    f32 pitch;
    param.setCollisionTarget(1, mpModel->getScrFilter(), 1, true);
    p0 = mpModel->getWorldPos() + mpModel->getWorldMatrix(-1).m[2] * 100.0f;
    p1 = mpModel->getWorldPos() + mpModel->getWorldMatrix(-1).m[2] * -100.0f;
    sg.p0 = p0 + MtVector3::AxisY * mCheckHeightPitchT;
    sg.p1 = p0 + MtVector3::AxisY * -mCheckHeightPitchU;
    hit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &tri, param);
    if (hit & 1) {
        h0 = tri.hit_pos.y;
    } else {
        h0 = p0.y;
    }
    sg.p0 = p1 + MtVector3::AxisY * mCheckHeightPitchT;
    sg.p1 = p1 + MtVector3::AxisY * -mCheckHeightPitchU;
    hit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &tri, param);
    if (hit & 1) {
        h1 = tri.hit_pos.y;
    } else {
        h1 = p1.y;
    }
    f32 dist = (p0 - p1).length();
    f32 height = h0 - h1;
    pitch = atan2(height, dist);
    return pitch;
}

const MtDTI& cpLegCtrl::getDTI() const {
    return cpLegCtrl::DTI;
}

