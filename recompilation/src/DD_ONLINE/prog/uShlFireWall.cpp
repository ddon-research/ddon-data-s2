// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uShlFireWall.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCollision.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamFireWallCtrl::getDTI() const {
    return cShlParamFireWallCtrl::DTI;
}

inline void cShlParamFireWallCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamFireWallCtrl::DTI)->memFree(p_addr);
}

MtDTI& cShlParamFireWallCtrl::getShlDTI() const {
    return uShlFireWallCtrl::DTI;
}

void cShlParamFireWallCtrl::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "laserDist", &laserDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "laserRange", &laserRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "laserHeight", &laserHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "wallInter", &wallInter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "wallRandom", &wallRandom, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "wait_2", &wait_2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "wait_3", &wait_3, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "shlNoWall", &shlNoWall, 0u, 0u);
}

void cShlParamFireWallCtrl::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "epvNoLight", &epvNoLight, 0u, 0u);
}

void cShlParamFireWallCtrl::createPropertySE(MtPropertyList& s) {
    this->cShlParamBase::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "seNoLoopL", &seNoLoopL, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoLoopC", &seNoLoopC, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoLoopR", &seNoLoopR, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoLoopStopL", &seNoLoopStopL, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoLoopStopC", &seNoLoopStopC, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoLoopStopR", &seNoLoopStopR, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoYochoL", &seNoYochoL, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "seNoYochoR", &seNoYochoR, 0u, 0u);
}

void cShlParamFireWallCtrl::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamFireWallCtrl* pParam = static_cast<const cShlParamFireWallCtrl*>(pParamBase);
    laserDist = pParam->laserDist;
    laserRange = pParam->laserRange;
    laserHeight = pParam->laserHeight;
    wallInter = pParam->wallInter;
    wallRandom = pParam->wallRandom;
    wait_0 = pParam->wait_0;
    wait_1 = pParam->wait_1;
    wait_2 = pParam->wait_2;
    wait_3 = pParam->wait_3;
    shlNoWall = pParam->shlNoWall;
    epvNoLight = pParam->epvNoLight;
    seNoLoopL = pParam->seNoLoopL;
    seNoLoopC = pParam->seNoLoopC;
    seNoLoopR = pParam->seNoLoopR;
    seNoLoopStopL = pParam->seNoLoopStopL;
    seNoLoopStopC = pParam->seNoLoopStopC;
    seNoLoopStopR = pParam->seNoLoopStopR;
    seNoYochoL = pParam->seNoYochoL;
    seNoYochoR = pParam->seNoYochoR;
}

MtObject* cShlParamFireWallCtrl::MyDTI::newInstance() const {
    return new (16u) cShlParamFireWallCtrl;
}

const MtDTI& uShlFireWallCtrl::getDTI() const {
    return uShlFireWallCtrl::DTI;
}

uShlFireWallCtrl::~uShlFireWallCtrl() {
}

void uShlFireWallCtrl::setup() {
    uShlBase::setup();
    mSpline.init();
    MtVector3 center(0.0f, getShlParam()->laserHeight, getShlParam()->laserDist);
    MtVector3 left(getShlParam()->laserRange, getShlParam()->laserHeight, getShlParam()->laserDist);
    MtVector3 right(-getShlParam()->laserRange, getShlParam()->laserHeight, getShlParam()->laserDist);
    mSpline.addNode(right);
    mSpline.addNode(center);
    mSpline.addNode(left);
    mSpline.buildSpline();
}

void uShlFireWallCtrl::updateSub() {
    switch (mRNoFireWall) {
    case 0: {
        f32 rate = 0.0f;
        while (mWallNum < 10 && rate < 1.0f) {
            rate = static_cast<f32>(mWallNum) * getShlParam()->wallInter / mSpline.getMaxDistance();
            MtVector3 pos = mSpline.getPosition(rate < 1.0f ? rate : 1.0f).transform(mWmat);
            pos.y -= 300.0f;
            MtVector3 pos2(pos.x, pos.y + 600.0f, pos.z);
            sCollision::TriangleInfo info;
            if (isCollisionWall(info, pos, pos2, nullptr)) {
                pos = info.hit_pos;
                cpShlShotCtrl::cShlShotReqInfo info;
                info.mShotGroup = getShlParamGroup();
                info.mShotIndex = getShlParam()->shlNoWall;
                info.mPos = pos;
                info.mDirection = mWmat.m[3];
                info.mShotTimer = nDDOMath::random(0.0f, getShlParam()->wallRandom);
                info.mIsUseShotCoordMatrix = true;
                info.mShlMatrix = mWmat;
                info.copySharedUID(getObjCollisionPtr());
                getShlShotCtrlPtr()->requestShotShell(info, false);
            }
            mWallPos[mWallNum] = pos;
            mWallNum++;
        }
        u32 left = 0;
        requestSE(getShlParam()->seNoYochoL, mWallPos[left]);
        s32 right = mWallNum - 1;
        if (right > 1) {
            requestSE(getShlParam()->seNoYochoR, mWallPos[right]);
        }
        mWaitFrame = getShlParam()->wait_2;
        mRNoFireWall++;
        break;
    }
    case 1:
        mWaitFrame -= getDeltaTime();
        if (mWaitFrame < 0.0f) {
            setEffect(getShlParam()->epvNoLight);
            u32 left = 0;
            requestSE(getShlParam()->seNoLoopL, mWallPos[left]);
            u32 center = mWallNum / 2;
            if (center > 0) {
                requestSE(getShlParam()->seNoLoopC, mWallPos[center]);
            }
            s32 right = mWallNum - 1;
            if (right > 1) {
                requestSE(getShlParam()->seNoLoopR, mWallPos[right]);
            }
            mWaitFrame = getShlParam()->wait_3;
            mLookPos.y += 300.0f;
            mRNoFireWall++;
        }
        break;
    case 2:
        mWaitFrame -= getDeltaTime();
        if (mWaitFrame < 0.0f) {
            requestKill();
        }
        break;
    }
}

void uShlFireWallCtrl::kill() {
    requestSE(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 408)), mPos);
    requestSE(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 412)), mPos);
    requestSE(static_cast<s32>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 416)), mPos);
    this->uShlBase::kill();
}

void uShlFireWallCtrl::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uShlBase::applyWorldOffset(offset, absolute_offset);
    for (u32 i = 0; i < 10; i++) {
        mWallPos[i] += offset;
    }
}

MtObject* uShlFireWallCtrl::MyDTI::newInstance() const {
    return new (16u) uShlFireWallCtrl;
}

inline uShlFireWallCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlFireWallCtrl::MyDTI uShlFireWallCtrl::DTI("uShlFireWallCtrl", &::uShlBase::DTI, 11568ul, 0u, 0u);

inline cShlParamFireWallCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamFireWallCtrl::MyDTI cShlParamFireWallCtrl::DTI("cShlParamFireWallCtrl", &::cShlParamBase::DTI, 432ul, 0u, 0u);

