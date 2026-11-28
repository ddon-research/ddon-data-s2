# `cSndPitchLimitData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cSndPitchLimitData : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rSndPitchLimit.h` |
| Reached from | [`rSndPitchLimit`](../../resource-classes/sound/rSndPitchLimit.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mVoiceType` | `u32` |  | The voice type, 1 to 12, as the character editor numbers them. *(inferred: the name)* |
| 0xc | `mSex` | `u32` |  | The sex, 0 or 1. *(inferred: the name)* |
| 0x10 | `mLimitUpper` | `s32` |  | The highest pitch the editor allows, 120 in every record. *(inferred: the name)* |
| 0x14 | `mLimitDowner` | `s32` |  | The lowest, -120 in every record. *(inferred: the name)* |

## Enums

### `cSndPitchLimitData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cSndPitchLimitData::MyDTI::newInstance` (`rSndPitchLimit/rSndPitchLimit.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rSndPitchLimit/rSndPitchLimit.cpp`)
- `getDataNum` (`rSndPitchLimit/rSndPitchLimit.cpp`)
- `load` (`rSndPitchLimit/rSndPitchLimit.cpp`)
- `loadCore` (`rSndPitchLimit/rSndPitchLimit.cpp`)
- `rSndPitchLimit::loadData` (`rSndPitchLimit/rSndPitchLimit.cpp`)
- `sSoundExt::getSndPitchLimit` (`shared/sSoundExt.cpp`)
- `save` (`derived/rSndPitchLimit.save.cpp`)
- `~rTbl2` (`rSndPitchLimit/rSndPitchLimit.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rSndPitchLimit`](../../resource-classes/sound/rSndPitchLimit.md)

<!-- data-model:generated end -->
