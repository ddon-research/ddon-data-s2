# `nDDOUtility::cBitSet<32>`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nDDOUtility::cBitSet<32>` |
| Size | 4 bytes (0x4), a class |
| Header | `recompilation/src/DD_ONLINE/prog/nDDOUtility.h` |
| Held by | `cAISensorNodeRes::mCategoryFlag`, `cWeatherInfo::mWeatherAttrFlag`, `rEffectProvider::EffectParam::mWeatherOnBit` |
| Reached from | [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md), [`rEffectProvider`](../../resource-classes/effect/rEffectProvider.md), [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mBit` | `u32[1]` |  |  |

## Values

The reconstruction's own `load` ran over 2,256 files of the resource classes that hold `nDDOUtility::cBitSet<32>`; no value of `nDDOUtility::cBitSet<32>` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rWeatherInfoTbl::loadData` (`recompilation/src/DD_ONLINE/prog/rWeatherInfo.cpp`)
- `uEffectExt::setWeatherOnFlag` (`recompilation/src/DD_ONLINE/prog/uEffectExt.cpp`)

## Related

- The resource classes: [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md), [`rEffectProvider`](../../resource-classes/effect/rEffectProvider.md), [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md)

<!-- data-model:generated end -->
