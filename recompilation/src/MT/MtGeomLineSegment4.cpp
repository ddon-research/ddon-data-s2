// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeomLineSegment4.h"
#include "MtAllocator.h"
#include "MtCollisionMath.h"
#include "MtDTI.h"
#include "MtDataReader.h"
#include "MtDataWriter.h"
#include "MtGeometry3D.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtPrimitive3D.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& MtGeomLineSegment4::getDTI() const {
    return MtGeomLineSegment4::DTI;
}

void* MtGeomLineSegment4::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtGeomLineSegment4::DTI)->memAlloc(sz, align, MtGeomLineSegment4::DTI.mID);
}

void MtGeomLineSegment4::load(MtDataReader& fin) {
    mLineSegment4.p0_4.x.v.x = fin.readF32();
    mLineSegment4.p1_4.x.v.x = fin.readF32();
    mLineSegment4.p0_4.x.v.y = fin.readF32();
    mLineSegment4.p1_4.x.v.y = fin.readF32();
    mLineSegment4.p0_4.x.v.z = fin.readF32();
    mLineSegment4.p1_4.x.v.z = fin.readF32();
    mLineSegment4.p0_4.x.v.w = fin.readF32();
    mLineSegment4.p1_4.x.v.w = fin.readF32();
    mLineSegment4.p0_4.x.v.x = fin.readF32();
    mLineSegment4.p1_4.x.v.x = fin.readF32();
    mLineSegment4.p0_4.x.v.y = fin.readF32();
    mLineSegment4.p1_4.x.v.y = fin.readF32();
    mLineSegment4.p0_4.x.v.z = fin.readF32();
    mLineSegment4.p1_4.x.v.z = fin.readF32();
    mLineSegment4.p0_4.x.v.w = fin.readF32();
    mLineSegment4.p1_4.x.v.w = fin.readF32();
    mLineSegment4.p0_4.x.v.x = fin.readF32();
    mLineSegment4.p1_4.x.v.x = fin.readF32();
    mLineSegment4.p0_4.x.v.y = fin.readF32();
    mLineSegment4.p1_4.x.v.y = fin.readF32();
    mLineSegment4.p0_4.x.v.z = fin.readF32();
    mLineSegment4.p1_4.x.v.z = fin.readF32();
    mLineSegment4.p0_4.x.v.w = fin.readF32();
    mLineSegment4.p1_4.x.v.w = fin.readF32();
}

void MtGeomLineSegment4::save(MtDataWriter& fout) {
    // Approximate from the ELF
    unsigned int i7 = 3;
    do {
        fout.writeF32(mLineSegment4.p0_4.x.v.x);
        fout.writeF32(mLineSegment4.p1_4.x.v.x);
        fout.writeF32(mLineSegment4.p0_4.x.v.y);
        fout.writeF32(mLineSegment4.p1_4.x.v.y);
        fout.writeF32(mLineSegment4.p0_4.x.v.z);
        fout.writeF32(mLineSegment4.p1_4.x.v.z);
        fout.writeF32(mLineSegment4.p0_4.x.v.w);
        fout.writeF32(mLineSegment4.p1_4.x.v.w);
        i7 += 0xFFFFFFFFu;
    } while (i7 != 0);
}

void MtGeomLineSegment4::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mLineSegment4", &mLineSegment4, 0u, 0u);
}

