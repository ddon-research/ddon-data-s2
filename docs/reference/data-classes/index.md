# Data classes

The layer below the resource classes. A resource class (`r…`) is what a file loads into; a data class is any other type that a resource class reaches through its fields: the records, nested types and enums a file's data is made of. They carry the game's domain knowledge: where an enemy spawns, what a door needs, which items a gathering point gives.

A class counts as reached when a field holds it, as a member, an array's element, a pointer's target or a template's argument, when it is the base of a class reached, or when the resource's own code names it and it derives from `MtObject` or nests in the resource class: usually a kind the code creates, though a class the code only uses counts too. The walk stops at another resource, at the runtime objects derived from `cUnit` or `cSystem` that a resource refers to, and at the framework's basics and the renderer's types, which [Framework types](framework.md) lists. A runtime component that derives from neither, such as the `cpEquip` classes an equipment table's code uses, is walked like data. A type nested in a resource class is documented on that class's page, and an enum on the page of the class that declares or holds it.

Each data class sits under the category of the resource classes that reach it, the categories of the [resource classes](../resource-classes/index.md); [Shared](shared/index.md) holds a class that resource classes of several categories reach. Each page gives a class's fields with offset, type and size from [DWARF](../glossary.md#dwarf), the classes and resources that hold it, the code that reads it, and the values its fields take over every file of the [PC client](../glossary.md#pc-client), build 02030004. Meanings that rest on a DWARF name alone, on values, or on [ddon-extractor](../glossary.md#ddon-extractor) are marked *[inferred](../glossary.md#inferred)* with their source; a meaning without the mark rests on a read in the game code.

## Categories

<!-- data-model:generated begin -->
Each category's classes and the resource classes whose data reaches them. *Resource classes* counts the resource classes, of any category, whose data reaches one of the category's data classes, so it can differ from the resource category's own count of its roots; *Data classes* counts the pages the category's index lists. Generated from the reconstruction's layout records; the *Description* cells and the text outside this block are written by hand, the rest is not edited by hand.

| Category | Resource classes | Data classes | Description |
| --- | --- | --- | --- |
| [Stage and map](stage-and-map/index.md) | 22 | 109 | What a stage places and how its areas behave: the layout's set-info kinds, layout groups and their conditions, zones, start positions, warps, weather and the map screen's data. |
| [Collision and physics](collision-and-physics/index.md) | 2 | 11 | The bounding-volume trees a collision file is built of, their nodes and headers, and the material and push rates of a collision surface. |
| [Archive and container](archive-and-container/index.md) | 2 | 4 | The nodes and tags of an archive list and the compressed stream an archive reads through. |
| [Sound](sound/index.md) | 6 | 6 | The sound tables of enemies, pitch limits, the sound options and the equalizer and reverb parameters. |
| [Animation and motion](animation-and-motion/index.md) | 13 | 16 | Joints and their order, the controllers of heads, legs, IK and shakes, facial presets and the keyframes and sequences of a motion. |
| [Effect](effect/index.md) | 4 | 5 | The effect tables of enemies, colour and correction parameters, light influence and the effects a weather setting plays. |
| [Event and camera](event-and-camera/index.md) | 4 | 5 | The parameters of events and their objects, the camera's settings and the curves a camera follows. |
| [GUI and text](gui-and-text/index.md) | 15 | 46 | The objects, flows, sequences and resources of a GUI file, and the records of the menus' tables: achievements, the area master, emblems, quest history, chat macros. |
| [AI and FSM](ai-and-fsm/index.md) | 12 | 33 | The nodes, links and processes of the state machines, the pawns' actions, orders and skills, and the bit sets they test. |
| [Game data (other)](game-data-other/index.md) | 15 | 82 | Characters' and enemies' parameters, abilities, the material and shader data of a character's look, and the other records outside the tables. |
| [Game data tables](game-data-tables/index.md) | 109 | 114 | The records of the game's parameter tables, one class per table: damage and level adjustments, crafting, character editing, enemies, jobs and items. |
| [Shared](shared/index.md) | 28 | 12 | Classes the resources of several categories reach: grid collision, layout ids, motion parameters, bit sets and the resource tables of AI, UI, weapons and weather. |

<!-- data-model:generated end -->

## Where this connects

- [Resource classes](../resource-classes/index.md): the files, their loads and saves.
- [Layout data classes](stage-and-map/layout.md): the 27 kinds of `cSetInfo` a [stage](../glossary.md#stage) places, and [Stage layouts](../../explanation/resources/stage-layouts.md), how a stage uses them.
- [Features](../../explanation/features/index.md): each feature page links the data classes it uses.
