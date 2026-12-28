// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rSoundRangeEqSet.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rSoundRangeEqSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundRangeEqSet::MyDTI rSoundRangeEqSet::DTI("rSoundRangeEqSet", &::cResource::DTI, 128ul, 0u, 0u);

inline rSoundRangeEqSet::RangeEqData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundRangeEqSet::RangeEqData::MyDTI rSoundRangeEqSet::RangeEqData::DTI("rSoundRangeEqSet::RangeEqData", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* rSoundRangeEqSet::MyDTI::newInstance() const {
    return new (16u) rSoundRangeEqSet;
}

rSoundRangeEqSet::~rSoundRangeEqSet() {
    unsigned int i3 = 0;
    if (mArrayDataNum != 0) {
        do {
            mpArrayData[i3].~RangeEqData();
            i3 += 1u;
        } while (i3 < mArrayDataNum);
    }
    MtMemoryAllocator::getAllocator(rSoundRangeEqSet::DTI)->memFree(static_cast<void*>(mpArrayData));
    mpArrayData = nullptr;
    mArrayDataNum = 0;
}

bool rSoundRangeEqSet::load(MtStream& in) {
    MtDataReader r(in, MtDataReader::DEFAULT_BUFFERSIZE);
    if (r.readU32() != NativeFileMagic) {
        return false;
    }
    if (r.readU32() != NativeFileVersion) {
        return false;
    }
    const u32 nArrayNum = r.readU32();
    void* pArrayData = nullptr;
    if (nArrayNum != 0) {
        pArrayData = getAllocator()->memAlloc(sizeof(RangeEqData) * nArrayNum, 16u);
        for (u32 i = 0; i < nArrayNum; i++) {
            RangeEqData* pData = new (static_cast<RangeEqData*>(pArrayData) + i) RangeEqData();
            pData->load(r);
        }
    }
    mpArrayData = static_cast<RangeEqData*>(pArrayData);
    mArrayDataNum = nArrayNum;
    return true;
}

bool rSoundRangeEqSet::save(MtStream& out) {
    MtDataWriter w(out, 4096u, 4096u);
    w.MtDataWriter::writeU32(0x51455253u);
    w.MtDataWriter::writeU32(1u);
    w.MtDataWriter::writeU32(mArrayDataNum);
    if (mArrayDataNum != 0) {
        for (unsigned int i0_9 = 0;;) {
            RangeEqData* t0 = mpArrayData;
            (&w)->writeU32(t0[i0_9].mId);
            (&w)->writeF32(t0[i0_9].mRange0);
            (&w)->writeF32(t0[i0_9].mRange1);
            (&w)->writeF32(t0[i0_9].mRange2);
            (&w)->writeF32(t0[i0_9].mRange3);
            if ((i0_9 + 1u) < mArrayDataNum) {
                i0_9 += 1u;
            } else {
                break;
            }
        }
    }
    return true;
}

MtObject* rSoundRangeEqSet::RangeEqData::MyDTI::newInstance() const {
    return new (16u) rSoundRangeEqSet::RangeEqData;
}

rSoundRangeEqSet::RangeEqData::~RangeEqData() {
}

void rSoundRangeEqSet::RangeEqData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRange0", &mRange0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRange1", &mRange1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRange2", &mRange2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRange3", &mRange3, 0u, 0u);
}

MtUI* rSoundRangeEqSet::RangeEqData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

const MtDTI& rSoundRangeEqSet::getDTI() const {
    return rSoundRangeEqSet::DTI;
}

MT_CTSTR rSoundRangeEqSet::getExt() const {
    return "sreq";
}

const MtDTI& rSoundRangeEqSet::RangeEqData::getDTI() const {
    return rSoundRangeEqSet::RangeEqData::DTI;
}

