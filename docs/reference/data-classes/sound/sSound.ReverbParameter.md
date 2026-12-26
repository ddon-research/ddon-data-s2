# `sSound::ReverbParameter`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `sSound::ReverbParameter` |
| Size | 56 bytes (0x38), a struct |
| Header | `recompilation/src/XFramework/sSound.h` |
| Held by | `rSoundReverb::cSoundReverbData::mReverbData` |
| Reached from | [`rSoundReverb`](../../resource-classes/sound/rSoundReverb.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mRoom` | `s32` |  | The level of the room effect. *(inferred: the name, the I3DL2 reverb parameter of the same name)* |
| 0x4 | `mRoomHF` | `s32` |  | The room effect's high-frequency level. *(inferred: the name)* |
| 0x8 | `mDecayTime` | `f32` |  | The reverb's decay time, in seconds. *(inferred: the name)* |
| 0xc | `mDecayHFRatio` | `f32` |  | The high frequencies' decay time against the low. *(inferred: the name)* |
| 0x10 | `mReflections` | `s32` |  | The level of the early reflections. *(inferred: the name)* |
| 0x14 | `mReflectionsDelay` | `f32` |  | Their delay. *(inferred: the name)* |
| 0x18 | `mReverb` | `s32` |  | The level of the late reverb. *(inferred: the name)* |
| 0x1c | `mReverbDelay` | `f32` |  | Its delay after the reflections. *(inferred: the name)* |
| 0x20 | `mDiffusion` | `f32` |  | The echo density in time. *(inferred: the name)* |
| 0x24 | `mDensity` | `f32` |  | The modal density. *(inferred: the name)* |
| 0x28 | `mHFReference` | `f32` |  | The reference frequency of the high-frequency settings. *(inferred: the name)* |
| 0x2c | `mEarlyReflectionScaler` | `f32` |  | A scale of the early reflections. *(inferred: the name)* |
| 0x30 | `mLFreference` | `f32` |  | The reference frequency of the low-frequency setting. *(inferred: the name)* |
| 0x34 | `mRoomLF` | `f32` |  | The room effect's low-frequency level. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 354 files of the resource classes that hold `sSound::ReverbParameter`; no value of `sSound::ReverbParameter` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rSoundReverb::cSoundReverbData::copy` (`recompilation/src/XFramework/rSoundReverb.cpp`)
- `rSoundReverb::load` (`recompilation/src/XFramework/rSoundReverb.cpp`)
- `sSound::NativeSystemPS4::ReverbResourceWorkPS4::move` (`recompilation/src/XFramework/sSound.cpp`)

## Related

- The resource class: [`rSoundReverb`](../../resource-classes/sound/rSoundReverb.md)

<!-- data-model:generated end -->

## Sample

A file of [`rSoundReverb`](../../resource-classes/sound/rSoundReverb.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_common/sound/set/rv/snd_reverb_list.revr.json`](/client/02030004-v2/sound/sound_common/sound/set/rv/snd_reverb_list.revr.json).
