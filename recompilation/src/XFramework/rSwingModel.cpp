// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include "rSwingModel.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtFile.h"
#include "../MT/MtFilePath.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "../MT/MtTime.h"
#include "cResource.h"
#include "nDrawVertexBuffer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rSwingModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSwingModel::MyDTI rSwingModel::DTI("rSwingModel", &::cResource::DTI, 144ul, 0u, 0u);

MtObject* rSwingModel::MyDTI::newInstance() const {
    return new (16u) rSwingModel;
}

void rSwingModel::usage() {
}

rSwingModel::~rSwingModel() {
    PRIMITIVE_QUANT_INFO* t0 = mpPrimQuantInfo;
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(rSwingModel::DTI)->memFree(static_cast<void*>(t0));
        mpPrimQuantInfo = nullptr;
    }
    if (mpVertexBuffer == nullptr) {
        return;
    }
    mpVertexBuffer->release();
    mpVertexBuffer = nullptr;
}

void rSwingModel::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSwingMode", &mSwingMode, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrequencyFactor", &mFrequencyFactor, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAdjustPosition", &mAdjustPosition, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAdjustNormalTangent", &mAdjustNormalTangent, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseWorldPosition", &mUseWorldPosition, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHighPrecisionMode", &mHighPrecisionMode, 1u, 0u);
}

bool rSwingModel::save(MtStream& out) {
    return false;
}

bool rSwingModel::load(MtStream& in) {
    HEADER header;
    in.read(&header, sizeof(HEADER));
    if (header.magic != HEADER_MAGIC) {
        return false;
    }
    if (header.version != DATA_VERSION) {
        return false;
    }
    u32 prim_count = 0u;
    in.read(&prim_count, 4u);
    u64 t3 = prim_count;
    u64 t4 = t3 * sizeof(PRIMITIVE_QUANT_INFO);
    PRIMITIVE_QUANT_INFO* t0 = static_cast<PRIMITIVE_QUANT_INFO*>(MtMemoryAllocator::getAllocator(rSwingModel::DTI)->memAlloc(t4, 16u));
    if (t3 != 0u) {
        PRIMITIVE_QUANT_INFO* t1 = t0;
        PRIMITIVE_QUANT_INFO* t5 = t0 + t3;
        do {
            t1->quant_scale = MtVector3();
            t1->quant_offset = MtVector3();
            ++t1;
        } while (t1 != t5);
    }
    this->mpPrimQuantInfo = t0;
    in.read(t0, prim_count * sizeof(PRIMITIVE_QUANT_INFO));
    u32 vertex_buffer_size;
    in.read(&vertex_buffer_size, 4u);
    bool check = true;
    if (vertex_buffer_size != 0u) {
        nDraw::VertexBuffer* t2 = new (16u) nDraw::VertexBuffer(vertex_buffer_size, nDraw::USAGE_DEFAULT, nullptr);
        this->mpVertexBuffer = t2;
        void* pdata = t2->map(nDraw::MAP_WRITE_DISCARD);
        check = (pdata != nullptr);
        if (check) {
            in.read(pdata, vertex_buffer_size);
            this->mpVertexBuffer->unmap();
        }
    } else {
        if (this->mpPrimQuantInfo != nullptr) {
            PRIMITIVE_QUANT_INFO* t6 = this->mpPrimQuantInfo;
            MtMemoryAllocator::getAllocator(rSwingModel::DTI)->memFree(t6);
            this->mpPrimQuantInfo = nullptr;
        }
    }
    in.read(&this->mSwingMode, 4u);
    in.read(&this->mFrequencyFactor, 4u);
    in.read(&this->mHighPrecisionMode, 1u);
    in.read(&this->mAdjustPosition, 1u);
    in.read(&this->mAdjustNormalTangent, 1u);
    in.read(&this->mUseWorldPosition, 1u);
    return check;
}

MtTime rSwingModel::getUpdateTime(MT_CTSTR fullpath) {
    MtTime time = cResource::getUpdateTime(fullpath);
    MtFile::FileInfo info;
    MtFilePath path(fullpath);
    MT_CHAR cipath[1024];
    sprintf(cipath, "%s\\%s.mod", path.getDir(), path.getFileTitle());
    if (MtFile::findFile(info, cipath)) {
        if (info.mLastWrite.getTime() > time.getTime()) {
            time = info.mLastWrite;
        }
    }
    sprintf(cipath, "%s\\%s.mdi", path.getDir(), path.getFileTitle());
    if (MtFile::findFile(info, cipath)) {
        if (info.mLastWrite.getTime() > time.getTime()) {
            time = info.mLastWrite;
        }
    }
    return time;
}

const MtDTI& rSwingModel::getDTI() const {
    return rSwingModel::DTI;
}

MT_CTSTR rSwingModel::getExt() const {
    return "swm";
}

