---
status: reconstructed
---

# rArchive

[MT](../../glossary.md#mt) Framework's archive: a table of entries, each a path, a class (DTI id), a packed and an unpacked size and an offset, followed by the entries' data, each compressed with zlib. The [PC client](../../glossary.md#pc-client)'s archives are ciphered with Blowfish. Nearly every other resource reaches the game through an archive: its files hold 292 classes, archives among them. The full byte layout is in [Archive](../../formats/archive.md).

## At a glance

| | |
| --- | --- |
| Extension | `.arc` |
| Version | `DATA_VERSION` 7 (`u16` at 0x4, after the magic `ARCC`, `ARC\0` or `ARCS`) |
| [DTI](../../glossary.md#dti) id | `0x73850d05` |
| [Base chain](../../glossary.md#base-chain) | `rArchive : cResource : MtObject` |
| Category | [Archive and container](index.md) |
| Header | [`recompilation/src/XFramework/rArchive.h`](/recompilation/src/XFramework/rArchive.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 18,918 loose files (16,923 `ARCC`, 1,995 `ARCS`); 1,995 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 18,918 of 18,918 files |
| Save | derived 18,918 of 18,918 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rArchive::load` (0x11c1370, an [approximate body](../../glossary.md#approximate-body) that the [harness](../../glossary.md#harness) verifies; `shared/rArchive.cpp:67-286`):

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

`nativePC/rom/Human.arc` (14,276,208 bytes): 365 records in the extractor's `Resource` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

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

## Data model

An archive is how the game packs resources: a header, a table of entries (path, class, packed and unpacked size, quality, offset), and the entries' data, each a zlib stream. 16,923 of the 18,918 archives are `ARCC`, the table and data Blowfish-ciphered, read through `CipherStream`; the other 1,995 are `ARCS`, lists of resource ids. Loading an archive creates each entry's resource by its class and path and feeds it the inflated bytes, so one archive brings a whole set (a [stage](../../glossary.md#stage), an enemy, a piece of equipment) at once. [Archives](../../../explanation/resources/archives.md) explains how the archive lists find them.

<!-- data-model:generated begin -->
The classes `rArchive` holds its data in: 6 types with 32 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rArchive.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rArchive::CipherStream` | The Blowfish-decrypting stream over an `ARCC` file (16,923 of the 18,918 archives); the load reads the entry table and every entry through it. *(read: `load`)* | `MtStream` | 2 |
| `rArchive::DecompressStream` | The zlib stream that inflates one entry into the bytes its resource's `load` reads. *(read: `load`, `DecompressStream::read`)* | `MtStream` | 13 |
| `rArchive::DecompressStream::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |
| `rArchive::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rArchive`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mStreamUseHdr` | `rArchive::ARCHIVE_HDR` | 8 | The archive's header as read: magic, version, entry count. *(read: `load`)* |
| 0x78 | `mpResource` | `cResource* *` |  | The resources the archive created, one per entry, in table order. *(read: `load`)* |
| 0x80 | `mResourceNum` | `u32` |  | The number of entries, the header's `resource_num`: 1 to 1,452 per file, median 3, 335,242 over the 18,918 archives. |
| 0x84 | `mTotalSize` | `u32` |  | The sum of the entries' unpacked sizes (`orgsize`). *(read: `load`)* |
| 0x88 | `mCurrentSize` | `u32` |  | The unpacked bytes of the entries created so far: the load's progress against `mTotalSize`. *(read: `load`)* |
| 0x8c | `mElapsedTime` | `f32` |  | The time the load has taken. *(inferred: the name)* |
| 0x90 | `mbCrypted` | `u32` |  | Nonzero for an `ARCC` (ciphered) archive. *(read: `load`)* |

### Nested types

#### `rArchive::ARCHIVE_HDR`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `magic` | `u32` |  | `ARC\0` (plain, none in this client), `ARCC` (ciphered, 16,923 files) or `ARCS` (a list of resource ids, 1,995 files). *(read: `load`)* |
| 0x4 | `version` | `u16` |  | 7 in all 18,918 files. *(read: `load`)* |
| 0x6 | `resource_num` | `u16` |  | The number of entries that follow. *(read: `load`)* |

#### `rArchive::CipherStream`

A class of 7544 bytes (0x1d78); bases `MtStream`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCi` | `MtCipher` | 7528 | The Blowfish state, keyed through `rArchive::mpGetCipherKey`. *(read: `CipherStream::read`)* |
| 0x1d70 | `mpSt` | `MtStream*` |  | The archive's own stream, read in 8-byte blocks. *(read: `CipherStream::read`)* |

#### `rArchive::DecompressStream`

A class of 200 bytes (0xc8); bases `MtStream`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpIn` | `MtStream*` |  | The stream the packed data comes from (the cipher stream for `ARCC`). *(read: `DecompressStream::read`)* |
| 0x10 | `mpArc` | `rArchive*` |  | The archive the entry belongs to. *(inferred: the name)* |
| 0x18 | `mCurOut` | `u32` |  | The unpacked bytes handed out so far. *(inferred: the name)* |
| 0x1c | `mCurIn` | `u32` |  | The packed bytes taken so far. *(inferred: the name)* |
| 0x20 | `mCurRead` | `u32` |  | The bytes read from `mpIn` so far. *(inferred: the name)* |
| 0x24 | `mDataSize` | `u32` |  | The entry's packed size, `RESOURCE_INFO::datasize`. *(read: `load`)* |
| 0x28 | `mOrgSize` | `u32` |  | The entry's unpacked size, the 29 bits of `orgsize`; inflation stops there. *(read: `DecompressStream::read`)* |
| 0x30 | `mpInBuf` | `void* [2]` |  | The two input buffers of 128 KiB. *(read: `DecompressStream::read`)* |
| 0x40 | `mInBufsize` | `u32[2]` |  | The bytes in each input buffer. *(read: `DecompressStream::read`)* |
| 0x48 | `mMaxLength` | `u32` |  | The packed bytes the entry may take from `mpIn`; a buffer fill past it is cut. *(read: `DecompressStream::read`)* |
| 0x4c | `mWbFlag` | `u32` |  | Which of the two input buffers is current, flipped as each is used up. *(read: `DecompressStream::read`)* |
| 0x50 | `mInOffset` | `u32` |  | The read position inside the current input buffer, where the next `z.next_in` starts. *(read: `DecompressStream::read`)* |
| 0x58 | `mZStream` | `z_stream` | 112 | zlib's stream state for the entry. *(read: `DecompressStream::read`)* |

#### `rArchive::DecompressStream::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rArchive::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `z_stream_s` | 14 | 112 | [`z_stream_s`](../../data-classes/archive-and-container/z_stream_s.md) |

### Enums

#### `rArchive::QUALITY`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `QUALITY_LOWEST` | 0 | The 3-bit `quality` of an entry, 0. |
| `QUALITY_LOW` | 1 | 1. |
| `QUALITY_DEFAULT` | 2 | 2: the value of the entries ddon-extractor shows in `Human.arc`. |
| `QUALITY_HIGH` | 3 | 3. |
| `QUALITY_HIGHEST` | 4 | 4. |

### Other resources it names

- `rArchive`

### Readers

- `cAISvOpenField::getWayPointArc` (`recompilation/src/XFramework/cAISvOpenField.cpp`)
- `cArcLoaderBase::getArcPtr` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cArcLoaderBase::setArcPtr` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cArcLoaderBase::setArcPtrIndex` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cArcLoaderBase::updateLoadFilish` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cArcLoaderBase::updateLoadFilishRes` (`recompilation/src/DD_ONLINE/prog/cArcLoader.cpp`)
- `cArea::load` (`recompilation/src/XFramework/cArea.cpp`)
- `sArchiveManager::initPack` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::moveArcLoaderLoadFinish` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::moveArcLoaderLoadReq` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sArchiveManager::sArchiveManager` (`recompilation/src/DD_ONLINE/prog/sArchiveManager.cpp`)
- `sControlManager::applyHumanEnemyInfo` (`recompilation/src/DD_ONLINE/prog/sControlManager.cpp`)
- `sGame::keepArc` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::keepArcGUI` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::keepArcOm` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::releaseKeepArc` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sResource::DecompressStream::DecompressStream` (`recompilation/src/XFramework/sResource.cpp`)
- `sResource::DecompressStream::read` (`recompilation/src/XFramework/sResource.cpp`)
- `sResource::DecompressStream::~DecompressStream` (`recompilation/src/XFramework/sResource.cpp`)
- `sResource::executeDecode` (`recompilation/src/XFramework/sResource.cpp`)
- `sShader2::loadShaderPackage` (`recompilation/src/XFramework/sShader2.cpp`)
- `uDDOModel::setArcPtr` (`recompilation/src/DD_ONLINE/prog/uDDOModel.cpp`)
- `uGUIPPShop::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUIPPShop.cpp`)
- `uGUIShop::loadResource` (`recompilation/src/DD_ONLINE/prog/uGUIShop.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 335,242 records in 18,918 files. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 18,918 | 335,242 | 1 | 3 | 1,452 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/pw_talk/*.arc` | 2,258 | 4,516 |
| `nativePC/rom/ui/#_common/Item/*.arc` | 1,794 | 1,794 |
| `nativePC/rom/om/*.arc` | 1,711 | 21,998 |
| `nativePC/rom/stage/st#/lot/*.arc` | 1,711 | 12,379 |
| `nativePC/rom/quest/*.arc` | 1,380 | 7,135 |
| `nativePC/rom/armor/*.arc` | 1,037 | 11,529 |
| `nativePC/rom/event/st#/st#ev#/rom/edit/*.arc` | 830 | 1,893 |
| `nativePC/rom/stage/st#/*.arc` | 761 | 65,589 |
| `nativePC/rom/ui/#_map/map/pd#/*.arc` | 622 | 622 |
| `nativePC/rom/npc/*.arc` | 580 | 3,529 |

And 66 patterns more.

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `DataSize` |  | 319,556 | over 10,000 | `16` | `5072536` | `24` (4,759), `240` (4,541), `80` (3,510) |
| `Offset` |  | 319,556 | over 10,000 | `32768` | `212978800` | `32768` (16,416), `33288` (326), `32848` (269) |
| `OriginalSize` |  | 319,556 | over 10,000 | `8` | `8720636` | `699112` (9,940), `1398168` (9,313), `699128` (7,132) |
| `Path` |  | 319,556 | over 10,000 |  |  | `"obj\textures\obj_b_BM"` (1,933), `"scr\sky\DDCube0_CM"` (1,723), `"sound\se\mt\mt_deepwater\wave\mt_deepwat…"` (1,460) |
| `PathCRC` |  | 335,242 | over 10,000 | `172708` | `4294887093` | `2044962733` (2,539), `3789389987` (2,239), `3535067786` (1,310) |
| `Quality` |  | 319,556 | 1 | `2` | `2` | `2` (319,556) |
| `QualityName` |  | 319,556 | 1 |  |  | `"QUALITY_DEFAULT"` (319,556) |
| `ResourceId` |  | 319,556 | over 10,000 | `58923666106029961` | `9211996073981309830` | `2602902375587096493` (1,933), `8649420442594803875` (1,723), `2602902377681632675` (1,269) |
| `Type` |  | 335,242 | 292 | `13719235` | `2144834975` | `1917712505` (91,209), `606035435` (89,115), `1834674260` (18,138) |
| `TypeExtension` |  | 319,556 | 292 |  |  | `".xsew"` (90,483), `".tex"` (81,927), `".efl"` (17,181) |
| `TypeName` |  | 335,242 | 292 |  |  | `"rSoundSourceMSADPCM"` (91,209), `"rTexture"` (89,115), `"rEffectList"` (18,138) |
| `ResourceID` |  | 15,686 | 3,093 | `303919248258726977` | `9145817616961450977` | `2602902375587096493` (606), `8649420442594803875` (516), `2602902374625578676` (447) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `ResourceInfo` | 319,556 |
| `ResourceInfoS` | 15,686 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/Human.arc`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| holds | every class of the [census](../../glossary.md#census) | the entries of its files: 292 classes, such as [rTexture](../texture-and-material/rTexture.md), [rMaterial](../texture-and-material/rMaterial.md), [rModel](../model-and-mesh/rModel.md), [rLayout](../stage-and-map/rLayout.md), [rCollision](../collision-and-physics/rCollision.md) |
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

The client's text dump keeps beside each archive's folder a manifest of the archive: its kind, version and entries, each with its path, type id and quality. The manifest of `base.arc`: [`client/02030004-v2/base.arc.json`](/client/02030004-v2/base.arc.json).
