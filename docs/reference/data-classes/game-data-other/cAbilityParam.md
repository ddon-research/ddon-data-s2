# `cAbilityParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAbilityParam : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAbilityList.h` |
| Held by | `cAbilityData::mParamArray` |
| Reached from | [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mParamType` | `s32` |  | Which value the effect changes. *(inferred: the name)* |
| 0xc | `mCorrectType` | `s32` |  | How the value applies; ddon-extractor names 1 `CORRECT_TYPE_RATE` (a percentage). |
| 0x10 | `mParamDataArray` | `MtTypedArray<cAbilityParam::cParamData>` | 32 | The value per augment level. |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cAbilityParam`; no value of `cAbilityParam` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAbilityData::getAbilityParam` (`recompilation/src/DD_ONLINE/prog/rAbilityList.cpp`)
- `cAbilityData::getAllocateSize` (`recompilation/src/DD_ONLINE/prog/rAbilityList.cpp`)
- `cAbilityData::load` (`recompilation/src/DD_ONLINE/prog/rAbilityList.cpp`)
- `cAbilityData::save` (`recompilation/src/DD_ONLINE/prog/rAbilityList.cpp`)
- `cContextPlayerInfo::applyAbility` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::checkOwnerAbility` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::getAbilityParamType` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

## Sample

A file of [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/obj/pl/pl000000/param/etc/abilityinfo.abl.json`](/client/02030004-v2/base/obj/pl/pl000000/param/etc/abilityinfo.abl.json).
