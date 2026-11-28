# About the main loop and threads

How the client runs a frame: the application object, the order in which it steps its systems, and the threads that work beside the main one. This is the arc42 runtime view of one frame, for readers who know the [layers](index.md#5-building-blocks-level-1) and the [system pattern](frameworks.md#how-the-game-extends-the-framework).

!!! warning "Partial"
    The application object, its systems, the frame's phases and the thread structures are DWARF declarations. The bodies that run the frame are mostly not reconstructed: `sMain::move`, `sDDOMain::move`, `sMain::executeJob`, `sMain::jobProc` and the thread handlers are stubs in the reconstruction bundle of 2026-11-28, while `sUnit::move`, `sUnit::moveAfter` and `sUnit::sync` have bodies. The frame order below is read from an enumeration's names and values, so it is *inferred* as the call order until `sDDOMain::move` is reconstructed.

## The application object

`sMain` (`XFramework/sMain.h`) is the framework's application: a `cSystem` that owns the frame timer, the frame rate (`mFps`, `mMaxFps`, `mActualFps`), the delta time (`mDeltaTime` with a border and a limit), pause, and the job threads. Its static `mpInstance` is the one instance.

The game's application is `sDDOMain : sMain` (`DD_ONLINE/prog/sDDOMain.h`). It adds one pointer per system, 95 in all, from `mpRender` (an `sRender`) to `mpBJOrder` (an `sBakingJointOrder`): the framework's systems through their game subclasses (`sResourceExt`, `sGUIExt`, `sNetworkExt`) and the game's own (`sQuestManagerExt`, `sPlayerManager`, `sCraftManager`, `sMyRoom`). Each system is also reachable through its class's static instance; `sDDOMain`'s pointers fix which ones exist in this build.

## The order of a frame

`sDDOMain::MOVE_PROFILE` names 68 profiling phases, numbered in steps of ten. `beginProfile(MOVE_PROFILE)` and `endProfile()` bracket each, so the enumeration reads as the frame's step list. The question the diagram answers: in what order does a frame step the systems? Each box is a group of consecutive phases, in enumeration order; an arrow is "then" *(inferred, see the admonition)*.

```mermaid
flowchart TB
    a@{ shape: rounded, label: "000-020: sMain, setup, networks, begin" }
    b@{ shape: rect, label: "030-070: input devices, area, game, dialog, menu" }
    c@{ shape: rect, label: "080-230: shader, AI, chat, quests, talk, work rate,<br>object collision and conditions, craft, zones, joint order, light" }
    d@{ shape: rect, label: "240-340: units move, pawn AI, collision, lock-on, GUI;<br>sync lock-on and units; units and AI move-after" }
    e@{ shape: rect, label: "350-450: effects, GPU particles, camera, physics,<br>area hits, zone, browser, sound, weather, items, grass" }
    f@{ shape: rect, label: "460-530: scene, shadow, tool, primitives, coprocessor,<br>sync collision, context manager, render" }
    g@{ shape: rect, label: "540-600: end render, GUI, GPU particles, fonts, primitives, physics, coprocessor" }
    h@{ shape: rounded, label: "610-660: archive manager, environment map, capture,<br>exception check, unit pointers, memory check" }
    a --> b --> c --> d --> e --> f --> g --> h
```

What the order shows:

- **Network before input before game.** `MOVE_PROFILE_010_MOVE_NETWORKS` comes before the input devices (030) and the game (050): a frame sees the packets received since the last one.
- **Units in three passes.** `240_MOVE_UNIT`, then `320_SYNC_UNIT`, then `330_MOVEAFTER_UNIT`. `sUnit` steps every [move line](game-logic.md#units-and-move-lines) in each pass; its reconstructed `sUnit::move()` walks the lines in the order `getMoveLineId` gives, skips the frame when `sMain` is paused and not skipping, and opens a sync point (`nSyncPoint::SP_BEFORE_MOVE`, `SP_BEFORE_MOVEAFTER`, `SP_BEFORE_SYNC`) before each pass.
- **Begin and end pairs.** Several systems start work in one phase and collect it later: render (530, 540), GUI (290, 550), GPU particles (360, 560), primitives (490, 580), physics (380, 590), the coprocessor (500, 600). Work between the pair runs on other threads *(inferred from the pairing and the thread members below)*.
- **Resources after rendering.** The archive manager (610) runs after the frame is drawn.

The framework's `sMain::move` and the game's override are stubs, so whether every phase runs every frame, and under which conditions, is not shown.

## Threads

The threads the declarations hold, each with its owner:

| Thread | Owner and evidence |
| --- | --- |
| main | `sMain::mMainThreadID` |
| job threads, up to 6 | `sMain::mJobThread[6]`, `cSystem::MAX_JOBTHREAD = 6`; priority 700, 1 MiB stack (`sMain::JOB_PS4`) |
| delayed-job threads, up to 6 | `sMain::mDelayJobThread[6]`, `MAX_DELAYJOBTHREAD = 6`; priority 730 |
| asynchronous chain | `sDDOMain::mAsyncThread` (an `MtThread`), up to 8 chained functions (`MAX_ASYNC_FUNCTION_CHAIN`) |
| browser | `sDDOMain::mBrowserThread`, `threadOrder` and `threadWait` |
| render | `sRender::mThreadHandle` with the semaphores `mRenderEvent` and `mSyncEvent` |
| resource loader | `sResource::mLoaderThreadHandle`, fed by `mpLoadList[1024]` |
| resource decode, up to 4 | `sResource::mDecodeThread[4]` with their event flags |
| physics | `nPhysics::Thread`, `nPhysics::System` *(the physics units' names)* |

### Jobs

A job is an object and a member function: `sMain::JOB_WORK` holds an `MtObject*` and an `MT_MFUNC`, and `JOB_WORK_PARAM` adds a 32- or 64-bit argument. `addJob` queues up to 8,096 jobs (`MAX_JOB`) for `executeJob(JOB_MODE)`; `addDelayJob` queues up to 4,096 (`MAX_DELAY_JOB`) and returns a `JOBHANDLE` that `blockJob`, `breakJob` and `checkJob` take. A system that splits its frame work across cores does it through these *(inferred: the job bodies are stubs)*.

### Locks

`cSystem` carries a critical section (`mCS`) with `lock`, `tryLock` and `unlock`, a `mThreadSafe` flag, and a static `mJobSafe` with `isJobSafe`. `cSystem::cAutoCriticalSection` locks a system for a scope.

## Related

- [Game logic](game-logic.md) for what the unit passes step.
- [Rendering](rendering.md) for the render thread's side.
- [Resource lifecycle](../resources/lifecycle.md) for the loader and decode threads.
