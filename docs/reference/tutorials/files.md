# Tutorial guide files

Every loose file of the guide classes in the client's raw tree (`nativePC/rom/`, build 02030004), by path pattern (digits folded to `N`), and the counts over their contents ([Tutorials and guides](../../explanation/features/tutorials.md)).

Generated from the client's files; do not edit by hand.

## By class and path

<!-- feature:tutorials-files begin -->
| Class | Extension | Loose files | Path pattern | Files |
| --- | --- | --- | --- | --- |
| rTutorialList | `.tlt` | 1 | `tutorial_guide/ui/NN_param/tutorial_guide/tutorial_guide_list.tlt` | 1 |
| rTutorialDialogMessage | `.tdm` | 174 | `tguide/tutorial_guide_NNN/ui/NN_param/tutorial_guide/tutorial_guide_NNN.tdm` | 131 |
|  |  |  | `tguide/tutorial_guide_NN/ui/NN_param/tutorial_guide/tutorial_guide_NN.tdm` | 42 |
|  |  |  | `tguide/tutorial_guide_N/ui/NN_param/tutorial_guide/tutorial_guide_N.tdm` | 1 |
| rSituationMsgCtrl | `.smc` | 577 | `npc/nNNNN/ui/NN_message/npc/base/nNNNN.smc` | 553 |
|  |  |  | `clankyoten/ui/NN_message/pawn/clan/ppmNNN.smc` | 8 |
|  |  |  | `clankyoten/ui/NN_message/pawn/clan/ppoNNN.smc` | 8 |
|  |  |  | `npc/npc_common/ui/NN_message/pawn/pNNNN.smc` | 8 |
<!-- feature:tutorials-files end -->

## The guides

| Measure | Count |
| --- | --- |
| Nodes in `tutorial_guide_list.tlt` | 174, `mId` 8 to 337 |
| Guide archives `tguide/tutorial_guide_<n>.arc` | 174 |
| Page files `.tdm` that match a node | 174 of 174 |
| Pages | 380: 43 files of 1 page, 82 of 2, 32 of 3, 11 of 4, 4 of 5, 1 of 6, 1 of 7 |
| Different images | 243 |
| Different opening [quests](../glossary.md#quest) | 74 |

By category (`mCategory`; the names are the extractor's, from the category message package):

| Category | Name | Guides |
| --- | --- | --- |
| 0 | The Arisen | 19 |
| 1 | Adventuring Basics | 23 |
| 2 | Job Roles | 33 |
| 3 | About Quests | 13 |
| 4 | Establishments and Locations | 30 |
| 5 | Menu Functions | 12 |
| 6 | [Pawns](../glossary.md#pawn) | 9 |
| 7 | Crafting Basics | 5 |
| 8 | Dungeons | 23 |
| 9 | Scenarios | 7 |

By the opening quest's first four places ([quest numbers](../quests/numbers.md)):

| Prefix | Guides |
| --- | --- |
| `0000` | 52 |
| `0002` | 19 |
| `5020` | 4 |
| `6000` | 61 |
| `6001`, `6002`, `6003`, `6004`, `6005` | 2, 2, 3, 2, 2 |
| `6020` | 14 |
| `6021` | 1 |
| `9000` | 8 |
| `9002` | 4 |

## The situation talk

| Measure | Count |
| --- | --- |
| `.smc` files | 577 |
| `cSituationData` records | 3,987 |
| With a start quest; with an end quest | 461; 461 |
| Their quests by first four places | `0000` 234, `0002` 227 (start and end alike) |
| `mIsStartQuestIdStart` true; `mIsEndQuestIdStart` true | 42; 53 |

## Enums

<!-- feature:tutorials-enums begin -->
### `sTutorialGuide::cOpenGuideNo::(unnamed)`

Declared in `sTutorialGuide.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RNO_ARC_LOAD_WAIT` | 0 | 0 |  |
| `RNO_WAIT` | 1 | 12 | `sItemManager::addDropItemsFunc`, `sItemManager::addGatheringItemsFunc`, `sItemManager::deliverItemFunc` |
| `RNO_NUM` | 2 | 0 |  |
<!-- feature:tutorials-enums end -->
