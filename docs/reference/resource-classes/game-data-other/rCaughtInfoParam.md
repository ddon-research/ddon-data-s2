---
status: reconstructed
---

# rCaughtInfoParam

How a character is held when caught (grabbed): per catch type, the caught-action table to play and the fixed position and angle offsets; one file per enemy kind or body type (`em_goblin_s`, `humanenemy`) *([inferred](../../glossary.md#inferred) from the members and the folders `obj/catchparam`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.caip` |
| Version | 15: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 15 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x6aff2211` |
| [Base chain](../../glossary.md#base-chain) | `rCaughtInfoParam : rTbl2<cCaughtInfoParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCaughtInfoParam.h`](/recompilation/src/DD_ONLINE/prog/rCaughtInfoParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 197 loose; 197 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 197 of 197 files |
| Save | own 0; derived 197 of 197 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (3 in 55 of 64 sampled files), then the records. `loadData` (0x651ac0) reads each `cCaughtInfoParam`: `mCatchType` and `mCaughtActionTblNo` (`u32`), then `mConstOffsetPos` and `mConstOffsetAngle` (`readV3`, `MtVector3`). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/EM/EM010100/obj/catchparam/em_goblin_s.caip` (104 bytes): 3 records of `cCaughtInfoParam` (48 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mCatchType` | `mCaughtActionTblNo` | `mConstOffsetPos` † | `mConstOffsetAngle` † |
| --- | --- | --- | --- |
| 1 | 2 | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} |
| 10 | 3 | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} |
| 17 | 2 | {X: 0, Y: 0, Z: 0} | {X: 0, Y: 0, Z: 0} |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. ddon-extractor's JSON agrees on all 3 values compared.

## Data model

How an enemy can be grabbed. One file per enemy kind (197, as `em_goblin_s.caip`) lists the catch kinds that work on it, each `cCaughtInfoParam` naming them as a bit set (ddon-extractor's names: a human's bear-down, a cyclops's or an orc's grab), the caught-action row it plays and the fixed offset of the caught body from the catcher.

<!-- data-model:generated begin -->
The classes `rCaughtInfoParam` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCaughtInfoParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCaughtInfoParam`](../../data-classes/game-data-other/cCaughtInfoParam.md) | How one kind of catch grabs this enemy: 197 files, one per enemy kind (`em_goblin_s.caip` holds 3). | `MtObject` | 4 |
| `rCaughtInfoParam::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rCaughtInfoParam`

No data members.

### Nested types

#### `rCaughtInfoParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCaughtInfoParam` | 4 | 48 | [`cCaughtInfoParam`](../../data-classes/game-data-other/cCaughtInfoParam.md) |

### Readers

- `cpCatchCtrl::setCaught` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setClutched` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setConstrain` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setEscape` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `cpCatchCtrl::setResource` (`recompilation/src/DD_ONLINE/prog/cpCatchCtrl.cpp`)
- `rTbl2<cCaughtInfoParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rCaughtInfoParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCaughtInfoParam`, which the export leaves out
- `uEnemy::setResource` (`recompilation/src/DD_ONLINE/prog/uEnemy.cpp`)
- `uHumanEnemy::registResourceCore` (`recompilation/src/DD_ONLINE/prog/uHumanEnemy.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 549 records of `cCaughtInfoParam` in 197 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 549 values compared in 197 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 197 | 549 | 1 | 3 | 17 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/catchparam/*.caip` | 168 | 504 |
| `nativePC/rom/om/om#/obj/catchparam/*.caip` | 28 | 28 |
| `nativePC/rom/Human/obj/catchparam/*.caip` | 1 | 17 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCatchType` | 0x8 | 549 | 20 | `1` | `21` | `10` (169), `1` (168), `17` (168) |
| `mCaughtActionTblNo` | 0xc | 549 | 8 | `0` | `7` | `2` (232), `3` (168), `6` (104) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/catchparam/em_goblin_s.caip`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rOmParam](../game-data-tables/rOmParam.md) | DTI in files: 14 in 2 of 2 `.omp` |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 197 loaded by the harness |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 18 in 10 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 17 in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/catchparam/em_goblin_s.caip` | 104 | `EM/EM010100/obj/catchparam` |
| `nativePC/rom/EM/EM011072/obj/catchparam/humanenemy.caip` | 104 | `EM/EM011072/obj/catchparam` |
| `Human.arc:obj\catchparam\pl000000` | 208 packed, 552 unpacked | `.` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md) and [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/catchparam/em_goblin_s.caip.json`](/client/02030004-v2/EM/EM010100/obj/catchparam/em_goblin_s.caip.json).
