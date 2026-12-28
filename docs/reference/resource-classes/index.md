# Resource classes

One page per resource class: what its files are for, its [extension](../glossary.md#extension) and version, how its load reads a file and its save writes one, what it refers to, and where sample files sit. The pages are grouped in 13 categories. The shared layouts are on the format pages ([Archive](../formats/archive.md), [XFS](../formats/xfs.md), [rTbl2](../formats/rtbl2.md)); this section does not repeat them.

## The categories

The counts are the [resource census](../glossary.md#census)'s 291 [roots](../glossary.md#root) (the classes the reconstruction starts from) and, of those, the roots whose every file loads and [round-trips](../glossary.md#round-trip) (`whole`). The [resource graph](../glossary.md#resource-graph) assigns each root a category from its extension, its type chain and the folders its files sit in; a few categories also hold classes that are not roots but live inside other files.

| Category | Roots | Whole | Also holds |
| --- | --- | --- | --- |
| [Stage and map](stage-and-map/index.md) | 42 | 41 | |
| [Collision and physics](collision-and-physics/index.md) | 4 | 4 | [rCollGeom](collision-and-physics/rCollGeom.md), [rCollIndex](collision-and-physics/rCollIndex.md), [rCollNode](collision-and-physics/rCollNode.md) |
| [Model and mesh](model-and-mesh/index.md) | 5 | 5 | |
| [Texture and material](texture-and-material/index.md) | 4 | 4 | |
| [Archive and container](archive-and-container/index.md) | 3 | 3 | |
| [Sound](sound/index.md) | 19 | 19 | [rSoundSimpleCurve](sound/rSoundSimpleCurve.md), [rSoundSource](sound/rSoundSource.md), [rSoundSourceMSADPCM](sound/rSoundSourceMSADPCM.md), [rSoundStreamSourcePackage](sound/rSoundStreamSourcePackage.md) |
| [Animation and motion](animation-and-motion/index.md) | 20 | 20 | |
| [Effect](effect/index.md) | 11 | 11 | |
| [Event and camera](event-and-camera/index.md) | 7 | 7 | |
| [GUI and text](gui-and-text/index.md) | 29 | 29 | [rGUIPhotoFrame](gui-and-text/rGUIPhotoFrame.md) |
| [AI and FSM](ai-and-fsm/index.md) | 14 | 12 | [rAIConditionTree](ai-and-fsm/rAIConditionTree.md), [rAIPathConsecutive](ai-and-fsm/rAIPathConsecutive.md) |
| [Game data (other)](game-data-other/index.md) | 23 | 22 | [rLinkageEnemy](game-data-other/rLinkageEnemy.md) |
| [Game data tables](game-data-tables/index.md) | 110 | 109 | [rRegionBreakInfo](game-data-tables/rRegionBreakInfo.md); `rCraftRecipe`, `rRegionStatusCtrlTable` (no page) |
| All | 291 | 286 | 15 more classes |

The Roots column counts the roots a category holds. Game data tables' 110 include `rAcquirement`, a namespace whose four tables have their pages under GUI and text; the category's page lists 109 classes and says what its other counts cover ([Game data tables](game-data-tables/index.md)).

A root whose PC layout differs is in scope like any other: the reconstruction's host translates its files at staging (`xfs::to_ps4` or `pc32`) and the game's own load reads them ([PS4 and PC layouts](../../explanation/resources/ps4-and-pc.md)). Five roots are not whole: [rZone](stage-and-map/rZone.md) (2,742 of 3,141 files load) and [rShlParamList](game-data-other/rShlParamList.md) (four files name two [XFS](../glossary.md#xfs) classes the [ELF](../glossary.md#elf) lacks) are partial; [rPawnAIAction](ai-and-fsm/rPawnAIAction.md) loads none of its files; and two are out of scope, [rPriorityThink](ai-and-fsm/rPriorityThink.md) (its one file names a class the PS4 build lacks) and [rAcquirement](gui-and-text/rAcquirement.md) (a namespace, with no class to load).

## How to read a class page

- **The marker.** A page marked *reconstructed* in the navigation is a class whose every file loads and round-trips on the reconstruction's host; *partial* is every other class, and its Status section opens with a "Partial" box saying what is missing.
- **At a glance.** The extension, the version and where it sits in a file, the [DTI](../glossary.md#dti) id that names the class in archives and XFS files, the base chain and the header's path under [`recompilation/src/`](/recompilation/src/).
- **Status.** The census row: whether the class is in scope, how many loose files and archive entries it has, whether its load and save code is out of line, inlined or absent, how many files load, and how many round-trip through its own save or a derived one.
- **Inner workings.** What load reads in order, and what save writes, with the members and the functions by address.
- **References.** The classes it loads or holds and those that load or hold it: from [DWARF](../glossary.md#dwarf) (a member pointer, a call in load) or from the files (a path or a DTI id found inside them).
- **Algorithms, layout differences, sample files.** Where the evidence has them: the standard algorithm a class uses and what the client changes, how the PC layout differs and how the host translates it, and one to three sample files with their sizes.

A statement that rests on names rather than code or data is marked *[inferred](../glossary.md#inferred)*, as everywhere on this site ([About these docs](../../about.md)).
