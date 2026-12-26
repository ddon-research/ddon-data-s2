#include "engine.h"

// `rArchive::mpGetCipherKey`: the getter the PC
// client installs at run time. rArchive::load (0x11c1370, rArchive.cpp:2488)
// calls it for an ARCC archive and hands its key to MtCipher::setKeyString;
// nothing in the PS4 ELF sets it (its three references are loads in that
// function, no relocation names it), so the PS4 build reads no ARCC table.
// The key is a host fact, never game code: the PC client's public key, the
// same text as ddon-extractor's BlowFishUtil, and it decodes 16,923 of the PC client's
// 16,923 ARCC entry tables (319,556 entries, names zero-padded, offset plus
// size inside the file).
// The reconstruction defines the pointer; the stand-in only sets it. Only where a
// reconstruction has the class: a reconstruction of a few classes may not.
#if __has_include("rArchive.h")
#include "rArchive.h"

namespace {

bool host_cipher_key(rArchive::CIPHER_KEY& key, rArchive*) {
    static const char text[] = "ABB(DF2I8[{Y-oS_CCMy(@<}qR}WYX11M)w[5V.~CbjwM5q<F1Iab+-";
    static_assert(sizeof(text) <= sizeof(key.key), "the key and its NUL fit CIPHER_KEY");
    __builtin_memset(key.key, 0, sizeof(key.key));
    __builtin_memcpy(key.key, text, sizeof(text));
    return true;
}

}  // namespace

extern rArchive::cipher_cb ddon_archive_cipher_key __asm__("_ZN8rArchive14mpGetCipherKeyE");

// rArchive's container writer: a save the
// host writes, never the game's (the ELF writes no archive), run as the root's
// derived save with route `host` and counted apart from the game's own save.
// It writes the header from the loaded archive (`mbCrypted`, DATA_VERSION,
// `mResourceNum`), the table of contents from each entry's resource (path,
// class id, quality, sizes) and the host's notes of what the load asked
// (where each entry was), and each entry's bytes: a loaded resource whose
// class has a `save` of its own writes them, through its derived save where
// the reconstruction has one (`ddon_entry_save`: a class whose own save reads no
// member and writes no file, as rSwingModel's, which returns false). Where
// they are exactly what the load was given (what the entry's stored bytes
// inflate to, or that in the PS4 layout, `saves_back`), those stay: how
// the PC packer's zlib deflated them is no fact of the resource (the host's
// zlib 1.4 reproduces no level or memory setting of 34 of 36 measured
// rGUIMessage entries whose saved bytes are equal). Otherwise they are
// deflated (zlib's default level; host zlib) and padded to 8 bytes with
// zeros. Any other entry gets its stored bytes, kept as the load reached
// them, and so does a class the host translates whose save does not give its
// image back: raw fills, each counted by class (`ddon_note_kept_entry`), so an
// archive's round trip shows its container and nothing of them. A derived save
// that puts an XFS file's own bytes back is no entry's. An ARCC table and its
// entries are encrypted again with the game's own MtCipher under the host's key (above).
// An ARCS archive writes its 8-byte keys as the load asked for them. What the
// notes cannot answer (an entry the load never asked for, a quality the clamp
// hid) fails the save: nothing is guessed.
extern "C" int compress2(unsigned char* dest, unsigned long* dest_len, const unsigned char* source,
                         unsigned long source_len, int level);
extern "C" unsigned long compressBound(unsigned long source_len);
extern "C" int uncompress(unsigned char* dest, unsigned long* dest_len, const unsigned char* source,
                          unsigned long source_len);

// How an entry's resource is saved: its class's derived save, or null for
// the game's own. Defined beside rArchive's hooks where one exists for a class
// with a `save` of its own; absent elsewhere.
using DdonEntrySave = bool (*)(const cResource&, MtStream&);
__attribute__((weak)) DdonEntrySave ddon_entry_save(const cResource& resource);

