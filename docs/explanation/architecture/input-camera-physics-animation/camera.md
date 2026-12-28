# The camera

How the client frames the game: one game camera that follows the player, a library of camera settings that the game asks for when something needs framing, such as a large enemy, a conversation or a lock-on, the blends that carry the view from one setting to the next, and the shakes and cut-scene cameras on top. It belongs to the [input, camera, physics and animation](index.md) section.

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: `uCameraGame::update`, `cCamImpBase::adjust`, `cCamInterPreset::interporate` and `cCameraQuake::execute`.

## A camera is a unit

A camera is a [unit](../../../reference/glossary.md#unit), `uCamera : cUnit`, with a position, an up vector, a target, a field of view, near and far planes and an aspect ratio (`mCameraPos`, `mCameraUp`, `mTargetPos`, `mFov`, `mNearPlane`, `mFarPlane`, `mAspect`). The framework adds a free camera, a camera that plays a motion and an orthographic one (`uFreeCamera`, `uMotionCamera`, `uOrthoCamera`); the game adds `uCameraBase : uCamera`, which carries the quakes, and `uCameraGame : uCameraBase`, the one camera the player looks through in play. `sCamera` and `sCameraExt` hold the active cameras for each viewport (`sCameraExt::getGameCamera`). The camera moves at `370_MOVE_CAMERA`, after the units, so it frames where the player and the enemies ended up this frame ([The order of a frame](../main-loop/frame.md)).

## Camera settings and who asks for them

What the camera does at a moment is a *camera parameter set*, a `cCamExParam`. Sets are loaded from camera parameter lists ([rCameraParamList](../../../reference/resource-classes/event-and-camera/rCameraParamList.md), `.cpl`, 326 files, [XFS](../../../reference/glossary.md#xfs) files of data version 6): the common ones under `camera/cam`, one per large enemy under `camera/cam/em`, and the ones a scene's script asks for. A set has:

- **a type** (`nCameraGame::CAMERA_TYPE`): normal, third-person, talk, first-person, lock-on, magic, animation, motion, the over-the-shoulder *SDR* camera (`cCamExParamSdr`) and the target camera (`cCamExParamTarget`) among them *(the reading of `SDR` as shoulder is inferred from its members, a camera offset and a target margin)*;
- **a target** (`nCameraGame::TARGET_TYPE`): the player, the unit that asked, a point in the world, a shell, the partner of a conversation, or an enemy, NPC or object chosen by group and id, with a joint to aim at;
- **where to stand**: a distance, a height, side and depth offsets, a field of view and a roll, the limits of the vertical angle, a control curve and margins that keep the target in frame;
- **how to arrive and leave**: an interpolation for the start and one for the end (`cCamInterPreset::INTER_TYPE`: linear or rotating, about the player or the world), each a number of frames and a Hermite curve, and how the frames count (`FRAME_TYPE`: by time, or by how fast the camera or the target moves);
- **when it may be used**: a priority, conditions, a request group and the frames for which a group cannot ask again (`mPriority`, `mConditionFlag`, `mRequestGroup`, `mCantReqFrame`, `mCantReqGroupBit`);
- **extras**: a quake to play (`mQuakeNo`) and depth-of-field settings for the time it is active (`mDOFFilterNear`, `mDOFFilterFar`, `mDOFFilterFocal` and the blur limits, [Post-processing](../rendering/post-processing.md)).

A unit asks for a set, and the camera decides whether to take it (IDA's decompilation of `uCameraGame::canChangeExCamera`). The target must exist; a lock-on set needs its lock target too. If a set is already active by request, the new one must have a strictly higher priority. Then the set's conditions, each a bit of `mConditionFlag`, must hold: the player within `mConditionPlDist` of the target; a clear line from the target to the player, both raised by 100 units, through the collision world; the camera within `mConditionCamDist` of the target; and a clear line from the target to the camera. So a boss's framing takes over only when the player is near it and can see it, and a lesser request never interrupts a greater one. The camera also keeps a history of recent requests (`stReqHistory`, up to 20).

## Following, blending and staying out of walls

The active set is carried out by an implementation object, a `cCamImpBase` made from the set (`createCamImpInstance`): the base for most types, and `cCamImpSdr` and `cCamImpTarget` for the shoulder and target cameras. Each frame it runs four steps, `ctrl`, `move`, `adjust` and `final` *(the order is inferred from the names and the parameters, which pass an ideal camera and target position from one step to the next)*:

1. **control**: the player's right stick turns the camera about its target (`uCameraGame::camCtrl(isRStick)`), within the set's angle limits;
2. **move**: the ideal position follows from the target, the distance, the height and the angles; the camera follows its ideal position and target with springs (`initInterParam(camSpring, tarSpring)`) rather than jumping to them; a camera can swing behind the player (`behindPlayer`) or turn toward a target (`lookTarget`);
3. **adjust**: the camera is kept out of the world's geometry. In IDA's decompilation, `adjust` asks the collision system to sweep a convex shape toward the ideal position (`sCollision::castConvex`) and to push a position out of the geometry (`sCollision::adjustPosition`), checks the dynamic collision of moving parts, and reads the ground's height field, so that the camera stops short of a wall instead of passing through it ([Physics and collision](physics-and-collision.md#asking-the-world));
4. **final**: the result becomes the unit's position, target, field of view and roll.

When the set changes, the camera blends from where it is to the new set's view (`cCamInterPreset::initialize` and `interporate`). The blend starts from the current position, target, roll and field of view, remembers the start as angles and a distance about the player, and moves over the set's frames along its Hermite curve, either in a straight line or turning about the player or a point in the world.

## Shakes

A camera shake is a *quake*. The game's one quake table, [rCameraQuakeList](../../../reference/resource-classes/event-and-camera/rCameraQuakeList.md) (`cam_quake.cql`), names each shake with its head, main and tail times, its magnitude, its centre, radius and spread, its damping and period, its roll and its fade curves. `uCameraBase` runs several at once in tasks (`QUAKE_TASK`, from the camera set, a scene's script or a motion's sequence, `QUAKE_MOT_SEQ_…`), each set with those values (`cCameraQuake::set(task, headTime, mainTime, tailTime, magnitude, pos, radius, spread, …)`) and stepped by its own scheduler. A vibration resource can shake the camera too ([Input](input.md#vibration-and-the-cameras-shake)).

## Cut scenes and large enemies

A cut scene does not use the game camera's sets: it plays camera cuts from its camera list ([rCameraList](../../../reference/resource-classes/event-and-camera/rCameraList.md), `.lcm`), which hold the motion curves of each cut's position, target, rotation and field of view ([Events, cutscenes and the scenario](../../features/events.md)). Large enemies have their own table ([rLargeCameraParam](../../../reference/resource-classes/event-and-camera/rLargeCameraParam.md), `em_large_camera.lcp`): two ranges per enemy id with the camera and group to use.

## What is still unknown

- The springs' constants and how a set's control curve shapes the stick's turn.
- How `cCamImpTarget` frames two subjects at once, in part. Its move step is now recovered: it aims at one subject (the set's target type, offset, joint, group and id) and places the camera relative to another (`mCameraTarget` and `mCameraOffset`), and it holds the player's turn to between -10° and 30° up and down and ±45° sideways (`mCtrlX`, `mCtrlY`; the axes *[inferred](../../../reference/glossary.md#inferred)* from the names). Its control and blending steps (`ctrlSub`, `interporateSub`) were not read.
- What creates the unit that takes the camera over for a motion camera. The hand-over itself is now read (IDA, PS4): only the offset motion camera unit calls it, `uOfsMotionCamera`'s constructor asking for the motion camera (`sCameraExt::setMotionCamera`) and its `kill` handing the camera back (`cancelMotionCamera`). That unit is made only by its class name, through its type information, and no file of the PC client's text dump names it.

Checked again: no file of the PC client's text dump names a camera spring. Each set's control curve is data: every camera parameter list (`.cpl`) holds a `mCtrlCurve` per set, for example [`em010205.cpl.json`](/client/02030004-v2/EM/EM010205/camera/cam/em/em010205.cpl.json), but the code that applies it to the stick is not read here.
