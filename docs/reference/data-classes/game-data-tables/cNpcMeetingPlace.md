# `cNpcMeetingPlace`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cNpcMeetingPlace : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcMeetingPlace.h` |
| Reached from | [`rNpcMeetingPlace`](../../resource-classes/game-data-tables/rNpcMeetingPlace.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNpcId` | `u32` |  | The NPC (1027 Alan, 1035 Zerkin, 1017 Logan, ...). *(names: the NPC GMD through ddon-extractor)* |
| 0xc | `mStageNo` | `s32` |  | The stage where the NPC is met (200 The White Dragon Temple, 203 Cave Harbor, 210 Clan Hall, 930 Dana Centrum). *(names: the stage list)* |
| 0x10 | `mStartPosNo` | `u32` |  | The start position in that stage. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cNpcMeetingPlace` records: 13 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNpcId` | 0x8 | 13 | 13 | `503` | `2513` | `1013` (1), `1016` (1), `1017` (1) |
| `mStageNo` | 0xc | 13 | 4 | `200` | `930` | `200` (8), `203` (2), `930` (2) |
| `mStartPosNo` | 0x10 | 13 | 12 | `1` | `71` | `6` (2), `1` (1), `2` (1) |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cNpcMeetingPlace::MyDTI::newInstance` (`rNpcMeetingPlace/rNpcMeetingPlace.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rNpcMeetingPlace/rNpcMeetingPlace.cpp`)
- `getDataNum` (`rNpcMeetingPlace/rNpcMeetingPlace.cpp`)
- `load` (`rNpcMeetingPlace/rNpcMeetingPlace.cpp`)
- `loadCore` (`rNpcMeetingPlace/rNpcMeetingPlace.cpp`)
- `rNpcMeetingPlace::loadData` (`rNpcMeetingPlace/rNpcMeetingPlace.cpp`)
- `sNpcManager::getMeetingPlace` (`rLayout/sNpcManager.cpp`)
- `sQuestManagerExt::getEndContentEntryStage` (`shared/sQuestManagerExt.cpp`)
- `sQuestManagerExt::getEndContentEntryStartPos` (`shared/sQuestManagerExt.cpp`)
- `save` (`derived/rNpcMeetingPlace.save.cpp`)
- `~rTbl2` (`rNpcMeetingPlace/rNpcMeetingPlace.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rNpcMeetingPlace`](../../resource-classes/game-data-tables/rNpcMeetingPlace.md)

<!-- data-model:generated end -->
