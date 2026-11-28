---
status: reconstructed
---

# rCraftSkillSpd

The speed rates of the crafting skills: two rates per entry *([inferred](../../glossary.md#inferred) from the member names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cks` |
| Version | `u32` at 0x0 = 3 (`getDataVersion()`, `cCraftSkillSpdData::DATA_VERSION`) |
| [DTI](../../glossary.md#dti) id | `0x565490c9` |
| [Base chain](../../glossary.md#base-chain) | `rCraftSkillSpd : rTbl2<cCraftSkillSpdData> : rTbl2Base : cResource : MtObject` |
| Category | [Game data tables](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCraftSkillSpd.h` |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftSkillSpdData>::load` (0x1a84560), the default `loadCore` (0x1a84670), then `rCraftSkillSpd::loadData` (0x65de80) per record, 8 bytes on disk (the samples: 121 records, 976 bytes):

| Field | Type | Offset in `cCraftSkillSpdData` |
| --- | --- | --- |
| `mSpdRate1` | `u32` | 0x8 |
| `mSpdRate2` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/craft_common/craft/craftskill_spd.cks` (976 bytes): 121 records of `cCraftSkillSpdData` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

| `mSpdRate1` | `mSpdRate2` |
| --- | --- |
| 1000 | 995 |
| 992 | 990 |
| 989 | 985 |
| 979 | 980 |
| 969 | 975 |

[ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 242 values compared.

## Data model

An `rCraftSkillSpd` (`craftskill_spd.cks`) holds the production-speed rates per craft level (121 rows), two kinds per row in per mille: `cCraftSkill::getSpdRate(type, Lv)` reads row `Lv`, kind 0 or 1.

<!-- data-model:generated begin -->
The classes `rCraftSkillSpd` holds its data in, from the DWARF layout records: 2 types with 2 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rCraftSkillSpd.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cCraftSkillSpdData`](../../data-classes/game-data-tables/cCraftSkillSpdData.md) | The craft time rates at one craft level. | `MtObject` | 2 |
| `rCraftSkillSpd::MyDTI` | The class's run-time type record (`MtDTI`); it holds no data. | `MtDTI` | 0 |

### Fields of `rCraftSkillSpd`

No data members.

### Nested types

#### `rCraftSkillSpd::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cCraftSkillSpdData` | 2 | 16 | [`cCraftSkillSpdData`](../../data-classes/game-data-tables/cCraftSkillSpdData.md) |

### Readers

- `allocData` (`shared/rTbl2.cpp`)
- `cCraftSkill::getSpdRate` (`shared/cCraftSkill.cpp`)
- `cCraftSkill::getSpdResource` (`shared/cCraftSkill.cpp`)
- `cCraftSkill::setSpdResource` (`shared/cCraftSkill.cpp`)
- `cCraftSkillSpdData::MyDTI::newInstance` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `getDataNum` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `load` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `loadCore` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)
- `save` (`derived/rCraftSkillSpd.save.cpp`)
- `~rTbl2` (`rCraftSkillSpd/rCraftSkillSpd.cpp`)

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
| `nativePC/rom/craft_common/craft/craftskill_spd.cks` | 976 | `craft_common/craft` |
| `nativePC/rom/ui/uGUIWarehouseSelect/craft/craftskill_spd.cks` | 976 | `ui/uGUIWarehouseSelect/craft` |
| `craft_common.arc:craft\craftskill_spd` | 464 packed, 976 unpacked | rom root |
