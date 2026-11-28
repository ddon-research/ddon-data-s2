---
status: reconstructed
---

# rBitTable

Small per-enemy bit sets keyed by a command type (`collisionBit`, `scaleBit`, `montageBit` under each enemy's `params` folder): which collisions, scales or montage parts a command switches *(inferred from the file names and the two-field record)*.

## At a glance

| | |
| --- | --- |
| Extension | `.btb` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cBitTable::DATA_VERSION`) |
| DTI id | `0x534cd42c` |
| Base chain | `rBitTable : rTbl2<cBitTable> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rBitTable.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1,237 loose files; 1,237 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1,237 of 1,237 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 1,237 of 1,237 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cBitTable>::load` (0x1a76e70), the default `loadCore` (0x1a76f80), then `rBitTable::loadData` (0x6485a0) per record:

| Field | Type | Offset in `cBitTable` |
| --- | --- | --- |
| `mBitData` | `BitData`, read whole by `nDDOIO::readData` | 0x8 |
| `mCommandType` | `u32` | 0x10 |

An empty table is 8 bytes (version and a zero count: `scaleBit.btb`). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/collisionBit.btb` (68 bytes): 5 records of `cBitTable` (24 bytes each). Decoded by the reconstruction's own load (the harness's field dump, golden t663), at DWARF's offsets and widths.

| `mBitData` | `mCommandType` |
| --- | --- |
| 1 | 0 |
| 3 | 0 |
| 7 | 0 |
| 9 | 0 |
| 8 | 2 |

ddon-extractor's JSON for the file agrees on all 10 scalar values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1,237 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 140 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 852 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row: `u32` version, `u32` record count, then the records ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/collisionBit.btb` | 68 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015001/obj/em/em015001/params/scaleBit.btb` | 8 | `EM/EM015001/obj/em/em015001/params` |
| `EM/EM010100.arc:obj\em\em010100\params\collisionBit` | 32 packed, 68 unpacked | `EM` |
