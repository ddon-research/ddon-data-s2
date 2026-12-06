// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include "thread.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void via::Thread::msecSleep(u32 int_ms) {
    ::sceKernelUsleep(int_ms * 1000u);
}

void via::Thread::secSleep(u32 int_s) {
    ::sceKernelUsleep(int_s * 0xF4240u);
}

