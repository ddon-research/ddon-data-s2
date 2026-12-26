#include "engine.h"

// rMaterial's DTI by its symbol: null in a reconstruction without the class.
extern const MtDTI ddon_material_dti __asm__("_ZN9rMaterial3DTIE") __attribute__((weak));

namespace {

// The engine's resource manager, as the host's: the library loads
// one root's files, and an inner resource that load asks for is built and
// loaded as the ELF does, through its own class's `load`:
// - `create(MtStream&, const MtDTI&, MT_CTSTR, QUALITY)` (slot 13; ELF
//   0x126d910, an archive's entry over its decompressing stream): the class's
//   `newInstance`, its id, size (the stream's length), path and quality set,
//   then `load` on that stream and `loadEnd`; a load that fails is released
//   and the answer is nullptr. A class whose files the PC client wrote in its
//   32-bit layout loads the PS4 image of the stream's bytes instead, which the
//   host has to supply (`translated_image`).
// - `create(const MtDTI&, MT_CTSTR, u32)` (slot 12; ELF 0x126dd20), with mode
//   1, `loadBlocking` (0x126dfb0): the same from the file `<path>.<ext>`
//   (`getExt`), which the PC client has beside the root's file under its
//   archive's directory; a load that fails, the instance deleted, nullptr.
//   Mode 0x80 answers nullptr on a miss, as the ELF does.
// - Either first looks the id (the class's id over the path's CRC) up in the
//   host's table of what it answered, and a hit raises its count.
// Each load runs first in a child of its own (`ddon_inner_trial`). Only one
// that ran clean (no stub reached, no trap, no crash, its instance deleted
// again) runs in the file's process, where the requests it makes take the
// verdicts their own trials gave in that child (the rerun is
// the same code from the same state); one that met a wall, and a request with
// no file of the PC client or a mode the host does not load, get the
// placeholder instead (constructed, path set, never loaded), and so does a
// load that refuses the 32-bit PC client's XFS database or an archive entry's
// translated image, so a gap of the reconstruction or of the files is never an
// answer of the game's. A host that translates only some gives the placeholder
// for another in the 32-bit layout by its bytes alone, before any load (`unread`).
// Every request, its route and its outcome go into the file's record as a note that no outcome
// reads. `addRef` and `release` keep the instance's own count, and the last release destroys it
// through its virtual destructor. The manager has no other engine state: its vtable holds these at
// the slots the reconstruction's own declarations give them, and a trap at every other slot.

DDON_GRANT(RefCountOf, &cResource::mRefCount);
DDON_GRANT(SizeOf, &cResource::mSize);
DDON_GRANT(LoadOf, &cResource::load);
DDON_GRANT(LoadEndOf, &cResource::loadEnd);
DDON_GRANT(AddRefOf, &sResource::addRef);
DDON_GRANT(ReleaseOf, &sResource::release);

// The resources the host answered with, alive: the ELF's table (`mpTable`,
// keyed by `mID`), which `host_release` also takes, and only these and what
// the game built itself.
constexpr unsigned kResources = 4096;
cResource* resources[kResources];
unsigned resource_count = 0;

cResource** resource_of(cResource* resource) {
    for (unsigned i = 0; i < resource_count; ++i) {
        if (resources[i] == resource) {
            return &resources[i];
        }
    }
    return nullptr;
}

cResource* resource_by_id(u64 id) {
    for (unsigned i = 0; i < resource_count; ++i) {
        if (resources[i]->*member(IdOf{}) == id) {
            return resources[i];
        }
    }
    return nullptr;
}

// The id the ELF's three lookups compute (0x126d910, 0x126dd20, 0x126d470):
// the path without a leading backslash and with each doubled backslash
// single, its CRC from 0xFFFFFFFF, under the class's id in the high word.
u64 resource_id(const MtDTI& dti, MT_CTSTR path) {
    char text[512];
    unsigned long n = 0;
    const char* from = path != nullptr && *path == '\\' ? path + 1 : path;
    char last = 0;
    for (; from != nullptr && *from != 0 && n + 1 < sizeof text; ++from) {
        if (*from != '\\' || last != '\\') {
            text[n++] = *from;
        }
        last = *from;
    }
    text[n] = 0;
    return (static_cast<u64>(dti.getID()) << 32) | MtCRC::getCRC(text, 0xFFFFFFFFu);
}

void join_table(cResource* resource) {
    if (resource_count == kResources) {
        ddon_trap("sResource (host): more resources alive than the host keeps");
    }
    resources[resource_count++] = resource;
}

// The class's own instance, its id and path set (0x126d9fb, 0x126e000).
cResource* construct(const MtDTI& dti, MT_CTSTR path, u64 id) {
    MtObject* object = dti.newInstance();
    if (object == nullptr) {
        ddon_trap("sResource (host): the requested class's newInstance returned nullptr");
    }
    cResource* resource = static_cast<cResource*>(object);
    resource->*member(IdOf{}) = id;
    auto& to = resource->*member(PathOf{});
    unsigned long i = 0;
    for (; path != nullptr && path[i] != 0 && i + 1 < sizeof to; ++i) {
        to[i] = path[i];
    }
    to[i] = 0;
    return resource;
}

// The class's DTI is a static object its `.ctors` initializer builds; a
// reconstruction without that initializer leaves it zero (no vtable pointer, at
// offset 0 of a dynamic class: Itanium C++ ABI 2.4), so no `newInstance` can
// run: the request is the file's wall.
void require_constructed(const MtDTI& dti, MT_CTSTR path, const char* via, u32 mode) {
    void* vptr = nullptr;
    __builtin_memcpy(static_cast<void*>(&vptr), static_cast<const void*>(&dti), sizeof vptr);
    if (vptr == nullptr) {
        ddon_inner_requested(nullptr, path, via, mode, "class not constructed");
        ddon_trap(
            "sResource (host): the requested class's MtDTI is not constructed (its static "
            "initializer is not in the reconstruction)");
    }
}

// `cResource::release` (0xe5e8f0) is the manager's, below.
void host_release(sResource*, cResource* resource);

// The ELF's load counter (`(n << 11) + 2048` into the state word's high bits):
// the host's own, one per process.
u32 loads_done = 0;

void mark_loaded(cResource* resource) {
    u32& word = state_word(resource);
    word |= 1u;
    word = ((++loads_done) << 11) | (word & 0x7FFu);
}

// One inner load as the ELF runs it.
struct InnerLoad {
    const MtDTI* dti;
    MT_CTSTR path;
    u64 id;
    // The archive's stream (slot 13), or null for a file (slot 12).
    MtStream* in;
    u32 mode;
    u32 quality;
    // `in` holds the PS4's layout already (`unread`).
    bool translated = false;
};

enum class Loaded { yes, refused, no_file };

// What a request with no file does with the instance it constructed: deletes
// it, as the ELF does, or keeps it as the placeholder that answers (a load
// with no trial, which has no second instance to make).
enum class NoFile { delete_it, keep_it };

// What a request's stream holds from its position on, in host storage.
struct HeldBytes {
    unsigned char* data = nullptr;
    u32 size = 0;

