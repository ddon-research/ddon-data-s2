# Names

The game names its [stages](../glossary.md#stage), items, enemies, NPCs, [quests](../glossary.md#quest) and jobs in message files, never in the tables that hold them: a table row carries a number, and the number leads to a message. This page says how each kind of id finds its name, which files and fields carry the join, and how many ids each join resolves. The tables are one page per id space, the items one page per item category:

| Id space | Page | Ids | With a name | With an English name | With the Japanese |
| --- | --- | --- | --- | --- | --- |
| Stage numbers | [Stage names](stages.md) | 371 | 371 | 257 | 371 |
| Areas, lands, map spots | [Area, land and spot names](world-map.md) | 17, 3, 497 | all | 17, 3, 409 | all |
| Jobs | [Job names](jobs.md) | 11 | 11 | 11 | 11 |
| Items | [Item names](items/index.md) | 13,459 | 13,459 | 12,455 | 13,449 |
| Enemy ids and enemy groups | [Enemy names](enemies.md) | 367 ids, 292 groups | all | 363, 289 | 170, 121 |
| NPCs | [NPC names](npcs.md) | 704 | 700 | 405 | 562 |
| Quests | [Quest names](quests.md) | 1,355 | 1,355 | 929 | 826 |

Every table is also in [`names.tsv`](names.tsv) (space, id, key, file, EN, JP, the build the Japanese comes from), one row per id, for tools that join it.

## How a name resolves

A message file is an [rGUIMessage](../resource-classes/gui-and-text/rGUIMessage.md) (`.gmd`). [DWARF](../glossary.md#dwarf) gives its layout: `mIndexNum` index records (`INDEX`: the message's index, two hashes of the key), the key names (`mIndexNameBuffer`, such as `STAGE_NAME_1`) and `mMessageNum` UTF-8 messages (`mBufferTop`). A table names a message in one of two ways: by its **index** (the n-th message of the file) or by its **key** (a name the file's index records give it). The key often carries the id itself (`AREA_NAME_<area id>`); the index never does, so an index join needs the table row that holds it.

The joins, as [ddon-extractor](../glossary.md#ddon-extractor) makes them (its `ResourceMetadataLookupUtil` and the deserializers that call it), read again here from the raw files:

| Id space | Table (class), file | Field that names the message | Message file | By |
| --- | --- | --- | --- | --- |
| Stage | rStageList, `base/scr/stage_list.slt` | `Info::mMessageId` | `ui/gui_cmn/ui/00_message/common/stage_list.gmd` | index; the key `STAGE_NAME_<n>` gives the server's stage id |
| Stage's area | the area stage list, `game_common/scr/area_stage_list.ars` (stage number, area id) | the area id | `.../common/area_list.gmd` | key `AREA_NAME_<area id>` |
| Map spot | the area master and the layouts' spot ids | the spot id | `.../common/spot_name.gmd` | key `SPOT_NAME_<spot id>` |
| Land | the land list | the land id | `.../common/land_name.gmd` | index, land id - 1 |
| Job | every job id (`mJobId`, `job%02d`) | the job id | `.../common/job_name.gmd` | index, key `JOB_NAME_<n>` |
| Item | rItemList, `base/etc/itemlist.ipa` | the item's `mNameId` | `.../common/item_name.gmd` (and `ui/item_info/.../item_info.gmd` for the description) | index |
| Enemy group | rEnemyGroup, `game_common/param/enemy_group.emg` | `mMsgIndex` | `ui/gui_cmn/ui/00_message/enemy/enemy_name.gmd` | index |
| Enemy id | the enemy group whose `mEmList` holds the id | (the group's) | `enemy_name.gmd` | through the group |
| Named enemy | the server's named-enemy id | `namedparam_<id>` | `ui/gui_cmn/ui/00_message/named/named_param.gmd` | key (not tabled here) |
| NPC | rNpcLedgerList, `npc/npc_common/etc/npc/npc.nll` | `cItem::mNameId`, `mClassNameId` | `npc/npc_common/ui/00_message/npc/npc_name.gmd`, `npc_class_name.gmd` | index |
| NPC function | the ledger's `cInstitution::mInstitutionId` | the function id | `game_common/ui/00_message/npc/func_select_name.gmd` | key `FUNC_SELECT_NAME_<id>` (not tabled here) |
| Quest | the quest number, `q%08d` | (the file) | `quest/q<8>/ui/00_message/quest_info/q<8>_00.gmd` | message 0 |

The extractor joins more of the same kind (skills by `normal_skill_name_%02d.gmd` and `custom_skill_name_%02d.gmd` with the keys `NORMAL_SKILL_NAME_<job>_<n>`, abilities by `ABILITY_NAME_<n>`, achievements, furniture, tutorial guides, the [area master](../glossary.md#area-master)'s spot texts `area<n>_spot_info.gmd`), and uses these to name the ids other files carry: a layout's or a quest set's `NpcId`, `StageNo` and `QuestId`, an event's stage and quest, a warp's destination stage.

Two things the joins teach:

- **A key can name two messages.** A quest's name package keys its name and its order text with the same key (`q00000001_00_2` twice), so a join by key takes the same occurrence, not the first.
- **An enemy's name is its group's.** `EM_BASIC_INFO` has no message field; the name comes from the enemy group that lists the id, and 7 enemy archives of the build (`EM011068`, `EM011069`, `EM022001`, `EM070950`, `EM071400`, `EM100100`, `EM100101`) are in no group, so they have no name.

## Which text

DDON was published in Japanese only. The documented client, build 02030004, carries English text in its message files: a translation patch wrote it there, from the community's [riftcrystal DDON-Translation](https://github.com/riftcrystal/DDO-Translation) data (its `ui/00_message/**/*.toml` give each key's `old`, the game's Japanese, and `new`, the English). That repository has no licence file, so these pages take no text from it: *Name (EN)* is the text the 02030004 client's files hold, as they stand, and *Name (JP)* is read from unpatched clients:

- **build 02030010**, [season](../glossary.md#season) 2 like the documented build, has `ui/gui_cmn`, the stage list and the item list unpacked: it gives the Japanese of the stage, area, spot, land, job and item names;
- **build 01010004**, season 1, gives the Japanese of the enemy group (and so the enemy), NPC and quest names, through its own enemy group table and NPC ledger, so the groups, NPCs and quests season 2 added have none; where that build already holds a patch's English (a text with no kana or kanji), the cell is empty.

A JP text belongs to the same id as its EN text, never to the same position alone. Where a table row points at the message (a stage's `mMessageId`, an item's `mNameId`, an enemy group's `mMsgIndex`, an NPC's `mNameId` and `mClassNameId`), the Japanese comes through the unpatched build's own copy of that table, since the builds number their messages differently (the two `item_name.gmd` files part from message 1,554 on). Where the key or the file carries the id (areas, spots, jobs, lands, quests), the join is by the file's path and the key. A build that holds a table only packed (02030010's enemy group table and NPC ledger) or in another layout (01010004's item list and stage list) gives that table's ids no Japanese from an unpatched build (10 items, 174 enemy groups and 201 enemy ids); a name the patch left in Japanese fills some of them, below, so 10 items, 171 enemy groups and 197 enemy ids have none.

A name the patch left untranslated is the game's Japanese, not an English name, so its *Name (EN)* is empty. The patch marks most of them with the message's index after the text (`旧水汲み場〈231〉`); some of those are the developers' labels, with an id or file token in them (`st0000 テストステージ〈174〉`, `人敵用_wp311024_28〈11392〉`). The quests and a few enemies hold the Japanese without the mark (`古城の魔女`). A text with an English word in it is the patch's English, partly translated (`High Difficulty: 滴る気配`, `Catacombs（カスタム）01`), and stays. The EN cells of the 02030004 client:

| Id space | English | Partly translated | Japanese, marked | Developers' labels, marked | Japanese, unmarked |
| --- | --- | --- | --- | --- | --- |
| Stages | 257 | 0 | 34 | 80 | 0 |
| Map spots | 403 | 6 | 88 | 0 | 0 |
| Items | 12,455 | 0 | 289 | 715 | 0 |
| Enemy groups (enemy ids) | 289 (363) | 0 | 0 | 0 | 3 (4) |
| NPCs | 405 | 0 | 278 | 17 | 0 |
| Quests | 847 | 82 | 0 | 0 | 426 |

The areas, lands and jobs are all English; one NPC title (`npc_class_name.gmd`) is unmarked Japanese. Without its mark, the text checks the join: every such EN cell wholly in Japanese that has a JP cell equals it (34 stages, 88 spots, 519 items, 250 NPCs, 6 quests) but one, NPC 4701, whose season-1 name is another (神殿男：予備枠). Where no unpatched build gives the id a Japanese name, *Name (JP)* is that text of 02030004, and `names.tsv` names 02030004 as its build: 3 enemy groups (4 enemy ids), 43 NPCs and 420 quests.

## What the names settle

Several meanings the other pages had *[inferred](../glossary.md#inferred)* are names in the files: `st0100` is the stage list's stage 100, `STAGE_NAME_1` "Lestania" (レスタニア), a `FIELD` stage in area 1 (Hidell Plains): the map of [Lestania](../glossary.md#lestania), which is why it has the most splits and is the commonest warp destination ([stage layouts](../../explanation/resources/stage-layouts.md)). Stage 210 is "Clan Hall" (クラン拠点); the chant tables `job04` to `job06` are the Priest's, the Shield Sage's and the Sorcerer's (`job_name.gmd`); the enemy archives that share `em010100.pep` are Goblins (Sling Goblin, Goblin Leader, Goblin Bomber, Goblin Fighter).

## Sources

The files are read through their DWARF layouts: `rGUIMessage` for the message files, `rStageList::Info`, `rEnemyGroup`, `rItemList` and `rNpcLedgerList::cItem` for the tables; the order and widths of the fields match ddon-extractor's readers of the same files. The joins are ddon-extractor's (its lookup tables of message files and table files, and the metadata lookups its readers call), made again from the raw files.
