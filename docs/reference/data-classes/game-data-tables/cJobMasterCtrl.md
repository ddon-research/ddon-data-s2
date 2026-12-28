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
| 0x28 | `mAreaRank` | `u32` |  | The area rank needed (`cSeedGameSvConnection::OnPacket_S2C_AREA_RANK_UP_RES`): 0 (none), 3, 5 or 6. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cJobMasterCtrl` records: 10 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJobId` | 0x8 | 10 | 10 | `1` | `10` | `1` (1), `10` (1), `2` (1) |
| `mStartJobLevel` | 0xc | 10 | 1 | `18` | `18` | `18` (10) |
| `mFirstTalkGrpSerial` | 0x10 | 10 | 10 | `13960` | `16886` | `13960` (1), `13961` (1), `13962` (1) |
| `mTraningTalkGrpSerial` | 0x14 | 10 | 10 | `14055` | `16888` | `14055` (1), `14057` (1), `14059` (1) |
| `mFirstOrderTalkGrpSerial` | 0x18 | 10 | 7 | `0` | `16889` | `0` (4), `14062` (1), `14065` (1) |
| `mJobTutorialQuestId` | 0x1c | 10 | 10 | `60000003` | `60200050` | `60000003` (1), `60000004` (1), `60000005` (1) |
| `mJobMasterTutorialQuestId` | 0x20 | 10 | 10 | `60000050` | `60200051` | `60000050` (1), `60000051` (1), `60000052` (1) |
| `mAreaId` | 0x24 | 10 | 9 | `1` | `15` | `3` (2), `1` (1), `11` (1) |
| `mAreaRank` | 0x28 | 10 | 4 | `0` | `6` | `0` (5), `5` (3), `3` (1) |

## Where the code reads it

- `cQuestResourceManager::getJobMasterCtrlData` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `cSeedGameSvConnection::OnPacket_S2C_AREA_RANK_UP_RES` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `rJobMasterCtrl::loadData` (`recompilation/src/DD_ONLINE/prog/rJobMasterCtrl.cpp`)
- `rJobMasterCtrl::saveData` (`recompilation/src/DD_ONLINE/prog/rJobMasterCtrl.cpp`)
- `sNpcManager::getJobMasterState` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- `sQuestManagerExt::getJobMasterCtrlData` (`recompilation/src/DD_ONLINE/prog/sQuestManagerExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJobMasterCtrl`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rJobMasterCtrl`](../../resource-classes/game-data-tables/rJobMasterCtrl.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

## Sample

A file of [`rJobMasterCtrl`](../../resource-classes/game-data-tables/rJobMasterCtrl.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/etc/jobMasterCtrl.jmc.json`](/client/02030004-v2/game_common/etc/jobMasterCtrl.jmc.json).
