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
| DTI id | `0x30fc745f` |
| Base chain | `rSoundSubMixer : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundSubMixer.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 28 loose files; 28 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 28 of 28 files |
| Save | own 28 of 28 |
| Status | whole |

## Inner workings

`rSoundSubMixer::load` (0x6ff040, a recorded body) reads through an `MtDataReader`:

1. A `NATIVE_FILE_HEADER`; `Magic` and `Version` must match. The previous faders are deleted.
2. `mActive`, `mPriority` (`s8`), alignment to 4, then the `mEQPreset` and `mReverbPreset` blocks.
3. A `u32` fader count; per `Fader`: fader id (`u8`), send id (`s16`), volume (`f32`), equalizer and effect numbers (`s8`), the `mAbs` byte, alignment to 4, transition time (`u16`), curve (`s16`), sustain time (`u16`), release time, and alignment to 4.
4. `createFaderIDToIndexTbl` builds the fader lookup; a failure deletes the faders and fails the load.

`rSoundSubMixer::save` (0x6ff580, a recorded body) writes the same layout with the same alignments.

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
