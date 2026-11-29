# About the client's architecture

An overview of the Dragon's Dogma Online PS4 client, build 02020005, in the shape of an arc42 document: what the client is, the constraints it was built under, what it talks to, the strategy its code shows, and its layers. It is for readers who want the whole before a subsystem; each subsystem has its own page, linked from [section 5](#5-building-blocks-level-1). [About these docs](../../about.md) says which arc42 sections are kept and why.

!!! warning "Partial"
    The layers and their classes rest on [DWARF](../../reference/glossary.md#dwarf): the compile units, source paths, classes and inheritance. The behaviour described rests on bodies only where a subsystem page says so. The reconstruction gives a [rendered body](../../reference/glossary.md#rendered-body) (real code in place of an empty stub) to 54,974 of 72,468 method definitions (76%) in the [type closure](../../reference/glossary.md#closure) of the resource classes (those classes and every class their declarations need); the rest of the executable is known by its declarations and symbols only.

## 1 Introduction and goals

The client is one executable, `DDOORBIS.elf` (800,622,848 bytes), with full DWARF 4 debug information: 2,305 compile units, every class, member, enumerator and inlined call, and the source path each came from. That debug information is why the architecture can be described at all: the source tree, the class hierarchy and the order of a frame are recorded in it, not guessed.

What is not recorded is why. The original team's quality goals, requirements and stakeholders are unknown, so this document does not state them. Where the code suggests a reason (a fixed frame order, a thread per concern), the subsystem page says what the code does and marks any reason as [inferred](../../reference/glossary.md#inferred).

## 2 Constraints

| Constraint | Value | Evidence |
| --- | --- | --- |
| Platform | PS4, ELF64 x86-64, `e_type` 0xFE10 (`ET_SCE_DYNEXEC`) | the [ELF](../../reference/glossary.md#elf) header |
| Compiler | clang 3.5.0 (PS4 clang 2.50.0.2333), optimized | every compile unit's `DW_AT_producer` |
| SDK | Orbis SDK 2.50.8.051 for every component | `.sceversion`, `.sce_process_param` |
| Build tree | `D:\publishDDO_PS4_02_02_Master\DDO_02_02\` with `DD_ONLINE\`, `capdev200\MT\`, `capdev200\XFramework\` and `capdev200\Middleware\`: the build machine's Windows paths, as the compile units record them. The reconstruction keeps the game and the two frameworks as [`recompilation/src/DD_ONLINE/`](/recompilation/src/DD_ONLINE/), [`recompilation/src/MT/`](/recompilation/src/MT/) and [`recompilation/src/XFramework/`](/recompilation/src/XFramework/) ([Source tree](../../reference/source-tree.md)) | the compile units' `DW_AT_comp_dir` |
| Third-party code | zlib 1.2.8 ([`ZLIB/1.2.8/`](/recompilation/src/ZLIB/1.2.8/)), Camellia (`capdev200/Middleware/Camellia/cCamellia.cpp`, not reconstructed), an embedded browser SDK (`DD_ONLINE/middleware/snj_browser_ps3/`, 61 units, not reconstructed beyond the two headers the game's classes reach) | source paths |

The resource files the reconstruction reads come from the [PC client](../../reference/glossary.md#pc-client), build 02030004, which is 32-bit; the PS4 code is 64-bit. [PS4 and PC layouts](../resources/ps4-and-pc.md) explains what that changes.

## 3 Context and scope

The client is one process on the console. It talks to two game servers through its own protocol, to Capcom web services over HTTP and WebSocket, to a patch server, and to the platform's network services. The diagram shows which partners the client exchanges data with: a line joins the client to a partner it has a connection class for.

```mermaid
--8<-- "diagrams/architecture-context.mmd"
```

Legend: green, the client's own code; amber, the files it reads; grey, partners outside the client. The box around the client and its files is the console.

| Partner | What crosses | Client classes |
| --- | --- | --- |
| Login server | the login session: 14 C2L requests, 21 L2C replies ([`packets/all_packets_v02030004.txt`](/packets/all_packets_v02030004.txt), the PC build's list) | `cNetLoginServer`, `cSeedLoginSvConnection`, `Protocol/LoginSession/C2L.h`, `L2C.h` |
| Game server | the user session: 528 [C2S](../../reference/glossary.md#packet-direction) and 781 S2C [packets](../../reference/glossary.md#packet) in the same list | `cNetGameServer`, `cSeedGameSvConnection`, `Protocol/UserSession/C2S.h`, `S2C.h` |
| Caplink web services | friends, chat groups, notifications, profiles, content *(inferred from the class names)* | 70 `cCaplink*` units in `XFramework/` (the base `cCaplink`, its context and data definitions, and one per request), `cHttpClient`, `cWebsocketClient`, `sCaplinkManager` |
| Patch server | patch lists and files | [`DD_ONLINE/prog/HttpPatchDL/`](/recompilation/src/DD_ONLINE/prog/HttpPatchDL/) (`httpPatch*`, `networkHttpDownloadManager`, `diffPatcher`) |
| Platform services | sign-in, trophies, sessions, storage | `MtNetPS4PsnContext`, `MtNetPS4PsnSocket`, `sUserManager`, `nNetwork::nAchievement` |
| Resource files | archives and loose files on disk | `sResource`, `rArchive`, `sFile` |

The network page covers the protocols: [Network](network/index.md).

## 4 Solution strategy

What the code shows, each point with the page that covers it:

- **Three layers by source tree.** A shared engine library ([`recompilation/src/MT/`](/recompilation/src/MT/)), a shared game framework on top of it ([`recompilation/src/XFramework/`](/recompilation/src/XFramework/)), and the game itself ([`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/)). The game extends the framework by subclassing its systems (`sGUIExt : sGUI`, `sNetworkExt : sNetwork`). [Frameworks and their boundary](frameworks.md).
- **Systems as singletons.** Each concern is one `cSystem` subclass with a static instance (`sUnit::getInstance`, `sResource::getInstance`), held by the application object `sDDOMain`. [Main loop and threads](main-loop/index.md).
- **A fixed frame order.** `sDDOMain` declares 68 profiling phases, from `MOVE_PROFILE_000_MOVE_SMAIN` to `MOVE_PROFILE_660_CHECKBROKENMEMORY`, one per system step. [Main loop and threads](main-loop/index.md).
- **Units on move lines.** Everything that lives in the world is a `cUnit` on one of 64 move lines, stepped in the phases move, sync, move-after and draw. [Game logic](game-logic.md).
- **One type registry.** Every object has a run-time type, `MtDTI`, with a 32-bit id; files name classes by that id, and the loader creates objects through it. [Cross-cutting concepts](concepts.md).
- **Resources as typed, reference-counted objects** loaded by one system from archives or loose files. [Resource lifecycle](../resources/lifecycle.md).

