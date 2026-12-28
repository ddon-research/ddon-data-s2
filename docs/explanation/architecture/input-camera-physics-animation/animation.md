# Animation

How the client moves a body: the motion files and the packed keys they store, how a model picks a motion by number, plays it on one of eight layers and blends into the next, the sequence flags that time what happens during a motion, and the constraints and secondary motion that bend the result to the world. It belongs to the [input, camera, physics and animation](index.md) section. What each motion-related file holds is told on [Character animation](../../resources/character-animation.md); this page tells how the engine plays it.

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: `uModel::setMotionEx` and `updateMotionJointParamEx`, `nMotion::calcMotionKey` and `calcCurveKey`.

## The motion file

A body's motions are a motion list, an [rMotionList](../../../reference/resource-classes/animation-and-motion/rMotionList.md) (`.lmt`, 1,818 files; on the files the magic `LMT\0`, the version 67 and the motion count, 165 in a sampled enemy's set). A motion (`nMotion::MOTION_INFO`) has a frame count, a loop frame, and one curve per animated channel of a joint, a position, a rotation or a scale, each a `MOTION_PARAM` with a type, a usage, a joint type and number, and a weight.

The curves are stored in packed key formats, chosen per curve to fit its motion in fewer bytes (`nMotion::MOTION_PARAM::TYPE`):

| Kind | Formats |
| --- | --- |
| constants | a position or a rotation held for the whole motion (`T_VECTOR3_CONST`, `T_QUATERNION3_CONST`) |
| full precision | three or four floats per key (`T_VECTOR3`, `T_QUATERNION4`) |
| linear keys | values quantized over a range, with a frame step in each key (`T_LINEARKEY`, `_16`, `_8`) |
| rotations | quaternions in 48 or 40 bits (`T_QUATKEY_48`, `T_QUATKEY_40`), a rotation about one axis in 32 bits (`T_QAXIS_X_32`, `_Y_32`, `_Z_32`), polar forms (`T_POLAR3KEY`, `T_POLAR3KEY_32`, `T_POLAR3`), the *smallest three* form (`T_SMALLEST3`), which drops the largest of the four components and rebuilds it from the unit length |
| curves | Hermite keys (`T_HERMITE3`) |

Besides joints, a motion can drive float curves (`CURVE_PARAM`, in float, constant and 8- or 16-bit key forms), such as a material's or a model's parameters, and key frame tracks (`KEYFRAME_INFO`) that the game reads as values over time.

## Playing a motion

A model plays from up to 16 motion lists at once (`uModel::mpMotionList[16]`, set by `setMotionList(list, bank)`), so a character's body can draw on its job's motions, its weapon's and the shared ones together. A motion number names both: in IDA's decompilation of `uModel::setMotionEx`, bits 8 to 11 of the number choose the list and the low 8 bits the motion in it.

A model has eight motion layers (`uModel::mMotion[8]`, of which `mBlendNum` are in use), each a `uModel::Motion` with its motion number, its frame, start frame and last frame, its loop frame, its speed and its blend weight. `setMotion(motion, hokan, frame, speed, attr)` asks layer 0 for a motion; *hokan* (補間) is Japanese for interpolation, the number of frames over which the new motion takes over from the old. `setMotionEx(layer, …)` (IDA) sets the layer's interpolation frames and count, starts it at the given frame (or carries on from the last motion's frame when the attribute asks), clamps the frame to the motion's length, marks a motion without a loop frame to stop at its end, and reads the motion's sequence flags at the start frame.

