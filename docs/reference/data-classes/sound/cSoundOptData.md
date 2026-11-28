# `cSoundOptData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cSoundOptData : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundOptData.h` |
| Reached from | [`rSoundOptData`](../../resource-classes/sound/rSoundOptData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mCategory` | `u32` |  |  |
| 0xc | `mItem` | `u32` |  |  |
| 0x10 | `mChannel` | `s32[6]` |  |  |

## Enums

### `cSoundOptData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cSoundOptData::MyDTI::newInstance` (`rSoundOptData/rSoundOptData.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rSoundOptData/rSoundOptData.cpp`)
- `getDataNum` (`rSoundOptData/rSoundOptData.cpp`)
- `load` (`rSoundOptData/rSoundOptData.cpp`)
- `loadCore` (`rSoundOptData/rSoundOptData.cpp`)
- `rSoundOptData::loadData` (`rSoundOptData/rSoundOptData.cpp`)
- `save` (`derived/rSoundOptData.save.cpp`)
- `~rTbl2` (`rSoundOptData/rSoundOptData.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rSoundOptData`](../../resource-classes/sound/rSoundOptData.md)

<!-- data-model:generated end -->