// The base `save` (cResource.cpp, returns false): a class whose vtable holds
// it has no save of its own.
extern bool ddon_base_save(cResource*, MtStream&) __asm__("_ZN9cResource4saveER8MtStream");

namespace {

DDON_GRANT(ArcResourcesOf, &rArchive::mpResource);
DDON_GRANT(ArcCountOf, &rArchive::mResourceNum);
DDON_GRANT(ArcEncryptedOf, &rArchive::mbCrypted);
DDON_GRANT(DecompressInOf, &rArchive::DecompressStream::mpIn);
DDON_GRANT(DecompressArcOf, &rArchive::DecompressStream::mpArc);
DDON_GRANT(DecompressOffsetOf, &rArchive::DecompressStream::mInOffset);
DDON_GRANT(DecompressDataSizeOf, &rArchive::DecompressStream::mDataSize);
DDON_GRANT(DecompressOrgSizeOf, &rArchive::DecompressStream::mOrgSize);
DDON_GRANT(CipherInOf, &rArchive::CipherStream::mpSt);

// A growable byte buffer in host storage.
struct Bytes {
    unsigned char* data = nullptr;
    unsigned long size = 0;
    unsigned long capacity = 0;

    void reserve(unsigned long wanted) {
        if (wanted <= capacity) {
            return;
        }
        unsigned long grown = capacity * 2 > wanted ? capacity * 2 : wanted;
        auto* next = static_cast<unsigned char*>(ddon_own_alloc(grown, 16));
        if (next == nullptr) {
            ddon_trap("rArchive's writer (host): out of host storage");
        }
        if (size != 0) {
            __builtin_memcpy(next, data, size);
        }
        ddon_host_free(data);
        data = next;
        capacity = grown;
    }
    void resize(unsigned long wanted) {
        reserve(wanted);
        if (wanted > size) {
            __builtin_memset(data + size, 0, wanted - size);
        }
        size = wanted;
    }
    void put(unsigned long at, const void* from, unsigned long n) {
        if (at + n > size) {
            resize(at + n);
        }
        if (n != 0) {
            __builtin_memcpy(data + at, from, n);
        }
    }
    void release() {
        ddon_host_free(data);
        data = nullptr;
        size = capacity = 0;
    }
};

// A save's sink: what it writes, in host storage; a read is no save's.
class SinkStream final : public MtStream {
public:
    explicit SinkStream(Bytes& bytes) : mBytes(bytes) {}
    bool isReadable() override { return false; }
    bool isWritable() override { return true; }
    bool isSeekable() override { return true; }
    bool isAsyncReadable() override { return false; }
    u32 getPosition() override { return mPos; }
    u32 read(void*, u32) override {
        mRead = true;
        return 0;
    }
    u32 readAsync(void* ptr, u32 bytes) override { return read(ptr, bytes); }
    bool isAsyncReading() const override { return false; }
    u32 write(const void* ptr, u32 bytes) override {
        mBytes.put(mPos, ptr, bytes);
        mPos += bytes;
        return bytes;
    }
    u32 getLength() override { return static_cast<u32>(mBytes.size); }
    u32 seek(s32 offset, MtStream::SEEK_ORIGIN origin) override {
        // `long`, 8 bytes on every route with no system header (above): the PS4 and the
        // host are LP64, and the export's Windows build widens it (windows-lp64.h).
        long base =
            origin == ORG_BEGIN ? 0 : static_cast<long>(origin == ORG_CURRENT ? mPos : mBytes.size);
        long target = base + offset;
        if (target < 0 || target > static_cast<long>(mBytes.size)) {
            mRead = true;
            target = target < 0 ? 0 : static_cast<long>(mBytes.size);
        }
        mPos = static_cast<u32>(target);
        return mPos;
    }
    void skip(u32 size) override { seek(static_cast<s32>(size), ORG_CURRENT); }
    bool isAsyncOperationSucceeded() const override { return true; }
    // A read, or a seek outside what was written: not a plain save.
    bool strayed() const { return mRead; }

private:
    Bytes& mBytes;
    u32 mPos = 0;
    bool mRead = false;
};

// One entry an archive's load asked the manager for (slot 13), as the host
// saw it: the request's own arguments, the entry's place in the file from
// the decompressing stream `DecompressStream::open` set (rArchive.h), the
// answer, and the entry's stored bytes.
struct ArchiveEntry {
    const rArchive* archive;
    u32 type;
    char path[64];
    u32 quality;
    u32 offset;
    u32 datasize;
    u32 orgsize;
    cResource* answer;
    // The file's own bytes, which outlive the save.
    struct {
        const unsigned char* data;
        unsigned long size;
    } kept;
};

ArchiveEntry* archive_entries = nullptr;
unsigned long archive_entry_count = 0;
unsigned long archive_entry_capacity = 0;
Bytes archive_keys;  // create(u64)'s ids, 8 bytes each, in the order asked

// Whether `resource` was loaded (`mark_loaded`) and its class has a `save`
// of its own.
bool writes_itself(cResource* resource) {
    if (resource == nullptr || (state_word(resource) & 1u) == 0) {
        return false;
    }
    using Save = bool (cResource::*)(MtStream&);
    static const unsigned long slot =
        slot_of(Save{member(SaveOf{})},
                "rArchive's writer (host): save(MtStream&) is no virtual of cResource");
    void* const* vtable = nullptr;
    __builtin_memcpy(static_cast<void*>(&vtable), static_cast<const void*>(resource),
                     sizeof vtable);
    return vtable[slot] != reinterpret_cast<void*>(&ddon_base_save);
}

}  // namespace

