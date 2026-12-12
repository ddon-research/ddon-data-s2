# `cAchievementHeaderData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAchievementHeaderData : cUIResource : MtObject` |
| Size | 16 bytes (0x10), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAchievement.h` |
| Reached from | [`rAchievementHeader`](../../resource-classes/gui-and-text/rAchievementHeader.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mNum` | `u32` |  | A number of achievements, one row per group (45, 280, … in `AchievementTotalInfo.ach`). *(inferred: the name and the file name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAchievementHeaderData` records: 10 records in 2 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mNum` | 0x8 | 10 | 5 | `35` | `280` | `280` (2), `35` (2), `45` (2) |

## Where the code reads it

- `rAchievementHeader::loadData` (`recompilation/src/DD_ONLINE/prog/rAchievement.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAchievementHeader`, which the export leaves out

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource class: [`rAchievementHeader`](../../resource-classes/gui-and-text/rAchievementHeader.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Achievements, stamps and rankings](../../../explanation/features/achievements.md).

## Sample

A file of [`rAchievementHeader`](../../resource-classes/gui-and-text/rAchievementHeader.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIArisenCard/ui/00_param/AchievementTotalInfo.ach.json`](/client/02030004-v2/ui/uGUIArisenCard/ui/00_param/AchievementTotalInfo.ach.json).
