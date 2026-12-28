// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rConvexHull.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cGeomConvexHull::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGeomConvexHull::MyDTI cGeomConvexHull::DTI("cGeomConvexHull", &::MtGeomConvex::DTI, 176ul, 0u, 0u);

inline rConvexHull::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rConvexHull::MyDTI rConvexHull::DTI("rConvexHull", &::cResource::DTI, 208ul, 0u, 0u);

MtObject* cGeomConvexHull::MyDTI::newInstance() const {
    return new (16u) cGeomConvexHull;
}

void* cGeomConvexHull::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cGeomConvexHull::DTI)->memAlloc(sz, align, cGeomConvexHull::DTI.mID);
}

cGeomConvexHull::cGeomConvexHull() : MtGeomConvex(TYPE_CONVEX_HULL) {
    mType = TYPE_CONVEX_HULL;
    pos = MtVector3::Zero;
    mpCH = nullptr;
    mMat = MtMatrix::Identity;
    mInvMat = MtMatrix::Identity;
}

cGeomConvexHull::~cGeomConvexHull() {
    if (mpCH == nullptr) {
        return;
    }
    mpCH->release();
    mpCH = nullptr;
}

void cGeomConvexHull::getBoundingAABB(MtAABB& aabb) const {
    aabb = mpCH->mBoundingAABB;
    aabb.minpos += pos;
    aabb.maxpos += pos;
    MtVector3 v[8] = {
        MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.minpos.z),
        MtVector3(aabb.minpos.x, aabb.minpos.y, aabb.maxpos.z),
        MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.minpos.z),
        MtVector3(aabb.minpos.x, aabb.maxpos.y, aabb.maxpos.z),
        MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.minpos.z),
        MtVector3(aabb.maxpos.x, aabb.minpos.y, aabb.maxpos.z),
        MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.minpos.z),
        MtVector3(aabb.maxpos.x, aabb.maxpos.y, aabb.maxpos.z),
    };
    MtVector3 max = MtVector3::Min;
    MtVector3 min = MtVector3::Max;
    for (u32 i = 0; i < 8; ++i) {
        v[i] = v[i].transformCoord(mMat);
        if (max.x < v[i].x) {
            max.x = v[i].x;
        }
        if (max.y < v[i].y) {
            max.y = v[i].y;
        }
        if (max.z < v[i].z) {
            max.z = v[i].z;
        }
        if (min.x > v[i].x) {
            min.x = v[i].x;
        }
        if (min.y > v[i].y) {
            min.y = v[i].y;
        }
        if (min.z > v[i].z) {
            min.z = v[i].z;
        }
    }
    aabb.maxpos = max;
    aabb.minpos = min;
}

__attribute__((weak)) void cGeomConvexHull::getBoundingSphere(MtSphere& sphere) const {
    DDON_STUB("cGeomConvexHull::getBoundingSphere")
    /* stub */
}

void cGeomConvexHull::transform(const MtGeometry& input, const MtMatrix& transform_matrix) {
    const cGeomConvexHull& convex_hull = static_cast<const cGeomConvexHull&>(input);
    setMatrix(convex_hull.mMat * transform_matrix);
}

void cGeomConvexHull::setMatrix(const MtMatrix& mat) {
    mMat.m[0].x = mat.m[0].x;
    mMat.m[0].y = mat.m[0].y;
    mMat.m[0].z = mat.m[0].z;
    mMat.m[0].w = mat.m[0].w;
    mMat.m[1] = mat.m[1];
    mMat.m[2] = mat.m[2];
    mMat.m[3] = mat.m[3];
    MtMatrix frame104(mat.inverse());
    mInvMat.m[0].x = frame104.m[0].x;
    mInvMat.m[0].y = frame104.m[0].y;
    mInvMat.m[0].z = frame104.m[0].z;
    mInvMat.m[0].w = frame104.m[0].w;
    mInvMat.m[1] = frame104.m[1];
    mInvMat.m[2] = frame104.m[2];
    mInvMat.m[3] = frame104.m[3];
}

