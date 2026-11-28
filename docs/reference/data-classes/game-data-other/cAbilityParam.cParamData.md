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
| 0x8 | `mLv` | `s32` |  |  |
| 0xc | `mParam` | `s32` |  |  |

## Where the code reads it

- `cAbilityParam::cParamData::MyDTI::newInstance` (`rAbilityList/rAbilityList.cpp`)
- `~MtTypedArray` (`rAbilityList/rAbilityList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md)

<!-- data-model:generated end -->
