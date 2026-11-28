# Data classes

The layer below the resource classes. A resource class (`r…`) is what a file loads into; the data classes (`c…` and the like) are the objects it holds, and they carry the game's domain knowledge: where an enemy spawns, what a door needs, which items a gathering point gives. Each page here gives a class's fields with offset, type and size from [DWARF](../glossary.md#dwarf), the order its `load` reads them, what the code does with them, and the values they take over every file of the [PC client](../glossary.md#pc-client), build 02030004.

Meanings that rest on a DWARF name alone, on values, or on [ddon-extractor](../glossary.md#ddon-extractor) are marked *[inferred](../glossary.md#inferred)* with their source; a meaning without the mark rests on a read in the game code.

| Area | Resource | Classes |
| --- | --- | --- |
| [Layout](layout/index.md) | [rLayout](../resource-classes/stage-and-map/rLayout.md) (`.lot`, 13,648 files) | `cSetInfo` and its 27 kinds: what a [stage](../glossary.md#stage) places, enemies, NPCs, general points and objects |

## Where this connects

- [Resource classes](../resource-classes/index.md): the files, their loads and saves.
- [Stage layouts](../../explanation/resources/stage-layouts.md): how a stage uses the layout classes.
