# Enemy behaviour tables

An enemy's model and motions make it look like a monster; a set of small tables beside them make it fight like one. They say where its body can be broken, when it flies into a rage, how it reacts to what the players do, where each of its shots comes from, and how a named variant ("Bounty Goblin") differs from the plain one. Most of them are one file per enemy, in the enemy's `params` folder. The feature side is [Enemies](../features/enemies.md) and [Combat](../features/combat.md).

!!! note "Evidence"
    The classes, fields and enumerators are [DWARF](../../reference/glossary.md#dwarf)'s; the names of the variants and of the enums' values come from the client's GMD text and tables, as [ddon-extractor](../../reference/glossary.md#ddon-extractor) resolves them; the counts are the [PC client](../../reference/glossary.md#pc-client)'s files. What a field is *for* rests mostly on its DWARF name and its values, and the class pages mark each such meaning *[inferred](../../reference/glossary.md#inferred)*.

## The body: parts and gauges

[rParentRegionStatusParam](../../reference/resource-classes/game-data-tables/rParentRegionStatusParam.md) divides an enemy into its large parts (374 files, up to ten parts each). A part has its own HP, and four gauges that fill as it is hit: shrink (a flinch), blow (a knock-back), down and shake, each with a maximum, a recovery speed and a timer after which it resets. A part can grow back once broken (51 of 942 do), and nearly every part passes its damage on to the main body. The HP is written in the file as five digits in Japanese number units (*man* 10⁴, *oku* 10⁸, ...) and the load joins them into one value of the eight-byte `HP_DATATYPE`. The finer hit regions inside a part are [rChildRegionStatusParam](../../reference/resource-classes/game-data-tables/rChildRegionStatusParam.md)'s.

How far a hit character flies is shared by everyone, in [rShrinkBlowValue](../../reference/resource-classes/game-data-tables/rShrinkBlowValue.md): for each damage type (blow, launch, slam, collapse, and each in the air) and level (low to very high), a horizontal and vertical speed and the gravity that brings it down.

## The mind: rage and reactions

[rRageTable](../../reference/resource-classes/game-data-tables/rRageTable.md) says when an enemy enrages: in a band of its HP, say from 85% down to 65%, it enters `MIND_ANGER`, for at most a number of frames (100 to 7200; most bands give 0, which reads as no limit *(inferred)*). [rReaction](../../reference/resource-classes/game-data-tables/rReaction.md) scripts its answers: each reaction waits for a trigger, checks up to four conditions (all of them or any one), and then picks one of up to four actions by chance, in a ground, air or down form. [rStatusCheck](../../reference/resource-classes/game-data-tables/rStatusCheck.md) and [rEvaluationTable](../../reference/resource-classes/game-data-tables/rEvaluationTable.md) add status checks and the weighting of seven evaluation categories; which checks and categories these are is not traced. What raging then adds to its attack is on [Per-enemy status tables](enemy-tables.md#rage).

## The attacks: shots and limits

An enemy's projectiles and spawned attack objects are **[shells](../../reference/glossary.md#shell)**. [rShotReqInfo](../../reference/resource-classes/game-data-tables/rShotReqInfo.md) says where each shot is fired from: the shot's group and index, a joint of the model and an offset. [rShotReqInfo2](../../reference/resource-classes/game-data-tables/rShotReqInfo2.md) does the same with three requests per shot and conditions on each, so that one shot can change with the fight:

| Flag | The request fires |
| --- | --- |
| `SHOT_REQ_TYPE_FURY`, `SHOT_REQ_TYPE_NO_FURY` | only when the enemy is enraged, or only when it is not |
| `SHOT_REQ_TYPE_EROSION_S` to `_LL`, `SHOT_REQ_TYPE_NO_EROSION` | at an [erosion](erosion.md) size, or without [erosion](../../reference/glossary.md#erosion) |
| `SHOT_REQ_TYPE_EROSION_ALIVE_PARTS_1` to `_4` | while that many eroded parts are alive |
| `SHOT_REQ_TYPE_CHECK_LIVE_REGION` | while a given region is alive |
| `SHOT_REQ_TYPE_CHECK_HP_RATE` | while the HP is between the request's two limits |

[rShlLimit](../../reference/resource-classes/game-data-tables/rShlLimit.md) caps how many shells of a kind may be alive at once.

## Named variants

[rNamedParam](../../reference/resource-classes/game-data-tables/rNamedParam.md) holds the 1,174 named variants any enemy may appear as. A variant has a name from the game's text ("Bounty", "Training", "Treasure Guard", "Mutated", "Dangerous") that goes before the enemy's name, after it or in its place, and a full set of stats as percentages of the plain enemy's: HP, experience, attack and defence, the gauges' endurance and the condition endurance. 100 means unchanged, and most fields of most variants are 100; a "Training" variant, for one, has 250% HP and gives no experience.
