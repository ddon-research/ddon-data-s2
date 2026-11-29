# Archive (`.arc`)

The layout `rArchive::load` reads ([`XFramework/rArchive.h`](/recompilation/src/XFramework/rArchive.h), `rArchive.cpp`). All values are little-endian. What archives are for: [Wrapper formats](../../explanation/resources/wrappers.md#archives).

!!! warning "Partial"
    The struct layouts are [DWARF](../glossary.md#dwarf) facts. The reading order is from `rArchive::load` in the reconstruction, a [harness-verified](../glossary.md#harness-verified) body (it loads 18,918 of 18,918 PC archives) without a proof against the ELF's code. The cipher and the compression are named from the functions that run them (`MtCipher::decryptBF`, `rArchive::CipherStream::read`, `rArchive::DecompressStream::read`) and checked on the [PC client](../glossary.md#pc-client)'s files with standard implementations; the key comes from the host through `mpGetCipherKey`.

## The layout at a glance

The picture shows where each part of an archive sits: an [ARCC](../glossary.md#arcc) file as a whole (not to scale), one entry record drawn to offset, the word that packs two sizes into bit fields, and the ARCS form. The tables below give each field.

![An ARCC file: the 8-byte header, then resource_num entry records of 0x50 bytes, then the entries' data, with a bracket over the records and the data marking what the cipher covers; one record drawn to offset: path 0x00 to 0x40, type at 0x40, datasize at 0x44, the packed word at 0x48 and offset at 0x4C, whose arrow points to an entry's data; the word at 0x48 as bits, orgsize in bits 0 to 28 and quality in 29 to 31; and an ARCS file, the header followed by n u64 resource ids.](../../diagrams/formats-archive-layout.svg)

## Header

`rArchive::ARCHIVE_HDR`, 8 bytes:

| Offset | Type | Field | Value |
| --- | --- | --- | --- |
| 0x0 | `u32` | `magic` | one of the three below |
| 0x4 | `u16` | `version` | must equal `rArchive::DATA_VERSION`, 7 |
| 0x6 | `u16` | `resource_num` | the number of entries or ids |

| `magic` | Bytes | Kind | What follows the header |
| --- | --- | --- | --- |
| 0x00435241 | `ARC\0` | plain archive | `resource_num` entry records, then the entries' data |
| 0x43435241 | `ARCC` | encrypted archive | the same, with the records and the data encrypted |
| 0x53435241 | `ARCS` | id list | `resource_num` resource ids |

Any other magic or version fails the load.

## Entry record

`rArchive::RESOURCE_INFO`, 0x50 bytes, one per entry, right after the header:

| Offset | Type | Field | Meaning |
| --- | --- | --- | --- |
| 0x00 | `char[64]` | `path` | the entry's resource path, without [extension](../glossary.md#extension) |
| 0x40 | `u32` | `type` | the entry class's [DTI](../glossary.md#dti) id (`MtDTI::from(type)`) |
| 0x44 | `u32` | `datasize` | the stored (compressed) size |
| 0x48 | bits 0-28 | `orgsize` | the size after decompression |
| 0x48 | bits 29-31 | `quality` | a quality added to the archive's own |
| 0x4C | `u32` | `offset` | where the stored data starts, from the start of the file |

An entry whose type id has no class fails an in-line load and is skipped by a decode-thread load.

## Data

Each entry's stored bytes are a zlib stream that inflates to `orgsize` bytes: a complete resource file of the entry's type.

## The algorithms

An ARCC archive is read through two stream wrappers, the cipher first: `rArchive::load` wraps the file in a `CipherStream` for the entry records, and wraps each entry's bytes in a `CipherStream` and then a `DecompressStream`. A reader therefore decrypts, then inflates.

| Step | Algorithm | Standard | What the client does differently | Evidence |
| --- | --- | --- | --- | --- |
| Encryption (ARCC only) | Blowfish, ECB mode: each 8-byte block on its own, no chaining and no IV | B. Schneier, *Description of a New Variable-Length Key, 64-Bit Block Cipher (Blowfish)*, Fast Software Encryption 1993; ECB as in NIST SP 800-38A §6.1 | Each block's two 32-bit halves are read as **little-endian** words, where the standard's block is big-endian: a standard library needs the bytes of each word swapped before and after. It covers the entry records **and** every entry's data. A tail under 8 bytes is decrypted from a whole block and cut. | `MtCipher::decryptBF` (0xd7c100, `MtCipher.cpp:842`), `rArchive::CipherStream::read` (0x11c0bc0, `rArchive.cpp:752`); a standard ECB Blowfish with the word swap decrypts all 16,923 entry tables of the PC client |
| Compression | zlib: a 2-byte zlib header, deflate blocks, an Adler-32 trailer | RFC 1950 §2.2 (the zlib format), RFC 1951 §3.2 (deflate) | Nothing known. `inflate(&z, Z_NO_FLUSH)` runs over 128 KiB input buffers (`MAX_INBUF = 131072`) until `orgsize` bytes are out; zlib is version 1.2.8 ([`ZLIB/1.2.8/`](/recompilation/src/ZLIB/1.2.8/)). | `rArchive::DecompressStream::read` (0x11c07a0, `rArchive.cpp:630`), its `z_stream` at 0x58; entries of every type id inflate with zlib's default window |

`CIPHER_KEY` is a `u8 key[56]`, Blowfish's longest key (448 bits). The archive asks for it through the static callback `mpGetCipherKey`; with no callback, or one that returns false, the load is cancelled. The [ELF](../glossary.md#elf) holds no key. The PC client's key is public; the reconstruction's host supplies it from the reconstructor's [harness](../glossary.md#harness) (`crates/reconstructor-harness/cpp/fixtures.cpp`), and this page does not repeat it.

## ARCS

An ARCS file is the header and then `resource_num` `u64` resource ids: 8 + 8n bytes. Each id is looked up with `sResource::create(u64 id)`, so it names a resource already loaded, for example from an ARCC archive, and the archive keeps a pointer to it; a resource the path filter refuses is released. The PC client has 1,995 ARCS files with 15,686 ids in all (resource [census](../glossary.md#census)).

## On the PC client's disk

18,918 `.arc` files: 16,923 ARCC (all version 7, 319,556 entries) and 1,995 ARCS. No plain `ARC\0` archive was found.