void MtGeomLineSegment4::getBoundingAABB(MtAABB& aabb) const {
    const __m128 p0x = _mm_loadu_ps(&mLineSegment4.p0_4.x.v.x);
    const __m128 p0y = _mm_loadu_ps(&mLineSegment4.p0_4.y.v.x);
    const __m128 p0z = _mm_loadu_ps(&mLineSegment4.p0_4.z.v.x);
    const __m128 p1x = _mm_loadu_ps(&mLineSegment4.p1_4.x.v.x);
    const __m128 minx = _mm_min_ps(p0x, p1x);
    const __m128 p1y = _mm_loadu_ps(&mLineSegment4.p1_4.y.v.x);
    const __m128 miny = _mm_min_ps(p0y, p1y);
    const __m128 p1z = _mm_loadu_ps(&mLineSegment4.p1_4.z.v.x);
    const __m128 minz = _mm_min_ps(p0z, p1z);
    const __m128 maxx = _mm_max_ps(p0x, p1x);
    const __m128 maxy = _mm_max_ps(p0y, p1y);
    const __m128 maxz = _mm_max_ps(p0z, p1z);
    const f32 minx0 = minx[1] < minx[0] ? minx[1] : minx[0];
    const f32 minx1 = minx[3] < minx[2] ? minx[3] : minx[2];
    const f32 minx2 = minx1 < minx0 ? minx1 : minx0;
    const f32 miny0 = miny[1] < miny[0] ? miny[1] : miny[0];
    const f32 miny1 = miny[3] < miny[2] ? miny[3] : miny[2];
    const f32 miny2 = miny1 < miny0 ? miny1 : miny0;
    const f32 minz0 = minz[1] < minz[0] ? minz[1] : minz[0];
    const f32 minz1 = minz[3] < minz[2] ? minz[3] : minz[2];
    const f32 minz2 = minz1 < minz0 ? minz1 : minz0;
    const f32 maxx0 = maxx[0] < maxx[1] ? maxx[1] : maxx[0];
    const f32 maxx1 = maxx[2] < maxx[3] ? maxx[3] : maxx[2];
    const f32 maxx2 = maxx1 > maxx0 ? maxx1 : maxx0;
    const f32 maxy0 = maxy[0] < maxy[1] ? maxy[1] : maxy[0];
    const f32 maxy1 = maxy[2] < maxy[3] ? maxy[3] : maxy[2];
    const f32 maxy2 = maxy1 > maxy0 ? maxy1 : maxy0;
    const f32 maxz0 = maxz[0] < maxz[1] ? maxz[1] : maxz[0];
    const f32 maxz1 = maxz[2] < maxz[3] ? maxz[3] : maxz[2];
    const f32 maxz2 = maxz1 > maxz0 ? maxz1 : maxz0;
    aabb.minpos.x = minx2;
    aabb.minpos.y = miny2;
    aabb.minpos.z = minz2;
    aabb.maxpos.x = maxx2;
    aabb.maxpos.y = maxy2;
    aabb.maxpos.z = maxz2;
}

