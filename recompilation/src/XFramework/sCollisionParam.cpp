// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sCollision.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtSynchronize.h"
#include "cDynamicBVHCollision.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "rCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sCollision::Param::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Param::MyDTI sCollision::Param::DTI("sCollision::Param", &::MtObject::DTI, 288ul, 0u, 0u);

__attribute__((weak)) MtObject* sCollision::Param::MyDTI::newInstance() const {
    DDON_STUB("sCollision::Param::MyDTI::newInstance")
    return nullptr;
}

void sCollision::Param::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(sCollision::Param::DTI)->memFree(p_addr);
}

sCollision::Param::Param(const u32 _type, const u32 _filter, const sCollision::CONTACT_CALLBACK pf, const u32 iparam, u32 icorrectionNum, MtObject* ipobj, bool iadjmvRelSetEnable, u32 _checkGroupBit, u32 icontact_mode, bool iadjAntiStopEnable) {
    type = _type;
    filter = _filter;
    checkGroupBit = _checkGroupBit;
    hitTarget = 0xFu;
    pObject = nullptr;
    pFunc = nullptr;
    param = 0;
    mpScrFilteringCallbackOwnerObject = nullptr;
    mpScrFilteringCallbackFunction = nullptr;
    mpScrFilteringCallbackFunctionParam = nullptr;
    mSkipTarget = 0;
    mpSkipTargetPhase0 = nullptr;
    mpSkipTargetPhase1 = nullptr;
    FlgEnableFlatEdgeCheck = false;
    contact_mode = icontact_mode;
    correctionNum = icorrectionNum;
    adjPosRepairSinkInAvailNum = 3;
    adjPosEpsilon = sCollision::EPSILON_HI_LOOSELY;
    adjConvexLimitP0 = 0.0f;
    adjConvexLimitP1 = 0.0f;
    adjConvexLimitR = 0.001f;
    adjPosWallHitDownLen = 5.0f;
    adjPosVibrationStopDotArea = 0.1f;
    adjPosVibrationStopCheckMoveLenSq = 0.25f;
    AdjPosRegistAxisCollisionCheckMode = ADJPOS_AXIS_CHECK_NONE;
    AdjPosAxisCheckConvexMoveVec = MtVector3::Zero;
    FlgAdjPosWallEdgeStop = false;
    FlgAdjPosLsNoHitFallFlickEnable = false;
    FlgAdjPosForceWallFlick = false;
    FlgAdjPosAntiStopEnable = iadjAntiStopEnable;
    FlgAdjPosWallStop = false;
    FlgAdjPosWallStopForceAttrOnly = false;
    FlgAdjPosBasicScrThroughCheckPowerd = false;
    FlgPathBackSinkIn = true;
    FlgObjHitEnable = true;
    FlgSkinMeshEnable = true;
    adjPosMvMode = false;
    FlgInsideAdjustPositionOK = true;
}

sCollision::Param::~Param() {
}

void sCollision::Param::startCallback(const sCollision::ScrCollisionInfo& NowScrCollisionInfo, const sCollision::SbcInfo& sbc) const {
    if (pObject == nullptr) {
        return;
    }
    if (pFunc != static_cast<const sCollision::CONTACT_CALLBACK>(0)) {
        (pObject->*pFunc)(sbc, param);
    } else {
        if (pCallbackFunctionEx != static_cast<const sCollision::CONTACT_CALLBACK_EX>(0)) {
            (pObject->*pCallbackFunctionEx)(NowScrCollisionInfo, sbc, param);
        }
    }
}

void sCollision::Param::setCollisionTarget(u32 _type, u32 _filter, u32 _checkGroupBit, bool _FlgObjHitEnable) {
    type = _type;
    filter = _filter;
    checkGroupBit = _checkGroupBit;
    FlgObjHitEnable = true;
}

void sCollision::Param::setOwnerModelPtr(MtObject* _pOwnerModel) {
    mpOwnerModel = _pOwnerModel;
}

void sCollision::Param::setCallbackEx(MtObject* pCallbackFunctionOwner, const sCollision::CONTACT_CALLBACK_EX pCallbackFuncEx, const uintptr FunctionParam) {
    pObject = pCallbackFunctionOwner;
    pCallbackFunctionEx = pCallbackFuncEx;
    param = FunctionParam;
}

void sCollision::Param::setAdjustPositionContactMode(u32 icontact_mode, bool FlgContinuationCharaMode) {
    if (FlgContinuationCharaMode) {
        if (static_cast<int>(contact_mode) <= -1) {
            contact_mode = icontact_mode | 0x80000000u;
        } else {
            contact_mode = icontact_mode;
        }
    } else {
        contact_mode = icontact_mode;
    }
}

