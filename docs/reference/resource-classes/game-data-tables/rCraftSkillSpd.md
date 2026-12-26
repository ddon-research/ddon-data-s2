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
| Header | [`recompilation/src/DD_ONLINE/prog/rCraftSkillSpd.h`](/recompilation/src/DD_ONLINE/prog/rCraftSkillSpd.h) |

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

The [rTbl2 layout](../../formats/rtbl2.md): `rTbl2<cCraftSkillSpdData>::load` (0x1a84560), the default `loadCore` (0x1a84670), then `rCraftSkillSpd::loadData` (0x65de80) per record, 8 bytes on disk (the samples: 121 records, 976 bytes):

| Field | Type | Offset in `cCraftSkillSpdData` |
| --- | --- | --- |
| `mSpdRate1` | `u32` | 0x8 |
| `mSpdRate2` | `u32` | 0xc |

No `save` of its own; the reconstruction's derived save inverts `loadData`.

## Sample values

`nativePC/rom/craft_common/craft/craftskill_spd.cks` (976 bytes): 121 records of `cCraftSkillSpdData` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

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
The classes `rCraftSkillSpd` holds its data in: 2 types with 2 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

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

- `cCraftSkill::getSpdRate` (`recompilation/src/DD_ONLINE/prog/cCraftSkill.cpp`)
- `cCraftSkill::getSpdResource` (`recompilation/src/DD_ONLINE/prog/cCraftSkill.cpp`)
- `cCraftSkill::setSpdResource` (`recompilation/src/DD_ONLINE/prog/cCraftSkill.cpp`)
- `sCraftManager::loadCraftResource` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCraftSkillSpd`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 363 records of `cCraftSkillSpdData` in 3 files. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 726 values compared in 3 files.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 3 | 363 | 121 | 121 | 121 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/craft_common/craft/*.cks` | 1 | 121 |
| `nativePC/rom/ui/uGUICharacter/craft/*.cks` | 1 | 121 |
| `nativePC/rom/ui/uGUIWarehouseSelect/craft/*.cks` | 1 | 121 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mSpdRate1` | 0x8 | 363 | 121 | `400` | `1000` | `1000` (3), `400` (3), `406` (3) |
| `mSpdRate2` | 0xc | 363 | 111 | `40` | `995` | `78` (6), `79` (6), `80` (6) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/craft_common/craft/craftskill_spd.cks`.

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

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/craft_common/craft/craftskill_spd.cks.json`](/client/02030004-v2/craft_common/craft/craftskill_spd.cks.json).
