# Erosion

Some enemies in the game are *Infected* or *Severely Infected*: a corrupted form of a familiar monster, larger than the healthy one, with regions on its body that can be broken and that grow back. The client calls this state **[erosion](../../reference/glossary.md#erosion)** in its code and files, and six small tables describe it. For readers who know the [resource lifecycle](lifecycle.md); the fields are on the [game-data table class pages](../../reference/data-classes/game-data-tables/index.md).

!!! note "Evidence"
    The classes and fields are [DWARF](../../reference/glossary.md#dwarf)'s; the enemy names come from the client's own enemy table (`emBaseInfo.ebi_sv`) and its GMD text, as [ddon-extractor](../../reference/glossary.md#ddon-extractor) resolves them; the counts are the [PC client](../../reference/glossary.md#pc-client)'s files, decoded the way each table's load reads them. What a field is *for* rests mostly on its DWARF name and its values, and the class pages mark each such meaning *[inferred](../../reference/glossary.md#inferred)*.

## Which enemies erode

An eroded enemy is its own enemy id, not a flag on a healthy one: em015012 is the Infected Gorecyclops and em015017 the Severely Infected Gorecyclops, each with its own folder of parameter files. That is why the erosion tables sit in the enemy folders, one file per enemy, while the two rules that every enemy shares sit in `em_common`.

The enemies come in two sizes, and each size has its own table:

| Table | Enemies (files) | What it gives each enemy |
| --- | --- | --- |
| [rErosionInfoRes](../../reference/resource-classes/game-data-tables/rErosionInfoRes.md) and [rErosionRegion](../../reference/resource-classes/game-data-tables/rErosionRegion.md) | 8: Infected and Severely Infected Gorecyclops, Griffin and Behemoth (em015012, em015017, em015306, em015310, em015712, em015717) and the Scourge (em020601, also under em071310) | the regrow and cancel timers, and the regions on the body |
| [rErosionSuperInfoRes](../../reference/resource-classes/game-data-tables/rErosionSuperInfoRes.md) | 3: the Severely Infected Gorecyclops, Griffin and Behemoth | four core points |
| [rErosionSmallInfoRes](../../reference/resource-classes/game-data-tables/rErosionSmallInfoRes.md) | 14: smaller kinds such as the Infected Hobgoblin (em010160), Infected Direwolf (em010209), Severely Infected Pixie (em010170) and Severely Infected Demon (em015910) | cancel timers and how much the body grows |
| [rErosionRegionScaleChange](../../reference/resource-classes/game-data-tables/rErosionRegionScaleChange.md) | every enemy, one file | how a region's size changes |
| [rErosionShakeConvert](../../reference/resource-classes/game-data-tables/rErosionShakeConvert.md) | every enemy, one file | how shaking the input buys core time |

## Regions, cores and growth

A large infected enemy carries its erosion in **regions**. Each region of [rErosionRegion](../../reference/resource-classes/game-data-tables/rErosionRegion.md) names up to three joints of the enemy's model, the [shell](../../reference/glossary.md#shell) (the game's word for a spawned attack object) fired when the region breaks and when it grows back, and the joints that swell while it is eroded. The regions fall into four categories, and the most dangerous enemies add a **core point** to each category in [rErosionSuperInfoRes](../../reference/resource-classes/game-data-tables/rErosionSuperInfoRes.md): its type, the damage rate it adjusts and when it appears, 30, 50, 70 and 90 for the four. The regions grow back on the four timers of [rErosionInfoRes](../../reference/resource-classes/game-data-tables/rErosionInfoRes.md), and the erosion ends on its cancel timers *(inferred from the member names)*.

The smaller infected kinds have no regions. Their one record says how long the erosion lasts and how much bigger the eroded body is: 14% to 30%, and slightly smaller again (77% to 107%) while the erosion is inactive. A player who clings to an eroded enemy and shakes the input gains core time by the rate of shaking, 60 per half step up to 540 *(inferred from the member names; what the core time does is not traced)*.

## Where erosion shows elsewhere

Erosion is also a condition a character can suffer: the bad conditions of the [object-condition system](object-conditions.md) include four erosion levels (`OCD_BAD_EROSION_LV1` to `OCD_BAD_EROSION_LVMAX`), and every job carries an erosion resistance in its [job parameters](human-enemies-and-jobs.md). An enemy's shots can also wait on erosion: [rShotReqInfo2](../../reference/resource-classes/game-data-tables/rShotReqInfo2.md)'s request flags fire a shot only at a given erosion size or while a number of eroded parts are still alive ([Enemy behaviour tables](enemy-behaviour-tables.md)). For enemies in general, see [Enemies](../features/enemies.md).