    HeldBytes() = default;
    HeldBytes(const HeldBytes&) = delete;
    HeldBytes& operator=(const HeldBytes&) = delete;
    ~HeldBytes() { ddon_host_free(data); }
};

[[noreturn]] void entry_wall(const char* name, const char* why) {
    char text[200];
    unsigned long n = 0;
    for (const char* part : {name, " (host): ", why}) {
        for (; *part != 0 && n + 1 < sizeof text; ++part) {
            text[n++] = *part;
        }
    }
    text[n] = 0;
    ddon_trap(text);
}

void read_rest(MtStream& in, const char* name, HeldBytes& bytes) {
    bytes.size = in.getLength() - in.getPosition();
    bytes.data = static_cast<unsigned char*>(ddon_own_alloc(bytes.size != 0 ? bytes.size : 1, 16));
    if (bytes.data == nullptr) {
        entry_wall(name, "out of host storage");
    }
    if (in.read(bytes.data, bytes.size) != bytes.size) {
        entry_wall(name, "the stream gave less than its length");
    }
}

// What `in` holds in the PS4's layout, for a class whose resources the PC
// client wrote in a 32-bit one (`ddon_entry_translated`): an archive's entry,
// or a file the host read as the client wrote it. Bytes the host has no image
// of are the load's wall, since the class's load would take one layout for
// the other.
MtStream* translated_image(MtStream& in, const char* name, MT_CTSTR ext) {
    HeldBytes bytes;
    read_rest(in, name, bytes);
    MtStream* image = ddon_entry_image(bytes.data, bytes.size, ext);
    if (image == nullptr) {
        entry_wall(name, "no translated file has these bytes");
    }
    return image;
}

// The instance's own loadEnd. An rMaterial's that answers false is a wall and
// no answer of the game's: it looks its render states up in the shader package
// (0x11f3580, 142 objects by name) and its materials' classes in the registry,
// of which the host has some. Exit: those objects in the sShader2 stand-in.
bool load_end(const InnerLoad& request, cResource* resource) {
    const bool ended = (resource->*member(LoadEndOf{}))();
    if (!ended && &ddon_material_dti != nullptr && request.dti == &ddon_material_dti) {
        ddon_trap("rMaterial (host): loadEnd found no render state or material class");
    }
    return ended;
}

// 0x126d9fb-0x126dc3d: the instance joins the table before its load; a load
// that fails releases it.
Loaded load_from_stream(const InnerLoad& request, cResource*& answer) {
    cResource* resource = construct(*request.dti, request.path, request.id);
    const char* name = request.dti->getName();
    MtStream* image = !request.translated && ddon_entry_translated(name)
                          ? translated_image(*request.in, name, resource->getExt())
                          : nullptr;
    MtStream& in = image != nullptr ? *image : *request.in;
    resource->*member(SizeOf{}) = in.getLength();
    resource->*member(AttrOf{}) |= 0x80u;
    u32& word = state_word(resource);
    word = ((request.quality & 7u) << 8) | (word & 0xFFFFF8FFu);
    join_table(resource);
    ddon_inner_created();
    const bool loaded = resource->*member(SizeOf{}) != 0 && (resource->*member(LoadOf{}))(in) &&
                        load_end(request, resource);
    ddon_inner_file_close(image);
    if (loaded) {
        mark_loaded(resource);
        answer = resource;
        return Loaded::yes;
    }
    host_release(nullptr, resource);
    answer = nullptr;
    return Loaded::refused;
}

// 0x126dfb0 (`loadBlocking`): the quality from the mode's bits, the file
// `<path>.<ext>`; a load that fails, or no file, deletes the instance; one
// that loads joins the table.
Loaded load_from_file(const InnerLoad& request, cResource*& answer, NoFile no_file) {
    answer = nullptr;
    cResource* resource = construct(*request.dti, request.path, request.id);
    bool translated = true;
    MtStream* in = ddon_inner_file(request.path, resource->getExt(), &translated);
    if (in == nullptr && no_file == NoFile::keep_it) {
        join_table(resource);
        ddon_inner_created();
        answer = resource;
        return Loaded::no_file;
    }
    u32 quality = (request.mode & 0x8000u)   ? 1024u
                  : (request.mode & 0x4000u) ? 768u
                  : (request.mode & 0x2000u) ? 256u
                                             : (~(request.mode >> 3) & 0x200u);
    u32& word = state_word(resource);
    word = quality | (word & 0xFFFFF8FFu);
    if (in == nullptr) {
        delete static_cast<MtObject*>(resource);
        return Loaded::no_file;
    }
    // A translated file is in the PS4 layout already; another is as the PC
    // client wrote it.
    const char* name = request.dti->getName();
    if (!translated && ddon_entry_translated(name)) {
        MtStream* image = translated_image(*in, name, resource->getExt());
        ddon_inner_file_close(in);
        in = image;
    }
    resource->*member(SizeOf{}) = in->getLength();
    bool loaded = resource->*member(SizeOf{}) != 0 && (resource->*member(LoadOf{}))(*in) &&
                  load_end(request, resource);
    ddon_inner_file_close(in);
    if (!loaded) {
        delete static_cast<MtObject*>(resource);
        return Loaded::refused;
    }
    mark_loaded(resource);
    join_table(resource);
    ddon_inner_created();
    answer = resource;
    return Loaded::yes;
}

Loaded run_inner(const InnerLoad& request, cResource*& answer, NoFile no_file) {
    return request.in != nullptr ? load_from_stream(request, answer)
                                 : load_from_file(request, answer, no_file);
}

// The trial's child: the whole load and, when it loaded, the release that
// destroys it, so a wall in either stays there.
int trial(void* context) {
    cResource* answer = nullptr;
    Loaded loaded = run_inner(*static_cast<const InnerLoad*>(context), answer, NoFile::delete_it);
    if (answer != nullptr) {
        host_release(nullptr, answer);
    }
    return loaded == Loaded::yes ? 0 : loaded == Loaded::refused ? 1 : 2;
}

// Whether the stream's bytes are the PC client's XFS 15 database: its object
// table, right after the header, holds u32 offsets as the client wrote it, the
// first object's after the table itself, or the u64 offsets of a translated
// file (the PS4 reader's entries, 0xdcb1f0). The PC client has no other
// database. Or they are rZone's container (its DATA_MAGIC and DATA_VERSION),
// whose contents and layouts are such databases at places only its load
// reaches.
bool is_client_xfs(MtStream& in) {
    u32 head[8] = {};
    auto* bytes = reinterpret_cast<unsigned char*>(head);
    constexpr u32 kHead = sizeof head;
    u32 got = 0;
    while (got < kHead) {
        u32 n = in.read(bytes + got, kHead - got);
        if (n == 0) {
            return false;
        }
        got += n;
    }
    if (head[0] == 7237498u && head[1] == 2016020100u) {
        return true;
    }
    const u32 objects = head[4];
    return head[0] == 0x00534658u && (head[1] & 0xFFFFu) == 15u && objects != 0 &&
           (head[6] == 4u * objects || (head[6] == 8u * objects && head[7] == 0));
}

// The child that looks at a request's bytes: 0 for an XFS database of the PC
// client's, translated or not.
int look(void* context) {
    const InnerLoad& request = *static_cast<const InnerLoad*>(context);
    if (request.in != nullptr) {
        return is_client_xfs(*request.in) ? 0 : 1;
    }
    cResource* resource = construct(*request.dti, request.path, request.id);
    MtStream* in = ddon_inner_file(request.path, resource->getExt(), nullptr);
    return in != nullptr && is_client_xfs(*in) ? 0 : 1;
}

// A clean trial's rerun in the file's process, which keeps its answer.
struct Rerun {
    const InnerLoad* request;
    cResource* answer;
    Loaded loaded;
    NoFile no_file;
};

int rerun(void* context) {
    Rerun& state = *static_cast<Rerun*>(context);
    state.loaded = run_inner(*state.request, state.answer, state.no_file);
    return 0;
}

// The placeholder: the class's own instance, constructed and never
// loaded, in the table.
cResource* placeholder(cResource* resource) {
    join_table(resource);
    ddon_inner_created();
    return resource;
}

// For a host that looks at `request`'s file (`ddon_entry_looked_at`): the
// instance that stands for one in the 32-bit layout, with the reason in `why`,
// or null for any other file. An archive's entry is read from its stream here,
// to its end as its load would, so a load of it takes what was read:
// `request.in` becomes a stream over those bytes, `entry`, which the caller
// closes.
cResource* unread(InnerLoad& request, const char* name, char* why, unsigned long room,
                  MtStream*& entry) {
    cResource* resource = construct(*request.dti, request.path, request.id);
    MtStream* file = request.in == nullptr
                         ? ddon_inner_file(request.path, resource->getExt(), nullptr)
                         : nullptr;
    bool found = false;
    if (request.in != nullptr || file != nullptr) {
        HeldBytes bytes;
        read_rest(request.in != nullptr ? *request.in : *file, name, bytes);
        found = ddon_entry_unread(bytes.data, bytes.size, resource->getExt(), why, room);
        if (!found && request.in != nullptr) {
            entry = ddon_entry_image(bytes.data, bytes.size, resource->getExt());
            request.in = entry;
            request.translated = true;
        }
    }
    ddon_inner_file_close(file);
    if (found) {
        return resource;
    }
    delete static_cast<MtObject*>(resource);
    return nullptr;
}

// Whose load answered: a host class's is counted apart from the game's.
const char* loaded_by(const MtDTI& dti) {
#if __has_include("rArchive.h")
    if (ddon_engine::is_host_class(dti)) {
        return "kept by a host class";
    }
#endif
    return "loaded";
}

// A request answered by the placeholder, its reason recorded: `stand_in`, or
// an instance built for it.
cResource* answer_placeholder(const InnerLoad& request, const char* via, const char* why,
                              cResource* stand_in) {
    char outcome[600] = "placeholder: ";
    unsigned long n = __builtin_strlen(outcome);
    for (unsigned long i = 0; why[i] != 0 && n + 1 < sizeof outcome; ++i) {
        outcome[n++] = why[i];
    }
    outcome[n] = 0;
    ddon_inner_requested(request.dti->getName(), request.path, via, request.mode, outcome);
    return placeholder(stand_in != nullptr ? stand_in
                                           : construct(*request.dti, request.path, request.id));
}

// A request the table does not hold: its trial, then the load or the
// placeholder, recorded.
cResource* answer_by_trial(const InnerLoad& request, const char* via) {
    const char* name = request.dti->getName();
    char wall[512];
    const DdonInnerKey key{name, request.path, via, request.mode};
    DdonInnerTrial tried =
        ddon_inner_trial(key, &trial, const_cast<InnerLoad*>(&request), wall, sizeof wall);
    const char* differs = nullptr;
    if (tried == DdonInnerTrial::refused && request.in != nullptr && ddon_entry_translated(name)) {
        // As below, for every format the host translates: the PC client's
        // archives hold no entry it refuses, so a refusal of its image is a
        // gap of the reconstruction (a class it lacks).
        differs = "its load refused the translated image of the PC client's bytes";
    } else if (tried == DdonInnerTrial::refused) {
        // A load that refused the PC client's database refused its format, or
        // a class the reconstruction lacks (MtDTI::from's null, 0xdcb1f0),
        // which is never an answer of the game's (a child looks, so the
        // stream stays where it is).
        char unread[512];
        const DdonInnerKey bytes{name, request.path, "format", request.mode};
        if (ddon_inner_trial(bytes, &look, const_cast<InnerLoad*>(&request), unread,
                             sizeof unread) == DdonInnerTrial::loaded) {
            differs = "format differs: the PC client's XFS 15 database";
        }
    }
    const bool direct = tried == DdonInnerTrial::direct;
    if (differs == nullptr &&
        (direct || tried == DdonInnerTrial::loaded || tried == DdonInnerTrial::refused)) {
        Rerun state{&request, nullptr, Loaded::no_file,
                    direct ? NoFile::keep_it : NoFile::delete_it};
        ddon_inner_rerun(&rerun, &state);
        if (direct && state.loaded == Loaded::refused) {
            // Only a refused trial leaves the stream for `look`: the file
            // runs again with a trial for every load.
            ddon_trap("sResource (host): a load with no trial returned false");
        }
        ddon_inner_requested(name, request.path, via, request.mode,
                             state.loaded == Loaded::yes       ? loaded_by(*request.dti)
                             : state.loaded == Loaded::refused ? "load returned false"
                             : direct ? "placeholder: no file of the PC client"
                                      : "no file");
        return state.answer;
    }
    return answer_placeholder(request, via,
                              differs != nullptr                 ? differs
                              : tried == DdonInnerTrial::no_file ? "no file of the PC client"
                                                                 : wall,
                              nullptr);
}

// A request the table does not hold: the placeholder at once for a file that
// the host knows no load of, else `answer_by_trial`.
cResource* answer_request(const InnerLoad& asked, const char* via) {
    const char* name = asked.dti->getName();
    if (!ddon_entry_looked_at(name)) {
        return answer_by_trial(asked, via);
    }
    InnerLoad request = asked;
    MtStream* entry = nullptr;
    char why[512];
    cResource* stand_in = unread(request, name, why, sizeof why, entry);
    cResource* answer = stand_in != nullptr ? answer_placeholder(request, via, why, stand_in)
                                            : answer_by_trial(request, via);
    ddon_inner_file_close(entry);
    return answer;
}

// A hit in the table: its count raised (0x126dc6b).
cResource* found(cResource* resource, const MtDTI& dti, MT_CTSTR path, const char* via, u32 mode) {
    ++(resource->*member(RefCountOf{}));
    ddon_inner_requested(dti.getName(), path, via, mode, "found");
    return resource;
}

cResource* host_create(sResource*, const MtDTI& dti, MT_CTSTR path, u32 mode) {
    require_constructed(dti, path, "file", mode);
    u64 id = resource_id(dti, path);
    if (cResource* hit = resource_by_id(id)) {
        return found(hit, dti, path, "file", mode);
    }
    if ((mode & 0x80u) != 0) {
        ddon_inner_requested(dti.getName(), path, "file", mode, "not loaded (mode 0x80)");
        return nullptr;
    }
    InnerLoad request{&dti, path, id, nullptr, mode, 0};
    if ((mode & 0x203u) != 1u) {
        // precreate (0x200) and the asynchronous load (2): the host has
        // neither.
        ddon_inner_requested(dti.getName(), path, "file", mode,
                             "placeholder: a mode the host does not load");
        return placeholder(construct(dti, path, id));
    }
    cResource* answer = answer_request(request, "file");
    if (answer != nullptr && (mode & 0x100u) != 0) {
        answer->*member(AttrOf{}) |= 0x800u;
    }
    return answer;
}

cResource* host_create_from_stream(sResource*, MtStream& in, const MtDTI& dti, MT_CTSTR path,
                                   cResource::QUALITY quality) {
    require_constructed(dti, path, "stream", static_cast<u32>(quality));
    u64 id = resource_id(dti, path);
    cResource* answer = nullptr;
    if (cResource* hit = resource_by_id(id)) {
        answer = found(hit, dti, path, "stream", static_cast<u32>(quality));
    } else {
        InnerLoad request{
            &dti, path, id, &in, static_cast<u32>(quality), static_cast<u32>(quality)};
        answer = answer_request(request, "stream");
    }
#if __has_include("rArchive.h")
    ddon_engine::note_archive_entry(in, dti, path, static_cast<u32>(quality), answer);
#endif
    return answer;
}

void host_add_ref(sResource*, cResource* resource) {
    if (resource_of(resource) == nullptr) {
        ddon_trap("sResource (host): addRef of a resource the host did not create");
    }
    ++(resource->*member(RefCountOf{}));
}

void host_release(sResource*, cResource* resource) {
    cResource** slot = resource_of(resource);
    if (slot == nullptr) {
        // A resource the game built itself through the engine's allocators
        // (`new (16u) rRegionBreakInfo()`, ELF 0x6e3170; rObjCollision's three
        // tables), alive by its block: `cResource::cResource`
        // starts its count at 1, and its owner's destructor releases it through
        // the manager (0xe5e8f0). Anything else, a block already freed among
        // them, is no resource here. The block's table is the only test: this
        // reads the object only after it.
        if (!ddon_game_allocated(resource)) {
            ddon_trap("sResource (host): release of a resource the host did not create");
        }
        auto& count = resource->*member(RefCountOf{});
        if (count <= 0) {
            ddon_trap(
                "sResource (host): release of a game-built resource whose count is already zero");
        }
        if (--count == 0) {
            delete static_cast<MtObject*>(resource);
        }
        return;
    }
    // 0x126b420: the last release leaves the table, then deletes.
    if (--(resource->*member(RefCountOf{})) > 0) {
        return;
    }
    *slot = resources[--resource_count];
    ddon_inner_released();
    // `MtObject`'s destructor is public and virtual: the class's own
    // deleting destructor runs.
    delete static_cast<MtObject*>(resource);
}

// `sResource::create(u64 id)` (slot 14; ELF 0x126e630, sResource.cpp:4177-4196)
// returns the resource of the id table at +0x8048 whose `mID` (+0x60) is `id`
// and whose state has no 0x50 bit, with its count raised, and nullptr when the
// table holds no match: here, the host's table of what it answered (an ARCS
// archive's 8-byte keys find nothing at a file's start).
cResource* host_create_by_id(sResource*, u64 id) {
#if __has_include("rArchive.h")
    ddon_engine::note_archive_key(id);
#endif
    cResource* resource = resource_by_id(id);
    if (resource != nullptr) {
        ++(resource->*member(RefCountOf{}));
    }
    return resource;
}

[[noreturn]] void host_resources_other(sResource*) {
    ddon_trap(
        "sResource (host): a virtual other than create(MtStream&, const MtDTI&, MT_CTSTR, "
        "QUALITY), create(const MtDTI&, MT_CTSTR, u32), create(u64), addRef or release");
}

// Offset to top and the type information, then the slots.
void* host_resources_vtable[2 + kHostSlots];
alignas(16) unsigned char host_resources[sizeof(sResource)];

}  // namespace