void cGeomConvexHull::copy(const MtGeometry& input) {
    const cGeomConvexHull& convex_hull = static_cast<const cGeomConvexHull&>(input);
    mMat.m[0].x = convex_hull.mMat.m[0].x;
    mMat.m[0].y = convex_hull.mMat.m[0].y;
    mMat.m[0].z = convex_hull.mMat.m[0].z;
    mMat.m[0].w = convex_hull.mMat.m[0].w;
    mMat.m[1] = convex_hull.mMat.m[1];
    mMat.m[2] = convex_hull.mMat.m[2];
    mMat.m[3] = convex_hull.mMat.m[3];
    mInvMat.m[0].x = convex_hull.mInvMat.m[0].x;
    mInvMat.m[0].y = convex_hull.mInvMat.m[0].y;
    mInvMat.m[0].z = convex_hull.mInvMat.m[0].z;
    mInvMat.m[0].w = convex_hull.mInvMat.m[0].w;
    mInvMat.m[1] = convex_hull.mInvMat.m[1];
    mInvMat.m[2] = convex_hull.mInvMat.m[2];
    mInvMat.m[3] = convex_hull.mInvMat.m[3];
}

__attribute__((weak)) MtVector3 cGeomConvexHull::getSupportConst(const MtVector3& v) const {
    DDON_STUB("cGeomConvexHull::getSupportConst")
    __builtin_unreachable();
}

MtUI* cGeomConvexHull::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGeomConvexHull::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Resource", "resource", reinterpret_cast<MT_MFUNC>(&::cGeomConvexHull::getResource), reinterpret_cast<MT_MFUNC>(&::cGeomConvexHull::setResource), 16u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_MATRIX, "Transform", reinterpret_cast<MT_MFUNC>(&::cGeomConvexHull::getMatrixCopy), reinterpret_cast<MT_MFUNC>(&::cGeomConvexHull::setMatrix), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b91790 __attribute__((used)) = &cGeomConvexHull::getResource;

void cGeomConvexHull::setResource(rConvexHull* resource) {
    if (mpCH != nullptr) {
        mpCH->release();
        mpCH = nullptr;
    }
    mpCH = resource;
    if (resource == nullptr) {
        return;
    }
    resource->addRef();
}

static auto ddon_emit_0x01b917a0 __attribute__((used)) = &cGeomConvexHull::getMatrixCopy;

MtObject* rConvexHull::MyDTI::newInstance() const {
    return new (16u) rConvexHull;
}

rConvexHull::~rConvexHull() {
    this->rConvexHull::clear();
}

void rConvexHull::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
}

