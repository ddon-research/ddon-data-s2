---
status: reconstructed
---

# rAbilityList

What each ability does: per ability a list of parameters, each a parameter type, a correction type and a value per level *([inferred](../../glossary.md#inferred) from the members and the file name `abilityinfo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.abl` |
| Version | 8 (`DATA_VERSION`): `u32` at 0x4 after the magic `abl0` (0x306c6261); 8 in the one file |
| [DTI](../../glossary.md#dti) id | `0x46eafaf7` |
| [Base chain](../../glossary.md#base-chain) | `rAbilityList : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAbilityList.h`](/recompilation/src/DD_ONLINE/prog/rAbilityList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit declared sizes, `pc32`) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 file |
| Save | own 1 of 1 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rAbilityList::load` (0x63c9a0, a [recorded body](../../glossary.md#recorded-body)) reads the magic and the version (either wrong returns false) and empties `mDataList` (0x70). It then reads the size of the buffer all the records need; 0 means an empty list. Otherwise it allocates that buffer (8-byte aligned), reads the ability count, carves that many `cAbilityData` out of the buffer and loads each with `cAbilityData::load(r, buffer)`, which carves its own arrays from the same buffer: `mParamArray` of `cAbilityParam` (`mParamType`, `mCorrectType`, and `mParamDataArray` of `cParamData`: `mLv`, `mParam`).

`rAbilityList::save` (0x63cd00) writes the magic and version, the buffer size summed from each record's `getAllocateSize()`, the count and each record's `save`.

## Sample values

`nativePC/rom/base/obj/pl/pl000000/param/etc/abilityinfo.abl` (37,220 bytes): 461 records in the extractor's `DataList` list, the first 5 shown. Decoded by [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON export: the [harness](../../glossary.md#harness)'s field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `AbilityId` | `ParamArray` | `ParamArrayNum` |
| --- | --- | --- |
| 0 | [] | 0 |
| 1 | [2 entries] | 2 |
| 2 | [1 entries] | 1 |
| 3 | [1 entries] | 1 |
| 4 | [1 entries] | 1 |

## Data model

The augments (abilities) a character can learn: 461 entries in `abilityinfo.abl`, indexed by ability id. Each `cAbilityData` lists the values it changes, and each `cAbilityParam` gives a value per augment level and how it applies (as a rate, ddon-extractor's `CORRECT_TYPE_RATE`): ability 1 raises its value to 115% at level 1 and 120% at level 2.

<!-- data-model:generated begin -->
The classes `rAbilityList` holds its data in: 4 types with 6 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAbilityList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAbilityData`](../../data-classes/game-data-other/cAbilityData.md) | One augment (ability): 461 in `abilityinfo.abl`, by index from id 0, each with its parameters per level. | `MtObject` | 1 |
| `rAbilityList::MyDTI` | The run-time type record of the class; no data. | `MtDTI` | 0 |

### Fields of `rAbilityList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mDataList` | `MtTypedArray<cAbilityData>` | 32 | The augments, indexed by ability id (461 in the one file). |

### Nested types

#### `rAbilityList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAbilityData` | 1 | 40 | [`cAbilityData`](../../data-classes/game-data-other/cAbilityData.md) |
| `cAbilityParam` | 3 | 48 | [`cAbilityParam`](../../data-classes/game-data-other/cAbilityParam.md) |
| `cAbilityParam::cParamData` | 2 | 16 | [`cAbilityParam::cParamData`](../../data-classes/game-data-other/cAbilityParam.cParamData.md) |

### Readers

- `cContextPlayerInfo::applyAbility` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::checkOwnerAbility` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::getAbilityParamNum` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::getAbilityParamType` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `sGame::createHumanParam` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)
- `sGame::getAbilityData` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From ddon-extractor's JSON, which only corroborates: its own key names, not DWARF's, and its own decoders (no value of these files is recorded from the reconstruction's own `load`): 461 records in 1 file. The values below are the extractor's reading, which the reconstruction does not confirm: where its decoder slips, they are not the class's values. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 461 | 461 | 461 | 461 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl#/param/etc/*.abl` | 1 | 461 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `AbilityId` |  | 461 | 461 | `0` | `460` | `0` (1), `1` (1), `10` (1) |
| `ParamArray` |  | 9 | 1 |  |  | `[]` (9) |
| `ParamArrayNum` |  | 461 | 6 | `0` | `7` | `1` (349), `2` (66), `3` (35) |
| `ParamArray[].CorrectType` |  | 598 | 2 | `0` | `1` | `1` (355), `0` (243) |
| `ParamArray[].CorrectTypeName` |  | 598 | 2 |  |  | `"CORRECT_TYPE_RATE"` (355), `"CORRECT_TYPE_ADD"` (243) |
| `ParamArray[].ParamDataArray[].Lv` |  | 3,523 | 6 | `1` | `6` | `1` (598), `2` (585), `3` (585) |
| `ParamArray[].ParamDataArray[].Param` |  | 3,523 | 188 | `-1` | `3600` | `100` (434), `120` (137), `130` (134) |
| `ParamArray[].ParamDataArrayNum` |  | 598 | 2 | `1` | `6` | `6` (585), `1` (13) |
| `ParamArray[].ParamType` |  | 598 | 41 | `0` | `52` | `0` (229), `43` (87), `45` (74) |
| `ParamArray[].ParamTypeName` |  | 598 | 41 |  |  | `"PARAM_TYPE_NONE"` (229), `"PARAM_TYPE_SPECIAL"` (87), `"PARAM_TYPE_DAMAGE_UP"` (74) |

#### Classes the extractor names

| Class | Objects |
| --- | --- |
| `AbilityData` | 461 |
| `AbilityParam` | 598 |
| `AbilityParamData` | 3,523 |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/obj/pl/pl000000/param/etc/abilityinfo.abl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Layout differences

The declared buffer size is the PC's: its records hold 32-bit pointers, so the PS4 needs a larger buffer. The host rewrites the size at staging with `pc32` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)) *(inferred from the [census](../../glossary.md#census)'s verdict, 32-bit declared sizes)*.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/obj/pl/pl000000/param/etc/abilityinfo.abl` | 37,220 | `base/obj/pl/pl000000/param/etc` |
| `base.arc:obj\pl\pl000000\param\etc\abilityinfo` | 3,336 packed, 37,220 unpacked | `.` |

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/obj/pl/pl000000/param/etc/abilityinfo.abl.json`](/client/02030004-v2/base/obj/pl/pl000000/param/etc/abilityinfo.abl.json).
