# Archive (`.arc`)

The layout `rArchive::load` reads (`XFramework/rArchive.h`, `rArchive.cpp`). All values are little-endian. What archives are for: [Wrapper formats](../../explanation/resources/wrappers.md#archives).

!!! warning "Partial"
    The struct layouts are DWARF facts. The reading order is from `rArchive::load` in the reconstruction bundle of 2026-11-28, a harness-verified body (it loads 18,918 of 18,918 PC archives) without a proof against the ELF's code. The cipher's internals are not described here: `MtCipher`'s members have the shape of Blowfish *(inferred)*, and the key comes from the host through `mpGetCipherKey`.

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
| 0x00 | `char[64]` | `path` | the entry's resource path, without extension |
| 0x40 | `u32` | `type` | the entry class's DTI id (`MtDTI::from(type)`) |
| 0x44 | `u32` | `datasize` | the stored (compressed) size |
| 0x48 | bits 0-28 | `orgsize` | the size after decompression |
| 0x48 | bits 29-31 | `quality` | a quality added to the archive's own |
| 0x4C | `u32` | `offset` | where the stored data starts, from the start of the file |

An entry whose type id has no class fails an in-line load and is skipped by a decode-thread load.

## Data

Each entry's stored bytes are a zlib stream (`DecompressStream`, zlib 1.2.8) that inflates to `orgsize` bytes: a complete resource file of the entry's type.

## Encryption (ARCC)

In an ARCC archive, the records and the data are read through `rArchive::CipherStream`, an `MtCipher` keyed with a 56-byte `rArchive::CIPHER_KEY`. The archive asks for the key through the static callback `mpGetCipherKey`; with no callback, or one that returns false, the load is cancelled. The PC client's key is public; the reconstruction's host supplies it, and this page does not repeat it.

## ARCS

An ARCS file is the header and then `resource_num` `u64` resource ids: 8 + 8n bytes. Each id is looked up with `sResource::create(u64 id)`, so it names a resource already loaded, for example from an ARCC archive, and the archive keeps a pointer to it; a resource the path filter refuses is released. The PC client has 1,995 ARCS files with 15,686 ids in all (resource census, 2026-11-28).

## On the PC client's disk

18,918 `.arc` files: 16,923 ARCC (all version 7, 319,556 entries) and 1,995 ARCS. No plain `ARC\0` archive was found.
