// The library's host: every function `host.h` declares, for a program that
// loads resources through the API (`resource.h`). A program with other needs
// (a test runner with its own forks and records) supplies its own in its place.
// None of these reads a byte of a file the root loads: they hand the engine
// memory, record what the running entry reached, and open an inner
// resource's file.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "isolate.h"
#include "session.h"

namespace {

ddon::TrapHandler g_trap_handler = nullptr;
ddon::session::Entry* g_entry = nullptr;
bool g_set_up = false;
// Built on first use: a static initializer of another unit may reach a stub
// before this unit's own initializers run. Never destroyed: a static object
// built before it (the engine's allocator, the reconstruction's own) is
// destroyed after it at exit, and its destructor may still reach a stub
// (`MtAllocator::~MtAllocator`, into a list already freed).
std::vector<std::string>& setup_stubs_list() {
    static std::vector<std::string>& list = *new std::vector<std::string>;
    return list;
}
// The resources the manager's table holds: built for a request, less those a
// last release destroyed.
unsigned g_inner_alive = 0;
// The inner file whose load runs in this process, and the stub it reached
// first, or null.
struct InnerAtWork {
    DdonInnerKey key;
    const char* stub;
};
InnerAtWork g_inner{};
// The request that the last trial was for, whose rerun follows.
DdonInnerKey g_asked{};
// The stub that the last rerun's load reached first, or null.
const char* g_inner_stub = nullptr;

void add_once(std::vector<std::string>& list, const char* name) {
    if (std::find(list.begin(), list.end(), name) == list.end()) {
        list.emplace_back(name);
    }
}

}  // namespace

namespace ddon {

void set_trap_handler(TrapHandler handler) { g_trap_handler = handler; }

std::string inner_at_work() {
    const DdonInnerKey& key = g_inner.key;
    return key.class_name != nullptr
               ? std::string(key.path != nullptr ? key.path : "") + " (" + key.class_name + ")"
               : std::string();
}

namespace session {

void set_up() {
    if (!g_set_up) {
        g_set_up = true;
        ddon_engine_init();
    }
}

void begin(Entry& entry) {
    if (g_entry != nullptr) {
        ddon_trap("ddon: a second load, save or destroy while one runs");
    }
    g_entry = &entry;
}

void end() { g_entry = nullptr; }

unsigned inner_alive() { return g_inner_alive; }

const std::vector<std::string>& stubs_before_any_entry() { return setup_stubs_list(); }

}  // namespace session
}  // namespace ddon

// A body the reconstruction refused was reached: the running entry's stub,
// or, before any, the set-up's (static initializers, the stand-ins' engine
// bases).
extern "C" void ddon_stub_hit(const char* name) {
    if (g_inner.stub == nullptr) {
        g_inner.stub = name;
    }
    add_once(g_entry != nullptr ? *g_entry->stubs : setup_stubs_list(), name);
}

// A body the reconstruction lacks, or a request the host has no answer for.
// Nothing can unwind under -fno-exceptions, so the process ends through the
// handler; in an isolated inner load's child the trap is that load's wall, not
// the caller's end.
extern "C" [[noreturn]] void ddon_trap(const char* name) {
    const ddon::Trap trap{name, g_entry != nullptr ? g_entry->what : nullptr};
    if (ddon::isolate::in_child()) {
        ddon::isolate::wall(ddon::trap_text(trap).c_str());
        std::_Exit(3);
    }
    if (g_trap_handler != nullptr) {
        g_trap_handler(trap);
    }
    std::fprintf(stderr, "ddon: %s\n", ddon::trap_text(trap).c_str());
    std::fflush(stdout);
    std::_Exit(3);
}

// The engine's heap, as the host's: each block keeps the pointer malloc
// returned and its size just before it, so no platform's aligned allocator or
// usable-size query is needed. New memory is filled with 0xbe, so a
// member no constructor sets reads as 0xbebebebe rather
// than as a plausible zero.
namespace {
struct Block {
    void* base;
    std::size_t size;
};

Block block_of(void* memory) {
    Block block{};
    std::memcpy(&block, static_cast<char*>(memory) - sizeof(Block), sizeof block);
    return block;
}
}  // namespace

// The library's loads keep no notes of their input, and it has no writer of
// archives: no bytes.
const unsigned char* ddon_input_bytes(const MtStream*, std::size_t, std::size_t) { return nullptr; }

void ddon_note_kept_entry(const char*, std::size_t) {}

// The library keeps no record of a file: nothing to list.
void ddon_host_extension_built(const char*) {}

