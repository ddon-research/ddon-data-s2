# About input, the camera, physics and animation

Four subsystems that turn the player's hands into movement on the screen: input reads the pads, the keyboard and the mouse; the camera follows the player and frames the action; physics and collision keep bodies on the ground and out of walls, and let loose objects fall; animation plays the motions of every body and bends them to the world. This page is the overview of their section, with one child page for each. For readers who know [units](../game-logic.md#units-and-move-lines) and the [frame order](../main-loop/frame.md).

!!! warning "Partial"
    The classes are DWARF declarations; the bodies are partly reconstructed. Of the methods with code: input 140 of 231 have a [rendered body](../../../reference/glossary.md#rendered-body), real code in place of an empty one, cameras 340 of 498, physics and collision 1,026 of 1,820, animation 686 of 932. Where a child page says what a [stub](../../../reference/glossary.md#stub) does, it cites IDA's decompilation of the ELF, which only corroborates.

## The section

- [Input](input.md): the pad's state each frame, auto-repeat, the sticks as directions, the key configuration, and vibration with its camera shake.
- [The camera](camera.md): the game camera, its parameter sets and their priorities, the blends between them, lock-on, quakes and the cut-scene cameras.
- [Physics and collision](physics-and-collision.md): the static collision meshes and their queries, how a character is kept on the ground, the hit shapes of attacks, and the rigid-body solver.
- [Animation](animation.md): the motion files and their compressed keys, the eight motion layers of a model and how they blend, and the constraints that follow them.

## How they meet in a frame

The four are stepped in the frame's order ([The order of a frame](../main-loop/frame.md)), and the order is what joins them:

| Phase | What runs |
| --- | --- |
| `030_MOVE_INPUTDEVICES` | the pads, the keyboard and the mouse are read: this frame's input |
| `160_MOVE_OBJCOLLISION` | the game's object collision: the hit shapes of bodies and attacks |
| `220_MOVE_BJORDER` | the baking order of the joints |
| `240_MOVE_UNIT` … `330_MOVEAFTER_UNIT` | the units move: characters act on the input, play their motions, and their constraints run |
| `270_MOVE_COLLISION`, `510_SYNC_COLLISION` | the world collision moves and is synchronized |
| `370_MOVE_CAMERA` | the camera moves, after the units, so it frames where they ended up |
| `380_MOVE_PHYSICS` … `590_END_PHYSICS` | the rigid-body step runs, started and collected later |
| `390_MOVE_AREAHIT` | the game's area hits |

So a button pressed in this frame moves the character in this frame, and the camera follows the character's new place before the frame is drawn. The rigid bodies' step runs beside the drawing and is collected at the frame's end *(inferred from the pairing of the phases)*.

## The files

Each child page names its files; their headers, read on the PC client's files, are:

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

- Which of the frame's phases run every frame and under which conditions: `sDDOMain::move` is a stub ([The order of a frame](../main-loop/frame.md)).
- How the physics thread's work is split between the begin and the end of its pair.
