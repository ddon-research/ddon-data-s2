// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "uLight.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSH.h"
#include "cDraw.h"
#include "cLightVolume.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "rTexture.h"
#include "sCamera.h"
#include "sRender.h"
#include "sResource.h"
#include "sScene.h"
#include "uCamera.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uLight::MyDTI::newInstance() const {
    return nullptr;
}

uLight::~uLight() {
    (sScene::mpInstance)->sScene::detach(static_cast<cUnit*>(this));
    (sScene::mpInstance)->sScene::detachNode(mNode);
    if (mpProjectionTexture != nullptr) {
        mpProjectionTexture->release();
        mpProjectionTexture = nullptr;
    }
    if (mplightVolume == nullptr) {
        return;
    }
    delete mplightVolume;
    mplightVolume = nullptr;
}

void uLight::move() {
    mWbFlag = mWbFlag ^ 1u;
}

void uLight::setState(cDraw* pdraw, u32 slot, bool approx_enable) {
    static const SO_HANDLE FDynamicLight[8] = {0xe251b531u, 0x9158d532u, 0x04437533u, 0x774a1534u, 0x3e102535u, 0x4d194536u, 0xd802e537u, 0xab0b8538u};
    static const SO_HANDLE sSpotProjectionTexture[8] = {0x0e2e4358u, 0x7d272359u, 0xe83c835au, 0x9b35e35bu, 0xd26fd35cu, 0xa166b35du, 0x347d135eu, 0x4774735fu};
    static const SO_HANDLE sPointProjectionTexture[8] = {0x60f5a360u, 0x13fcc361u, 0x86e76362u, 0xf5ee0363u, 0xbcb43364u, 0xcfbd5365u, 0x5aa6f366u, 0x29af9367u};
    static const SO_HANDLE FDynamicLightDL[8] = {0xf394a539u, 0x809dc53au, 0x1586653bu, 0x668f053cu, 0x2fd5353du, 0x5cdc553eu, 0xc9c7f53fu, 0xbace9540u};
    if (mLightFunction != 0) {
        if (approx_enable && mApproxLightFunction != 0 && !mApproximateDisable) {
            pdraw->setFunction(FDynamicLight[slot], mApproxLightFunction);
            pdraw->setConstantBuffer(0x21du, reinterpret_cast<const nDraw::ConstantTable*>(&mApproxLightParam[mWbFlag]), slot);
        } else {
            pdraw->setFunction(FDynamicLight[slot], mLightFunction);
            pdraw->setConstantBuffer(0x21du, reinterpret_cast<const nDraw::ConstantTable*>(&mLightParam[mWbFlag]), slot);
        }
        rTexture* ptex = mpProjectionTexture;
        nDraw::Texture* pSpotTex = nullptr;
        nDraw::Texture* pPointTex = nullptr;
        if (ptex != nullptr) {
            if (ptex->getHandle()->getType() == nDraw::TT_2D) {
                pSpotTex = ptex->getHandle();
            } else if (ptex->getHandle()->getType() == nDraw::TT_CUBE) {
                pPointTex = ptex->getHandle();
            }
        }
        pdraw->setTexture(sSpotProjectionTexture[slot], pSpotTex);
        pdraw->setTexture(sPointProjectionTexture[slot], pPointTex);
    } else {
        pdraw->setFunction(FDynamicLight[slot], FDynamicLight[slot]);
    }
    if (mLightFunction != 0 && !mBound && sRender::getInstance()->isDeferredLightingHybridLighting()) {
        pdraw->setFunction(FDynamicLightDL[slot], mLightFunction);
        pdraw->setConstantBuffer(0x21eu, reinterpret_cast<const nDraw::ConstantTable*>(&mLightParam[mWbFlag]), slot);
    } else {
        pdraw->setFunction(FDynamicLightDL[slot], FDynamicLightDL[slot]);
    }
}

void uLight::setAttr(u32 attr) {
    if (mType == TYPE_NONE) {
        attr &= ~ATTR_PERPIXEL;
    }
    mAttr = attr;
}

void uLight::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", &mGroup, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAttr", reinterpret_cast<MT_MFUNC>(&::uLight::getAttr), reinterpret_cast<MT_MFUNC>(&::uLight::setAttr), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mPriority", reinterpret_cast<MT_MFUNC>(&::uLight::getPriority), reinterpret_cast<MT_MFUNC>(&::uLight::setPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mColor", reinterpret_cast<MT_MFUNC>(&::uLight::getColor), reinterpret_cast<MT_MFUNC>(&::uLight::setColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mApproximateDisable", reinterpret_cast<MT_MFUNC>(&::uLight::getApproximateDisable), reinterpret_cast<MT_MFUNC>(&::uLight::setApproximateDisable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mMode", reinterpret_cast<s32*>(&mMode), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBalance", &mBalance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsPS3Disable", reinterpret_cast<MT_MFUNC>(&::uLight::getPS3DisableMode), reinterpret_cast<MT_MFUNC>(&::uLight::setPS3DisableMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsPS4Disable", reinterpret_cast<MT_MFUNC>(&::uLight::getPS4DisableMode), reinterpret_cast<MT_MFUNC>(&::uLight::setPS4DisableMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsPCDisable", reinterpret_cast<MT_MFUNC>(&::uLight::getPCDisableMode), reinterpret_cast<MT_MFUNC>(&::uLight::setPCDisableMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b62ae0 __attribute__((used)) = &uLight::getAttr;

static auto ddon_emit_0x01b62af0 __attribute__((used)) = &uLight::getPriority;

static auto ddon_emit_0x01b62b00 __attribute__((used)) = &uLight::setPriority;

static auto ddon_emit_0x01b62b20 __attribute__((used)) = &uLight::getColor;

static auto ddon_emit_0x01b62b80 __attribute__((used)) = &uLight::getApproximateDisable;

static auto ddon_emit_0x01b62b90 __attribute__((used)) = &uLight::setApproximateDisable;

static auto ddon_emit_0x01b62bb0 __attribute__((used)) = &uLight::getPS3DisableMode;

void uLight::setPS3DisableMode(bool set) {
    mIsPS3Disable = set;
    if (mpHardwareDispCtrl == nullptr) {
        return;
    }
    if (set) {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag | 1u;
    } else {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag & 0xFFFFFFFEu;
    }
}

static auto ddon_emit_0x01b62bc0 __attribute__((used)) = &uLight::getPS4DisableMode;

void uLight::setPS4DisableMode(bool set) {
    mIsPS4Disable = set;
    if (mpHardwareDispCtrl == nullptr) {
        return;
    }
    if (set) {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag | 2u;
    } else {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag & 0xFFFFFFFDu;
    }
}

static auto ddon_emit_0x01b62bd0 __attribute__((used)) = &uLight::getPCDisableMode;

void uLight::setPCDisableMode(bool set) {
    mIsPCDisable = set;
    if (mpHardwareDispCtrl == nullptr) {
        return;
    }
    if (set) {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag | 4u;
    } else {
        mpHardwareDispCtrl->mFlag = mpHardwareDispCtrl->mFlag & 0xFFFFFFFBu;
    }
}

MtUI* uLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

u64 uLight::getSystemUnitGroup() const {
    return 4;
}

void uLight::moveAfter() {
    if (mLightFunction != 0 && (mAttr & 0x80) != 0) {
        MtOBB obb;
        if (getLimitRangeOBB(&obb)) {
            MtMatrix mat = obb.coord.inverseFast();
            mat.mulScale(MtVector3(1.0f / obb.extent.x, 1.0f / obb.extent.y, 1.0f / obb.extent.z));
            mLightParam[mWbFlag].RangeMat = mat;
        }
    }
    if (mApproxLightFunction != 0 && (mAttr & 0x80) != 0) {
        mApproxLightParam[mWbFlag].RangeMat = mLightParam[mWbFlag].RangeMat;
    } else {
        const MtMatrix mat(1e-9f, 0.0f, 0.0f, 0.0f, 0.0f, 1e-9f, 0.0f, 0.0f, 0.0f, 0.0f, 1e-9f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        mApproxLightParam[mWbFlag].RangeMat = mat;
    }
    if (mplightVolume != nullptr) {
        mplightVolume->update(this);
    } else if (mLightFunction != 0) {
        mplightVolume = cLightVolume::CreateLightVolume(this);
        if (mplightVolume != nullptr) {
            mplightVolume->update(this);
        }
    }
    mDefault.shader_index = mLightFunction & 0xFFF;
    mApproximate.shader_index = mApproxLightFunction & 0xFFF;
    if (mpProjectionTexture != nullptr && mpProjectionTexture->getHandle() != nullptr) {
        mApproximate.decode_type = mDefault.decode_type = mpProjectionTexture->getHandle()->getMiscFlags() >> 12;
        mApproximate.texture_type = mDefault.texture_type = mpProjectionTexture->getHandle()->getType();
    } else {
        mApproximate.texture_type = mDefault.texture_type = 0;
        mApproximate.decode_type = mDefault.decode_type = 0;
    }
}

bool uLight::isLimitRangeEnable() const {
    return static_cast<bool>(mAttr >> 7);
}

void uLight::draw(cDraw* pdraw) {
    if ((mUnitAttr & 16u) == 0) {
        return;
    }
    if (mplightVolume == nullptr) {
        return;
    }
    mplightVolume->draw(pdraw, this);
}

void uLight::getDrawUnitState(u32& type, u32& priority) const {
    type = (~mBound) & 1u;
    priority = (~mPriority) & 255u;
}

void uLight::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
        MtOBB obb;
        if (this->getLimitRangeOBB(&obb)) {
    // workaround
            obb.coord.m[3] = MtVector4(obb.coord.m[3].x + offset.x, obb.coord.m[3].y + offset.y, obb.coord.m[3].z + offset.z, obb.coord.m[3].w + 0.0f);
        }
}

MtObject* uLight::cHardwareDispCtrlLight::MyDTI::newInstance() const {
    return new (16u) uLight::cHardwareDispCtrlLight;
}

void* uLight::cHardwareDispCtrlLight::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uLight::cHardwareDispCtrlLight::DTI)->memAlloc(sz, align, uLight::cHardwareDispCtrlLight::DTI.mID);
}

void uLight::cHardwareDispCtrlLight::update() {
    bool t0 = (sScene::mpInstance)->mLightRestrictPS4;
    bool t1 = (sScene::mpInstance)->mLightRestrictPC;
    if ((sScene::mpInstance)->mLightRestrictPS3) {
        mHard = 0;
    }
    if (t0) {
        mHard = 1;
    }
    if (t1) {
        mHard = 2;
    }
    this->cUnit::cHardwareDispCtrl::update();
}

MtObject* uInfiniteLight::MyDTI::newInstance() const {
    return new (16u) uInfiniteLight;
}

void* uInfiniteLight::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uInfiniteLight::DTI)->memAlloc(sz, align, uInfiniteLight::DTI.mID);
}

