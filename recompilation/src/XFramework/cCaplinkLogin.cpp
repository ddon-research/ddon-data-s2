// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include "cCaplinkLogin.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtString.h"
#include "cCaplinkContext.h"
#include "cCaplinkDataDef.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nCaplink::LoginAns::init() {
    this->::nCaplink::ContextListener::init();
    mIsLogin = false;
    ::memset(static_cast<void*>(&mMyInfo), 0, 640ul);
    if (mMessage.value != nullptr) {
        if ("" != mMessage.ptr()) {
            if (::sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) == 1) {
                (::MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
            }
            mMessage.value = nullptr;
        }
    }
    if (mContentId.value == nullptr) {
        return;
    }
    if ("" == mContentId.ptr()) {
        return;
    }
    if (::sceAtomicAdd32Relaxed(&mContentId.value->ref, -1) == 1) {
        (::MtString::mpAllocator)->memFree(static_cast<void*>(mContentId.value));
    }
    mContentId.value = nullptr;
}

