# `cAreaMasterRankData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAreaMasterRankData : cUIResource : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAreaMasterSpotData.h` |
| Reached from | [`rAreaMasterRankData`](../../resource-classes/gui-and-text/rAreaMasterRankData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMsgGroupSerial` | `u32` |  | The area master's talk when the rank is reached, a `cMsgGroup::mGroupSerial` of the master NPC's `.mss` (the extractor's lookup through the area's NPC). *(inferred)* |
| 0xc | `mPoint` | `u32` |  | The area points needed for the rank (100 for the first rank of `am_rank_01.amr`). *(inferred: the name)* |
| 0x10 | `mBonusType` | `u8` |  | The bonus the rank gives (ddon-extractor's names: 1 `NEW_POWERFUL_ENEMY`, 3 `SUPPORT_GOODS`). *(inferred)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAreaMasterRankData` records: 255 records in 17 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mMsgGroupSerial` | 0x8 | 255 | 251 | `0` | `16835` | `0` (5), `13814` (1), `13816` (1) |
| `mPoint` | 0xc | 255 | 20 | `0` | `12000` | `0` (116), `5000` (20), `2000` (19) |
| `mBonusType` | 0x10 | 255 | 5 | `1` | `6` | `2` (92), `1` (90), `3` (67) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cAreaMasterRankData::MyDTI::newInstance` (`shared/rAreaMasterSpotData.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`shared/rAreaMasterSpotData.cpp`)
- `getDataNum` (`shared/rAreaMasterSpotData.cpp`)
- `load` (`shared/rAreaMasterSpotData.cpp`)
- `loadCore` (`shared/rAreaMasterSpotData.cpp`)
- `rAreaMasterRankData::loadData` (`shared/rAreaMasterSpotData.cpp`)
- `save` (`derived/rAreaMasterRankData.save.cpp`)
- `~rTbl2` (`shared/rAreaMasterSpotData.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource: [`rAreaMasterRankData`](../../resource-classes/gui-and-text/rAreaMasterRankData.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).
