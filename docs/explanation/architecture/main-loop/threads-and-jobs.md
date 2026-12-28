# Threads and jobs

The threads that work beside the main one, and the three ways the main thread hands them work: jobs that every job thread shares and the main thread waits for, delayed jobs that run in the background and are collected by handle, and the asynchronous thread that runs one step of the frame while the main thread runs another. It belongs to the [Main loop and threads](index.md) section; where in the frame each is used is on [The order of a frame](frame.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: `sMain::jobProc`, `sDDOMain::move`, `sOmManager::move`, `sSetManager::move`, `sPrimitive::endBranch` and `cDraw::endCommand`. Each job thread's loop, `sMain::jobLoop`, waits for its start bit in the event flag (bit `2 × job_index`), runs `jobProc` and sets its done bit (the next one), until the thread is told to exit.

## The threads

| Thread | Owner and evidence |
| --- | --- |
| main | `sMain::mMainThreadID`; it runs the frame and takes part in every job batch |
| job threads, 5 beside the main one | `sMain::mJobThread[6]`, `cSystem::MAX_JOBTHREAD = 6`, of which the main thread is the first; priority 700, 1 MiB stack (`sMain::JOB_PS4`); `createThread` starts the other five on the first batch (IDA) |
| delayed-job threads, up to 6 | `sMain::mDelayJobThread[6]`, `MAX_DELAYJOBTHREAD = 6`; priority 730 |
| asynchronous chain | `sDDOMain::mAsyncThread` (an `MtThread`), up to 8 chained functions (`MAX_ASYNC_FUNCTION_CHAIN`) |
| browser | `sDDOMain::mBrowserThread`, `threadOrder` and `threadWait` |
| render | `sRender::mThreadHandle` with the semaphores `mRenderEvent` and `mSyncEvent` ([Rendering](../rendering/index.md)) |
| resource loader | `sResource::mLoaderThreadHandle`, fed by `mpLoadList[1024]` ([Resource lifecycle](../../resources/lifecycle.md)) |
| resource decode, up to 4 | `sResource::mDecodeThread[4]` with their event flags |
| sound, update and load | `sSound::UpdateThread`, `sSound::LoadThread` ([Sound](../sound/index.md)) |
| physics | `nPhysics::System`'s own main thread and job threads, three tasks in all, synchronized by the event flag `PhysicsEventFlag` (IDA, `nPhysics::System::create_thread`) |

## Jobs

A *job* here is a piece of a system's frame work that any job thread can run, not a character's [job](../../../reference/glossary.md#job): an object and one of its member functions (`sMain::JOB_WORK`, an `MtObject*` and an `MT_MFUNC`), with a 32- or 64-bit argument in `JOB_WORK_PARAM`. A system queues its jobs with `addJob`, up to 8,096 a batch (`MAX_JOB`), and the frame runs the batch with `executeJob(mode)` at the points [The order of a frame](frame.md#the-steps) names, such as the area hits and the weather, or the scene and the shadows.

In IDA's decompilation, `executeJob`:

1. returns at once if no job is queued; on the first batch it starts the job threads;
2. resets the batch's next-job index (`mJobPt`) and records the mode;
3. with one job, or one thread, runs the batch on the main thread alone;
4. otherwise marks the systems as running jobs (`cSystem::setJobSafe(true)`), wakes each active job thread by its bit in an event flag (two bits per thread, the even one to start and the odd one for done), runs the batch on the main thread too, and waits until every thread it woke has set its done bit;
5. clears the batch.

Each thread, the main one included, runs the same loop (`jobProc`): it takes the next job by an atomic increment of `mJobPt` and runs it, until the index passes the batch's end. So the jobs are shared out as the threads become free, a fast thread taking more of them, and the batch ends when the last job ends. The modes differ only in the argument each job gets: none (`JOB_DYNAMIC`), the thread's number (`JOB_DYNAMICID`), or the job's own 32-bit, 64-bit or pointer argument (`JOB_DYNAMIC32`, `JOB_DYNAMIC64`, `JOB_DYNAMICPTR`). A job thread between batches waits on its start bit (`jobLoop`). The count of job threads can change between frames: `sMain::move` takes `mNextJobThreadNum` at each frame's start.

## Delayed jobs

A delayed job is one the caller does not wait for at once. `addDelayJob` writes it into a ring of 4,096 entries (`MAX_DELAY_JOB`, the write index masked to 12 bits), under the application's lock when it is thread-safe, signals the delayed-job semaphore, and returns the write index as the job's handle (`JOBHANDLE`). Each delayed-job thread takes the next job (`getDelayJob`), runs it and clears its entry, or sleeps for a millisecond when there is none (`delayJobLoop`). The caller later asks after its handle: `checkJob` whether it has run, `blockJob` to wait for it, `breakJob` to give it up *(from the names; those three are not read here)*.

## The asynchronous thread

The game's application has one more thread of its own, which runs a chain of up to eight functions each time it is signalled (`sDDOMain::AsyncThread::execute`, IDA): it waits on a semaphore, then calls the chain's functions in order until an empty one, marking each done and clearing it. `sDDOMain::move` fills the chain with one step, signals the thread, runs another step itself, and spins until the thread has finished. In this build the chain holds one function at a time: the quest manager beside the world collision, rendering's preparation beside the units' sync pass, the sound beside the network, and the units' pointer update beside the render's move ([The order of a frame](frame.md#the-steps)).

The browser thread is used the same way: the frame wakes it for the browser's start of frame and for its function, and waits on it (`threadOrder`, `threadWait`).

## Locks

`cSystem` carries a critical section (`mCS`) with `lock`, `tryLock` and `unlock`, a `mThreadSafe` flag, and a static `mJobSafe` with `isJobSafe`. `cSystem::cAutoCriticalSection` locks a system for a scope. A system's code can ask `isJobSafe` whether a job batch is running on several threads, the window that `executeJob` opens with `setJobSafe(true)` and closes after the batch, and lock only then *(the use is inferred from the pairing)*.

## What is still unknown

- How the rendering thread's work is split from the main thread's. The physics side is now read (IDA, `nPhysics::System::create_thread`, `MainThreadFunction`, `job_thread_function`): the physics system makes its own threads, a main one that waits for `begin`, runs one simulation step over the frame's time and signals `end`, and job threads that run the solver's shares, three tasks in all (`mNumUseTask = 3`), each woken by its bit in the event flag `PhysicsEventFlag` ([Physics and collision](../input-camera-physics-animation/physics-and-collision.md#rigid-bodies)).
- How many delayed-job threads run, in part, and which systems queue delayed jobs. `sMain::createDelayJobThread` starts at most six: it takes the count it is given, caps it at 6, and waits until each thread reports itself active; the count is the same value that sets the job threads (`mJobThreadNum`, which is one less when it is above 3), and where that value comes from is still open. Four places queue a delayed job through `sMain::addDelayJob`: the AI's tasks (`cAITask::moveTask` and `moveJobOnDelayJob`), the creation of a JPEG texture (`rTextureJpeg::createTextureJpeg`) and the geometry groups' move (`uGeometry2Group::move`).
- What each system's job batch holds. Which systems run one is now known: besides the frame itself (`sDDOMain::move`), IDA shows `sMain::executeJob` called by the units' passes and drawing (`sUnit::move`, `moveAfter`, `draw`), the AI (`sAI::move`), the collision system's contacts, object collision setup and skinned meshes (`sCollision`), the dynamic scenery collision (`uDynamicSbc::updateCollision`), the area hits (`sAreaHit::move`), the display control list (`sControlManager::updateDispCtrlList`), the objects (`sOmManager::move`), the placement of enemies, NPCs, objects and general points (`sSetManager::move`, `moveEnemy` and its four lot managers), the primitives (`sPrimitive::endBranch`) and the draw commands (`cDraw::endCommand`).
