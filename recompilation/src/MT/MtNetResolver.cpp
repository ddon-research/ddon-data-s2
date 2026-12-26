// Reconstructed from the game's DWARF debug information.
#include <new>
#include <net.h>
#include <string.h>
#include "MtNetResolver.h"
#include "MtNetDevice.h"
#include "MtNetObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtNetResolver::MtNetResolver(const MT_CTSTR name) {
    if (name != nullptr) {
        strncpy(&mName[0], name, 512ul);
        mName[511] = '\0';
    } else {
        memset(static_cast<void*>(&mName[0]), 0, 512ul);
    }
    mAddressNum = 0;
    mAddress[2].mData[0] = 0;
    mAddress[2].mData[1] = 0;
    mAddress[2].mData[2] = 0;
    mAddress[2].mData[3] = 0;
    mAddress[3].mData[0] = 0;
    mAddress[3].mData[1] = 0;
    mAddress[3].mData[2] = 0;
    mAddress[3].mData[3] = 0;
    mAddress[0].mData[0] = 0;
    mAddress[0].mData[1] = 0;
    mAddress[0].mData[2] = 0;
    mAddress[0].mData[3] = 0;
    mAddress[1].mData[0] = 0;
    mAddress[1].mData[1] = 0;
    mAddress[1].mData[2] = 0;
    mAddress[1].mData[3] = 0;
}

MtNetResolver::~MtNetResolver() {
    return;
}

void MtNetResolver::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
}

s32 MtNetResolver::check() {
    if (mName[0] == 0) {
        setFatal(MtNetError::RESOLVER_INVALID_ARGUMENT, 0, MtNetError::GENERAL);
        return MtNetError::RESOLVER_INVALID_ARGUMENT;
    }
    s32 ret;
    s32 mem_id = sceNetPoolCreate("MtNetResolverPS4", 0x1000, 0);
    if (mem_id < 0) {
        ret = mem_id;
    } else {
        SceNetId ctx_id = sceNetResolverCreate("MtNetResolverPS4", mem_id, 0);
        if (ctx_id < 0) {
            ret = ctx_id;
        } else {
            SceNetInAddr addr;
            ret = sceNetResolverStartNtoa(ctx_id, mName, &addr, 0, 0, 0);
            if (ret >= 0) {
                memcpy(&mAddress[0], &addr, sizeof(mAddress[0]));
                mAddressNum = 1;
                sceNetResolverDestroy(ctx_id);
                sceNetPoolDestroy(mem_id);
                return mAddressNum;
            }
            sceNetResolverDestroy(ctx_id);
        }
        sceNetPoolDestroy(mem_id);
    }
    setFatal(MtNetError::RESOLVER_API_RESULT, 0, ret);
    return MtNetError::RESOLVER_API_RESULT;
}

void MtNetResolver::get(s32 index, MtNetIpAddress* address) {
    if (index > -1) {
        if (index < mAddressNum) {
            if (address != nullptr) {
                *address = mAddress[index];
            }
        }
    }
}

