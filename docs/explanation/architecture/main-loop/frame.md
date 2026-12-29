# The order of a frame

How the client runs one frame: how the framework paces it and measures its delta time, the order in which the game's application steps its systems, the three passes over the units, and the places where the main thread hands work to another thread and waits for it. It belongs to the [Main loop and threads](index.md) section; the threads themselves are on [Threads and jobs](threads-and-jobs.md).

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Without a body ([stubs](../../../reference/glossary.md#stub)): `sDDOMain::move` and `sRender::begin`.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## Pacing the frame

Each frame begins in the framework's `sMain::move`, which `sDDOMain::move` calls first. It decides whether the frame runs, how long it waited, and how much game time it stands for (IDA):

- **Pause.** While `mPause` is set, the frame counts as paused (`mPauseBefore`), except that a skip count (`mSkip`) lets single frames through, one per count, so a paused game can be stepped frame by frame.
- **The measured rate.** Every frame adds to a counter, and once more than a second has passed the actual rate is the frames counted over the seconds elapsed (`mActualFps`).
- **Two counters.** The real counter advances with the time that has passed, the ideal counter with the frames that should have run, each frame worth one second's worth of ticks at the target rate (`mFps`). Their difference, divided by a second's ticks, is how many frames late the game is.
- **Waiting.** With `mFrameWait` set, the main thread yields until the real counter reaches the ideal one, and the delta time is always one frame. Otherwise it waits until at least the minimum share of a frame has passed, the target rate over the maximum rate (`mFps / mMaxFps`): it sleeps while 2 ms or more remain, and spins for the rest.
- **The delta time.** `mDeltaTime` is the frame's length in frames of the target rate, 1.0 for a frame on time. A frame later than `mDeltaTimeBorder` is not caught up: its lateness is added to `mDelayFrame`, the ideal counter jumps to the real one, and the frame counts as one. A shorter delay is clamped to `mDeltaTimeLimite` (at least 1), so a body moved by the delta time never moves more than that many frames' worth in one step *(the purpose is inferred; the clamp is in the code)*.

Then the frame opens its first [sync point](#the-units-three-passes) (`nSyncPoint::SP_FRAME_ENTRY`) and refreshes the holders of unit pointers (`cUnitPtrHolder::update`), and the job threads take the count set for this frame (`mNextJobThreadNum`).

## The steps

`sDDOMain::move` then steps the systems, each one a [system](../../../reference/glossary.md#system) whose `move` is its [vtable slot](../../../reference/glossary.md#vtable-slot) 7, the eighth entry, counting from 0, of its class's table of virtual functions; slots 10 to 12 are each class's own, such as `setup`, `begin` or `end` (DWARF names each slot). The diagram shows the frame from top to bottom; a box with two steps is a place where the asynchronous thread runs one step while the main thread runs the other, and the main thread waits for it before going on.

```mermaid
--8<-- "diagrams/architecture-frame-order.mmd"
```

In more detail, in the order of the calls in IDA's decompilation of `sDDOMain::move` (each step *[inferred](../../../reference/glossary.md#inferred)* from it):

1. **Begin.** The platform utilities and the coprocessor begin; the resource, effect and zone systems run their `setup`; the browser thread is woken for its frame's start; the world offset is applied; the world collision runs its `setup`; the physics system swaps its two contact arrays and runs its `setup` and `begin`; primitives, GPU particles and the GUI begin; rendering and the grass begin.
2. **Input.** Vibration, the pads, the keyboard, the user manager, the platform's dialogs, saved data, the mouse and the input manager, so that everything after sees this frame's input ([Input](../input-camera-physics-animation/input.md)).
3. **The game's systems.** The area, the game, dialogs, menus, shaders, AI, the keyboard interface, chat, text input, talk, the pawns' talk, the work rate, object collision and conditions, crafting, and the zones' units and status.
4. **Before the units.** The joint order is checked and baked (`sBakingJointOrder`), rewards, the player's room, the object collision's setup for the units' move, and the lights.
5. **The units' first pass,** `sUnit::move`, then the pawns' notices and their system.
6. **World collision beside the quests.** The asynchronous thread runs the quest manager while the main thread moves the world collision.
7. **Lock-on, the GUI's move, text entry and the general points,** then the lock-on's sync.
8. **The units' second pass,** `sUnit::sync`, while the asynchronous thread prepares rendering (`sRender::beforeMove`).
9. **The units' third pass,** `sUnit::moveAfter`; the units' display control, the occluders, the AI's after-step and the effects; the GPU particles; the **camera**, then the **physics** step (`sPhysicsExt::move`).
10. **Jobs.** The area hits and the weather manager are queued as jobs and run across the job threads (`executeJob(JOB_DYNAMIC)`, [Jobs](threads-and-jobs.md#jobs)).
11. **The zones, the browser's frame and movies.**
12. **Network beside sound.** The asynchronous thread steps the sound while the main thread steps remote calls, the guide, the **network** ([Network](../network/index.md)), the Caplink, the HTTP client and the patcher, the item manager and the benchmark; the grass ends.
13. **Jobs again.** The scene and the shadows are queued as jobs and run; the asynchronous step is collected.
14. **Tools, primitives and the coprocessor,** then the world collision's `sync` and the context manager.
15. **Rendering beside the units' pointers.** The asynchronous thread updates the units' pointers (`sUnitExt::unitAllUpdatePtrSingle`) while the main thread moves the render system.
16. **End.** The GUI and the GPU particles end, before or after rendering ends depending on whether rendering runs in parallel (`mParallelRenderingActive`); rendering ends; the dynamic font is updated; primitives end; the physics system ends; the coprocessor ends; the archive manager, the environment maps and capture are stepped.

So a button read in step 2 moves a character in step 5, the camera frames the character's new place in step 9, and the frame is drawn from that. A packet that arrives is handled in step 12, after the units have moved, so its effect on them shows in the next frame.

## The units' three passes

Every unit is stepped three times a frame, `move`, `sync` and `moveAfter`, each over all the [move lines](../game-logic.md#units-and-move-lines) in the order `getMoveLineId` gives. The rendered `sUnit::move` skips the frame when `sMain` is paused and not stepping a frame, and opens a sync point before each pass (`nSyncPoint::SP_BEFORE_MOVE`, `SP_BEFORE_SYNC`, `SP_BEFORE_MOVEAFTER`). A sync point marks a place in the frame; what the game hangs on each is open ([below](#what-is-still-unknown)). The passes let a unit act in the first, read what the others did in the second, and settle in the third: a character attached to another can follow its new place only once both have moved *(inferred from the names and the order)*.

## The profiling phases are not the order

`sDDOMain::MOVE_PROFILE` names 68 profiling phases, from `000_MOVE_SMAIN` to `660_CHECKBROKENMEMORY`, their names numbered mostly in steps of ten, and `beginProfile(MOVE_PROFILE)` and `endProfile()` measure each. The numbers read like a step list, and much of the frame does follow them, from the setups (`005`) and the input (`030`) to the units' passes (`240`, `320`, `330`), the camera and physics (`370`, `380`) and the ends (`540` to `600`). Where the asynchronous thread takes a step, it does not: the quest manager (`120`) runs beside the world collision (`270`), after the units' first pass; the sound (`420`) runs after the weather (`430`), which is a job; the units' pointers (`650`) are updated beside the render's move (`530`). The network's phase is `010`, yet the network is stepped late, after the units, the camera and the physics. So the numbers name the phases for the profiler's display, and the order is `sDDOMain::move`'s.

## What is still unknown

- Which systems listen at each sync point. What a sync point does is known (IDA, `nSyncPoint::cSyncPointDefinition`, `sSyncPoint::updateStatus`): opening one records it as the current point and runs, in the order they were queued, the one-time callbacks waiting for it, each an object's method (run only if the object still says it is valid) or a plain function, and clears them. The points are opened by the frame (`sMain::move`), the start of rendering (`sRender::begin`) and the units' passes and drawing (`sUnit::move`, `sync`, `moveAfter`, `draw`); the code that queues the callbacks is inlined into its callers and is not traced here.
- Under which conditions a step is skipped: several are guarded by a system's presence or a flag that is not traced here.
- How the units' passes divide their work among the move lines' units in detail: the per-line step is in `sUnit`'s rendered bodies but not summarized here.
