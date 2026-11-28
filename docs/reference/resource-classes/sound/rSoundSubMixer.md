---
status: reconstructed
---

# rSoundSubMixer

One sub-mixer state: whether it is active, its priority, equalizer and reverb presets, and faders that set a send's volume, equalizer and effect with transition, sustain and release times *(from the load's `Fader` records and the members `mActive`, `mPriority`, `mEQPreset`, `mReverbPreset`; the use is inferred from file names such as `mix000_ini`, `mix307_pl`, `mix407_demo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.smxr` |
| Version | `NativeFileVersion = 1` (`u32` at 0x4, after the magic `SMXR`); 1 in 28 of 28 files |
| [DTI](../../glossary.md#dti) id | `0x30fc745f` |
| Base chain | `rSoundSubMixer : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundSubMixer.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 28 loose files; 28 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 28 of 28 files |
| Save | own 28 of 28 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundSubMixer::load` (0x6ff040, a [recorded body](../../glossary.md#body)) reads through an `MtDataReader`:

1. A `NATIVE_FILE_HEADER`; `Magic` and `Version` must match. The previous faders are deleted.
2. `mActive`, `mPriority` (`s8`), alignment to 4, then the `mEQPreset` and `mReverbPreset` blocks.
3. A `u32` fader count; per `Fader`: fader id (`u8`), send id (`s16`), volume (`f32`), equalizer and effect numbers (`s8`), the `mAbs` byte, alignment to 4, transition time (`u16`), curve (`s16`), sustain time (`u16`), release time, and alignment to 4.
4. `createFaderIDToIndexTbl` builds the fader lookup; a failure deletes the faders and fails the load.

`rSoundSubMixer::save` (0x6ff580, a recorded body) writes the same layout with the same alignments.

## Data model

<!-- data-model:generated begin -->
The classes `rSoundSubMixer` holds its data in, from the DWARF layout records: 3 types with 11 fields, 3 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundSubMixer.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundSubMixer::Fader` |  | `MtObject` | 11 |
| `rSoundSubMixer::Fader::MyDTI` |  | `MtDTI` | 0 |
| `rSoundSubMixer::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rSoundSubMixer`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mFaders` | `MtTypedArray<rSoundSubMixer::Fader>` | 32 |  |
| 0x90 | `mOutputFaders` | `MtTypedArray<rSoundSubMixer::Fader>` | 32 |  |
| 0xb0 | `mEQPreset` | `s32[9]` |  |  |
| 0xd4 | `mReverbPreset` | `s32[4]` |  |  |
| 0xe4 | `mActive` | `bool` |  |  |
| 0xe5 | `mPriority` | `s8` |  |  |
| 0xe6 | `mIDToIndexTblNum` | `u16` |  |  |
| 0xe8 | `mpIDToIndexTbl` | `s16*` |  |  |
| 0xf0 | `mCurveStyle` | `u32` |  |  |
| 0xf8 | `mpSimpleCurve` | `rSoundSimpleCurve* [4]` |  |  |
| 0x118 | `mSendNumAll` | `u32` |  |  |
| 0x120 | `mpSendBuff` | `u8*` |  |  |
| 0x128 | `mpCalcBuff` | `u8*` |  |  |
| 0x130 | `mpCalc` | `bool*` |  |  |
| 0x138 | `mpSendNum` | `u16*` |  |  |
| 0x140 | `mpaSendIndex` | `s16* *` |  |  |
| 0x148 | `mpaBypass` | `bool* *` |  |  |
| 0x150 | `mpaVol` | `f32* *` |  |  |
| 0x158 | `mpaEqNo` | `s8* *` |  |  |
| 0x160 | `mpaEffectNo` | `s8* *` |  |  |
| 0x168 | `mpaAbs` | `bool* *` |  |  |
| 0x170 | `mpaTransitionFlag` | `bool* *` |  |  |
| 0x178 | `mpaTransitionMode` | `u8* *` |  |  |
| 0x180 | `mpaTransitionStatus` | `u8* *` |  |  |
| 0x188 | `mpaCurve` | `s16* *` |  |  |
| 0x190 | `mpaTransitionTime` | `u16* *` |  |  |
| 0x198 | `mpaSustainTime` | `u16* *` |  |  |
| 0x1a0 | `mpaReleaseTime` | `u16* *` |  |  |
| 0x1a8 | `mpaStartVol` | `f32* *` |  |  |
| 0x1b0 | `mpaTargetVol` | `f32* *` |  |  |
| 0x1b8 | `mpaEndVol` | `f32* *` |  |  |
| 0x1c0 | `mpaOrgEqNo` | `s8* *` |  |  |
| 0x1c8 | `mpaOrgEffectNo` | `s8* *` |  |  |
| 0x1d0 | `mpaOrgAbs` | `bool* *` |  |  |
| 0x1d8 | `mpaOrgCurve` | `s16* *` |  |  |
| 0x1e0 | `mpaElapsedTime` | `u16* *` |  |  |

### Nested types

#### `rSoundSubMixer::Fader`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mVol` | `f32` |  |  |
| 0xc | `mSendID` | `s16` |  |  |
| 0xe | `mTransitionTime` | `u16` |  |  |
| 0x10 | `mCurve` | `s16` |  |  |
| 0x12 | `mSustainTime` | `u16` |  |  |
| 0x14 | `mReleaseTime` | `u16` |  |  |
| 0x16 | `mFaderID` | `u8` |  |  |
| 0x17 | `mEqNo` | `s8` |  |  |
| 0x18 | `mEffectNo` | `s8` |  |  |
| 0x19 | `mAbs` | `bool` |  |  |
| 0x1a | `mSetFlag` | `bool` |  |  |

#### `rSoundSubMixer::Fader::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundSubMixer::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rSoundSubMixer::Fader::FADER_MODE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FADER_MODE_NONE` | 0 |  |
| `FADER_MODE_TRANSITION` | 1 |  |
| `FADER_MODE_SUSTAIN` | 2 |  |
| `FADER_MODE_RELEASE` | 4 |  |

#### `rSoundSubMixer::Fader::FADER_STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FADER_STATUS_NONE` | 0 |  |
| `FADER_STATUS_TRANSITION` | 1 |  |
| `FADER_STATUS_SUSTAIN` | 2 |  |
| `FADER_STATUS_RELEASE` | 3 |  |
| `FADER_STATUS_DESTROY` | 4 |  |

### Other resources it names

- [`rSoundSimpleCurve`](rSoundSimpleCurve.md)

### Readers

- `rSoundSubMixerSet::BasicSubMixers::getResource0` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource1` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource2` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource3` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource4` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource5` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource6` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource7` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource0` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource1` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource2` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource3` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource4` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource5` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource6` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource7` (`rSoundSubMixerSet/rSoundSubMixerSet.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getAbs` (`rSoundSubMixer/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getCurve` (`rSoundSubMixer/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getEffectNo` (`rSoundSubMixer/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getEqNo` (`rSoundSubMixer/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getReleaseTime` (`rSoundSubMixer/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getSustainTime` (`rSoundSubMixer/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getTransitionTime` (`rSoundSubMixer/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::setAbs` (`rSoundSubMixer/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::setVol` (`rSoundSubMixer/uSoundSubMixer.cpp`)
- and 28 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| holds | [rSoundSimpleCurve](rSoundSimpleCurve.md) | member `mpSimpleCurve[4]` at 0xf8 |
| held by | [rSoundSubMixerSet](rSoundSubMixerSet.md) | members `BasicSubMixers::mpResource0` and its siblings; 110 paths in its file |
| held by | [rArchive](../../formats/archive.md) | entries of `sound/sound_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/submix/smx/mix000_ini.smxr` | 768 | `sound/sound_common/sound/set/submix/smx` |
| `nativePC/rom/sound/sound_common/sound/set/submix/smx/mix407_demo.smxr` | 148 | `sound/sound_common/sound/set/submix/smx` |
| `sound/sound_common.arc:sound\set\submix\smx\mix000_ini` | 128 packed, 768 unpacked | `nativePC/rom/sound` |
