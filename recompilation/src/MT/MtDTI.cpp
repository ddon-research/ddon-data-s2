// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtDTI.h"
#include "MtCRC.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtDTI::MtDTI() {
}

MtDTI::MtDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr, u32 alloc_id) {
    DDON_STUB("MtDTI::MtDTI")
    /* stub */
}

__attribute__((weak)) const MtDTI* MtDTI::from(MT_CTSTR name, const MtDTI& root) {
    if (name == nullptr) {
        return nullptr;
    }
    if (root.mName != nullptr && strcmp(root.mName, name) == 0) {
        return &root;
    }
    return root.getType(name);
}

const MtDTI* MtDTI::from(u32 id) {
    // Approximate from the ELF
    MtDTI* v2_0;
    if (MtDTI::mpHashTable[static_cast<unsigned char>(id)] == nullptr) {
        v2_0 = nullptr;
    } else {
        for (MtDTI* v0_0 = MtDTI::mpHashTable[static_cast<unsigned char>(id)];;) {
            if (v0_0->mID != id) {
                if (v0_0->mpLink != nullptr) {
                    v0_0 = v0_0->mpLink;
                } else {
                    break;
                }
            } else {
                v2_0 = v0_0;
                return v2_0;
            }
        }
        v2_0 = nullptr;
    }
    return v2_0;
}

void MtDTI::trace() {
    // Approximate from the ELF
    u32 i = 0;
    MtDTI* * v1_0;
    for (;;) {
        v1_0 = &MtDTI::mpHashTable[i];
        for (;;) {
            if ((*v1_0) != nullptr) {
                v1_0 = &(*v1_0)->mpLink;
            } else {
                break;
            }
        }
        if ((i + 1u) != 256) {
            i = i + 1u;
        } else {
            break;
        }
    }
}

void MtDTI::init() {
    MtDTI::mDTI.sort();
}

MtObject* MtDTI::newInstance() const {
    return nullptr;
}

__attribute__((weak)) void MtDTI::sort() {
    DDON_STUB("MtDTI::sort")
    /* stub */
}

MtDTI* MtDTI::getType(MT_CTSTR name) const {
    // Approximate from the ELF
    MtDTI* pt = mpChild;
    MtDTI* v1_0;
    for (;;) {
        if (pt == nullptr) {
            v1_0 = nullptr;
            break;
        } else {
            if (strcmp(pt->mName, name) != 0) {
                MtDTI* ppt = pt->getType(name);
                if (ppt != nullptr) {
                    v1_0 = ppt;
                    break;
                } else {
                    pt = pt->mpNext;
                }
            } else {
                v1_0 = pt;
                break;
            }
        }
    }
    return v1_0;
}

void MtDTI::updateChildAlloc() {
    // Approximate from the ELF
    if (mpChild != nullptr) {
        for (MtDTI* p_child = mpChild;;) {
            p_child->mAllocatorIndex = mAllocatorIndex;
            p_child->updateChildAlloc();
            if (p_child->mpNext != nullptr) {
                p_child = p_child->mpNext;
            } else {
                break;
            }
        }
    }
}

MtDTI* MtDTI::mpHashTable[256];

