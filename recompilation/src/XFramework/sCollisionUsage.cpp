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
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtSynchronize.h"
#include "cColliderParam.h"
#include "cDynamicBVHCollision.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "rCollision.h"
#include "uGeometry2.h"
#include "uGeometry2Collider.h"
#include "uGeometry2Group.h"
#include "uGeometry2GroupCollider.h"
#include "uGeometry3.h"
#include "uScrollCollisionGeometry.h"
#include "uScrollCollisionGeometryGroupModel.h"
#include "uScrollCollisionGeometryModel.h"
#include "uScrollCollisionSbc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void sCollision::callUsage() {
    uGeometry2::usage();
    uGeometry2Collider::usage();
    uGeometry2Group::usage();
    uGeometry2GroupCollider::usage();
    uGeometry3::usage();
    uScrollCollisionGeometry::usage();
    uScrollCollisionGeometryModel::usage();
    uScrollCollisionGeometryGroupModel::usage();
    uScrollCollisionSbc::usage();
    cColliderNodeParam::usage();
    cColliderGeometryParam::usage();
}

