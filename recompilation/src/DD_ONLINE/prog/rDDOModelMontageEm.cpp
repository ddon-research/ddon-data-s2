// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rDDOModelMontageEm.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uModel.h"

#include "../../MT/MtStream.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rDDOModelMontageEm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rDDOModelMontageEm::MyDTI rDDOModelMontageEm::DTI("rDDOModelMontageEm", &::cResource::DTI, 120ul, 0u, 0u);

MtObject* rDDOModelMontageEm::MyDTI::newInstance() const {
    return new (16u) rDDOModelMontageEm;
}

rDDOModelMontageEm::~rDDOModelMontageEm() {
    MtMemoryAllocator::getAllocator(rDDOModelMontageEm::DTI)->memFree(static_cast<void*>(mpHeader));
    mpHeader = nullptr;
}

void rDDOModelMontageEm::clear() {
    rDDOModelMontageEm::getAllocator()->memFree(static_cast<void*>(mpHeader));
    mpHeader = nullptr;
}

u32 rDDOModelMontageEm::applyMontage(uModel* pmod, u32 no, rDDOModelMontageEm::PARTS_DISP dispType, bool setColor) {
    if (mpHeader == nullptr || pmod == nullptr) {
        return no;
    }
    no = no % mpHeader->montage_max;
    if (mpHeader->mindex[no] == nullptr) {
        no = 0;
    }
    rDDOModelMontageEm::MONTAGE* pmtg = mpHeader->mindex[no];
    if (pmtg == nullptr) {
        return 0;
    }
    applyCore(pmod, pmtg, dispType, setColor);
    return no;
}

__attribute__((weak)) void rDDOModelMontageEm::applyCore(uModel* pmod, rDDOModelMontageEm::MONTAGE* pmtg, rDDOModelMontageEm::PARTS_DISP dispType, bool setColor) {
    DDON_STUB("rDDOModelMontageEm::applyCore")
    /* stub */
}

u32 rDDOModelMontageEm::applyMontageFirstSet(uModel* pmod, u32 no) {
    HEADER* v0_3 = mpHeader;
    u32 v5_6;
    if (v0_3 != nullptr) {
        if (pmod != nullptr) {
            u32 v0_1 = v0_3->montage_max;
            unsigned int v3_0;
            if (no <= 4u) {
                unsigned int i0_0 = 1;
                u32 max;
                for (;;) {
                    if (i0_0 >= v0_1) {
                        v3_0 = i0_0;
                        break;
                    } else {
                        if (v0_3->mindex[i0_0] == nullptr) {
                            v3_0 = i0_0;
                            break;
                        }
                    }
                    if ((i0_0 + 1u) <= 4u) {
                        i0_0 = i0_0 + 1u;
                    } else {
                        max = i0_0 + 1u;
                        v3_0 = max;
                        break;
                    }
                }
            } else {
                v3_0 = v0_1;
            }
            MONTAGE* * v4_0 = v0_3->mindex;
            unsigned int v4_3;
            if (v4_0[no % v3_0] == nullptr) {
                v4_3 = 0;
            } else {
                v4_3 = no % v3_0;
            }
            if (v4_0[v4_3] == nullptr) {
                v5_6 = 0;
            } else {
                applyCore(pmod, v4_0[v4_3], PARTS_ON, true);
                v5_6 = v4_3;
            }
        } else {
            v5_6 = no;
        }
    } else {
        v5_6 = no;
    }
    return v5_6;
}

bool rDDOModelMontageEm::load(MtStream& in) {
    u32 size = in.getLength();
    mpHeader = static_cast<HEADER*>(getAllocator()->memAlloc(size, 16u));
    in.read(mpHeader, size);
    if (mpHeader->magic != 0x00454d44u) {
        return false;
    }
    if (mpHeader->version != DATA_VERSION) {
        return false;
    }
    mpHeader->parts = reinterpret_cast<PARTS*>(reinterpret_cast<uintptr>(mpHeader->parts) + reinterpret_cast<uintptr>(mpHeader));
    mpHeader->mindex = reinterpret_cast<MONTAGE**>(reinterpret_cast<uintptr>(mpHeader->mindex) + reinterpret_cast<uintptr>(mpHeader));
    mpHeader->montage = reinterpret_cast<MONTAGE*>(reinterpret_cast<uintptr>(mpHeader->montage) + reinterpret_cast<uintptr>(mpHeader));
    mpHeader->cindex = reinterpret_cast<COLOR_INFO*>(reinterpret_cast<uintptr>(mpHeader->cindex) + reinterpret_cast<uintptr>(mpHeader));
    for (u32 i = 0; i < mpHeader->montage_max; ++i) {
        if (mpHeader->mindex[i] != nullptr) {
            mpHeader->mindex[i] = reinterpret_cast<MONTAGE*>(reinterpret_cast<uintptr>(mpHeader->mindex[i]) + reinterpret_cast<uintptr>(mpHeader));
        }
    }
    return true;
}

const MtDTI& rDDOModelMontageEm::getDTI() const {
    return rDDOModelMontageEm::DTI;
}

MT_CTSTR rDDOModelMontageEm::getExt() const {
    return "dme";
}

