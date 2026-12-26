// What the engine's stand-ins (`engine/`) and a root's hooks ask of the host
// that runs them, and the root's hooks themselves: how one root is
// constructed, loaded, saved and destroyed.
#pragma once

#include <cstddef>

class MtStream;

struct DdonRoot {
    const char* name;
    void* (*create)();
    bool (*load)(void* root, MtStream& in);
    // The root's own `save`, run after a `load` that returned
    // true, into a fresh output stream whose bytes are compared with the
    // file. Null when the root has no `save` of its own (its virtual one is
    // `cResource::save`).
    bool (*save)(void* root, MtStream& out);
    void (*destroy)(void* root);
    // The field dump, after a `load` that returned true and its
    // save, before destroy: it hands the host its JSON through
    // `ddon_dump_append`. Null for none.
    void (*dump)(void* root);
    // The derived save: a save written by inverting the
    // root's load, never the game's code. Run after `save`, in a child of its
    // own, into a second fresh output stream; its result changes nothing the
    // game's own save or the load reports. Null when the root has none.
    bool (*derived_save)(void* root, MtStream& out);
};

// Appends to the file's field dump (`dump.h`).
void ddon_dump_append(const char* text, std::size_t size);

// The inner resources (`engine/resources.cpp`): a request the host's
// `sResource` answered, for the host to note; no outcome of the file reads it.
void ddon_inner_requested(const char* class_name, const char* path, const char* via, unsigned mode,
                          const char* outcome);
// Counts one instance the host built for a request (loaded or not), and one
// destroyed by its last release.
void ddon_inner_created();
void ddon_inner_released();

// How an inner load's trial ended: its load ran clean and returned true, ran
// clean and returned false, found no file, or met a wall (a stub reached, a
// trap, a crash), whose text `ddon_inner_trial` copies out. `direct`: no
// trial, since every trial of the class so far loaded; the load runs in the
// file's process, and any wall after it has the file run again, each of its
// loads in a trial.
enum class DdonInnerTrial { loaded, refused, no_file, wall, direct };
// The request a trial answers, as its note names it.
struct DdonInnerKey {
    const char* class_name;
    const char* path;
    const char* via;
    unsigned mode;
};
// Runs `attempt(context)` in a child of its own, as the derived save runs:
// whatever it reaches stays there. `attempt` returns 0 (loaded), 1 (refused)
// or 2 (no file).
// The rerun of a clean trial replays it: the same code from
// the same state, so it asks the same inner requests in the same order. The
// child sends back each request's verdict with its key, and the requests of
// the rerun that follows take them in order instead of a trial of their own;
// the first whose key differs, and every one after it, runs its own trial.
DdonInnerTrial ddon_inner_trial(const DdonInnerKey& key, int (*attempt)(void* context),
                                void* context, char* wall, std::size_t size);
// Runs a clean trial's rerun, `rerun(context)`, and returns its code; the
// verdicts its trial sent back last no longer than it does.
int ddon_inner_rerun(int (*rerun)(void* context), void* context);
// A dependent resource's file (the ELF's `sResource::loadBlocking`, 0x126dfb0:
// `<root>\<path>.<ext>`): `<path>.<ext>` beside the root's own file, under
// its archive's directory, as a read-only stream; null when there is none.
// Closed by `ddon_inner_file_close`. `*translated`, unless null, is whether the
// host gives the file in the PS4's layout already.
MtStream* ddon_inner_file(const char* path, const char* ext, bool* translated);
void ddon_inner_file_close(MtStream* stream);
// Whether the PC client wrote a class's files in its 32-bit layout, which the
// class's load does not read.
bool ddon_entry_translated(const char* class_name);
// The bytes of a file of extension `ext` in the PS4's layout; null where the
// host has no translation of them. Closed by `ddon_inner_file_close`.
MtStream* ddon_entry_image(const void* bytes, std::size_t size, const char* ext);
// Whether the bytes of an inner file of the class are looked at before any load
// of it: by a host that translates only some, since its class's load would take
// the 32-bit layout for its own. Never by one that has every translation.
bool ddon_entry_looked_at(const char* class_name);
// For such a host: whether these bytes of a file of extension `ext` are in the
// 32-bit layout and it cannot translate them, with the reason for `why` (`room`
// bytes, ended by a zero). The file's request then gets the placeholder.
bool ddon_entry_unread(const void* bytes, std::size_t size, const char* ext, char* why,
                       std::size_t room);

// The file's own bytes `[offset, offset + size)`, which a stand-in notes while
// the load runs (an archive entry's stored bytes, kept for rArchive's writer):
// null unless
// `stream` is the file's input stream, its load has not returned yet and the
// range lies inside the file. Never read after load, so no save reads its
// input through it.
const unsigned char* ddon_input_bytes(const MtStream* stream, std::size_t offset, std::size_t size);

// Notes an archive's entry of `size` stored bytes that the archive's writer
// kept as stored, with nothing its resource saved to hold them against.
void ddon_note_kept_entry(const char* class_name, std::size_t size);

// Notes that a class the PS4 build lacks (`extensions.h`) was built for the
// file, whose outcome is then not the game's code alone.
void ddon_host_extension_built(const char* class_name);

// Storage for a root, from the host (not the engine's allocator).
void* ddon_host_alloc(std::size_t size, std::size_t align);
void ddon_host_free(void* memory);
// `ddon_host_alloc` for what the stand-ins keep for themselves, never a block
// the game holds: no file's leak.
void* ddon_own_alloc(std::size_t size, std::size_t align);
std::size_t ddon_host_size(void* memory);
// The engine's allocators' storage (`engine/`), each block known while it
// lives: what the game itself allocated, by its start.
void* ddon_game_alloc(std::size_t size, std::size_t align);
void ddon_game_free(void* memory);
bool ddon_game_allocated(const void* memory);
// A body the reconstruction lacks was reached: the file's load ends here
// (generated traps call it).
extern "C" [[noreturn]] void ddon_trap(const char* name);

// The engine's stand-ins set up, before any file runs.
void ddon_engine_init();
