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
| 0x0 | `mRoom` | `s32` |  |  |
| 0x4 | `mRoomHF` | `s32` |  |  |
| 0x8 | `mDecayTime` | `f32` |  |  |
| 0xc | `mDecayHFRatio` | `f32` |  |  |
| 0x10 | `mReflections` | `s32` |  |  |
| 0x14 | `mReflectionsDelay` | `f32` |  |  |
| 0x18 | `mReverb` | `s32` |  |  |
| 0x1c | `mReverbDelay` | `f32` |  |  |
| 0x20 | `mDiffusion` | `f32` |  |  |
| 0x24 | `mDensity` | `f32` |  |  |
| 0x28 | `mHFReference` | `f32` |  |  |
| 0x2c | `mEarlyReflectionScaler` | `f32` |  |  |
| 0x30 | `mLFreference` | `f32` |  |  |
| 0x34 | `mRoomLF` | `f32` |  |  |

## Where the code reads it

- `rSoundReverb::cSoundReverbData::copy` (`rSoundReverb/rSoundReverb.cpp`)
- `rSoundReverb::load` (`rSoundReverb/rSoundReverb.cpp`)

## Related

- The resource: [`rSoundReverb`](../../resource-classes/sound/rSoundReverb.md)

<!-- data-model:generated end -->
