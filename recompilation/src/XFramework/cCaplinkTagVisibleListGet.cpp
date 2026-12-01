// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cCaplinkTagVisibleListGet.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "cCaplinkContext.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nCaplink::TagVisibleListGetAns::init() {
    // Approximate from the ELF
    this->::nCaplink::ContextListener::init();
    mTagVisibleInfoTbl.mAutoDelete = true;
    if (mTagVisibleInfoTbl.mLength != 0) {
        u32 v0_0 = mTagVisibleInfoTbl.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTagVisibleInfoTbl.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTagVisibleInfoTbl.mpArray[i0_3];
                v1_0 = mTagVisibleInfoTbl.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTagVisibleInfoTbl.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mTagVisibleInfoTbl.mpArray));
    }
    mTagVisibleInfoTbl.mpArray = nullptr;
    mTagVisibleInfoTbl.mBufsiz = 0;
    mTagVisibleInfoTbl.mLength = 0;
    mTotal = 0;
}

