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
| 0x10 | `mFatP` | `MtVector3` | 16 | The body-shape scale per joint as the fat slider rises *(inferred: the names, P plus and M minus)*. |
| 0x20 | `mFatM` | `MtVector3` | 16 | The scale as the fat slider falls *(inferred as `mFatP`)*. |
| 0x30 | `mMuscle` | `MtVector3` | 16 | The scale as the muscle slider rises *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCharacterEditMuscle` records: 44 records in 2 files. Generated from the client's files; do not edit by hand.

### Field values

No field holds a printed value.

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

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).
