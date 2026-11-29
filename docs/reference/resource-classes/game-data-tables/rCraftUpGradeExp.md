---
status: reconstructed
---

# rCraftUpGradeExp

The experience needed per equipment upgrade level in crafting: one `u64` maximum per level *([inferred](../../glossary.md#inferred) from the member and file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cuex` |
| Version | `u32` at 0x0 = 1 (`getDataVersion()`, `cCraftUpGradeExpData::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x5495ecfb` |
| [Base chain](../../glossary.md#base-chain) | `rCraftUpGradeExp : rTbl2<cCraftUpGradeExpData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCraftUpGradeExp.h`](/recompilation/src/DD_ONLINE/prog/rCraftUpGradeExp.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 3 of 3 files (all-roots run t649; golden t661 the same) |
| Save | own 0; derived 3 of 3 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftUpGradeExpData>::load` (0x1a82030), the default `loadCore` (0x1a82140), then `rCraftUpGradeExp::loadData` (0x659ee0) per record, 8 bytes on disk (the samples: 6 records, 56 bytes):

| Field | Type | Offset in `cCraftUpGradeExpData` |
| --- | --- | --- |
| `mExpMax` | `u64` | 0x8 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/craft_common/craft/craft_upgrade_exp.cuex` (56 bytes): 6 records of `cCraftUpGradeExpData` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mExpMax` |
| --- |
| 0 |
| 350 |
| 700 |
| 1000 |
| 1500 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 6 values compared.

## Data model

An `rCraftUpGradeExp` (`craft_upgrade_exp.cuex`) holds the experience an equipment upgrade needs per rank, six rows: `sCraftManager::getCraftUpGradeExpMax(rank)`.

<!-- data-model:generated begin -->
The classes `rCraftUpGradeExp` holds its data in, from the DWARF layout records: 2 types with 1 field, 2 of them created by its own code. Generated from the client's files; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCraftUpGradeExp.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCraftUpGradeExpData`](../../data-classes/game-data-tables/cCraftUpGradeExpData.md) | The experience one upgrade rank needs. | `MtObject` | 1 |
| `rCraftUpGradeExp::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCraftUpGradeExp`

No data members.

### Nested types

#### `rCraftUpGradeExp::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCraftUpGradeExpData` | 1 | 16 | [`cCraftUpGradeExpData`](../../data-classes/game-data-tables/cCraftUpGradeExpData.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cCraftUpGradeExpData::MyDTI::newInstance` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `getDataNum` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `load` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `loadCore` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)
- `sCraftManager::getCraftUpGradeExpMax` (`shared/sCraftManager.cpp`)
- `save` (`derived/rCraftUpGradeExp.save.cpp`)
- `~rTbl2` (`rCraftUpGradeExp/rCraftUpGradeExp.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 18 records of `cCraftUpGradeExpData` in 3 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 18 values compared in 3 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 18 | 6 | 6 | 6 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/*.cuex` | 1 | 6 |
| `nativePC/rom/ui/uGUICharacter/craft/*.cuex` | 1 | 6 |
| `nativePC/rom/ui/uGUIWarehouseSelect/craft/*.cuex` | 1 | 6 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mExpMax` | 0x8 | 18 | 6 | `0` | `1500` | `0` (3), `1000` (3), `1500` (3) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/craft_common/craft/craft_upgrade_exp.cuex`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | contains: 3 entries in [ARCC](../../glossary.md#arcc) tables |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family row ([rTbl2](../../formats/rtbl2.md)); the same on PC and PS4.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/craft_upgrade_exp.cuex` | 56 | `craft_common/craft` |
| `nativePC/rom/ui/uGUICharacter/craft/craft_upgrade_exp.cuex` | 56 | `ui/uGUICharacter/craft` |
| `craft_common.arc:craft\craft_upgrade_exp` | 40 packed, 56 unpacked | rom root |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).