void ddon_engine::note_archive_entry(MtStream& in, const MtDTI& dti, MT_CTSTR path, u32 quality,
                                     cResource* answer) {
    if (&in.getDTI() != &rArchive::DecompressStream::DTI) {
        return;
    }
    auto& stream = static_cast<rArchive::DecompressStream&>(in);
    if (archive_entry_count == archive_entry_capacity) {
        unsigned long grown = archive_entry_capacity ? archive_entry_capacity * 2 : 64;
        auto* next = static_cast<ArchiveEntry*>(ddon_own_alloc(grown * sizeof(ArchiveEntry), 16));
        if (next == nullptr) {
            ddon_trap("rArchive's writer (host): out of host storage");
        }
        if (archive_entry_count != 0) {
            __builtin_memcpy(static_cast<void*>(next), archive_entries,
                             archive_entry_count * sizeof(ArchiveEntry));
        }
        ddon_host_free(archive_entries);
        archive_entries = next;
        archive_entry_capacity = grown;
    }
    ArchiveEntry& entry = archive_entries[archive_entry_count++];
    __builtin_memset(static_cast<void*>(&entry), 0, sizeof entry);
    entry.archive = stream.*member(DecompressArcOf{});
    entry.type = dti.getID();
    for (unsigned long i = 0; path != nullptr && path[i] != 0 && i + 1 < sizeof entry.path; ++i) {
        entry.path[i] = path[i];
    }
    entry.quality = quality;
    entry.offset = stream.*member(DecompressOffsetOf{});
    entry.datasize = stream.*member(DecompressDataSizeOf{});
    entry.orgsize = stream.*member(DecompressOrgSizeOf{});
    entry.answer = answer;
    // The bytes below the cipher: the file's own, where the entry lies
    // (`ddon_input_bytes` answers only for the file's input stream).
    MtStream* below = stream.*member(DecompressInOf{});
    if (entry.archive != nullptr && entry.archive->*member(ArcEncryptedOf{}) != 0 &&
        below != nullptr) {
        below = static_cast<rArchive::CipherStream*>(below)->*member(CipherInOf{});
    }
    if (const unsigned char* stored = ddon_input_bytes(below, entry.offset, entry.datasize)) {
        entry.kept = {stored, entry.datasize};
    }
}