// `sResource::mpInstance` is private; set by symbol, as the allocator table.
extern sResource* ddon_resource_manager __asm__("_ZN9sResource10mpInstanceE");

#if __has_include("MtProperty.h")
#include "MtProperty.h"

// `MtProperty::mpCustom` is private; set by symbol. `sResource::sResource`
// registers its `Property` there (0x126a269, the one call of
// `MtProperty`'s custom registration, 0xd625f0, which takes the first free entry), so
// a property of the custom type "resource" is TYPE_CUSTOM and its load and
// save go through `sResource::Property`.
extern MtProperty::Custom* ddon_property_customs[16] __asm__("_ZN10MtProperty8mpCustomE")
    __attribute__((weak));

namespace {

void host_resource_property_init() {
    if (&ddon_property_customs[0] != nullptr) {
        static sResource::Property property;
        ddon_property_customs[0] = &property;
    }
}

}  // namespace

#else

namespace {

void host_resource_property_init() {}

}  // namespace

#endif

namespace {

void host_resources_init() {
    host_resource_property_init();
    using Create = cResource* (sResource::*)(const MtDTI&, MT_CTSTR, u32);
    using Reference = void (sResource::*)(cResource*);
    using CreateById = cResource* (sResource::*)(u64);
    using CreateFromStream =
        cResource* (sResource::*)(MtStream&, const MtDTI&, MT_CTSTR, cResource::QUALITY);
    unsigned long create =
        slot_of(Create{&sResource::create},
                "sResource (host): create(const MtDTI&, MT_CTSTR, u32) is no virtual of sResource");
    unsigned long create_from_stream = slot_of(CreateFromStream{&sResource::create},
                                               "sResource (host): create(MtStream&, const MtDTI&, "
                                               "MT_CTSTR, QUALITY) is no virtual of sResource");
    unsigned long create_by_id = slot_of(
        CreateById{&sResource::create}, "sResource (host): create(u64) is no virtual of sResource");
    unsigned long add_ref =
        slot_of(Reference{member(AddRefOf{})},
                "sResource (host): addRef(cResource*) is no virtual of sResource");
    unsigned long release =
        slot_of(Reference{member(ReleaseOf{})},
                "sResource (host): release(cResource*) is no virtual of sResource");
    for (unsigned long i = 0; i < kHostSlots; ++i) {
        host_resources_vtable[2 + i] = reinterpret_cast<void*>(&host_resources_other);
    }
    host_resources_vtable[2 + create] = reinterpret_cast<void*>(&host_create);
    host_resources_vtable[2 + create_from_stream] =
        reinterpret_cast<void*>(&host_create_from_stream);
    host_resources_vtable[2 + create_by_id] = reinterpret_cast<void*>(&host_create_by_id);
    host_resources_vtable[2 + add_ref] = reinterpret_cast<void*>(&host_add_ref);
    host_resources_vtable[2 + release] = reinterpret_cast<void*>(&host_release);
    void* vptr = static_cast<void*>(&host_resources_vtable[2]);
    __builtin_memcpy(host_resources, static_cast<const void*>(&vptr), sizeof vptr);
    ddon_resource_manager = reinterpret_cast<sResource*>(host_resources);
}

}  // namespace

void ddon_engine::start_resources() { host_resources_init(); }