void uInfiniteLight::usage() {
}

uInfiniteLight::uInfiniteLight() {
    mDir = MtVector3::AxisZ;
    mType = TYPE_INFINITE;
    mAttr = ATTR_PERPIXEL;
}

uInfiniteLight::~uInfiniteLight() {
}

void uInfiniteLight::createProperty(MtPropertyList& s) {
    this->uLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup0", &mShadowAtten.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup1", &mShadowAtten.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDir", &mDir, 0u, 0u);
}

void uInfiniteLight::moveAfter() {
    MtVector3 color = mColor;
    if (mAttr & ATTR_SUBTRACT) {
        color = -color;
    }
    uLight::DYNAMIC_LIGHT_PARAM* pparam = &mLightParam[mWbFlag];
    pparam->LightColor = color;
    pparam->LightPos = MtVector3(0.0f, 0.0f, 0.0f);
    if (mAttr & ATTR_VIEWCOORD) {
        uCamera* pCam = sCamera::getInstance()->getCamera(static_cast<sCamera::VIEWPORT_NO>(0));
        if (pCam != nullptr) {
            // workaround
            MtFloat3& t0 = pparam->LightDir;
            const MtMatrix& t1 = pCam->getViewMat();
            t0 = MtVector3(mDir.x * t1.m[0].x + mDir.y * t1.m[0].y + mDir.z * t1.m[0].z,
                           mDir.x * t1.m[1].x + mDir.y * t1.m[1].y + mDir.z * t1.m[1].z,
                           mDir.x * t1.m[2].x + mDir.y * t1.m[2].y + mDir.z * t1.m[2].z);
        } else {
            pparam->LightDir = mDir;
        }
    } else {
        pparam->LightDir = mDir;
    }
    const MtFloat2 atten = getShadowAtten();
    pparam->LightMask0 = atten.x;
    pparam->LightMask1 = atten.y;
    pparam->LightBalance = mBalance + 1.0f;
    if (mAttr & ATTR_SH) {
        mLightFunction = 0;
        mApproxLightFunction = 0;
    } else {
        pparam->LightColor = color * (1.0f - __builtin_fabsf(mBalance) * 0.5f);
        mLightFunction = 0x705ce542;
        uLight::DYNAMIC_LIGHT_PARAM* p_approx_param = &mApproxLightParam[mWbFlag];
        // workaround
        typedef uLight::DYNAMIC_LIGHT_PARAM __attribute__((aligned(16))) aligned_param;
        memcpy(reinterpret_cast<aligned_param*>(p_approx_param), reinterpret_cast<const aligned_param*>(pparam), sizeof(aligned_param));
        p_approx_param->LightPos = MtVector3(pparam->LightDir.x * 1.0e+9f, pparam->LightDir.y * 1.0e+9f, pparam->LightDir.z * 1.0e+9f);
        p_approx_param->LightAttn = MtFloat4(0.0f, 0.0f, -8.0f, 1.0f);
        p_approx_param->LightAttn2 = MtFloat4(1.0f, 0.0f, 0.0f, 0.0f);
        switch (mMode) {
        case MODE_SPECULAR:
            p_approx_param->LightColor = mColor * 0.5f;
            p_approx_param->LightBalance = 0.0f;
            break;
        case MODE_DIFFUSE:
            p_approx_param->LightColor = mColor * 0.5f;
            p_approx_param->LightBalance = 2.0f;
            break;
        case MODE_BALANCE: {
            const f32 approx_balance = mBalance;
            p_approx_param->LightColor = mColor * (1.0f - __builtin_fabsf(approx_balance) * 0.5f);
            p_approx_param->LightBalance = approx_balance + 1.0f;
            break;
        }
        default: {
            const MtVector3 approx_color = mColor;
            p_approx_param->LightColor = approx_color;
            p_approx_param->LightBalance = 1.0f;
            break;
        }
        }
        mApproxLightFunction = 0x32cdf552;
    }
    uLight::moveAfter();
}

MtUI* uInfiniteLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

bool uInfiniteLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    MtSH::setDirectionalLight(mDir, mColor, pfactor->r[0], pfactor->g[0], pfactor->b[0]);
    return true;
}

