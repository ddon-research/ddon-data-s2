// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "MtMemoryAllocator.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemory.h"
#include "MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void recursiveSetAllocator(MtDTI* p_dti, const MtMemoryAllocator::Initializer& init);
extern MemoryAllocatorType elf_AllocatorRegistry_25bbf08 __asm__("_ZL17AllocatorRegistry") __attribute__((visibility("hidden")));

static MT_STR gWorkBuffer;

MtMemoryAllocator::Initializer::Initializer(u32 max_entry) {
    mMaxEntryNum = max_entry;
    mEntryNum = 0;
    mAllocIdTable = nullptr;
    mAllocIdTable = static_cast<MtMemoryAllocator::Initializer::Entry* *>((*::MtMemory::mpAllocatorType)->memAlloc(static_cast<size_t>(max_entry) * 8, 16u));
}

MtMemoryAllocator::Initializer::~Initializer() {
    if (mEntryNum != 0) {
        u32 v0_0 = mEntryNum;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            MtMemoryAllocator::Initializer::Entry* t0 = mAllocIdTable[i0_3];
            if (t0 == nullptr) {
                v1_0 = v0_0;
            } else {
                (*::MtMemory::mpAllocatorType)->memFree(static_cast<void*>(t0->obj_name));
                (*::MtMemory::mpAllocatorType)->memFree(static_cast<void*>(t0));
                v1_0 = mEntryNum;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    (*::MtMemory::mpAllocatorType)->memFree(static_cast<void*>(mAllocIdTable));
}

s32 MtMemoryAllocator::Initializer::createAllocatorInfo(u32 length, u32 alloc_id) {
    if (mEntryNum == mMaxEntryNum) {
        return -1;
    }
    // workaround
    Entry* p_entry = static_cast<Entry*>((*::MtMemory::mpAllocatorType)->memAlloc(sizeof(Entry), 16u));
    p_entry->len = length;
    p_entry->alloc_id = alloc_id;
    p_entry->obj_name = static_cast<MT_STR>((*::MtMemory::mpAllocatorType)->memAlloc(p_entry->len + 1, 16u));
    p_entry->obj_name[p_entry->len] = '\0';
    u32 ret = mEntryNum++;
    mAllocIdTable[ret] = p_entry;
    return ret;
}

s32 MtMemoryAllocator::Initializer::addAllocatorInfo(MT_CTSTR name, u32 alloc_id) {
    if (mEntryNum == mMaxEntryNum) {
        return -1;
    }
    // workaround
    MtMemoryAllocator::Initializer::Entry* p_entry = static_cast<MtMemoryAllocator::Initializer::Entry*>((*::MtMemory::mpAllocatorType)->memAlloc(sizeof(MtMemoryAllocator::Initializer::Entry), 16u));
    p_entry->len = strlen(name);
    p_entry->alloc_id = alloc_id;
    p_entry->obj_name = static_cast<MT_STR>((*::MtMemory::mpAllocatorType)->memAlloc(p_entry->len + 1, 16u));
    strcpy(p_entry->obj_name, name);
    u32 ret = mEntryNum++;
    mAllocIdTable[ret] = p_entry;
    return ret;
}

u32 MtMemoryAllocator::Initializer::getAllocatorID(MT_CTSTR obj_name) const {
    u32 v0_8 = mEntryNum;
    u32 v2_0;
    if (v0_8 == 0) {
        v2_0 = 0x7FFFFFFF;
    } else {
        MtMemoryAllocator::Initializer::Entry* * v0_9 = mAllocIdTable;
        for (u32 ui = 0;;) {
            const MtMemoryAllocator::Initializer::Entry* p_entry = v0_9[ui];
            if (::strcmp(p_entry->obj_name, obj_name) != 0) {
                if ((ui + 1u) < v0_8) {
                    ui = ui + 1u;
                } else {
                    break;
                }
            } else {
                v2_0 = p_entry->alloc_id;
                return v2_0;
            }
        }
        v2_0 = 0x7FFFFFFF;
    }
    return v2_0;
}

MtAllocator* MtMemoryAllocator::getAllocator(const MtDTI& dti) {
    return MtMemory::mpAllocatorType[dti.mAllocatorIndex];
}

void MtMemoryAllocator::setMtMemoryAllocator(const MtMemoryAllocator::Initializer& init) {
    u32 idx = init.getAllocatorID(MtObject::DTI.getName());
    if (idx != MtMemoryAllocator::UNKNOWN_ALLOCATOR) {
        MtObject::DTI.setAllocIndex(idx, true);
    }
    gWorkBuffer = static_cast<MT_STR>(MtMemory::getAllocator(MtMemoryAllocator::DEFAULT)->memAlloc(512, 16));
    for (MtDTI* p_dti = MtObject::DTI.mpChild; p_dti != nullptr; p_dti = p_dti->mpNext) {
        recursiveSetAllocator(p_dti, init);
    }
    MtMemory::getAllocator(MtMemoryAllocator::DEFAULT)->memFree(gWorkBuffer);
    gWorkBuffer = nullptr;
}

void recursiveSetAllocator(MtDTI* p_dti, const MtMemoryAllocator::Initializer& init) {
    const auto removeScope = [](MT_STR name) {
        s32 depth = 0;
        for (size_t i = strlen(name) - 1; i != 0; i--) {
            if (name[i] == '>') {
                depth++;
            } else if (name[i] == '<') {
                depth--;
            }
            if (depth == 0 && name[i] == ':') {
                name[i - 1] = '\0';
                return true;
            }
        }
        return false;
    };
    MtDTI* p_child;
    u32 idx;
    const MtDTI* p_parent = p_dti->getSuper();
    idx = init.getAllocatorID(p_dti->getName());
    while (p_parent != &MtObject::DTI && idx == MtMemoryAllocator::UNKNOWN_ALLOCATOR) {
        idx = init.getAllocatorID(p_parent->getName());
        p_parent = p_parent->getSuper();
    }
    if (idx == MtMemoryAllocator::UNKNOWN_ALLOCATOR) {
        strcpy(gWorkBuffer, p_dti->getName());
        while (removeScope(gWorkBuffer) && idx == MtMemoryAllocator::UNKNOWN_ALLOCATOR) {
            idx = init.getAllocatorID(gWorkBuffer);
            if (idx == MtMemoryAllocator::UNKNOWN_ALLOCATOR) {
                p_parent = MtDTI::from(gWorkBuffer);
                while (p_parent != nullptr && p_parent != &MtObject::DTI && idx == MtMemoryAllocator::UNKNOWN_ALLOCATOR) {
                    idx = init.getAllocatorID(p_parent->getName());
                    p_parent = p_parent->getSuper();
                }
            }
        }
    }
    if (idx != MtMemoryAllocator::UNKNOWN_ALLOCATOR) {
        p_dti->setAllocIndex(idx, true);
    }
    for (p_child = const_cast<MtDTI*>(p_dti->getChild()); p_child != nullptr; p_child = const_cast<MtDTI*>(p_child->getNext())) {
        recursiveSetAllocator(p_child, init);
    }
}

void MtMemoryAllocator::setAvailableAllocatorType(u32 num) {
    elf_AllocatorRegistry_25bbf08.mAllocatorTypeNum = num;
}

MemoryAllocatorType::MemoryAllocatorType() {
    memset(mAllocatorTypeStr, 0, sizeof(mAllocatorTypeStr));
    registerAllocatorType(MtMemoryAllocator::DEFAULT, "DEFAULT");
    registerAllocatorType(MtMemoryAllocator::GLOBAL, "GLOBAL");
    registerAllocatorType(MtMemoryAllocator::STRING, "STRING");
    registerAllocatorType(MtMemoryAllocator::ARRAY, "ARRAY");
    registerAllocatorType(MtMemoryAllocator::COLLISION, "COLLISION");
    registerAllocatorType(MtMemoryAllocator::ONION, "ONION");
    registerAllocatorType(MtMemoryAllocator::GARLIC, "GARLIC");
    registerAllocatorType(MtMemoryAllocator::TEMPORARY, "TEMPORARY");
    registerAllocatorType(MtMemoryAllocator::DEVELOP, "DEVELOP");
    registerAllocatorType(MtMemoryAllocator::UI, "UI");
    registerAllocatorType(MtMemoryAllocator::COLLADA, "COLLADA");
    registerAllocatorType(MtMemoryAllocator::UNDEFINED, "UNDEFINED");
    mAllocatorTypeNum = MtMemoryAllocator::USER_ALLOCATOR;
}

inline void MemoryAllocatorType::registerAllocatorType(u32 id, MT_CTSTR name) {
    snprintf(mAllocatorTypeStr[id], sizeof(mAllocatorTypeStr[id]), "%s", name);
    mAllocatorTypeStr[id][sizeof(mAllocatorTypeStr[id]) - 1] = 0;
}

