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

No `cAbilityParam` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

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

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).