void uInfiniteLight::setState(cDraw* pdraw, u32 slot, bool approx_enable) {
    if (slot <= 1u) {
        this->uLight::setState(pdraw, slot, approx_enable);
    }
}

bool uLight::getBoundary(MtSphere* pdst) {
    if ((mBound & 1u) != 0) {
        pdst->pos.x = mBoundingSphere.pos.x;
        pdst->pos.y = mBoundingSphere.pos.y;
        pdst->pos.z = mBoundingSphere.pos.z;
        pdst->r = mBoundingSphere.r;
        return true;
    } else {
        return false;
    }
}

MtObject* uAmbientLight::MyDTI::newInstance() const {
    return new (16u) uAmbientLight;
}

uAmbientLight::~uAmbientLight() {
    if (mpEnvCubeTexture != nullptr) {
        mpEnvCubeTexture->release();
        mpEnvCubeTexture = nullptr;
    }
}

void uAmbientLight::createProperty(MtPropertyList& s) {
    this->uLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpEnvCubeTexture", "resource", static_cast<void*>(&mpEnvCubeTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightMapAtten", &mLightMapAtten, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnvMapAtten", &mEnvMapAtten, 0u, 0u);
}

void uAmbientLight::moveAfter() {
}

MtUI* uAmbientLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uAmbientLight::getDrawUnitState(u32& type, u32& priority) const {
    type = 3;
    priority = (~mPriority) & 255u;
}

bool uAmbientLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    return true;
}

MtObject* uPointLight::MyDTI::newInstance() const {
    return new (16u) uPointLight;
}

void uPointLight::usage() {
}

uPointLight::uPointLight() {
    mPos = MtVector3::Zero;
    mWPos = MtVector3::Zero;
    mStart = 100.0f;
    mEnd = 3000.0f;
    mType = TYPE_POINT;
    mAttr = ATTR_PERPIXEL | ATTR_RANGE;
    mpParent = nullptr;
    mParentNo = -1;
    mBound = true;
    mProjectionAngle = MtVector3::Zero;
    mRangeOBB = MtOBB(MtVector3(200.0f, 200.0f, 200.0f), MtMatrix::Identity);
}

uPointLight::~uPointLight() {
}

void uPointLight::createProperty(MtPropertyList& s) {
    this->uLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup0", &mShadowAtten.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup1", &mShadowAtten.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpProjectionTexture", "resource", static_cast<void*>(&mpProjectionTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mProjectionAngle", &mProjectionAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "LimitRangeEnable", reinterpret_cast<MT_MFUNC>(&::uLight::isLimitRangeEnable), reinterpret_cast<MT_MFUNC>(&::uLight::setLimitRangeEnable), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB", &mRangeOBB, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB.extent", &mRangeOBB.extent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB.coord", &mRangeOBB.coord, 0u, 0u);
}

void uLight::setLimitRangeEnable(bool enable) {
    mAttr = !enable ? ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 72)) & 127u) : (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 72)) & 127u) + 128u);
}

void uPointLight::moveAfter() {
    if (mpParent != nullptr && !mpParent->isEnable()) {
        mpParent = nullptr;
    }
    mWPos = mPos;
    if (mpParent != nullptr) {
        mWPos = mWPos.transform(mpParent->getWorldMatrix(mParentNo));
    }
    mBoundingBox = MtAABB(mWPos - mEnd, mWPos + mEnd);
    mBoundingSphere = MtSphere(mWPos, mEnd);
    MtVector3 color = mColor;
    if (mAttr & ATTR_SUBTRACT) {
        color = -color;
    }
    uLight::DYNAMIC_LIGHT_PARAM* pparam = &mLightParam[mWbFlag];
    pparam->LightColor = color;
    pparam->LightPos = mWPos;
    pparam->LightAttn = MtFloat4(mStart, 1.0f / (mEnd - mStart), -8.0f, 1.0f);
    const MtFloat2 atten = getShadowAtten();
    pparam->LightMask0 = atten.x;
    pparam->LightMask1 = atten.y;
    pparam->LightBalance = mBalance + 1.0f;
    MtMatrix rot;
    rot.setRotateZXY(mProjectionAngle);
    pparam->ProjMat = rot;
    if (mAttr & ATTR_SH) {
        mLightFunction = 0;
        mApproxLightFunction = 0;
    } else {
        pparam->LightColor = color * (1.0f - __builtin_fabsf(mBalance) * 0.5f);
        bool enableRange = (mAttr & ATTR_OBB_RANGE) != 0;
        mLightFunction = enableRange ? 0xfcde254a : 0xcce50546;
        uLight::DYNAMIC_LIGHT_PARAM* p_approx_param = &mApproxLightParam[mWbFlag];
        // workaround
        typedef uLight::DYNAMIC_LIGHT_PARAM __attribute__((aligned(16))) aligned_param;
        memcpy(reinterpret_cast<aligned_param*>(p_approx_param), reinterpret_cast<const aligned_param*>(pparam), sizeof(aligned_param));
        p_approx_param->LightDir = MtFloat3::Zero;
        p_approx_param->LightAttn2 = MtFloat4(1.0f, 0.0f, 0.0f, 0.0f);
        switch (mMode) {
        case MODE_SPECULAR:
            p_approx_param->LightColor = mColor * 0.5f;
            p_approx_param->LightBalance = 0.0f;
            break;
        case MODE_DIFFUSE:
            p_approx_param->LightColor = mColor * 0.5f;
            p_approx_param->LightBalance = 2.0f;
            break;
        case MODE_BALANCE: {
            const f32 approx_balance = mBalance;
            p_approx_param->LightColor = mColor * (1.0f - __builtin_fabsf(approx_balance) * 0.5f);
            p_approx_param->LightBalance = approx_balance + 1.0f;
            break;
        }
        default: {
            const MtVector3 approx_color = mColor;
            p_approx_param->LightColor = approx_color;
            p_approx_param->LightBalance = 1.0f;
            break;
        }
        }
        mApproxLightFunction = 0x32cdf552;
    }
    uLight::moveAfter();
}

MtUI* uPointLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uPointLight::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    MtOBB t1;
    if (this->getLimitRangeOBB(&t1)) {
        // workaround
        t1.coord.m[3] = MtVector4(t1.coord.m[3].x + offset.x, t1.coord.m[3].y + offset.y, t1.coord.m[3].z + offset.z, t1.coord.m[3].w + 0.0f);
    }
    if (mpParent == nullptr) {
        mPos.x += offset.x;
        mPos.y += offset.y;
        mPos.z += offset.z;
    }
}

bool uPointLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    MtVector3 dir = mWPos - sphere.getPosFast();
    f32 dist = dir.length();
    if (dist < 1.1920929e-07f) {
        dir = MtVector3::AxisX;
    }
    dir = dir.normalize();
    dist -= sphere.r;
    if (dist > mEnd) {
        return false;
    }
    f32 atn = (dist < mStart) ? 1.0f : 1.0f - (dist - mStart) / (mEnd - mStart);
    if (atn < 0.0f) {
        atn = 0.0f;
    }
    if (atn > 1.0f) {
        atn = 1.0f;
    }
    MtVector3 intensity = mColor * atn;
    MtSH::setDirectionalLight(dir, intensity, pfactor->r[0], pfactor->g[0], pfactor->b[0]);
    return true;
}

