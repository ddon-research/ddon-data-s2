// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sCollisionExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/rCollision.h"
#include "../../XFramework/sCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sCollisionExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollisionExt::MyDTI sCollisionExt::DTI("sCollisionExt", &::sCollision::DTI, 0x11660ul, 0u, 0u);

MtObject* sCollisionExt::MyDTI::newInstance() const {
    return new (16u) sCollisionExt(nullptr);
}

void* sCollisionExt::operator new(size_t sz, u32 align) {
    return sCollisionExt::getAllocator()->memAlloc(sz, align, sCollisionExt::DTI.getID());
}

sCollisionExt::sCollisionExt(sCollision::cSystemInitializeParam* pInitializeParam) : sCollision(true, pInitializeParam) {
    mDefaultMaterial = 0x20000000;
    mTriangleAttributeForceGround = 0x10000;
    mTriangleAttributeForceWall = 0x20000;
    setSlopeDegree(45.0f);
    setWallDegree(45.0f);
}

sCollisionExt::~sCollisionExt() {
}

void sCollisionExt::createProperty(MtPropertyList& s) {
    this->sCollision::createProperty(s);
}

MtUI* sCollisionExt::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sCollisionExt::move() {
    this->sCollision::move();
}

f32 sCollisionExt::checkHeight(const MtVector3& Pos, u32 CheckType, u32 CheckFilter, f32 CheckHeight) {
    f32 height = -1.0f;
    sCollision::Param param(TYPE_ALL, FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, MODE_AUTO, true);
    sCollision::TriangleInfo info;
    MtLineSegment ls;
    ls.p0 = Pos;
    ls.p1 = Pos;
    ls.p1.y -= CheckHeight;
    param.setCollisionTarget(CheckType, CheckFilter, 1, true);
    if (findIntersection(ls, false, &info, param)) {
        height = Pos.y - info.hit_pos.y;
    }
    return height;
}

u32 sCollisionExt::findIntersectionEx(const MtLineSegment& ls, const bool both_sides, sCollision::TriangleInfo* pTriInfo, const sCollision::Param& param) {
    if (0.01f > ((((ls.p0.x - ls.p1.x) * (ls.p0.x - ls.p1.x)) + ((ls.p0.y - ls.p1.y) * (ls.p0.y - ls.p1.y))) + ((ls.p0.z - ls.p1.z) * (ls.p0.z - ls.p1.z)))) {
        return 0;
    } else {
        return findIntersection(ls, both_sides, pTriInfo, param);
    }
}

bool sCollisionExt::isIntersectEx(const MtLineSegment& ls, const sCollision::Param& param) {
    if (0.01f > ((((ls.p0.x - ls.p1.x) * (ls.p0.x - ls.p1.x)) + ((ls.p0.y - ls.p1.y) * (ls.p0.y - ls.p1.y))) + ((ls.p0.z - ls.p1.z) * (ls.p0.z - ls.p1.z)))) {
        return false;
    } else {
        return isIntersect(ls, param);
    }
}

bool sCollisionExt::isTargetPolygon(u32 TargetPolygonAttribute, const rCollision::MaterialInfo& RSbcPolygonMaterial, u32 type) {
    u32 attribute = RSbcPolygonMaterial.attribute;
    if (type & 2) {
        attribute |= 0x20000000;
    }
    u32 through_filter = TargetPolygonAttribute & 0xFF;
    u32 through_attr = attribute & 0xFF;
    u32 stop_filter = TargetPolygonAttribute & 0xFFFFFF00;
    u32 stop_attr = attribute & 0xFFFFFF00;
    if (through_filter != 0) {
        if ((type & 1) && (RSbcPolygonMaterial.attr[0] & 2)) {
            return (TargetPolygonAttribute & 0x2000) != 0;
        }
        if (through_attr != 0 && (through_filter & through_attr) != 0) {
            return false;
        }
    }
    return (stop_filter & stop_attr) != 0;
}

void sCollisionExt::replaceAttribute(rCollision::MaterialInfo& material) {
}

const MtDTI& sCollisionExt::getDTI() const {
    return sCollisionExt::DTI;
}

