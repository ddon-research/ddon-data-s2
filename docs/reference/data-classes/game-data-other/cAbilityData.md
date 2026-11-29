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

No `cAbilityData` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cAbilityData::MyDTI::newInstance` (`rAbilityList/rAbilityList.cpp`)
- `rAbilityList::getData` (`rAbilityList/rAbilityList.cpp`)
- `rAbilityList::load` (`rAbilityList/rAbilityList.cpp`)
- `rAbilityList::save` (`rAbilityList/rAbilityList.cpp`)
- `sGame::getAbilityData` (`shared/sGame.cpp`)
- `~MtTypedArray` (`rAbilityList/rAbilityList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md)

<!-- data-model:generated end -->