bool uPointLight::getLimitRangeOBB(MtOBB* obb) const {
    if ((mAttr & 128u) != 0) {
        if (obb != nullptr) {
            obb->extent.x = mRangeOBB.extent.x;
            obb->extent.y = mRangeOBB.extent.y;
            obb->extent.z = mRangeOBB.extent.z;
            obb->extent.pad_ = 0.0f;
            obb->coord.m[0].x = mRangeOBB.coord.m[0].x;
            obb->coord.m[0].y = mRangeOBB.coord.m[0].y;
            obb->coord.m[0].z = mRangeOBB.coord.m[0].z;
            obb->coord.m[0].w = mRangeOBB.coord.m[0].w;
            obb->coord.m[1] = mRangeOBB.coord.m[1];
            obb->coord.m[2] = mRangeOBB.coord.m[2];
            obb->coord.m[3] = mRangeOBB.coord.m[3];
            return true;
        }
    }
    return false;
}

MtObject* uCapsuleLight::MyDTI::newInstance() const {
    return new (16u) uCapsuleLight;
}

uCapsuleLight::uCapsuleLight() {
    mPos0 = MtVector3::Zero;
    mPos1 = MtVector3::One;
    mWPos0 = MtVector3::Zero;
    mWPos1 = MtVector3::One;
    mStart = 100.0f;
    mEnd = 3000.0f;
    mType = TYPE_CAPSULE;
    mAttr = ATTR_PERPIXEL | ATTR_RANGE;
    mBound = true;
    mpParent = nullptr;
    mParentNo = -1;
}

uCapsuleLight::~uCapsuleLight() {
}

void uCapsuleLight::createProperty(MtPropertyList& s) {
    this->uLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup0", &mShadowAtten.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup1", &mShadowAtten.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos0", &mPos0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos1", &mPos1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
}

__attribute__((weak)) void uCapsuleLight::moveAfter() {
    DDON_STUB("uCapsuleLight::moveAfter")
    /* stub */
}

MtUI* uCapsuleLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uCapsuleLight::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uLight::applyWorldOffset(offset, absolute_offset);
    if (mpParent == nullptr) {
        mPos0.x += offset.x;
        mPos0.y += offset.y;
        mPos0.z += offset.z;
        mPos1.x += offset.x;
        mPos1.y += offset.y;
        mPos1.z += offset.z;
    }
}

bool uCapsuleLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    return false;
}

MtObject* uSpotLight::MyDTI::newInstance() const {
    return new (16u) uSpotLight;
}

void uSpotLight::usage() {
}

uSpotLight::uSpotLight() {
    mPos = MtVector3::Zero;
    mDir = MtVector3::AxisZ;
    mStart = 100.0f;
    mEnd = 3000.0f;
    mCone = 30.0f;
    mSpread = 10.0f;
    mWPos = MtVector3::Zero;
    mWDir = MtVector3::AxisZ;
    mType = TYPE_SPOT;
    mAttr = ATTR_PERPIXEL | ATTR_RANGE;
    mBound = true;
    mTargetPos = MtVector3::AxisZ;
    mTargetMode = false;
    mpParent = nullptr;
    mParentNo = -1;
    mpTarget = nullptr;
    mTargetNo = -1;
    mProjectionWrap = 1.0f;
    mFalloff = 1.0f;
    mRangeOBB = MtOBB(MtVector3(200.0f, 200.0f, 200.0f), MtMatrix::Identity);
}

uSpotLight::~uSpotLight() {
}

void uSpotLight::createProperty(MtPropertyList& s) {
    this->uLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup0", &mShadowAtten.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup1", &mShadowAtten.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDir", &mDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetPos", &mTargetPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetMode", &mTargetMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTarget", reinterpret_cast<MtObject* *>(&mpTarget), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetNo", &mTargetNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCone", &mCone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpread", &mSpread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFalloff", &mFalloff, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpProjectionTexture", "resource", static_cast<void*>(&mpProjectionTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mProjectionWrap", &mProjectionWrap, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "LimitRangeEnable", reinterpret_cast<MT_MFUNC>(&::uLight::isLimitRangeEnable), reinterpret_cast<MT_MFUNC>(&::uLight::setLimitRangeEnable), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB", &mRangeOBB, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB.extent", &mRangeOBB.extent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRangeOBB.coord", &mRangeOBB.coord, 0u, 0u);
}

void uSpotLight::moveAfter() {
    if (mpParent != nullptr && !mpParent->isEnable()) {
        mpParent = nullptr;
    }
    if (mpTarget != nullptr && !mpTarget->isEnable()) {
        mpTarget = nullptr;
    }
    mWPos = mPos;
    if (mpParent != nullptr) {
        mWPos = mWPos.transform(mpParent->getWorldMatrix(mParentNo));
    }
    MtVector3 tgt = mWPos;
    if (mTargetMode) {
        MtVector3 pos = mTargetPos;
        if (mpTarget != nullptr) {
            pos = pos.transform(mpTarget->getWorldMatrix(mTargetNo));
        }
        mWDir = (pos - tgt).normalize();
    } else {
        mWDir = mDir;
        if (mpParent != nullptr) {
            mWDir = mWDir.transformNormal(mpParent->getWorldMatrix(mParentNo)).normalize();
        }
    }
    f32 tt = tanf(mCone * 0.5f * 0.0174532942f);
    f32 r = sqrtf(tt * tt + 0.25f) * mEnd;
    mBoundingSphere = MtSphere(mWPos + mWDir * (mEnd * 0.5f), r);
    mBoundingBox = MtAABB(mBoundingSphere.getPos() - r, mBoundingSphere.getPos() + r);
    MtVector3 color = mColor;
    if (mAttr & ATTR_SUBTRACT) {
        color = -color;
    }
    f32 outerCone = mCone * 0.5f * 0.0174532942f;
    f32 innerCone = (mCone - mSpread) * 0.5f * 0.0174532942f;
    f32 d = cosf(innerCone) - cosf(outerCone);
    uLight::DYNAMIC_LIGHT_PARAM* pparam = &mLightParam[mWbFlag];
    pparam->LightColor = color;
    pparam->LightPos = mWPos;
    pparam->LightDir = mWDir;
    pparam->LightAttn = MtFloat4(mStart, 1.0f / (mEnd - mStart), cosf(outerCone), 1.0f / (d < 1.1920929e-07f ? 1.1920929e-07f : d));
    pparam->LightAttn2 = MtFloat4(mFalloff, 0.0f, 0.0f, 0.0f);
    const MtFloat2 atten = getShadowAtten();
    pparam->LightMask0 = atten.x;
    pparam->LightMask1 = atten.y;
    pparam->LightBalance = mBalance + 1.0f;
    if (mpProjectionTexture != nullptr) {
        MtMatrix view, proj, tex;
        view.setLookAtRH(mWPos, mWPos + mWDir, MtVector3::AxisY);
        proj.setPerspectiveFovRH(10.0f, mEnd, mCone * 0.0174532942f, 1.0f);
        tex = MtMatrix::Identity;
        tex.m[0].x = mProjectionWrap * 0.5f;
        tex.m[1].y = mProjectionWrap * -0.5f;
        tex.m[3].x = 0.5f;
        tex.m[3].y = 0.5f;
        pparam->ProjMat = view * proj * tex;
    } else {
        pparam->ProjMat = MtMatrix::Identity;
    }
    if (mAttr & ATTR_SH) {
        mLightFunction = 0;
        mApproxLightFunction = 0;
    } else {
        bool enableRange = isLimitRangeEnable();
        pparam->LightColor = color * (1.0f - __builtin_fabsf(mBalance) * 0.5f);
        mLightFunction = enableRange ? 0x32cdf552 : 0x5334954e;
        switch (mMode) {
        case MODE_SPECULAR:
            mLightFunction = enableRange ? 0xa0fcf554 : 0x513bb550;
            break;
        case MODE_DIFFUSE:
            mLightFunction = enableRange ? 0x98b59553 : 0x6967c54f;
            break;
        case MODE_BALANCE:
            pparam->LightColor = color * (1.0f - __builtin_fabsf(mBalance) * 0.5f);
            mLightFunction = enableRange ? 0x32cdf552 : 0x5334954e;
            break;
        default:
            mLightFunction = enableRange ? 0x2232d551 : 0xafb7854d;
            break;
        }
        uLight::DYNAMIC_LIGHT_PARAM* p_approx_param = &mApproxLightParam[mWbFlag];
        // workaround
        typedef uLight::DYNAMIC_LIGHT_PARAM __attribute__((aligned(16))) aligned_param;
        memcpy(reinterpret_cast<aligned_param*>(p_approx_param), reinterpret_cast<const aligned_param*>(pparam), sizeof(aligned_param));
        setBalanceSimulatedLightParam(p_approx_param);
        mApproxLightFunction = 0x32cdf552;
    }
    uLight::moveAfter();
}

