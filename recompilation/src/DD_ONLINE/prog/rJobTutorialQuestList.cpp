// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rJobTutorialQuestList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#include "nQuest.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rJobTutorialQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rJobTutorialQuestList::MyDTI rJobTutorialQuestList::DTI("rJobTutorialQuestList", &::cResource::DTI, 144ul, 0u, 0u);

inline rJobTutorialQuestList::cQuestId::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rJobTutorialQuestList::cQuestId::MyDTI rJobTutorialQuestList::cQuestId::DTI("rJobTutorialQuestList::cQuestId", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* rJobTutorialQuestList::MyDTI::newInstance() const {
    return new (16u) rJobTutorialQuestList;
}

u32 rJobTutorialQuestList::getJobTutorialQuestNum() const {
    return mJobTutorialList.mLength;
}

nQuest::QUEST_ID rJobTutorialQuestList::getJobTutorialQuestId(u32 idx) const {
    if (idx < mJobTutorialList.mLength) {
        return nQuest::QUEST_ID(static_cast<rJobTutorialQuestList::cQuestId*>(mJobTutorialList.mpArray[idx])->getQuestId());
    } else {
        return nQuest::INVALID_QUEST_ID;
    }
}

rJobTutorialQuestList::~rJobTutorialQuestList() {
    if (mJobTutorialList.mLength != 0) {
        u32 v0_0 = mJobTutorialList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mJobTutorialList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mJobTutorialList.mpArray[i0_3];
                v1_0 = mJobTutorialList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mJobTutorialList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mJobTutorialList.mpArray));
    }
    mJobTutorialList.mpArray = nullptr;
    mJobTutorialList.mBufsiz = 0;
    mJobTutorialList.mLength = 0;
}

void rJobTutorialQuestList::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mJobTutorialList", static_cast<MtObject*>(&mJobTutorialList), 0u, 0u);
}

bool rJobTutorialQuestList::save(MtStream& out) {
    MtDataWriter w(out, 4096u, 4096u);
    (&w)->writeU32(0x51544Au);
    (&w)->writeU16(static_cast<u16>(1));
    (&w)->writeU32(mJobTutorialList.mLength);
    if (mJobTutorialList.mLength == 0) {
        return true;
    }
    unsigned int i3 = 0;
    do {
        (&w)->writeU32(static_cast<cQuestId*>(mJobTutorialList.getBuffer()[static_cast<int>(i3)])->mQuestId);
        i3 += 1u;
    } while (i3 < mJobTutorialList.mLength);
    return true;
}

bool rJobTutorialQuestList::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    if ((&r)->readU32() == 0x51544A) {
        if ((&r)->readU16() == 1) {
            nDDOIO::readMtArray(r, mJobTutorialList);
            return true;
        }
    }
    return false;
}

MtObject* rJobTutorialQuestList::cQuestId::MyDTI::newInstance() const {
    return new (16u) rJobTutorialQuestList::cQuestId;
}

rJobTutorialQuestList::cQuestId::~cQuestId() {
}

void rJobTutorialQuestList::cQuestId::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
}

const MtDTI& rJobTutorialQuestList::getDTI() const {
    return rJobTutorialQuestList::DTI;
}

MT_CTSTR rJobTutorialQuestList::getExt() const {
    return "jtq";
}

const MtDTI& rJobTutorialQuestList::cQuestId::getDTI() const {
    return rJobTutorialQuestList::cQuestId::DTI;
}

template MtTypedArray<rJobTutorialQuestList::cQuestId>::~MtTypedArray();

template void nDDOIO::readMtArray(MtDataReader&, MtTypedArray<rJobTutorialQuestList::cQuestId>&);

