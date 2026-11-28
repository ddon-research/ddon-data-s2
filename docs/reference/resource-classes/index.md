# Resource classes

One page per resource class: what its files are for, its extension and version, how its load reads a file and its save writes one, what it refers to, and where sample files sit. The pages are grouped in 13 categories. The shared layouts are on the format pages ([Archive](../formats/archive.md), [XFS](../formats/xfs.md), [rTbl2](../formats/rtbl2.md)); this section does not repeat them.

## The categories

The counts are the resource census's 291 roots (the classes the reconstruction starts from) and, of those, the roots whose every file loads and round-trips (`whole`). The resource graph of 2026-11-28 assigns each root a category from its extension, its type chain and the folders its files sit in; a few categories also hold classes that are not roots but live inside other files.

| Category | Roots | Whole | Also holds |
| --- | --- | --- | --- |
| [Stage and map](stage-and-map/index.md) | 42 | 38 | |
| [Collision and physics](collision-and-physics/index.md) | 4 | 2 | `rCollIndex`, `rCollNode` |
| [Model and mesh](model-and-mesh/index.md) | 5 | 2 | |
| [Texture and material](texture-and-material/index.md) | 4 | 1 | |
| [Archive and container](archive-and-container/index.md) | 3 | 2 | |
| [Sound](sound/index.md) | 19 | 10 | `rSoundSimpleCurve`, `rSoundSource`, `rSoundSourceMSADPCM`, `rSoundStreamSourcePackage` |
| [Animation and motion](animation-and-motion/index.md) | 20 | 13 | |
| [Effect](effect/index.md) | 11 | 11 | |
| [Event and camera](event-and-camera/index.md) | 7 | 2 | |
| [GUI and text](gui-and-text/index.md) | 29 | 25 | `rGUIPhotoFrame` |
| [AI and FSM](ai-and-fsm/index.md) | 14 | 10 | `rAIConditionTree`, `rAIPathConsecutive` |
| [Game data (other)](game-data-other/index.md) | 23 | 14 | `rLinkageEnemy` |
| [Game data tables](game-data-tables/index.md) | 110 | 109 | `rCraftRecipe`, `rRegionStatusCtrlTable` |
| All | 291 | 239 | 13 more classes |

Of the 52 roots that are not whole, 51 are out of the census's scope and one loads none of its files (`rPawnAIAction`). Of the 51, 49 are out only because their PC layout differs: the reconstruction's host translates them, and 47 of them are then whole ([PS4 and PC layouts](../../explanation/resources/ps4-and-pc.md)).

## How to read a class page

- **The marker.** A page marked *reconstructed* in the navigation is a class whose every file loads and round-trips on the reconstruction's host; *partial* is every other class, and its Status section opens with a "Partial" box saying what is missing.
- **At a glance.** The extension, the version and where it sits in a file, the DTI id that names the class in archives and XFS files, the base chain and the header's path under `recompilation/src/`.
- **Status.** The census row: whether the class is in scope, how many loose files and archive entries it has, whether its load and save code is out of line, inlined or absent, how many files load, and how many round-trip through its own save or a derived one.
- **Inner workings.** What load reads in order, and what save writes, with the members and the functions by address.
- **References.** The classes it loads or holds and those that load or hold it: from DWARF (a member pointer, a call in load) or from the files (a path or a DTI id found inside them).
- **Algorithms, layout differences, sample files.** Where the evidence has them: the standard algorithm a class uses and what the client changes, how the PC layout differs and how the host translates it, and one to three sample files with their sizes.

A statement that rests on names rather than code or data is marked *inferred*, as everywhere on this site ([About these docs](../../about.md)).
