---
status: reconstructed
---

# rOcdImmuneParamRes

Per-enemy immunity to each "Ocd" state: each record gives an Ocd id, an immunity rate and a count *(the purpose is [inferred](../../glossary.md#inferred) from the member names; what "Ocd" stands for and what `mImmuneNum` counts are not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.oIp` |
| Version | `u32` at 0x0 = 23 (`getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x3c987d87` |
| [Base chain](../../glossary.md#base-chain) | `rOcdImmuneParamRes : rTbl2<cOcdImmuneParamRes> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rOcdParam.h`](/recompilation/src/DD_ONLINE/prog/rOcdParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 315 loose files; 315 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 315 of 315 files |
| Save | own 0; derived 315 of 315 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdImmuneParamRes>::load` (0x1aa9fb0), the default `loadCore` (0x1aaa0c0), then `rOcdImmuneParamRes::loadData` (0x6c5d20) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 12 bytes on disk (`em010100.oIp`: 74 records, 896 bytes). All 64 sampled files hold 74 records.

| Field | Type | Offset in `cOcdImmuneParamRes` |
| --- | --- | --- |
| `mOcdUID` | `u32` | 0x8 |
| `mImmuneRate` | `f32` | 0xc |
| `mImmuneNum` | `u32` | 0x10 |

The class shares `rOcdParam.h` with [rOcdStatusParamRes](rOcdStatusParamRes.md). No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.oIp` (896 bytes): 74 records of `cOcdImmuneParamRes` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mOcdUID` | `mImmuneRate` | `mImmuneNum` |
| --- | --- | --- |
| 1 | 1 | 0 |
| 2 | 1 | 0 |
| 3 | 1 | 0 |
| 4 | 1 | 0 |
| 5 | 1 | 0 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 222 values compared.

## Data model

How a character builds up immunity to each condition: one [`cOcdImmuneParamRes`](../../data-classes/game-data-tables/cOcdImmuneParamRes.md) per condition id, a rate and a count; 315 files, one per enemy. See [Object conditions](../../../explanation/resources/object-conditions.md).

<!-- data-model:generated begin -->
The classes `rOcdImmuneParamRes` holds its data in: 2 types with 3 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rOcdImmuneParamRes.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cOcdImmuneParamRes`](../../data-classes/game-data-tables/cOcdImmuneParamRes.md) | One record per condition, per enemy (315 files). | `MtObject` | 3 |
| `rOcdImmuneParamRes::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rOcdImmuneParamRes`

No data members.

### Nested types

#### `rOcdImmuneParamRes::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cOcdImmuneParamRes` | 3 | 24 | [`cOcdImmuneParamRes`](../../data-classes/game-data-tables/cOcdImmuneParamRes.md) |

### Readers

- `cOcdBase::setImuuneParamRes` (`recompilation/src/DD_ONLINE/prog/cOcdBase.cpp`)
- `cOcdInfo::setImuuneParamRes` (`recompilation/src/DD_ONLINE/prog/cOcdInfo.cpp`)
- `cpOcdCtrl::setImmuneParamRes` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdImmuneParamRes`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 23,288 records of `cOcdImmuneParamRes` in 315 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 69,864 values compared in 315 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 315 | 23,288 | 63 | 74 | 74 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.oIp` | 302 | 22,326 |
| `nativePC/rom/EM/EM#/obj/em/emEnvCommon/params/*.oIp` | 13 | 962 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mOcdUID` | 0x8 | 23,288 | 74 | `1` | `16387` | `1` (315), `10` (315), `11` (315) |
| `mImmuneRate` | 0xc | 23,288 | 9 | `1` | `7.5` | `1` (9,994), `1.1` (6,723), `1.5` (3,770) |
| `mImmuneNum` | 0x10 | 23,288 | 2 | `0` | `5` | `5` (13,034), `0` (10,254) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.oIp`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 315 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 33 hits in 12 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 108 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.oIp` | 896 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015840/obj/em/em015840/params/em015840.oIp` | 896 | `EM/EM015840/obj/em/em015840/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 192 packed, 896 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md) and [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.oIp.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100.oIp.json).
