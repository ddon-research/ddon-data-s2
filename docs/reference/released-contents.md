# Released contents

Many features of the game stay closed to a character until the server releases them: the game menu greys an entry out, a quest board turns the player away, a job master offers no training. The client calls each such feature a *released content* (`CONTENTS_RELEASE`) and knows it by a number from 1 to 58. This page says how the client learns which contents a character has, where it reads them, and what each number opens. The addresses are the PS4 build 02020005's, whose DWARF names the functions; the 2.3 client's message and error tables give the same numbers.

## How the client learns them

The client keeps the character's contents in one bit set, `sQuestManagerExt::mReleaseContents`, a `nDDOUtility::cBitSet<59>`: one bit per number from 0 to 58. Two routes set a bit, and none clears one while the game runs (`sQuestManagerExt::finalGame` 0x810E30 empties the set as the client leaves the game):

- **The server's notice.** `S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NTC` carries a list of `CDataCharacterReleaseElement`, each one number (`m_unReleaseElementNo`, u32). Its handler, `cSeedGameSvConnection::OnPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE` 0x2EA0C0, sets the bit of each number up to 58 and drops the rest. It only adds: a server that sends the whole list at login and each new content as it is released sends the same set either way.
- **A quest's result command.** The quest result `ReleaseAnnounce` (result 81, `cQuestTask::cQuestProcess::resultReleaseAnnounce` 0x1B6560), with the content's number as its first parameter, sets the bit itself. If the bit was not set yet, it shows the release announcement: the title message 251 of the announcement messages, and the content's name, the message `RELEASE_CONTENT_<number>` of `ui/00_message/common/release_content.gmd` (`gui_cmn.arc`). For 54 (Elan Water Grove's world quests) in area 14 and 55 (Farana Plains' world quests) in area 15 it also asks the server for the area's world quests again (`sQuestManagerExt::forceGetSetQuestList`). A helper in another player's quest (`cQuestTask::isHelper`) gets neither.

The server never learns of the second route: the client sends nothing back. A server that releases contents by a quest's clear keeps them itself and sends them again at the next login.

## What reads them

`sQuestManagerExt::isEnableContents` 0x82B110 tests any number; NPC functions released by a content test it through `sNpcManager::isEnableFunction` 0x7F3010 (function 50 reads its content from `nNpc::FuncReleaseTable`). The rest read one bit each, inlined:

| Number | Test | Read by |
| --- | --- | --- |
| 1 | `isEnableParty_Invite`, `isEnableMenu_MatchingProf` | the party list's and the sub-menu's invitations, the game menu's Matching Profile, the Arisen card |
| 1 or 2 | `isEnableMenu_Party` | the game menu's Party entry |
| 2 | `isEnableMenu_Pawn` | the game menu's Pawn entry, the sub-menu, the pop-up top selection |
| 3 | `isEnableSetQuest` | the world quests' lists, the area master's top page, the quest selection talk |
| 4 | `isEnableCycleQuest` | the grand missions' markers, entry invitations and Lestania News' join button |
| 6 | `isEnableMenu_VisualEquip` | Status / Equipment's dress slots (`uGUICharacter::setup`) |
| 7 | `isEnableMenu_Newspaper` | the game menu's Lestania News, the quick match selection |
| 8 | `isEnableMenu_Master` | the game menu's Job Training Log (also open while a job master's training is under way) |
| 9 | `isEnableMenu_RimWarp` | the game menu's Rift Teleport, Lestania News' warp buttons |
| 12 | `isEnableRimStone` | touching a riftstone |
| 13 | `isEnableLightQuest` | the quest boards (`cpOmNoticeBorad`, the clan quest board), the board quest list |
| 15 | `isEnableAreaMaster` | the game menu's area master entry, the area point and rank-up notices |
| 27 | `isEnableMenu_Clan`, `isEnableClan` | the game menu's Clan entry, clan invitations, the clan quest board |
| 28 | `isEnableMenu_Option` | the game menu's options, the map's direct links |
| 34 | `isEnableQuickParty` | Quick Party |
| 48 | `isChangeBgmIsland` | Bloodbane Isle's stage music |
| 49 | `isEnableMyRoom` | the quest check `IsReleaseMyRoom` |
| 57 | `isEnablePlayPoint` | play points on Status, Skills and the experience gauge |

## The numbers

The name is the stem of the 2.3 client's error code for a content not released (`ERROR_CODE_CONTENTS_RELEASE_NOT_<name>`, 42000 to 42052, one per number in order); 58 has no error code. The message is the 2.3 client's `RELEASE_CONTENT_<number>`, the name its announcement shows; *(none)* where the message file has none. Numbers 14, 30, 31 and 35 have neither. Later clients add numbers past 58, which this client drops.

