// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtNetP2p.h"
#include "MtNetDevice.h"
#include "MtNetObject.h"
#include "MtNetRequest.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void MtNetP2p::reqPeerConnect(u32* req_seq, const MtNetP2pConnectInfo* info) {
    mRequestController.add(req_seq, 513, 5u, 1, info);
}

void MtNetP2p::abortRequest(u32 req_seq) {
    mRequestController.abort(req_seq);
}

