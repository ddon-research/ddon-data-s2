// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include "rGrass2.h"
#include "../MT/MtCollision.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cResource.h"
#include "nDrawVertexBuffer.h"
#include "rGrass.h"
#include "sGrass.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void rGrass2::usage() {
}

const MtDTI& rGrass2::getDTI() const {
    return rGrass2::DTI;
}

__attribute__((noinline)) rGrass2::~rGrass2() {
    DDON_STUB("rGrass2::~rGrass2")
    /* stub */
}

void rGrass2::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mOnlineMode", &mOnlineMode, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChannelMask", &mChannelMask, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDensity", &mDensity, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mClusterSize", &mClusterSize, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAxisBlend", &mAxisBlend, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAxisOffset", &mAxisOffset, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMinThreshold", &mMinThreshold, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxThreshold", &mMaxThreshold, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMinScale", &mMinScale, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxScale", &mMaxScale, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpSetting", "resource", static_cast<void*>(&mpSetting[0]), 33u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mAABB", &mAABB, 1u, 0u);
}

MtUI* rGrass2::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

__attribute__((weak)) bool rGrass2::saveEx(MtStream& out, cResource::CONVERT_TYPE convert_type) {
    DDON_STUB("rGrass2::saveEx")
    return {};
}

__attribute__((weak)) bool rGrass2::load(MtStream& in) {
    DDON_STUB("rGrass2::load")
    return {};
}

MT_CTSTR rGrass2::getExt() const {
    return "gr2";
}

__attribute__((weak)) void rGrass2::generate() {
    DDON_STUB("rGrass2::generate")
    /* stub */
}

__attribute__((weak)) bool rGrass2::generator(rGrass2::Cluster* p_cluster, rGrass2::Grass& grass, u32 trial, bool test_mode) {
    DDON_STUB("rGrass2::generator")
    return {};
}

MtColorF rGrass2::getTexel(u32 tex_id, f32 u, f32 v) {
    MtColorF result;
    result = MtColorF::White;
    return result;
}

inline rGrass2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGrass2::MyDTI rGrass2::DTI("rGrass2", &::cResource::DTI, 240ul, 0u, 0u);

__attribute__((weak)) MtObject* rGrass2::MyDTI::newInstance() const {
    DDON_STUB("rGrass2::MyDTI::newInstance")
    return nullptr;
}

bool rGrass2::Cluster::save(MtDataWriter* pw, const cResource::CONVERT_TYPE& convert_type, bool native_mode) {
    pw->writeU32(rg.mRandom[0]);
    pw->writeU32(rg.mRandom[1]);
    pw->writeU32(rg.mRandom[2]);
    pw->writeU32(rg.mRandom[3]);
    pw->writeF32(aabb.minpos.x);
    pw->writeF32(aabb.minpos.y);
    pw->writeF32(aabb.minpos.z);
    pw->writeF32(aabb.maxpos.x);
    pw->writeF32(aabb.maxpos.y);
    pw->writeF32(aabb.maxpos.z);
    pw->writeU32(valid_count[0]);
    pw->writeU32(valid_count[1]);
    pw->writeU32(valid_count[2]);
    pw->writeF64(sum_rate);
    cell[0][0].rGrass2::Cell::save(pw);
    cell[0][1].rGrass2::Cell::save(pw);
    cell[0][2].rGrass2::Cell::save(pw);
    cell[0][3].rGrass2::Cell::save(pw);
    cell[0][4].rGrass2::Cell::save(pw);
    cell[1][0].rGrass2::Cell::save(pw);
    cell[1][1].rGrass2::Cell::save(pw);
    cell[1][2].rGrass2::Cell::save(pw);
    cell[1][3].rGrass2::Cell::save(pw);
    cell[1][4].rGrass2::Cell::save(pw);
    cell[2][0].rGrass2::Cell::save(pw);
    cell[2][1].rGrass2::Cell::save(pw);
    cell[2][2].rGrass2::Cell::save(pw);
    cell[2][3].rGrass2::Cell::save(pw);
    cell[2][4].rGrass2::Cell::save(pw);
    cell[3][0].rGrass2::Cell::save(pw);
    cell[3][1].rGrass2::Cell::save(pw);
    cell[3][2].rGrass2::Cell::save(pw);
    cell[3][3].rGrass2::Cell::save(pw);
    cell[3][4].rGrass2::Cell::save(pw);
    cell[4][0].rGrass2::Cell::save(pw);
    cell[4][1].rGrass2::Cell::save(pw);
    cell[4][2].rGrass2::Cell::save(pw);
    cell[4][3].rGrass2::Cell::save(pw);
    cell[4][4].rGrass2::Cell::save(pw);
    if (native_mode) {
        pw->flush();
        if (p_grass != nullptr) {
            p_grass->save(pw, convert_type);
        }
        return true;
    }
    pw->writeU32(triangle_count);
    if (triangle_count == 0) {
        pw->flush();
        return true;
    }
    u32 i = 0;
    do {
        p_triangle[i].save(pw);
        i += 1u;
    } while (i < triangle_count);
    pw->flush();
    return true;
}

