---
status: reconstructed
---

# rLanguageResIDConverter

A lookup from a resource to its language-specific version: a 256-bucket hash table of entries, each a DTI id, the hash of the base path and the hash of the language's path *([inferred](../../glossary.md#inferred) from the members `dtiId`, `hashBase`, `hashLng` of `stResList` and the buckets `topOfs[256]`, `nodeNum[256]`)*. One file, for Japanese: `lng_jpn/lng/lng_jpn.lrc`.

## At a glance

| | |
| --- | --- |
| Extension | `.lrc` |
| Version | `DATA_VERSION` 1 (`u32` at 0x0) |
| [DTI](../../glossary.md#dti) id | `0x7fd7959f` |
| [Base chain](../../glossary.md#base-chain) | `rLanguageResIDConverter : cResource : MtObject` |
| Category | [Archive and container](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rLanguageResIDConverter.h`](/recompilation/src/DD_ONLINE/prog/rLanguageResIDConverter.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | derived 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rLanguageResIDConverter::load` (0x643210, rendered) frees any old table, allocates one buffer of the file's length into `mpHeader`, and, when the file is longer than 1,031 bytes, reads:

1. The 1,032-byte header: `version` (1), `num`, `topOfs[256]` and `nodeNum[256]` (`u16`): per bucket, its first entry and its entry count.
2. When the version is 1, the rest of the file into `dat[]`: `num` records of `dtiId`, `hashBase` and `hashLng` (`u32` each). Otherwise it frees the buffer.

The game cannot write the file; the derived save is written by hand.

## Data model

A table that pairs a resource's base-language path hash with its localised twin, bucketed by 256 for lookup. What the names show is a language switch; the one file and its load are the evidence, and no use of the table is examined.

<!-- data-model:generated begin -->
The classes `rLanguageResIDConverter` holds its data in: 3 types with 8 fields; of the types, its own code names 1 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rLanguageResIDConverter.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rLanguageResIDConverter::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rLanguageResIDConverter`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpHeader` | `rLanguageResIDConverter::stHeader*` |  | The whole file as one block. *(read: `load`)* |

### Nested types

#### `rLanguageResIDConverter::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rLanguageResIDConverter::stHeader`

A struct of 1044 bytes (0x414); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `version` | `u32` |  | 1; another version makes the load free the table. *(read: `load`)* |
| 0x4 | `num` | `u32` |  | The number of records in `dat`. *(read: `load`)* |
| 0x8 | `topOfs` | `u16[256]` |  | Per bucket of 256, the index of its first record. *(read: `load`)* |
| 0x208 | `nodeNum` | `u16[256]` |  | Per bucket, its record count. *(read: `load`)* |
| 0x408 | `dat` | `rLanguageResIDConverter::stResList[1]` | 12 | The `num` records, bucket by bucket. *(read: `load`)* |

#### `rLanguageResIDConverter::stResList`

A struct of 12 bytes (0xc); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `dtiId` | `u32` |  | The resource's class, by DTI id. *(inferred: the name)* |
| 0x4 | `hashBase` | `u32` |  | The hash of the resource's path in the base language. *(inferred: the names `hashBase` and `hashLng` and the class's name)* |
| 0x8 | `hashLng` | `u32` |  | The hash of the path of its localised twin. *(inferred: as `hashBase`)* |

### Readers

- the reconstruction's [derived save](../../glossary.md#derived-save) of `rLanguageResIDConverter`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1 file of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| names | 212 classes | DTI ids in its one file, such as [rCollision](../collision-and-physics/rCollision.md) 1,283, [rDDOModelMontage](../model-and-mesh/rDDOModelMontage.md) 875, [rBitTable](../game-data-tables/rBitTable.md) 852, [rAttackParam](../game-data-tables/rAttackParam.md) 840, [rAIFSM](../ai-and-fsm/rAIFSM.md) 830 and [rArchiveListArray](rArchiveListArray.md) 128 |
| held by | [rArchive](rArchive.md) | `lng_jpn.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/lng_jpn/lng/lng_jpn.lrc` | 405,636 | `lng_jpn/lng` |
| `lng_jpn.arc:lng\lng_jpn` | 183,672 packed, 405,636 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/lng_jpn/lng/lng_jpn.lrc.json`](/client/02030004-v2/lng_jpn/lng/lng_jpn.lrc.json).
