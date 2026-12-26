// The load/save library's interface: one resource file of the game loaded
// through its class's own `load`, saved through that class's own `save`, and
// destroyed. C++17, no exceptions, no RTTI: a result says what happened in
// its `Status`.
//
// It includes standard headers only and declares the engine's types without
// including theirs. The game's headers declare some names of the PS4's C
// library, so include the standard headers before them.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class cResource;
struct DdonRoot;

namespace ddon {

enum class Status {
    // `load` returned true, read every byte, asked for no more than the file
    // holds and reached no stub.
    ok,
    load_returned_false,
    // Bytes are left, or the load asked for more than the file holds: the file
    // is cut short, or the load reads it wrongly.
    not_whole,
    // The load or save ran a function that the reconstruction has no body of
    // (its name in `stubs`).
    stub_reached,
    // The library offers no class of this name (`classes`).
    unknown_class,
    // The file is in a format of the PC client's own, which the PS4 code of its
    // class does not read and the library has no translation of (`why` names
    // it, and what a damaged file breaks): not loaded. Of a save: what it wrote
    // cannot be put in the client's format.
    format_differs,
    // The class has no `save` of its own.
    no_save,
    save_returned_false,
    // The save read its output stream, or moved outside what it had written:
    // its bytes are no copy of the file.
    save_used_stream,
    // `InnerLoads::isolate` on Windows, which cannot do it.
    unsupported_option,
    // The file cannot be opened.
    io_error,
};

// The name of a status, as the library spells it.
const char* status_name(Status status);

// What becomes of a file that the loaded one asks for: an archive's entry, or
// another file that it names. One in a format of the PC client's own that the
// library does not translate is never loaded: the outer file gets an empty
// object of the class in its place.
enum class InnerLoads {
    // Each is first loaded in a process of its own. One that reaches a missing
    // function or a stub, or that crashes, does so there, and the outer file
    // gets an empty object. Linux only; elsewhere `unsupported_option`.
    isolate,
    // Each is loaded in this process: a stub inside it fails the outer file's
    // load (`stub_reached`), and a missing function ends the process.
    in_place,
    // None is loaded: the outer file gets an empty object, its path set.
    placeholder,
};

// One file that the load asked the engine's resource manager for: its class,
// its path in the game and what became of it, in a few words.
struct InnerRequest {
    std::string class_name, path, outcome;
};

struct LoadOptions {
    // The file's path in the game, without its extension (`cResource::mPath`).
    // By default it is taken from the file's place under `data_root`: the path
    // below the nearest folder with an archive of the same name beside it.
    const char* game_path = nullptr;
    // The client's `rom` folder. The files that a load asks for are found
    // below the folder of the outer file's archive, else below this one.
    const char* data_root = nullptr;
    // By default the way that works here.
#if defined(_WIN32)
    InnerLoads inner = InnerLoads::in_place;
#else
    InnerLoads inner = InnerLoads::isolate;
#endif
};

// The one owner of a loaded object; it can be moved, not copied.
class Resource {
public:
    Resource() = default;
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
    Resource(Resource&& other) noexcept;
    Resource& operator=(Resource&& other) noexcept;
    // Runs the class's own destructor, which releases the files that the load
    // asked for.
    ~Resource();
    explicit operator bool() const { return mObject != nullptr; }
    const char* class_name() const;
    // Include the class's header to use it as its type.
    cResource* get() const;

private:
    friend struct Access;
    const DdonRoot* mRoot = nullptr;
    void* mObject = nullptr;
    // Its file was in the PC client's format, which `save` then writes too.
    bool mFromPc = false;
};

struct LoadResult {
    Status status = Status::io_error;
    // Held only when `status` is `ok`: after any other load the object is
    // destroyed already.
    Resource resource;
    // How far the load read, and the file's size. The class's code reads the
    // translation of a file in the PC client's format; `consumed` is then the
    // file's size less the bytes that the load left.
    std::uint32_t consumed = 0, size = 0, reads_at_end = 0;
    std::vector<std::string> stubs;
    std::vector<InnerRequest> inner;
    // `format_differs`: what differs, in a few words.
    std::string why;
    // How many inner files a failed load left behind once its object was
    // destroyed; for an `ok` one, `destroy` returns it.
    unsigned inner_left_after_destroy = 0;
};

struct SaveResult {
    Status status = Status::no_save;
    // In the format that the resource's file had.
    std::vector<unsigned char> bytes;
    std::vector<std::string> stubs;
    // `format_differs`: what the save's bytes break, in a few words.
    std::string why;
};

// A file's bytes in the other client's format.
struct Translation {
    // `ok`; `format_differs`, with what the bytes break in `why`; or
    // `unknown_class`, a class whose files the library does not translate.
    Status status = Status::unknown_class;
    std::vector<unsigned char> bytes;
    std::string why;
};

// The classes that the library offers, ended by a null.
const char* const* classes();
// The extension of a class's files, without its dot; null for no such class.
const char* extension_of(const char* class_name);
// The class that reads files of `path`'s extension, or null.
const char* class_of(const char* path);
// The stubs that the library's own start reached, before any load.
const std::vector<std::string>& setup_stubs();
LoadResult load_file(const char* class_name, const char* path, const LoadOptions& options = {});
LoadResult load_bytes(const char* class_name, const void* bytes, std::size_t size,
                      const LoadOptions& options = {});
SaveResult save(const Resource& resource);
// A file of the PC client as the class's PS4 code reads it, and the way back.
// A load and a save do this themselves. These are for a tool that changes a
// file whose class has no `save`, as a texture's or a model's. The library
// translates rCollision, rModel, rSoundBank and rTexture.
Translation pc_to_ps4(const char* class_name, const void* bytes, std::size_t size);
Translation ps4_to_pc(const char* class_name, const void* bytes, std::size_t size);
// Destroys the object; returns how many inner files it left behind.
unsigned destroy(Resource&& resource);

// A file in a format of the PC client's own, as the end of a sentence about
// it: "in a format of the PC client's own (32-bit XFS), which ...". `why` is
// `LoadResult::why`.
std::string pc_format_text(const std::string& why);

// The inner file that is being loaded in this process, as its path and class;
// empty for none.
std::string inner_at_work();

// What cannot go on: a function that the reconstruction lacks was reached.
struct Trap {
    // The function, or what the library has no answer for.
    const char* name;
    // The library's call that reached it: "load", "save" or "destroy". Null
    // when the program itself did, outside of these.
    const char* during;
};
// A sentence without its full stop: what reached the function, its name and
// the inner file at work.
std::string trap_text(const Trap& trap);

// Must not return, since nothing can unwind without exceptions. The default
// prints `trap_text` and ends the process with exit code 3.
using TrapHandler = void (*)(const Trap& trap);
void set_trap_handler(TrapHandler handler);

}  // namespace ddon