__attribute__((weak)) bool rGrass2::Cluster::load(MtDataReader* pr, bool native_mode) {
    DDON_STUB("rGrass2::Cluster::load")
    return {};
}

void rGrass2::Cluster::debug() {
}

__attribute__((weak)) bool rGrass2::Triangle::save(MtDataWriter* pw) {
    DDON_STUB("rGrass2::Triangle::save")
    return {};
}

__attribute__((weak)) bool rGrass2::Triangle::load(MtDataReader* pr) {
    DDON_STUB("rGrass2::Triangle::load")
    return {};
}

bool rGrass2::Cell::save(MtDataWriter* pw) {
    if (pw != nullptr) {
        pw->writeF32(aabb.minpos.x);
        pw->writeF32(aabb.minpos.y);
        pw->writeF32(aabb.minpos.z);
        pw->writeF32(aabb.maxpos.x);
        pw->writeF32(aabb.maxpos.y);
        pw->writeF32(aabb.maxpos.z);
        pw->writeU32(set[0].offset);
        pw->writeU32(set[0].count);
        pw->writeU32(set[1].offset);
        pw->writeU32(set[1].count);
        pw->writeU32(set[2].offset);
        pw->writeU32(set[2].count);
        pw->flush();
        return true;
    } else {
        return false;
    }
}

bool rGrass2::Cell::load(MtDataReader* pr) {
    if (pr != nullptr) {
        aabb.minpos.x = pr->readF32();
        aabb.minpos.y = pr->readF32();
        aabb.minpos.z = pr->readF32();
        aabb.maxpos.x = pr->readF32();
        aabb.maxpos.y = pr->readF32();
        aabb.maxpos.z = pr->readF32();
        set[0].offset = pr->readU32();
        set[0].count = pr->readU32();
        set[1].offset = pr->readU32();
        set[1].count = pr->readU32();
        set[2].offset = pr->readU32();
        set[2].count = pr->readU32();
        return true;
    } else {
        return false;
    }
}

rGrass2::Grass::Grass() {
    finished = false;
    vertex_group_count[2] = 0;
    vertex_group_count[0] = 0;
    vertex_group_count[1] = 0;
    checked_vertex_count = 0;
    vertex_count = 0;
    p_vb = nullptr;
    p_vertex = nullptr;
}

rGrass2::Grass::~Grass() {
    refresh();
}

__attribute__((weak)) void rGrass2::Grass::refresh() {
    DDON_STUB("rGrass2::Grass::refresh")
    /* stub */
}

bool rGrass2::Grass::save(MtDataWriter* pw, const cResource::CONVERT_TYPE& convert_type) {
    pw->writeU32(checked_vertex_count);
    pw->writeU32(vertex_count);
    pw->writeU32(vertex_group_count[0]);
    pw->writeU32(vertex_group_count[1]);
    pw->writeU32(vertex_group_count[2]);
    pw->writeU32(finished);
    pw->writeU32(wait);
    cell[0][0].rGrass2::Cell::save(pw);
    cell[0][1].rGrass2::Cell::save(pw);
    cell[0][2].rGrass2::Cell::save(pw);
    cell[0][3].rGrass2::Cell::save(pw);
    cell[0][4].rGrass2::Cell::save(pw);
    cell[1][0].rGrass2::Cell::save(pw);
    cell[1][1].rGrass2::Cell::save(pw);
    cell[1][2].rGrass2::Cell::save(pw);
    cell[1][3].rGrass2::Cell::save(pw);
    cell[1][4].rGrass2::Cell::save(pw);
    cell[2][0].rGrass2::Cell::save(pw);
    cell[2][1].rGrass2::Cell::save(pw);
    cell[2][2].rGrass2::Cell::save(pw);
    cell[2][3].rGrass2::Cell::save(pw);
    cell[2][4].rGrass2::Cell::save(pw);
    cell[3][0].rGrass2::Cell::save(pw);
    cell[3][1].rGrass2::Cell::save(pw);
    cell[3][2].rGrass2::Cell::save(pw);
    cell[3][3].rGrass2::Cell::save(pw);
    cell[3][4].rGrass2::Cell::save(pw);
    cell[4][0].rGrass2::Cell::save(pw);
    cell[4][1].rGrass2::Cell::save(pw);
    cell[4][2].rGrass2::Cell::save(pw);
    cell[4][3].rGrass2::Cell::save(pw);
    cell[4][4].rGrass2::Cell::save(pw);
    VertexFormat* p_vertices = static_cast<VertexFormat*>(p_vb->map(nDraw::MAP_READ));
    if ((convert_type) == cResource::CONVERT_DEFAULT) {
        pw->write(static_cast<const void*>(p_vertices), vertex_count * 64u);
    }
    p_vb->unmap();
    return true;
}

