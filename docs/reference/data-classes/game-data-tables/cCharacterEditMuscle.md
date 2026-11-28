# `cCharacterEditMuscle`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditMuscle : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditMuscle.h` |
| Reached from | [`rCharacterEditMuscle`](../../resource-classes/game-data-tables/rCharacterEditMuscle.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mFatP` | `MtVector3` | 16 |  |
| 0x20 | `mFatM` | `MtVector3` | 16 |  |
| 0x30 | `mMuscle` | `MtVector3` | 16 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cCharacterEditMuscle::MyDTI::newInstance` (`rCharacterEditMuscle/rCharacterEditMuscle.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rCharacterEditMuscle/rCharacterEditMuscle.cpp`)
- `getDataNum` (`rCharacterEditMuscle/rCharacterEditMuscle.cpp`)
- `load` (`rCharacterEditMuscle/rCharacterEditMuscle.cpp`)
- `loadCore` (`rCharacterEditMuscle/rCharacterEditMuscle.cpp`)
- `rCharacterEditMuscle::loadData` (`rCharacterEditMuscle/rCharacterEditMuscle.cpp`)
- `save` (`derived/rCharacterEditMuscle.save.cpp`)
- `~rTbl2` (`rCharacterEditMuscle/rCharacterEditMuscle.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rCharacterEditMuscle`](../../resource-classes/game-data-tables/rCharacterEditMuscle.md)

<!-- data-model:generated end -->
