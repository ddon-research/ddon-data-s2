// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "uEfCam.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cParticle.h"
#include "../../XFramework/cParticleGenerator.h"
#include "../../XFramework/cParticleManager.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rEffectList.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uEffect.h"
#include "uEffectExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uEfCam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEfCam::MyDTI uEfCam::DTI("uEfCam", &::uEffectExt::DTI, 912ul, 0u, 0u);

inline uEfCamNoPause::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEfCamNoPause::MyDTI uEfCamNoPause::DTI("uEfCamNoPause", &::uEfCam::DTI, 912ul, 0u, 0u);

MtObject* uEfCam::MyDTI::newInstance() const {
    return new (16u) uEfCam;
}

void* uEfCam::operator new(size_t sz, u32 align) {
    return uEfCam::getAllocator()->memAlloc(sz, align, uEfCam::DTI.getID());
}

uEfCam::uEfCam() {
    mRepeatFlag = false;
    mYAngleFlag = false;
    setConstUpdateMode(true);
    mOfs.z = 0.0f;
    mOfs.pad_ = 0.0f;
    mOfs.x = 0.0f;
    mOfs.y = 0.0f;
    mCamOfs.z = 0.0f;
    mCamOfs.pad_ = 0.0f;
    mCamOfs.x = 0.0f;
    mCamOfs.y = 0.0f;
}

uEfCam::~uEfCam() {
}

void uEfCam::move() {
    this->uEffectExt::move();
    if (!mRepeatFlag) {
        return;
    }
    if ((mStatus & 0x80000u) == 0) {
        repeatParticlePos();
    }
}

void uEfCam::repeatParticlePos() {
    cParticleManager* pManager = mpManager;
    while (pManager != nullptr) {
        if (pManager->isKindOf(cParticleGenerator::DTI)) {
            cParticleGenerator* pGenerator = static_cast<cParticleGenerator*>(pManager);
            if (pGenerator->getStatus() & 1) {
                MtMatrix wmat = pGenerator->calcScaleMatrix();
                MtMatrix invWmat = wmat.inverse();
                rEffectList::EFL_GENERATOR* pGeneratorParam = pGenerator->getGeneratorParam();
                MtVector3 range(pGeneratorParam->Range[0].s, pGeneratorParam->Range[1].s, pGeneratorParam->Range[2].s);
                MtVector3 dist = range * 2.0f;
                cParticle* pParticle = pGenerator->getMoveTopParticle();
                while (pParticle != nullptr) {
                    MtVector3 pos = pParticle->getCurPos().transform(invWmat);
                    MtVector3 vec = MtVector3::Zero;
                    bool correctFlag = false;
                    if (pos.x < -range.x) { vec.x += dist.x; correctFlag = true; }
                    if (pos.x > range.x) { vec.x -= dist.x; correctFlag = true; }
                    if (pos.y < -range.y) { vec.y += dist.y; correctFlag = true; }
                    if (pos.y > range.y) { vec.y -= dist.y; correctFlag = true; }
                    if (pos.z < -range.z) { vec.z += dist.z; correctFlag = true; }
                    if (pos.z > range.z) { vec.z -= dist.z; correctFlag = true; }
                    if (correctFlag) {
                        pos += vec;
                        pParticle->setCurPos(pos.transform(wmat));
                        pos = pParticle->getOldPos().transform(invWmat);
                        pos += vec;
                        pParticle->setOldPos(pos.transform(wmat));
                    }
                    pParticle = pParticle->getNext();
                }
            }
        }
        pManager = pManager->getNext();
    }
}

void uEfCam::sync() {
    this->uEffectExt::sync();
}

void uEfCam::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uEffect::draw(pDraw);
}

void uEfCam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mRepeatFlag", &mRepeatFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mYAngleFlag", &mYAngleFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCamOfs", &mCamOfs, 0u, 0u);
    this->uEffectExt::createProperty(s);
}

MtUI* uEfCam::createUI(MtProperty& prop) {
    return this->uEffectExt::createUI(prop);
}

void uEfCam::updateWorldMatrix() {
    MtMatrix localMat, camMat;
    localMat.setRotateQuaternion(mQuat);
    localMat.m[3] = MtVector4(mOfs + mCamOfs, 1.0f);
    uCamera* pCamera;
    if (getDrawView() & 1) {
        pCamera = sCamera::getInstance()->getCamera(sCamera::VIEWPORT_0);
    } else {
        pCamera = sCamera::getInstance()->getCamera(sCamera::VIEWPORT_1);
    }
    if (pCamera != nullptr) {
        if (mYAngleFlag) {
            const MtVector3 vec = pCamera->getTargetPos() - pCamera->getCameraPos();
            const f32 y = nDDOMath::calcXZAngle(pCamera->getCameraPos(), pCamera->getTargetPos());
            const f32 x = nDDOMath::calcYZAngle(pCamera->getCameraPos(), pCamera->getTargetPos());
            camMat.setRotateZXY(MtVector3(x, y, 0.0f));
            camMat.m[3] = MtVector4(pCamera->getCameraPos(), 1.0f);
        } else {
            MtVector3 vec = pCamera->getTargetPos() - pCamera->getCameraPos();
            vec.y = 0.0f;
            if (vec == MtVector3::Zero) {
                vec = MtVector3::AxisZ;
            }
            vec = vec.normalizeFast();
            MtQuaternion quat;
            quat.setRotationArc(MtVector3::AxisZ, vec);
            camMat.setRotateQuaternion(quat);
            camMat.m[3] = MtVector4(pCamera->getCameraPos(), 1.0f);
        }
    } else {
        camMat = MtMatrix::Identity;
    }
    mWmatBase.setMulMatrix(localMat, camMat);
    mPos = mWmatBase.m[3];
    const MtVector3 scale = mScale;
    mWmat.m[0] = mWmatBase.m[0] * scale.x;
    mWmat.m[1] = mWmatBase.m[1] * scale.y;
    mWmat.m[2] = mWmatBase.m[2] * scale.z;
    mWmat.m[3] = mWmatBase.m[3];
}

MtObject* uEfCamNoPause::MyDTI::newInstance() const {
    return new (16u) uEfCamNoPause;
}

uEfCamNoPause::~uEfCamNoPause() {
}

void uEfCamNoPause::setup() {
    this->cUnit::setup();
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 652) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 652)) & 251;
    if (mpParent != nullptr) {
        const MtDTI& t0 = mpParent->getDTI();
        MT_CTSTR v0_1 = uBaseModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 652) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 652)) | 4;
                break;
            }
        }
    }
    if ((mUnitGroup & 0x100008000000000ul) == 0) {
        sUnit::getInstance()->setUnitGroupBit(static_cast<cUnit*>(this), getUnitGroup() | (sUnitExt::GPT_EFFECT_NOPAUSE));
    }
}

const MtDTI& uEfCam::getDTI() const {
    return uEfCam::DTI;
}

uEffect* uEfCam::openEffect() {
    return new (16u) uEfCam;
}

const MtDTI& uEfCamNoPause::getDTI() const {
    return uEfCamNoPause::DTI;
}

