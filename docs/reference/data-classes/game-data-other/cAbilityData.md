# `cAbilityData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAbilityData : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAbilityList.h` |
| Held by | `rAbilityList::mDataList` |
| Reached from | [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mParamArray` | `MtTypedArray<cAbilityParam>` | 32 | The augment's effects, one `cAbilityParam` each (ability 1 has 2). |

## Values

The reconstruction's own `load` ran over 1 file of the resource classes that hold `cAbilityData`; no value of `cAbilityData` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cContextPlayerInfo::getAbilityParamNum` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::getAbilityParamType` (`recompilation/src/DD_ONLINE/prog/cContextPlayerInfo.cpp`)
- `rAbilityList::getData` (`recompilation/src/DD_ONLINE/prog/rAbilityList.cpp`)
- `rAbilityList::load` (`recompilation/src/DD_ONLINE/prog/rAbilityList.cpp`)
- `rAbilityList::save` (`recompilation/src/DD_ONLINE/prog/rAbilityList.cpp`)
- `rAbilityList::~rAbilityList` (`recompilation/src/DD_ONLINE/prog/rAbilityList.cpp`)
- `sGame::getAbilityData` (`recompilation/src/DD_ONLINE/prog/sGame.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/obj/pl/pl000000/param/etc/abilityinfo.abl.json`](/client/02030004-v2/base/obj/pl/pl000000/param/etc/abilityinfo.abl.json).
