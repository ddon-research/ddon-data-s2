// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rSoundPhysicsList.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "rSoundPhysicsRigidBody.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rSoundPhysicsList::getDTI() const {
    return rSoundPhysicsList::DTI;
}

inline rSoundPhysicsList::rSoundPhysicsList() {
    mAttr = 16;
    mHeader.Magic = 0x4C5053;
    mHeader.Version = 0x77DDBE00;
    memset(static_cast<void*>(&mHeader.NumMaterial), 0, 528ul);
    memset(static_cast<void*>(&mIndexTable[0]), 255, 260ul);
}

rSoundPhysicsList::~rSoundPhysicsList() {
    unsigned int i3 = 0;
    if (mHeader.NumMaterial != 0) {
        do {
            if (mSoundResource[i3] != nullptr) {
                mSoundResource[i3]->cResource::release();
                mSoundResource[i3] = nullptr;
            }
            i3 += 1u;
        } while (i3 < mHeader.NumMaterial);
    }
    memset(static_cast<void*>(&mSoundResource[0]), 0, 520ul);
    memset(static_cast<void*>(&mIndexTable[0]), 255, 260ul);
}

__attribute__((weak)) bool rSoundPhysicsList::load(MtStream& input) {
    DDON_STUB("rSoundPhysicsList::load")
    return {};
}

bool rSoundPhysicsList::save(MtStream& output) {
    MtDataWriter writer(output, 4096u, 4096u);
    writer.MtDataWriter::write(static_cast<const void*>(&mHeader), 16u);
    writer.MtDataWriter::write(static_cast<const void*>(&mIndexTable[0]), 260u);
    u32 i = 0;
    if (mHeader.NumMaterial != 0) {
        do {
            writer.writeString(&mSoundResource[i]->::cResource::mPath[0]);
            i += 1u;
        } while (i < mHeader.NumMaterial);
    }
    return true;
}

void rSoundPhysicsList::clear() {
    u32 i = 0;
    if (mHeader.NumMaterial != 0) {
        do {
            if (mSoundResource[i] != nullptr) {
                mSoundResource[i]->cResource::release();
                mSoundResource[i] = nullptr;
            }
            i += 1u;
        } while (i < mHeader.NumMaterial);
    }
    memset(static_cast<void*>(&mSoundResource[0]), 0, 520ul);
    memset(static_cast<void*>(&mIndexTable[0]), 255, 260ul);
}

MT_CTSTR rSoundPhysicsList::getExt() const {
    return "splr";
}

s32 rSoundPhysicsList::getIndex(const s32 material_no) {
    if (static_cast<unsigned int>(material_no + 1) <= 64) {
        return mIndexTable[material_no + 1];
    } else {
        return -1;
    }
}

rSoundPhysicsRigidBody* rSoundPhysicsList::getResource(const u32 index) {
    if (index <= 64u) {
        return mSoundResource[index];
    } else {
        return nullptr;
    }
}

inline rSoundPhysicsList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsList::MyDTI rSoundPhysicsList::DTI("rSoundPhysicsList", &::cResource::DTI, 912ul, 0u, 0u);

MtObject* rSoundPhysicsList::MyDTI::newInstance() const {
    return new (16u) rSoundPhysicsList;
}