## 5 Building blocks, level 1

The client is built from layers, and the diagram shows which way they depend on each other. An arrow points from a layer to one it builds on; the evidence is inheritance across trees (a `DD_ONLINE` class deriving from an `XFramework` class, an `XFramework` class from an `MT` one). Units per tree are DWARF compile units.

```mermaid
--8<-- "diagrams/architecture-layers.mmd"
```

Legend: green, the game; blue, XFramework; violet, [MT](../../reference/glossary.md#mt); grey with a lined box, code from outside Capcom's trees. The full map of subsystems across the three layers is on [Frameworks and their boundary](frameworks.md#who-owns-what).

| Block | Responsibility | Page |
| --- | --- | --- |
| The frameworks | MT's core services; XFramework's systems, unit model and resource classes; the game's [extensions](../../reference/glossary.md#ext-class) | [Frameworks and their boundary](frameworks.md) |
| Main loop and threads | the application object, the frame order, job threads | [Main loop and threads](main-loop/index.md) |
| Game logic | areas, characters, jobs, AI, [quests](../../reference/glossary.md#quest), parties, [pawns](../../reference/glossary.md#pawn) | [Game logic](game-logic.md) |
| Network | login and game server connections, packets, Caplink, sessions | [Network](network/index.md) |
| GUI | the GUI system, widgets, menus, fonts, messages | [GUI](gui.md) |
| Rendering | the renderer, draw layer, scene, models, materials, shaders, effects | [Rendering](rendering/index.md) |
| Sound | the sound system, banks, requests, streams | [Sound](sound/index.md) |
| Input, camera, physics, animation | pads and keyboards, cameras, collision and rigid bodies, motion and constraints | [Input, camera, physics, animation](input-camera-physics-animation/index.md) |
| Resources | the resource system and its file formats | [Resources](resources.md) |

## 6 Runtime view

One frame is the client's central scenario: [Main loop and threads](main-loop/index.md). Loading a resource, from a path to a live object, is the second: [Resource lifecycle](../resources/lifecycle.md). Network login is drawn on [Network](network/packets.md#logging-in).

## 7 Deployment

The client runs as a single process on the console, reading its resources from the installed game data. Its threads (the main thread, up to five job threads beside it and six delayed-job threads, the render thread, the resource loader and up to four decode threads) are described on [Main loop and threads](main-loop/threads-and-jobs.md#the-threads). The servers it connects to are outside this repository's evidence: only their protocol shows in the client.

## 8 Cross-cutting concepts

[Cross-cutting concepts](concepts.md): the type registry (`MtDTI`), the object model (`MtObject`), properties (`MtProperty`) and allocators; the prefix naming is on [Frameworks and their boundary](frameworks.md#name-prefixes).

## 12 Glossary

[Glossary](../../reference/glossary.md).
