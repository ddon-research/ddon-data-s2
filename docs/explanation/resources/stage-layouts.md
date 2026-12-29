# Stage layouts

How a [stage](../../reference/glossary.md#stage) says what stands in it: where enemies spawn, where NPCs wait, and where the doors, warps, chests and gathering points are. For readers who know the [resource lifecycle](lifecycle.md); the fields are on the [layout data class pages](../../reference/data-classes/stage-and-map/layout.md).

!!! note "Evidence"
    The classes, fields and load order are [DWARF](../../reference/glossary.md#dwarf)'s and the reconstruction's bodies (`rLayout::load`, `rLayout::SetInfo::load`, each `cSetInfo*::load` and `applyParam`). The counts are the 13,648 `.lot` files of the [PC client](../../reference/glossary.md#pc-client), build 02030004, decoded the way that code reads them. What a field is *for* rests mostly on its DWARF name and its values; the class pages mark each such meaning *[inferred](../../reference/glossary.md#inferred)* with its source.

## A stage is many small files

A stage's layout is not one file. Each `.lot` file holds the records of one **split** of the stage and one **layout group** of one **type**, and the file's name says which: `st0123_16m19n_p13` is stage 123, split z 16 and x 19, plan group 13 (`rLayout::filePath2LayoutID` and `filePath2SplitID` read these numbers back when the file loads; [rLayout](../../reference/resource-classes/stage-and-map/rLayout.md#what-a-file-name-says)). 12,379 files sit in `stage/stNNNN/lot/stNNNN_ZZmXXn/scr/stNNNN/etc/`, one folder per split; the rest sit in a stage's numbered sub-stages (`st0120_28`) and the `pd` stages. Of the 299 stages, 166 have more than one split; `st0100` has 510, the most by far, and is also the most common warp destination: it is [Lestania](../../reference/glossary.md#lestania) (レスタニア), the stage list's stage 100 and a `FIELD` stage, the map of the continent, cut into a grid so that only the splits near the player load ([stage names](../../reference/names/stages.md)).

The five types divide the content:

| Type | `rLayout::TYPE` | Files | What its files hold |
| --- | --- | --- | --- |
| `_s` | `TYPE_SCR` | 3,701 | plain objects (50,887), ladders (82) and 4 warps: the scenery that is always there |
| `_p` | `TYPE_PLAN` | 4,734 | every other object kind: gathering points, chests, doors, warps, controllers, texts and the plain objects that go with them (13,171) |
| `_e` | `TYPE_ENEMY` | 2,259 | enemy spawn points only (14,442) |
| `_n` | `TYPE_NPC` | 378 | NPCs only (1,494) |
| `_t` | `TYPE_TARGET` | 2,576 | general points only (8,565) |

That one type per file holds without exception over all 13,648 files is a fact of the data, not a rule the load checks: `rLayout::load` accepts any kind in any file.

## A record places one unit

Every record is a set-info, and every set-info derives from [cSetInfoCoord](../../reference/data-classes/stage-and-map/cSetInfoCoord.md): a unit name, a unit id, a position, a rotation and a scale. The kind adds what the unit needs, and the unit itself comes from the name:

- **Objects** ([cSetInfoOm](../../reference/data-classes/stage-and-map/cSetInfoOm.md) and its 23 kinds) name an object model, `om` and six digits, with the same number as the unit id: 1,282 different models among the plain objects alone. The base adds flags every object shares (effects, light sync, zone, an area-master number, a key item, a breakable link, a [quest](../../reference/glossary.md#quest) flag). Each kind's `applyParam` copies its fields into `cOmControl::InputLot`, the input the object's components read, and its `applyInfo` hands them only to a `uOmModel` unit.
- **Enemies** ([cSetInfoEnemy](../../reference/data-classes/stage-and-map/cSetInfoEnemy.md)) do not say which enemy: 14,439 of the 14,442 name the same unit, `em010100`. What they hold is a group number (472 different ones), a preset kind, a reaction number and a sub-group. The enemy that appears is chosen per group elsewhere *(inferred: the file holds no enemy id)*.
- **NPCs** ([cSetInfoNpc](../../reference/data-classes/stage-and-map/cSetInfoNpc.md)) are all the unit `Npc`; the NPC id (445 different ones) and the FSM script path (`event\st0100\ev040\fsm\n0015`) make each one who it is.
- **General points** ([cSetInfoGeneralPoint](../../reference/data-classes/stage-and-map/cSetInfoGeneralPoint.md)) are all `cGeneralPointLifeArea`: a circle (radius 200 in 70% of them) with a group number. They sit in the `_t` files beside each split's enemy files, and their group numbers span the enemies' *(inferred: they are the areas a group's enemies keep to)*.

## The objects that do something

Most object records are plain `cSetInfoOm` scenery. The kinds that carry their own data, by count:

| Kind | Records | What it adds |
| --- | --- | --- |
| [Gathering point](../../reference/data-classes/stage-and-map/cSetInfoOmGather.md) | 1,745 | an item list (489 different ones) and a gathering type: grass, crystal, flower, mushroom, water and more *(the type names: [ddon-extractor](../../reference/glossary.md#ddon-extractor))* |
| [Warp](../../reference/data-classes/stage-and-map/cSetInfoOmWarp.md) | 1,281 | up to three destinations, each a stage, a start position, a quest, a flag and a spot |
| [Treasure chest](../../reference/data-classes/stage-and-map/cSetInfoOmTreasureBox.md) | 1,257 | a gathering point with chest types (old, tree, iron, silver, gold, keyed; *the names: ddon-extractor*); 36 have `mIsGatherEnemy` set |
| [Door](../../reference/data-classes/stage-and-map/cSetInfoOmDoor.md) | 391 | a quest, a text, and a second copy of the quest flag |
| [Controller](../../reference/data-classes/stage-and-map/cSetInfoOmCtrl.md) | 317 | four links to other units (enemies or objects, by kind, group and id) with the transition and state to drive |
| [Message point](../../reference/data-classes/stage-and-map/cSetInfoOmText.md) | 133 | a text number |
| the 15 other kinds with records | 478 | ladders, bad-status areas, one-way passages, falls, navigation cuts, levers, switches, quest boards, breakable targets, blocks, heal points, walls and more |

Two kinds, [Hakuryuu stones](../../reference/data-classes/stage-and-map/cSetInfoOmHakuryuu.md) and [range triggers](../../reference/data-classes/stage-and-map/cSetInfoOmRange.md), exist in the code and in no file of this build.

## How the load builds it

`rLayout::load` reads the file's 22 counts first, one per kind it keeps in a shared buffer, allocates that buffer once and constructs the objects in it. Then each record's `mID` and kind id pick the next free object of that kind, and the kind's `load` fills it: its own fields first, then its base's, ending with the placement. The six kinds without a slot (`cSetInfoOmBadStatus`, `Block`, `Ex`, `OldDoor`, `OneWay`, `BreakTarget`) are created one at a time with `newInstance`. Last, `mIndex` maps each record's `mID` to its place, so other data can name a unit by its id in the layout *(inferred: `mIndex` is a 256-entry byte table, and `cSetInfoOmCtrl`'s links name units by group and id)*.

The game cannot write these files (`rLayout` inherits `cResource::save`); every set-info kind has its own `save`, used by the reconstruction's derived save to write all 13,648 files back byte for byte.

## Where this connects

- [rLayout](../../reference/resource-classes/stage-and-map/rLayout.md): the resource, its data model and a sample file decoded whole.
- [Layout data classes](../../reference/data-classes/stage-and-map/layout.md): each kind's fields, values and code.
- [rQuestList](../../reference/resource-classes/game-data-other/rQuestList.md): a quest's `cQuestSet` holds a set-info of any kind too, for the units a quest places.
- [Game logic](../architecture/game-logic.md): the unit hierarchy the placed units belong to.
