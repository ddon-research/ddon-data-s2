# How a stage is put together

What makes up a [stage](../../reference/glossary.md#stage), how the game finds its pieces, and how stages connect into one world. For readers who know the [resource lifecycle](lifecycle.md); what a stage places in itself is [Stage layouts](stage-layouts.md), and how the world plays is [The world](../features/world.md).

!!! note "Evidence"
    The classes, members and load order are [DWARF](../../reference/glossary.md#dwarf)'s and the game's load code. Names of stages, areas and spots come from the game's own tables and their messages (`stage_list.slt` with `stage_list.gmd`, `field_area_list.fal` with `field_area_name.gmd`), as [ddon-extractor](../../reference/glossary.md#ddon-extractor) decodes them. Counts are over the [PC client](../../reference/glossary.md#pc-client)'s files. A meaning that rests on a member's name only is marked *[inferred](../../reference/glossary.md#inferred)* on the class pages.

## The stage list names every stage

Every table about stages keys on one number, the stage number, and the [stage list](../../reference/resource-classes/stage-and-map/rStageList.md) is where that number is defined. It has 371 stages, and each record gives the stage's type, its recommended level, a content version and the index of its name in `stage_list.gmd`. That index is how a number becomes a place: stage 100 is [Lestania](../../reference/glossary.md#lestania), the great field; 200 is The White Dragon Temple; 201 the Audience Chamber. Most stages are dungeons (292, by ddon-extractor's names for the types); 11 are fields, 55 safe areas and 10 [lobbies](../../reference/glossary.md#lobby).

## The stage info is the hub

When a stage loads, its first file is its [stage info](../../reference/resource-classes/stage-and-map/rStageInfo.md), `stNNNN.sti`, and nearly everything in it is a reference to another resource. Following those references is the quickest way to see what a stage is made of:

| What | Resource | Example path |
| --- | --- | --- |
| Scenery models, light and filters | `rScheduler` | `scr\rm\rm004\sdl\rm004_m01` |
| Ground and walls to collide with | [rCollision](../../reference/resource-classes/collision-and-physics/rCollision.md), up to three scenery and three effect meshes | `scr\rm\rm004\collision\rm004_00_h01` |
| Where the AI can walk | [rNavigationMesh](../../reference/resource-classes/stage-and-map/rNavigationMesh.md) | `scr\rm\rm004\etc\rm004_01_nav` |
| Where players appear | [rStartPos](../../reference/resource-classes/stage-and-map/rStartPos.md) | `scr\st0360\etc\st0360` |
| Sky and weather | [rWeatherStageInfo](../../reference/resource-classes/stage-and-map/rWeatherStageInfo.md), [rWeatherParamInfoTbl](../../reference/resource-classes/stage-and-map/rWeatherParamInfoTbl.md) | `scr\sky\w_st_def` |
| Places that switch light, effects, sound | [rZone](../../reference/resource-classes/stage-and-map/rZone.md), several | `effect\zon\pd\c_pd003_00` |
| Named places | [rLocationData](../../reference/resource-classes/stage-and-map/rLocationData.md) | `scr\st0910\etc\st0910` |
| What hides what from drawing | [rOccluderEx](../../reference/resource-classes/stage-and-map/rOccluderEx.md) | `scr\rm\rm105\etc\rm105_occ00` |

The paths show a second level of naming: a stage is built from **rooms** and **pieces** (`rm004`, `pd003`) that several stages share, so the same scenery serves a dungeon and its variants. The placed content, enemies, NPCs and objects, is not in the stage info at all: it comes from the layout files of [Stage layouts](stage-layouts.md), and the [group parameter lists](../../reference/resource-classes/stage-and-map/rLayoutGroupParamList.md) say when each group of it appears.

## Three ways to build a stage from parts

A small stage names its pieces directly in its stage info. Larger stages are built from parts, in one of two ways.

**Customizable stages** (159 of them) are assembled from interchangeable parts. The stage's [rStageCustom](../../reference/resource-classes/stage-and-map/rStageCustom.md) is the plan: it names a parts resource, which the load creates at once, and lists the stage's areas, each with an area number, a filter and a layout group. The parts resource, [rStageCustomPartsEx](../../reference/resource-classes/stage-and-map/rStageCustomPartsEx.md) in 154 stages and the older [rStageCustomParts](../../reference/resource-classes/stage-and-map/rStageCustomParts.md) in 5, gives each part the same kind of file list the stage info gives a whole stage (model, collisions, light, navigation mesh, effects, zones), with a size and an offset so the parts join end to end. The extended form adds lighting by area: each part is divided by zone shapes into areas, and each area picks a pattern of colour fog, hemisphere light and infinite light, each with a day and a night value.

**Jointed fields** (8 of them) are cut into a grid. An [rStageJoint](../../reference/resource-classes/stage-and-map/rStageJoint.md) gives the grid's origin, its cell size and counts, and an area index for every cell; each area's record names the files that area loads, and one more record holds what stays loaded everywhere. The layout files of such a stage are split along the same kind of grid (`st0123_16m19n` is split 16, 19), so only what is near the player needs to be loaded *(inferred: the grids)*.

## How stages connect

The world is three **lands**, Lestania, Bloodbane Isle and Phindym ([rLandInfo](../../reference/resource-classes/stage-and-map/rLandInfo.md)), made of 17 **areas** such as Hidell Plains and Mysree Forest. The [field area list](../../reference/resource-classes/stage-and-map/rFieldAreaList.md) groups stages into five **field areas**: each names its field stages (Phindym's are Farana Plains, Elan Water Grove, Kingal Canyon and Morrow Forest) and the stages that belong to it, such as the residences of Mergoda.

Moving between stages has two tables of routes. Each stage has an [rStageAdjoinList](../../reference/resource-classes/stage-and-map/rStageAdjoinList.md): for every stage it can lead to, the next stage on the way and the jump positions where a player crossing in is put. Over the 297 files that is 67,623 routes, and most of them run through Lestania, the field every region opens onto. Each field area has an [rFieldAreaAdjoinList](../../reference/resource-classes/stage-and-map/rFieldAreaAdjoinList.md) with its own exits, some opened only by a [quest](../../reference/glossary.md#quest) flag (quest 70020001, flag 1523, gates 412 of them).

The warp menu is a third route: the [warp locations](../../reference/resource-classes/stage-and-map/rWarpLocation.md) list 70 destinations, each a spot the GMD names (Outside the Audience Chamber, the Craft Room), the stage and start position it puts the player at, and where its icon sits on the map. Doors and warp objects inside a stage name their destination the same way, by a stage and a start position number.

## How the map shows it

The map screen reads its own tables. The [stage map](../../reference/resource-classes/stage-and-map/rStageMap.md) lists each stage's map parts and where they join; a [map setting](../../reference/resource-classes/stage-and-map/rGUIMapSetting.md) per map says how its textures tile onto the world and which floor to show, by an oriented box per floor; the [field map data](../../reference/resource-classes/stage-and-map/rFieldMapData.md) adds the labels, caves, doors and area warps drawn on the field map, each shown by a quest; and [stage-to-spot](../../reference/resource-classes/stage-and-map/rStageToSpot.md) puts each stage at a spot of the world map with its recommended level.
