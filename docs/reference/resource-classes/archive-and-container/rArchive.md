---
status: reconstructed
---

# rArchive

MT Framework's archive: a table of entries, each a path, a class (DTI id), a packed and an unpacked size and an offset, followed by the entries' data, each compressed with zlib. The PC client's archives are ciphered with Blowfish. Nearly every other resource reaches the game through an archive: its files hold 292 classes, archives among them. The full byte layout is in [Archive](../../formats/archive.md).

## At a glance

| | |
| --- | --- |
| Extension | `.arc` |
| Version | `DATA_VERSION` 7 (`u16` at 0x4, after the magic `ARCC`, `ARC\0` or `ARCS`) |
| DTI id | `0x73850d05` |
| Base chain | `rArchive : cResource : MtObject` |
| Category | [Archive and container](index.md) |
| Header | `recompilation/src/XFramework/rArchive.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 18,918 loose files (16,923 `ARCC`, 1,995 `ARCS`); 1,995 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 18,918 of 18,918 files |
| Save | 18,918 of 18,918 round-trip through a derived save |
| Status | whole |

## Inner workings

`rArchive::load` (0x11c1370, an approximate body that the harness verifies; `shared/rArchive.cpp:67-286`):

1. The 8-byte `ARCHIVE_HDR`: `u32` magic, `u16` version (7), `u16` `resource_num`. The load accepts three magics: 0x00435241 (`ARC\0`, plain), 0x43435241 (`ARCC`, ciphered) and 0x53435241 (`ARCS`, a list of resource ids).
2. `resource_num` `RESOURCE_INFO` records of 0x50 bytes: `char path[64]`, `u32 type` (the DTI id), `u32 datasize` (packed), a `u32` of `orgsize` (29 bits, unpacked) and `quality` (3 bits), and `u32 offset`. An `ARCS` file holds `u64` resource ids instead.
3. For an `ARCC` file, a `CipherStream` wraps the stream, both for the table and for every entry's data.
4. Per entry, a `DecompressStream` inflates the data, and the load creates the entry's resource by its DTI (`shared/rArchive.cpp:237`).

The game cannot write archives; the derived save is written by hand.

## Algorithms

| Algorithm | Kind | Where |
| --- | --- | --- |
| The container: the header, the 0x50-byte entry records, the data | MT Framework's own | `rArchive::load` 0x11c1370 |
| The cipher of `ARCC` files: Blowfish (Schneier, 1993) in ECB mode on 8-byte blocks, no chaining and no IV. Both halves of a block are read as little-endian `u32`, where the specification's block is big-endian, so a standard library needs a 4-byte swap on each side. A tail under 8 bytes is decrypted from a whole block and cut. The key is at most 56 bytes (`CIPHER_KEY u8 key[56]`, Blowfish's 448-bit maximum). | standard, with MT's word order | `MtCipher::decryptBF` 0xd7c100 (`MtCipher.cpp:842`); `rArchive::CipherStream::read` 0x11c0bc0 (`rArchive.cpp:752`); `rArchive::load` 0x11c1370 |
| The entries' compression: a zlib stream (RFC 1950 header and DEFLATE) per entry, inflated with `inflate(&z, Z_NO_FLUSH)` in 128 KiB input buffers until `orgsize` bytes | standard | `rArchive::DecompressStream::read` 0x11c07a0 (`rArchive.cpp:630`) |

The key is not in the PS4 executable: the game asks for it through the static callback `rArchive::mpGetCipherKey`. The harness's host supplies the PC client's public key through that callback; this page does not print it.

## Sample values

`nativePC/rom/Human.arc` (14,276,208 bytes): 365 records in the extractor's `Resource` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `DataSize` | 128 | 56 | 296 | 432 | 3832 |
| `Offset` | 32768 | 32896 | 32952 | 33248 | 33680 |
| `OriginalSize` | 3336 | 3336 | 536 | 2228 | 40453 |
| `Path` | "obj\pl\pl000000\motion\m0000\m0000_co\m…" | "obj\pl\pl000000\motion\m0000\m0000_pw\m…" | "obj\pl\pl000000\param\etc\pl" | "obj\pl\pl000000\param\ocdparam\status_c…" | "sound\se\hm\hm" |
| `PathCRC` | 882642491 | 1165145129 | 2308349616 | 103266112 | 2021279502 |
| `Quality` | 2 | 2 | 2 | 2 | 2 |
| `QualityName` | "QUALITY_DEFAULT" | "QUALITY_DEFAULT" | "QUALITY_DEFAULT" | "QUALITY_DEFAULT" | "QUALITY_DEFAULT" |
| `ResourceId` | 9194646269964586555 | 9194646270247089193 | 5629768105121455792 | 9196320645005686592 | 5522090616138909454 |

The first 8 of 11 members.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| holds | every class of the census | the entries of its files: 292 classes, such as [rTexture](../texture-and-material/rTexture.md), [rMaterial](../texture-and-material/rMaterial.md), [rModel](../model-and-mesh/rModel.md), [rLayout](../stage-and-map/rLayout.md), [rCollision](../collision-and-physics/rCollision.md) |
| holds | [rArchive](rArchive.md) | 1,995 entries are archives themselves |
| holds | [rArchiveListArray](rArchiveListArray.md) | 256 entries |
| named by | [rArchiveListArray](rArchiveListArray.md) | 1,527 paths and 159 DTI ids in 12 of 24 sampled files |
| loads | any [cResource](../game-data-other/cResource.md) | created by the entry's DTI in `rArchive::load` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human.arc` | 14,276,208 | `nativePC/rom` |
| `nativePC/rom/stage/st0509/lot/st0509_02m00n.arc` | 38,040 | `stage/st0509/lot` |
| `character_edit.arc:rom\edit\bd110009_mod` | 56 packed, 48 unpacked | `nativePC/rom` |
