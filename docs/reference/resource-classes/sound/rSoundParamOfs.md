---
status: reconstructed
---

# rSoundParamOfs

Offsets applied to sound-effect parameters: per entry a volume, pitch shift, program number, priority, ids, limit, centre volume, curve ids and sub-mixer *([inferred](../../glossary.md#inferred) from the record fields `mVolume`, `mPitchShift`, `mProgramNo`, `mVolCurveId`, `mSubmixer` and the file name `hm_offset.spo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.spo` |
| Version | 2 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x58690ce8` |
| [Base chain](../../glossary.md#base-chain) | `rSoundParamOfs : rTbl2Base : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSoundParamOfs.h`](/recompilation/src/DD_ONLINE/prog/rSoundParamOfs.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 1 of 1 file |
| Save | derived 1 of 1 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cSoundParamOfs` records, read by `rTbl2<cSoundParamOfs>::load` (0x1ab1b20) and `loadCore` (0x1ab1c30). `rSoundParamOfs::loadData` (0x6ef4c0, a [recorded body](../../glossary.md#recorded-body)) reads per record, in order: `mVolume`, `mPitchShift`, `mProgramNo`; `mPriority`, `mGlobal`, `mID1`, `mID2`, `mID3`, `mLimit`, `mCenterVol` (`s8` each); `mVolCurveId`, `mEffectCurveId`, `mLfeCurveId`, `mDirectionalCurveId`; and `mSubmixer` (`s8`). The file holds 5 records.

## Sample values

`nativePC/rom/sound/sound_game_common/sound/se/hm/hm_offset.spo` (138 bytes): 5 records of `cSoundParamOfs` (40 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mVolume` | 0 | 0 | 0 | 0 | 0 |
| `mPitchShift` | 0 | 0 | 0 | 0 | 0 |
| `mProgramNo` | 0 | 0 | 0 | 0 | 0 |
| `mPriority` | 0 | -10 | -11 | -20 | -20 |
| `mGlobal` | 0 | 0 | 0 | 0 | 0 |
| `mID1` | 0 | 10 | 10 | 10 | 20 |
| `mID2` | 0 | 0 | 0 | 0 | 0 |
| `mID3` | 0 | 0 | 0 | 0 | 0 |

The first 8 of 15 members.

## Data model

`hm_offset.spo` holds five sets of offsets for the sound requests of human characters *(inferred from the file name)*: each a priority, limit ids, curve ids and a sub-mixer send to apply, the volume, pitch and program offsets being 0 in every set.

<!-- data-model:generated begin -->
The classes `rSoundParamOfs` holds its data in: 2 types with 15 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundParamOfs.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cSoundParamOfs`](../../data-classes/sound/cSoundParamOfs.md) | One set of offsets added to a sound request's settings; 5 in the one file. | `MtObject` | 15 |
| `rSoundParamOfs::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundParamOfs`

No data members.

### Nested types

#### `rSoundParamOfs::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cSoundParamOfs` | 15 | 40 | [`cSoundParamOfs`](../../data-classes/sound/cSoundParamOfs.md) |

### Readers

- `sSoundExt::getParamOfsData` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- `sSoundExt::loadGameCommon` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSoundParamOfs`, which the export leaves out

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 5 records of `cSoundParamOfs` in 1 file. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 5 | 5 | 5 | 5 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/sound/sound_game_common/sound/se/hm/*.spo` | 1 | 5 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mVolume` | 0x8 | 5 | 1 | `0` | `0` | `0` (5) |
| `mPitchShift` | 0xc | 5 | 1 | `0` | `0` | `0` (5) |
| `mProgramNo` | 0x10 | 5 | 1 | `0` | `0` | `0` (5) |
| `mPriority` | 0x14 | 5 | 4 | `-20` | `0` | `-20` (2), `-10` (1), `-11` (1) |
| `mGlobal` | 0x15 | 5 | 1 | `0` | `0` | `0` (5) |
| `mID1` | 0x16 | 5 | 3 | `0` | `20` | `10` (3), `0` (1), `20` (1) |
| `mID2` | 0x17 | 5 | 1 | `0` | `0` | `0` (5) |
| `mID3` | 0x18 | 5 | 1 | `0` | `0` | `0` (5) |
| `mLimit` | 0x19 | 5 | 1 | `0` | `0` | `0` (5) |
| `mCenterVol` | 0x1a | 5 | 1 | `0` | `0` | `0` (5) |
| `mVolCurveId` | 0x1c | 5 | 3 | `1000` | `5000` | `1000` (3), `2000` (1), `5000` (1) |
| `mEffectCurveId` | 0x1e | 5 | 3 | `1000` | `5000` | `1000` (3), `2000` (1), `5000` (1) |
| `mLfeCurveId` | 0x20 | 5 | 1 | `0` | `0` | `0` (5) |
| `mDirectionalCurveId` | 0x22 | 5 | 4 | `0` | `4` | `2` (2), `0` (1), `3` (1) |
| `mSubmixer` | 0x24 | 5 | 3 | `10` | `50` | `10` (3), `20` (1), `50` (1) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/sound/sound_game_common/sound/se/hm/hm_offset.spo`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `sound/sound_game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_game_common/sound/se/hm/hm_offset.spo` | 138 | `sound/sound_game_common/sound/se/hm` |
| `sound/sound_game_common.arc:sound\se\hm\hm_offset` | 64 packed, 138 unpacked | `nativePC/rom/sound` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_game_common/sound/se/hm/hm_offset.spo.json`](/client/02030004-v2/sound/sound_game_common/sound/se/hm/hm_offset.spo.json).
