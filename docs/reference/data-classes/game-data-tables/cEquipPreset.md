# `cEquipPreset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEquipPreset : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEquipPreset.h` |
| Reached from | [`rEquipPreset`](../../resource-classes/game-data-tables/rEquipPreset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItemId` | `u32` |  |  |

## Where the code reads it

- `allocData` (`rEquipPreset/rEquipPreset.cpp`)
- `allocData` (`shared/rTbl2.cpp`)
- `cEquipPreset::MyDTI::newInstance` (`rEquipPreset/rEquipPreset.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEquipPreset/rEquipPreset.cpp`)
- `getDataNum` (`rEquipPreset/rEquipPreset.cpp`)
- `load` (`rEquipPreset/rEquipPreset.cpp`)
- `loadCore` (`rEquipPreset/rEquipPreset.cpp`)
- `rEquipPreset::loadCore` (`rEquipPreset/rEquipPreset.cpp`)
- `rEquipPreset::loadData` (`rEquipPreset/rEquipPreset.cpp`)
- `save` (`derived/rEquipPreset.save.cpp`)
- `~rTbl2` (`rEquipPreset/rEquipPreset.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEquipPreset`](../../resource-classes/game-data-tables/rEquipPreset.md)

<!-- data-model:generated end -->
