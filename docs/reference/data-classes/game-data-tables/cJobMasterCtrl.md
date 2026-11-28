# `cJobMasterCtrl`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cJobMasterCtrl : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJobMasterCtrl.h` |
| Reached from | [`rJobMasterCtrl`](../../resource-classes/game-data-tables/rJobMasterCtrl.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJobId` | `u32` |  |  |
| 0xc | `mStartJobLevel` | `u32` |  |  |
| 0x10 | `mFirstTalkGrpSerial` | `u32` |  |  |
| 0x14 | `mTraningTalkGrpSerial` | `u32` |  |  |
| 0x18 | `mFirstOrderTalkGrpSerial` | `u32` |  |  |
| 0x1c | `mJobTutorialQuestId` | `u32` |  |  |
| 0x20 | `mJobMasterTutorialQuestId` | `u32` |  |  |
| 0x24 | `mAreaId` | `u32` |  |  |
| 0x28 | `mAreaRank` | `u32` |  |  |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cJobMasterCtrl::MyDTI::newInstance` (`rJobMasterCtrl/rJobMasterCtrl.cpp`)
- `cQuestResourceManager::getJobMasterCtrlData` (`shared/cQuestResourceManager.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rJobMasterCtrl/rJobMasterCtrl.cpp`)
- `getDataNum` (`rJobMasterCtrl/rJobMasterCtrl.cpp`)
- `load` (`rJobMasterCtrl/rJobMasterCtrl.cpp`)
- `loadCore` (`rJobMasterCtrl/rJobMasterCtrl.cpp`)
- `rJobMasterCtrl::loadData` (`rJobMasterCtrl/rJobMasterCtrl.cpp`)
- `rJobMasterCtrl::saveData` (`rJobMasterCtrl/rJobMasterCtrl.cpp`)
- `sQuestManagerExt::getJobMasterCtrlData` (`shared/sQuestManagerExt.cpp`)
- `save` (`derived/rJobMasterCtrl.save.cpp`)
- `~rTbl2` (`rJobMasterCtrl/rJobMasterCtrl.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rJobMasterCtrl`](../../resource-classes/game-data-tables/rJobMasterCtrl.md)

<!-- data-model:generated end -->
