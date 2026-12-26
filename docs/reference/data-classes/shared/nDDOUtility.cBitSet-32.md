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
- `sFlag::resetSystemFlagStage` (`recompilation/src/DD_ONLINE/prog/sFlag.cpp`)
- `uEffectExt::setWeatherOnFlag` (`recompilation/src/DD_ONLINE/prog/uEffectExt.cpp`)

## Related

- The resource classes: [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md), [`rEffectProvider`](../../resource-classes/effect/rEffectProvider.md), [`rWeatherInfoTbl`](../../resource-classes/stage-and-map/rWeatherInfoTbl.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAISensor`](../../resource-classes/ai-and-fsm/rAISensor.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em0101.sn2.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em0101.sn2.json).
