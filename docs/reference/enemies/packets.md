# Enemy packets

Every [packet](../glossary.md#packet) class of the exported headers (`Protocol/UserSession/S2C.h`, `C2S.h`) in this feature, with its members as [DWARF](../glossary.md#dwarf) names them, in their order. *Declared only* is a class the export names but does not define, since no root reaches it. The members' types are in the headers.

| Packet | Members |
| --- | --- |
| `C2S_ENEMY_BREAK_REGION_NTC` | `m_usError`, `m_LayoutId`, `m_unSetId`, `m_unRegionNo`, `m_bIsReceived` |
| `C2S_ENEMY_GROUP_ENTRY_NOTICE` | `m_usError`, `m_LayoutId`, `m_bIsReceived` |
| `C2S_ENEMY_GROUP_LEAVE_NOTICE` | `m_usError`, `m_LayoutId`, `m_bIsReceived` |
| `C2S_ENEMY_KILL_REQ` | `m_usError`, `m_LayoutId`, `m_unSetId`, `m_unInnerId`, `m_dDropPosX`, `m_fDropPosY`, `m_dDropPosZ`, `m_bIsNoBattleReword`, `m_unRegionFlag`, `m_bIsReceived` |
| `C2S_GET_ENEMY_SET_LIST_REQ` | `m_usError`, `m_LayoutId`, `m_ucSubGroupId`, `m_bIsReceived` |
| `S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES` | `m_usError`, `m_nResult`, `m_bIsReceived` |
| `S2C_ENCOUNTER_PAWN_NOTICE` | `m_usError`, `m_LayoutId`, `m_info`, `m_bIsReceived` |
| `S2C_ENEMY_BREAK_REGION_NTC` | `m_usError`, `m_LayoutId`, `m_unSetId`, `m_unRegionNo`, `m_bIsReceived` |
| `S2C_ENEMY_DIE_NTC` | `m_usError`, `m_LayoutId`, `m_unSetId`, `m_bIsReceived` |
| `S2C_ENEMY_GROUP_DESTROY_NTC` | `m_usError`, `m_LayoutId`, `m_bIsAreaBoss`, `m_bIsReceived` |
| `S2C_ENEMY_GROUP_RESET_NOTICE` | `m_usError`, `m_LayoutId`, `m_bIsReceived` |
| `S2C_ENEMY_KILL_RES` | `m_usError`, `m_unResult`, `m_unEnemyID`, `m_unKillNum`, `m_bIsReceived` |
| `S2C_ENEMY_REPOP_NOTICE` | `m_usError`, `m_LayoutId`, `m_EnemyData`, `m_unWaitSecond`, `m_bIsReceived` |
| `S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC` | `m_usError`, `m_LayoutId`, `m_bIsReceived` |
| `S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE` | `m_usError`, `m_LayoutId`, `m_ucSubGroupId`, `m_bIsReceived` |
| `S2C_GATHERING_ENEMY_APPEAR_NOTICE` | `m_usError`, `m_GatheringLayoutId`, `m_unGatheringPosId`, `m_EnemyLayoutId`, `m_unEnemyPosId`, `m_bIsReceived` |
| `S2C_GET_ENEMY_SET_LIST_RES` | `m_usError`, `m_nResult`, `m_LayoutId`, `m_ucSubGroupId`, `m_unRandomSeed`, `m_unQuestId`, `m_EnemyList`, `m_DropItemSetList`, `m_NamedparamList`, `m_bIsReceived` |
| `S2C_RAID_BOSS_INFO_NOTICE` | `m_usError`, `m_RaidBossInfo`, `m_bIsReceived` |
| `S2C_RAID_BOSS_NOTICE` | `m_usError`, `m_RaidBossNoticeDataList`, `m_QuestContentsSituationInfoDetailList`, `m_bIsReceived` |
| `S2C_RAID_BOSS_PLAY_START_NOTICE` | `m_usError`, `m_RaidBossPlayStartData`, `m_bIsReceived` |
| `S2C_RAID_BOSS_POINT_NOTICE` | `m_usError`, `m_unCycleContentsScheduleId`, `m_QuestPointDetail`, `m_bIsReceived` |
| `S2C_SET_RAID_BOSS_INFO_RES` | `m_usError`, `m_nResult`, `m_unRaidBossID`, `m_bIsReceived` |
| `S2C_TRANING_ROOM_GET_ENEMY_LIST_RES` | `m_usError`, `m_nResult`, `m_InfoList`, `m_unMaxLv`, `m_bIsReceived` |
| `S2C_TRANING_ROOM_SET_ENEMY_RES` | `m_usError`, `m_nResult`, `m_bIsReceived` |
