# Quest enums

Every named enum of namespace `nQuest` ([`recompilation/src/DD_ONLINE/prog/nQuest.h`](/recompilation/src/DD_ONLINE/prog/nQuest.h)), with its enumerators and values as [DWARF](../glossary.md#dwarf) gives them, and the code that names each value. The meanings are in the enumerators' names; where a page draws more from them it says so ([Quests](../../explanation/features/quests.md#types-and-categories)).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names `nQuest::<enumerator>`. A [stub](../glossary.md#stub) names nothing, and a value the code compares by number is not counted, so the count is a floor of the code that branches on the value. Two enumerators share a value where DWARF says so (`QUEST_TYPE_NUM` and `QUEST_TYPE_WORLD_SETTING` are both 5).

Which files carry a value:

| Enum | Carried by |
| --- | --- |
| `QUEST_TEXT_TYPE` | the `Type` of every [rQuestTextData](../resource-classes/gui-and-text/rQuestTextData.md) entry: 6,816 entries in 1,355 files ([counts](numbers.md#text-types)) |
| `QUEST_TYPE` | the `mQuestType` of an FSM's `cFSMOrderParamQuestInfo` order (`SetQuestInfo`): 5 entries in the whole dump, all `QUEST_TYPE_MAIN` ([counts](numbers.md#the-type-in-the-files)) |
| `CYCLE_CONTENTS_CATEGORY`, `CYCLE_CONTENTS_SUB_CATEGORY` | the names of the nine `qci_<category>_<sub-category>` archives (`qci_%02d_%04d`, `cQuestResourceManager::cQuestContentResource::initContentCategory`) |
| `SV_QUEST_TYPE`, the others | no file; they travel in [packets](../glossary.md#packet) or stay in memory (`CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES::m_ucQuestType`, `cQuestSvRequest::mQuestType`) |

Generated from the client's files; do not edit by hand.

<!-- feature:quests-enums begin -->
### `nQuest::ACTIVE_QUEST_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ACTIVE_QUEST_TYPE_MYSELF` | 0 | 3 | `cActiveQuestManager::isEnableRequestNum`, `cActiveQuestManager::setActiveQuest`, `uGUIQuestList::setActiveQuest` |
| `ACTIVE_QUEST_TYPE_PARTY` | 1 | 1 | `cActiveQuestManager::getActiveQuestDispType` |
| `ACTIVE_QUEST_TYPE_NUM` | 2 | 1 | `cActiveQuestManager::isActiveQuest` |

### `nQuest::CYCLE_CONTENTS_CATEGORY`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CYCLE_CONTENTS_CATEGORY_NONE` | 0 | 5 | `cCycleQuestManagerBase::getCategoryInfo`, `cCycleQuestManagerBase::getCycleContentsCategory`, `nQuest::getCycleContentsCategory` |
| `CYCLE_CONTENTS_CATEGORY_FORT_DEFENSE` | 1 | 4 | `cCycle01QuestManager::getCycleContentsCategory`, `nQuest::getCycleContentsCategory`, `sQuestManagerExt::getCycleContentsMgr` |
| `CYCLE_CONTENTS_CATEGORY_RAID_BOSS` | 3 | 4 | `cCycle04QuestManager::getCycleContentsCategory`, `nQuest::getCycleContentsCategory`, `sQuestManagerExt::getCycleContentsMgr` |

### `nQuest::CYCLE_CONTENTS_NOTICE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CYCLE_CONTENTS_NOTICE_TYPE_NONE` | 0 | 1 | `cCycleQuestSubCategoryManager::getNoticeType` |
| `CYCLE_CONTENTS_NOTICE_TYPE_PREPARATION` | 1 | 0 |  |
| `CYCLE_CONTENTS_NOTICE_TYPE_HOLDING` | 2 | 0 |  |
| `CYCLE_CONTENTS_NOTICE_TYPE_RANKING` | 3 | 0 |  |
| `CYCLE_CONTENTS_NOTICE_TYPE_RECEIVING` | 4 | 0 |  |
| `CYCLE_CONTENTS_NOTICE_TYPE_THROUGHOUT` | 5 | 4 | `cCycle01QuestManager::callbackPhase`, `cCycleQuestSubCategoryManager::registSituationInfo`, `cCycleQuestSubCategoryManager::registTask` |
| `CYCLE_CONTENTS_NOTICE_TYPE_CONTENTS_01` | 6 | 1 | `cCycleQuestSubCategoryManager::registSituationInfo` |
| `CYCLE_CONTENTS_NOTICE_TYPE_CONTENTS_02` | 7 | 0 |  |
| `CYCLE_CONTENTS_NOTICE_TYPE_CONTENTS_03` | 8 | 0 |  |
| `CYCLE_CONTENTS_NOTICE_TYPE_CONTENTS_04` | 9 | 0 |  |
| `CYCLE_CONTENTS_NOTICE_TYPE_CONTENTS_05` | 10 | 0 |  |
| `CYCLE_CONTENTS_NOTICE_TYPE_CONTENTS_06` | 11 | 0 |  |
| `CYCLE_CONTENTS_NOTICE_TYPE_CONTENTS_07` | 12 | 1 | `cCycleQuestSubCategoryManager::registSituationInfo` |

### `nQuest::CYCLE_CONTENTS_PERIOD`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CYCLE_CONTENTS_PERIOD_NONE` | 0 | 11 | `cCycle01QuestManager::callbackPhase`, `cCycle04QuestManager::callbackPhase`, `cCycleQuestManagerBase::getCycleContentsPeriodFromQuestId` |
| `CYCLE_CONTENTS_PERIOD_PREPARATION` | 1 | 0 |  |
| `CYCLE_CONTENTS_PERIOD_HOLDING` | 2 | 7 | `cCycleQuestManagerBase::getCycleContentsPeriodFromQuestId`, `cCycleQuestSubCategoryManager::getQuestId`, `cTalkStateGreeting::createTalkSelect_PrioLow` |
| `CYCLE_CONTENTS_PERIOD_RANKING` | 3 | 0 |  |
| `CYCLE_CONTENTS_PERIOD_RECEIVING` | 4 | 2 | `cCycle04QuestManager::callbackPhase`, `cTalkStateGreeting::createTalkSelect_PrioLow` |

### `nQuest::CYCLE_CONTENTS_SUB_CATEGORY`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CYCLE_CONTENTS_SUB_CATEGORY_NONE` | 0 | 4 | `cCycleQuestManagerBase::getCategoryInfo`, `nQuest::getCycleContentsSubCategory`, `sQuestManagerExt::setCycleContentEntryNpcId` |
| `CYCLE_CONTENTS_SUB_CATEGORY_FORT_DEFENSE_NORMAL` | 1001 | 2 | `nQuest::getCycleContentsSubCategory`, `sGame::startFortDefense` |
| `CYCLE_CONTENTS_SUB_CATEGORY_FORT_DEFENSE_NEST` | 1002 | 2 | `nQuest::getCycleContentsSubCategory`, `sGame::startFortDefense` |
| `CYCLE_CONTENTS_SUB_CATEGORY_FORT_DEFENSE_BORD` | 1003 | 2 | `nQuest::getCycleContentsSubCategory`, `sGame::startFortDefense` |
| `CYCLE_CONTENTS_SUB_CATEGORY_FORT_DEFENSE_SHRINE` | 1004 | 2 | `nQuest::getCycleContentsSubCategory`, `sGame::startFortDefense` |
| `CYCLE_CONTENTS_SUB_CATEGORY_RAID_FOREST` | 3002 | 1 | `nQuest::getCycleContentsSubCategory` |
| `CYCLE_CONTENTS_SUB_CATEGORY_RAID_GOLD_DRAGON` | 3003 | 1 | `nQuest::getCycleContentsSubCategory` |
| `CYCLE_CONTENTS_SUB_CATEGORY_RAID_ZULU` | 3004 | 1 | `nQuest::getCycleContentsSubCategory` |
| `CYCLE_CONTENTS_SUB_CATEGORY_RAID_FOREST_GOLD` | 3005 | 0 |  |
| `CYCLE_CONTENTS_SUB_CATEGORY_RAID_ZULU_SECOND` | 3006 | 1 | `nQuest::getCycleContentsSubCategory` |

### `nQuest::CYCLE_CONTENTS_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CYCLE_CONTENTS_TYPE_NONE` | 0 | 1 | `sQuestManagerExt::isHoldingAnyCycleContents` |
| `CYCLE_CONTENTS_TYPE_FORT_DEFENSE` | 1 | 0 |  |
| `CYCLE_CONTENTS_TYPE_DRAGON_NEST` | 2 | 0 |  |
| `CYCLE_CONTENTS_TYPE_RAID_FOREST` | 3 | 0 |  |
| `CYCLE_CONTENTS_TYPE_RAID_GOLD_DRAGON` | 4 | 0 |  |
| `CYCLE_CONTENTS_TYPE_RAID_ZULU` | 5 | 0 |  |
| `CYCLE_CONTENTS_TYPE_BORD_TUNNEL` | 6 | 0 |  |
| `CYCLE_CONTENTS_TYPE_RAID_ZULU_SECOND` | 7 | 0 |  |
| `CYCLE_CONTENTS_TYPE_SHRINE` | 8 | 0 |  |
| `CYCLE_CONTENTS_TYPE_NUM_ALL` | 9 | 1 | `sQuestManagerExt::isHoldingAnyCycleContents` |

### `nQuest::END_CONTENTS_GROUP`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `END_CONTENTS_GROUP_01` | 1 | 0 |  |
| `END_CONTENTS_GROUP_02` | 2 | 0 |  |
| `END_CONTENTS_GROUP_TIME_ATTACK` | 3 | 0 |  |
| `END_CONTENTS_GROUP_CLAN_DUNGEON` | 4 | 0 |  |
| `END_CONTENTS_GROUP_NUM` | 4 | 0 |  |

### `nQuest::E_CYCLE_CONTENTS_REWARD_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CYCLE_CONTENTS_REWARD_TYPE_UNKNOWN` | 0 | 0 |  |
| `CYCLE_CONTENTS_REWARD_TYPE_BORDER` | 1 | 0 |  |
| `CYCLE_CONTENTS_REWARD_TYPE_RANKING` | 2 | 0 |  |
| `CYCLE_CONTENTS_REWARD_TYPE_NUM` | 3 | 0 |  |

### `nQuest::FUNCTION_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FUNCTION_TYPE_PRT` | 0 | 0 |  |
| `FUNCTION_TYPE_MEMORY_POOL` | 1 | 0 |  |
| `FUNCTION_TYPE_MARKER` | 2 | 0 |  |
| `FUNCTION_TYPE_ACTIVE_QUEST` | 3 | 0 |  |
| `FUNCTION_TYPE_RESOURCE` | 4 | 1 | `sQuestManagerExt::getQuestResourceMgr` |
| `FUNCTION_TYPE_RESOURCE_LOAD` | 5 | 1 | `sQuestManagerExt::getQuestResourceLoadMgr` |
| `FUNCTION_TYPE_SV_REQUEST` | 6 | 0 |  |
| `FUNCTION_TYPE_SV_NOTICE` | 7 | 0 |  |
| `FUNCTION_TYPE_DELIVER` | 8 | 0 |  |
| `FUNCTION_TYPE_AREA_RELEASE` | 9 | 0 |  |
| `FUNCTION_TYPE_PARTY` | 10 | 0 |  |
| `FUNCTION_TYPE_EVENT` | 11 | 0 |  |
| `FUNCTION_TYPE_PHASE` | 12 | 1 | `sQuestManagerExt::getQuestPhaseMgr` |
| `FUNCTION_TYPE_NUM` | 13 | 0 |  |

### `nQuest::LOT_QUEST_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LOT_QUESt_TYPE_NONE` | 0 | 0 |  |
| `LOT_QUEST_TYPE_PAWN` | 1 | 0 |  |
| `LOT_QUEST_TYPE_NUM` | 2 | 0 |  |

### `nQuest::MARKER_DISP_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MARKER_DISP_TYPE_LAYOUT_NPC` | 0 | 6 | `cQuestMarkerManager::addMarkerAtArchibald`, `cQuestMarkerManager::addMarkerAtNpcPos`, `cQuestMarkerManager::addMarkerAtRenten` |
| `MARKER_DISP_TYPE_QUEST_NPC` | 1 | 5 | `cQuestMarkerManager::addMarkerAtNpcPosQuestSet`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestMarkerManager::cMarkerTask::getTargetQuestId` |
| `MARKER_DISP_TYPE_NPC_UNIT` | 2 | 10 | `cQuestMarkerManager::addMarkerAtNpcUnit`, `cQuestMarkerManager::addMarkerTask`, `cQuestMarkerManager::cMarkerData::isDispSameStage` |
| `MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA` | 3 | 4 | `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestMarkerManager::getQuestMarkerEm`, `cQuestMarkerManager::removeMarkerAtReturnAreaPos` |
| `MARKER_DISP_TYPE_SCENARIO` | 4 | 3 | `cQuestMarkerManager::addMarkerAtScenarioPos`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_QUEST_OM` | 5 | 4 | `cQuestMarkerManager::addMarkerAtQuestOmPos`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestMarkerManager::cMarkerTask::getTargetQuestId` |
| `MARKER_DISP_TYPE_STAGE` | 6 | 4 | `cQuestMarkerManager::addMarkerAtStage`, `cQuestMarkerManager::cMarkerData::isDispSameStage`, `cQuestMarkerManager::cMarkerData::setupSameStage` |
| `MARKER_DISP_TYPE_PRT` | 7 | 3 | `cQuestMarkerManager::addMarkerAtPrt`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_WHITE_DRAGON` | 8 | 3 | `cQuestMarkerManager::addMarkerAtWhiteDragon`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_QUEST_BOARD` | 9 | 3 | `cQuestMarkerManager::addMarkerAtQuestBoard`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_WARP_POINT` | 10 | 3 | `cQuestMarkerManager::addMarkerAtWarpPoint`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_ARCHIBALD` | 11 | 1 | `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_WAREHOUSE` | 12 | 3 | `cQuestMarkerManager::addMarkerAtWarehouse`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA_GM_MAIN` | 13 | 4 | `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestMarkerManager::getQuestMarkerEm`, `cQuestMarkerManager::removeMarkerAtReturnAreaPos` |
| `MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA_GM_SUB` | 14 | 4 | `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestMarkerManager::getQuestMarkerEm`, `cQuestMarkerManager::removeMarkerAtReturnAreaPos` |
| `MARKER_DISP_TYPE_MYROOM_RIMSTONE` | 15 | 3 | `cQuestMarkerManager::addMarkerAtMyRoomRimStone`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_MYROOM_PARTERPAWN` | 16 | 3 | `cQuestMarkerManager::addMarkerAtMyRoomPartner`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_LAYOUT_OM` | 17 | 3 | `cQuestMarkerManager::addMarkerAtLayoutOmPos`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_CLAN_QUEST_BOARD` | 18 | 3 | `cQuestMarkerManager::addMarkerAtClanQuestBoard`, `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_PHOTO` | 19 | 2 | `cQuestMarkerManager::cMarkerData::setupSameStage`, `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_RENTEN` | 20 | 1 | `cQuestTask::cQuestProcess::addMarker` |
| `MARKER_DISP_TYPE_NUM` | 21 | 0 |  |
| `MARKER_DISP_TYPE_INVALID_VALUE` | 21 | 0 |  |

### `nQuest::NOTICE_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NOTICE_TYPE_TALK_END` | 0 | 0 |  |
| `NOTICE_TYPE_RELOAD_MASTER_DATA` | 1 | 1 | `sQuestManagerExt::notifyReloadMasterData` |
| `NOTICE_TYPE_ADD_ITEM` | 2 | 0 |  |
| `NOTICE_TYPE_TOUCH_OM` | 3 | 1 | `sQuestManagerExt::notifySetTouchOm` |
| `NOTICE_TYPE_RELEASE_OM` | 4 | 0 |  |
| `NOTICE_TYPE_CLEAR_SET_QUEST` | 5 | 0 |  |
| `NOTICE_TYPE_ENTRY_PARTY` | 6 | 1 | `sQuestManagerExt::notifyEntryParty` |
| `NOTICE_TYPE_LEAVE_PARTY` | 7 | 1 | `sQuestManagerExt::notifyLeaveParty` |
| `NOTICE_TYPE_DOGMA_ORB` | 8 | 0 |  |
| `NOTICE_TYPE_EV_BOARD_QUEST_ACCEPTED` | 9 | 0 |  |
| `NOTICE_TYPE_TOUCH_EV_BOARD` | 10 | 0 |  |
| `NOTICE_TYPE_OPEN_ENTRY_RAID_BOSS` | 11 | 0 |  |
| `NOTICE_TYPE_OPEN_ENTRY_FORT_DEFENSE` | 12 | 0 |  |
| `NOTICE_TYPE_OPEN_JOB_MASTER` | 13 | 0 |  |
| `NOTICE_TYPE_TOUCH_RIM_STONE` | 14 | 0 |  |
| `NOTICE_TYPE_GET_ACHIEVEMENT` | 15 | 0 |  |
| `NOTICE_TYPE_END_TALK_SPECIAL` | 16 | 0 |  |
| `NOTICE_TYPE_CLEAR_QUEST` | 17 | 0 |  |
| `NOTICE_TYPE_END_TEXT_OM` | 18 | 1 | `cQuestTask::cQuestProcess::checkQuestOmEndText` |
| `NOTICE_TYPE_SET_SKILL` | 19 | 0 |  |
| `NOTICE_TYPE_OPEN_AREA_MASTER` | 20 | 0 |  |
| `NOTICE_TYPE_OPEN_NEWSPAPER` | 21 | 0 |  |
| `NOTICE_TYPE_OPEN_QUEST_BOARD` | 22 | 0 |  |
| `NOTICE_TYPE_ORDER_LIGHT_QUEST` | 23 | 0 |  |
| `NOTICE_TYPE_ORDER_WORLD_QUEST` | 24 | 0 |  |
| `NOTICE_TYPE_LOST_MAIN_PAWN` | 25 | 0 |  |
| `NOTICE_TYPE_IS_HUGEBLE` | 26 | 0 |  |
| `NOTICE_TYPE_OPEN_AREA_MASTER_SUPPLIES` | 27 | 0 |  |
| `NOTICE_TYPE_OPEN_ENTRY_BOARD` | 28 | 0 |  |
| `NOTICE_TYPE_NOTICE_INTERRUPT_CONTENTS` | 29 | 0 |  |
| `NOTICE_TYPE_OPEN_RETRY_SELECT` | 30 | 0 |  |
| `NOTICE_TYPE_NOTICE_PARTY_INVITE` | 31 | 0 |  |
| `NOTICE_TYPE_KILLED_AREA_BOSS` | 32 | 0 |  |
| `NOTICE_TYPE_PARTY_REWARD` | 33 | 0 |  |
| `NOTICE_TYPE_OPEN_CRAFT_EXAM` | 34 | 0 |  |
| `NOTICE_TYPE_LEVEL_UP_CRAFT` | 35 | 0 |  |
| `NOTICE_TYPE_CLEAR_LIGHT_QUEST` | 36 | 0 |  |
| `NOTICE_TYPE_OPEN_JOB_MASTER_REWARD` | 37 | 0 |  |
| `NOTICE_TYPE_OPEN_WAREHOUSE` | 38 | 0 |  |
| `NOTICE_TYPE_OPEN_REWARD_BOX` | 39 | 0 |  |
| `NOTICE_TYPE_CLAN_SEARCH` | 40 | 0 |  |
| `NOTICE_TYPE_OPEN_AREALIST` | 41 | 0 |  |
| `NOTICE_TYPE_PRESENT_PARTNER_PAWN` | 42 | 0 |  |
| `NOTICE_TYPE_RELEASE_PORTAL` | 43 | 0 |  |
| `NOTICE_TYPE_HAS_APPRAISE_ITEM` | 44 | 0 |  |
| `NOTICE_TYPE_ORDER_PAWN_QUEST` | 45 | 0 |  |
| `NOTICE_TYPE_OPEN_PP_SHOP` | 46 | 0 |  |
| `NOTICE_TYPE_TOUCH_CLAN_BOARD` | 47 | 0 |  |
| `NOTICE_TYPE_ONE_OFF_GHATER` | 48 | 0 |  |
| `NOTICE_TYPE_MAX` | 64 | 0 |  |

### `nQuest::ORDER_CONDITION_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ORDER_CONDITION_TYPE_NONE` | 0 | 0 |  |
| `ORDER_CONDITION_TYPE_MAX_LEVEL` | 1 | 1 | `nQuest::getEnableOrderList` |
| `ORDER_CONDITION_TYPE_JOB_LEVEL` | 2 | 1 | `nQuest::getEnableOrderList` |
| `ORDER_CONDITION_TYPE_SOLO` | 3 | 1 | `nQuest::getEnableOrderList` |
| `ORDER_CONDITION_TYPE_MAIN_QUEST_CLEAR` | 6 | 2 | `nQuest::cOrderCondition::loadConditionInfo`, `nQuest::cOrderCondition::updateConditionMessage` |
| `ORDER_CONDITION_TYPE_TUTORIAL_QUEST_CLEAR` | 7 | 1 | `nQuest::cOrderCondition::updateConditionMessage` |
| `ORDER_CONDITION_TYPE_END_QUEST_CLEAR` | 8 | 2 | `nQuest::cOrderCondition::loadConditionInfo`, `nQuest::cOrderCondition::updateConditionMessage` |
| `ORDER_CONDITION_TYPE_AREAMASTER_RANK` | 9 | 0 |  |
| `ORDER_CONDITION_TYPE_SOLO_WITH_PAWN` | 10 | 1 | `nQuest::getEnableOrderList` |
| `ORDER_CONDITION_TYPE_TUTOR_QUEST_GROUP_01` | 11 | 0 |  |
| `ORDER_CONDITION_TYPE_TUTOR_QUEST_GROUP_02` | 12 | 0 |  |
| `ORDER_CONDITION_TYPE_PARTNER_PAWN` | 14 | 1 | `nQuest::getEnableOrderList` |
| `ORDER_CONDITION_TYPE_NUM` | 15 | 0 |  |

### `nQuest::QUEST_BOARD_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `QUEST_BOARD_TYPE_NORMAL` | 1 | 0 |  |
| `QUEST_BOARD_TYPE_CLAN` | 2 | 0 |  |
| `QUEST_BOARD_TYPE_NUM` | 3 | 0 |  |

### `nQuest::QUEST_REWARD_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `QUEST_REWARD_TYPE_UNKNOWN` | 0 | 0 |  |
| `QUEST_REWARD_TYPE_FIXED` | 1 | 0 |  |
| `QUEST_REWARD_TYPE_SELECT` | 2 | 1 | `uGUIQuestReward::addRewardInfo` |
| `QUEST_REWARD_TYPE_UNDISCOVERY` | 3 | 0 |  |
| `QUEST_REWARD_TYPE_RANDOM` | 4 | 1 | `uGUIQuestReward::addRewardInfo` |
| `QUEST_REWARD_TYPE_REPEAT` | 5 | 1 | `uGUIQuestReward::addRewardInfo` |
| `QUEST_REWARD_TYPE_SWITCH` | 6 | 0 |  |
| `QUEST_REWARD_TYPE_BORDER` | 7 | 0 |  |
| `QUEST_REWARD_TYPE_RANKING` | 8 | 0 |  |
| `QUEST_REWARD_TYPE_CHARGE` | 9 | 1 | `uGUIQuestReward::addRewardInfo` |
| `QUEST_REWARD_TYPE_REGION_BREAK` | 10 | 0 |  |
| `QUEST_REWARD_TYPE_FIXED_FIRST` | 11 | 1 | `uGUIPopRmcQuestInfo::setScheduleId` |
| `QUEST_REWARD_TYPE_FIXED_SECOND` | 12 | 0 |  |
| `QUEST_REWARD_TYPE_FIXED_MEMBER_FIRST` | 13 | 0 |  |
| `QUEST_REWARD_TYPE_PROGRESS_BONUS` | 14 | 0 |  |
| `QUEST_REWARD_TYPE_NUM` | 15 | 0 |  |

### `nQuest::QUEST_TEXT_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `QUEST_TEXT_TYPE_NAME` | 0 | 0 |  |
| `QUEST_TEXT_TYPE_ORDER` | 1 | 1 | `cQuestResourceManager::cQuestResource::getOrderMsg` |
| `QUEST_TEXT_TYPE_PURPOSE` | 2 | 0 |  |
| `QUEST_TEXT_TYPE_FIND_INFO` | 3 | 0 |  |
| `QUEST_TEXT_TYPE_FIND_INFO_DETAIL` | 4 | 0 |  |
| `QUEST_TEXT_TYPE_CONTENTS_DETAIL` | 5 | 0 |  |
| `QUEST_TEXT_TYPE_REWARD_NAME` | 6 | 1 | `cQuestResourceManager::cQuestResource::getRewardName` |
| `QUEST_TEXT_TYPE_GM_INFO` | 7 | 0 |  |
| `QUEST_TEXT_TYPE_SAY_PATTERN` | 8 | 0 |  |
| `QUEST_TEXT_TYPE_NUM` | 9 | 0 |  |

### `nQuest::QUEST_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `QUEST_TYPE_MAIN` | 0 | 40 | `cGUIUtility::getQuestFrame`, `cQuestPartyManager::callbackLeaveParty`, `cQuestResourceManager::cQuestResource::getPriority` |
| `QUEST_TYPE_SET` | 1 | 31 | `cGUIUtility::getQuestFrame`, `cQuestPartyManager::callbackLeaveParty`, `cQuestPartyManager::requestGetLeaderQuestInfo` |
| `QUEST_TYPE_LIGHT` | 2 | 37 | `cGUIUtility::getQuestFrame`, `cQuestTask::cQuestProcess::checkEmDieLight`, `cQuestTask::cQuestProcess::checkHaveItem` |
| `QUEST_TYPE_TUTORIAL` | 3 | 13 | `cGUIUtility::getQuestFrame`, `cQuestTask::cQuestProcess::checkIsTutorialQuestOrder`, `cQuestTask::cQuestProcess::checkTutorialTalkNpc` |
| `QUEST_TYPE_TIME_LIMITED` | 4 | 7 | `cGUIUtility::getQuestFrame`, `cTalkStateGreeting::createTalkSelect_PrioNormal`, `cTalkStateQuestSelect::routineCreate` |
| `QUEST_TYPE_NUM` | 5 | 2 | `cQuestTask::cQuestProcess::checkTutorialTalkNpc`, `sQuestManagerExt::dispHelperSystemLog` |
| `QUEST_TYPE_WORLD_SETTING` | 5 | 15 | `cQuestMarkerManager::addDispMarkerList`, `cQuestResourceManager::cQuestResource::getPriority`, `cQuestTask::cQuestProcess::checkWorldManageQuestFlagOff` |
| `QUEST_TYPE_CYCLE_01` | 6 | 35 | `aStage::moveMain`, `cGUIUtility::getQuestFrame`, `cQuestTask::cQuestProcess::checkIsEndCycle` |
| `QUEST_TYPE_CYCLE_04` | 7 | 36 | `aStage::moveMain`, `cGUIUtility::getQuestFrame`, `cQuestTask::cQuestProcess::checkIsEndCycle` |
| `QUEST_TYPE_END_CONTENTS` | 8 | 42 | `aStage::moveMain`, `cGUIUtility::getQuestFrame`, `cMenuContentsExecutor::settingScheduleQuestID` |
| `QUEST_TYPE_CCYCLE_SUB_CATEGORY` | 9 | 0 |  |
| `QUEST_TYPE_PAWN` | 10 | 25 | `cGUIUtility::getQuestFrame`, `cQuestTask::cQuestProcess::checkEmDieLight`, `cQuestTask::cQuestProcess::checkHaveItem` |
| `QUEST_TYPE_DEBUG_TOOL` | 11 | 0 |  |
| `QUEST_TYPE_MANAGER_NUM` | 12 | 14 | `cQuestDeliverManager::callbackDecideDeliveryItem`, `cQuestPartyManager::callbackLeaveParty`, `cQuestTask::cQuestTask` |

### `nQuest::QUEST_UI_DISP_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `QUEST_UI_DISP_TYPE_MAIN` | 0 | 5 | `nQuest::getQuestLogDispType`, `uGUIQuestActive::getActiveQuestInfos`, `uGUIQuestInfo::setIndexData` |
| `QUEST_UI_DISP_TYPE_SET` | 1 | 4 | `nQuest::getQuestLogDispType`, `uGUIQuestActive::getActiveQuestInfos`, `uGUIQuestList::createMyList` |
| `QUEST_UI_DISP_TYPE_LIGHT` | 2 | 3 | `nQuest::getQuestLogDispType`, `uGUIQuestActive::getActiveQuestInfos`, `uGUIQuestList::createMyList` |
| `QUEST_UI_DISP_TYPE_TUTORIAL` | 3 | 3 | `nQuest::getQuestLogDispType`, `uGUIQuestList::createMyList`, `uGUIQuestList::initInfo` |
| `QUEST_UI_DISP_TYPE_PAWN` | 4 | 3 | `nQuest::getQuestLogDispType`, `uGUIQuestList::createMyList`, `uGUIQuestList::initInfo` |
| `QUEST_UI_DISP_TYPE_NUM` | 5 | 2 | `sQuestManagerExt::isUpdateIndexListForOrder`, `uGUIQuestList::initInfo` |
| `QUEST_UI_DISP_TYPE_INVALID` | 5 | 3 | `cActiveQuestManager::setActiveQuest`, `nQuest::getQuestLogDispType`, `uGUIQuestList::createMyList` |

### `nQuest::REPEAT_BONUS_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `REPEAT_BONUS_TYPE_NONE` | 0 | 3 | `nQuest::cGUIAreaMasterData::getRepeatBonusType`, `nQuest::cGUIInfoData::getRepeatBonusType`, `nQuest::cGUIListData::getRepeatBonusType` |
| `REPEAT_BONUS_TYPE_EXP_UP` | 1 | 0 |  |
| `REPEAT_BONUS_TYPE_AREA_PT_UP` | 7 | 0 |  |
| `REPEAT_BONUS_TYPE_RIM_UP` | 8 | 0 |  |
| `REPEAT_BONUS_TYPE_GOLD_UP` | 9 | 0 |  |
| `REPEAT_BONUS_TYPE_RAND_REWARD_UP` | 10 | 0 |  |
| `REPEAT_BONUS_TYPE_NUM` | 11 | 0 |  |

### `nQuest::RET_DISABLE_ORDER_CONDITION_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RET_DIS_ORDER_CONDITION_TYPE_NONE` | 0 | 16 | `cQuestTask::cQuestProcess::checkIsEnemyFoundForOrder`, `cQuestTask::cQuestProcess::checkWaitOrder`, `cQuestTask::callbackStartWaitOrder` |
| `RET_DIS_ORDER_CONDITION_TYPE_QUEST_ORDER_MAX` | 1 | 0 |  |
| `RET_DIS_ORDER_CONDITION_TYPE_MAX_LEVEL` | 2 | 1 | `nQuest::getEnableOrderList` |
| `RET_DIS_ORDER_CONDITION_TYPE_JOB_LEVEL` | 4 | 1 | `nQuest::getEnableOrderList` |
| `RET_DIS_ORDER_CONDITION_TYPE_SOLO` | 8 | 2 | `nQuest::getEnableOrderList`, `sQuestManagerExt::callbackQuestProgressWorkSave` |
| `RET_DIS_ORDER_CONDITION_TYPE_MAIN_QUEST_CLEAR` | 16 | 0 |  |
| `RET_DIS_ORDER_CONDITION_TYPE_TUTORIAL_QUEST_CLEAR` | 32 | 0 |  |
| `RET_DIS_ORDER_CONDITION_TYPE_END_QUEST_CLEAR` | 64 | 0 |  |
| `RET_DIS_ORDER_CONDITION_TYPE_AREAMASTER_RANK` | 128 | 0 |  |
| `RET_DIS_ORDER_CONDITION_TYPE_SOLO_WITH_PAWN` | 256 | 2 | `nQuest::getEnableOrderList`, `sQuestManagerExt::callbackQuestProgressWorkSave` |
| `RET_DIS_ORDER_CONDITION_TYPE_TUTOR_QUEST_GROUP_01` | 512 | 0 |  |
| `RET_DIS_ORDER_CONDITION_TYPE_TUTOR_QUEST_GROUP_02` | 1024 | 0 |  |
| `RET_DIS_ORDER_CONDITION_TYPE_OUT_LEADER` | 2048 | 0 |  |
| `RET_DIS_ORDER_CONDITION_TYPE_UNKNOWN` | 4096 | 0 |  |
| `RET_DIS_ORDER_CONDITION_TYPE_CANNOT_PROGRESS_LEADER` | 8192 | 1 | `cQuestTask::getEnableOrderList` |
| `RET_DIS_ORDER_CONDITION_TYPE_PARTY_LARGE` | 16384 | 1 | `cQuestTask::getEnableOrderList` |
| `RET_DIS_ORDER_CONDITION_TYPE_PARTNER_PAWN` | 32768 | 1 | `nQuest::getEnableOrderList` |
| `RET_DIS_ORDER_CONDITION_TYPE_WQ_UNRELEASED_AREA` | 65536 | 0 |  |

### `nQuest::SV_QUEST_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SV_QUEST_TYPE_UNKNOWN` | 0 | 0 |  |
| `SV_QUEST_TYPE_LIGHT` | 1 | 0 |  |
| `SV_QUEST_TYPE_SET` | 2 | 0 |  |
| `SV_QUEST_TYPE_MAIN` | 3 | 3 | `cMainQuestManager::callbackClear`, `sQuestManagerExt::isClearedMainQuest`, `sQuestManagerExt::requestGetQuestCompleteList` |
| `SV_QUEST_TYPE_TUTORIAL` | 4 | 1 | `sQuestManagerExt::isClearedTutorialQuest` |
| `SV_QUEST_TYPE_TIME_LIMITED` | 5 | 0 |  |
| `SV_QUEST_TYPE_CYCLE_CONTENTS` | 6 | 0 |  |
| `SV_QUEST_TYPE_CYCLE_CONTENTS_QUEST` | 7 | 0 |  |
| `SV_QUEST_TYPE_WORLD_MANAGE` | 8 | 0 |  |
| `SV_QUEST_TYPE_TIME_GAIN` | 9 | 3 | `cEndContentsManager::callbackClear`, `cSeedGameSvConnection::OnPacket_S2C_PLAY_END_NOTICE`, `sQuestManagerExt::isClearedEndContents` |
| `SV_QUEST_TYPE_NUM` | 10 | 0 |  |

### `nQuest::RESULT_POINT_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RESULT_POINT_TYPE_NONE` | 0 | 0 |  |
| `RESULT_POINT_TYPE_ENEMY` | 1 | 0 |  |
| `RESULT_POINT_TYPE_EXTRA_BONUS` | 2 | 0 |  |
| `RESULT_POINT_TYPE_BREAK_REGION` | 3 | 0 |  |

### `nQuest::RESULT_REWARD_TYPE`

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `RESULT_REWARD_TYPE_NONE` | 0 | 0 |  |
| `RESULT_REWARD_TYPE_ITEM` | 1 | 0 |  |
| `RESULT_REWARD_TYPE_REGION_BREAK` | 2 | 0 |  |
| `RESULT_REWARD_TYPE_GOLD` | 3 | 0 |  |
| `RESULT_REWARD_TYPE_RIM` | 4 | 0 |  |
| `RESULT_REWARD_TYPE_JOB_POINT` | 5 | 0 |  |
| `RESULT_REWARD_TYPE_EXP` | 6 | 0 |  |
| `RESULT_REWARD_TYPE_BLOOD_ORB` | 7 | 0 |  |
| `RESULT_REWARD_TYPE_ABILITY` | 8 | 0 |  |
| `RESULT_REWARD_TYPE_EXTRA_JOB_POINT` | 9 | 0 |  |
| `RESULT_REWARD_TYPE_EXTRA_EXP` | 10 | 0 |  |
| `RESULT_REWARD_TYPE_MAX` | 11 | 0 |  |
<!-- feature:quests-enums end -->
