// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nPhysicsCallback.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nPhysics::Callback::Callback() {
    Num = 0;
    Size = 0;
    Info = nullptr;
    Allocator = nullptr;
}

nPhysics::Callback::~Callback() {
    if (Info == nullptr) {
        return;
    }
    Allocator->memFree(static_cast<void*>(Info));
    Info = nullptr;
}

void nPhysics::Callback::initialize(MtAllocator* allocator) {
    Allocator = allocator;
}

void nPhysics::Callback::add(MtObject* object, MT_MFUNC function) {
    if (Size == 0) {
        Size = 10;
        Info = static_cast<INFO*>(Allocator->memAlloc(sizeof(INFO) * Size, 16u));
    } else if (Num == Size) {
        INFO* work = static_cast<INFO*>(Allocator->memAlloc(sizeof(INFO) * Size * 2, 16u));
        memcpy(work, Info, static_cast<u32>(sizeof(INFO) * Num));
        Allocator->memFree(Info);
        Size *= 2;
        Info = work;
    }
    Info[Num].Object = object;
    Info[Num].Function = function;
    Num++;
}

bool nPhysics::Callback::remove(MtObject* object, MT_MFUNC function) {
    for (u32 i = 0; i < Num; i++) {
        if (Info[i].Object == object && Info[i].Function == function) {
            --Num;
            Info[i] = Info[Num];
            return true;
        }
    }
    return false;
}

