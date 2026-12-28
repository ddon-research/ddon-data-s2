---
status: reconstructed
---

# rChildRegionStatusParamList

An enemy's set of region states: each record names a status (number, type, priority) and carries a whole [rChildRegionStatusParam](rChildRegionStatusParam.md) table of hit regions for that state, one file per enemy under `obj/em/<id>/params` *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.rsl` |
| Version | `u32` at 0x0 = 65 (`getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x4e7a257a` |
| [Base chain](../../glossary.md#base-chain) | `rChildRegionStatusParamList : rTbl2<cChildRegionStatusParamList> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h`](/recompilation/src/DD_ONLINE/prog/rRegionStatusParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 317 loose files; 317 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 317 of 317 files |
| Save | own 0; derived 317 of 317 [round trips](../../glossary.md#round-trip) (written route) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cChildRegionStatusParamList>::load` (0x1ab00e0), the default `loadCore` (0x1ab01f0), then `rChildRegionStatusParamList::loadData` (0x6e44a0, recorded) per record:

1. `pData->mpChildRegion->loadRoot(in)`: a nested [rTbl2](../../glossary.md#rtbl2) table in the same stream (its own `u32` version 65, `u32` count and child-region records); the record fails when `mpChildRegion` is null or the nested load fails;
2. `mStatusNo` (`u32`, 0x8), `mStatusType` (`u32`, 0xc), `mStatusPrio` (`s32`, 0x10).

So on disk each record is a whole child-region table followed by 12 bytes. No `save` of its own; the reconstruction's derived save writes the nested table and the three fields back.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.rsl` (676 bytes): 1 record of `cChildRegionStatusParamList` (32 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 |
| --- | --- |
| `mStatusNo` | 1 |
| `mStatusType` | 2 |
| `mStatusPrio` | 0 |

1 member the dump does not print and the extractor does not name is left out. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on the 1 value compared.

## Data model

An `rChildRegionStatusParamList` (`.rsl`, 317 files, one or more per enemy) says which region set an enemy uses in which status: each record a status number, a `REGION_C_STATUS_TYPE` (script, normal, rage, shaken, chance-down, the enemy's own) and a pointer to an [rChildRegionStatusParam](rChildRegionStatusParam.md). An enemy that changes its regions when it rages lists two sets.

<!-- data-model:generated begin -->
The classes `rChildRegionStatusParamList` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rChildRegionStatusParamList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cChildRegionStatusParamList`](../../data-classes/game-data-tables/cChildRegionStatusParamList.md) | One region set and the status in which it applies. | `MtObject` | 4 |
| `rChildRegionStatusParamList::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rChildRegionStatusParamList`

No data members.

### Nested types

#### `rChildRegionStatusParamList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cChildRegionStatusParamList` | 4 | 32 | [`cChildRegionStatusParamList`](../../data-classes/game-data-tables/cChildRegionStatusParamList.md) |

### Other resources it names

- [`rChildRegionStatusParam`](rChildRegionStatusParam.md)

### Readers

- `cpRegionStatusCtrl::changeRegionStatusNo` (`recompilation/src/DD_ONLINE/prog/cpRegionStatusCtrl.cpp`)
- `cpRegionStatusCtrl::setRegionStatusParamListRes` (`recompilation/src/DD_ONLINE/prog/cpRegionStatusCtrl.cpp`)
- `cpRegionStatusCtrl::updateRegionStatus` (`recompilation/src/DD_ONLINE/prog/cpRegionStatusCtrl.cpp`)
- `rTbl2<cChildRegionStatusParamList>::allocData` (`recompilation/src/DD_ONLINE/prog/rRegionStatusParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rChildRegionStatusParamList`, which the export leaves out
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rChildRegionStatusParamList`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 760 records of `cChildRegionStatusParamList` in 317 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 760 values compared in 317 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 317 | 760 | 1 | 2 | 6 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.rsl` | 304 | 747 |
| `nativePC/rom/EM/EM#/obj/em/emEnvCommon/params/*.rsl` | 13 | 13 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mStatusNo` | 0x8 | 760 | 7 | `0` | `6` | `1` (317), `2` (226), `3` (113) |
| `mStatusType` | 0xc | 760 | 7 | `2` | `8` | `2` (711), `3` (15), `6` (13) |
| `mStatusPrio` | 0x10 | 760 | 1 | `0` | `0` | `0` (760) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.rsl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rChildRegionStatusParam](rChildRegionStatusParam.md) | member `mpChildRegion` (0x18), loaded in place |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 317 entries in [ARCC](../../glossary.md#arcc) tables |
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

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md) and [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.rsl.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.rsl.json).
