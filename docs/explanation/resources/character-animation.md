# Character animation

How a character, a [pawn](../../reference/glossary.md#pawn) or an enemy moves: the motion files that hold its animations, and the smaller files around them that bend its limbs to the ground, turn its head, swing its hair and make it shudder when hit. For readers who know the [models, materials and textures](models-and-materials.md), where a model's skeleton is described.

!!! note "Evidence"
    The classes and members are [DWARF](../../reference/glossary.md#dwarf)'s, and the layout of each file comes from its load (`rMotionList::load`, `rMotionParam::loadData`, `rJointEx2::loadData`, `rHeadCtrl::loadCore`, `rIKCtrl::loadCore`, `rLegCtrl::loadCore`, `rShakeCtrl::loadCore`, `rCnsTinyChain::load`, the [XFS](../../reference/glossary.md#xfs) loads of `rCnsIK` and `rFullbodyIKHuman2`). The counts are the [PC client](../../reference/glossary.md#pc-client)'s files, decoded the way the loads read them. What a setting does rests mostly on its name, and the class pages mark each such meaning *[inferred](../../reference/glossary.md#inferred)*.

## The motions

A body's animations live in a motion list, an [rMotionList](../../reference/resource-classes/animation-and-motion/rMotionList.md) (1,818 files). The list numbers its motions, so that the game can ask for motion 12 of a body, and an empty number keeps its place. Each motion has a length and a loop frame, the pose its root starts from, and curves: one per animated channel of one joint, a position, a rotation or a scale, each stored in one of several packed key formats that the motion's reader decodes. Beside the curves a motion carries *sequence pages*, flags over ranges of frames that the game reads to time what happens during the motion, and key frame tracks. Motions often share their curves, pages or key frames with another motion, and the file then stores them once. The same curve records drive the cameras of cut scenes ([rCameraList](../../reference/resource-classes/event-and-camera/rCameraList.md)).

Next to a motion list a body usually has a motion parameter file, an [rMotionParam](../../reference/resource-classes/animation-and-motion/rMotionParam.md) (1,183 files, 256 records each), which gives per motion number the frames of the blend into it, whether it continues from the motion before, and which inverse kinematics stays on while it plays. Over all the files nearly every record keeps the defaults, so a file mostly marks the few motions that differ.

## Joints the motions do not move

Some joints follow others rather than the animation. A joint rule file, [rJointEx2](../../reference/resource-classes/animation-and-motion/rJointEx2.md), lists such helper joints: each follows a reference joint on some of its axes at a rate, 0.5 in nearly every record, with a share of the twist, the way a forearm's twist joint turns half as far as the wrist *(inferred from the fields and the values)*. A chain constraint, [rCnsTinyChain](../../reference/resource-classes/animation-and-motion/rCnsTinyChain.md), simulates joints that swing, such as hair or a cloth tail: groups of nodes with their mass, radius and angle limit, under gravity, damping, springs and wind.

## Bending the body to the world

Inverse kinematics (IK) bends a limb so that its end reaches a point, a foot onto a step or a hand onto a ledge. An IK control file, [rIKCtrl](../../reference/resource-classes/animation-and-motion/rIKCtrl.md) (260 files), is the body's index of it: one limb constraint, an [rCnsIK](../../reference/resource-classes/animation-and-motion/rCnsIK.md), for each arm and leg, and one [rFullbodyIKHuman2](../../reference/resource-classes/animation-and-motion/rFullbodyIKHuman2.md) that lets the spine, the collarbones and the hips give way so that the limbs can reach. A limb constraint lists the chain's joints with their bend limits and says how the end is fitted to the ground. On top of it, a leg control file, [rLegCtrl](../../reference/resource-classes/animation-and-motion/rLegCtrl.md) (246 files), sets how far a leg may rise or sink on uneven ground and how fast the feet, or an animal's front feet, adjust.

Two further control files act on the finished pose. A head control file, [rHeadCtrl](../../reference/resource-classes/animation-and-motion/rHeadCtrl.md) (266 files), turns the head to look at a target and shares the turn out over the neck and head joints, two to four of them in most files. A shake control file, [rShakeCtrl](../../reference/resource-classes/animation-and-motion/rShakeCtrl.md) (405 files, most of them a body's `_damage` shake), makes a hit body shudder, joint by joint, each passing part of its shake on to the next.

```mermaid
flowchart TD
  ML[rMotionList] --> POSE[the animated pose]
  MP[rMotionParam] -->|blend, IK bits per motion| POSE
  POSE --> JX[rJointEx2: helper joints]
  POSE --> CH[rCnsTinyChain: swinging joints]
  POSE --> IK[rIKCtrl]
  IK --> CIK[rCnsIK per limb]
  IK --> FB[rFullbodyIKHuman2]
  POSE --> LEG[rLegCtrl: feet on the ground]
  POSE --> HEAD[rHeadCtrl: look at]
  POSE --> SH[rShakeCtrl: hit shake]
```

The diagram answers which files act on the pose a motion produces; an arrow points from what supplies a pose or a setting to what uses it. The order in which the game applies them is not examined here.

## NPCs and the player's room

NPCs play motions from motion sets rather than from scripts alone. The world's [rNPCMotionSet](../../reference/resource-classes/animation-and-motion/rNPCMotionSet.md) holds sets of steps in 8 kinds, each set with the motion played when the player talks to the NPC, a head control and a turn kind, and each step a motion with waits, a chance and the step that follows. The player's room has its own files of the same block layout for its NPCs' routines and emotes ([rNPCMotMyRoom](../../reference/resource-classes/animation-and-motion/rNPCMotMyRoom.md), [rNPCEmoMyRoom](../../reference/resource-classes/animation-and-motion/rNPCEmoMyRoom.md), [rEmoteGroup](../../reference/resource-classes/animation-and-motion/rEmoteGroup.md)); [My room data](my-room-data.md) describes the room.

## Where this connects

- [Animation and motion classes](../../reference/resource-classes/animation-and-motion/index.md): each file's fields and data model.
- [Models, materials and textures](models-and-materials.md): the skeleton the motions move.
- [NPCs](../features/npcs.md): the NPCs that play the motion sets.
- [Input, camera, physics, animation](../architecture/input-camera-physics-animation/index.md): the engine's animation system in the client's architecture.
