// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtNetSession.h"
#include "MtNetBuffer.h"
#include "MtNetDevice.h"
#include "MtNetObject.h"
#include "MtNetRequest.h"
#include "../generated/shared/np_common.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void MtNetSession::clearMember(MtNetSession::Member* member) {
    if (member == nullptr) {
        return;
    }
    member->mIsValid = false;
    (&member->mUniqueId)->clear();
    member->mIsPrivate = false;
    member->mIsOmittedName = false;
    member->mIsHost = false;
    member->mName[24] = 0;
    member->mName[25] = 0;
    member->mName[26] = 0;
    member->mName[27] = 0;
    member->mName[28] = 0;
    member->mName[29] = 0;
    member->mName[30] = 0;
    member->mName[31] = 0;
    member->mName[16] = 0;
    member->mName[17] = 0;
    member->mName[18] = 0;
    member->mName[19] = 0;
    member->mName[20] = 0;
    member->mName[21] = 0;
    member->mName[22] = 0;
    member->mName[23] = 0;
    member->mName[8] = 0;
    member->mName[9] = 0;
    member->mName[10] = 0;
    member->mName[11] = 0;
    member->mName[12] = 0;
    member->mName[13] = 0;
    member->mName[14] = 0;
    member->mName[15] = 0;
    member->mName[0] = 0;
    member->mName[1] = 0;
    member->mName[2] = 0;
    member->mName[3] = 0;
    member->mName[4] = 0;
    member->mName[5] = 0;
    member->mName[6] = 0;
    member->mName[7] = 0;
}

void MtNetSession::copyMember(MtNetSession::Member* dst, const MtNetSession::Member* src) {
    if (dst == nullptr) {
        return;
    }
    if (src == nullptr) {
        return;
    }
    dst->mIsValid = src->mIsValid;
    dst->mUniqueId = src->mUniqueId;
    strncpy(&dst->mName[0], &src->mName[0], 32ul);
    dst->mName[31] = '\0';
    dst->mIsOmittedName = src->mIsOmittedName;
    dst->mIsHost = src->mIsHost;
    dst->mIsPrivate = src->mIsPrivate;
}

void MtNetSession::clearSearchResultList(MtNetSession::SearchResultList* result_list) {
    if (result_list != nullptr) {
        result_list->mNum = 0;
        for (s32 i = 0; i < 32; i++) {
            memset(&result_list->mResult[i].mSessionInfo, 0, sizeof(result_list->mResult[i].mSessionInfo));
            memset(result_list->mResult[i].mName, 0, sizeof(result_list->mResult[i].mName));
            result_list->mResult[i].mUniqueId.clear();
        }
    }
}

void MtNetSession::reqFinalize(u32* req_seq) {
    (MtNetServiceError::mpInstance)->MtNetServiceError::removeTarget(static_cast<const void*>(this));
    mRequestController.add(req_seq, 772, 3u, 0);
}

void MtNetSession::abortRequest(u32 req_seq) {
    mRequestController.abort(req_seq);
}

