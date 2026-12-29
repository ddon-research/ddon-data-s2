# Physics and collision

How the client keeps bodies in the world: the static collision meshes of stages and objects and the questions the game asks of them, how a walking character is kept on the ground and out of the walls, the hit shapes that decide what an attack touches, and the rigid-body solver that lets loose objects fall, roll and break. It belongs to the [input, camera, physics and animation](index.md) section; the meshes' place in a stage is told on [Zones and navigation](../../resources/stage-zones-and-navigation.md#collision-meshes-are-what-everyone-stands-on).

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Without a body ([stubs](../../../reference/glossary.md#stub)): `nPhysics::System::setup`, `step`, `solve_constraint` and `solve_constraint_function`, `sCollision::adjustPosition` for a sphere, `adjustPositionCore` and `adjustPositionCoreMain`. The algorithms below are told from their records and names, and marked where that is all there is.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## Two systems

The world's solidity is two systems that answer different questions:

- **Collision** (`sCollision`, 29 compile units, with the game's `sCollisionExt`): where is the ground under this foot, may this body move there, what does this ray hit. It works on static triangle meshes and moves characters by answering queries; nothing in it has mass.
- **Physics** (`nPhysics::System`, 39 compile units, the game's `sPhysicsExt : nPhysics::System`): bodies with mass, velocity and inertia that collide, rest and wake. It serves breakable objects, ragdolls and loose props.

Beside them, the game's own hit system (`sObjCollision`, `sAreaHit`) decides what an attack touches, and the secondary-motion classes (chains, swings, soft bodies) move hair, cloth and plants ([Animation](animation.md#secondary-motion)).

## The collision meshes

A collision mesh is an [rCollision](../../../reference/resource-classes/collision-and-physics/rCollision.md) (`.sbc`, 3,350 files, the most of any class; on the files the id `SBC` with 0xff and a version of 2,011,120,600 plus a sub-version). It is triangles over shared vertices in parts, each part with a bounding box and its own space division, a bounding-volume hierarchy or a grid (`cBVHCollision`, `cGridCollision`), and a division over the parts, so that a query only reaches the triangles near it. Each triangle carries a material and an attribute word, and pairs of triangles that share an edge form leaves whose edges are marked flat, ridge or valley. A height field (`rCollisionHeightField`, `cSbcHeightField`) serves open ground more cheaply than triangles.

Inside the system a loaded mesh is an `Sbc`, registered and moved through reservations that take effect at a safe point of the frame (`cSbcRegistReserveInfo`, `cSbcMoveReserveInfo`, `cSbcMoveMatrix`), so a moving platform or a door can move its mesh between frames without a query seeing it half-moved *(inferred from the names)*. A *dynamic* SBC is such a moving mesh (`SbcInfo::isHitDynamicSbc`), and a skinned one follows a model's joints (`cSbcSkinMesh`).

## Asking the world

The game asks the collision system a small set of questions, each a query function with its own information record:

| Query | What it answers |
| --- | --- |
| `isIntersect` | whether a line segment or a shape touches anything |
| `findIntersection` | the nearest point and triangle a ray or shape meets |
| `castConvex` | how far a convex shape (a sphere, a capsule) can be swept before it touches, and what it touches |
| `adjustPosition` | where to push a body so that it no longer overlaps the meshes |
| `getAreaPolygons` | the triangles within a volume |
| `repairSinkIn` | how to lift a body that has sunk into the ground |

A query is filtered. Its `sCollision::Param` names the targets to test (`HIT_TARGET`: moving meshes, stopped ones, the stage's static scenery, objects) and a mask of 22 filter bits plus special bits for slopes and cancelling (`FILTER`), so an arrow, a character and the camera each see only the surfaces meant for them. The answer for a triangle (`TriangleInfo`, `SbcInfo`) gives its attributes, both the engine's basic ones and the game's user ones (`getBasicCollisionAttribute`, `getBasicCollisionUserAttribute`). The game reads the ground attribute to choose footstep sounds (`sSoundExt::getSoundAttSeIndex(TriangleInfo*)`, [Sound](../../resources/sound.md#what-decides-what-plays)) and the camera sweeps a shape toward its ideal place to stay out of walls ([The camera](camera.md#following-blending-and-staying-out-of-walls)).

## Keeping a character on the ground

A walking character is not a rigid body: it is moved by the game and corrected by collision. A contact is classified by the surface's slope as ground, slope, wall or ceiling (`CONTACT_TYPE`), and the game can force a class (`CONTACT_MODE`: automatic, forced ground, slope or wall, a slope treated as a wall), so that a steep slope stops a character as a wall would. A character's mode adds flags for a character, a jumping character, keeping the fall speed while the position is adjusted, and damping vibration (`MODE_CHARA`, `MODE_CHARA_JUMP`, `MODE_ADJPOS_FALL_SPD_KEEP`, `MODE_ANTI_VIBRATE`) *(the last is inferred from the name: a body that would jitter between two contacts is held still)*. The position adjustment works in steps that may continue, end, or end by undoing the move, wholly or only in height (`UPDATE_SPD_ADJPOS_RET_ID`), which is how a character slides along a wall instead of stopping dead *(inferred from the names)*.

## What an attack touches

Hits are the game's own. An object's hit collision ([rObjCollision](../../../reference/resource-classes/collision-and-physics/rObjCollision.md), `.col`, 1,383 files; on the files the magic `COL\0` and the version 110) is three tables in one file: the collision index, the collision nodes, which are shapes attached to joints, and the attack parameters. `sObjCollision` tests the active nodes, an attack's, against the passive ones, a body's, by node attribute and group (`COLLIDER_NODE_ATTR`, `COLLIDER_NODE_GROUP`), and the combat code turns a hit into damage ([Combat](../../features/combat.md)). Area hits (`sAreaHit`, `cAreaHit`) are volumes that react when a body enters them. How hard bodies push each other apart is a table of rates ([rPushRate](../../../reference/resource-classes/collision-and-physics/rPushRate.md): fixed against moving, moving against moving, stopped against moving).

## Rigid bodies

`nPhysics` is a rigid-body engine of the classic kind. Its records show the pipeline *(the stages are inferred from the records' names and members; the step itself is a stub)*:

1. **Bodies.** Each body has a position, a rotation and linear and angular velocities (`RIGID_BODY_DATA`), a mass and an inertia tensor (`RigidBody::mMass`, `mInertiaTensor`), its shapes, and a material of static friction, kinetic friction and restitution (`MATERIAL`). The system keeps the previous, the next and an interpolated copy of the bodies' data (`mPreservedRigidBodyData`, `mInterpolationRigidBodyData`), so that drawing can show a body between two physics steps.
2. **Broad phase.** Bodies' bounding boxes are quantized and sorted (`QUANTIZATION_AABB`, `SORTED_PAIR`, `MERGE_SORT_INFO`) to find the pairs that might touch: a sort-and-sweep.
3. **Contacts.** A touching pair keeps up to four contact points with their penetration depths, relative positions and combined friction (`CONTACT_PAIR`: `PenetrationDepth[4]`, `Contact[4]`), the manifold a box resting on the ground needs.
4. **Solving.** A constraint solver (`ConstraintSolver`) works on velocity changes (`DELTA_VELOCITY`: linear and angular) for the contacts and the joints (`CONSTRAINT`, with ball, cone-twist, hinge, muscle and motor joints), with a contact tolerance, an amplification of the inverse weights and an elastic friction curve (`SOLVER_CONFIG`).
5. **Islands and sleep.** Bodies that touch form islands, up to 256 (`mIsland[256]`), and an island that stays still for long enough sleeps (`ISLAND`: `mStationaryCount`, `mAggressiveSleepCount`) until something wakes it; listeners hear when bodies collide, touch, separate, sleep and wake (`Event::COLLIDE_FUNCTION`, `CONTACT_FUNCTION`, `SEPARATE_FUNCTION`, `STATUS_FUNCTION`).

A *phantom* is a shape that detects bodies without pushing them (`Phantom`), and the system has a ground layer of bodies that never move (`mGroundLayerRigidBodyID`). The frame opens the step at its start (`nPhysics::System::setup` and `begin`, which swap the two contact arrays), moves it after the camera (`sPhysicsExt::move`, phase `380_MOVE_PHYSICS`), and closes it at its end (`System::end`, `590_END_PHYSICS`) ([The order of a frame](../main-loop/frame.md#the-steps)). When the physics runs on its own thread (`mRunningThread`), `begin` wakes that thread, which runs one simulation step over the frame's time in seconds (the frame's time divided by the frame rate), and `end` waits for it and swaps the current and the next lists of linked bodies (IDA, `nPhysics::System::MainThreadFunction`, `begin`, `end`) ([Threads and jobs](../main-loop/threads-and-jobs.md)).

The game uses it for breakable objects, whose pieces are described per object in [rRigidBody](../../../reference/resource-classes/collision-and-physics/rRigidBody.md) (`.rbd`, 83 files, the `_br` broken pieces; on the files the magic `RBD\0`), for ragdolls (`uRagdoll`, `rRagdoll`), and for the props a character can knock over (`uRigidBody`, `uPhysics`). Bodies can make sound as they hit and roll (`rSoundPhysicsList`, `cSoundPhysicsRigidBody`).

## What is still unknown

- How each pair's impulse is computed inside the solver's steps. What is known of the solver (IDA, `nPhysics::System::solve_constraint_function`): `ConstraintSolver` has no members in DWARF but has functions, a pair that initializes and one that solves for each kind of contact (plain or elastic) and each kind of joint (linear or angular), each for a moving body against a moving or a fixed one. The solve runs `mMaxLoop` rounds, set to 7 when the system is made, over the frame's pairs and joints, which are ordered into phases and blocks so that up to three tasks (`mNumUseTask = 3`) share each phase and meet at a barrier after it. The physics steps 60 times a second (`mStepPerSecond`).
- How `adjustPosition` resolves a body caught between several surfaces.
- The meaning of the 22 filter bits in the game's terms: which surfaces each kind of body sees.

In IDA, both overloads of `sCollision::adjustPosition` (for a sphere and for a capsule) lead to a family of twelve functions (`adjustPositionCore`, `adjustPositionCoreMain`, the cached and the convex-checked forms), which this page does not cover. The filter bits carry numbers only in DWARF (`FILTER_00`, `FILTER_01` and on, `FILTER_EXTRA_0` to `FILTER_EXTRA_7`), so their meaning has to come from the callers that set them, which are not covered here either.