bool rGrass2::Grass::load(MtDataReader* pr) {
    checked_vertex_count = pr->readU32();
    vertex_count = pr->readU32();
    vertex_group_count[0] = pr->readU32();
    vertex_group_count[1] = pr->readU32();
    vertex_group_count[2] = pr->readU32();
    finished = pr->readU32() != 0;
    wait = pr->readU32();
    cell[0][0].rGrass2::Cell::load(pr);
    cell[0][1].rGrass2::Cell::load(pr);
    cell[0][2].rGrass2::Cell::load(pr);
    cell[0][3].rGrass2::Cell::load(pr);
    cell[0][4].rGrass2::Cell::load(pr);
    cell[1][0].rGrass2::Cell::load(pr);
    cell[1][1].rGrass2::Cell::load(pr);
    cell[1][2].rGrass2::Cell::load(pr);
    cell[1][3].rGrass2::Cell::load(pr);
    cell[1][4].rGrass2::Cell::load(pr);
    cell[2][0].rGrass2::Cell::load(pr);
    cell[2][1].rGrass2::Cell::load(pr);
    cell[2][2].rGrass2::Cell::load(pr);
    cell[2][3].rGrass2::Cell::load(pr);
    cell[2][4].rGrass2::Cell::load(pr);
    cell[3][0].rGrass2::Cell::load(pr);
    cell[3][1].rGrass2::Cell::load(pr);
    cell[3][2].rGrass2::Cell::load(pr);
    cell[3][3].rGrass2::Cell::load(pr);
    cell[3][4].rGrass2::Cell::load(pr);
    cell[4][0].rGrass2::Cell::load(pr);
    cell[4][1].rGrass2::Cell::load(pr);
    cell[4][2].rGrass2::Cell::load(pr);
    cell[4][3].rGrass2::Cell::load(pr);
    cell[4][4].rGrass2::Cell::load(pr);
    if (p_vb != nullptr) {
        p_vb->release();
        p_vb = nullptr;
        nDraw::VertexBuffer* t0 = new (16u) nDraw::VertexBuffer(vertex_count * 64u, nDraw::USAGE_DEFAULT, static_cast<const void*>(nullptr));
        p_vb = t0;
        void* t1 = t0->map(nDraw::MAP_WRITE_DISCARD);
        pr->read(t1, vertex_count * 64u);
        p_vb->unmap();
        return true;
    } else {
        nDraw::VertexBuffer* t0 = new (16u) nDraw::VertexBuffer(vertex_count * 64u, nDraw::USAGE_DEFAULT, static_cast<const void*>(nullptr));
        p_vb = t0;
        void* t1 = t0->map(nDraw::MAP_WRITE_DISCARD);
        pr->read(t1, vertex_count * 64u);
        p_vb->unmap();
        return true;
    }
}

const MtDTI& rGrass2Setting::getDTI() const {
    return rGrass2Setting::DTI;
}

rGrass2Setting::~rGrass2Setting() {
}

void rGrass2Setting::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSettingList", static_cast<MtObject*>(&mSettingList[0]), 33u, 8u);
}

MtUI* rGrass2Setting::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

__attribute__((weak)) bool rGrass2Setting::save(MtStream& out) {
    DDON_STUB("rGrass2Setting::save")
    return {};
}

__attribute__((weak)) bool rGrass2Setting::load(MtStream& in) {
    DDON_STUB("rGrass2Setting::load")
    return {};
}

MT_CTSTR rGrass2Setting::getExt() const {
    return "gr2s";
}

inline rGrass2Setting::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGrass2Setting::MyDTI rGrass2Setting::DTI("rGrass2Setting", &::cResource::DTI, 10624ul, 0u, 0u);

MtObject* rGrass2Setting::MyDTI::newInstance() const {
    return new (16u) rGrass2Setting;
}

