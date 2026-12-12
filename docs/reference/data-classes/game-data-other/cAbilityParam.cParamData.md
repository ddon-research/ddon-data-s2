# `cAbilityParam::cParamData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAbilityParam::cParamData : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAbilityList.h` |
| Held by | `cAbilityParam::mParamDataArray` |
| Reached from | [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLv` | `s32` |  | The augment level, from 1. *(values: ddon-extractor's export)* |
| 0xc | `mParam` | `s32` |  | The value at that level: ability 1's first effect is 115 at level 1 and 120 at level 2 (a rate of 115% and 120%). *(inferred: the values and `CORRECT_TYPE_RATE`)* |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cAbilityParam::cParamData`; no value of `cAbilityParam::cParamData` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- Base: `MtObject`
- The resource class: [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

## Sample

A file of [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/obj/pl/pl000000/param/etc/abilityinfo.abl.json`](/client/02030004-v2/base/obj/pl/pl000000/param/etc/abilityinfo.abl.json).
