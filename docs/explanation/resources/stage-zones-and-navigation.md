# Zones and navigation

How a [stage](../../reference/glossary.md#stage) divides its space: the shapes that switch light, sound and effects by place, the trigger shapes that bring enemies in, the mesh the AI walks on and the meshes everyone collides with. For readers who know [How a stage is put together](stage-structure.md); the fields are on the class pages linked below.

!!! note "Evidence"
    The classes, members and enumerators are [DWARF](../../reference/glossary.md#dwarf)'s, and the load order is the game's load code (`AreaHitShape::load`, `cGroupParam::load`, `rZone::load`, `rNavigationMesh::loadNavigation`, `rCollision::loadCore`). Counts are over the [PC client](../../reference/glossary.md#pc-client)'s files. What a shape is *for* in a given file rests on the file's name and the classes that read it, and the class pages mark such meanings *[inferred](../../reference/glossary.md#inferred)*.

## One family of shapes

The game has one vocabulary of shapes, the `nZone` shapes, and reuses it wherever a place must be tested. Every shape derives from [nZone::ShapeInfoBase](../../reference/data-classes/stage-and-map/nZone.ShapeInfoBase.md), which adds a decay, a distance over which the shape's effect fades out past its edge, and its `SHAPE_TYPE` says which kind it is:

| Kind | Class | What it is |
| --- | --- | --- |
| Area | [nZone::ShapeInfoArea](../../reference/data-classes/stage-and-map/nZone.ShapeInfoArea.md) | a prism over four ground points, between a bottom and a height; the points may form a concave quad |
| Box | [nZone::ShapeInfoAABB](../../reference/data-classes/stage-and-map/nZone.ShapeInfoAABB.md) | an axis-aligned box, with an optional fade per axis |
| Oriented box | [nZone::ShapeInfoOBB](../../reference/data-classes/stage-and-map/nZone.ShapeInfoOBB.md) | a rotated box, with an optional fade per axis |
| Sphere | [nZone::ShapeInfoSphere](../../reference/data-classes/stage-and-map/nZone.ShapeInfoSphere.md) | a centre and a radius |
| Cylinder | [nZone::ShapeInfoCylinder](../../reference/data-classes/stage-and-map/nZone.ShapeInfoCylinder.md) | two end points and a radius |
| Cone | [nZone::ShapeInfoCone](../../reference/data-classes/stage-and-map/nZone.ShapeInfoCone.md) | a base position, a height and two radii |

The enum also names capsules, points, lines, panels and a global shape that covers everything; no class of those is reached from these resources.

## Zones switch the world by place

A [zone file](../../reference/resource-classes/stage-and-map/rZone.md) is a set of such shapes laid out in space, and with 3,141 files it is the most common class of its category. Each **layout element** is one shape with a priority, which decides where two overlap, and an id into the file's **contents pool**, which holds what the element carries: a sound, a light and fog setting, an effect. **Group managers** let a set of elements be switched on and off together, and when the file asks for it a grid indexes the elements so the game finds the ones under a point without testing them all. The category name at the head of the file says what the contents are for.

A stage names many zones, each for one job, and the file names make the jobs plain: a stage's sounds use `occ_`, `seg_` and `tri_` zones (occlusion, segments, triggers) under `sound\se\st\`; `rm113_indoor00` marks where the scenery counts as indoors; `rm105_wet00` where characters get wet; `rm011_light00`, `rm011_om00` and `rm011_scr00` switch lights, objects and scenery. At run time a `cZoneLayout` places a zone in the world, with an offset and a rotation when it comes with an object or a stage part, and listeners for each job ask it which elements a point is in.

## Trigger shapes bring units in

A layout says where enemies stand; the [group parameter list](../../reference/resource-classes/stage-and-map/rLayoutGroupParamList.md) says when they appear, and its tests are shapes too. An [AreaHitShape](../../reference/data-classes/stage-and-map/AreaHitShape.md) wraps one `nZone` shape with a name and two optional tests, an angle the target must face within and a direction it must move toward. A [cGroupParam](../../reference/data-classes/stage-and-map/cGroupParam.md) carries three lists of them:

- **area hits**: entering one sets the group's units, when its set condition asks for it;
- **life areas**: the areas the group's units may live in;
- **kill areas**: the shapes of a kill area of type `KILL_AREA_SHAPE`.

Because a stage may hold hundreds of groups ([Lestania](../../reference/glossary.md#lestania)'s enemy file has 488), the file starts with the total number of each shape kind, and the load allocates one buffer for all groups and shapes at once; every shape then takes the next free slot of its kind. The map screen reuses the same class: a [map setting](../../reference/resource-classes/stage-and-map/rGUIMapSetting.md) picks the floor to show by an oriented-box `AreaHitShape` per floor, named `floor 0` to `floor 6`.

## The navigation mesh is where the AI walks

The [navigation mesh](../../reference/resource-classes/stage-and-map/rNavigationMesh.md) is a graph of the walkable ground. Its nodes are convex polygons over a shared list of vertices, each vertex optionally marked as near a wall with its distance to it. A node carries attributes (the kinds of ground) and links to its neighbours; a link names the shared edge and gives a cost for the path search, plus the width and height of the passage, so a large enemy can avoid a gap a small one fits through *(inferred: the names `mLinkCost`, `mSize`, `mHeight`)*. A quad tree over the nodes' boxes finds the node under a point. Objects can change the mesh where they stand: the layout's [cSetInfoOmNav](../../reference/data-classes/stage-and-map/cSetInfoOmNav.md) and [cSetInfoOmWall](../../reference/data-classes/stage-and-map/cSetInfoOmWall.md) do.

## Collision meshes are what everyone stands on

The [collision mesh](../../reference/resource-classes/collision-and-physics/rCollision.md) is a different mesh with a different purpose: triangles for the physics, not polygons for paths. Triangles are grouped into parts, and each part, and the set of parts, has a space division, a bounding-volume hierarchy or a grid, so a test reaches only the triangles near it. Pairs of triangles that share an edge are stored as leaves, each edge carries an adjacency code (flat, a ridge or a valley) that keeps characters from catching on the seams *(inferred: the codes' names)*, and each triangle has a material and an attribute word. A stage names its scenery meshes (the `_h` files) and its effect meshes (`_e`) separately; objects have their own.

## Occluders decide what is not drawn

Last, the renderer divides the stage too. An [extended occluder](../../reference/resource-classes/stage-and-map/rOccluderEx.md) names areas, each entered through its zone shapes and each with its own set of [occluder quads](../../reference/resource-classes/stage-and-map/rOccluder.md), surfaces that hide what lies behind them, so the game can skip drawing it.
