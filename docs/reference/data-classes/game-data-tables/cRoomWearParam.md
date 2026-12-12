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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cRoomWearParam` records: 14 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mItem` | 0x8 | 14 | 13 | `0` | `16133` | `0` (2), `16122` (1), `16123` (1) |
| `mType` | 0xc | 14 | 4 | `0` | `3` | `2` (4), `3` (4), `0` (3) |
| `mAH_M` | 0x10 | 14 | 1 | `0` | `0` | `0` (14) |
| `mAB_M` | 0x12 | 14 | 10 | `0` | `12741` (Scholarly Coat) | `0` (5), `12691` (Jacket of Integrity) (1), `12741` (Scholarly Coat) (1) |
| `mWB_M` | 0x14 | 14 | 9 | `0` | `13098` | `0` (5), `988` (2), `13078` (1) |
| `mAA_M` | 0x16 | 14 | 2 | `0` | `815` | `0` (13), `815` (1) |
| `mAL_M` | 0x18 | 14 | 11 | `0` | `12948` | `0` (2), `446` (2), `465` (2) |
| `mWL_M` | 0x1a | 14 | 11 | `0` | `15524` | `0` (2), `1006` (2), `13128` (2) |
| `mAC_M` | 0x1c | 14 | 1 | `0` | `0` | `0` (14) |
| `mAH_W` | 0x1e | 14 | 1 | `0` | `0` | `0` (14) |
| `mAB_W` | 0x20 | 14 | 10 | `0` | `10421` | `0` (5), `10421` (1), `492` (1) |
| `mWB_W` | 0x22 | 14 | 12 | `0` | `13083` | `0` (3), `13083` (1), `499` (1) |
| `mAA_W` | 0x24 | 14 | 3 | `0` | `813` | `0` (12), `812` (1), `813` (1) |
| `mAL_W` | 0x26 | 14 | 7 | `0` | `9714` | `0` (7), `465` (2), `809` (1) |
| `mWL_W` | 0x28 | 14 | 7 | `0` | `8763` | `0` (4), `1005` (2), `8723` (2) |
| `mAC_W` | 0x2a | 14 | 1 | `0` | `0` | `0` (14) |

The names come from the game's message files (`item_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `rRoomWearParam::loadData` (`recompilation/src/DD_ONLINE/prog/rRoomWearParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rRoomWearParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rRoomWearParam`](../../resource-classes/game-data-tables/rRoomWearParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [My Room](../../../explanation/features/my-room.md).

## Sample

A file of [`rRoomWearParam`](../../resource-classes/game-data-tables/rRoomWearParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/etc/npc/roomwear.rwr.json`](/client/02030004-v2/MyRoom/etc/npc/roomwear.rwr.json).