namespace {

// Whether `raw`, what `resource` saved, is what its load was given: the bytes
// `entry`'s stored ones inflate to, or their PS4 image for a class whose files
// the host translates, the way back being injective on what it accepts: the
// verdict a root's own file of that class gets.
bool saves_back(const ArchiveEntry& entry, const MtCipher* cipher, cResource& resource,
                const Bytes& raw) {
    if (entry.kept.size == 0 || entry.kept.size != entry.datasize) {
        return false;
    }
    Bytes stored;
    stored.put(0, entry.kept.data, entry.kept.size);
    if (cipher != nullptr) {
        cipher->decryptBF(stored.data, stored.data, static_cast<u32>(stored.size));
    }
    Bytes inflated;
    inflated.resize(entry.orgsize + 1ul);
    unsigned long size = inflated.size;
    bool same =
        uncompress(inflated.data, &size, stored.data, stored.size) == 0 && size == entry.orgsize;
    stored.release();
    if (same && ddon_entry_translated(resource.getDTI().getName())) {
        MtStream* image = ddon_entry_image(inflated.data, entry.orgsize, resource.getExt());
        same = image != nullptr;
        if (same) {
            size = image->getLength();
            inflated.resize(size);
            same = image->read(inflated.data, static_cast<u32>(size)) == size;
            ddon_inner_file_close(image);
        }
    }
    same = same && size == raw.size && __builtin_memcmp(inflated.data, raw.data, raw.size) == 0;
    inflated.release();
    return same;
}

}  // namespace

void ddon_engine::note_archive_key(u64 id) { archive_keys.put(archive_keys.size, &id, sizeof id); }

