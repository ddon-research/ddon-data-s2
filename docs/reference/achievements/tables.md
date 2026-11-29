# Achievement packets and tables

The [packets](../glossary.md#packet) of the achievements, the stamp bonus and the rankings, as the export's [DWARF](../glossary.md#dwarf) classes give them, chosen by the rule of the [shop packets](../shops/packets.md); then the achievement table and its headers over every record of the client dump (build 02030004). The [achievements page](../../explanation/features/achievements.md) explains them.

## Packets

<!-- generated: 23 packets kept (4 C2S, 19 S2C), 0 candidates dropped -->

| Packet | Members (DWARF) | CData groups |
| --- | --- | --- |
| `C2S_GET_CAPLINK_ACHIEVE_REWARD_REQ` | `m_wstrfilteringContentId`, `m_AchievementId` | Common |
| `C2S_RANKING_DATA_CHARACTER_ID_REQ` | `m_unId`, `m_CharacterIdList` | Common |
| `C2S_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_REQ` | `m_unId`, `m_unRank`, `m_ucNum` |  |
| `C2S_RANKING_DATA_RANK_REQ` | `m_unId`, `m_unRank`, `m_ucNum` |  |
| `S2C_ACHIEVEMENT_COMPLETE_NTC` | `m_AchievementIdList` | Common |
| `S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES` | `m_nResult`, `m_RewardList` | Achievement |
| `S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES` | `m_nResult`, `m_AchievementProgressList` | Achievement |
| `S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES` | `m_nResult`, `m_RewardList` | Achievement |
| `S2C_ACHIEVEMENT_GET_REWARD_LIST_RES` | `m_nResult`, `m_BackgroundProgressList` | Achievement |
| `S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC` | `m_RewardList` | Achievement |
| `S2C_ACHIEVEMENT_REWARD_RECEIVE_RES` | `m_nResult`, `m_RecievedRewardList`, `m_RewardList` | Achievement |
| `S2C_GET_CAPLINK_ACHIEVE_REWARD_RES` | `m_nResult` |  |
| `S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC` | `m_unCharacterID`, `m_AchieveCategoryStatusList` | Achievement |
| `S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES` | `m_nResult`, `m_unCycleContentsScheduleId`, `m_RankingRewardRecordList` | Quest |
| `S2C_RANKING_BOARD_LIST_RES` | `m_nResult`, `m_RankingBoardList` | Ranking |
| `S2C_RANKING_DATA_CHARACTER_ID_RES` | `m_nResult`, `m_RankingData`, `m_llModified` | Ranking |
| `S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES` | `m_nResult`, `m_unRank`, `m_RankingData`, `m_llModified` | Ranking |
| `S2C_RANKING_DATA_RANK_RES` | `m_nResult`, `m_unRank`, `m_RankingData`, `m_llModified` | Ranking |
| `S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC` | `m_CaplinkAchievementID` | Common |
| `S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES` | `m_nResult` |  |
| `S2C_STAMP_BONUS_CHECK_RES` | `m_nResult`, `m_usTotalStampNum`, `m_ucisRecieveBonusDaily`, `m_ucisRecieveBonusTotal` |  |
| `S2C_STAMP_BONUS_GET_LIST_RES` | `m_nResult`, `m_usTotalStampNum`, `m_StampBonusDaily`, `m_StampBonusTotal` | StampBonus |
| `S2C_STAMP_BONUS_RECIEVE_RES` | `m_nResult` |  |


## The achievement table

`achievement.acv` holds 1,318 records with ids from 450 to 2,548, each id once, and every record's `MessageIndex` equals its index.

| Category | Name (extractor) | Records | Trophy values | TargetNum range |
| --- | --- | --- | --- | --- |
| 1 | Adventure | 45 | 2: 10, 3: 7, 4: 28 | 1 to 3,000 |
| 2 | Combat | 280 | 2: 83, 3: 82, 4: 115 | 1 to 100,000 |
| 3 | Growth | 98 | 2: 45, 3: 23, 4: 30 | 1 to 500 |
| 4 | Collecting | 70 | 2: 24, 3: 21, 4: 25 | 1 to 1,000 |
| 5 | Other | 825 | 0: 790, 3: 1, 4: 34 | 2 to 100 |

The two header files, `ui/uGUIArisenCardPop/ui/00_param/AchievementTotalInfo.ach` and `ui/uGUIArisenCard/ui/00_param/AchievementTotalInfo.ach`, hold the same five entries, 45, 280, 98, 70 and 35 (528 in all): each category's count of records with a trophy, which is why Other's 825 records count 35 there ([Ids, categories and trophies](../../explanation/features/achievements.md#ids-categories-and-trophies)).

The first record of each category:
- 1: id 450, TargetNum 1, Trophy 4, "The Slumbering God": "Clear quest "The Slumbering God""
- 2: id 582, TargetNum 100, Trophy 4, "100 War Veteran": "Kill 100 total enemies"
- 3: id 1091, TargetNum 1, Trophy 4, "Seed of Life": "Get your first Health upgrade by offering Blood Orbs to the White Dragon"
- 4: id 1228, TargetNum 10, Trophy 4, "Treasure Beginner": "Open 10 chests"
- 5: id 1073, TargetNum 5, Trophy 4, "Found a Rabbit!": "Hunt 5 Rabbits"
