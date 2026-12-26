// Reconstructed from the game's DWARF debug information.
#include <new>
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_object = void*;
using TWnd = slim_object;
extern "C" void TBrowserButtonWnd_Finalize(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" slim_bool TBrowserButtonWnd_Initialize(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TVPButtonWnd_Finalize(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" slim_bool TVPButtonWnd_Initialize(TWnd self);

slim_bool TVPButtonWnd_Initialize(TWnd self) {
    if (TBrowserButtonWnd_Initialize(self) == 0) {
        return 0;
    } else {
        return 1;
    }
}

void TVPButtonWnd_Finalize(TWnd self) {
    TBrowserButtonWnd_Finalize(self);
}

