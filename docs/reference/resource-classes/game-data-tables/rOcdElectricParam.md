---
status: reconstructed
---

# rOcdElectricParam

Per-enemy joint numbers for the electric "Ocd" state, one or two joints per enemy in the sampled files *(the purpose is inferred from the class and member names; what "Ocd" stands for is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.eoc` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cOcdElectricParam::DATA_VERSION`) |
| DTI id | `0x06fabcc0` |
| Base chain | `rOcdElectricParam : rTbl2<cOcdElectricParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rOcdElectricParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 191 loose files; 191 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 191 of 191 files (all-roots run t649) |
| Save | own 0; derived 191 of 191 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdElectricParam>::load` (0x1aa06c0), the default `loadCore` (0x1aa07d0), then `rOcdElectricParam::loadData` (0x6b1a60) per record, which reads its one field with `nDDOIO::readData`, 4 bytes on disk (`em010100.eoc`: 1 record, 12 bytes). Of 64 sampled files, 50 hold one record and 12 hold two.

| Field | Type | Offset in `cOcdElectricParam` |
| --- | --- | --- |
| `mJointNo` | `s32` | 0x8 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.eoc` (12 bytes): 1 record of `cOcdElectricParam` (16 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mJointNo` | 0 |

ddon-extractor's JSON agrees on the 1 value compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 191 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 20 hits in 10 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 135 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.eoc` | 12 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015900/obj/em/em015900/params/em015900.eoc` | 12 | `EM/EM015900/obj/em/em015900/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 16 packed, 12 unpacked | `EM` |