void* ddon_host_alloc(std::size_t size, std::size_t align) {
    if (align < alignof(Block)) {
        align = alignof(Block);
    }
    char* base = static_cast<char*>(std::malloc(size + align + sizeof(Block)));
    if (base == nullptr) {
        return nullptr;
    }
    std::uintptr_t start = reinterpret_cast<std::uintptr_t>(base) + sizeof(Block);
    char* memory = reinterpret_cast<char*>((start + align - 1) / align * align);
    Block block{base, size};
    std::memcpy(memory - sizeof(Block), &block, sizeof block);
    std::memset(memory, 0xbe, size);
    return memory;
}

void ddon_host_free(void* memory) {
    if (memory != nullptr) {
        std::free(block_of(memory).base);
    }
}

void* ddon_own_alloc(std::size_t size, std::size_t align) { return ddon_host_alloc(size, align); }

std::size_t ddon_host_size(void* memory) { return memory != nullptr ? block_of(memory).size : 0; }

namespace {
// The game's live allocations, by start: what `sResource`'s
// release of a game-built resource may take.
// Built on first use, as the set-up's stubs: a static initializer may
// allocate. Never destroyed, as they are: a static destructor may free.
std::unordered_set<std::uintptr_t>& game_allocations() {
    static std::unordered_set<std::uintptr_t>& set = *new std::unordered_set<std::uintptr_t>;
    return set;
}
}  // namespace

void* ddon_game_alloc(std::size_t size, std::size_t align) {
    void* memory = ddon_host_alloc(size, align);
    if (memory != nullptr) {
        game_allocations().insert(reinterpret_cast<std::uintptr_t>(memory));
    }
    return memory;
}

void ddon_game_free(void* memory) {
    game_allocations().erase(reinterpret_cast<std::uintptr_t>(memory));
    ddon_host_free(memory);
}

bool ddon_game_allocated(const void* memory) {
    return game_allocations().count(reinterpret_cast<std::uintptr_t>(memory)) != 0;
}

// The library has no field dump.
void ddon_dump_append(const char*, std::size_t) {}

namespace {
// What the stand-ins note of a request, and how the library says it.
struct Said {
    const char* noted;
    const char* text;
};
constexpr Said kSaid[] = {
    {"found", "loaded before"},
    {"not loaded (mode 0x80)", "not loaded: the game asks only whether it is loaded already"},
    {"kept by a host class", "kept as bytes: the game's PS4 code has no such class"},
    {"placeholder: a mode the host does not load",
     "placeholder: the game would load it later, which the library does not do"},
    {"placeholder: no file of the PC client", "placeholder: no file"},
};
constexpr const char* kStub = "placeholder: stub ";

std::string said(const std::string& noted) {
    for (const Said& one : kSaid) {
        if (noted == one.noted) {
            return one.text;
        }
    }
    const std::size_t stub = std::strlen(kStub);
    return noted.compare(0, stub, kStub) == 0
               ? "placeholder: the load reached the stub " + noted.substr(stub)
               : noted;
}
}  // namespace

void ddon_inner_requested(const char* class_name, const char* path, const char*, unsigned,
                          const char* outcome) {
    if (g_entry == nullptr) {
        return;
    }
    ddon::InnerRequest request;
    request.class_name = class_name != nullptr ? class_name : "";
    request.path = path != nullptr ? path : "";
    request.outcome = said(outcome != nullptr ? outcome : "");
    if (g_inner_stub != nullptr) {
        request.outcome += std::string(", and reached the stub ") + g_inner_stub;
        g_inner_stub = nullptr;
    }
    g_entry->inner->push_back(std::move(request));
}

void ddon_inner_created() { ++g_inner_alive; }

void ddon_inner_released() { --g_inner_alive; }

namespace {
// The library's part of an isolated trial (`isolate.h`): no alarm, and the
// child's stubs start empty; a trap in the child is its wall (`ddon_trap`).
class TrialHost final : public ddon::isolate::Host {
public:
    void enter_child(int) override {
        g_entry->stubs->clear();
        g_inner = {};
    }
    const char* first_stub() override {
        return g_entry->stubs->empty() ? nullptr : g_entry->stubs->front().c_str();
    }
};
}  // namespace

// An inner load's trial, by the entry's option. `in_place` runs no trial: the
// stand-ins' rerun is the load, in this process, and what it reaches is the
// entry's. `placeholder` loads nothing: the placeholder, its reason
// the option. `isolate` runs it first in a child of its own
// (`isolate_posix.cpp`): a wall there gets the
// placeholder, and a clean one reruns here; `resource.cpp` answers
// `unsupported_option` first where the build cannot isolate.
DdonInnerTrial ddon_inner_trial(const DdonInnerKey& key, int (*attempt)(void*), void* context,
                                char* wall, std::size_t size) {
    g_asked = key;
    if (g_entry != nullptr && g_entry->inner_loads == ddon::InnerLoads::isolate) {
        TrialHost host;
        return ddon::isolate::trial(key, attempt, context, wall, size, host);
    }
    if (g_entry != nullptr && g_entry->inner_loads == ddon::InnerLoads::in_place) {
        return DdonInnerTrial::loaded;
    }
    static const char why[] = "not loaded, as the options ask";
    if (size != 0) {
        std::size_t n = std::min(size - 1, sizeof why - 1);
        std::memcpy(wall, why, n);
        wall[n] = 0;
    }
    return DdonInnerTrial::wall;
}

