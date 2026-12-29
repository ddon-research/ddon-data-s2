# About the frameworks and their boundary

The client's code comes from three source trees: [MT](../../reference/glossary.md#mt), XFramework and the game, `DD_ONLINE`. This page explains which tree owns which concern and how the game extends the frameworks below it. It is the arc42 building-block view one level down from the [overview](index.md#5-building-blocks-level-1); read that first.

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. What each tree *does* beyond its declarations is described only where a body shows it.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## Three trees

The DWARF compile units fall into three trees by their `DW_AT_comp_dir` and name ([Source tree](../../reference/source-tree.md) lists them):

| Tree | Units | What it holds |
| --- | --- | --- |
| MT, [`recompilation/src/MT/`](/recompilation/src/MT/) | 99 | `Mt*` classes only: the object and type system, memory, threads and synchronization, math and geometry, streams and files, the serializer, XML and JSON readers, ciphers and CRC, and the network core (`MtNet*`) |
| XFramework, [`recompilation/src/XFramework/`](/recompilation/src/XFramework/) | 512 | the framework the game is written against: `cSystem` and the systems (`s*`), `cUnit` and the units (`u*`), `cResource` and the resource classes (`r*`), and namespaces for drawing (`nDraw`), physics (`nPhysics`), collision (`nCollision`), networking (`nNetwork`), the GUI (`nGUI`), motion (`nMotion`), effects (`nEffect`), primitives (`nPrim`) and AI (`nAI`) |
| the game, [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) | 1,632 (1,601 in the folder itself, 23 in `HttpPatchDL/`, 4 in `Browser/` and 4 in `Protocol/`) | the game: areas (`a*`), game systems (`s*`), units (`u*`), components (`cp*`), menus (`cMenu*`), enemies (`nEnemy*`), tools (`t*`), its resource classes (`r*`), the protocol (`Protocol/`) and the patcher (`HttpPatchDL/`) |

`capdev200` holding MT and XFramework beside `DD_ONLINE` suggests a framework shared across Capcom titles and dropped into the game's tree *([inferred](../../reference/glossary.md#inferred) from the paths)*. MT has no class of its own outside `Mt*`, and none of MT's reconstructed headers names an XFramework or game type: the dependency runs one way.

## Which tree includes which

