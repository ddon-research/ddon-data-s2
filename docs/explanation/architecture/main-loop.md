# About the main loop and threads

How the client runs a frame: the application object, the order in which it steps its systems, and the threads that work beside the main one. This is the arc42 runtime view of one frame, for readers who know the [layers](index.md#5-building-blocks-level-1) and the [system pattern](frameworks.md#how-the-game-extends-the-framework).

!!! warning "Partial"
    The application object, its systems, the frame's phases and the thread structures are [DWARF](../../reference/glossary.md#dwarf) declarations. The bodies that run the frame are mostly not reconstructed: `sMain::move`, `sDDOMain::move`, `sMain::executeJob`, `sMain::jobProc` and the thread handlers are [stubs](../../reference/glossary.md#stub), bodies not recovered, while `sUnit::move`, `sUnit::moveAfter` and `sUnit::sync` have [rendered bodies](../../reference/glossary.md#rendered-body), real code. The frame order below is read from an enumeration's names and values, so it is *[inferred](../../reference/glossary.md#inferred)* as the call order until `sDDOMain::move` is reconstructed.

## The application object

`sMain` (`XFramework/sMain.h`) is the framework's application: a `cSystem` that owns the frame timer, the frame rate (`mFps`, `mMaxFps`, `mActualFps`), the delta time (`mDeltaTime` with a border and a limit), pause, and the job threads. Its static `mpInstance` is the one instance.

The game's application is `sDDOMain : sMain` (`DD_ONLINE/prog/sDDOMain.h`). It adds one pointer per system, 95 in all, from `mpRender` (an `sRender`) to `mpBJOrder` (an `sBakingJointOrder`): the framework's systems through their game subclasses (`sResourceExt`, `sGUIExt`, `sNetworkExt`) and the game's own (`sQuestManagerExt`, `sPlayerManager`, `sCraftManager`, `sMyRoom`). Each system is also reachable through its class's static instance; `sDDOMain`'s pointers fix which ones exist in this build.

## The order of a frame

`sDDOMain::MOVE_PROFILE` names 68 profiling phases, numbered in steps of ten. `beginProfile(MOVE_PROFILE)` and `endProfile()` bracket each, so the enumeration reads as the frame's step list. The diagram shows in what order a frame steps the systems, and which systems keep work open across phases. The top row is the 68 phases in eight groups, left to right in enumeration order; each bar below runs from a system's begin phase to its end phase. Everything is dashed because the order is *inferred* (see the admonition).

![A frame as a timeline: eight dashed groups of MOVE_PROFILE phases from 000-020 (sMain, setup, networks) to 610-660 (archive manager, memory check); below them six bars from begin to end phase: GUI 290 to 550, GPU particles 360 to 560, physics 380 to 590, primitives 490 to 580, coprocessor 500 to 600, and the render thread 530 to 540, all ending in the 540-600 group.](../../diagrams/architecture-frame-timeline.svg)

What the order shows:

- **Network before input before game.** `MOVE_PROFILE_010_MOVE_NETWORKS` comes before the input devices (030) and the game (050): a frame sees the [packets](../../reference/glossary.md#packet) received since the last one.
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
- [Rendering](rendering/index.md) for the render thread's side.
- [Resource lifecycle](../resources/lifecycle.md) for the loader and decode threads.