int ddon_inner_rerun(int (*rerun)(void* context), void* context) {
    const InnerAtWork outer = g_inner;
    g_inner = {g_asked, nullptr};
    const int code = ddon::isolate::rerun(rerun, context);
    g_inner_stub = g_inner.stub;
    g_inner = outer;
    return code;
}

namespace {
// An inner resource's file, read whole: its bytes and the stream over them.
struct InnerFile {
    std::vector<unsigned char> bytes;
    ddon::MemoryStream stream{bytes, false};
};
std::vector<std::unique_ptr<InnerFile>> g_inner_files;

MtStream* open_inner(std::vector<unsigned char> bytes) {
    g_inner_files.push_back(std::make_unique<InnerFile>());
    InnerFile& file = *g_inner_files.back();
    file.bytes = std::move(bytes);
    return &file.stream;
}
}  // namespace

// `<archive dir>/<path>.<ext>` (the ELF's `sResource::loadBlocking`,
// 0x126dfb0: `<root>\<path>.<ext>`), backslashes as slashes; null when the
// entry has no archive directory or the file is not there. The file is as
// the PC client wrote it: never translated.
MtStream* ddon_inner_file(const char* path, const char* ext, bool* translated) {
    if (translated != nullptr) {
        *translated = false;
    }
    if (g_entry == nullptr || g_entry->archive_dir.empty() || path == nullptr || ext == nullptr ||
        *ext == 0) {
        return nullptr;
    }
    std::string wanted = g_entry->archive_dir + path + "." + ext;
    std::replace(wanted.begin(), wanted.end(), '\\', '/');
    std::ifstream in(wanted, std::ios::binary);
    if (!in) {
        return nullptr;
    }
    return open_inner({std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()});
}

// The classes whose files the PC client wrote in its 32-bit layout, which a
// PS4 class's load would read as its own (rCollision's 0x50-byte parts as
// 0x60-byte ones, rkThinkData's lists past their allocation): the generated
// `entry_classes.inc`. The list ends at
// its `nullptr`, so an empty one is still an array.
bool ddon_entry_translated(const char* class_name) {
    static const char* const classes[] = {
#include "entry_classes.inc"
        nullptr,
    };
    if (class_name == nullptr) {
        return false;
    }
    for (const char* const* listed = classes; *listed != nullptr; ++listed) {
        if (std::strcmp(*listed, class_name) == 0) {
            return true;
        }
    }
    return false;
}

// A listed class's file is looked at before its load, unless the options ask
// for no load at all, and one in the 32-bit layout that the library cannot
// translate gets the placeholder, as `LoadOptions::inner` says.
bool ddon_entry_looked_at(const char* class_name) {
    return g_entry != nullptr && g_entry->inner_loads != ddon::InnerLoads::placeholder &&
           ddon_entry_translated(class_name);
}

namespace {
ddon::session::Source entry_source(const void* bytes, std::size_t size, const char* ext) {
    const auto* first = static_cast<const unsigned char*>(bytes);
    return ddon::session::source_of(ext, {first, first + size});
}
}  // namespace

bool ddon_entry_unread(const void* bytes, std::size_t size, const char* ext, char* why,
                       std::size_t room) {
    const ddon::session::Source source = entry_source(bytes, size, ext);
    if (!source.why.empty()) {
        std::snprintf(why, room, "%s", ddon::pc_format_text(source.why).c_str());
    }
    return !source.why.empty();
}

// Of a listed class's file that `ddon_entry_unread` lets pass: its translation,
// or its own bytes where they are the same in both layouts.
MtStream* ddon_entry_image(const void* bytes, std::size_t size, const char* ext) {
    ddon::session::Source source = entry_source(bytes, size, ext);
    return source.why.empty() ? open_inner(std::move(source.bytes)) : nullptr;
}

void ddon_inner_file_close(MtStream* stream) {
    auto at = std::find_if(
        g_inner_files.begin(), g_inner_files.end(),
        [&](const std::unique_ptr<InnerFile>& file) { return &file->stream == stream; });
    if (at != g_inner_files.end()) {
        g_inner_files.erase(at);
    }
}