The includes run one way: no header of MT or XFramework includes a header of a tree above it, while the game's files read MT in nearly every file and XFramework in about half of them. The original source's includes are not in the [ELF](../../reference/glossary.md#elf), so these are the includes of the reconstructed sources, which follow the declarations each file needs.

## Who owns what

| Concern | MT | XFramework | Game (`DD_ONLINE`) |
| --- | --- | --- | --- |
| Object model, run-time types, properties | `MtObject`, `MtDTI`, `MtProperty` | | |
| Memory | `MtAllocator`, `MtMemoryAllocator`, `MtScalableAllocator` | per-class allocators through `getAllocator()` | `DDOAllocator.cpp` |
| Threads and jobs | `MtThread`, `MtCriticalSection`, `MtSemaphore` | `sMain`'s job threads | `sDDOMain`'s asynchronous chain |
| Application and frame | | `sMain`, `sApp` | `sDDOMain` |
| World objects | | `cUnit`, `uCoord`, `uModel`, `sUnit` | `uCharacter`, `uHuman`, `uEnemy`, `sUnitExt`, the unit managers |
| Scenes | | `cArea`, `sArea` | `aInit`, `aTitle`, `aLobby`, `aStage`, `aGame` |
| Resources | `MtStream`, `MtSerializer`, `MtDataReader` | `cResource`, `sResource`, `rArchive`, 85 resource units | `sResourceExt`, `sArchiveManager`, `rTbl2`, 269 resource units |
| Rendering | | `sRender`, `nDraw`, `sShader2`, `sScene`, `rModel`, `rTexture`, `rMaterial` | `sRenderExt`, `sSceneExt`, `sLightExt` |
| Sound | | `sSound`, `rSoundBank`, `rSoundRequest` | `sSoundExt`, `sSoundManager` |
| GUI | | `sGUI`, `uGUI`, `rGUI`, `cGUIObject` | `sGUIExt`, 179 `uGUI*` classes, 190 `cMenu*` classes |
| Network | `MtNetCore`, `MtNetSession`, `MtNetPS4Psn*` | `sNetwork`, `nNetwork`, `cCaplink*`, `cHttpClient` | `sNetworkExt`, `cNetLoginServer`, `cNetGameServer`, `Protocol/` |
| Physics and collision | `MtCollision*`, `MtGeom*` | `nPhysics`, `sCollision`, `rCollision` | `sPhysicsExt`, `sCollisionExt`, `sObjCollision` |
| Input | | `sPad`, `sMouse`, `sKeyboard` | `sPadExt`, `sInputManager`, `sKeyboardInterface` |

The counts of `uGUI*` and `cMenu*` classes are of classes with a base in the reconstructed headers under [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/).

The same table as a map. The two pictures show where each tree holds its part of a concern. A column is a concern, a band is a source tree with the game on top and MT at the bottom, and a game class sits above the framework class it extends or uses. The first picture holds the core concerns, the second the media and devices.

![The subsystem map, core concerns: seven columns (object model, memory, threads and jobs, application and frame, world objects, scenes, resources) across three bands (the game, XFramework, MT), each place naming the tree's classes for that concern; MT alone holds the object model, and MT has no class for the application, world objects or scenes.](../../diagrams/architecture-subsystems-core.svg)

![The subsystem map, media and devices: six columns (rendering, sound, GUI, network, physics and collision, input) across the same three bands; MT holds classes only for the network and for physics and collision.](../../diagrams/architecture-subsystems-media.svg)

## How the game extends the framework

The game seldom replaces a framework system. It subclasses it and adds the game's part, under the same name with `Ext`. The diagram shows how the game's systems relate to the framework's. An arrow points from a subclass to its base; every edge is a DWARF inheritance.

```mermaid
--8<-- "diagrams/architecture-system-extensions.mmd"
```

Legend: violet, MT ([`recompilation/src/MT/`](/recompilation/src/MT/)); blue, XFramework ([`recompilation/src/XFramework/`](/recompilation/src/XFramework/)); green, the game ([`DD_ONLINE/prog`](/recompilation/src/DD_ONLINE/prog)).

The diagram shows three such pairs, for the GUI, the network and the resources. Fifteen more systems follow the same pattern, each in [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) above its base in `XFramework/`: the scenes, AI, camera and collision (`sAreaExt`, `sAIExt`, `sCameraExt`, `sCollisionExt`), the effects, rendering, scene and sound (`sEffectExt`, `sRenderExt`, `sSceneExt`, `sSoundExt`), the devices (`sKeyboardExt`, `sMouseExt`, `sPadExt`, `sVibrationExt`), and the tools, units and saved data (`sToolExt`, `sUnitExt`, `sSavedataExt`). Units and areas follow it too (`cAreaExt : cArea`, `uEffectExt : uEffect`, `uGUIBaseExt : uGUIBase`). Three game systems take another base: `sPhysicsExt` derives from `nPhysics::System`, and `sLightExt` and `sQuestManagerExt` derive from `cSystem` directly.

Other systems have no framework counterpart and are the game's own, most of them the managers of what a player meets in the world: `sPlayerManager`, `sEnemyManager`, `sNpcManager`, `sOmManager` and `sShlManager` (all `sUnitManager`), `sQuestManagerExt`, `sItemManager`, `sCraftManager`, `sBazaarManager`, `sChat`, `sMyRoom`, `sReward`, `sWeatherManager` and others among the 95 systems `sDDOMain` holds ([Main loop and threads](main-loop/index.md#the-application-object)).

## Name prefixes

The trees use one-letter prefixes for kinds of class. Where DWARF's inheritance confirms the kind, the prefix is a fact; elsewhere it is a convention *(inferred)*.

| Prefix | Kind | Confirmed by |
| --- | --- | --- |
| `Mt` | MT library class | the MT tree, [`recompilation/src/MT/`](/recompilation/src/MT/) |
| `s` | system, one instance | the `s*` classes in the reconstructed headers derive from `cSystem` (or from `sUnitManager` or `nPhysics::System`) |
| `u` | unit, an object in the world | `uCoord`, `uCamera`, `uLight`, `uScheduler`, `uControl` derive from `cUnit` |
| `r` | resource | the resource classes derive from `cResource`, directly or through `rTbl2Base` |
| `c` | other class | none: a plain class, from `cUnit` to [packet](../../reference/glossary.md#packet) data |
| `cp` | a component attached to a unit *(inferred)* | `cpComponent : MtObject`, `cpJobBase : cpComponent` |
| `a` | area, a scene of the application | `aBase`, `aGame`, `aStage`, `aTitle` derive from `cArea` |
| `n` | namespace | `nDraw`, `nPhysics`, `nNetwork` are namespaces in DWARF |
| `t` | development tool *(inferred from the names)* | `tAIDebug`, `tDamageProfiler` |
