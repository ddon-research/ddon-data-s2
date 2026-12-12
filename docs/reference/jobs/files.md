# Job files

Every file of the [PC client](../glossary.md#pc-client)'s dump (build 02030004, [`client/02030004-v2/`](/client/02030004-v2/), one JSON document per file) that a job, skill, ability or dogma orb reads, per job, with what each holds. How the jobs are built: [Jobs, skills and abilities](../../explanation/features/jobs.md).

!!! note "What is measured and what is inferred"
    The counts are measured over every file, through [ddon-extractor](../glossary.md#ddon-extractor)'s JSON (the field names in the tables are the extractor's). The job number is `nHuman::JOB_ENUM` (`JOB_ID_01` 1 to `JOB_ID_10` 10); the names are the messages of `job_name.gmd` (`JOB_NAME_1` "Fighter" to `JOB_NAME_10` "Spirit Lancer"), paired to the numbers by the keys' digits *([inferred](../glossary.md#inferred))*, which `jobMasterCtrl.jmc`'s `JobId` and `JobName` confirm for all ten.

Generated from the client's files (do not edit by hand): 102 files of 13 classes, and the ten archives `job01` to `job10`.

## Per job

<!-- names:jobs begin -->
| Job | Name | Name (JP) | `job%02d` entries | `job%02d.jlt2` | Custom skills (`.csd`) | Core skills (`.nsd`) | Chant files | Master [quest](../glossary.md#quest), area (rank) | Trial (`JobTutorialQuestId`) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | Fighter | ファイター | 104 | 22 rows | 14 | 11 |  | 60000050, Hidell Plains (0) | 60000003 |
| 2 | Seeker | シーカー | 92 | 22 rows | 14 | 14 |  | 60000054, Dowe Valley (5) | 60000005 |
| 3 | Hunter | ハンター | 152 | 22 rows | 14 | 12 |  | 60000052, Volden Mines (0) | 60000007 |
| 4 | Priest | プリースト | 138 | 22 rows | 14 | 9 | `job04.chant` | 60000051, Mysree Forest (0) | 60000004 |
| 5 | Shield Sage | シールドセージ | 168 | 22 rows | 14 | 13 | `job05.chant` | 60000053, Breya Coast (0) | 60000006 |
| 6 | Sorcerer | ソーサラー | 156 | 22 rows | 14 | 7 | `job06.chant`, `chantcommand.mgcc`, `magicword.mcw` | 60000055, Mysree Forest (5) | 60000008 |
| 7 | Warrior | ウォリアー | 111 | 22 rows | 14 | 10 |  | 60000057, Eastern Zandora (3) | 60000010 |
| 8 | Element Archer | エレメントアーチャー | 142 | 22 rows | 14 | 12 |  | 60000056, Deenan Woods (5) | 60000009 |
| 9 | Alchemist | アルケミスト | 190 | 22 rows | 10 | 13 |  | 60000058, Mergoda Ruins (6) | 60000011 |
| 10 | Spirit Lancer | スピリットランサー | 195 | none | 8 | 13 |  | 60200051, Farana Plains (0) | 60200050 |
<!-- names:jobs end -->

Every job starts at level 18 in `jobMasterCtrl.jmc` (`StartJobLevel`); the trials (`JobTutorialQuestId`, the table's last column) are 60000003 to 60000011 for jobs 1 to 9, in another order than the job numbers, and 60200050 for job 10. `base.jobbase` has nine rows, jobs 1 to 9; the Spirit Lancer has neither a row there nor a `.jlt2` in this dump.

Each archive `job%02d` holds four tables under `obj\pl\pl000000\param\`: `adjustparam\job<2>param` (rAdjustParam), `jump\job<2>jmpparam` (rJumpParamTbl), `shellparam\job<2>` (rShlParamList) and `stamina\job<2>` (rStaminaDecTbl); job 4, 5 and 6 add `magicchantparam\job<2>` (rMagicChantParam), and job 6 `chantcommand\chantcommand` (rMagicCommandList, 27 entries) and `chantcommand\magicword` (rMagicCommandWord, 15). The rest of each archive is the job's effects, textures, models, motions and sounds.

The skill archives `skill/custom_skill_data_<2>` and `skill/normal_skill_data_<2>` hold three entries each: the data and two message packages (the names and the descriptions).

## The level tables

| File | Rows | What a row holds |
| --- | --- | --- |
| `game_common/param/PlayerExpTable.exp` | 80, `Level` 0 to 79 | `NeedExp` (42,539,000 at the last), `GainJobPoint` (722,000 over all levels) |
| `base/.../jobleveluptbl/job<2>.jlt2` | 22 each, `Lv` 0 to 999 | the attack, defence, magic attack and magic defence gained from that level on (`cIncreaseParam2`) |
| `base/.../jobleveluptbl/base.jobbase` | 9 | one `cJobInfo` per job: the starting values (attack 27, 27, 30, 0, 18, 0, 30, 0, 18 for jobs 1 to 9) |

The `.jlt2`'s top rows, level 999 (attack, defence, magic attack, magic defence): job 1 500, 690, 200, 110; job 2 400, 400, 400, 400; job 3 590, 310, 300, 300; job 4 200, 120, 600, 590; job 5 110, 400, 300, 690; job 6 200, 120, 790, 580; job 7 690, 500, 200, 110; job 8 300, 300, 410, 590; job 9 300, 690, 210, 300.

## Skills and abilities

- **Custom skills** (`rCustomSkillData`): 14 for jobs 1 to 8, 10 for job 9, 8 for job 10; each has up to ten levels (`LvArray`: `NeedLv`, `NeedJp`). The Fighter's, by id: 1 Blink Strike, 4 Tusk Toss, 2 Cymbal Attack, 3 Skyward Lash, 7 Hindsight Slash, 8 Downthrust, 5 Sheltered Spike, 6 Compass Slash, 9 Moving Castle, 10 Intimate Strike, 11 Flowing Sword Flash, 12 Brave's Raid, 13 Pierce Slash, 14 Flowing Shield Spiral.
- **Core skills** (`rNormalSkillData`): 11, 14, 12, 9, 13, 7, 10, 12, 13, 13 for jobs 1 to 10. A row has `NeedLv`, `NeedJp` and `PreSkillIndex`, the skill it improves on: the Fighter's Onslaught, Guard Break, Jump Slash, Helm Splitter, Guard, Deflect, Linking Throw and Gouge are free; Dire Onslaught costs level 9 and 700 JP, Controlled Fall level 6 and 300 JP, Strong Guard Break level 13 and 1,200 JP after Guard Break.
- **Abilities**: `ability_data.abd` 452 (ids 1 to 460 in 3 runs; costs 1 to 15; 32 with `IsPawnDisable`), `ability_add_data.aad` 452 (the levels), `abilityinfo.abl` 461, 452 with parameters (`CORRECT_TYPE_ADD` 243, `CORRECT_TYPE_RATE` 355). No ability file names a job.

## Dogma orb boards

`ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_<who>_<n>_<part>.dgm`: elements per board and the orbs they ask for in all.

| Board | `tr` | `br1` | `br2` | `br3` | `br4` |
| --- | --- | --- | --- | --- | --- |
| `pl_1` | 5 (79) | 8 (300) | 8 (280) | 8 (220) | 8 (220) |
| `pl_2` | 5 (225) | 8 (1,360) | 8 (1,370) | 8 (1,130) | 8 (1,130) |
| `pl_3` | 5 (420) | 8 (5,170) | 8 (5,680) | 8 (4,260) | 8 (4,260) |
| `pl_4` | 5 (580) | 8 (17,600) | 8 (20,700) | 8 (15,900) | 8 (15,900) |
| `pawn_1` | 5 (79) | 8 (205) | 8 (205) | 8 (185) | 8 (185) |
| `pawn_2` | 5 (225) | 8 (935) | 8 (900) | 8 (740) | 8 (740) |
| `pawn_3` | 5 (420) | 8 (3,610) | 8 (3,710) | 8 (3,070) | 8 (3,070) |
| `pawn_4` | 5 (580) | 8 (13,500) | 8 (16,250) | 8 (11,400) | 8 (11,400) |

`mParamType` over the 296 elements: 1 (39), 2 (61), 3 (24), 4 (24), 5 (24), 6 (24), 7 (10), 8 (7), 9 (32), 10 (8), 13 (12), 14 (1), 15 (2), 16 (2), 17 (4), 18 (2), 19 (20). The [ELF](../glossary.md#elf) names each board's resource (`RES_ID_DGMORBRES_PL_1_TR_DGM` to `RES_ID_DGMORBRES_PAWN_4_BR4_DGM`, 40 names).
