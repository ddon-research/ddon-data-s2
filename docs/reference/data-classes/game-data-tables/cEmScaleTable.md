# `cEmScaleTable`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cEmScaleTable : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rEmScaleTable.h` |
| Reached from | [`rEmScaleTable`](../../resource-classes/game-data-tables/rEmScaleTable.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mBoneNo` | `u32` |  | The joint to scale *(inferred from the name)*. |
| 0xc | `mFrame` | `f32` |  | How long the scale change takes, in frames: 0, 15, 30, 60 *(inferred from the name)*. |
| 0x10 | `mScale` | `MtVector3` | 16 | The joint's target scale, x, y, z *(inferred from the name)*. |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cEmScaleTable::MyDTI::newInstance` (`rEmScaleTable/rEmScaleTable.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rEmScaleTable/rEmScaleTable.cpp`)
- `getDataNum` (`rEmScaleTable/rEmScaleTable.cpp`)
- `load` (`rEmScaleTable/rEmScaleTable.cpp`)
- `loadCore` (`rEmScaleTable/rEmScaleTable.cpp`)
- `rEmScaleTable::loadData` (`rEmScaleTable/rEmScaleTable.cpp`)
- `save` (`derived/rEmScaleTable.save.cpp`)
- `~rTbl2` (`rEmScaleTable/rEmScaleTable.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rEmScaleTable`](../../resource-classes/game-data-tables/rEmScaleTable.md)

<!-- data-model:generated end -->
