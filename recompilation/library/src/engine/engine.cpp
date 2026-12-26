#include "engine.h"

namespace {

// The engine's heap, as the host's.
class HostAllocator final : public MtAllocator {
public:
    void* memAlloc(size_t size, u32 align) override { return ddon_game_alloc(size, align); }
    void* memAlloc(size_t size, u32 align, u32) override { return ddon_game_alloc(size, align); }
    void* memAlloc(size_t size, u32 align, u32, u32) override {
        return ddon_game_alloc(size, align);
    }
    void memFree(void* ptr) override { ddon_game_free(ptr); }
    size_t memSize(void* ptr) override { return ddon_host_size(ptr); }
};

}  // namespace

// `MtMemory::mpAllocatorType` is private; the stand-in sets its storage by
// symbol, so the engine's own reads of it (the rendered
// `MtMemoryAllocator::getAllocator` among them) find the host allocator.
extern MtAllocator* ddon_allocator_types[64] __asm__("_ZN8MtMemory15mpAllocatorTypeE");

// `MtString::mpAllocator`, which the reconstruction leaves undefined (relocated
// bytes) and every string body reads. The game's startup sets it in
// `MtMemoryAllocator::setDefaultAppAllocator()` (0x5adb80): at 0x5b0e6d
// `mov 0x10(MtMemory::mpAllocatorType),%rax; mov %rax,MtString::mpAllocator`,
// the table's entry 2. Defined here by symbol (it is
// private), set from the same entry below.
MtAllocator* ddon_string_allocator __asm__("_ZN8MtString11mpAllocatorE") = nullptr;

// The host extensions: classes the PS4 build lacks that the PC files name.
#include "extensions.h"

void ddon_engine_init() {
    // Built before any file runs: its base constructor may be a stub, which
    // must not count against a file. Never destroyed: the allocator table
    // points at it to the end, and a static object built before it (the
    // reconstruction's, a program's over the library) is destroyed after it
    // at exit and may free through the table. `::new`: the engine's classes
    // declare their own `operator new`, which allocates through this table.
    static HostAllocator& host = *::new HostAllocator;
    for (auto& allocator : ddon_allocator_types) {
        allocator = &host;
    }
    ddon_string_allocator = ddon_allocator_types[2];
    ddon_engine::start_archives();
    ddon_engine::start_graphics();
    ddon_engine::start_managers();
    ddon_engine::start_gui();
    ddon_engine::start_resources();
    host_extensions_register();
}
