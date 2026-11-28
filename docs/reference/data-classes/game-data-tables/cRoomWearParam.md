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
| 0x8 | `mItem` | `u32` |  | The room-wear item (16122: "Arisen's Loungewear (Type 1)"; also Servant's Bathing Clothes, Sleepwear and Loungewear). *(names: the item list)* |
| 0xc | `mType` | `u32` |  | Who wears it where, `TYPE_PL_ROOM` 0, `TYPE_PAWN_ROOM` 1, `TYPE_PAWN_SLEEP` 2, `TYPE_PAWN_BATH` 3. *(names: the enum through ddon-extractor)* |
| 0x10 | `mAH_M` | `u16` |  | The male body's helm (`ARMOR_HELM`), an item id; 0 in every record. *(the item list: the slot codes match the items' equipment categories)* |
| 0x12 | `mAB_M` | `u16` |  | The male body's body armour (`ARMOR_BODY`), an item id (656: Huntsman Jacket; 12741: Scholarly Coat). *(names: the item list)* |
| 0x14 | `mWB_M` | `u16` |  | The male body's clothing top (`WEAR_BODY`; 988: Endowed Vest). *(names: the item list)* |
| 0x16 | `mAA_M` | `u16` |  | The male body's arm armour (`ARMOR_ARM`; 815: Mystic Bangles). *(names: the item list)* |
| 0x18 | `mAL_M` | `u16` |  | The male body's leg armour (`ARMOR_LEG`; 446: Leather Bottoms). *(names: the item list)* |
| 0x1a | `mWL_M` | `u16` |  | The male body's clothing bottom (`WEAR_LEG`; 13128: Moroni Hose). *(names: the item list)* |
| 0x1c | `mAC_M` | `u16` |  | The male body's accessory (`ACCESSORY`); 0 in every record. *(the slot code)* |
| 0x1e | `mAH_W` | `u16` |  | The female body's helm; 0 in every record. *(the slot code)* |
| 0x20 | `mAB_W` | `u16` |  | The female body's body armour (8233: Graceful Coat). *(names: the item list)* |
| 0x22 | `mWB_W` | `u16` |  | The female body's clothing top. *(the slot code)* |
| 0x24 | `mAA_W` | `u16` |  | The female body's arm armour (813: Charm Bangles). *(names: the item list)* |
| 0x26 | `mAL_W` | `u16` |  | The female body's leg armour (963: Combat Bottoms). *(names: the item list)* |
| 0x28 | `mWL_W` | `u16` |  | The female body's clothing bottom (1005: Rival Pants). *(names: the item list)* |
| 0x2a | `mAC_W` | `u16` |  | The female body's accessory; 0 in every record. *(the slot code)* |

## Enums

### `cRoomWearParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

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
