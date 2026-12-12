---
status: reconstructed
---

# rSoundSubMixer

One sub-mixer state: whether it is active, its priority, equalizer and reverb presets, and faders that set a send's volume, equalizer and effect with transition, sustain and release times *(from the load's `Fader` records and the members `mActive`, `mPriority`, `mEQPreset`, `mReverbPreset`; the use is [inferred](../../glossary.md#inferred) from file names such as `mix000_ini`, `mix307_pl`, `mix407_demo`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.smxr` |
| Version | `NativeFileVersion = 1` (`u32` at 0x4, after the magic `SMXR`); 1 in 28 of 28 files |
| [DTI](../../glossary.md#dti) id | `0x30fc745f` |
| [Base chain](../../glossary.md#base-chain) | `rSoundSubMixer : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSoundSubMixer.h`](/recompilation/src/DD_ONLINE/prog/rSoundSubMixer.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 28 loose files; 28 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 28 of 28 files |
| Save | own 28 of 28 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundSubMixer::load` (0x6ff040, a [recorded body](../../glossary.md#recorded-body)) reads through an `MtDataReader`:

1. A `NATIVE_FILE_HEADER`; `Magic` and `Version` must match. The previous faders are deleted.
2. `mActive`, `mPriority` (`s8`), alignment to 4, then the `mEQPreset` and `mReverbPreset` blocks.
3. A `u32` fader count; per `Fader`: fader id (`u8`), send id (`s16`), volume (`f32`), equalizer and effect numbers (`s8`), the `mAbs` byte, alignment to 4, transition time (`u16`), curve (`s16`), sustain time (`u16`), release time, and alignment to 4.
4. `createFaderIDToIndexTbl` builds the fader lookup; a failure deletes the faders and fails the load.

`rSoundSubMixer::save` (0x6ff580, a recorded body) writes the same layout with the same alignments.

## Data model

A sub-mixer is one state of the game's mix: while it is active, at its priority, its faders set the volume, equalizer and effect of the sends they name, each moving there over a transition time, holding and releasing. It also names the equalizer and reverb presets it uses. The 28 files are states such as the initial mix, the player's and the cut scenes' (`mix000_ini`, `mix307_pl`, `mix407_demo`). The members after the faders are the mixer's working state, not read from the file.

<!-- data-model:generated begin -->
The classes `rSoundSubMixer` holds its data in: 3 types with 11 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundSubMixer.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundSubMixer::Fader` | One fader of the mix: the send it sets, to which volume, equalizer and effect, and over which transition, sustain and release times. | `MtObject` | 11 |
| `rSoundSubMixer::Fader::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundSubMixer::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundSubMixer`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mFaders` | `MtTypedArray<rSoundSubMixer::Fader>` | 32 | The faders read from the file. |
| 0x90 | `mOutputFaders` | `MtTypedArray<rSoundSubMixer::Fader>` | 32 | The faders as the mixer outputs them. *(inferred: the name)* |
| 0xb0 | `mEQPreset` | `s32[9]` |  | Nine equalizer preset numbers ([rSoundEQ](rSoundEQ.md)), read as one block. *(inferred: the name)* |
| 0xd4 | `mReverbPreset` | `s32[4]` |  | Four reverb preset numbers ([rSoundReverb](rSoundReverb.md)). *(inferred: the name)* |
| 0xe4 | `mActive` | `bool` |  | Whether the sub-mixer is in effect. |
| 0xe5 | `mPriority` | `s8` |  | The sub-mixer's priority against the others that are active. *(inferred: the name)* |
| 0xe6 | `mIDToIndexTblNum` | `u16` |  | The size of the fader lookup. |
| 0xe8 | `mpIDToIndexTbl` | `s16*` |  | The lookup from a fader id to its index, built by `createFaderIDToIndexTbl`. |
| 0xf0 | `mCurveStyle` | `u32` |  | How the transition curves are shaped. *(inferred: the name)* |
| 0xf8 | `mpSimpleCurve` | `rSoundSimpleCurve* [4]` |  | Up to four [rSoundSimpleCurve](rSoundSimpleCurve.md) curves for the transitions. *(inferred: the name)* |
| 0x118 | `mSendNumAll` | `u32` |  | The number of sends over all faders, the size of the work buffers below. *(inferred: the name)* |
| 0x120 | `mpSendBuff` | `u8*` |  | The work buffer of the sends, not from the file. *(inferred: the name)* |
| 0x128 | `mpCalcBuff` | `u8*` |  | The work buffer of the calculation. *(inferred: the name)* |
| 0x130 | `mpCalc` | `bool*` |  | Per send, whether it is being calculated. *(inferred: the name)* |
| 0x138 | `mpSendNum` | `u16*` |  | Per fader, its number of sends. *(inferred: the name)* |
| 0x140 | `mpaSendIndex` | `s16* *` |  | Per fader, its sends' indices. *(inferred: the name)* |
| 0x148 | `mpaBypass` | `bool* *` |  | Per send, whether it is bypassed. *(inferred: the name)* |
| 0x150 | `mpaVol` | `f32* *` |  | Per send, its volume. *(inferred: the name)* |
| 0x158 | `mpaEqNo` | `s8* *` |  | Per send, its equalizer. *(inferred: the name)* |
| 0x160 | `mpaEffectNo` | `s8* *` |  | Per send, its effect. *(inferred: the name)* |
| 0x168 | `mpaAbs` | `bool* *` |  | Per send, whether its volume is absolute. *(inferred: the name)* |
| 0x170 | `mpaTransitionFlag` | `bool* *` |  | Per send, whether it is in a transition. *(inferred: the name)* |
| 0x178 | `mpaTransitionMode` | `u8* *` |  | Per send, the transition's mode. *(inferred: the name)* |
| 0x180 | `mpaTransitionStatus` | `u8* *` |  | Per send, the transition's state. *(inferred: the name)* |
| 0x188 | `mpaCurve` | `s16* *` |  | Per send, its curve. *(inferred: the name)* |
| 0x190 | `mpaTransitionTime` | `u16* *` |  | Per send, its transition time. *(inferred: the name)* |
| 0x198 | `mpaSustainTime` | `u16* *` |  | Per send, its sustain time. *(inferred: the name)* |
| 0x1a0 | `mpaReleaseTime` | `u16* *` |  | Per send, its release time. *(inferred: the name)* |
| 0x1a8 | `mpaStartVol` | `f32* *` |  | Per send, the volume the transition starts from. *(inferred: the name)* |
| 0x1b0 | `mpaTargetVol` | `f32* *` |  | Per send, the volume it goes to. *(inferred: the name)* |
| 0x1b8 | `mpaEndVol` | `f32* *` |  | Per send, the volume after the release. *(inferred: the name)* |
| 0x1c0 | `mpaOrgEqNo` | `s8* *` |  | Per send, the equalizer before the mixer. *(inferred: the name)* |
| 0x1c8 | `mpaOrgEffectNo` | `s8* *` |  | Per send, the effect before the mixer. *(inferred: the name)* |
| 0x1d0 | `mpaOrgAbs` | `bool* *` |  | Per send, the absolute flag before the mixer. *(inferred: the name)* |
| 0x1d8 | `mpaOrgCurve` | `s16* *` |  | Per send, the curve before the mixer. *(inferred: the name)* |
| 0x1e0 | `mpaElapsedTime` | `u16* *` |  | Per send, the time elapsed in its transition. *(inferred: the name)* |

### Nested types

#### `rSoundSubMixer::Fader`

A class of 32 bytes (0x20); bases `MtObject`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mVol` | `f32` |  | The volume the fader sets. |
| 0xc | `mSendID` | `s16` |  | The send (a sound category or bus) the fader sets. *(inferred: the name)* |
| 0xe | `mTransitionTime` | `u16` |  | The time to reach the volume. |
| 0x10 | `mCurve` | `s16` |  | The curve of the transition. |
| 0x12 | `mSustainTime` | `u16` |  | The time the volume holds. |
| 0x14 | `mReleaseTime` | `u16` |  | The time to return. |
| 0x16 | `mFaderID` | `u8` |  | The fader's id, which the lookup keys. |
| 0x17 | `mEqNo` | `s8` |  | The equalizer preset the fader sets. |
| 0x18 | `mEffectNo` | `s8` |  | The effect the fader sets. |
| 0x19 | `mAbs` | `bool` |  | Whether the volume is absolute rather than relative. *(inferred: the name)* |
| 0x1a | `mSetFlag` | `bool` |  | Whether the fader has been set, not from the file. *(inferred: the name)* |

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

- `rSoundSubMixerSet::BasicSubMixers::getResource0` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource1` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource2` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource3` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource4` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource5` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource6` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::getResource7` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource0` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource1` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource2` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource3` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource4` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource5` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource6` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `rSoundSubMixerSet::BasicSubMixers::setResource7` (`recompilation/src/DD_ONLINE/prog/rSoundSubMixerSet.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getAbs` (`recompilation/src/DD_ONLINE/prog/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getCurve` (`recompilation/src/DD_ONLINE/prog/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getEffectNo` (`recompilation/src/DD_ONLINE/prog/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getEqNo` (`recompilation/src/DD_ONLINE/prog/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getReleaseTime` (`recompilation/src/DD_ONLINE/prog/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getSustainTime` (`recompilation/src/DD_ONLINE/prog/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::getTransitionTime` (`recompilation/src/DD_ONLINE/prog/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::setAbs` (`recompilation/src/DD_ONLINE/prog/uSoundSubMixer.cpp`)
- `uSoundSubMixer::CurrentSubMixer::CurrentFader::setVol` (`recompilation/src/DD_ONLINE/prog/uSoundSubMixer.cpp`)
- and 26 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 28 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| holds | [rSoundSimpleCurve](rSoundSimpleCurve.md) | member `mpSimpleCurve[4]` at 0xf8 |
| held by | [rSoundSubMixerSet](rSoundSubMixerSet.md) | members `BasicSubMixers::mpResource0` and its siblings; 110 paths in its file |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of `sound/sound_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/sound/sound_common/sound/set/submix/smx/mix000_ini.smxr` | 768 | `sound/sound_common/sound/set/submix/smx` |
| `nativePC/rom/sound/sound_common/sound/set/submix/smx/mix407_demo.smxr` | 148 | `sound/sound_common/sound/set/submix/smx` |
| `sound/sound_common.arc:sound\set\submix\smx\mix000_ini` | 128 packed, 768 unpacked | `nativePC/rom/sound` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_common/sound/set/submix/smx/mix000_ini.smxr.json`](/client/02030004-v2/sound/sound_common/sound/set/submix/smx/mix000_ini.smxr.json).
