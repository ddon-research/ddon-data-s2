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
| 0x8 | `mJobId` | `u32` |  | The job, 1 to 10 (1 Fighter, 2 Seeker, 3 Hunter, 4 Priest, 5 Shield Sage, 6 Sorcerer, 7 Warrior, 8 Element Archer). *(names: the job GMD through ddon-extractor)* |
| 0xc | `mStartJobLevel` | `u32` |  | The job level from which the master can be met: 18 for every job. *(inferred: the field name)* |
| 0x10 | `mFirstTalkGrpSerial` | `u32` |  | The talk group of the first meeting, 13960 up. *(inferred: the field name)* |
| 0x14 | `mTraningTalkGrpSerial` | `u32` |  | The talk group of the training. *(inferred: the field name; `Traning` is DWARF's spelling)* |
| 0x18 | `mFirstOrderTalkGrpSerial` | `u32` |  | The talk group of the first order; 0 for four jobs. *(inferred: the field name)* |
| 0x1c | `mJobTutorialQuestId` | `u32` |  | The job's tactics trial quest (60000003: "Fighter Tactics Trial: A Stubborn Shield"). *(names: the quest list through ddon-extractor)* |
| 0x20 | `mJobMasterTutorialQuestId` | `u32` |  | The quest that leads to the master (60000050: "Seeking the Master: Fighter"). *(names: the quest list through ddon-extractor)* |
| 0x24 | `mAreaId` | `u32` |  | The area the master stands in (1: Hidell Plains; 3: Mysree Forest). *(names: the area GMD through ddon-extractor)* |
| 0x28 | `mAreaRank` | `u32` |  | The area rank needed: 0, 3, 5 or 6. *(inferred: the field name)* |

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
