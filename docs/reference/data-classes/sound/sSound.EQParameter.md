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
| 0x0 | `mEnable` | `u32` |  | Whether the equalizer is on. *(inferred: the name)* |
| 0x4 | `mLowType` | `u32` |  | The low band's filter shape, such as a shelf or a peak. *(inferred: the name)* |
| 0x8 | `mHighType` | `u32` |  | The high band's filter shape. *(inferred: the name)* |
| 0xc | `mLowFreq` | `f32` |  | The low band's frequency, in hertz. *(inferred: the name)* |
| 0x10 | `mLowGain` | `f32` |  | The low band's gain. *(inferred: the name)* |
| 0x14 | `mLowQ` | `f32` |  | The low band's width (Q). *(inferred: the name)* |
| 0x18 | `mMidLowFreq` | `f32` |  | The lower middle band's frequency. *(inferred: the name)* |
| 0x1c | `mMidLowGain` | `f32` |  | Its gain. *(inferred: the name)* |
| 0x20 | `mMidLowQ` | `f32` |  | Its width. *(inferred: the name)* |
| 0x24 | `mMidHighFreq` | `f32` |  | The upper middle band's frequency. *(inferred: the name)* |
| 0x28 | `mMidHighGain` | `f32` |  | Its gain. *(inferred: the name)* |
| 0x2c | `mMidHighQ` | `f32` |  | Its width. *(inferred: the name)* |
| 0x30 | `mHighFreq` | `f32` |  | The high band's frequency. *(inferred: the name)* |
| 0x34 | `mHighGain` | `f32` |  | Its gain. *(inferred: the name)* |
| 0x38 | `mHighQ` | `f32` |  | Its width. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `sSound::EQParameter`; no value of `sSound::EQParameter` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rSoundEQ::cEQData::copy` (`recompilation/src/XFramework/rSoundEQ.cpp`)
- `rSoundEQ::load` (`recompilation/src/XFramework/rSoundEQ.cpp`)
- `sSound::NativeSystemPS4::EQResourceWorkPS4::move` (`recompilation/src/XFramework/sSound.cpp`)

## Related

- The resource class: [`rSoundEQ`](../../resource-classes/sound/rSoundEQ.md)

<!-- data-model:generated end -->

## Sample

A file of [`rSoundEQ`](../../resource-classes/sound/rSoundEQ.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/sound/sound_common/sound/set/eq/snd_int_eq_list.equr.json`](/client/02030004-v2/sound/sound_common/sound/set/eq/snd_int_eq_list.equr.json).
