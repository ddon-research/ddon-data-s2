// What the stand-ins for the engine's services share: each service has a file
// here, which `ddon_engine_init` starts. They supply services that do not
// interpret file bytes, and take the place of weak stubs only: a body of the
// reconstruction is a strong definition, so none is replaced unseen.
// No system header here beyond the forced includes: the reconstruction
// declares the PS4 libc's types (e.g. `pthread_mutex_t`), which a glibc header
// parsed after it would contradict.
#pragma once

#include "MtAllocator.h"
#include "MtCRC.h"
#include "MtDTI.h"
#include "MtStream.h"
#include "sResource.h"

#include "../host.h"

namespace ddon_engine {

// Each service's start, before any file is read. One whose class the reconstruction
// lacks does nothing.
void start_archives();
void start_graphics();
void start_managers();
void start_gui();
void start_resources();

#if __has_include("rArchive.h")
// rArchive's writer (archives.cpp): what an archive's load asked of the
// resource manager, entry by entry, in the order it asked.
bool is_host_class(const MtDTI& dti);
void note_archive_entry(MtStream& in, const MtDTI& dti, MT_CTSTR path, u32 quality,
                        cResource* answer);
void note_archive_key(u64 id);
#endif

}  // namespace ddon_engine

namespace {

// Explicit instantiation ignores access ([temp.explicit]/14 in C++17): the
// resource's private members and the manager's protected `addRef` and
// `release`, named as DWARF names them.
template <auto Member, typename Tag>
struct Grant {
    friend constexpr auto member(Tag) { return Member; }
};
#define DDON_GRANT(Tag, Pointer)           \
    struct Tag {                           \
        friend constexpr auto member(Tag); \
    };                                     \
    template struct Grant<Pointer, Tag>
DDON_GRANT(PathOf, &cResource::mPath);
DDON_GRANT(AttrOf, &cResource::mAttr);
DDON_GRANT(IdOf, &cResource::mID);
DDON_GRANT(SaveOf, &cResource::save);

// `mState` and `mQuality` are bit-fields of the word after `mAttr` (DWARF:
// 0x50 and 0x54), which no member pointer names.
inline u32& state_word(cResource* resource) { return *(&(resource->*member(AttrOf{})) + 1); }

// More slots than a singleton's vtable has; each slot the host fills is
// checked against it.
constexpr unsigned long kHostSlots = 64;

// The vtable slot of a virtual member function.
template <typename Pointer>
unsigned long slot_of(Pointer pointer, const char* trap) {
    // Itanium C++ ABI 2.3: a pointer to a virtual member function holds 1
    // plus the function's byte offset in the vtable.
    struct MemberPointer {
        unsigned long ptr;
        long adj;
    } bits;
    static_assert(sizeof bits == sizeof pointer, "an Itanium member function pointer");
    __builtin_memcpy(&bits, &pointer, sizeof bits);
    unsigned long slot = (bits.ptr - 1) / sizeof(void*);
    if ((bits.ptr & 1) == 0 || bits.adj != 0 || slot >= kHostSlots) {
        ddon_trap(trap);
    }
    return slot;
}

}  // namespace
