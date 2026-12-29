# About input, the camera, physics and animation

Four subsystems that turn the player's hands into movement on the screen: input reads the pads, the keyboard and the mouse; the camera follows the player and frames the action; physics and collision keep bodies on the ground and out of walls, and let loose objects fall; animation plays the motions of every body and bends them to the world. This page is the overview of their section, with one child page for each. For readers who know [units](../game-logic.md#units-and-move-lines) and the [frame order](../main-loop/frame.md).

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Without a body ([stubs](../../../reference/glossary.md#stub)): `sDDOMain::move`.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## The section

- [Input](input.md): the pad's state each frame, auto-repeat, the sticks as directions, the key configuration, and vibration with its camera shake.
- [The camera](camera.md): the game camera, its parameter sets and their priorities, the blends between them, lock-on, quakes and the cut-scene cameras.
- [Physics and collision](physics-and-collision.md): the static collision meshes and their queries, how a character is kept on the ground, the hit shapes of attacks, and the rigid-body solver.
- [Animation](animation.md): the motion files and their compressed keys, the eight motion layers of a model and how they blend, and the constraints that follow them.

## How they meet in a frame

The four are stepped in the frame's order ([The order of a frame](../main-loop/frame.md#the-steps), read in IDA's decompilation of `sDDOMain::move`), and the order is what joins them:

| Step, in the order of the calls | What runs |
| --- | --- |
| begin | the world collision's `setup`; the physics system swaps its two contact arrays and runs its `setup` and `begin` |
| input | vibration, the pads, the keyboard, the mouse and the input manager are read: this frame's input |
| the game's systems | among them the object collision, the hit shapes of bodies and attacks (`sObjCollision`) |
| before the units | the joints' baking order (`sBakingJointOrder`) and the object collision's setup for the units' move |
| the units' passes | `move`, then `sync`, then `moveAfter`: characters act on the input, play their motions, and their constraints run; the world collision moves after the first pass |
| camera, then physics | the camera moves after the units, so it frames where they ended up; then the rigid-body step (`sPhysicsExt::move`) |
| jobs | the area hits, as a job beside the weather |
| end | the world collision's `sync`; the physics system's `end` |

So a button pressed in this frame moves the character in this frame, and the camera follows the character's new place before the frame is drawn. The profiling phases' numbers (`030_MOVE_INPUTDEVICES`, `240_MOVE_UNIT`, `370_MOVE_CAMERA`, `380_MOVE_PHYSICS`) follow this order for these four, though not for every system.

## The files

Each child page names its files; their headers, read on the [PC client](../../../reference/glossary.md#pc-client)'s files, are:

| File | Class | Header on the files |
| --- | --- | --- |
| `.vib` | [rVibration](../../../reference/resource-classes/effect/rVibration.md) | magic `VIB\0`, version 0x20110824 |
| `.cpl`, `.cql` | [rCameraParamList](../../../reference/resource-classes/event-and-camera/rCameraParamList.md), [rCameraQuakeList](../../../reference/resource-classes/event-and-camera/rCameraQuakeList.md) | [XFS](../../../reference/glossary.md#xfs) files (`XFS\0`, major version 15; the class's data version 6 for a parameter list) |
| `.lcm` | [rCameraList](../../../reference/resource-classes/event-and-camera/rCameraList.md) | magic `LCM\0`, version 5 |
| `.sbc` | [rCollision](../../../reference/resource-classes/collision-and-physics/rCollision.md) | the id `SBC` and 0xff, then 2,011,120,600 plus a sub-version |
| `.col` | [rObjCollision](../../../reference/resource-classes/collision-and-physics/rObjCollision.md) | magic `COL\0`, version 110 |
| `.rbd` | [rRigidBody](../../../reference/resource-classes/collision-and-physics/rRigidBody.md) | magic `RBD\0`, version 2,011,052,504 |
| `.lmt` | [rMotionList](../../../reference/resource-classes/animation-and-motion/rMotionList.md) | magic `LMT\0`, version 67, then the motion count (165 in a sampled enemy's set) |
| `.swm` | [rSwingModel](../../../reference/resource-classes/model-and-mesh/rSwingModel.md) | magic `SWM\0`, version 3805 |

## What is still unknown

- Under which conditions the frame skips one of these steps ([The order of a frame](../main-loop/frame.md#what-is-still-unknown)).
- How the physics solver computes each pair's impulse, and how a body caught between several surfaces is resolved ([Physics and collision](physics-and-collision.md#what-is-still-unknown)). The physics system runs on a thread of its own: `begin` wakes it for one simulation step and `end` waits for it.
