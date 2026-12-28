// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetStorage.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtObject.h"
#include "cNetGameServer.h"
#include "cNetLoginServer.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cNetStorage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cNetStorage::MyDTI cNetStorage::DTI("cNetStorage", &::MtObject::DTI, 104ul, 0u, 0u);

MtObject* cNetStorage::MyDTI::newInstance() const {
    return new (16u) cNetStorage;
}

void* cNetStorage::operator new(size_t sz, u32 align) {
    return cNetStorage::getAllocator()->memAlloc(sz, align, cNetStorage::DTI.getID());
}

cNetStorage::cNetStorage() {
    setStorageType(0);
    mComId = 0;
    mState = 0;
    mpBuf = nullptr;
    mSize = 0;
    setErrorDialogFlag(true);
    mErr.mNo = 0;
    mErr.mCause = 0;
    mErr.mNative = 0;
    mCharId = 0;
    mResultSize = 0;
    resetReqCommand();
}

cNetStorage::~cNetStorage() {
}

__attribute__((weak)) void cNetStorage::move() {
    DDON_STUB("cNetStorage::move")
    /* stub */
}

sNetworkExt::NET_STAT cNetStorage::getStatus(u32 comId) {
    u32 t0 = comId;
    if (t0 == 0) {
        t0 = mComId;
    }
    if (t0 == 2) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getStatus(t0);
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(t0);
}

bool cNetStorage::isSaveComplete() {
    return mState == 0;
}

bool cNetStorage::saveNativeCharStorage(void* pBuf, s32 charId, bool errDialog) {
    mStorageType = 1;
    mComId = 16;
    mErrorDialogFlag = errDialog;
    mpBuf = pBuf;
    mSize = 0;
    mCharId = charId;
    if (mState != 0) {
        return false;
    } else {
        mState = 5;
        move();
        return true;
    }
}

const MtDTI& cNetStorage::getDTI() const {
    return cNetStorage::DTI;
}

