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
