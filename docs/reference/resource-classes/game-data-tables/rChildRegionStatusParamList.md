---
status: reconstructed
---

# rChildRegionStatusParamList

An enemy's set of region states: each record names a status (number, type, priority) and carries a whole [rChildRegionStatusParam](rChildRegionStatusParam.md) table of hit regions for that state, one file per enemy under `obj/em/<id>/params` *(inferred from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.rsl` |
| Version | `u32` at 0x0 = 65 (`getDataVersion()`) |
| DTI id | `0x4e7a257a` |
| Base chain | `rChildRegionStatusParamList : rTbl2<cChildRegionStatusParamList> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format census |
| Files | 317 loose files; 317 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 317 of 317 files (all-roots run t649) |
| Save | own 0; derived 317 of 317 round trips (written route) |
| Status | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cChildRegionStatusParamList>::load` (0x1ab00e0), the default `loadCore` (0x1ab01f0), then `rChildRegionStatusParamList::loadData` (0x6e44a0, recorded) per record:

1. `pData->mpChildRegion->loadRoot(in)`: a nested rTbl2 table in the same stream (its own `u32` version 65, `u32` count and child-region records); the record fails when `mpChildRegion` is null or the nested load fails;
2. `mStatusNo` (`u32`, 0x8), `mStatusType` (`u32`, 0xc), `mStatusPrio` (`s32`, 0x10).

So on disk each record is a whole child-region table followed by 12 bytes. No `save` of its own; the reconstruction's derived save writes the nested table and the three fields back.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.rsl` (676 bytes): 1 record of `cChildRegionStatusParamList` (32 bytes). Decoded by the reconstruction's load (the harness's field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mStatusNo` | 1 |
| `mStatusType` | 2 |
| `mStatusPrio` | 0 |

1 member the dump does not print and the extractor does not name is left out. ddon-extractor's JSON agrees on the 1 value compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rChildRegionStatusParam](rChildRegionStatusParam.md) | member `mpChildRegion` (0x18), loaded in place |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 317 entries in ARCC tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 33 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 184 hits in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family row ([rTbl2](../../formats/rtbl2.md)), here nested one level; the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.rsl` | 676 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015850/obj/em/em015850/params/em015850.rsl` | 3,956 | `EM/EM015850/obj/em/em015850/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 112 packed, 676 unpacked | `EM` |