// The writer itself, which rArchive's hooks name as its save.
bool ddon_archive_save(const rArchive& root, MtStream& out) {
    const u32 count = root.*member(ArcCountOf{});
    cResource* const* archived = root.*member(ArcResourcesOf{});
    const bool encrypted = root.*member(ArcEncryptedOf{}) != 0;
    rArchive::ARCHIVE_HDR header{};
    header.version = 7;  // rArchive::DATA_VERSION, the only one load takes
    header.resource_num = static_cast<u16>(count);
    if (header.resource_num != count) {
        return false;
    }
    unsigned long first = 0;
    unsigned long entries = 0;
    for (unsigned long i = 0; i < archive_entry_count; ++i) {
        if (archive_entries[i].archive == &root) {
            first = entries++ == 0 ? i : first;
        }
    }
    Bytes image;
    if (!encrypted && entries == 0) {
        // ARCS: the keys, as the load asked for them (0x11c15c1).
        if (count == 0 || archive_keys.size != count * 8ul) {
            return false;
        }
        header.magic = 0x53435241u;
        image.put(0, &header, sizeof header);
        for (u32 i = 0; i < count; ++i) {
            u64 key = 0;
            __builtin_memcpy(&key, archive_keys.data + i * 8ul, sizeof key);
            if (archived[i] != nullptr && archived[i]->*member(IdOf{}) != key) {
                return false;
            }
            image.put(sizeof header + i * 8ul, &key, sizeof key);
        }
        bool wrote = out.write(image.data, static_cast<u32>(image.size)) == image.size;
        image.release();
        return wrote;
    }
    if (entries != count) {
        return false;
    }
    header.magic = encrypted ? 0x43435241u : 0x00435241u;
    rArchive::CIPHER_KEY key{};
    MtCipher cipher;
    if (encrypted) {
        if (ddon_archive_cipher_key == nullptr ||
            !ddon_archive_cipher_key(key, const_cast<rArchive*>(&root))) {
            return false;
        }
        cipher.setKeyString(reinterpret_cast<MT_CTSTR>(key.key));
        cipher.initializeBF();
    }
    const unsigned long table = sizeof header + count * sizeof(rArchive::RESOURCE_INFO);
    image.resize(table);
    image.put(0, &header, sizeof header);
    const s32 root_quality = static_cast<s32>(root.getQuality());
    bool ok = true;
    for (u32 i = 0, at = static_cast<u32>(first); ok && i < count; ++at) {
        const ArchiveEntry& entry = archive_entries[at];
        if (entry.archive != &root) {
            continue;
        }
        cResource* resource = archived[i];
        if (resource != entry.answer) {
            ok = false;
            break;
        }
        // The load's quality, clamped to [QUALITY_LOWEST, QUALITY_HIGHEST]
        // after the archive's own was added (0x11c1bf0-0x11c1c2b): at a bound
        // the clamp may have hidden the stored value.
        const s32 stored_quality =
            static_cast<s32>(entry.quality) - root_quality + rArchive::QUALITY_DEFAULT;
        if (entry.quality == rArchive::QUALITY_HIGHEST ||
            (entry.quality == rArchive::QUALITY_LOWEST && stored_quality != 0) ||
            stored_quality < 0 || stored_quality > 7) {
            ok = false;
            break;
        }
        rArchive::RESOURCE_INFO info{};
        const char* path = resource != nullptr ? &(resource->*member(PathOf{}))[0] : entry.path;
        for (unsigned long c = 0; path[c] != 0 && c + 1 < sizeof info.path; ++c) {
            info.path[c] = path[c];
        }
        info.type = resource != nullptr ? resource->getDTI().getID() : entry.type;
        info.quality = static_cast<u32>(stored_quality);
        info.offset = entry.offset;
        Bytes data;
        Bytes raw;
        const bool saved = writes_itself(resource);
        // Its stored bytes with nothing saved to hold them against: counted, whatever
        // the reason (no save of its own, not loaded, a save that gives other bytes).
        bool raw_fill = !saved;
        if (saved) {
            SinkStream sink(raw);
            DdonEntrySave derived =
                ddon_entry_save != nullptr ? ddon_entry_save(*resource) : nullptr;
            ok = (derived != nullptr ? derived(*resource, sink)
                                     : (resource->*member(SaveOf{}))(sink)) &&
                 !sink.strayed();
        }
        const char* name = resource != nullptr ? resource->getDTI().getName() : "(none)";
        bool keep = !saved;
        if (saved) {
            keep = ok && saves_back(entry, encrypted ? &cipher : nullptr, *resource, raw);
            if (!keep && ddon_entry_translated(name)) {
                // What it saved is no image of the PC client's bytes: a raw
                // fill.
                raw_fill = keep = ok = true;
            }
        }
        if (keep) {
            if (entry.kept.size != entry.datasize) {
                ok = false;
                break;
            }
            if (raw_fill) {
                ddon_note_kept_entry(name, entry.kept.size);
            }
            info.datasize = entry.datasize;
            info.orgsize = entry.orgsize;
            image.put(entry.offset, entry.kept.data, entry.kept.size);
        } else {
            unsigned long bound = compressBound(raw.size);
            data.resize((bound + 7) & ~7ul);
            unsigned long packed = bound;
            ok = ok && compress2(data.data, &packed, raw.data, raw.size, -1) == 0;
            data.resize((packed + 7) & ~7ul);
            // `bound`, and so `packed` (compress2 writes at least zlib's header), is not 0, so
            // `data` holds bytes.
            // NOLINTNEXTLINE(clang-analyzer-core.NullPointerArithm): so, never null
            __builtin_memset(data.data + packed, 0, data.size - packed);
            info.datasize = static_cast<u32>(data.size);
            info.orgsize = static_cast<u32>(raw.size);
            ok = ok && info.orgsize == raw.size;
            if (ok && encrypted) {
                cipher.encryptBF(data.data, data.data, static_cast<u32>(data.size));
            }
            image.put(entry.offset, data.data, data.size);
            data.release();
        }
        raw.release();
        image.put(sizeof header + i * sizeof info, &info, sizeof info);
        ++i;
    }
    if (ok && encrypted) {
        cipher.encryptBF(image.data + sizeof header, image.data + sizeof header,
                         static_cast<u32>(table - sizeof header));
    }
    ok = ok && out.write(image.data, static_cast<u32>(image.size)) == image.size;
    image.release();
    return ok;
}

