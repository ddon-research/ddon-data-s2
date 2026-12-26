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
#include "../MT/MtGeometry3D.h"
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

const MtDTI& sCollision::Node::getDTI() const {
    return sCollision::Node::DTI;
}

void* sCollision::Node::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCollision::Node::DTI)->memAlloc(sz, align, sCollision::Node::DTI.mID);
}

sCollision::Node::Node(MtGeomConvex* pGeometry, u32 GeometryAttribute, u32 GeometryUserID, MtObject* pGeometryUserPtr) {
    if (pGeometry != nullptr) {
        setGeometry(pGeometry, 0, GeometryAttribute, GeometryUserID, pGeometryUserPtr, false, false);
    }
    mGroup = static_cast<u32>(reinterpret_cast<uintptr>(this));
    mpCallbackFromRequest = nullptr;
}

void sCollision::Node::createProperty(MtPropertyList& s) {
    this->nCollision::cCollisionNodeObject::createProperty(s);
}

void sCollision::Node::copy(const nCollision::cObjectBase& src) {
    const MtDTI& t0 = src.getDTI();
    MT_CTSTR v0_1 = sCollision::Node::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            this->nCollision::cCollisionNodeObject::copy(src);
            const Node& MySrc = static_cast<const Node&>(src);
            mpCallbackFromRequest = MySrc.mpCallbackFromRequest;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

void sCollision::Node::startCallback(sCollision::CALLBACK_MODE mode, sCollision::Node* pActiveNode, u32 param, MtContact* pContact, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool Hited) {
    if (mpOwner == nullptr) {
        return;
    }
    if (mpCallbackFromRequest == static_cast<sCollision::OBJ_FUNC>(0)) {
        return;
    }
    (mpOwner->*mpCallbackFromRequest)(mode, this, pActiveNode, pContact, param, pTriInfo, HitGeomThisID, HitGeomID, Hited);
}

sCollision::Node::~Node() {
}

void sCollision::Node::registOwner(MtObject* pOwner, sCollision::OBJ_FUNC pCallbackFunc) {
    mpOwner = pOwner;
    mpCallbackFromRequest = pCallbackFunc;
}

inline sCollision::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Node::MyDTI sCollision::Node::DTI("sCollision::Node", &::nCollision::cCollisionNodeObject::DTI, 224ul, 0u, 0u);

MtObject* sCollision::Node::MyDTI::newInstance() const {
    return new (16u) sCollision::Node(nullptr, 0u, 0u, nullptr);
}

