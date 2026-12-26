---
status: reconstructed
---

# rCraftSkillCost

The cost-reduction rates of the crafting skills: per skill total, four cost rates *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ckc` |
| Version | `u32` at 0x0 = 2 (`getDataVersion()`, `cCraftSkillCostData::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x7766ace5` |
| [Base chain](../../glossary.md#base-chain) | `rCraftSkillCost : rTbl2<cCraftSkillCostData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rCraftSkillCost.h`](/recompilation/src/DD_ONLINE/prog/rCraftSkillCost.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 3 of 3 files |
| Save | own 0; derived 3 of 3 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftSkillCostData>::load` (0x1a84090), the default `loadCore` (0x1a841a0), then `rCraftSkillCost::loadData` (0x65da20) per record, 20 bytes on disk (the samples: 182 records, 3,648 bytes):

| Field | Type | Offset in `cCraftSkillCostData` |
| --- | --- | --- |
| `mTotal` | `u32` | 0x8 |
| `mCostRate1` to `mCostRate4` | `f32` each | 0xc to 0x18 |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/craft_common/craft/craftskill_cost.ckc` (3,648 bytes): 182 records of `cCraftSkillCostData` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mTotal` | `mCostRate1` | `mCostRate2` | `mCostRate3` | `mCostRate4` |
| --- | --- | --- | --- | --- |
| 0 | 100 | 95 | 85 | 84.5 |
| 1 | 96 | 94.5 | 84.7 | 84 |
| 2 | 95 | 94 | 84.4 | 83.7 |
| 3 | 94 | 93.5 | 84.1 | 83.4 |
| 4 | 93.2 | 93 | 83.8 | 83.1 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 910 values compared.

## Data model

An `rCraftSkillCost` (`craftskill_cost.ckc`) holds, for each total of a [pawn](../../glossary.md#pawn)'s craft skill points (0 to 181), four cost rates in percent, falling from 100 to about 6 *(inferred from the names)*.

<!-- data-model:generated begin -->
The classes `rCraftSkillCost` holds its data in: 2 types with 5 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rCraftSkillCost.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCraftSkillCostData`](../../data-classes/game-data-tables/cCraftSkillCostData.md) | The cost rates at one total of craft skill points. | `MtObject` | 5 |
| `rCraftSkillCost::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCraftSkillCost`

No data members.

### Nested types

#### `rCraftSkillCost::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCraftSkillCostData` | 5 | 32 | [`cCraftSkillCostData`](../../data-classes/game-data-tables/cCraftSkillCostData.md) |

### Readers

- `cCraftSkill::getCostRate` (`recompilation/src/DD_ONLINE/prog/cCraftSkill.cpp`)
- `cCraftSkill::getCostResource` (`recompilation/src/DD_ONLINE/prog/cCraftSkill.cpp`)
- `cCraftSkill::setCostResource` (`recompilation/src/DD_ONLINE/prog/cCraftSkill.cpp`)
- `sCraftManager::loadCraftResource` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftSkillCost`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 546 records of `cCraftSkillCostData` in 3 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 2,730 values compared in 3 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 546 | 182 | 182 | 182 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/*.ckc` | 1 | 182 |
| `nativePC/rom/ui/uGUICharacter/craft/*.ckc` | 1 | 182 |
| `nativePC/rom/ui/uGUIWarehouseSelect/craft/*.ckc` | 1 | 182 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mTotal` | 0x8 | 546 | 182 | `0` | `181` | `0` (3), `1` (3), `10` (3) |
| `mCostRate1` | 0xc | 546 | 182 | `6.2` | `100` | `10.1` (3), `10.4` (3), `10.7` (3) |
| `mCostRate2` | 0x10 | 546 | 182 | `4.2` | `95` | `10` (3), `10.3` (3), `10.6` (3) |
| `mCostRate3` | 0x14 | 546 | 181 | `2.7` | `85` | `65` (6), `10.2` (3), `10.5` (3) |
| `mCostRate4` | 0x18 | 546 | 182 | `2.6` | `84.5` | `10.1` (3), `10.4` (3), `10.7` (3) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/craft_common/craft/craftskill_cost.ckc`.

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
| `nativePC/rom/craft_common/craft/craftskill_cost.ckc` | 3,648 | `craft_common/craft` |
| `nativePC/rom/ui/uGUICharacter/craft/craftskill_cost.ckc` | 3,648 | `ui/uGUICharacter/craft` |
| `craft_common.arc:craft\craftskill_cost` | 1,864 packed, 3,648 unpacked | rom root |

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/craft_common/craft/craftskill_cost.ckc.json`](/client/02030004-v2/craft_common/craft/craftskill_cost.ckc.json).
