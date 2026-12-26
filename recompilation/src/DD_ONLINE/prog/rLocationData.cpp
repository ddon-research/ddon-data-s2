// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rLocationData.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#include "sWorldOffset.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rLocationData::getDTI() const {
    return rLocationData::DTI;
}

rLocationData::~rLocationData() {
    unsigned int i3 = 0;
    if (mArrayNum != 0) {
        do {
            mpArray[i3].~Data();
            i3 += 1u;
        } while (i3 < mArrayNum);
    }
    MtMemoryAllocator::getAllocator(rLocationData::DTI)->memFree(static_cast<void*>(mpArray));
    mpArray = nullptr;
    mArrayNum = 0;
}

MT_CTSTR rLocationData::getExt() const {
    return "lcd";
}

MT_CTSTR rLocationData::getName() const {
    return "rLocationData";
}

bool rLocationData::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    if (r.readU32() != 0x64636c) {
        return false;
    }
    u32 ver = r.readU32();
    if (ver != 16) {
        return false;
    }
    const u32 nArray = r.readU32();
    void* pArray = MtMemoryAllocator::getAllocator(rLocationData::DTI)->memAlloc(nArray * sizeof(Data), 16);
    for (u32 i = 0; i < nArray; i++) {
        Data* pData = new (&static_cast<Data*>(pArray)[i]) Data;
        pData->load(r);
    }
    this->mpArray = static_cast<Data*>(pArray);
    this->mArrayNum = nArray;
    return true;
}

rLocationData::Data* rLocationData::getData(u32 index) const {
    return &mpArray[index];
}

u32 rLocationData::getDataNum() const {
    return mArrayNum;
}

MtObject* rLocationData::MyDTI::newInstance() const {
    return new (16u) rLocationData;
}

const MtDTI& rLocationData::Data::getDTI() const {
    return rLocationData::Data::DTI;
}

void rLocationData::Data::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRadius", &mRadius, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAngle", &mAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRange", &mRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMessageNo", &mMessageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWarpPointId", &mWarpPointId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSafeZone", &mSafeZone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVersion", &mVersion, 0u, 0u);
}

MtUI* rLocationData::Data::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

bool rLocationData::Data::load(MtDataReader& r) {
    mPos = r.readV3();
    nDDOIO::readData(r, mRadius);
    nDDOIO::readData(r, mAngle);
    nDDOIO::readData(r, mRange);
    nDDOIO::readData(r, mMessageNo);
    nDDOIO::readData(r, mType);
    nDDOIO::readData(r, mWarpPointId);
    nDDOIO::readData(r, mSafeZone);
    return true;
}

bool rLocationData::Data::hitcheck(MtVector3& pl_pos, f32 pl_ang_y) {
    f32 angle = mAngle * 0.01745329424738884f;
    f32 range = mRange * 0.01745329424738884f;
    MtVector3 ofs_pos = sWorldOffset::getInstance()->getOffsetPos(mPos);
    if ((pl_pos - ofs_pos).length() > mRadius) {
        return false;
    }
    if (range > 0.0f && range < 6.2831854820251465f) {
        // workaround
        f32 t0 = pl_ang_y - angle + range * 0.5f;
        s32 t1 = static_cast<s32>(t0 / 6.2831854820251465f);
        f32 t2 = t0 - t1 * 6.2831854820251465f;
        f32 rot = t0 >= 0.0f ? t2 : t2 + 6.2831854820251465f;
        if (rot >= range) {
            return false;
        }
    }
    return true;
}

bool rLocationData::Data::hitcheck(MtVector3& pl_pos) {
    MtVector3 frame56(sWorldOffset::getInstance()->getOffsetPos(mPos));
    return !(__builtin_sqrtf((((pl_pos.x - frame56.x) * (pl_pos.x - frame56.x)) + ((pl_pos.y - frame56.y) * (pl_pos.y - frame56.y))) + ((pl_pos.z - frame56.z) * (pl_pos.z - frame56.z))) > mRadius);
}

MtObject* rLocationData::Data::MyDTI::newInstance() const {
    return new (16u) rLocationData::Data;
}

inline rLocationData::Data::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rLocationData::Data::MyDTI rLocationData::Data::DTI("rLocationData::Data", &::MtObject::DTI, 64ul, 0u, 0u);

inline rLocationData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rLocationData::MyDTI rLocationData::DTI("rLocationData", &::cResource::DTI, 128ul, 0u, 0u);