MtUI* uSpotLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uSpotLight::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uLight::applyWorldOffset(offset, absolute_offset);
    if (mpParent == nullptr) {
        mPos.x += offset.x;
        mPos.y += offset.y;
        mPos.z += offset.z;
    }
    mTargetPos.x += offset.x;
    mTargetPos.y += offset.y;
    mTargetPos.z += offset.z;
}

bool uSpotLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    MtVector3 dir = sphere.getPosFast() - mWPos;
    f32 dist = dir.length();
    dir = dir.normalize();
    dist -= sphere.r;
    if (dist > mEnd) {
        return false;
    }
    f32 a = dir.innerProduct(mWDir);
    f32 astart = cosf((mCone - mSpread) / 180.0f * 3.14159274f * 0.5f);
    f32 aend = cosf(mCone / 180.0f * 3.14159274f * 0.5f);
    if (a < aend) {
        return false;
    }
    f32 atn = (dist < mStart) ? 1.0f : 1.0f - (dist - mStart) / (mEnd - mStart);
    if (a < astart) {
        atn *= 1.0f - (a - astart) / (aend - astart);
    }
    dir = -dir;
    MtVector3 intensity = mColor * atn;
    MtSH::setDirectionalLight(dir, intensity, pfactor->r[0], pfactor->g[0], pfactor->b[0]);
    return true;
}

bool uSpotLight::getLimitRangeOBB(MtOBB* obb) const {
    if ((mAttr & 128u) != 0) {
        if (obb != nullptr) {
            obb->extent.x = mRangeOBB.extent.x;
            obb->extent.y = mRangeOBB.extent.y;
            obb->extent.z = mRangeOBB.extent.z;
            obb->extent.pad_ = 0.0f;
            obb->coord.m[0].x = mRangeOBB.coord.m[0].x;
            obb->coord.m[0].y = mRangeOBB.coord.m[0].y;
            obb->coord.m[0].z = mRangeOBB.coord.m[0].z;
            obb->coord.m[0].w = mRangeOBB.coord.m[0].w;
            obb->coord.m[1] = mRangeOBB.coord.m[1];
            obb->coord.m[2] = mRangeOBB.coord.m[2];
            obb->coord.m[3] = mRangeOBB.coord.m[3];
            return true;
        }
    }
    return false;
}

MtObject* uCuboidLight::MyDTI::newInstance() const {
    return new (16u) uCuboidLight;
}

uCuboidLight::uCuboidLight() {
    mPos = MtVector3(0.0f, 1000.0f, 0.0f);
    mDir = MtVector3::AxisZ;
    mUpDir = MtVector3::AxisY;
    mIncreaseStart = 50.0f;
    mIncreaseEnd = 100.0f;
    mDecreaseStart = 2000.0f;
    mDecreaseEnd = 3000.0f;
    mWidth = 1000.0f;
    mHeight = 1000.0f;
    mSpread = 0.2f;
    mType = TYPE_CUBOID;
    mAttr = ATTR_RANGE;
    mWmat = MtMatrix::Identity;
    mProjectionWrap = 1.0f;
    mBound = true;
}

uCuboidLight::~uCuboidLight() {
}

void uCuboidLight::createProperty(MtPropertyList& s) {
    this->uLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup0", &mShadowAtten.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup1", &mShadowAtten.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDir", &mDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpDir", &mUpDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWidth", &mWidth, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIncreaseStart", &mIncreaseStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIncreaseEnd", &mIncreaseEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDecreaseStart", &mDecreaseStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDecreaseEnd", &mDecreaseEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpread", &mSpread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpProjectionTexture", "resource", static_cast<void*>(&mpProjectionTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mProjectionWrap", &mProjectionWrap, 0u, 0u);
}

MtUI* uCuboidLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

bool uCuboidLight::calcSHFactor(const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    return false;
}

__attribute__((weak)) void uCuboidLight::moveAfter() {
    DDON_STUB("uCuboidLight::moveAfter")
    /* stub */
}

void uCuboidLight::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uLight::applyWorldOffset(offset, absolute_offset);
    mPos += offset;
}

MtObject* uHemiSphereLight::MyDTI::newInstance() const {
    return new (16u) uHemiSphereLight;
}

void* uHemiSphereLight::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uHemiSphereLight::DTI)->memAlloc(sz, align, uHemiSphereLight::DTI.mID);
}

void uHemiSphereLight::usage() {
}

uHemiSphereLight::uHemiSphereLight() {
    mColor = MtVector4::One;
    mRevColor = MtVector3::Zero;
    mDir = MtVector3::AxisY;
    mAttr = ATTR_SH;
}

uHemiSphereLight::~uHemiSphereLight() {
}

void uHemiSphereLight::createProperty(MtPropertyList& s) {
    this->uLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRevColor", &mRevColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDir", &mDir, 0u, 0u);
}

void uHemiSphereLight::move() {
}

MtUI* uHemiSphereLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

bool uHemiSphereLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    MtSH::setHemisphereLight(mDir, mColor, MtVector4(mRevColor, 0.0f), &pfactor->r[0].x, &pfactor->g[0].x, &pfactor->b[0].x);
    return true;
}

MtObject* uCubeMapLight::MyDTI::newInstance() const {
    return new (16u) uCubeMapLight;
}

void uCubeMapLight::usage() {
}

uCubeMapLight::~uCubeMapLight() {
    if (mpCubeMap != nullptr) {
        mpCubeMap->release();
        mpCubeMap = nullptr;
    }
}

void uCubeMapLight::createProperty(MtPropertyList& s) {
    this->uLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpCubeMap", "resource", reinterpret_cast<MT_MFUNC>(&::uCubeMapLight::getCubeMap), reinterpret_cast<MT_MFUNC>(&::uCubeMapLight::setCubeMap), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "FactorR", &mFactor.r[0], 33u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "FactorG", &mFactor.g[0], 33u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "FactorB", &mFactor.b[0], 33u, 3u);
}

rTexture* uCubeMapLight::getCubeMap() {
    return mpCubeMap;
}

