# Achievements, stamps and rankings

How the client keeps a character's achievements, its daily login stamps and the rankings: the achievement table it loads at start, the counts its Arisen card shows, and the [packets](../../reference/glossary.md#packet) that carry the progress. The client holds the table of what can be achieved and how it is named; the server holds what a character has achieved and every reward. For readers who know the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The achievement units of the reconstruction (every class whose unit names an achievement, a trophy, a stamp, a ranking, the login bonus or the Arisen card, and the methods of `cNetGameServer` and its connection that do) hold 641 methods with code in 30 classes: 396 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 245 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered). `uGUIArisenCard` has 87 (40 rendered), `uGUIRankingBoard` 57 (28), `uGUIArisenCardPop` 51 (34), `cNetGameServer`'s achievement and ranking methods 34 (22) and `uGUILoginBonus` 32 (16). The table's code is rendered (`rAchievement` and `rAchievementHeader`, 5 of 5 each; `sGUIExt::getAchievementName`, proven; `getAchievementData`, approximate, and found equivalent to the ELF's code), the loader is a stub (`sGUIExt::loadResidentResource`, read here through [IDA](../../reference/glossary.md#ida)'s cross-references to its strings).

## At a glance

| | Client side (files) | Server side (packets) |
| --- | --- | --- |
| Which achievements exist: id, target, category, trophy, name | [rAchievement](../../reference/resource-classes/gui-and-text/rAchievement.md) (`achievement.acv`, 1,318 records), the names in `RES_ID_ACHIEVEMENT_NAME_GMD` | |
| How many each category counts on the Arisen card | [rAchievementHeader](../../reference/resource-classes/gui-and-text/rAchievementHeader.md) (`AchievementTotalInfo.ach`, twice) | |
| What a character has achieved, how far it is | | `S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES` (`CDataAchievementProgress`), `S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC` (`CDataAchieveCategoryStatus`), `S2C_ACHIEVEMENT_COMPLETE_NTC` |
| The rewards: which, how far, received or not | | `ACHIEVEMENT_GET_REWARD_LIST_RES`, `GET_RECEIVABLE_REWARD_LIST_RES`, `GET_FURNITURE_REWARD_LIST_RES`, `REWARD_RECEIVE_RES` |
| The login stamps and their bonuses | the menu (`RES_ID_LOGINBONUS_GUI`, `RES_ID_STAMPBONUS_GMD`) | `S2C_STAMP_BONUS_CHECK_RES`, `GET_LIST_RES` (`CDataStampBonusDaily`, `CDataStampBonusTotal`) |
| The rankings: boards, ranks, scores | the menu (`uGUIRankingBoard`) | `S2C_RANKING_BOARD_LIST_RES` (`CDataRankingBoard`), `RANKING_DATA_RANK_RES` (`CDataRankingData`) |
| Capcom's site's trophies (CAPLINK) | the menus `uGUICaplinkTrophyTop`, `List`, `Receive` | `S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC`, `GET_CAPLINK_ACHIEVE_REWARD_RES` |

So the client names and sorts achievements and draws the progress, and the server counts: it says how far each one is, when it completes, and what it gives. The ELF holds no server code: everything said of the server is *[inferred](../../reference/glossary.md#inferred)* from the packets' fields and what the client does with them.

## The construction

The achievements rest on one table the client loads at start, the counts the Arisen card shows, and the platform's own achievement layers beside them. This section describes each.

The list of achievements is one table, **`rAchievement : rTbl2<cAchievementData>`** (`rAchievement.h`), and it belongs to the GUI system, which keeps it as `sGUIExt::mpAchievement`. It is loaded at start with the GUI's other resident resources, in `sGUIExt::loadResidentResource`; that body is a stub, but IDA's cross-references put the table's search id, `RES_ID_ACHIEVEMENT_ACV`, and its name package's, `RES_ID_ACHIEVEMENT_NAME_GMD`, in that function. Each record is a **`cAchievementData : cUIResource`**: its id (`mID : u32`), the count the player must reach (`mTargetNum : u32`), its message (`mMessageIndex : u32`), its category (`mCategory : u8`) and the platform trophy it grants (`mTrophy : u8`). The table declares `DATA_VERSION = 2`.

Two functions show how the rest of the client finds an achievement. **`sGUIExt::getAchievementData(achievement_id)`**, an [approximate body](../../reference/glossary.md#approximate-body) (code rendered from the machine code by a rule that does not prove it) that the check against the ELF's code finds equivalent, walks the table from the start and returns the record whose `mID` equals the id, or null. So an achievement id is a key, not an index. **`getAchievementName(achievement_id)`**, a proven body, is `GetMsgFromIndexName(mpMsgAchievementName, "ACHIEVEMENT_NAME_%d", achievement_id)`: the name is the message named after the id.

The totals per category come from a second table, **`rAchievementHeader : rTbl2<cAchievementHeaderData>`**, which holds one `mNum : u32` per category (`DATA_VERSION = 3`). It is read by the screens that show it, not at start: `uGUIArisenCardPop::loadResource` (rendered) loads it as `RES_ID_ACHIEVEMENTTOTALINFO_ACH` into `mpAchieveRes`, together with the categories' names, `RES_ID_ACHIEVEMENT_CATEGORY_GMD`, and `uGUIArisenCard` loads its own copy into its own `mpAchieveRes` the same way.

Those screens are the Arisen card. **`uGUIArisenCard`** is the character's card, with the skills and abilities, the play history (`mHistoryList[17]`) and a page of achievements (`mpAchieveName`); **`uGUIArisenCardPop`** and **`uGUIArisenCardPopPawn`** are its pop-ups for another player and for a [pawn](../../reference/glossary.md#pawn). Two more screens show related counts. **`uGUILoginBonus`** is the stamp card, with a row of eight consecutive days and a row of ten cumulative stamps (`mListSeqIcon[8]`, `SEQ_LIST_NUM = 8`; `mListCumIcon[10]`, `CUM_LIST_NUM = 10`) *(inferred from the names; the packet's `CDataStampBonusDaily` and `CDataStampBonusTotal` are the two)*. **`uGUIRankingBoard`** shows the ranking boards (`cListInfo::mRegisterdNum`) and a board's ranks (`cRankingInfo::mRank`, with `stMyRanking` for the player's own).

Beside the game's own achievements run the platform's. The layers `MtNetAchievement` and `MtNetRanking` of the [MT](../../reference/glossary.md#mt) framework, and `nNetwork` and `nCaplink` (`cCaplinkContentAchievementGet`, `...ListGet`, `...RelationGet`), carry the console's achievements and those of Capcom's site. They are a separate route from the game server's packets *(inferred from the namespaces; a grouping by class name puts them with the feature)*.

Grouped by class name, the feature has 9 classes and 3 resource classes (`rAchievement`, `rAchievementHeader`, [`rEvaluationTable`](../../reference/resource-classes/game-data-tables/rEvaluationTable.md)); `rEvaluationTable` is the enemies' evaluation table (`cEvaluation`, the hate of `uDDOModel`s), not an achievement, and this page leaves it out. Of its packets this page keeps 23 packets (19 [S2C](../../reference/glossary.md#packet-direction), 4 C2S) ([the table](../../reference/achievements/tables.md)).

## How an achievement advances

This section follows an achievement from the player's first step towards it to its reward, and then the stamps and rankings that work the same way.

```mermaid
--8<-- "diagrams/feature-achievements-life.mmd"
```

1. **The table.** At start `sGUIExt::loadResidentResource` loads `achievement.acv` from `gui_cmn` and the names; every later lookup goes by id through `getAchievementData` and `getAchievementName`.
2. **The counts.** When the card opens, `uGUIArisenCard` or `uGUIArisenCardPop` loads `AchievementTotalInfo.ach`, which gives each of the five categories its total, and the server's `S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC` gives the character's: `m_AchieveCategoryStatusList : CDataAchieveCategoryStatus[]`, each `m_ucCategoryID`, `m_usAchieveNum` (achieved) and `m_usTargetNum` *(that the card shows achieved against the header's total is inferred from the members)*.
3. **The progress.** `S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES` lists `CDataAchievementProgress`: `m_AchieveIdenfier` (`CDataAchievementIdentifier`: `m_unUid`, `m_unIndex`), `m_unCurrentNum`, `m_unSeqence` and `m_llCompleteDate`. The table's `mTargetNum` is what `m_unCurrentNum` climbs to *(inferred)*; the only achievement packet the client sends is the CAPLINK reward request (`C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ`), so the counts come from what the server already sees, such as `C2S_ENEMY_KILL_REQ` *(inferred)*.
4. **Completion.** `S2C_ACHIEVEMENT_COMPLETE_NTC` carries `m_AchievementIdList`, the ids just completed; the client names them with `getAchievementName` (`sGUIExt::INFO_FLAG_ACHIEVE_GET` 20 and `INFO_FLAG_ACHIEVE_UNLOCK` 21 are the GUI's notice flags).
5. **Rewards.** The rewards are counted on their own: `CDataAchievementRewardProgress` (`m_unRewardId`, `m_unCurrentNum`, `m_unTargetNum`, `m_bIsRecieved`), the furniture rewards (`CDataAchievementFurnitureReward`: `m_unFurnitureItemId`, the achievement that gives it, `m_bIsRecieved`), `ACHIEVEMENT_RECEIVABLE_REWARD_NTC` when one is ready and `REWARD_RECEIVE_RES` when it is taken (`CDataAchieveRewardCommon`: `m_ucType`, `m_unRewardId`). Which item a reward is, is the server's.

### Stamps and rankings

- **The login stamps:** `S2C_STAMP_BONUS_CHECK_RES` says whether today's bonuses are due (`m_usTotalStampNum`, `m_ucisRecieveBonusDaily`, `m_ucisRecieveBonusTotal`); `GET_LIST_RES` sends the two rows (`m_StampBonusDaily`, `m_StampBonusTotal`: per day a list of `CDataStampBonus`, `m_unBonusType` and `m_unBonusValue`, the day's `m_usStampNum` and `m_ucRecieveState`); `STAMP_BONUS_RECIEVE_RES` and `ADD_TOTAL_NUM_RES` answer the taking. The client files hold none of it: the menu's 8 and 10 slots are its only numbers.
- **The rankings:** a board is a [quest](../../reference/glossary.md#quest)'s (`CDataRankingBoard`: `m_unId`, `m_unQuestId`, `m_ucState`, `m_unRegisterdNum`, and four dates, `m_llBegin`, `m_llEnd`, `m_llExpire`, `m_llModified`); `C2S_RANKING_DATA_RANK_REQ` asks for `m_ucNum` ranks from `m_unRank`, and `RANKING_DATA_CHARACTER_ID_REQ` for named characters; a rank is `CDataRankingData` (`m_unRank`, `m_unSerial`, `m_llScore` and the character's `CCommunityCharacterBaseInfo`). The scores and their order are the server's.

## The resources

| Class | Files | Path in the archive | Who loads it |
| --- | --- | --- | --- |
| [rAchievement](../../reference/resource-classes/gui-and-text/rAchievement.md) | 1 | `gui_cmn: ui\00_param\achievement.acv` | `sGUIExt::loadResidentResource` (`RES_ID_ACHIEVEMENT_ACV`) |
| [rAchievementHeader](../../reference/resource-classes/gui-and-text/rAchievementHeader.md) | 2 | `uGUIArisenCard: ui\00_param\AchievementTotalInfo.ach`, the same in `uGUIArisenCardPop` | `uGUIArisenCard::loadResource`, `uGUIArisenCardPop::loadResource` (`RES_ID_ACHIEVEMENTTOTALINFO_ACH`) |
| [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) | | the achievements' names, their info, the categories; the stamp bonus | `RES_ID_ACHIEVEMENT_NAME_GMD`, `RES_ID_ACHIEVEMENT_INFO_GMD`, `RES_ID_ACHIEVEMENT_CATEGORY_GMD`, `RES_ID_STAMPBONUS_GMD` |

Counted over the client dump (build 02030004); who loads what is a rendered body, or for `loadResidentResource`, a stub, IDA's cross-references to the search ids.

**Data classes.** The classes these files hold are under [GUI and text](../../reference/data-classes/gui-and-text/index.md) ([`cAchievementData`](../../reference/data-classes/gui-and-text/cAchievementData.md), [`cAchievementHeaderData`](../../reference/data-classes/gui-and-text/cAchievementHeaderData.md)) and [Shared](../../reference/data-classes/shared/index.md) ([`cUIResource`](../../reference/data-classes/shared/cUIResource.md)).

## Ids, categories and trophies

The achievement table's records say what the game measures and how it groups the achievements. Over the 1,318 records of `achievement.acv` ([the full table](../../reference/achievements/tables.md#the-achievement-table)):

- the ids run from 450 to 2,548, each used once, and every record's `mMessageIndex` equals its index in the file, so the name and info packages are in table order;
- the records fall in five values of `mCategory`, which the extractor names from the category package: 1 Adventure (45), 2 Combat (280), 3 Growth (98), 4 Collecting (70), 5 Other (825);
- `mTrophy` is 2, 3 or 4 in the first four categories, and 0 for 790 of Other's 825;
- the header's five numbers, 45, 280, 98, 70 and 35 (528 in all, the same in both files), are each category's count of records whose `mTrophy` is not 0: all of the first four, and the 35 of Other with a trophy.

So a record with `mTrophy` 0 exists in the table but does not count on the card *(inferred from the counts; the meanings of 2, 3 and 4, three grades of medal, are inferred from their spread, with 4 the most common)*. The ids do not encode the category: the client finds a record by id and reads `mCategory`. No DWARF enum names the categories or the trophies; their names are the message packages'.

## Client side and server side

Putting the pieces together, each side decides its own part of an achievement, as far as the evidence reaches.

- **The client decides** which achievements exist, their names, categories, targets and trophies, which count on the card (the header), and how the card, the stamp card and the boards look.
- **The server decides** every count and completion, every reward and when it may be taken, the stamps and their bonuses, and the boards and their ranks; no C2S packet reports an achievement's progress, so the server counts from what it already sees (kills, quests, logins) *(inferred)*. The ELF holds no server code.
- **Where the evidence stops:** the loader is a stub, and no DWARF enum names an achievement's category, trophy or reward type (`m_ucType`); the dump is build 02030004, newer than the ELF's 02020005.

## Two achievements, file by file

Two achievements make the rest concrete: one for a quest cleared and one for a count reached.

### A quest: 450, "The Slumbering God"

- **Its record** (`achievement.acv`, index 0): `mID` 450, `mCategory` 1 (Adventure), `mTargetNum` 1, `mTrophy` 4, `mMessageIndex` 0.
- **Its name** is `ACHIEVEMENT_NAME_450` in the name package ("The Slumbering God"), its text "Clear quest "The Slumbering God"".
- **On the card:** it is one of the 45 the header counts for Adventure; the server's `CDataAchieveCategoryStatus` for category 1 says how many of the 45 the character has, and `ACHIEVEMENT_COMPLETE_NTC` with 450 in `m_AchievementIdList` marks the day it is done.

### A count: 582, "100 War Veteran"

- **Its record:** `mID` 582, `mCategory` 2 (Combat), `mTargetNum` 100, `mTrophy` 4: "Kill 100 total enemies".
- **Its progress:** a `CDataAchievementProgress` whose `m_unCurrentNum` climbs with the server's count of kills to the target 100 *(inferred)*, then `m_llCompleteDate`.

## Sources and method

- The classes, members, enums and parameter names: the exported headers, [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`rAchievement.h`, `sGUIExt.h`, `uGUIArisenCard.h`, `uGUIArisenCardPop.h`, `uGUILoginBonus.h`, `uGUIRankingBoard.h`, `rEvaluationTable.h`, `cEvaluation.h`, `Protocol/PacketData/Achievement.h`, `StampBonus.h`, `Ranking.h`, `Protocol/UserSession/S2C.h`, `C2S.h`).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names. IDA 9.5 on a private copy of the database, read-only: the cross-references to `RES_ID_ACHIEVEMENT_ACV` and `RES_ID_ACHIEVEMENT_NAME_GMD` (`sGUIExt::loadResidentResource`) and `RES_ID_STAMPBONUS_GMD` (`uGUILoginBonus::loadResource`).
- The packets: DWARF's packet classes whose names belong to the feature. The files: `achievement.acv` and both `AchievementTotalInfo.ach` of the [PC client](../../reference/glossary.md#pc-client)'s files (build 02030004) through [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s JSON; the category names and the English texts are the extractor's, from the message packages.
