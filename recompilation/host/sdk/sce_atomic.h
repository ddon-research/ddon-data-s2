// The host stand-in for the PS4 SDK's `<sce_atomic.h>`: only
// what the units call, spelled as SDK 2.500's
// `sce_atomic/sce_atomic_orbis.h` does. It is a static inline function
// there, defined by clang's own builtin, so it is defined here the same way.
#pragma once

#include <stdint.h>
// `sce_atomic/sce_atomic_orbis.h` includes `<x86intrin.h>`, so a unit that
// includes `<sce_atomic.h>` sees the vector types (`__m128`) on the PS4, as
// the reconstruction's `uShlEnchant::update` does: the host's header gives the same.
#include <x86intrin.h>

static inline int32_t sceAtomicAdd32Relaxed(volatile int32_t* ptr, int32_t value) {
    return __atomic_fetch_add(ptr, value, __ATOMIC_RELAXED);
}

// `sce_atomic/sce_atomic_acqrel.h`'s default (no `_SCE_ATOMIC_DEFAULT_ACQREL`):
// `sceAtomicDecrement32Relaxed`, which is the add of -1. It returns the old
// value, which `MtString::release` compares with 1.
static inline int32_t sceAtomicDecrement32(volatile int32_t* ptr) {
    return sceAtomicAdd32Relaxed(ptr, -1);
}

// The add of 1, for `MtString`'s copy constructor.
static inline int32_t sceAtomicIncrement32(volatile int32_t* ptr) {
    return sceAtomicAdd32Relaxed(ptr, 1);
}

static inline int32_t sceAtomicCompareAndSwap32Relaxed(volatile int32_t* ptr, int32_t compare,
                                                       int32_t swap) {
    __atomic_compare_exchange_n(ptr, &compare, swap, false, __ATOMIC_RELAXED, __ATOMIC_RELAXED);
    return compare;
}

// The default again, for `nDraw::Resource::release`: the old
// value, which equals `compare` when it swapped.
static inline int32_t sceAtomicCompareAndSwap32(volatile int32_t* ptr, int32_t compare,
                                                int32_t swap) {
    return sceAtomicCompareAndSwap32Relaxed(ptr, compare, swap);
}

// The `xchg` DWARF names under `sceAtomicExchange32`: the old value.
static inline int32_t sceAtomicExchange32Relaxed(volatile int32_t* ptr, int32_t swap) {
    return __atomic_exchange_n(ptr, swap, __ATOMIC_RELAXED);
}

// `sce_atomic/sce_atomic_acqrel.h`'s default (no `_SCE_ATOMIC_DEFAULT_ACQREL`):
// `sceAtomicExchange32Relaxed`, for the reconstruction's
// `cSeedServerConnection::moveHandShaking`.
static inline int32_t sceAtomicExchange32(volatile int32_t* ptr, int32_t swap) {
    return sceAtomicExchange32Relaxed(ptr, swap);
}

// The defaults again (`sce_atomic/sce_atomic_acqrel.h`), each its Relaxed
// form: the add of `sRender::allocDrawBuffer`, and the 64-bit add and
// exchange of `MtScalableAllocator`'s sizes. Each returns the old value.
static inline int32_t sceAtomicAdd32(volatile int32_t* ptr, int32_t value) {
    return sceAtomicAdd32Relaxed(ptr, value);
}

static inline int64_t sceAtomicAdd64(volatile int64_t* ptr, int64_t value) {
    return __atomic_fetch_add(ptr, value, __ATOMIC_RELAXED);
}

static inline int64_t sceAtomicCompareAndSwap64(volatile int64_t* ptr, int64_t compare,
                                                int64_t swap) {
    __atomic_compare_exchange_n(ptr, &compare, swap, false, __ATOMIC_RELAXED, __ATOMIC_RELAXED);
    return compare;
}