void sCollision::Param::setAdjustPositionCharaSetting(bool FlgJumpMode, f32 VibrationStopDotArea) {
    contact_mode = !FlgJumpMode ? (contact_mode | 0x80000000u) : (contact_mode | 0xC0000000u);
    FlgAdjPosWallStop = !FlgJumpMode;
    FlgAdjPosWallStopForceAttrOnly = false;
    adjPosWallHitDownLen = 0.0f;
    adjPosEpsilon = sCollision::EPSILON_HI_LOOSELY;
    adjPosCharaVibrationStopDotArea = VibrationStopDotArea;
}

const MtLineSegment& sCollision::Param::getAdjPosCheckAxisLS() const {
    return AdjPosAxisCheckLS;
}

bool sCollision::Param::isRegistAdjPosAxisLSCheck() const {
    return AdjPosRegistAxisCollisionCheckMode == 1;
}

const MtSphere& sCollision::Param::getAdjPosCheckAxisSphere() const {
    return AdjPosAxisCheckSphere;
}

const MtVector3& sCollision::Param::getAdjPosCheckAxisSphereMoveVector() const {
    return AdjPosAxisCheckConvexMoveVec;
}

bool sCollision::Param::isRegistAdjPosAxisSphereCheck() const {
    return AdjPosRegistAxisCollisionCheckMode == 2;
}

sCollision::Param& sCollision::Param::operator=(const sCollision::Param& src) {
    type = src.type;
    filter = src.filter;
    checkGroupBit = src.checkGroupBit;
    hitTarget = src.hitTarget;
    pObject = src.pObject;
    pFunc = src.pFunc;
    param = src.param;
    mpScrFilteringCallbackOwnerObject = src.mpScrFilteringCallbackOwnerObject;
    mpScrFilteringCallbackFunction = src.mpScrFilteringCallbackFunction;
    mpScrFilteringCallbackFunctionParam = src.mpScrFilteringCallbackFunctionParam;
    mSkipTarget = src.mSkipTarget;
    mpSkipTargetPhase0 = src.mpSkipTargetPhase0;
    mpSkipTargetPhase1 = src.mpSkipTargetPhase1;
    FlgEnableFlatEdgeCheck = src.FlgEnableFlatEdgeCheck;
    contact_mode = src.contact_mode;
    correctionNum = src.correctionNum;
    adjPosRepairSinkInAvailNum = src.adjPosRepairSinkInAvailNum;
    adjPosEpsilon = src.adjPosEpsilon;
    adjConvexLimitP0 = src.adjConvexLimitP0;
    adjConvexLimitP1 = src.adjConvexLimitP1;
    adjConvexLimitR = src.adjConvexLimitR;
    adjPosWallHitDownLen = src.adjPosWallHitDownLen;
    adjPosVibrationStopDotArea = src.adjPosVibrationStopDotArea;
    adjPosVibrationStopCheckMoveLenSq = src.adjPosVibrationStopCheckMoveLenSq;
    adjPosCharaVibrationStopDotArea = src.adjPosCharaVibrationStopDotArea;
    AdjPosRegistAxisCollisionCheckMode = src.AdjPosRegistAxisCollisionCheckMode;
    AdjPosAxisCheckLS = src.AdjPosAxisCheckLS;
    AdjPosAxisCheckSphere = src.AdjPosAxisCheckSphere;
    AdjPosAxisCheckConvexMoveVec = src.AdjPosAxisCheckConvexMoveVec;
    FlgAdjPosWallEdgeStop = src.FlgAdjPosWallEdgeStop;
    FlgAdjPosLsNoHitFallFlickEnable = src.FlgAdjPosLsNoHitFallFlickEnable;
    FlgAdjPosForceWallFlick = src.FlgAdjPosForceWallFlick;
    FlgAdjPosAntiStopEnable = src.FlgAdjPosAntiStopEnable;
    FlgAdjPosWallStop = src.FlgAdjPosWallStop;
    FlgAdjPosWallStopForceAttrOnly = src.FlgAdjPosWallStopForceAttrOnly;
    FlgPathBackSinkIn = src.FlgPathBackSinkIn;
    FlgObjHitEnable = src.FlgObjHitEnable;
    FlgSkinMeshEnable = src.FlgSkinMeshEnable;
    adjPosMvMode = src.adjPosMvMode;
    FlgInsideAdjustPositionOK = src.FlgInsideAdjustPositionOK;
    return *this;
}

