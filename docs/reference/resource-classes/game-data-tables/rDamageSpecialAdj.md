---
status: reconstructed
---

# rDamageSpecialAdj

A short list of special damage rates for enemies (`damageSpAdj`), one `f32` per case *([inferred](../../glossary.md#inferred) from the names; which cases the rows stand for is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.damage_spAdj` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cDamageSpecialAdj::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x353bb82b` |
| [Base chain](../../glossary.md#base-chain) | `rDamageSpecialAdj : rTbl2<cDamageSpecialAdj> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCalcDamage.h`](/recompilation/src/DD_ONLINE/prog/rCalcDamage.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cDamageSpecialAdj>::load` (0x1a79c50), the default `loadCore` (0x1a79d60), then `rDamageSpecialAdj::loadData` (0x64d900) per record, 4 bytes on disk (the sample: 2 records, 16 bytes):

| Field | Type | Offset in `cDamageSpecialAdj` |
| --- | --- | --- |
| `mDamageRate` | `f32` | 0x8 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/em_common/obj/em/emParams/damageSpAdj.damage_spAdj` (16 bytes): 2 records of `cDamageSpecialAdj` (16 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mDamageRate` |
| --- |
| 1 |
| 0.5 |

## Data model

An `rDamageSpecialAdj` (`damageSpAdj.damage_spAdj`) holds one damage multiplier per `nObjCollision::DAMAGE_SPECIAL_ADJ`: 1 for `NONE` and 0.5 for `VER2` (`sObjCollision::getDamageSpecialAdj`).

<!-- data-model:generated begin -->
The classes `rDamageSpecialAdj` holds its data in: 2 types with 1 field; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rDamageSpecialAdj.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cDamageSpecialAdj`](../../data-classes/game-data-tables/cDamageSpecialAdj.md) | A damage multiplier for one special adjustment kind. | `MtObject` | 1 |
| `rDamageSpecialAdj::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rDamageSpecialAdj`

No data members.

### Nested types

#### `rDamageSpecialAdj::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cDamageSpecialAdj` | 1 | 16 | [`cDamageSpecialAdj`](../../data-classes/game-data-tables/cDamageSpecialAdj.md) |

### Readers

- `cpEmParamCtrl::calcHpMax` (`recompilation/src/DD_ONLINE/prog/cpEmParamCtrl.cpp`)
- `cpHpDamageCtrl::calcFinalAttack` (`recompilation/src/DD_ONLINE/prog/cpHpDamageCtrl.cpp`)
- `sObjCollision::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- `sObjCollision::getDamageSpecialAdj` (`recompilation/src/DD_ONLINE/prog/sObjCollision.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rDamageSpecialAdj`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 2 records of `cDamageSpecialAdj` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 2 | 2 | 2 | 2 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/*.damage_spAdj` | 1 | 2 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mDamageRate` | 0x8 | 2 | 2 | `0.5` | `1` | `0.5` (1), `1` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/em_common/obj/em/emParams/damageSpAdj.damage_spAdj`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 1 entry in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/em_common/obj/em/emParams/damageSpAdj.damage_spAdj` | 16 | `em_common/obj/em/emParams` |
| `em_common.arc:obj\em\emParams\damageSpAdj` | 24 packed, 16 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/em_common/obj/em/emParams/damageSpAdj.damage_spAdj.json`](/client/02030004-v2/em_common/obj/em/emParams/damageSpAdj.damage_spAdj.json).
