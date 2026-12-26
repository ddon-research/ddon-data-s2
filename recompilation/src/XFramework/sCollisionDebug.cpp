// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sCollision.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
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

MtColor sCollision::getDrawColorTriangleEdge(rCollision* pRSbc, const rCollision::PartsInfo* pRPartsInfo, const rCollision::Triangle* pTriangle) {
    MtColor result;
    result.rgba = MtColor::Gray.rgba;
    return result;
}

MtColor sCollision::getDrawColorTriangleFill(rCollision* pRSbc, const rCollision::PartsInfo* pRPartsInfo, const rCollision::Triangle* pTriangle) {
    MtColor result;
    result.rgba = 0x3FFFFFFF;
    return result;
}

void sCollision::setDebugDisp(bool bDisp) {
}

void sCollision::setDebugDispTriangle(bool bDisp) {
}

bool sCollision::getDebugDisp() {
    return false;
}

bool sCollision::getDebugDispTriangle() {
    return false;
}

void sCollision::drawDbgIntersectionInfo(const MtLineSegment& ls, MtColor colorLS, u32 FunctionCode, bool FlgForceLocal) {
}

void sCollision::drawDbgIntersectionInfo(const MtSphere& sphere, MtColor colorSphere, u32 FunctionCode, bool FlgForceLocal) {
}

void sCollision::drawDbgIntersectionInfo(const MtCapsule& capsule, MtColor colorCapsule, u32 FunctionCode, bool FlgForceLocal) {
}

void sCollision::drawDbgIntersectionInfo(const MtAABB& aabb, MtColor colorAABB, u32 FunctionCode, bool FlgForceLocal) {
}

void sCollision::drawDbgIntersectionInfo(const MtGeometry& geom, MtColor color, u32 FunctionCode, bool FlgForceLocal) {
}

void sCollision::setUseMvFuncForDebugDraw(bool set) {
}

