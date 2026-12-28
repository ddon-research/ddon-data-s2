# `cAchievementData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAchievementData : cUIResource : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rAchievement.h` |
| Reached from | [`rAchievement`](../../resource-classes/gui-and-text/rAchievement.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mID` | `u32` |  | The achievement's id, by which `sGUIExt::getAchievementData` finds the record (450 for "The Slumbering God", the first of 1,318 in `achievement.acv`). |
| 0xc | `mTargetNum` | `u32` |  | How many times the condition must be met (1 for a quest clear); the list of achievements shows the progress against it (`uGUIAchievement::createList`). |
| 0x10 | `mMessageIndex` | `u32` |  | The achievement's texts: the same message index into `achievement_name.gmd` (its name) and `achievement_info.gmd` (its condition, such as "Clear quest …"), through the extractor's lookup. *(inferred)* |
| 0x14 | `mCategory` | `u8` |  | The category, the `ACHIEVEMENT_CATEGORY_<n>` key of `achievement_category.gmd`: 1 is "Adventure". The list screen takes 1 to 5 as adventure, battle, growth, collecting and other (`uGUIAchievement::createList`). |
| 0x15 | `mTrophy` | `u8` |  | The trophy grade (4 in the first rows), which picks the trophy's picture in the list (`uGUIAchievement::createList`). |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cAchievementData` records: 1,318 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mID` | 0x8 | 1,318 | 1,318 | `450` | `2548` | `1000` (1), `1001` (1), `1002` (1) |
| `mTargetNum` | 0xc | 1,318 | 94 | `1` | `100000` | `100` (102), `10` (84), `50` (81) |
| `mMessageIndex` | 0x10 | 1,318 | 1,318 | `0` | `1317` | `0` (1), `1` (1), `10` (1) |
| `mCategory` | 0x14 | 1,318 | 5 | `1` | `5` | `5` (825), `2` (280), `3` (98) |
| `mTrophy` | 0x15 | 1,318 | 4 | `0` | `4` | `0` (790), `4` (232), `2` (162) |

## Where the code reads it

- `cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_COMPLETE_NTC` (`recompilation/src/DD_ONLINE/prog/cNetGameServer.cpp`)
- `rAchievement::loadData` (`recompilation/src/DD_ONLINE/prog/rAchievement.cpp`)
- `sGUIExt::getAchievementData` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rAchievement`, which the export leaves out
- `uGUIAchievement::createList` (`recompilation/src/DD_ONLINE/prog/uGUIAchievement.cpp`)
- `uGUIArisenCardPop::initAchieveList` (`recompilation/src/DD_ONLINE/prog/uGUIArisenCardPop.cpp`)

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource class: [`rAchievement`](../../resource-classes/gui-and-text/rAchievement.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Achievements, stamps and rankings](../../../explanation/features/achievements.md).

## Sample

A file of [`rAchievement`](../../resource-classes/gui-and-text/rAchievement.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/ui/00_param/achievement.acv.json`](/client/02030004-v2/ui/gui_cmn/ui/00_param/achievement.acv.json).
