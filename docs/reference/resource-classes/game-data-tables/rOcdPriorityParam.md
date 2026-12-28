---
status: reconstructed
---

# rOcdPriorityParam

The rules between "Ocd" states: each record gives an Ocd id, its class and rank, whether and how often it can apply more than once, and which good, bad, enchant, human and enemy Ocd states it annihilates *(the purpose is [inferred](../../glossary.md#inferred) from the member names; what "Ocd" stands for is not in [DWARF](../../glossary.md#dwarf))*.

## At a glance

| | |
| --- | --- |
| Extension | `.opp` |
| Version | `u32` at 0x0 = 23 (`getDataVersion()`) |
| [DTI](../../glossary.md#dti) id | `0x2c526da6` |
| [Base chain](../../glossary.md#base-chain) | `rOcdPriorityParam : rTbl2<cOcdPriorityParam> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rOcdPriority.h`](/recompilation/src/DD_ONLINE/prog/rOcdPriority.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cOcdPriorityParam>::load` (0x1aaa420), the default `loadCore` (0x1aaa530), then `rOcdPriorityParam::loadData` (0x6c5ed0, a [recorded body](../../glossary.md#recorded-body)) per record, which reads each field with `nDDOIO::readData` at its DWARF width, 93 bytes on disk (`ocdPriority.opp`: 75 records, 6,983 bytes). The read order is not the member order: the two flags and the apply count come before the class and rank.

| Order | Field | Type | Offset in `cOcdPriorityParam` |
| --- | --- | --- | --- |
| 1 | `mOcdUID` | `u32` | 0x8 |
| 2 | `mIsMultiApply` | `bool` | 0x14 |
| 3 | `mIsMultiNumLimit` | `bool` | 0x15 |
| 4 | `mMultiApplyNum` | `u32` | 0x18 |
| 5 | `mOcdClass` | `u32` | 0xc |
| 6 | `mOcdLank` | `u32` | 0x10 |
| 7 | `mIsAnnihilateGoodOcd[27]` | `bool`, one byte each | 0x1c |
| 8 | `mIsAnnihilateBadOcd[31]` | `bool` | 0x37 |
| 9 | `mIsAnnihilateEnchantOcd[5]` | `bool` | 0x56 |
| 10 | `mIsAnnihilateHumanOcd[9]` | `bool` | 0x5b |
| 11 | `mIsAnnihilateEnemyOcd[3]` | `bool` | 0x64 |

Each array is read element by element in its own loop. `mOcdLank` is DWARF's spelling. No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/game_common/etc/ocdPriority.opp` (6,983 bytes): 75 records of `cOcdPriorityParam` (104 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mOcdUID` | `mOcdClass` | `mOcdLank` | `mIsMultiApply` | `mIsMultiNumLimit` | `mMultiApplyNum` |
| --- | --- | --- | --- | --- | --- |
| 1 | 4 | 0 | true | true | 4 |
| 2 | 4 | 0 | true | true | 4 |
| 3 | 4 | 0 | true | true | 4 |
| 4 | 4 | 0 | true | true | 4 |
| 5 | 4 | 0 | true | true | 4 |

5 members the dump does not print and the extractor does not name are left out.

## Data model

The rules between the 75 conditions: each [`cOcdPriorityParam`](../../data-classes/game-data-tables/cOcdPriorityParam.md) gives a condition's class and rank, whether it stacks, and which of the 27 good, 31 bad, 5 enchant, 9 human and 3 enemy conditions it removes. See [Object conditions](../../../explanation/resources/object-conditions.md).

<!-- data-model:generated begin -->
The classes `rOcdPriorityParam` holds its data in: 2 types with 11 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rOcdPriorityParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cOcdPriorityParam`](../../data-classes/game-data-tables/cOcdPriorityParam.md) | One record per condition, 75. | `MtObject` | 11 |
| `rOcdPriorityParam::MyDTI` | None: the class's run-time type record (MT framework). | `MtDTI` | 0 |

### Fields of `rOcdPriorityParam`

No data members.

### Nested types

#### `rOcdPriorityParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cOcdPriorityParam` | 11 | 104 | [`cOcdPriorityParam`](../../data-classes/game-data-tables/cOcdPriorityParam.md) |

### Readers

- `cOcdBase::setup` (`recompilation/src/DD_ONLINE/prog/cOcdBase.cpp`)
- `cpOcdCtrl::checkOcdInit` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `cpOcdCtrl::checkResetActOcd` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `cpOcdCtrl::getFallReaction` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `cpOcdCtrl::getMainReaction` (`recompilation/src/DD_ONLINE/prog/cpOcdCtrl.cpp`)
- `sObjCondition::checkAnnihilation` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- `sObjCondition::createProperty` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- `sObjCondition::createResource` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- `sObjCondition::getPriorityData` (`recompilation/src/DD_ONLINE/prog/sObjCondition.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rOcdPriorityParam`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 75 records of `cOcdPriorityParam` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 75 | 75 | 75 | 75 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/etc/*.opp` | 1 | 75 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mOcdUID` | 0x8 | 75 | 75 | `1` | `16387` | `1` (1), `10` (1), `11` (1) |
| `mOcdClass` | 0xc | 75 | 5 | `0` | `4` | `4` (63), `0` (4), `3` (4) |
| `mOcdLank` | 0x10 | 75 | 5 | `0` | `4` | `0` (47), `1` (18), `2` (4) |
| `mIsMultiApply` | 0x14 | 75 | 2 |  |  | `true` (39), `false` (36) |
| `mIsMultiNumLimit` | 0x15 | 75 | 2 |  |  | `false` (59), `true` (16) |
| `mMultiApplyNum` | 0x18 | 75 | 3 | `0` | `4` | `0` (37), `4` (24), `1` (14) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/etc/ocdPriority.opp`.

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
| `nativePC/rom/game_common/etc/ocdPriority.opp` | 6,983 | `game_common/etc` |
| `game_common.arc:etc\ocdPriority` | 424 packed, 6,983 unpacked | rom root |

**See also:** how the game uses this class in [Combat](../../../explanation/features/combat.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/ocdPriority.opp.json`](/client/02030004-v2/game_common/etc/ocdPriority.opp.json).
