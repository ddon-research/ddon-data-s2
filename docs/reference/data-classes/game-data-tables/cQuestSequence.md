# `cQuestSequence`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cQuestSequence : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestSequenceList.h` |
| Reached from | [`rQuestSequenceList`](../../resource-classes/game-data-tables/rQuestSequenceList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mSeqNo` | `u32` |  | The quest's place in the order, 0 to 330. *(values)* |
| 0xc | `mQstId` | `u32` |  | The quest ("Resolutions and Omens", "The Slumbering God", ...). *(names: the quest list through ddon-extractor)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cQuestSequence` records: 331 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mSeqNo` | 0x8 | 331 | 331 | `0` | `330` | `0` (1), `1` (1), `10` (1) |
| `mQstId` | 0xc | 331 | 331 | `1` | `90020401` | `1` (1), `10` (1), `11` (1) |

## Where the code reads it

- `cQuestResourceManager::getQuestSequence` (`recompilation/src/DD_ONLINE/prog/cQuestResourceManager.cpp`)
- `rQuestSequenceList::loadData` (`recompilation/src/DD_ONLINE/prog/rQuestSequenceList.cpp`)
- `rQuestSequenceList::saveData` (`recompilation/src/DD_ONLINE/prog/rQuestSequenceList.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rQuestSequenceList`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rQuestSequenceList`](../../resource-classes/game-data-tables/rQuestSequenceList.md)

<!-- data-model:generated end -->

## Sample

A file of [`rQuestSequenceList`](../../resource-classes/game-data-tables/rQuestSequenceList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/quest/QuestSequence.qsq.json`](/client/02030004-v2/game_common/quest/QuestSequence.qsq.json).
