// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rSoundBossBgm.h"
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rSoundBossBgm::getDTI() const {
    return rSoundBossBgm::DTI;
}

rSoundBossBgm::~rSoundBossBgm() {
    unsigned int i3 = 0;
    if (mArrayDataNum != 0) {
        do {
            mpArrayData[i3].~cSoundBossBgm();
            i3 += 1u;
        } while (i3 < mArrayDataNum);
    }
    MtMemoryAllocator::getAllocator(rSoundBossBgm::DTI)->memFree(static_cast<void*>(mpArrayData));
    mpArrayData = nullptr;
    mArrayDataNum = 0;
}

bool rSoundBossBgm::load(MtStream& in) {
    MtDataReader r(in, MtDataReader::DEFAULT_BUFFERSIZE);
    u32 magic = r.readU32();
    u32 version = r.readU32();
    if (magic != static_cast<u32>(NativeFileMagic) || version != static_cast<u32>(NativeVersion)) {
        return false;
    }
    u32 nArrayNum = r.readU32();
    void* pArrayData = nullptr;
    if (nArrayNum != 0) {
        pArrayData = MtMemoryAllocator::getAllocator(rSoundBossBgm::DTI)->memAlloc(sizeof(cSoundBossBgm) * nArrayNum, 16u);
        for (u32 i = 0; i < nArrayNum; i++) {
            cSoundBossBgm* pData = new (&static_cast<cSoundBossBgm*>(pArrayData)[i]) cSoundBossBgm();
            pData->load(r);
        }
    }
    this->mpArrayData = static_cast<cSoundBossBgm*>(pArrayData);
    this->mArrayDataNum = nArrayNum;
    return true;
}

bool rSoundBossBgm::save(MtStream& out) {
    MtDataWriter w(out, 4096u, 4096u);
    (&w)->writeS32(4342355);
    (&w)->writeS32(1);
    (&w)->writeU32(mArrayDataNum);
    if (mArrayDataNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            cSoundBossBgm* t3 = mpArrayData;
            (&w)->writeU32(t3[i0_3].mEnemyId);
            (&w)->writeU32(t3[i0_3].mBgmNo);
            (&w)->writeU64(t3[i0_3].mSrqrId);
            if ((i0_3 + 1u) < mArrayDataNum) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    return true;
}

MT_CTSTR rSoundBossBgm::getExt() const {
    return "sbb";
}

rSoundBossBgm::cSoundBossBgm* rSoundBossBgm::getBossBgmInfo(u32 enemyId) {
    u32 listNum = getListNum();
    cSoundBossBgm* pData;
    for (u32 i = 0; i < listNum; i++) {
        pData = &mpArrayData[i];
        if (pData->mEnemyId == enemyId) {
            return pData;
        }
    }
    return nullptr;
}

MtObject* rSoundBossBgm::MyDTI::newInstance() const {
    return new (16u) rSoundBossBgm;
}

const MtDTI& rSoundBossBgm::cSoundBossBgm::getDTI() const {
    return rSoundBossBgm::cSoundBossBgm::DTI;
}

rSoundBossBgm::cSoundBossBgm::~cSoundBossBgm() {
}

void rSoundBossBgm::cSoundBossBgm::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnemyId", &mEnemyId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBgmNo", &mBgmNo, 0u, 0u);
}

MtObject* rSoundBossBgm::cSoundBossBgm::MyDTI::newInstance() const {
    return new (16u) rSoundBossBgm::cSoundBossBgm;
}

inline rSoundBossBgm::cSoundBossBgm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundBossBgm::cSoundBossBgm::MyDTI rSoundBossBgm::cSoundBossBgm::DTI("rSoundBossBgm::cSoundBossBgm", &::MtObject::DTI, 24ul, 0u, 0u);

inline rSoundBossBgm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundBossBgm::MyDTI rSoundBossBgm::DTI("rSoundBossBgm", &::cResource::DTI, 128ul, 0u, 0u);

