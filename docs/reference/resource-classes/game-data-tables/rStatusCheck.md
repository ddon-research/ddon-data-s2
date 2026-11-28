---
status: reconstructed
---

# rStatusCheck

Per-enemy status checks: each record gives a group, a check type with three system parameters, a result value, and whether the result overrides or adds and the type is reversed *(the purpose is inferred from the member names only: which checks the types name is not in DWARF)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sck` |
| Version | `u32` at 0x0 = 4 (`getDataVersion()`; `cStatusCheck::DATA_VERSION` is a `u16` 4) |
| DTI id | `0x392c4658` |
| Base chain | `rStatusCheck : rTbl2<cStatusCheck> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStatusCheck.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 41 loose files; 41 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 41 of 41 files (all-roots run t649) |
| Save | own 0; derived 41 of 41 round trips |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cStatusCheck>::load` (0x1aa97c0), the default `loadCore` (0x1aa98d0), then `rStatusCheck::loadData` (0x6c5580) per record, 27 bytes on disk with no padding (`em010509.sck`: 2 records, 62 bytes; `em015700.sck`: 9 records, 251 bytes; an empty table is 8 bytes). The read order is not the member order:

| Order | Field | On disk | Offset in `cStatusCheck` |
| --- | --- | --- | --- |
| 1 | `mGroup` | `s32` | 0x8 |
| 2 | `mResult` | `s32` | 0x20 |
| 3 | `mType` | `u32` | 0xc |
| 4 | `mSystemParam[3]` | `f32` each | 0x10 |
| 5 | `mResultAdd` | `bool` (1 byte) | 0x1d |
| 6 | `mResultOver` | `u8`, nonzero is true | 0x1c |
| 7 | `mTypeReverse` | `u8`, nonzero is true | 0x24 |

Fields 1 to 5 go through `nDDOIO::readData`, the last two through `readU8`. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010509/obj/em/em010509/params/em010509.sck` (62 bytes): 2 records of `cStatusCheck` (40 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| `mGroup` | `mType` | `mSystemParam` † | `mResultOver` | `mResultAdd` | `mResult` | `mTypeReverse` |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 9 | [4108, 0, 0] | false | false | 16 | true |
| 2 | 9 | [4108, 0, 0] | false | false | 16 | false |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 12 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 41 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 4 hits in 3 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 6 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010509/obj/em/em010509/params/em010509.sck` | 62 | `EM/EM010509/obj/em/em010509/params` |
| `nativePC/rom/EM/EM015700/obj/em/em015700/params/em015700.sck` | 251 | `EM/EM015700/obj/em/em015700/params` |
| `EM/EM010509.arc:obj\em\em010509\params\em010509` | 40 packed, 62 unpacked | `EM` |
