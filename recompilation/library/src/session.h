// The library's own seam between its API (`resource.cpp`) and its default
// host (`host.cpp`), and the root table the build generates. Not public: it
// includes the reconstruction's `MtStream.h`, after the system headers.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "MtStream.h"
#include "resource.h"
#include "host.h"

// One root's files: their extension, and which of them the PC client wrote in
// a format of its own, which the root's PS4 code does not read.
struct DdonRootFiles {
    const char* extension;
    // What differs ("32-bit texture offsets"); null when no file does.
    const char* pc_format;
    // Where a file that the PS4 code reads holds the number `ps4_value`;
    // negative when every file differs.
    std::int64_t ps4_at;
    std::uint32_t ps4_value;
};

// One root the library offers: its hooks (`root.h`), the
// setter of its file's game path, or null, and its files, or null.
struct DdonLibraryRoot {
    const DdonRoot* root;
    void (*place_path)(void* root, const char* path);
    const DdonRootFiles* files;
};
// The build's roots, null-terminated (generated beside the reconstruction).
extern const DdonLibraryRoot* const ddon_library_roots[];

namespace ddon {
namespace session {

// What one load, save or destroy records while it runs.
struct Entry {
    // What runs, as `Trap::during` says it.
    const char* what = nullptr;
    std::vector<std::string>* stubs = nullptr;
    std::vector<InnerRequest>* inner = nullptr;
    InnerLoads inner_loads = InnerLoads::in_place;
    // Where an inner file `<path>.<ext>` resolves, ending in `/`; empty for
    // none.
    std::string archive_dir;
};

// The engine set up once (`ddon_engine_init`), before the first entry.
void set_up();
// One entry at a time: a second traps.
void begin(Entry& entry);
void end();
// The resources alive in the manager's table.
unsigned inner_alive();
const std::vector<std::string>& stubs_before_any_entry();
// A file as its class's PS4 code reads it.
struct Source {
    std::vector<unsigned char> bytes;
    // They are the translation of a file in the PC client's format.
    bool from_pc = false;
    // What sets the file apart from what that code reads, in a few words, where
    // the library cannot translate it; empty for a file that can be loaded.
    std::string why;
};
// The source of a file of extension `ext`. Of a class that is no root of this
// build only the 32-bit layout is known.
Source source_of(const char* ext, std::vector<unsigned char> bytes);

}  // namespace session

// A file's bytes as the engine's stream interface. Reads asked at the end
// are counted, and told apart (`overrun`); a seek outside the bytes is clamped and noted. As an
// output stream (`writable`), a read serves nothing and is noted, and a write grows the bytes.
class MemoryStream final : public MtStream {
public:
    MemoryStream(std::vector<unsigned char>& bytes, bool writable)
        : mBytes(bytes), mWritable(writable) {}
    bool isReadable() override { return !mWritable; }
    bool isWritable() override { return mWritable; }
    bool isSeekable() override { return true; }
    bool isAsyncReadable() override { return false; }
    u32 getPosition() override { return mPos; }
    u32 read(void* ptr, u32 bytes) override;
    u32 readAsync(void* ptr, u32 bytes) override { return read(ptr, bytes); }
    bool isAsyncReading() const override { return false; }
    u32 write(const void* ptr, u32 bytes) override;
    u32 getLength() override { return static_cast<u32>(mBytes.size()); }
    u32 seek(s32 offset, MtStream::SEEK_ORIGIN origin) override;
    void skip(u32 size) override { seek(static_cast<s32>(size), ORG_CURRENT); }
    bool isAsyncOperationSucceeded() const override { return true; }

    // Whether something asked for more than the bytes hold. One read at the
    // end alone does not: `MtDataReader::read` fills its buffer again after a
    // request that ended where the buffer does, and then asks nothing of it.
    // That fill follows a read into the caller's memory; a load that lacks
    // bytes fills the same buffer twice, has had a read come back short, or
    // asks again.
    bool overrun() const {
        return misused || starved || (reads_at_end > 1 && refills_at_end != reads_at_end);
    }

    unsigned reads_at_end = 0;
    unsigned refills_at_end = 0;
    bool starved = false;
    bool misused = false;

private:
    std::vector<unsigned char>& mBytes;
    bool mWritable;
    u32 mPos = 0;
    bool mLastEmpty = false;
    bool mLastShort = false;
    const void* mLastInto = nullptr;
};

}  // namespace ddon
