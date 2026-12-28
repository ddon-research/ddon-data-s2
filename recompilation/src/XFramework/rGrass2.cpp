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

inline rGrass2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGrass2::MyDTI rGrass2::DTI("rGrass2", &::cResource::DTI, 240ul, 0u, 0u);

inline rGrass2Setting::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGrass2Setting::MyDTI rGrass2Setting::DTI("rGrass2Setting", &::cResource::DTI, 10624ul, 0u, 0u);

MtObject* rGrass2::MyDTI::newInstance() const {
    return new (16u) rGrass2;
}

void rGrass2::usage() {
}

MtObject* rGrass2Setting::MyDTI::newInstance() const {
    return new (16u) rGrass2Setting;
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

bool rGrass2Setting::save(MtStream& out) {
    bool ret = true;
    u32 version = VERSION;
    out.write(&version, sizeof(u32));
    u32 num = sizeof(mSettingList) / sizeof(mSettingList[0]);
    out.write(&num, sizeof(u32));
    for (u32 i = 0; i < num; i++) {
        ret &= mSettingList[i].save(out);
    }
    return ret;
}

bool rGrass2Setting::load(MtStream& in) {
    u32 version = 0;
    in.read(&version, sizeof(u32));
    if (version != VERSION) {
        return false;
    }
    u32 num = 0;
    in.read(&num, sizeof(u32));
    if (num != sizeof(mSettingList) / sizeof(mSettingList[0])) {
        return false;
    }
    bool ret = true;
    for (u32 i = 0; i < num; i++) {
        ret &= mSettingList[i].load(in);
    }
    return ret;
}

rGrass2::~rGrass2() {
    if (mpCluster != nullptr) {
        delete[] mpCluster;
        mpCluster = nullptr;
    }
    for (u32 i = 0; i < 3; i++) {
        if (mpSetting[i] != nullptr) {
            mpSetting[i]->release();
            mpSetting[i] = nullptr;
        }
    }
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

bool rGrass2::saveEx(MtStream& out, cResource::CONVERT_TYPE convert_type) {
    if (!mpCluster) {
        return false;
    }
    MtDataWriter* pw;
    switch (convert_type) {
    case cResource::CONVERT_360:
    case cResource::CONVERT_PS3:
        pw = new MtREDataWriter(out, 4096, 4096);
        break;
    default:
        pw = new MtDataWriter(out, 4096, 4096);
        break;
    }
    pw->writeU32(mHeader.MAGIC);
    pw->writeU16(mHeader.DATA_VERSION);
    pw->writeU8(mHeader.MAX_PARTITION);
    pw->writeU8(mHeader.MAX_CHANNEL);
    pw->writeU32(mOnlineMode);
    pw->writeU32(mVertexOnNative);
    pw->writeU32(mChannelMask);
    pw->writeF32(mDensity);
    pw->writeF32(mClusterSize);
    pw->writeF32(mMinThreshold);
    pw->writeF32(mMaxThreshold);
    pw->writeF32(mMinScale);
    pw->writeF32(mMaxScale);
    pw->writeF32(mAxisBlend);
    pw->writeF32(mAxisOffset);
    MtFloat3 tmp = mAABB.minpos;
    pw->writeF32(tmp.x);
    pw->writeF32(tmp.y);
    pw->writeF32(tmp.z);
    tmp = mAABB.maxpos;
    pw->writeF32(tmp.x);
    pw->writeF32(tmp.y);
    pw->writeF32(tmp.z);
    u32 valid_cluster_num = 0;
    for (u32 i = 0; i < mClusterNum; i++) {
        for (u32 ch = 0; ch < 3; ch++) {
            if (mpCluster[i].valid_count[ch]) {
                valid_cluster_num++;
                break;
            }
        }
    }
    pw->writeU32(valid_cluster_num);
    bool ret = true;
    for (u32 i = 0; i < mClusterNum; i++) {
        for (u32 ch = 0; ch < 3; ch++) {
            if (mpCluster[i].valid_count[ch]) {
                mpCluster[i].save(pw, convert_type, mVertexOnNative);
                break;
            }
        }
    }
    for (u32 i = 0; i < 3; i++) {
        if (mpSetting[i]) {
            MT_CTSTR p_path = mpSetting[i]->getPath();
            u32 length = MtString(p_path).length();
            pw->writeU32(length);
            pw->writeString(p_path);
        } else {
            u32 length = 0;
            pw->writeU32(length);
        }
    }
    delete pw;
    return ret;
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

bool rGrass2::load(MtStream& in) {
    MtDataReader r(in, 4096);
    MtDataReader* pr = &r;
    Header head;
    head.MAGIC = pr->readU32();
    head.DATA_VERSION = pr->readU16();
    head.MAX_PARTITION = pr->readU8();
    head.MAX_CHANNEL = pr->readU8();
    if (memcmp(&head, &mHeader, sizeof(head)) != 0) {
        return false;
    }
    mOnlineMode = pr->readU32();
    mVertexOnNative = pr->readU32();
    mChannelMask = pr->readU32();
    mDensity = pr->readF32();
    mClusterSize = pr->readF32();
    mMinThreshold = pr->readF32();
    mMaxThreshold = pr->readF32();
    mMinScale = pr->readF32();
    mMaxScale = pr->readF32();
    mAxisBlend = pr->readF32();
    mAxisOffset = pr->readF32();
    mAABB.minpos.x = pr->readF32();
    mAABB.minpos.y = pr->readF32();
    mAABB.minpos.z = pr->readF32();
    mAABB.maxpos.x = pr->readF32();
    mAABB.maxpos.y = pr->readF32();
    mAABB.maxpos.z = pr->readF32();
    mClusterNum = pr->readU32();
    mpCluster = new Cluster[mClusterNum];
    bool ret = true;
    for (u32 i = 0; i < mClusterNum; i++) {
        mpCluster[i].load(pr, mVertexOnNative);
    }
    for (u32 i = 0; i < 3; i++) {
        u32 length = pr->readU32();
        if (length) {
            MT_CHAR path[64];
            pr->readString(path, 64);
            rGrass2Setting* p_Setting = static_cast<rGrass2Setting*>(sResource::getInstance()->create(rGrass2Setting::DTI, path, 1));
            if (mpSetting[i]) {
                mpSetting[i]->release();
                mpSetting[i] = nullptr;
            }
            mpSetting[i] = p_Setting;
        }
    }
    if (!mVertexOnNative) {
        generate();
    }
    return ret;
}

bool rGrass2::Cluster::load(MtDataReader* pr, bool native_mode) {
    rg.mRandom[0] = pr->readU32();
    rg.mRandom[1] = pr->readU32();
    rg.mRandom[2] = pr->readU32();
    rg.mRandom[3] = pr->readU32();
    aabb.minpos.x = pr->readF32();
    aabb.minpos.y = pr->readF32();
    aabb.minpos.z = pr->readF32();
    aabb.maxpos.x = pr->readF32();
    aabb.maxpos.y = pr->readF32();
    aabb.maxpos.z = pr->readF32();
    for (u32 i = 0; i < 3; i++) {
        valid_count[i] = pr->readU32();
    }
    sum_rate = pr->readF64();
    for (u32 i = 0; i < 5; i++) {
        for (u32 j = 0; j < 5; j++) {
            cell[i][j].load(pr);
        }
    }
    if (!native_mode) {
        triangle_count = pr->readU32();
        p_triangle = new Triangle[triangle_count];
        for (u32 i = 0; i < triangle_count; i++) {
            p_triangle[i].load(pr);
        }
    } else {
        p_grass = new Grass;
        p_grass->load(pr);
    }
    return true;
}

void rGrass2::generate() {
    if (mOnlineMode) {
        return;
    }
    for (u32 i = 0; i < mClusterNum; i++) {
        Cluster* p_cluster = &mpCluster[i];
        if (p_cluster->p_grass) {
            delete p_cluster->p_grass;
            p_cluster->p_grass = nullptr;
        }
        p_cluster->p_grass = new Grass;
        generator(p_cluster, *p_cluster->p_grass, 0xffffffff, false);
        memcpy(p_cluster->p_grass->cell, p_cluster->cell, sizeof(p_cluster->cell));
        MtAABB aabb = MtAABB::Empty;
        for (u32 cx = 0; cx < 5; cx++) {
            for (u32 cy = 0; cy < 5; cy++) {
                aabb.inflate(p_cluster->cell[cx][cy].aabb);
            }
        }
        MtVector3 new_size = aabb.maxpos - aabb.minpos;
        MtVector3 old_size = p_cluster->aabb.maxpos - p_cluster->aabb.minpos;
        if (new_size.x + new_size.y + new_size.z < old_size.x + old_size.y + old_size.z) {
            p_cluster->aabb = aabb;
        }
    }
}

__attribute__((weak)) bool rGrass2::generator(rGrass2::Cluster* p_cluster, rGrass2::Grass& grass, u32 trial, bool test_mode) {
    DDON_STUB("rGrass2::generator")
    return {};
}

__attribute__((weak)) void rGrass2::Grass::refresh() {
    checked_vertex_count = 0;
    vertex_count = 0;
    vertex_group_count[0] = 0;
    vertex_group_count[1] = 0;
    vertex_group_count[2] = 0;
    for (u32 x = 0; x < 5; ++x) {
        for (u32 y = 0; y < 5; ++y) {
            cell[x][y].aabb = MtAABB::Empty;
            cell[x][y].set[0].offset = 0;
            cell[x][y].set[0].count = 0;
            cell[x][y].set[1].offset = 0;
            cell[x][y].set[1].count = 0;
            cell[x][y].set[2].offset = 0;
            cell[x][y].set[2].count = 0;
        }
    }
    if (p_vb) {
        p_vb->release();
        p_vb = nullptr;
    }
    finished = false;
}

bool rGrass2::Triangle::save(MtDataWriter* pw) {
    if (pw == nullptr) {
        return false;
    }
    pw->writeF64(rate);
    pw->writeU32(tex_lm_id);
    pw->writeU32(tex_om_id);
    for (u32 i = 0; i < 3; i++) {
        pw->writeF32(vertex[i].x);
        pw->writeF32(vertex[i].y);
        pw->writeF32(vertex[i].z);
        for (u32 j = 0; j < 3; j++) {
            pw->writeU32(channel[j][i]);
        }
        pw->writeU32(density[i]);
        pw->writeU32(irradiance[i]);
        pw->writeU32(ambient[i]);
        pw->writeF32(texcoord_u[i]);
        pw->writeF32(texcoord_v[i]);
    }
    pw->flush();
    return true;
}

bool rGrass2::Triangle::load(MtDataReader* pr) {
    if (pr == nullptr) {
        return false;
    }
    rate = pr->readF64();
    tex_lm_id = pr->readU32();
    tex_om_id = pr->readU32();
    for (u32 i = 0; i < 3; i++) {
        vertex[i].x = pr->readF32();
        vertex[i].y = pr->readF32();
        vertex[i].z = pr->readF32();
        for (u32 j = 0; j < 3; j++) {
            channel[j][i] = pr->readU32();
        }
        density[i] = pr->readU32();
        irradiance[i] = pr->readU32();
        ambient[i] = pr->readU32();
        texcoord_u[i] = pr->readF32();
        texcoord_v[i] = pr->readF32();
    }
    return true;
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

void rGrass2::Cluster::debug() {
}

const MtDTI& rGrass2Setting::getDTI() const {
    return rGrass2Setting::DTI;
}

MT_CTSTR rGrass2Setting::getExt() const {
    return "gr2s";
}

const MtDTI& rGrass2::getDTI() const {
    return rGrass2::DTI;
}

MT_CTSTR rGrass2::getExt() const {
    return "gr2";
}

MtColorF rGrass2::getTexel(u32 tex_id, f32 u, f32 v) {
    MtColorF result;
    result = MtColorF::White;
    return result;
}

inline void* rGrass2::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rGrass2::DTI.::MtDTI::getID());
}

inline rGrass2::rGrass2() {
    setAttribute(ATTR_NATIVE | ATTR_SAVEABLE);
    mpCluster = nullptr;
    mClusterSize = 5000.0f;
    mDensity = 1.0f;
    for (u32 i = 0; i < 3; i++) {
        mpSetting[i] = nullptr;
    }
    mHeader.MAGIC = 0x53524750;
    mHeader.DATA_VERSION = DATA_VERSION;
    mHeader.MAX_CHANNEL = MAX_CHANNEL;
    mHeader.MAX_PARTITION = MAX_PARTITION;
    mMinThreshold = 0.1f;
    mMaxThreshold = 1.0f;
    mMinScale = 0.2f;
    mMaxScale = 1.0f;
    mAxisBlend = 1.0f;
    mAxisOffset = 0.0f;
    mChannelMask = 0xffffffff;
    mFragmentMode = false;
    mOnlineMode = false;
    mVertexOnNative = true;
    mAABB = MtAABB::Empty;
}

inline rGrass2::Cluster::Cluster() : rg(88675123) {
    p_grass = nullptr;
    p_triangle = nullptr;
    triangle_count = 0;
    for (u32 i = 0; i < 3; i++) {
        valid_count[i] = 0;
    }
    sum_rate = 0.0;
}

inline rGrass2::Cluster::~Cluster() {
    // unproven
    if (p_grass != nullptr) {
        delete p_grass;
        p_grass = nullptr;
    }
    if (p_triangle != nullptr) {
        delete[] p_triangle;
        p_triangle = nullptr;
    }
}