**Blending into the next motion.** When a layer changes its motion with interpolation frames, the model keeps a copy of the pose it had (`mpInterpolationJoint`) and lets the new motion take over gradually: an interpolation rate falls from 1 to 0 over the frames (`mInterRate`, `mInterCount`, shaped by an ease curve, `mInterCurve`, *[inferred](../../../reference/glossary.md#inferred) from its name*). In IDA's decompilation of `uModel::interpolateMotion`, for each joint the rotation is the normalized sum of the new rotation times (1 − rate) and the held rotation times the rate, with the held one negated when the two point apart, so the blend turns the short way round; positions and scales are blended linearly by the same rate. This is a normalized linear interpolation, the cheap stand-in for a spherical one that is close enough over a short blend. A motion parameter file ([rMotionParam](../../../reference/resource-classes/animation-and-motion/rMotionParam.md)) gives the interpolation frames per motion number, so a body's transitions are tuned in data.

**Several layers at once.** `uModel::updateMotionJointParam` combines the layers joint by joint, in their order. The first layer with a motion sets the pose. Each later one is blended over what is there, by its blend weight times the joint's own weight, so that an upper-body action can play over a walk. A layer marked additive (`A_ADD_BLEND`) adds its motion instead, and one marked as a base motion (`A_BASE_MOT`) replaces the joints it moves.

## Timing what happens in a motion

A motion carries four *sequence pages* (`SEQUENCE_INFO`), each a run-length list of pairs, a set of flags and the number of frames they last. In IDA's decompilation of `setMotionEx` the model adds up the lengths and collects the flags of the runs that the current frame range touches into one word per page (`Motion::mSequence[4]`), and `calcSequence(page, minframe, maxframe)` asks the same of a range. The game reads these words to know when, during a swing, the blade can hit, a footstep falls or a sound plays: the animation, not the code, times the action. A motion's sound effects come from the same idea in the motion sound file ([rSoundMotionSe](../../../reference/resource-classes/sound/rSoundMotionSe.md)).

## After the motion

The motion gives a pose; other units then bend it before it is drawn ([Character animation](../../resources/character-animation.md#bending-the-body-to-the-world)):

- **Constraints**, 26 units (`uCns…`): inverse kinematics for a limb (`uCnsIK`, from [rCnsIK](../../../reference/resource-classes/animation-and-motion/rCnsIK.md)) and for the whole body (`uFullbodyIKHuman2`, `uFullbodyIKHumanDDO`, from [rFullbodyIKHuman2](../../../reference/resource-classes/animation-and-motion/rFullbodyIKHuman2.md)), a look-at, a head control, a leg control that fits the feet to the ground, a shake on a hit, a joint offset, a bone scale, and the game's own (`uCnsDDOIK`, `uCnsHeadCtrl`, `uCnsLegCtrl`, `uCnsWeapon`).
- **Joint order.** The joints are updated parent before child; `sBakingJointOrder` keeps that order for the frame, at `220_MOVE_BJORDER`.
- **Faces.** Facial animation plays on its own unit (`uFacial`, from `rFacialAnimation`).

### Secondary motion

Some parts of a body or the world move by simulation rather than by animation. A chain (`cpChain`, `uChain`, and the small chain constraint [rCnsTinyChain](../../../reference/resource-classes/animation-and-motion/rCnsTinyChain.md)) swings hair, cloth tails and ropes as nodes with mass under gravity, damping, springs and wind. A swing model (`uSwingModel`, from [rSwingModel](../../../reference/resource-classes/model-and-mesh/rSwingModel.md), `.swm`, 206 files; on the files the magic `SWM\0` and the version 3805) sways an object's vertices, such as grass and leaves, in the wind (`cSwing`). Soft bodies (`uSoftBody`, `uSimSoftBody`) deform. The physics side of these is on [Physics and collision](physics-and-collision.md).

## What is still unknown

The code and the files read for this page leave these points open:

- How the second way to combine the layers differs from the one above: `updateMotionJointParamEx` is a stub.
- How each packed key format is decoded, beyond its record layout. How the keys are walked is now read (IDA, PS4, `nMotion::calcMotionKey`, called by the model's joint and null steps and the motion camera): a table holds one `MotionKeyFunction` per format, with the key's record size, a function that reads a key's length in frames and one that reads its value; the walk steps through the keys, adding their lengths, until it reaches the current frame, and asks the format for the value at the fraction of the key that has passed. Its counterpart for curves, `nMotion::calcCurveKey`, and the per-format value functions are not read here.
- Which game flags each sequence page carries for each kind of body.
