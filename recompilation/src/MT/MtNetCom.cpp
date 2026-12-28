// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtNetCom.h"
#include "MtNetBuffer.h"
#include "MtObject.h"
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void MtNetCom::IPartyPS4::PartyInfo::clear() {
    for (s32 i = 0; i < MAX_NUM_MEMBER; i++) {
        mMember[i].clear();
    }
    mValidNum = 0;
    mIsPrivate = false;
}

MtNetCom::IPartyPS4::PartyInfo::PartyInfo() {
    clear();
}

