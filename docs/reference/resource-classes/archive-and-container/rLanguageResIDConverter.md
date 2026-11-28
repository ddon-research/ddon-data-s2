---
status: reconstructed
---

# rLanguageResIDConverter

A lookup from a resource to its language-specific version: a 256-bucket hash table of entries, each a DTI id, the hash of the base path and the hash of the language's path *(inferred from the members `dtiId`, `hashBase`, `hashLng` of `stResList` and the buckets `topOfs[256]`, `nodeNum[256]`)*. One file, for Japanese: `lng_jpn/lng/lng_jpn.lrc`.

## At a glance

| | |
| --- | --- |
| Extension | `.lrc` |
| Version | `DATA_VERSION` 1 (`u32` at 0x0) |
| DTI id | `0x7fd7959f` |
| Base chain | `rLanguageResIDConverter : cResource : MtObject` |
| Category | [Archive and container](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLanguageResIDConverter.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent |
| Load | 1 of 1 file |
| Save | 1 of 1 round-trips through a derived save |
| Status | whole |

## Inner workings

`rLanguageResIDConverter::load` (0x643210, rendered) frees any old table, allocates one buffer of the file's length into `mpHeader`, and, when the file is longer than 1,031 bytes, reads:

1. The 1,032-byte header: `version` (1), `num`, `topOfs[256]` and `nodeNum[256]` (`u16`): per bucket, its first entry and its entry count.
2. When the version is 1, the rest of the file into `dat[]`: `num` records of `dtiId`, `hashBase` and `hashLng` (`u32` each). Otherwise it frees the buffer.

The game cannot write the file; the derived save is written by hand.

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
