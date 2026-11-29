# Layout data classes

The classes an [rLayout](../../resource-classes/stage-and-map/rLayout.md) file fills: one `rLayout::SetInfo` per record, pointing at a set-info of one of 27 kinds. Every kind derives from `cSetInfoCoord`, so every record places a named unit at a position, angle and scale; the kind adds what that unit needs. [Stage layouts](../../../explanation/resources/stage-layouts.md) explains how a [stage](../../glossary.md#stage) uses them; [rLayout's data model](../../resource-classes/stage-and-map/rLayout.md#data-model) has the class diagram and a sample file decoded whole.

## The base chain

- [cSetInfo](cSetInfo.md): the abstract root, no data.
- [cSetInfoCoord](cSetInfoCoord.md): name, unit id, position, angle, scale; the last bytes of every record. Its page has the positions' extents of every kind.
- [cSetInfoCharacter](cSetInfoCharacter.md): the base of enemies and NPCs, no data of its own.
- [cSetInfoOm](cSetInfoOm.md): the base of every object kind.
- [cSetInfoOmCtrl::cLinkParam](cSetInfoOmCtrl.cLinkParam.md): the link a controller holds four of.

## The kinds

Counted over the 13,648 `.lot` files of build 02030004. A kind marked *([inferred](../../glossary.md#inferred))* has its purpose from its field names and values; the class page gives the source.

| Kind | Places | Records | Files | File types |
| --- | --- | --- | --- | --- |
| [cSetInfoOm](cSetInfoOm.md) | An object model (`om`) placed in the world: scenery, gathering points, doors, warps and the other interactable objects. | 64,058 | 5,994 | `_p`, `_s` |
| [cSetInfoEnemy](cSetInfoEnemy.md) | An enemy spawn point. *(inferred)* | 14,442 | 2,259 | `_e` |
| [cSetInfoGeneralPoint](cSetInfoGeneralPoint.md) | A point with a radius and a group number. *(inferred)* | 8,565 | 2,576 | `_t` |
| [cSetInfoOmGather](cSetInfoOmGather.md) | A gathering point: the item list it draws from and the kind of point (grass, ore, tree and so on). *(inferred)* | 1,745 | 981 | `_p` |
| [cSetInfoNpc](cSetInfoNpc.md) | A non-player character standing in the world: its NPC id, the FSM script it runs, its clothes, default motion and talk flags. *(inferred)* | 1,494 | 378 | `_n` |
| [cSetInfoOmWarp](cSetInfoOmWarp.md) | A warp point: up to three destinations, each a stage, a start position, a [quest](../../glossary.md#quest), a flag and a spot. *(inferred)* | 1,281 | 569 | `_p`, `_s` |
| [cSetInfoOmTreasureBox](cSetInfoOmTreasureBox.md) | A treasure chest: a gathering point with the chest's gathering types (old, tree, iron, silver, gold chests and keyed ones). *(inferred)* | 1,257 | 756 | `_p` |
| [cSetInfoOmDoor](cSetInfoOmDoor.md) | A door, optionally tied to a quest and to a text it shows. *(inferred)* | 391 | 166 | `_p` |
| [cSetInfoOmCtrl](cSetInfoOmCtrl.md) | A controller object: up to four links (`cLinkParam`) to other units by kind, group and id, each with the transition and state to drive. *(inferred)* | 317 | 190 | `_p` |
| [cSetInfoOmText](cSetInfoOmText.md) | A message point: the text it shows. *(inferred)* | 133 | 89 | `_p` |
| [cSetInfoOmBadStatus](cSetInfoOmBadStatus.md) | An area that inflicts a bad status: a cylinder (radius, height) at an offset from the object. *(inferred)* | 84 | 30 | `_p` |
| [cSetInfoOmLadder](cSetInfoOmLadder.md) | A ladder with its height. *(inferred)* | 82 | 60 | `_s` |
| [cSetInfoOmOneWay](cSetInfoOmOneWay.md) | A one-way passage: up to four positions to warp to, and the quest of its `cSetInfoOmEx` base. *(inferred)* | 60 | 19 | `_p` |
| [cSetInfoOmFall](cSetInfoOmFall.md) | A place to fall or drop from, with its height. *(inferred)* | 44 | 18 | `_p` |
| [cSetInfoOmNav](cSetInfoOmNav.md) | An object that changes the navigation mesh inside a box (`mNavOBBExtent`, 50 on each axis in every record). *(inferred)* | 34 | 11 | `_p` |
| [cSetInfoOmLever](cSetInfoOmLever.md) | A lever, with the camera event it may play. *(inferred)* | 33 | 22 | `_p` |
| [cSetInfoOmElfSW](cSetInfoOmElfSW.md) | A switch that needs a number of players (`mPLCount`, 1 to 4). *(inferred)* | 32 | 20 | `_p` |
| [cSetInfoOmBoard](cSetInfoOmBoard.md) | A quest board: `om522140` in 28 of its 31 records. *(inferred)* | 31 | 26 | `_p` |
| [cSetInfoOmEx](cSetInfoOmEx.md) | An object tied to one quest (`mQuestID`); `cSetInfoOmOneWay` derives from it. *(inferred)* | 26 | 15 | `_p` |
| [cSetInfoOmBreakTarget](cSetInfoOmBreakTarget.md) | An object that breaks after a number of hits (`mBreakHitNum`, 50 in every record). *(inferred)* | 14 | 14 | `_p` |
| [cSetInfoOmOldDoor](cSetInfoOmOldDoor.md) | An older door kind that names up to three linked units by kind, group and id. *(inferred)* | 9 | 6 | `_p` |
| [cSetInfoOmBlock](cSetInfoOmBlock.md) | An object that blocks the way until a quest releases it. *(inferred)* | 8 | 5 | `_p` |
| [cSetInfoOmBowlOfLife](cSetInfoOmBowlOfLife.md) | A bowl of life, an object the party fills or waits at. *(inferred)* | 7 | 7 | `_p` |
| [cSetInfoOmHeal](cSetInfoOmHeal.md) | A healing object with its heal type. *(inferred)* | 7 | 7 | `_p` |
| [cSetInfoOmWall](cSetInfoOmWall.md) | A wall object that cuts the navigation mesh with an oriented box. *(inferred)* | 7 | 4 | `_p` |
| [cSetInfoOmHakuryuu](cSetInfoOmHakuryuu.md) | A Hakuryuu (white dragon) stone with its level. *(inferred)* | 0 | 0 | none |
| [cSetInfoOmRange](cSetInfoOmRange.md) | A range trigger: a radius and the group it acts on. *(inferred)* | 0 | 0 | none |

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md).
