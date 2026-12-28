# About the main loop and threads

How the client runs, as a whole: one application object that owns every system, a frame that steps those systems in a fixed order on the main thread, and the threads that take part of the frame's work. This is the arc42 runtime view and the overview of its section, for readers who know the [layers](../index.md#5-building-blocks-level-1) and the [system pattern](../frameworks.md#how-the-game-extends-the-framework).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: `sDDOMain::move` and `sMain::jobProc`.

## The section

- [The order of a frame](frame.md): how the framework paces a frame and measures its delta time, the order in which the game steps its systems, the units' three passes, and why the profiling phases' numbers are not that order.
- [Threads and jobs](threads-and-jobs.md): the threads beside the main one, the job batches that every job thread shares, the delayed jobs, the asynchronous thread and the locks.

## The application object

`sMain` ([`XFramework/sMain.h`](/recompilation/src/XFramework/sMain.h)) is the framework's application: a [system](../../../reference/glossary.md#system) that owns the frame timer, the frame rate (`mFps`, `mMaxFps`, `mActualFps`), the delta time (`mDeltaTime` with a border and a limit), pause, and the job threads. Its static `mpInstance` is the one instance.

The game's application is `sDDOMain : sMain` ([`DD_ONLINE/prog/sDDOMain.h`](/recompilation/src/DD_ONLINE/prog/sDDOMain.h)). It adds one pointer per system, 95 in all, from `mpRender` (an `sRender`) to `mpBJOrder` (an `sBakingJointOrder`): the framework's systems through their game subclasses (`sResourceExt`, `sGUIExt`, `sNetworkExt`, the [Ext classes](../../../reference/glossary.md#ext-class)) and the game's own (`sQuestManagerExt`, `sPlayerManager`, `sCraftManager`, `sMyRoom`). Each system is also reachable through its class's static instance; `sDDOMain`'s pointers fix which ones exist in this build. It adds the asynchronous thread and the browser thread, and the 68 profiling phases of its frame (`MOVE_PROFILE`).

## A frame in brief

`sDDOMain::move` is the frame. It first lets `sMain::move` wait for the frame's time and measure the delta time, the frame's length in frames of the target rate. It then steps the systems: everything that begins a frame's work, the input devices, the game's systems, the units in three passes with the world collision between them, the camera and the physics, two batches of jobs, the network and the web clients, and finally everything that ends its frame's work, rendering among them ([The order of a frame](frame.md)). Four times in a frame it hands one step to the asynchronous thread and runs another beside it, and twice it shares a batch of jobs among the job threads ([Threads and jobs](threads-and-jobs.md)).

The order is the design. Input is read before anything acts on it, the units move before the camera frames them, the camera moves before the sound places its listener, and the network's packets are handled after the units have moved, so their effect shows in the next frame. The render, resource, sound and physics threads work beside the frame on what its systems hand them.

## What is still unknown

- The conditions under which the frame skips a step, and the details of the units' passes per move line ([The order of a frame](frame.md#what-is-still-unknown)).
- How the render thread's work is split from the main thread's ([Threads and jobs](threads-and-jobs.md#what-is-still-unknown)). The physics thread's part is now read: it runs one simulation step between the frame's physics `begin` and `end`.
