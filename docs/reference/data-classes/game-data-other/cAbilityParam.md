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
| 0x8 | `mParamType` | `s32` |  |  |
| 0xc | `mCorrectType` | `s32` |  |  |
| 0x10 | `mParamDataArray` | `MtTypedArray<cAbilityParam::cParamData>` | 32 |  |

## Where the code reads it

- `cAbilityData::getAbilityParam` (`rAbilityList/rAbilityList.cpp`)
- `cAbilityData::getAllocateSize` (`rAbilityList/rAbilityList.cpp`)
- `cAbilityData::load` (`rAbilityList/rAbilityList.cpp`)
- `cAbilityParam::MyDTI::newInstance` (`rAbilityList/rAbilityList.cpp`)
- `cContextPlayerInfo::applyAbility` (`shared/cContextPlayerInfo.cpp`)
- `cContextPlayerInfo::checkOwnerAbility` (`shared/cContextPlayerInfo.cpp`)
- `~MtTypedArray` (`rAbilityList/rAbilityList.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rAbilityList`](../../resource-classes/game-data-other/rAbilityList.md)

<!-- data-model:generated end -->
