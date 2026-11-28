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