namespace {

// The classes of the PC client's archives that the PS4 build does not register,
// so rArchive::load's lookup fails (0x11c1b35-0x11c1b40) and the archive with
// it. The entry's id is the name's CRC; the name is the PC client's (its
// executable holds both strings), and no PS4 build has either class:
// - rSoundSourceMSADPCM (0x724df879): RIFF WAVE, format tag 2, MS-ADPCM;
//   90,483 entries in 1,876 of the PC client's ARCC archives;
// - rLinkageEnemy (0x53dec7d3): obj/em/em<N>/le, three entries in three
//   archives; this ELF's line table names rLinkageEnemy.cpp and nothing else
//   of it.
// A host class, never the game's (the PC parents are not in DWARF; cResource
// here): its load keeps the entry's bytes as the archive's stream delivers
// them, its save writes them back unchanged, and the report counts its loads
// as "kept by a host class", apart from the game's. Exit: a PS4 build whose
// ELF has the class.
class HostKeptBytes : public cResource {
public:
    class Dti final : public MtDTI {
    public:
        explicit Dti(MT_CTSTR name)
            : MtDTI(name, &cResource::DTI, sizeof(HostKeptBytes), 0u, 0u, 0u) {}
        MtObject* newInstance() const override { return new (16u) HostKeptBytes(*this); }
    };
    explicit HostKeptBytes(const Dti& dti) : mDti(dti) {}
    static void* operator new(size_t size, u32 align) { return ddon_host_alloc(size, align); }
    static void operator delete(void* memory) { ddon_host_free(memory); }
    ~HostKeptBytes() override { mBytes.release(); }
    const MtDTI& getDTI() const override { return mDti; }
    bool load(MtStream& in) override {
        const u32 size = in.getLength();
        mBytes.resize(size);
        u32 got = 0;
        while (got < size) {
            u32 n = in.read(mBytes.data + got, size - got);
            if (n == 0) {
                break;
            }
            got += n;
        }
        return size != 0 && got == size;
    }
    bool save(MtStream& out) override {
        return out.write(mBytes.data, static_cast<u32>(mBytes.size)) == mBytes.size;
    }
    // rSoundSource's first two virtuals, at its slots 16 and 17: a sound
    // bank's loadEnd (0xe45d10) asks each source it requested to prepare, and
    // these bytes are in memory from load on. New virtuals for their slots,
    // so the class is not `final` (-Wunnecessary-virtual-specifier).
    virtual void initIdentifier(u32*) const {
        ddon_trap("rSoundSourceMSADPCM (host): initIdentifier, which no load calls");
    }
    virtual bool prepareToBuffer() { return true; }

private:
    const Dti& mDti;
    Bytes mBytes;
};

struct HostClass {
    u32 id;
    const char* name;
};

const HostClass HOST_CLASSES[] = {
    {0x724df879u, "rSoundSourceMSADPCM"},
    {0x53dec7d3u, "rLinkageEnemy"},
};

// Built in `ddon_engine_init`, after every static initializer, so their
// parent's descriptor is already in the registry.
alignas(
    HostKeptBytes::Dti) unsigned char host_class_dtis[sizeof HOST_CLASSES / sizeof *HOST_CLASSES]
                                                     [sizeof(HostKeptBytes::Dti)];

void host_classes_register() {
    unsigned long i = 0;
    for (const HostClass& host : HOST_CLASSES) {
        if (MtDTI::from(host.id) == nullptr) {
            ::new (static_cast<void*>(host_class_dtis[i])) HostKeptBytes::Dti(host.name);
        }
        ++i;
    }
}

}  // namespace

bool ddon_engine::is_host_class(const MtDTI& dti) {
    for (const auto& slot : host_class_dtis) {
        if (static_cast<const void*>(&dti) == static_cast<const void*>(slot)) {
            return true;
        }
    }
    return false;
}

#endif

void ddon_engine::start_archives() {
#if __has_include("rArchive.h")
    ddon_archive_cipher_key = &host_cipher_key;
    host_classes_register();
#endif
}