void MtGeomLineSegment4::getBoundingSphere(MtSphere& sphere) const {
    const __m128 p0x = _mm_loadu_ps(&mLineSegment4.p0_4.x.v.x);
    const __m128 p0y = _mm_loadu_ps(&mLineSegment4.p0_4.y.v.x);
    const __m128 p0z = _mm_loadu_ps(&mLineSegment4.p0_4.z.v.x);
    const __m128 p1x = _mm_loadu_ps(&mLineSegment4.p1_4.x.v.x);
    const __m128 minx = _mm_min_ps(p0x, p1x);
    const __m128 p1y = _mm_loadu_ps(&mLineSegment4.p1_4.y.v.x);
    const __m128 miny = _mm_min_ps(p0y, p1y);
    const __m128 p1z = _mm_loadu_ps(&mLineSegment4.p1_4.z.v.x);
    const __m128 minz = _mm_min_ps(p0z, p1z);
    const __m128 maxx = _mm_max_ps(p0x, p1x);
    const __m128 maxy = _mm_max_ps(p0y, p1y);
    const __m128 maxz = _mm_max_ps(p0z, p1z);
    const f32 minx0 = minx[1] < minx[0] ? minx[1] : minx[0];
    const f32 minx1 = minx[3] < minx[2] ? minx[3] : minx[2];
    const f32 minx2 = minx1 < minx0 ? minx1 : minx0;
    const f32 miny0 = miny[1] < miny[0] ? miny[1] : miny[0];
    const f32 miny1 = miny[3] < miny[2] ? miny[3] : miny[2];
    const f32 miny2 = miny1 < miny0 ? miny1 : miny0;
    const f32 minz0 = minz[1] < minz[0] ? minz[1] : minz[0];
    const f32 minz1 = minz[3] < minz[2] ? minz[3] : minz[2];
    const f32 minz2 = minz1 < minz0 ? minz1 : minz0;
    const f32 maxx0 = maxx[0] < maxx[1] ? maxx[1] : maxx[0];
    const f32 maxx1 = maxx[2] < maxx[3] ? maxx[3] : maxx[2];
    const f32 maxx2 = maxx1 > maxx0 ? maxx1 : maxx0;
    const f32 maxy0 = maxy[0] < maxy[1] ? maxy[1] : maxy[0];
    const f32 maxy1 = maxy[2] < maxy[3] ? maxy[3] : maxy[2];
    const f32 maxy2 = maxy1 > maxy0 ? maxy1 : maxy0;
    const f32 maxz0 = maxz[0] < maxz[1] ? maxz[1] : maxz[0];
    const f32 maxz1 = maxz[2] < maxz[3] ? maxz[3] : maxz[2];
    const f32 maxz2 = maxz1 > maxz0 ? maxz1 : maxz0;
    const MtVector3 min(minx2, miny2, minz2);
    const MtVector3 max(maxx2, maxy2, maxz2);
    sphere.pos = (min + max) * 0.5f;
    sphere.r = (max - sphere.pos).length();
}

void MtGeomLineSegment4::copy(const MtGeometry& input) {
    mLineSegment4.p0_4.x.v.x = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.x.v.x;
    mLineSegment4.p0_4.x.v.y = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.x.v.y;
    mLineSegment4.p0_4.x.v.z = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.x.v.z;
    mLineSegment4.p0_4.x.v.w = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.x.v.w;
    mLineSegment4.p0_4.y.v.x = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.y.v.x;
    mLineSegment4.p0_4.y.v.y = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.y.v.y;
    mLineSegment4.p0_4.y.v.z = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.y.v.z;
    mLineSegment4.p0_4.y.v.w = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.y.v.w;
    mLineSegment4.p0_4.z.v.x = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.z.v.x;
    mLineSegment4.p0_4.z.v.y = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.z.v.y;
    mLineSegment4.p0_4.z.v.z = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.z.v.z;
    mLineSegment4.p0_4.z.v.w = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p0_4.z.v.w;
    mLineSegment4.p1_4.x.v.x = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.x.v.x;
    mLineSegment4.p1_4.x.v.y = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.x.v.y;
    mLineSegment4.p1_4.x.v.z = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.x.v.z;
    mLineSegment4.p1_4.x.v.w = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.x.v.w;
    mLineSegment4.p1_4.y.v.x = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.y.v.x;
    mLineSegment4.p1_4.y.v.y = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.y.v.y;
    mLineSegment4.p1_4.y.v.z = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.y.v.z;
    mLineSegment4.p1_4.y.v.w = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.y.v.w;
    mLineSegment4.p1_4.z.v.x = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.z.v.x;
    mLineSegment4.p1_4.z.v.y = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.z.v.y;
    mLineSegment4.p1_4.z.v.z = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.z.v.z;
    mLineSegment4.p1_4.z.v.w = static_cast<const MtGeomLineSegment4&>(input).mLineSegment4.p1_4.z.v.w;
}

inline MtGeomLineSegment4::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomLineSegment4::MyDTI MtGeomLineSegment4::DTI("MtGeomLineSegment4", &::MtGeomConvex::DTI, 112ul, 0u, 0u);

MtObject* MtGeomLineSegment4::MyDTI::newInstance() const {
    return new (16) MtGeomLineSegment4;
}

