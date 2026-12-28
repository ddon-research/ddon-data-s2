// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtDTI.h"
#include "MtCRC.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtDTI* MtDTI::mpHashTable[256];

MtDTI::MtDTI() {
}

MtDTI::MtDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr, u32 alloc_id) {
    mName = class_name;
    mSize = size >> 2;
    mAttr = attr;
    mpLink = nullptr;
    if (id == 0) {
        id = MtCRC::getCRC(class_name, 0xffffffff) & 0x7fffffff;
    }
    mID = id;
    mAllocatorIndex = alloc_id;
    if (ps == nullptr) {
        ps = &mDTI;
    }
    mpParent = ps;
    if (ps->mpChild != nullptr) {
        MtDTI* pnext = ps->mpChild;
        while (pnext->mpNext != nullptr) {
            pnext = pnext->mpNext;
        }
        pnext->mpNext = this;
        mpNext = nullptr;
    } else {
        ps->mpChild = this;
    }
    MtDTI* plink = mpHashTable[id & 0xff];
    if (plink != nullptr) {
        while (plink != nullptr) {
            if (plink->mpLink == nullptr) {
                plink->mpLink = this;
                break;
            }
            plink = plink->mpLink;
        }
    } else {
        mpHashTable[id & 0xff] = this;
    }
}

const MtDTI* MtDTI::from(MT_CTSTR name, const MtDTI& root) {
    if (name != nullptr) {
        if ((root.mName != nullptr) && (strcmp(root.mName, name) == 0)) {
            return &root;
        }
        return root.getType(name);
    } else {
        return nullptr;
    }
}

MtDTI* MtDTI::getType(MT_CTSTR name) const {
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

const MtDTI* MtDTI::from(u32 id) {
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

void MtDTI::sort() {
    MtDTI* pentry = nullptr;
    MtDTI* pchild = nullptr;
    while (mpChild != nullptr) {
        MtDTI* pdti = mpChild;
        MtDTI* pmin = mpChild;
        MtDTI* pminprev = nullptr;
        MtDTI* pprev = nullptr;
        while (pdti != nullptr) {
            if (strcmp(pmin->mName, pdti->mName) > 0) {
                pmin = pdti;
                pminprev = pprev;
            }
            pprev = pdti;
            pdti = pdti->mpNext;
        }
        if (pminprev != nullptr) {
            pminprev->mpNext = pmin->mpNext;
            pmin->mpNext = nullptr;
        } else {
            mpChild = pmin->mpNext;
            pmin->mpNext = nullptr;
        }
        if (pchild != nullptr) {
            pchild->mpNext = pmin;
            pchild = pmin;
        } else {
            pentry = pmin;
            pchild = pmin;
        }
    }
    mpChild = pentry;
    MtDTI* pdti = mpChild;
    while (pdti != nullptr) {
        pdti->sort();
        pdti = pdti->mpNext;
    }
}

void MtDTI::init() {
    MtDTI::mDTI.sort();
}

void MtDTI::updateChildAlloc() {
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

MtObject* MtDTI::newInstance() const {
    return nullptr;
}