bool rConvexHull::save(MtStream& out) {
    MtDataWriter w(out, 4096u, 4096u);
    w.MtDataWriter::writeU32(mHeader.magic);
    w.MtDataWriter::writeU32(mHeader.version);
    w.MtDataWriter::writeU32(mNumberOfVertex);
    if (mNumberOfVertex != 0) {
        unsigned int i0_10 = 0;
        u32 v1_0;
        for (;;) {
            w.MtDataWriter::writeF32(mpPolygonVertex[i0_10].x);
            w.MtDataWriter::writeF32(mpPolygonVertex[i0_10].y);
            w.MtDataWriter::writeF32(mpPolygonVertex[i0_10].z);
            v1_0 = mNumberOfVertex;
            if ((i0_10 + 1u) < v1_0) {
                i0_10 += 1u;
            } else {
                break;
            }
        }
        if (v1_0 != 0) {
            for (unsigned int i2_3 = 0;;) {
                w.MtDataWriter::writeU32(mpNumberOfVertexNeighbors[i2_3]);
                if ((i2_3 + 1u) < mNumberOfVertex) {
                    i2_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    w.MtDataWriter::writeU32(mMaxNeighbors);
    if (mNumberOfVertex != 0) {
        u32* v4_0 = mpNumberOfVertexNeighbors;
        u32 v4_1 = mNumberOfVertex;
        unsigned int i4_10 = 0;
        unsigned int i5_3;
        u32* v6_0;
        u32* v7_0;
        u32 v7_1;
        for (;;) {
            if (v4_0[i4_10] == 0) {
                v7_0 = v4_0;
                v7_1 = v4_1;
            } else {
                i5_3 = 0;
                for (;;) {
                    w.MtDataWriter::writeU32(mpVertexNeighbors[i5_3 + (i4_10 * mMaxNeighbors)]);
                    v6_0 = mpNumberOfVertexNeighbors;
                    if ((i5_3 + 1u) < v6_0[i4_10]) {
                        i5_3 += 1u;
                    } else {
                        break;
                    }
                }
                v7_0 = v6_0;
                v7_1 = mNumberOfVertex;
            }
            if ((i4_10 + 1u) < v7_1) {
                v4_0 = v7_0;
                v4_1 = v7_1;
                i4_10 += 1u;
            } else {
                break;
            }
        }
    }
    w.MtDataWriter::writeF32(mBoundingAABB.maxpos.x);
    w.MtDataWriter::writeF32(mBoundingAABB.maxpos.y);
    w.MtDataWriter::writeF32(mBoundingAABB.maxpos.z);
    w.MtDataWriter::writeF32(mBoundingAABB.minpos.x);
    w.MtDataWriter::writeF32(mBoundingAABB.minpos.y);
    w.MtDataWriter::writeF32(mBoundingAABB.minpos.z);
    w.MtDataWriter::writeF32(mBoundingSphere.pos.x);
    w.MtDataWriter::writeF32(mBoundingSphere.pos.y);
    w.MtDataWriter::writeF32(mBoundingSphere.pos.z);
    w.MtDataWriter::writeF32(mBoundingSphere.r);
    return true;
}

bool rConvexHull::load(MtStream& in) {
    MtDataReader r(in, 4096);
    mHeader.magic = r.MtDataReader::readU32();
    mHeader.version = r.MtDataReader::readU32();
    if (mHeader.magic != 0x4c5548 || mHeader.version != DATA_VERSION) {
        return false;
    }
    mNumberOfVertex = r.MtDataReader::readU32();
    if (mpPolygonVertex != nullptr) {
        MtMemoryAllocator::getAllocator(rConvexHull::DTI)->memFree(mpPolygonVertex);
        mpPolygonVertex = nullptr;
    }
    mpPolygonVertex = static_cast<MtVector3*>(MtMemoryAllocator::getAllocator(rConvexHull::DTI)->memAlloc(sizeof(MtVector3) * mNumberOfVertex, 16));
    for (u32 i = 0; i < mNumberOfVertex; i++) {
        mpPolygonVertex[i].x = r.MtDataReader::readF32();
        mpPolygonVertex[i].y = r.MtDataReader::readF32();
        mpPolygonVertex[i].z = r.MtDataReader::readF32();
    }
    if (mpNumberOfVertexNeighbors != nullptr) {
        MtMemoryAllocator::getAllocator(rConvexHull::DTI)->memFree(mpNumberOfVertexNeighbors);
        mpNumberOfVertexNeighbors = nullptr;
    }
    mpNumberOfVertexNeighbors = static_cast<u32*>(MtMemoryAllocator::getAllocator(rConvexHull::DTI)->memAlloc(sizeof(u32) * mNumberOfVertex, 16));
    for (u32 i = 0; i < mNumberOfVertex; i++) {
        mpNumberOfVertexNeighbors[i] = r.MtDataReader::readU32();
    }
    mMaxNeighbors = r.MtDataReader::readU32();
    if (mpVertexNeighbors != nullptr) {
        MtMemoryAllocator::getAllocator(rConvexHull::DTI)->memFree(mpVertexNeighbors);
        mpVertexNeighbors = nullptr;
    }
    mpVertexNeighbors = static_cast<u32*>(MtMemoryAllocator::getAllocator(rConvexHull::DTI)->memAlloc(sizeof(u32) * mNumberOfVertex * mMaxNeighbors, 16));
    for (u32 i = 0; i < mNumberOfVertex; i++) {
        for (u32 j = 0; j < mpNumberOfVertexNeighbors[i]; j++) {
            mpVertexNeighbors[i * mMaxNeighbors + j] = r.MtDataReader::readU32();
        }
    }
    mBoundingAABB.maxpos.x = r.MtDataReader::readF32();
    mBoundingAABB.maxpos.y = r.MtDataReader::readF32();
    mBoundingAABB.maxpos.z = r.MtDataReader::readF32();
    mBoundingAABB.minpos.x = r.MtDataReader::readF32();
    mBoundingAABB.minpos.y = r.MtDataReader::readF32();
    mBoundingAABB.minpos.z = r.MtDataReader::readF32();
    mBoundingSphere.pos.x = r.MtDataReader::readF32();
    mBoundingSphere.pos.y = r.MtDataReader::readF32();
    mBoundingSphere.pos.z = r.MtDataReader::readF32();
    mBoundingSphere.r = r.MtDataReader::readF32();
    return true;
}

void rConvexHull::clear() {
    if (mpVertexNeighbors != nullptr) {
        MtMemoryAllocator::getAllocator(rConvexHull::DTI)->memFree(static_cast<void*>(mpVertexNeighbors));
        mpVertexNeighbors = nullptr;
    }
    if (mpNumberOfVertexNeighbors != nullptr) {
        MtMemoryAllocator::getAllocator(rConvexHull::DTI)->memFree(static_cast<void*>(mpNumberOfVertexNeighbors));
        mpNumberOfVertexNeighbors = nullptr;
    }
    if (mpPolygonVertex != nullptr) {
        MtMemoryAllocator::getAllocator(rConvexHull::DTI)->memFree(static_cast<void*>(mpPolygonVertex));
        mpPolygonVertex = nullptr;
    }
    mNumberOfVertex = 0;
    mMaxNeighbors = 0;
    mBoundingAABB.maxpos.x = MtVector3::Zero.x;
    mBoundingAABB.maxpos.y = MtVector3::Zero.y;
    mBoundingAABB.maxpos.z = MtVector3::Zero.z;
    mBoundingAABB.maxpos.pad_ = 0.0f;
    mBoundingAABB.minpos.x = MtVector3::Zero.x;
    mBoundingAABB.minpos.y = MtVector3::Zero.y;
    mBoundingAABB.minpos.z = MtVector3::Zero.z;
    mBoundingAABB.minpos.pad_ = 0.0f;
    mBoundingSphere.pos.x = MtVector3::Zero.x;
    mBoundingSphere.pos.y = MtVector3::Zero.y;
    mBoundingSphere.pos.z = MtVector3::Zero.z;
    mBoundingSphere.r = 0.0f;
}

const MtDTI& cGeomConvexHull::getDTI() const {
    return cGeomConvexHull::DTI;
}

MtVector3 cGeomConvexHull::getSupport(const MtVector3& v) {
    return getSupportConst(v);
}

const MtDTI& rConvexHull::getDTI() const {
    return rConvexHull::DTI;
}

MT_CTSTR rConvexHull::getExt() const {
    return "hul";
}

inline void* rConvexHull::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rConvexHull::DTI.::MtDTI::getID());
}

inline rConvexHull::rConvexHull() {
    setAttribute(ATTR_NATIVE | ATTR_CREATABLE | ATTR_SAVEABLE);
    mHeader.magic = 0x4c5548;
    mHeader.version = DATA_VERSION;
    mNumberOfVertex = 0;
    mpVertexNeighbors = nullptr;
    mMaxNeighbors = 0;
    mpNumberOfVertexNeighbors = nullptr;
    mpPolygonVertex = nullptr;
    mBoundingAABB.maxpos = MtVector3::Zero;
    mBoundingAABB.minpos = MtVector3::Zero;
    mBoundingSphere.pos = MtVector3::Zero;
    mBoundingSphere.r = 0.0f;
    clear();
}

