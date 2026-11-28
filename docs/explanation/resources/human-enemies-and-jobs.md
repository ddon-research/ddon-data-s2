# Human enemies and jobs

The player's jobs and the game's human enemies (enemies built like player characters, under `obj/hmem`) share one model of a character's stats. This page explains that model and the tables that fill it: the jobs' base stats and growth, the level curve, and how a human enemy is assembled from a preset, a skill list and an equipment list. The feature side is in [Jobs](../features/jobs.md) and [Enemies](../features/enemies.md).

!!! note "Evidence"
    The classes and fields are [DWARF](../../reference/glossary.md#dwarf)'s; job, [quest](../../reference/glossary.md#quest), area and item names come from the client's own tables and GMD text, as [ddon-extractor](../../reference/glossary.md#ddon-extractor) resolves them; the counts are the [PC client](../../reference/glossary.md#pc-client)'s files. What a field is *for* rests mostly on its DWARF name and its values, and the class pages mark each such meaning *[inferred](../../reference/glossary.md#inferred)*.

## One stat sheet for everyone

[`nJobParam::cJobInfo`](../../reference/data-classes/game-data-tables/nJobParam.cJobInfo.md) is a character's whole stat sheet: level and experience, physical and magic attack and defence, strength, the power to knock down, shake off and stun, constitution, guts, job points, five element resistances and some thirty resistances to the bad [object conditions](object-conditions.md). The player's nine jobs start from nine such sheets in [rJobBaseParam](../../reference/resource-classes/game-data-tables/rJobBaseParam.md), where every resistance is 0 and down power, shake power and guts are the same for all. A human enemy's level record, [`cHumanEnemyParam`](../../reference/data-classes/game-data-tables/cHumanEnemyParam.md), *is* such a sheet (the class derives from it) with the enemy's HP, guard and weapon power added. That shared base is why a human enemy fights with the same rules as a player of its job.

## How a job grows

| Table | What it holds |
| --- | --- |
| [rPlayerExpTable](../../reference/resource-classes/game-data-tables/rPlayerExpTable.md) | 80 levels: the total experience each needs (300 for level 2, 800 for level 3, ...) and the job points it gives |
| [rJobLevelUpTbl2](../../reference/resource-classes/game-data-tables/rJobLevelUpTbl2.md) | per job, the attack, defence, magic attack and magic defence gained in each band of ten levels |
| [rJobMasterCtrl](../../reference/resource-classes/game-data-tables/rJobMasterCtrl.md) | per job, its master: met from job level 18 through a quest ("Seeking the Master: Fighter") in an area (Hidell Plains), with the job's tactics trial |
| [rStatusGainTable](../../reference/resource-classes/game-data-tables/rStatusGainTable.md) | ability, HP, stamina and lost-timer gains bought with dogma |
| [rJumpParamTbl](../../reference/resource-classes/game-data-tables/rJumpParamTbl.md) | the jump's speed, gravity and damping, common and per job |
| [rMagicChantParam](../../reference/resource-classes/game-data-tables/rMagicChantParam.md) and [rMagicCommandWord](../../reference/resource-classes/game-data-tables/rMagicCommandWord.md) | how each spell of a magic job is chanted and released, and the 15 command words (RAGEDAGNI, JUPITERSPAIN, ...) a chant can ask for |
| [rPrologueHmStatus](../../reference/resource-classes/game-data-tables/rPrologueHmStatus.md) | the four prologue characters (Fighter, Hunter, Priest, Shield Sage) at level 15 |

## How a human enemy is assembled

A human enemy is a **preset** that points at two lists. [rHumanEnemyPreset](../../reference/resource-classes/game-data-tables/rHumanEnemyPreset.md)'s 57 presets each name a custom-skill list in [rHumanEnemyCustomSkill](../../reference/resource-classes/game-data-tables/rHumanEnemyCustomSkill.md) (four skills with their levels) and an equipment list in [rHumanEnemyEquip](../../reference/resource-classes/game-data-tables/rHumanEnemyEquip.md) (ten slots, from main weapon to accessory). The equipment is ordinary items of the item list, but items made for them: their names are the model they show, marked `人敵用` ("for human enemies"), as 9910 `ab210060` for a body armour. The preset adds an edit type for the body and three switches: no random face and body montage, no voice at the start of a battle, and a skill archive of its own.

The stats come from the enemy's own [rHumanEnemyParam](../../reference/resource-classes/game-data-tables/rHumanEnemyParam.md) file, one record per level (76 files, 924 records), and a spell-casting enemy carries a chant table of its own under `obj/hmem/magic_chant`.
