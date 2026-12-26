// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern "C" void file_peer_finalize();
using slim_int = int;
extern "C" slim_int slimGetTickCountPeer();
extern "C" void slimSystemFinalizePeer();
extern "C" void slimSystemInitializePeer();

__attribute__((weak)) void slimSystemInitializePeer() {
    DDON_STUB("slimSystemInitializePeer")
    /* stub */
}

void slimSystemFinalizePeer() {
    file_peer_finalize();
}

__attribute__((weak)) slim_int slimGetTickCountPeer() {
    DDON_STUB("slimGetTickCountPeer")
    return {};
}

