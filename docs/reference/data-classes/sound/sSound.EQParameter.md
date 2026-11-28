# `sSound::EQParameter`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `sSound::EQParameter` |
| Size | 60 bytes (0x3c), a struct |
| Header | `recompilation/src/XFramework/sSound.h` |
| Held by | `rSoundEQ::cEQData::mEQData` |
| Reached from | [`rSoundEQ`](../../resource-classes/sound/rSoundEQ.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mEnable` | `u32` |  |  |
| 0x4 | `mLowType` | `u32` |  |  |
| 0x8 | `mHighType` | `u32` |  |  |
| 0xc | `mLowFreq` | `f32` |  |  |
| 0x10 | `mLowGain` | `f32` |  |  |
| 0x14 | `mLowQ` | `f32` |  |  |
| 0x18 | `mMidLowFreq` | `f32` |  |  |
| 0x1c | `mMidLowGain` | `f32` |  |  |
| 0x20 | `mMidLowQ` | `f32` |  |  |
| 0x24 | `mMidHighFreq` | `f32` |  |  |
| 0x28 | `mMidHighGain` | `f32` |  |  |
| 0x2c | `mMidHighQ` | `f32` |  |  |
| 0x30 | `mHighFreq` | `f32` |  |  |
| 0x34 | `mHighGain` | `f32` |  |  |
| 0x38 | `mHighQ` | `f32` |  |  |

## Where the code reads it

- `rSoundEQ::cEQData::copy` (`rSoundEQ/rSoundEQ.cpp`)
- `rSoundEQ::load` (`rSoundEQ/rSoundEQ.cpp`)

## Related

- The resource: [`rSoundEQ`](../../resource-classes/sound/rSoundEQ.md)

<!-- data-model:generated end -->
