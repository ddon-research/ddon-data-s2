# GUI layouts and game text

How a screen of the game is built from its files, and how every table that shows text finds its words. For readers who know the [resource lifecycle](lifecycle.md); how the game opens and closes its screens is [About the GUI](../architecture/gui.md), and the fields are on the [GUI and text data class pages](../../reference/data-classes/gui-and-text/nGUI.OBJECT.md) and the resource pages they link.

!!! note "Evidence"
    The classes, fields and the load order are [DWARF](../../reference/glossary.md#dwarf)'s and the reconstructed bodies of `rGUI::load`, `rGUI::setData`, `rGUI::loadEnd` and `rGUIMessage`'s lookups. The counts are the 484 `.gui` files of the [PC client](../../reference/glossary.md#pc-client), build 02030004, read through their headers. The message packages a table pairs with come from [ddon-extractor](../../reference/glossary.md#ddon-extractor)'s lookups, checked against the keys of the messages they lead to.

## A screen is one file of tables

An `.gui` file ([rGUI](../../reference/resource-classes/gui-and-text/rGUI.md)) is a block the game reads whole. Its header counts and locates about thirty tables, and after the load `rGUI::setData` walks them once: it turns every offset into a pointer, finds the setter function behind every property name, and creates every texture, font, message package and included screen the tables name. Nothing is parsed record by record: the file is a memory image with relative addresses, so loading it costs one read and one pass.

The tables fall into four groups:

| Group | Tables | What they hold |
| --- | --- | --- |
| What is drawn | `OBJECT`, `TEXTURE`, `FONT`, `MESSAGE`, `VERTEX` | the screen's parts (texts, messages, textures, polygons, scissor masks) and what they draw with |
| How it moves | `ANIMATION`, `SEQUENCE`, `OBJ_SEQUENCE`, `INIT_PARAM`, `PARAM`, `KEY` | named animations, their sequences, and per object and sequence the properties that change frame by frame |
| What plays | `INSTANCE`, `VARIABLE`, `GUIRESOURCE` | the instances that play animations, the screen's integer and float variables, and the other screens it includes |
| How it reacts | `FLOW`, `FLOW_PROCESS`, `FLOW_SWITCH`, `ACTION`, `SWITCH_CONDITION`, `SWITCH_OPERATOR` | a small graph that runs the screen: start, process, switch and end nodes |

## From instance to key

The tables nest by index. An **instance** (`cGUIInstAnimation`, `cGUIInstAnimControl` and three more kinds) carries initial parameters, and two of them, `setResourceId` and `setAnimationId`, say which **animation** it plays, from this file or from an included screen. An animation is a run of **objects** and a run of **sequences**; each object has one **object sequence** per sequence, and an object sequence holds the **parameters** that animate a property of the object. A parameter names its property (a string such as a colour or a position), the type of its value, and its **keys**: frames with values and a mode, constant, linear, Hermite and others. The values themselves sit in three pools by width, 8-bit for booleans, 128-bit for vectors and 32-bit for the rest, and every name and path sits in one string pool.

Because the objects are counted per animation, `rGUI::loadEnd` can add up ahead of time what each instance will need: so many text objects, so many textures, so many bytes of animation buffer. Those totals are the `Need` counters on the resource page; they let the screen allocate once.

## How much there is

Over the 484 files the median screen has 21 objects, 2 animations, 4 instances and 3 flow nodes; the largest, the Arisen card (`arisen_card.gui`), has 599 objects and 16,887 initial parameters, and the crafting screen has the most animated keys (3,942). Every file has one instance execution parameter per instance (7,682 of each). Some parts of the format are not used at all in this client: no file has a flow input, a flow function, an input condition or a camera setting, and only 28 files name a message package directly. Most text comes into a screen at run time, through the code that fills its message objects *([inferred](../../reference/glossary.md#inferred): the few packages named in the files)*.

## Text: a package and an index

The game's text lives in message packages, `.gmd` files ([rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md)). A package is a list of messages, each with a key, and the code asks for a message either by position, `getMessage(index)`, or by key, `getIndexFromName("STAGE_NAME_1")`, which goes through a 256-bucket hash table.

The tables that show text hold only the position. Which package it indexes is fixed by the system that reads the table: the record says "message 0", and the reader knows that means `ability_name.gmd`. So to read an id, find the package, then the message:

| Table | Field | Package | Example |
| --- | --- | --- | --- |
| [rAbilityData](../../reference/resource-classes/gui-and-text/rAcquirement-rAbilityData.md) | `mMsgNameIndex` | `ui/gui_cmn/ui/00_message/skill/ability_name.gmd` | 0: `ABILITY_NAME_27`, "Precision" |
| [rAchievement](../../reference/resource-classes/gui-and-text/rAchievement.md) | `mMessageIndex` | `achievement_name.gmd` and `achievement_info.gmd` | 0: "The Slumbering God" |
| [rQuestTextData](../../reference/resource-classes/gui-and-text/rQuestTextData.md) | `mMsgGmdIdx` | the [quest](../../reference/glossary.md#quest)'s own `quest_info/q<id>_00.gmd` | quest 1: "Resolutions and Omens" |
| [rMsgSet](../../reference/resource-classes/gui-and-text/rMsgSet.md) | `mGmdIndex` | the `.gmd` beside the `.mss` | an NPC's line |
| [rAreaMasterSpotData](../../reference/resource-classes/gui-and-text/rAreaMasterSpotData.md) | `mMessageId` | `area<n>_spot_info.gmd` of the file's area | spot descriptions |

Some ids are names in other tables rather than message positions: a spot id becomes the key `SPOT_NAME_<id>` of `spot_name.gmd`, an achievement category the key `ACHIEVEMENT_CATEGORY_<n>`, and a [stage](../../reference/glossary.md#stage)'s name is a message of `stage_list.gmd`, whose first message, `STAGE_NAME_1`, is "Lestania". The keys often repeat the record's own id, as `ABILITY_NAME_27` does for ability 27, and that is the check that a pairing is right. ddon-extractor resolves its exports the same way, from a list of the packages each table uses.

## Talks: groups, lines and when they are said

An NPC's talk is not a message but a group of them. A `.mss` file ([rMsgSet](../../reference/resource-classes/gui-and-text/rMsgSet.md)) holds the NPC's talks, each a list of lines; a line names its text by index into the `.gmd` of the same name and adds how it is shown, a motion, a voice and a face. A `.smc` file ([rSituationMsgCtrl](../../reference/resource-classes/gui-and-text/rSituationMsgCtrl.md)) says which talk is said in which part of the story, by the quests that open and close it, and area masters name the talk for each rank ([rAreaMasterRankData](../../reference/resource-classes/gui-and-text/rAreaMasterRankData.md)). [NPCs](../features/npcs.md) and [Quests](../features/quests.md) describe the same ground from the game's side.
