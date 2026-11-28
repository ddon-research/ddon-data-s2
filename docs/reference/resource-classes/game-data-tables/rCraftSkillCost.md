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
| Header | `recompilation/src/DD_ONLINE/prog/rCraftSkillCost.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 3 loose files; 3 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent |
| Load | 3 of 3 files (all-roots run t649) |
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

`nativePC/rom/craft_common/craft/craftskill_cost.ckc` (3,648 bytes): 182 records of `cCraftSkillCostData` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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
The classes `rCraftSkillCost` holds its data in, from the DWARF layout records: 2 types with 5 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `allocData` (`shared/rTbl2.cpp`)
- `cCraftSkill::getCostResource` (`shared/cCraftSkill.cpp`)
- `cCraftSkill::setCostResource` (`shared/cCraftSkill.cpp`)
- `cCraftSkillCostData::MyDTI::newInstance` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `getDataNum` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `load` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `loadCore` (`rCraftSkillCost/rCraftSkillCost.cpp`)
- `save` (`derived/rCraftSkillCost.save.cpp`)
- `~rTbl2` (`rCraftSkillCost/rCraftSkillCost.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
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
