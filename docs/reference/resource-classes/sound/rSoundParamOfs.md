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
| Header | `recompilation/src/DD_ONLINE/prog/rSoundParamOfs.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1 of 1 files |
| Save | derived 1 of 1 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cSoundParamOfs` records, read by `rTbl2<cSoundParamOfs>::load` (0x1ab1b20) and `loadCore` (0x1ab1c30). `rSoundParamOfs::loadData` (0x6ef4c0, a [recorded body](../../glossary.md#recorded-body)) reads per record, in order: `mVolume`, `mPitchShift`, `mProgramNo`; `mPriority`, `mGlobal`, `mID1`, `mID2`, `mID3`, `mLimit`, `mCenterVol` (`s8` each); `mVolCurveId`, `mEffectCurveId`, `mLfeCurveId`, `mDirectionalCurveId`; and `mSubmixer` (`s8`). The file holds 5 records.

## Sample values

`nativePC/rom/sound/sound_game_common/sound/se/hm/hm_offset.spo` (138 bytes): 5 records of `cSoundParamOfs` (40 bytes). Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump, t663).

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
The classes `rSoundParamOfs` holds its data in, from the DWARF layout records: 2 types with 15 fields, 2 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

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

- `allocData` (`shared/rTbl2.cpp`)
- `cSoundParamOfs::MyDTI::newInstance` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `getDataNum` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `load` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `loadCore` (`rSoundParamOfs/rSoundParamOfs.cpp`)
- `sSoundExt::getParamOfsData` (`shared/sSoundExt.cpp`)
- `sSoundExt::loadGameCommon` (`shared/sSoundExt.cpp`)
- `save` (`derived/rSoundParamOfs.save.cpp`)
- `~rTbl2` (`rSoundParamOfs/rSoundParamOfs.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `sound/sound_game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_game_common/sound/se/hm/hm_offset.spo` | 138 | `sound/sound_game_common/sound/se/hm` |
| `sound/sound_game_common.arc:sound\se\hm\hm_offset` | 64 packed, 138 unpacked | `nativePC/rom/sound` |
