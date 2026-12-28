# `cQuestHistoryData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cQuestHistoryData : cUIResource : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rQuestHistoryData.h` |
| Reached from | [`rQuestHistoryData`](../../resource-classes/gui-and-text/rQuestHistoryData.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mQuestId` | `u32` |  | The quest, whose name is the first message of `quest/q<id>/…/q<id>_00.gmd` (1 is "Resolutions and Omens"). *(inferred: the extractor's lookup)* |
| 0xc | `mImageId` | `u16` |  | The history picture. *(inferred: the name)* |
| 0xe | `mSortId` | `u16` |  | The quest's place in the history. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cQuestHistoryData` records: 54 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mQuestId` | 0x8 | 54 | 54 | `1` | `20250` | `1` (1), `10` (1), `11` (1) |
| `mImageId` | 0xc | 54 | 30 | `0` | `29` | `0` (25), `1` (1), `10` (1) |
| `mSortId` | 0xe | 54 | 54 | `1` | `54` | `1` (1), `10` (1), `11` (1) |

## Where the code reads it

- `rQuestHistoryData::loadData` (`recompilation/src/DD_ONLINE/prog/rQuestHistoryData.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rQuestHistoryData`, which the export leaves out
- `uGUIQuestHistory::createList` (`recompilation/src/DD_ONLINE/prog/uGUIQuestHistory.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource class: [`rQuestHistoryData`](../../resource-classes/gui-and-text/rQuestHistoryData.md)

<!-- data-model:generated end -->

## Sample

A file of [`rQuestHistoryData`](../../resource-classes/gui-and-text/rQuestHistoryData.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/history/history_data_001/ui/00_param/history/quest_history_001.qhd.json`](/client/02030004-v2/ui/history/history_data_001/ui/00_param/history/quest_history_001.qhd.json).
