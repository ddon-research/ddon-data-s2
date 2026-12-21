# NPC and dialogue enums

Every named enum of the NPC and dialogue headers (each prog header whose file name has `Npc`, `NPC` or `Talk`, less the [pawn](../glossary.md#pawn) headers, which the [pawn enums](../pawns/enums.md) page covers): 6 enums, 87 enumerators, with their values as [DWARF](../glossary.md#dwarf) gives them and the rendered code that names each. The meanings are in the enumerators' names; where the [NPCs and dialogue](../../explanation/features/npcs.md#types-and-categories) page draws more from them, it says so.

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names `<scope>::<enumerator>`, or the bare enumerator inside a member of its scope (anywhere, for a global enum). A [stub](../glossary.md#stub) names nothing, and a value the code compares by number is not counted, so the count is a floor: the talk's drivers (`nTalk::getNextState`, `funcId2TalkState`, `sTalkManager::moveNormalMsg`) are stubs, so most talk states show 0.

`nTalk::TALK_STATE` is the one that carries the feature: the state of a conversation, from `START_FLOW` and `GREETING` to one state per function an NPC runs (the shops, the inn, the job master, the crafts, the [clan](../glossary.md#clan)'s services). The ledger's function ids reach those states through an [ELF](../glossary.md#elf) table ([NPC numbers](numbers.md#the-functions)). The ledger's own values (unit types, function ids, institution types, voice types) and the conversation group types have no DWARF enum; [ddon-extractor](../glossary.md#ddon-extractor) names them. The two `ResStatus` enums are the file versions of [rNpcConstItem](../resource-classes/game-data-tables/rNpcConstItem.md) and [rNpcCustomSkill](../resource-classes/game-data-tables/rNpcCustomSkill.md).

Generated from the client's files; do not edit by hand.

<!-- feature:npcs-enums begin -->
### `nTalk::TALK_STATE`

In `nTalk.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TALK_STATE_NONE` | 0 | 3 | `cTalkState::cTalkState`, `cTalkState::getState`, `cTalkState::talkEnd` |
| `TALK_STATE_START_FLOW` | 1 | 0 |  |
| `TALK_STATE_GREETING` | 2 | 0 |  |
| `TALK_STATE_BASE` | 3 | 1 | `sTalkManager::isNormalTalk` |
| `TALK_STATE_QUEST_SELECT` | 4 | 0 |  |
| `TALK_STATE_QUEST` | 5 | 0 |  |
| `TALK_STATE_SPECIAL` | 6 | 0 |  |
| `TALK_STATE_CYCLE_SELECT` | 7 | 0 |  |
| `TALK_STATE_CYCLE` | 8 | 0 |  |
| `TALK_STATE_PAWN` | 9 | 0 |  |
| `TALK_STATE_SHOP_GENERAL` | 10 | 0 |  |
| `TALK_STATE_SHOP_ITEM` | 11 | 0 |  |
| `TALK_STATE_SHOP_EQUIP` | 12 | 0 |  |
| `TALK_STATE_SHOP_MATERIAL` | 13 | 0 |  |
| `TALK_STATE_INN` | 14 | 0 |  |
| `TALK_STATE_SHOP_WEAPON` | 15 | 0 |  |
| `TALK_STATE_SHOP_ARMOR` | 16 | 0 |  |
| `TALK_STATE_SKILL_ABILITY` | 17 | 0 |  |
| `TALK_STATE_JOB_CHANGE` | 18 | 0 |  |
| `TALK_STATE_GRAND_MISSION` | 19 | 0 |  |
| `TALK_STATE_PARTY_MAKE` | 20 | 0 |  |
| `TALK_STATE_CLAN_MAKE` | 21 | 0 |  |
| `TALK_STATE_CRAFT` | 22 | 0 |  |
| `TALK_STATE_BEAUTY_PARLOR` | 23 | 0 |  |
| `TALK_STATE_NEWS_PAPER` | 24 | 0 |  |
| `TALK_STATE_ORB_PL_POWER_UP` | 25 | 0 |  |
| `TALK_STATE_ORB_CREST` | 26 | 0 |  |
| `TALK_STATE_ORB_MATERIAL` | 27 | 0 |  |
| `TALK_STATE_AREA_MASTER` | 28 | 0 |  |
| `TALK_STATE_JOB_MASTER` | 29 | 0 |  |
| `TALK_STATE_BAZAAR` | 30 | 0 |  |
| `TALK_STATE_ITEM_BOX` | 31 | 0 |  |
| `TALK_STATE_DELIVERY_BOX` | 32 | 0 |  |
| `TALK_STATE_RIM_STONE` | 33 | 0 |  |
| `TALK_STATE_WARP_AREA` | 34 | 0 |  |
| `TALK_STATE_WARP_STAGE` | 35 | 0 |  |
| `TALK_STATE_WARP_GOLD_DRAGON` | 36 | 0 |  |
| `TALK_STATE_BOARD_LIGHT_QUEST` | 37 | 0 |  |
| `TALK_STATE_BOARD_EVENT_QUEST` | 38 | 0 |  |
| `TALK_STATE_BOARD_RANKING` | 39 | 0 |  |
| `TALK_STATE_WARP_BOUTO` | 40 | 0 |  |
| `TALK_STATE_WARP_DANGEON` | 41 | 0 |  |
| `TALK_STATE_HISTORY` | 42 | 0 |  |
| `TALK_STATE_PAWN_REVIVE` | 43 | 0 |  |
| `TALK_STATE_END_QUEST` | 44 | 0 |  |
| `TALK_STATE_REVIVAL_RECOVER` | 45 | 0 |  |
| `TALK_STATE_ITEM_BOX_EXT` | 46 | 0 |  |
| `TALK_STATE_STAMP_BONUS` | 47 | 0 |  |
| `TALK_STATE_ACCEPT_REWARD` | 48 | 0 |  |
| `TALK_STATE_GACHA` | 49 | 0 |  |
| `TALK_STATE_SECOND_PAWN` | 50 | 0 |  |
| `TALK_STATE_RECOVER_WEAK` | 51 | 0 |  |
| `TALK_STATE_CREATE_MY_PAWN` | 52 | 0 |  |
| `TALK_STATE_APPRAISE` | 53 | 0 |  |
| `TALK_STATE_PARTNER_PAWN` | 54 | 0 |  |
| `TALK_STATE_ORB_PL_POWER_UP2` | 55 | 0 |  |
| `TALK_STATE_ACHIEVEMENT` | 56 | 0 |  |
| `TALK_STATE_UNLOCK_JOB` | 57 | 0 |  |
| `TALK_STATE_BOX_GACHA` | 58 | 0 |  |
| `TALK_STATE_PAWN_EXPEDITION_SALLY` | 59 | 0 |  |
| `TALK_STATE_PAWN_EXPEDITION_REWARD` | 60 | 0 |  |
| `TALK_STATE_PP_SHOP` | 61 | 0 |  |
| `TALK_STATE_CLAN_BASE_MANAGE` | 62 | 0 |  |
| `TALK_STATE_TRANING_ROOM` | 63 | 0 |  |
| `TALK_STATE_PAWN_QUEST` | 64 | 0 |  |
| `TALK_STATE_CLAN_BASE_RELEASE` | 65 | 0 |  |
| `TALK_STATE_CLAN_DUNGEON` | 66 | 0 |  |
| `TALK_STATE_DEFINE_END` | 67 | 0 |  |
| `TALK_STATE_NUM` | 66 | 0 |  |

### `nTalk::cSelectData::SELECT_TYPE`

In `nTalk.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SELECT_TYPE_QUEST_SELECT` | 0 | 0 |  |
| `SELECT_TYPE_QUEST` | 1 | 0 |  |
| `SELECT_TYPE_FUNCTION` | 2 | 0 |  |
| `SELECT_TYPE_TALK` | 3 | 0 |  |
| `SELECT_TYPE_YESNO` | 4 | 0 |  |
| `SELECT_TYPE_COMMON` | 5 | 0 |  |

### `nTalk::cSelectData::SELECT_ITEM_YESNO`

In `nTalk.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SELECT_ITEM_YES` | 0 | 0 |  |
| `SELECT_ITEM_NO` | 1 | 0 |  |

### `cNpcConstItem::ResStatus`

In `rNpcConstItem.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 2 | 0 |  |

### `cNpcCustomSkill::ResStatus`

In `rNpcCustomSkill.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 5 | 0 |  |

### `uGUIGaugeNpcBase::MODE`

In `uGUIGaugeNpc.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MODE_INVALID` | 0 | 0 |  |
| `MODE_CHARACTER_LIFE` | 1 | 0 |  |
| `MODE_DEFENCE` | 2 | 1 | `uCharacter::createEnemyNpcHeadUI` |
| `MODE_CHARACTER` | 3 | 0 |  |
| `MODE_NPC` | 4 | 1 | `uCharacter::createEnemyNpcHeadUI` |
| `MODE_OM` | 5 | 1 | `cpUIOnHead::setupOmUI` |
| `MODE_PLAYER` | 6 | 0 |  |
| `MODE_NUM` | 7 | 0 |  |
<!-- feature:npcs-enums end -->