| Number | Name | Release announcement | Error code |
| --- | --- | --- | --- |
| 1 | `PARTY_PLAY_WITH_PLAYER` | Party Play (With Other Players) | `ERROR_CODE_CONTENTS_RELEASE_NOT_PARTY_PLAY_WITH_PLAYER` (42000) |
| 2 | `PARTY_PLAY_WITH_PAWN` | Pawn and Party Play | `ERROR_CODE_CONTENTS_RELEASE_NOT_PARTY_PLAY_WITH_PAWN` (42001) |
| 3 | `WORLD_QUEST` | World Quests | `ERROR_CODE_CONTENTS_RELEASE_NOT_WORLD_QUEST` (42002) |
| 4 | `GRAND_MISSION` | Grand Missions | `ERROR_CODE_CONTENTS_RELEASE_NOT_GRAND_MISSION` (42003) |
| 5 | `EXTREME_MISSION` | Extreme Missions | `ERROR_CODE_CONTENTS_RELEASE_NOT_EXTREME_MISSION` (42004) |
| 6 | `VISUAL_EQUIP` | Dress Equipment | `ERROR_CODE_CONTENTS_RELEASE_NOT_VISUAL_EQUIP` (42005) |
| 7 | `RESTANIA_NEWS` | Lestania News | `ERROR_CODE_CONTENTS_RELEASE_NOT_RESTANIA_NEWS` (42006) |
| 8 | `MASTER_HUNDBOOK` | Job Training Log | `ERROR_CODE_CONTENTS_RELEASE_NOT_MASTER_HUNDBOOK` (42007) |
| 9 | `RIM_WARP` | Rift Teleport | `ERROR_CODE_CONTENTS_RELEASE_NOT_RIM_WARP` (42008) |
| 10 | `BLOOD_ORB_TRADE` | Dragon Force Augmentation | `ERROR_CODE_CONTENTS_RELEASE_NOT_BLOOD_ORB_TRADE` (42009) |
| 11 | `PAWN_CRAFT` | Craft | `ERROR_CODE_CONTENTS_RELEASE_NOT_PAWN_CRAFT` (42010) |
| 12 | `RIM_STONE` | Riftstone | `ERROR_CODE_CONTENTS_RELEASE_NOT_RIM_STONE` (42011) |
| 13 | `QUEST_BOARD` | Quest Board | `ERROR_CODE_CONTENTS_RELEASE_NOT_QUEST_BOARD` (42012) |
| 15 | `AREA_MASTER` | Area Master | `ERROR_CODE_CONTENTS_RELEASE_NOT_AREA_MASTER` (42013) |
| 16 | `QUEST_HINT` | Area Master World Quest | `ERROR_CODE_CONTENTS_RELEASE_NOT_QUEST_HINT` (42014) |
| 17 | `HIGH_LEVEL_JOB_ORDER_FOR_FIGHTER` | Fighter Job Training | `ERROR_CODE_CONTENTS_RELEASE_NOT_HIGH_LEVEL_JOB_ORDER_FOR_FIGHTER` (42015) |
| 18 | `HIGH_LEVEL_JOB_ORDER_FOR_HUNTER` | Hunter Job Training | `ERROR_CODE_CONTENTS_RELEASE_NOT_HIGH_LEVEL_JOB_ORDER_FOR_HUNTER` (42016) |
| 19 | `HIGH_LEVEL_JOB_ORDER_FOR_PRIEST` | Priest Job Training | `ERROR_CODE_CONTENTS_RELEASE_NOT_HIGH_LEVEL_JOB_ORDER_FOR_PRIEST` (42017) |
| 20 | `HIGH_LEVEL_JOB_ORDER_FOR_SHIELD_SAGE` | Shield Sage Job Training | `ERROR_CODE_CONTENTS_RELEASE_NOT_HIGH_LEVEL_JOB_ORDER_FOR_SHIELD_SAGE` (42018) |
| 21 | `HIGH_LEVEL_JOB_ORDER_FOR_SEEKER` | Seeker Job Training | `ERROR_CODE_CONTENTS_RELEASE_NOT_HIGH_LEVEL_JOB_ORDER_FOR_SEEKER` (42019) |
| 22 | `HIGH_LEVEL_JOB_ORDER_FOR_SORCERER` | Sorcerer Job Training | `ERROR_CODE_CONTENTS_RELEASE_NOT_HIGH_LEVEL_JOB_ORDER_FOR_SORCERER` (42020) |
| 23 | `HIGH_LEVEL_JOB_ORDER_FOR_WARRIOR` | Warrior Job Training | `ERROR_CODE_CONTENTS_RELEASE_NOT_HIGH_LEVEL_JOB_ORDER_FOR_WARRIOR` (42021) |
| 24 | `HIGH_LEVEL_JOB_ORDER_FOR_ELEMENT_ARCHER` | Element Archer Job Training | `ERROR_CODE_CONTENTS_RELEASE_NOT_HIGH_LEVEL_JOB_ORDER_FOR_ELEMENT_ARCHER` (42022) |
| 25 | `HIGH_LEVEL_JOB_ORDER_FOR_ALCHEMIST` | Alchemist Job Training | `ERROR_CODE_CONTENTS_RELEASE_NOT_HIGH_LEVEL_JOB_ORDER_FOR_ALCHEMIST` (42023) |
| 26 | `JOB_CHANGE` | Change Vocations | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_CHANGE` (42024) |
| 27 | `CLAN` | Create and Join Clans | `ERROR_CODE_CONTENTS_RELEASE_NOT_CLAN` (42025) |
| 28 | `MAIN_MENU` | (none) | `ERROR_CODE_CONTENTS_RELEASE_NOT_MAIN_MENU` (42026) |
| 29 | `CREATE_SECOND_PAWN` | 戦徒の契り | `ERROR_CODE_CONTENTS_RELEASE_NOT_CREATE_SECOND_PAWN` (42027) |
| 32 | `PARTY_MENU` | 冒険仲介係 | `ERROR_CODE_CONTENTS_RELEASE_NOT_PARTY_MENU` (42028) |
| 33 | `MAIN_MENU_ARISEN_PROFIEL` | Matching Profile | `ERROR_CODE_CONTENTS_RELEASE_NOT_MAIN_MENU_ARISEN_PROFIEL` (42029) |
| 34 | `MAIN_MENU_QUICK_PARTY` | Quick Party | `ERROR_CODE_CONTENTS_RELEASE_NOT_MAIN_MENU_QUICK_PARTY` (42030) |
| 36 | `ORB_ENEMY` | (none) | `ERROR_CODE_CONTENTS_RELEASE_NOT_ORB_ENEMY` (42031) |
| 37 | `JOB_ORB_TREE` | Job Orb Tree | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE` (42032) |
| 38 | `JOB_ORB_TREE_FIGHTER` | Fighter Job Orb Tree | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE_FIGHTER` (42033) |
| 39 | `JOB_ORB_TREE_HUNTER` | Hunter Job Orb Tree | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE_HUNTER` (42034) |
| 40 | `JOB_ORB_TREE_PRIEST` | Priest Job Orb Tree | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE_PRIEST` (42035) |
| 41 | `JOB_ORB_TREE_SHIELD_SAGE` | Shield Sage Job Orb Tree | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE_SHIELD_SAGE` (42036) |
| 42 | `JOB_ORB_TREE_SEEKER` | Seeker Job Orb Tree | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE_SEEKER` (42037) |
| 43 | `JOB_ORB_TREE_SORCERER` | Sorcerer Job Orb Tree | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE_SORCERER` (42038) |
| 44 | `JOB_ORB_TREE_WARRIOR` | Warrior Job Orb Tree | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE_WARRIOR` (42039) |
| 45 | `JOB_ORB_TREE_ELEMENT_ARCHER` | Element Archer Job Orb Tree | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE_ELEMENT_ARCHER` (42040) |
| 46 | `JOB_ORB_TREE_ALCHEMIST` | Alchemist Job Orb Tree | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE_ALCHEMIST` (42041) |
| 47 | `WORLD_QUEST_KOTOU` | Bloodbane Isle World Quests | `ERROR_CODE_CONTENTS_RELEASE_NOT_WORLD_QUEST_KOTOU` (42042) |
| 48 | `CHANGE_BGM_ISLAND` | (none) | `ERROR_CODE_CONTENTS_RELEASE_NOT_CHANGE_BGM_ISLAND` (42043) |
| 49 | `MY_ROOM` | My Room | `ERROR_CODE_CONTENTS_RELEASE_NOT_MY_ROOM` (42044) |
| 50 | `BAGGAGE` | (none) | `ERROR_CODE_CONTENTS_RELEASE_NOT_BAGGAGE` (42045) |
| 51 | `HIGH_LEVEL_JOB_ORDER_FOR_JOB_10` | スピリットランサーのジョブ修練 | `ERROR_CODE_CONTENTS_RELEASE_NOT_HIGH_LEVEL_JOB_ORDER_FOR_JOB_10` (42046) |
| 52 | `JOB_ORB_TREE_JOB_10` | スピリットランサーのジョブオーブツリー | `ERROR_CODE_CONTENTS_RELEASE_NOT_JOB_ORB_TREE_JOB_10` (42047) |
| 53 | `WORLD_QUEST_SINSYOKUMORI` | モロー樹林ワールドクエスト | `ERROR_CODE_CONTENTS_RELEASE_NOT_WORLD_QUEST_SINSYOKUMORI` (42048) |
| 54 | `WORLD_QUEST_KIREIMORI` | エラン水林ワールドクエスト | `ERROR_CODE_CONTENTS_RELEASE_NOT_WORLD_QUEST_KIREIMORI` (42049) |
| 55 | `WORLD_QUEST_HEIGEN` | ファーラナ平原ワールドクエスト | `ERROR_CODE_CONTENTS_RELEASE_NOT_WORLD_QUEST_HEIGEN` (42050) |
| 56 | `WORLD_QUEST_KEIKOKU` | キンガル峡谷ワールドクエスト | `ERROR_CODE_CONTENTS_RELEASE_NOT_WORLD_QUEST_KEIKOKU` (42051) |
| 57 | `PLAY_POINT` | Play Points | `ERROR_CODE_CONTENTS_RELEASE_NOT_PLAY_POINT` (42052) |
| 58 | `TREASURE_POINT` | エリア目視調査 | (none) |

How a quest releases a content is on [Quests](../explanation/features/quests.md); the NPCs' functions are on [NPCs](../explanation/features/npcs.md).
