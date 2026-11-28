# `cRoomWearParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cRoomWearParam : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rRoomWearParam.h` |
| Reached from | [`rRoomWearParam`](../../resource-classes/game-data-tables/rRoomWearParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mItem` | `u32` |  |  |
| 0xc | `mType` | `u32` |  |  |
| 0x10 | `mAH_M` | `u16` |  |  |
| 0x12 | `mAB_M` | `u16` |  |  |
| 0x14 | `mWB_M` | `u16` |  |  |
| 0x16 | `mAA_M` | `u16` |  |  |
| 0x18 | `mAL_M` | `u16` |  |  |
| 0x1a | `mWL_M` | `u16` |  |  |
| 0x1c | `mAC_M` | `u16` |  |  |
| 0x1e | `mAH_W` | `u16` |  |  |
| 0x20 | `mAB_W` | `u16` |  |  |
| 0x22 | `mWB_W` | `u16` |  |  |
| 0x24 | `mAA_W` | `u16` |  |  |
| 0x26 | `mAL_W` | `u16` |  |  |
| 0x28 | `mWL_W` | `u16` |  |  |
| 0x2a | `mAC_W` | `u16` |  |  |

## Enums

### `cRoomWearParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cRoomWearParam::MyDTI::newInstance` (`rRoomWearParam/rRoomWearParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rRoomWearParam/rRoomWearParam.cpp`)
- `getDataNum` (`rRoomWearParam/rRoomWearParam.cpp`)
- `load` (`rRoomWearParam/rRoomWearParam.cpp`)
- `loadCore` (`rRoomWearParam/rRoomWearParam.cpp`)
- `rRoomWearParam::loadData` (`rRoomWearParam/rRoomWearParam.cpp`)
- `save` (`derived/rRoomWearParam.save.cpp`)
- `~rTbl2` (`rRoomWearParam/rRoomWearParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rRoomWearParam`](../../resource-classes/game-data-tables/rRoomWearParam.md)

<!-- data-model:generated end -->
