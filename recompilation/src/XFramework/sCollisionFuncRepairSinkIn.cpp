// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sCollision.h"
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
#include "rCollisionHeightField.h"
#include "uScrollCollisionGeometry.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 sCollision::repairConvexSinkIn(MtVector3& pos, const MtSphere& sphere, const MtVector3& UnTargetPolygonDir, const sCollision::Param& param) {
    MtGeomSphere s;
    s.mSphere = MtSphere(MtVector3(pos.x + sphere.pos.x, pos.y + sphere.pos.y, pos.z + sphere.pos.z), sphere.r);
    ScrCollisionInfoCastConvex CollisionInfo;
    CollisionInfo.pGeomOrg = &s;
    CollisionInfo.workVec[0] = UnTargetPolygonDir;
    CollisionInfo.initCastConvexCollisionParam();
    const u32 ret = originalScrCollision(s, param, this, static_cast<CONTACT_CALLBACK_ORGFUNC>(&sCollision::repairConvexSinkInHitFunc), reinterpret_cast<uintptr>(&CollisionInfo));
    if (ret == 0) {
        return 0;
    }
    pos += CollisionInfo.contact.normal * (CollisionInfo.contact.distance - EPSILON_LOOSELY);
    return 1;
}

u32 sCollision::repairConvexSinkIn(MtVector3& pos, const MtCapsule& capsule, const MtVector3& UnTargetPolygonDir, const sCollision::Param& param) {
    MtGeomCapsule s;
    s.mCapsule = MtCapsule(pos + capsule.p0, pos + capsule.p1, capsule.r);
    ScrCollisionInfoCastConvex CollisionInfo;
    CollisionInfo.pGeomOrg = &s;
    CollisionInfo.workVec[0] = UnTargetPolygonDir;
    CollisionInfo.initCastConvexCollisionParam();
    const u32 ret = originalScrCollision(s, param, this, static_cast<CONTACT_CALLBACK_ORGFUNC>(&sCollision::repairConvexSinkInHitFunc), reinterpret_cast<uintptr>(&CollisionInfo));
    if (ret == 0) {
        return 0;
    }
    pos += CollisionInfo.contact.normal * (CollisionInfo.contact.distance - EPSILON_LOOSELY);
    return 1;
}

__attribute__((weak)) u32 sCollision::repairConvexSinkInHitFunc(const sCollision::SbcInfo& info, uintptr param, u32 GeometryIndex) {
    DDON_STUB("sCollision::repairConvexSinkInHitFunc")
    return {};
}

