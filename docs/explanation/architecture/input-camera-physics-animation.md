# About input, the camera, physics and animation

Four smaller subsystems, each a system with its units and resources: input devices, cameras, physics and collision, and motion with its constraints. For readers who know [units](game-logic.md#units-and-move-lines) and the [frame order](main-loop.md#the-order-of-a-frame). The evidence for each is thinner than for the larger subsystems, so they share a page.

!!! warning "Partial"
    The classes are [DWARF](../../reference/glossary.md#dwarf) declarations; the bodies are partly reconstructed. Of the methods with code it holds: input 140 of 231 have a [rendered body](../../reference/glossary.md#rendered-body), real code in place of an empty one, cameras 340 of 498, physics and collision 1,026 of 1,820, animation 686 of 932. The descriptions rest on names and structure.

## Input

| Classes | Role |
| --- | --- |
| `sPad`, `sPadExt` | game pads |
| `sMouse`, `sMouseExt`, `sKeyboard`, `sKeyboardExt` | mouse and keyboard |
| `sInputManager`, `sKeyboardInterface`, `sHID` | the game's mapping of devices to actions *([inferred](../../reference/glossary.md#inferred) from the names)* and other devices |
| `sVibration`, `sVibrationExt`, `rVibration` | pad vibration, from vibration resources |
| `sInputText`, `sIME` | text entry ([GUI](gui.md)) |

The framework classes are in `XFramework/`, the `Ext` ones and the managers in `DD_ONLINE/prog/`. The frame reads input early, at `MOVE_PROFILE_030_MOVE_INPUTDEVICES`, after the network and before the area and the game.

## The camera

A camera is a unit: `uCamera : cUnit`, with `uFreeCamera`, `uMotionCamera` and `uOrthoCamera` in the framework and `uCameraBase : uCamera` and `uCameraGame : uCameraBase` in the game. `sCamera` and `sCameraExt` hold the active cameras; the game's camera control is a state machine (`nFsm::cCameraCtrl`, a friend of `sMain`). Camera data comes from `rCameraList`, `rCameraParamList` and `rCameraQuakeList` (shakes, by the name). The frame moves the camera at `370_MOVE_CAMERA`, after effects and before physics.

## Physics and collision

| Part | Classes | Units |
| --- | --- | --- |
| Rigid-body physics | the `nPhysics` namespace: `System`, `RigidBody`, `Shape`, `Shapes`, `Island`, `ConstraintSolver`, the constraints `BallJoint`, `ConeTwist`, `Hinge`, `Muscle`, `Motor`, a `Thread`; the game's `sPhysicsExt : nPhysics::System`; `uPhysics`, `uRigidBody`, `uRagdoll`, `rRigidBody`, `rRagdoll` | 39 `nPhysics*` units in `XFramework/` |
| World collision | `sCollision` with its query functions (`sCollisionFuncFindIntersection`, `sCollisionFuncCastConvex`, `sCollisionFuncRepairSinkIn` and more), `rCollision` (`.sbc` files), `rCollisionHeightField`, `cBVHCollision`, `cDynamicBVHCollision`, `cGridCollision`, `uScrollCollision`, `nCollision` | 29 `sCollision*` units |
| Geometry | `MtCollision*` and `MtGeom*` (AABB, OBB, capsule, sphere, ray, triangle) | `MT/` |
| Game collision | `sCollisionExt`, `sObjCollision`, `sObjCondition`, `sAreaHit`, `cAreaHit` | `DD_ONLINE/prog/` |

The frame runs physics in a pair: `380_MOVE_PHYSICS` starts it and `590_END_PHYSICS` collects it, with the physics thread working between *(inferred from the pairing)*. Collision moves at `270_MOVE_COLLISION` and is synchronized at `510_SYNC_COLLISION`; the game's object collision moves at `160_MOVE_OBJCOLLISION` and its area hits at `390_MOVE_AREAHIT`.

## Animation

| Part | Classes |
| --- | --- |
| Motion | the `nMotion` namespace, `rMotionList` (motion sets), `uModelMotion`, `uJointAnimator`, the game's `rDDOModelMontage` |
| Constraints and IK | 26 constraint units: `rCnsIK`, `rCnsLookAt`, `rCnsParent`, `rCnsTinyChain`, `rCnsRotateLimit` and their `uCns*` units; `rFullbodyIKHuman2`, `uFullbodyIKHuman2`; the game's `uCnsDDOIK`, `uCnsHeadCtrl` |
| Secondary motion | `cpChain`, `uChain`, `cSwing`, `rSwingModel`, `uSwingModel`, `uSoftBody`, `uSimSoftBody` |
| Faces | `rFacialAnimation`, `uFacial` |
| Joint order | `sBakingJointOrder`, at `220_MOVE_BJORDER` |

A model unit plays motions from its motion list and applies constraints after them *(inferred from the class split: the motion and constraint units are separate units on the move lines)*. `rMotionList`, `rDDOModelMontage` and the IK resources `rCnsIK` and `rFullbodyIKHuman2` are among the files whose PC layout differs ([PS4 and PC layouts](../resources/ps4-and-pc.md)).