void uCubeMapLight::setCubeMap(rTexture* ptex) {
    if (mpCubeMap == ptex) {
        return;
    }
    if (mpCubeMap != nullptr) {
        mpCubeMap->release();
        mpCubeMap = nullptr;
    }
    mpCubeMap = ptex;
    if (mpCubeMap != nullptr) {
        mpCubeMap->addRef();
        memcpy(mFactor.r, mpCubeMap->getSHFactor().r, sizeof(mpCubeMap->getSHFactor().r));
        memcpy(mFactor.g, mpCubeMap->getSHFactor().g, sizeof(mpCubeMap->getSHFactor().g));
        memcpy(mFactor.b, mpCubeMap->getSHFactor().b, sizeof(mpCubeMap->getSHFactor().b));
    }
}

void uCubeMapLight::move() {
}

void uCubeMapLight::sync() {
}

MtUI* uCubeMapLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

bool uCubeMapLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    if (mpCubeMap == nullptr) {
        return false;
    }
    memcpy(pfactor, &mFactor, sizeof(uLight::SHFACTOR));
    for (u32 i = 0; i < 3; i++) {
        pfactor->r[i] *= mColor.x;
        pfactor->g[i] *= mColor.y;
        pfactor->b[i] *= mColor.z;
    }
    return true;
}

MtObject* uPointCubeMapLight::MyDTI::newInstance() const {
    return new (16u) uPointCubeMapLight;
}

uPointCubeMapLight::~uPointCubeMapLight() {
}

void uPointCubeMapLight::createProperty(MtPropertyList& s) {
    this->uCubeMapLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
}

void uPointCubeMapLight::moveAfter() {
    mBoundingBox.minpos.x = mPos.x - mEnd;
    mBoundingBox.minpos.y = mPos.y - mEnd;
    mBoundingBox.minpos.z = mPos.z - mEnd;
    mBoundingBox.minpos.pad_ = 0.0f;
    mBoundingBox.maxpos.x = mEnd + mPos.x;
    mBoundingBox.maxpos.y = mEnd + mPos.y;
    mBoundingBox.maxpos.z = mEnd + mPos.z;
    mBoundingBox.maxpos.pad_ = 0.0f;
    mBoundingSphere.pos.x = mPos.x;
    mBoundingSphere.pos.y = mPos.y;
    mBoundingSphere.pos.z = mPos.z;
    mBoundingSphere.r = mEnd;
    this->uLight::moveAfter();
}

MtUI* uPointCubeMapLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uPointCubeMapLight::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uLight::applyWorldOffset(offset, absolute_offset);
    mPos += offset;
}

bool uPointCubeMapLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    if (mpCubeMap) {
        memcpy(pfactor, &mFactor, sizeof(mFactor));
        for (u32 i = 0; i < 3; ++i) {
            pfactor->r[i] *= mColor.x;
            pfactor->g[i] *= mColor.y;
            pfactor->b[i] *= mColor.z;
        }
        MtVector3 dir = mPos - sphere.getPosFast();
        f32 dist = dir.length();
        dist -= sphere.r;
        if (dist > mEnd) {
            return false;
        }
        f32 atn = (dist < mStart) ? 1.0f : 1.0f - (dist - mStart) / (mEnd - mStart);
        if (atn < 0.0f) {
            atn = 0.0f;
        }
        if (atn > 1.0f) {
            atn = 1.0f;
        }
        for (u32 i = 0; i < 3; ++i) {
            pfactor->r[i] *= atn;
            pfactor->g[i] *= atn;
            pfactor->b[i] *= atn;
        }
        return true;
    }
    return false;
}

MtObject* uCapsuleCubeMapLight::MyDTI::newInstance() const {
    return new (16u) uCapsuleCubeMapLight;
}

uCapsuleCubeMapLight::~uCapsuleCubeMapLight() {
}

void uCapsuleCubeMapLight::createProperty(MtPropertyList& s) {
    this->uCubeMapLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPosA", &mPosA, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPosB", &mPosB, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
}

void uCapsuleCubeMapLight::moveAfter() {
    mBoundingBox.minpos.x = (!(mPosB.x > mPosA.x) ? mPosB.x : mPosA.x) - mEnd;
    mBoundingBox.minpos.y = (!(mPosB.y > mPosA.y) ? mPosB.y : mPosA.y) - mEnd;
    mBoundingBox.minpos.z = (!(mPosB.z > mPosA.z) ? mPosB.z : mPosA.z) - mEnd;
    mBoundingBox.minpos.pad_ = 0.0f;
    mBoundingBox.maxpos.x = mEnd + (!(mPosA.x > mPosB.x) ? mPosB.x : mPosA.x);
    mBoundingBox.maxpos.y = mEnd + (!(mPosA.y > mPosB.y) ? mPosB.y : mPosA.y);
    mBoundingBox.maxpos.z = mEnd + (!(mPosA.z > mPosB.z) ? mPosB.z : mPosA.z);
    mBoundingBox.maxpos.pad_ = 0.0f;
    mBoundingSphere.pos.x = 0.5f * ((mEnd + (!(mPosA.x > mPosB.x) ? mPosB.x : mPosA.x)) + ((!(mPosB.x > mPosA.x) ? mPosB.x : mPosA.x) - mEnd));
    mBoundingSphere.pos.y = 0.5f * ((mEnd + (!(mPosA.y > mPosB.y) ? mPosB.y : mPosA.y)) + ((!(mPosB.y > mPosA.y) ? mPosB.y : mPosA.y) - mEnd));
    mBoundingSphere.pos.z = 0.5f * ((mEnd + (!(mPosA.z > mPosB.z) ? mPosB.z : mPosA.z)) + ((!(mPosB.z > mPosA.z) ? mPosB.z : mPosA.z) - mEnd));
    mBoundingSphere.r = __builtin_sqrtf(((((0.5f * ((mEnd + (!(mPosA.x > mPosB.x) ? mPosB.x : mPosA.x)) + ((!(mPosB.x > mPosA.x) ? mPosB.x : mPosA.x) - mEnd))) - ((!(mPosB.x > mPosA.x) ? mPosB.x : mPosA.x) - mEnd)) * ((0.5f * ((mEnd + (!(mPosA.x > mPosB.x) ? mPosB.x : mPosA.x)) + ((!(mPosB.x > mPosA.x) ? mPosB.x : mPosA.x) - mEnd))) - ((!(mPosB.x > mPosA.x) ? mPosB.x : mPosA.x) - mEnd))) + (((0.5f * ((mEnd + (!(mPosA.y > mPosB.y) ? mPosB.y : mPosA.y)) + ((!(mPosB.y > mPosA.y) ? mPosB.y : mPosA.y) - mEnd))) - ((!(mPosB.y > mPosA.y) ? mPosB.y : mPosA.y) - mEnd)) * ((0.5f * ((mEnd + (!(mPosA.y > mPosB.y) ? mPosB.y : mPosA.y)) + ((!(mPosB.y > mPosA.y) ? mPosB.y : mPosA.y) - mEnd))) - ((!(mPosB.y > mPosA.y) ? mPosB.y : mPosA.y) - mEnd)))) + (((0.5f * ((mEnd + (!(mPosA.z > mPosB.z) ? mPosB.z : mPosA.z)) + ((!(mPosB.z > mPosA.z) ? mPosB.z : mPosA.z) - mEnd))) - ((!(mPosB.z > mPosA.z) ? mPosB.z : mPosA.z) - mEnd)) * ((0.5f * ((mEnd + (!(mPosA.z > mPosB.z) ? mPosB.z : mPosA.z)) + ((!(mPosB.z > mPosA.z) ? mPosB.z : mPosA.z) - mEnd))) - ((!(mPosB.z > mPosA.z) ? mPosB.z : mPosA.z) - mEnd))));
    this->uLight::moveAfter();
}

MtUI* uCapsuleCubeMapLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uCapsuleCubeMapLight::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uLight::applyWorldOffset(offset, absolute_offset);
    mPosA += offset;
    mPosB += offset;
}

bool uCapsuleCubeMapLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    if (!uCubeMapLight::getSHFactor(pdraw, sphere, pfactor)) {
        return false;
    }
    MtLineSegment line_seg(mPosA, mPosB);
    f32 dist = sqrtf(MtCollision::sqrDistance(line_seg, sphere.pos, nullptr));
    dist -= sphere.r;
    if (dist > mEnd) {
        return false;
    }
    f32 atn = (dist < mStart) ? 1.0f : (1.0f - (dist - mStart) / (mEnd - mStart));
    if (atn < 0.0f) {
        atn = 0.0f;
    }
    if (atn > 1.0f) {
        atn = 1.0f;
    }
    for (u32 i = 0; i < 3; ++i) {
        pfactor->r[i] *= atn;
        pfactor->g[i] *= atn;
        pfactor->b[i] *= atn;
    }
    return true;
}

MtObject* uCuboidCubeMapLight::MyDTI::newInstance() const {
    return new (16u) uCuboidCubeMapLight;
}

uCuboidCubeMapLight::~uCuboidCubeMapLight() {
}

void uCuboidCubeMapLight::createProperty(MtPropertyList& s) {
    this->uCubeMapLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCenter", &mCenter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mAngle", reinterpret_cast<MT_MFUNC>(&::uCuboidCubeMapLight::getAngle), reinterpret_cast<MT_MFUNC>(&::uCuboidCubeMapLight::setAngle), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mQuat", &mQuat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTopFace", &mTopFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBottomFace", &mBottomFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrontFace", &mFrontFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBackFace", &mBackFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLeftFace", &mLeftFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRightFace", &mRightFace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Adjust center", static_cast<MT_MFUNC>(&::uCuboidCubeMapLight::adjustCenter), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDecayStart", &mDecayStart, 0u, 0u);
}

MtVector3 uCuboidCubeMapLight::getAngle() const {
    MtMatrix mat;
    mat.setRotateQuaternion(mQuat);
    return mat.eulerAngleZXY();
}

void uCuboidCubeMapLight::setAngle(const MtVector3& ang) {
    MtMatrix mat;
    mat.setRotateZXY(ang);
    mQuat.setRotationMatrix(mat);
    if (mQuat.w < 0.0f) {
        mQuat *= -1.0f;
    }
}

void uCuboidCubeMapLight::adjustCenter() {
    MtVector3 scale = MtVector3(mLeftFace + mRightFace, mTopFace + mBottomFace, mFrontFace + mBackFace) * 0.5f;
    MtMatrix rotation(mQuat);
    MtVector3 shift = MtVector3(mRightFace - mLeftFace, mTopFace - mBottomFace, mBackFace - mFrontFace) * 0.5f;
    mCenter = mCenter + MtVector3(rotation.m[0] * shift.x) + MtVector3(rotation.m[1] * shift.y) + MtVector3(rotation.m[2] * shift.z);
    mTopFace = mBottomFace = scale.y;
    mFrontFace = mBackFace = scale.z;
    mRightFace = mLeftFace = scale.x;
}

MtUI* uCuboidCubeMapLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uCuboidCubeMapLight::moveAfter() {
    DDON_STUB("uCuboidCubeMapLight::moveAfter")
    /* stub */
}

void uCuboidCubeMapLight::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uLight::applyWorldOffset(offset, absolute_offset);
    mCenter += offset;
}

bool uCuboidCubeMapLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    if (mpCubeMap) {
        memcpy(pfactor, &mFactor, sizeof(mFactor));
        for (u32 i = 0; i < 3; ++i) {
            pfactor->r[i] *= mColor.x;
            pfactor->g[i] *= mColor.y;
            pfactor->b[i] *= mColor.z;
        }
        MtVector3 pos = sphere.getPosFast().transform(mIWmat);
        pos = pos.abs();
        pos = pos.minimize(MtVector3::One);
        MtVector3 atn_v = pos - mDecayStart;
        atn_v = MtVector3::One - atn_v.maximize(MtVector3::Zero) * mInvDecay;
        f32 atn = atn_v.x * atn_v.y * atn_v.z;
        for (u32 i = 0; i < 3; ++i) {
            pfactor->r[i] *= atn;
            pfactor->g[i] *= atn;
            pfactor->b[i] *= atn;
        }
        return true;
    }
    return false;
}

MtObject* uBackLight::MyDTI::newInstance() const {
    return new (16u) uBackLight;
}

uBackLight::~uBackLight() {
}

void uBackLight::createProperty(MtPropertyList& s) {
    this->uLight::createProperty(s);
}

void uBackLight::move() {
}

MtUI* uBackLight::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

bool uBackLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    const MtMatrix& matView = pdraw->getViewMat();
    MtVector3 dir(-matView.m[0].z, -matView.m[1].z, -matView.m[2].z);
    MtSH::setDirectionalLight(dir, mColor, pfactor->r[0], pfactor->g[0], pfactor->b[0]);
    return true;
}

const MtDTI& uLight::cHardwareDispCtrlLight::getDTI() const {
    return uLight::cHardwareDispCtrlLight::DTI;
}

const MtDTI& uLight::getDTI() const {
    return uLight::DTI;
}

cUnit::cHardwareDispCtrl* uLight::createHardwareDispCtrl() {
    return new (16u) cHardwareDispCtrlLight(this);
}

void uPointLight::setLimitRangeOBB(const MtOBB& obb) {
    mRangeOBB.extent.x = obb.extent.x;
    mRangeOBB.extent.y = obb.extent.y;
    mRangeOBB.extent.z = obb.extent.z;
    mRangeOBB.extent.pad_ = 0.0f;
    mRangeOBB.coord.m[0].x = obb.coord.m[0].x;
    mRangeOBB.coord.m[0].y = obb.coord.m[0].y;
    mRangeOBB.coord.m[0].z = obb.coord.m[0].z;
    mRangeOBB.coord.m[0].w = obb.coord.m[0].w;
    mRangeOBB.coord.m[1] = obb.coord.m[1];
    mRangeOBB.coord.m[2] = obb.coord.m[2];
    mRangeOBB.coord.m[3] = obb.coord.m[3];
}

bool uLight::getSHFactor(cDraw* pdraw, const MtSphere& sphere, uLight::SHFACTOR* pfactor) const {
    return false;
}

bool uLight::getLimitRangeOBB(MtOBB* obb) const {
    return false;
}

const MtDTI& uInfiniteLight::getDTI() const {
    return uInfiniteLight::DTI;
}

const MtDTI& uAmbientLight::getDTI() const {
    return uAmbientLight::DTI;
}

const MtDTI& uPointLight::getDTI() const {
    return uPointLight::DTI;
}

const MtDTI& uCapsuleLight::getDTI() const {
    return uCapsuleLight::DTI;
}

const MtDTI& uSpotLight::getDTI() const {
    return uSpotLight::DTI;
}

void uSpotLight::setLimitRangeOBB(const MtOBB& obb) {
    mRangeOBB.extent.x = obb.extent.x;
    mRangeOBB.extent.y = obb.extent.y;
    mRangeOBB.extent.z = obb.extent.z;
    mRangeOBB.extent.pad_ = 0.0f;
    mRangeOBB.coord.m[0].x = obb.coord.m[0].x;
    mRangeOBB.coord.m[0].y = obb.coord.m[0].y;
    mRangeOBB.coord.m[0].z = obb.coord.m[0].z;
    mRangeOBB.coord.m[0].w = obb.coord.m[0].w;
    mRangeOBB.coord.m[1] = obb.coord.m[1];
    mRangeOBB.coord.m[2] = obb.coord.m[2];
    mRangeOBB.coord.m[3] = obb.coord.m[3];
}

