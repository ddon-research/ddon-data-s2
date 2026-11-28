# Object conditions

Poison, sleep, petrification, a lowered defence, a magick shield: every buff and ailment a character can carry is one **object condition** in the client, written "Ocd" in its class and file names after the namespace that holds them, `nObjCondition`. Seven tables decide which conditions exist, how they interact, and how each character resists them. For readers who know the [resource lifecycle](lifecycle.md); the fields are on the [game-data table class pages](../../reference/data-classes/game-data-tables/index.md).

!!! note "Evidence"
    The classes, fields and enumerators are [DWARF](../../reference/glossary.md#dwarf)'s (`nObjCondition::OCD_BAD_TYPE`, `OCD_GOOD_NUM`, `OCD_BAD_NUM`); the counts are the [PC client](../../reference/glossary.md#pc-client)'s files, decoded the way each table's load reads them. The group of an id is read from the values, which match the DWARF counts exactly. What a field is *for* rests mostly on its DWARF name, and the class pages mark each such meaning *[inferred](../../reference/glossary.md#inferred)*.

## A condition's id says its group

Each condition has an id whose high bits name its group and whose low bits count within it. The bad conditions are the only group DWARF spells out: `OCD_BAD_POISON` is 4097 (0x1001), `OCD_BAD_ITEM_SEAL` 4127. The other groups are known from their counts, which the tables repeat in their own array sizes:

| Group | Ids | Count | Examples |
| --- | --- | --- | --- |
| good | 1 to 27 | 27 (`OCD_GOOD_NUM`) | not named in DWARF |
| bad | 4097 to 4127 | 31 (`OCD_BAD_NUM`) | poison, slow, sleep, faint, wet, oil, seal, curse, stone, gold, freeze, electric, the defence and attack losses, four [erosion](../../reference/glossary.md#erosion) levels, item seal |
| enchant | 8193 to 8197 | 5 | not named |
| human | 12289 to 12297 | 9 | not named |
| enemy | 16385 to 16387 | 3 | not named |

Every table below keys its records by this id, so one id ties a condition's rules, its immunity and its behaviour on a given character together.

## The rules, and each character's share

The rules that hold for everyone are in one file, [rOcdPriorityParam](../../reference/resource-classes/game-data-tables/rOcdPriorityParam.md): for each of the 75 conditions its class and rank, whether it can stack and how often, and which conditions of each group it removes when it lands. Its five flag arrays have exactly 27, 31, 5, 9 and 3 entries, which is how the group sizes above are known.

How a condition behaves on a particular character is per character. [rOcdStatusParamRes](../../reference/resource-classes/game-data-tables/rOcdStatusParamRes.md) has one file for each enemy, for the player and for the enemy commons (376 files), and in each a record per condition: whether it takes effect at all, how much buildup it needs (1000 by default), how long it lasts once it lands and how it cures. The game keeps a second copy of these values beside them and refreshes it whenever it sets them, to catch memory tampering (`cOcdParamRes`). [rOcdImmuneParamRes](../../reference/resource-classes/game-data-tables/rOcdImmuneParamRes.md) adds, per enemy, how much harder each condition gets to apply every time it lands (a rate of 1.1 to 7.5, five times).

Two small tables set a **rank** for the condition: [rOcdIrAdj](../../reference/resource-classes/game-data-tables/rOcdIrAdj.md) by level (rank 1 at level 1, 20 at level 96) and [rOcdIrAdjPL](../../reference/resource-classes/game-data-tables/rOcdIrAdjPL.md) by item rank on the player's side. [rOcdElectricParam](../../reference/resource-classes/game-data-tables/rOcdElectricParam.md) names, per enemy, the joints the electric condition shows on.

## Resistances elsewhere

A character's resistance to each bad condition is part of its job parameters, not of these tables: [`nJobParam::cJobInfo`](../../reference/data-classes/game-data-tables/nJobParam.cJobInfo.md) has a resistance field for nearly every bad condition (poison, slow, sleep, stun, wet, oil, seal, curse, soft body, stone, gold, the defence losses, erosion, item seal), and a named enemy variant scales its whole condition endurance by [rNamedParam](../../reference/resource-classes/game-data-tables/rNamedParam.md)'s `mOcdEndurance`. See [Human enemies and jobs](human-enemies-and-jobs.md) and [Combat](../features/combat.md).
