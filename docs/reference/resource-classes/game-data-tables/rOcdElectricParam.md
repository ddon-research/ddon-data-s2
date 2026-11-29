---
status: reconstructed
---

# rOcdElectricParam

Per-enemy joint numbers for the electric "Ocd" state, one or two joints per enemy in the sampled files *(the purpose is [inferred](../../glossary.md#inferred) from the class and member names; what "Ocd" stands for is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.eoc` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cOcdElectricParam::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x06fabcc0` |
| [Base chain](../../glossary.md#base-chain) | `rOcdElectricParam : rTbl2<cOcdElectricParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rOcdElectricParam.h`](/recompilation/src/DD_ONLINE/prog/rOcdElectricParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 191 loose files; 191 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 191 of 191 files (all-roots run t649) |
| Save | own 0; derived 191 of 191 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdElectricParam>::load` (0x1aa06c0), the default `loadCore` (0x1aa07d0), then `rOcdElectricParam::loadData` (0x6b1a60) per record, which reads its one field with `nDDOIO::readData`, 4 bytes on disk (`em010100.eoc`: 1 record, 12 bytes). Of 64 sampled files, 50 hold one record and 12 hold two.

| Field | Type | Offset in `cOcdElectricParam` |
| --- | --- | --- |
| `mJointNo` | `s32` | 0x8 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.eoc` (12 bytes): 1 record of `cOcdElectricParam` (16 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| Field | Record 0 |
| --- | --- |
| `mJointNo` | 0 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on the 1 value compared.

## Data model

The joints an enemy shows the electric condition (`OCD_BAD_ELECTRIC`) on: one or two [`cOcdElectricParam`](../../data-classes/game-data-tables/cOcdElectricParam.md) joint numbers per enemy, 191 files. "Ocd" is the object-condition system (`nObjCondition`); see [Object conditions](../../../explanation/resources/object-conditions.md).

<!-- data-model:generated begin -->
The classes `rOcdElectricParam` holds its data in, from the DWARF layout records: 2 types with 1 field, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rOcdElectricParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cOcdElectricParam`](../../data-classes/game-data-tables/cOcdElectricParam.md) | The electric joints of one enemy, 191 files. | `MtObject` | 1 |
| `rOcdElectricParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rOcdElectricParam`

No data members.

### Nested types

#### `rOcdElectricParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cOcdElectricParam` | 1 | 16 | [`cOcdElectricParam`](../../data-classes/game-data-tables/cOcdElectricParam.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cOcdElectricParam::MyDTI::newInstance` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `cpOcdCtrl::setOcdElectricRes` (`shared/cpOcdCtrl.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `getDataNum` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `load` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `loadCore` (`rOcdElectricParam/rOcdElectricParam.cpp`)
- `save` (`derived/rOcdElectricParam.save.cpp`)
- `~rTbl2` (`rOcdElectricParam/rOcdElectricParam.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 235 records of `cOcdElectricParam` in 191 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 235 values compared in 191 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 191 | 235 | 1 | 1 | 3 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/EM/EM#/obj/em/em#/params/*.eoc` | 191 | 235 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJointNo` | 0x8 | 235 | 9 | `0` | `89` | `0` (83), `4` (70), `13` (19) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.eoc`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 191 entries in [ARCC](../../glossary.md#arcc) tables |
| loaded or held by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md) | DTI in files: 20 hits in 10 of 24 sampled `.ala` |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 135 hits in `lng_jpn.lrc` |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/obj/em/em010100/params/em010100.eoc` | 12 | `EM/EM010100/obj/em/em010100/params` |
| `nativePC/rom/EM/EM015900/obj/em/em015900/params/em015900.eoc` | 12 | `EM/EM015900/obj/em/em015900/params` |
| `EM/EM010100.arc:obj\em\em010100\params\em010100` | 16 packed, 12 unpacked | `EM` |

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md) and [Combat](../../../explanation/features/combat.md).