const MtDTI& uCuboidLight::getDTI() const {
    return uCuboidLight::DTI;
}

const MtDTI& uHemiSphereLight::getDTI() const {
    return uHemiSphereLight::DTI;
}

const MtDTI& uCubeMapLight::getDTI() const {
    return uCubeMapLight::DTI;
}

const MtDTI& uPointCubeMapLight::getDTI() const {
    return uPointCubeMapLight::DTI;
}

const MtDTI& uCapsuleCubeMapLight::getDTI() const {
    return uCapsuleCubeMapLight::DTI;
}

const MtDTI& uCuboidCubeMapLight::getDTI() const {
    return uCuboidCubeMapLight::DTI;
}

const MtDTI& uBackLight::getDTI() const {
    return uBackLight::DTI;
}

inline uLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLight::MyDTI uLight::DTI("uLight", &::cUnit::DTI, 992ul, 0u, 1u);

inline uLight::cHardwareDispCtrlLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uLight::cHardwareDispCtrlLight::MyDTI uLight::cHardwareDispCtrlLight::DTI("uLight::cHardwareDispCtrlLight", &::cUnit::cHardwareDispCtrl::DTI, 32ul, 0u, 0u);

inline uInfiniteLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uInfiniteLight::MyDTI uInfiniteLight::DTI("uInfiniteLight", &::uLight::DTI, 1008ul, 0u, 0u);

inline uAmbientLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAmbientLight::MyDTI uAmbientLight::DTI("uAmbientLight", &::uLight::DTI, 1008ul, 0u, 0u);

inline uPointLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPointLight::MyDTI uPointLight::DTI("uPointLight", &::uLight::DTI, 1152ul, 0u, 0u);

inline uCapsuleLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCapsuleLight::MyDTI uCapsuleLight::DTI("uCapsuleLight", &::uLight::DTI, 1088ul, 0u, 0u);

inline uSpotLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSpotLight::MyDTI uSpotLight::DTI("uSpotLight", &::uLight::DTI, 1216ul, 0u, 0u);

inline uCuboidLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCuboidLight::MyDTI uCuboidLight::DTI("uCuboidLight", &::uLight::DTI, 1136ul, 0u, 0u);

inline uHemiSphereLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHemiSphereLight::MyDTI uHemiSphereLight::DTI("uHemiSphereLight", &::uLight::DTI, 1024ul, 0u, 0u);

inline uCubeMapLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCubeMapLight::MyDTI uCubeMapLight::DTI("uCubeMapLight", &::uLight::DTI, 1152ul, 0u, 0u);

inline uPointCubeMapLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uPointCubeMapLight::MyDTI uPointCubeMapLight::DTI("uPointCubeMapLight", &::uCubeMapLight::DTI, 1184ul, 0u, 0u);

inline uCapsuleCubeMapLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCapsuleCubeMapLight::MyDTI uCapsuleCubeMapLight::DTI("uCapsuleCubeMapLight", &::uCubeMapLight::DTI, 1200ul, 0u, 0u);

inline uCuboidCubeMapLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCuboidCubeMapLight::MyDTI uCuboidCubeMapLight::DTI("uCuboidCubeMapLight", &::uCubeMapLight::DTI, 1424ul, 0u, 0u);

inline uBackLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBackLight::MyDTI uBackLight::DTI("uBackLight", &::uLight::DTI, 1136ul, 0u, 0u);

inline void* uAmbientLight::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uAmbientLight::DTI)->memAlloc(sz, align, ::uAmbientLight::DTI.getID());
}

inline uAmbientLight::uAmbientLight() {
    // unproven
    mType = TYPE_AMBIENT;
    mLightMapAtten = 1.0f;
    mEnvMapAtten = 0.75f;
    mColor = MtVector4::Zero;
    mpEnvCubeTexture = static_cast<rTexture*>(sResource::getInstance()->create(rTexture::DTI, "system\\texture\\DefaultCube_CM", sResource::MODE_BLOCKING));
}

inline void* uBackLight::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uBackLight::DTI)->memAlloc(sz, align, ::uBackLight::DTI.getID());
}

inline uBackLight::uBackLight() {
    // unproven
    mAttr = ATTR_SH;
}

inline void* uCapsuleCubeMapLight::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCapsuleCubeMapLight::DTI)->memAlloc(sz, align, ::uCapsuleCubeMapLight::DTI.getID());
}

inline uCapsuleCubeMapLight::uCapsuleCubeMapLight() {
    // unproven
    mPosA = MtVector3::Zero;
    mPosB = MtVector3::Zero;
    mStart = 100.0f;
    mEnd = 3000.0f;
    mBound = true;
}

inline void* uCubeMapLight::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCubeMapLight::DTI)->memAlloc(sz, align, ::uCubeMapLight::DTI.getID());
}

inline uCubeMapLight::uCubeMapLight() {
    // unproven
    mpCubeMap = nullptr;
    mAttr = ATTR_SH;
}

inline void uLight::setBalanceSimulatedLightParam(uLight::DYNAMIC_LIGHT_PARAM* pparam) {
    switch (mMode) {
    case MODE_SPECULAR:
        pparam->LightColor = mColor * 0.5f;
        pparam->LightBalance = 0.0f;
        break;
    case MODE_DIFFUSE:
        pparam->LightColor = mColor * 0.5f;
        pparam->LightBalance = 2.0f;
        break;
    case MODE_BALANCE: {
        const f32 balance = mBalance;
        pparam->LightColor = mColor * (1.0f - __builtin_fabsf(balance) * 0.5f);
        pparam->LightBalance = balance + 1.0f;
        break;
    }
    default: {
        const MtVector3 color = mColor;
        pparam->LightColor = color;
        pparam->LightBalance = 1.0f;
        break;
    }
    }
}

inline uLight::uLight() {
    // unproven
    sScene::getInstance()->attach(this);
    setDrawMode(0);
    mColor = MtVector3(1.0f, 1.0f, 1.0f);
    mAttr = 0;
    mType = TYPE_NONE;
    mGroup = GROUP_0;
    mShadowAtten = MtFloat2(1.0f, 0.0f);
    mPriority = 127;
    mBalance = 0.0f;
    mBoundingBox = MtAABB::Zero;
    mBoundingSphere = MtSphere(MtVector3::Zero, 0.0f);
    mMode = MODE_DEFAULT;
    memset(mLightParam, 0, sizeof(mLightParam));
    memset(mApproxLightParam, 0, sizeof(mApproxLightParam));
    mLightFunction = 0;
    mApproxLightFunction = 0;
    mpProjectionTexture = nullptr;
    mplightVolume = nullptr;
    mDefault.key = 0;
    mApproximate.key = 0;
    mBound = false;
    mWbFlag = 0;
    mApproximateDisable = false;
    mIsPS3Disable = false;
    mIsPS4Disable = false;
    mIsPCDisable = false;
}

inline void* uPointCubeMapLight::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uPointCubeMapLight::DTI)->memAlloc(sz, align, ::uPointCubeMapLight::DTI.getID());
}

inline uPointCubeMapLight::uPointCubeMapLight() {
    // unproven
    mPos = MtVector3::Zero;
    mStart = 100.0f;
    mEnd = 3000.0f;
    mBound = true;
}

