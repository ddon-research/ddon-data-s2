---
status: reconstructed
---

# rEmBaseInfoSv

The enemy catalogue's category column: for each enemy id, its enemy category (388 enemies in the one file) *(inferred from the member names; the `Sv` suffix suggests data shared with the server, which DWARF does not state)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ebi_sv` |
| Version | `u32` at 0x0 = 8 (`getDataVersion()`, `cEmBaseInfoSv::DATA_VERSION`) |
| DTI id | `0x48c6b0f2` |
| Base chain | `rEmBaseInfoSv : rTbl2<cEmBaseInfoSv> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rEmBaseInfoSv.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 1 loose file; 1 archive entry with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 1 of 1 file (all-roots run t649) |
| Save | own 0; derived 1 of 1 round trip |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cEmBaseInfoSv>::load` (0x1a835a0), the default `loadCore` (0x1a836b0), then `rEmBaseInfoSv::loadData` (0x65c8e0) per record, 8 bytes on disk (the sample: 388 records, 3,112 bytes):

| Field | Type | Offset in `cEmBaseInfoSv` |
| --- | --- | --- |
| `mEnemyID` | `u32` | 0x8 |
| `mEmCategory` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/emBaseInfo.ebi_sv` (3,112 bytes): 388 records of `cEmBaseInfoSv` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mEnemyID` | `mEmCategory` |
| --- | --- |
| 65792 | 2 |
| 65793 | 2 |
| 65794 | 2 |
| 65795 | 2 |
| 65796 | 2 |

ddon-extractor's JSON agrees on all 776 values compared. `mEnemyID` 65792 is 0x010100, the id the `EM/EM010100` folder is named for *(inferred from the folder names)*.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in ARCC tables |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/emBaseInfo.ebi_sv` | 3,112 | `em_common/obj/em/emParams` |

How enemies use this class: [Enemies and spawning](../../../explanation/features/enemies.md).
