# Models

How the client stores and draws a 3D model: a mesh cut into draw calls, a skeleton that bends it, levels of detail that thin it at a distance, and vertex formats that the shaders read through input layouts. This page follows a model from its `.mod` file to the draws its unit records. It belongs to the [Rendering](index.md) section; the file's fields are on the [rModel](../../../reference/resource-classes/model-and-mesh/rModel.md) class page, and [Models, materials and textures](../../resources/models-and-materials.md) shows the files a model comes with.

!!! warning "Partial"
    The records are [DWARF](../../../reference/glossary.md#dwarf)'s. `rModel::load` is a [recorded body](../../../reference/glossary.md#recorded-body); what a field does beyond its name is marked *[inferred](../../../reference/glossary.md#inferred)*. The vertex layouts' names are read from the [PC client](../../../reference/glossary.md#pc-client)'s [effect file](../../../reference/glossary.md#effect-file) ([Shaders](shaders.md#on-the-pc-clients-files)).

## The file

A `.mod` file (`MOD\0`, version 210) holds a whole model in one block. Its header gives the counts of joints, primitives, materials, polygons, vertices, indices and parts, the size of the vertex buffer, a bounding sphere and box, and a few model settings; offsets then lead to the joints, the primitives, the material names and the vertex and index buffers. `rModel::load` reads it in that order and keeps the buffers for the GPU. [rModel](../../../reference/resource-classes/model-and-mesh/rModel.md) lists every field, and 14,048 files of the PC client use it.

The bounding box does a second job: it sets the scale and offset with which the vertex positions are quantized, so that a position can be stored in fewer bits than a float. The effect file has a constant buffer for the decompression, `CBQuantCompress` *(inferred from its name)*.

## The mesh as draw calls

The mesh is a list of primitives, and each primitive is one draw call over a range of the vertex and index buffers. A primitive (`rModel::PRIMITIVE_INFO`) packs into a few words everything the draw needs:

- **What it draws**: the vertex count, the index range (`index_ofs`, `index_num`, `index_base`, with the lowest and highest index used), the vertex range (`vertex_ofs`, `vertex_base`), the stride of one vertex, and the topology, such as a triangle list or strip.
- **How its vertices are laid out**: `inputlayout`, a handle to an input layout of the effect file. The load maps it to the current shader table (`sShader2::remapObjectHandle`, in [IDA](../../../reference/glossary.md#ida)'s decompilation of `rModel::load`), so the file names its format the same way a shader does.
- **What it belongs to**: a part number (`parts_no`, 12 bits), the group that equipment shows or hides ([Equipment parts](../../resources/equipment-parts.md)), and a material number (`material_no`), which picks one of the model's material names ([Materials and textures](materials-and-textures.md#from-a-mesh-to-a-material)).
- **When it draws**: a level-of-detail mask (`lod`) and a display flag (`disp`).
- **How it is skinned**: the number of joint weights per vertex (`weight_num`, 5 bits), an envelope number, and the bounding volumes that follow its joints (`boundary_num`, `boundary`).
- **How it sorts**: a sort flag and an alpha priority (`alphapri`) for transparent primitives, a shape flag, a bridge flag, and a flag that flips the binormal for mirrored texture coordinates *(inferred from the names)*.

## Levels of detail

A model can carry three versions of itself in one mesh. The level-of-detail mask of a primitive is a set of bits from `rModel::LOD` (`LOD_HIGH` 1, `LOD_MID` 2, `LOD_LOW` 4), so a primitive can belong to one level or to several. The model's settings (`rModel::MODEL_INFO`) give the two distances where the levels change, `middist` and `lowdist`, and the unit picks the current level from the distance: `uBaseModel::getLODLevel` returns `LOD_LOW` past the low distance (`mLODLowDist`), `LOD_MID` past the middle one (`mLODMidDist`) and `LOD_HIGH` nearer, unless the unit is held at one level (`mLODType`). That it then draws the primitives whose mask holds that level is *[inferred](../../../reference/glossary.md#inferred) from the names*: the bodies of the methods that test the mask (`uBaseModel::drawModel`, `cullingModel`) were not read for this page. A swaying model reads the same distances (`uOmSwingModel::updateLodDistance` names `lowdist`). The same settings name the model's light group (`light_group`), which ties it to the lights of one group ([Lighting and shadows](lighting-and-shadows.md)).

## The skeleton

The skeleton is a list of joints. Each joint (`rModel::JOINT_INFO`) names its parent and its mirrored joint, and the model keeps, per joint, a local matrix (its rest pose relative to its parent) and an inverse bind matrix (the matrix that moves a vertex from the model's rest space into the joint's space), so that the shader can bend a vertex by the joint's current matrix times its inverse bind matrix. A joint table (`mJointTable`) maps the joint numbers the animations use to the model's joints *(inferred from its name)*.

At run time a `uModel` turns these into a pose. Each `uModel::Joint` holds its world matrix, an offset, a rotation, a scale and a translation, and an optional constraint (`uModel::Constraint`, with virtual functions to adjust a joint from others); the model's motions (`uModel::Motion`) blend key frames into the joints. The joint matrices reach the GPU through the effect file's `CBJointMatrix` constant buffers, and the vertex shader blends up to the vertex's weight count of them.

## Vertex formats

A vertex format is an input layout, and the effect file holds all of them by name: 118 in the PC client's file. An input layout (`nDraw::INPUTLAYOUT` in the file, `nDraw::InputLayout` at run time) is a list of elements, each a semantic name and index (such as a position, a normal or the second texture coordinate), a format, a count of components, a stream, an offset, and a flag for per-instance data (`nDraw::INPUT_ELEMENT`). The formats (`nDraw::INPUT_ELEMENT_FORMAT`) are 32- and 16-bit floats, signed and unsigned 16- and 8-bit integers, their normalized forms, two packed three-component formats (`SCMP3N`, `UCMP3N`, for normals and tangents in one 32-bit word), a linear 8-bit form (`U8NL`) and a normalized four-byte colour (`COLOR4N`).

The layouts' names show the families of vertices:

- **Skinned meshes** with one, two, four or eight weights per vertex, and with the components their names spell, such as `IASkinTB4wt`, `IASkinTBN4wt`, `IASkinTBC4wt` and `IASkinTBNLA4wt`, plus variants for bridging and for floating-point weights (`IASkinBridge4wt`, `IASkinTB4wtf`).
- **Rigid meshes**, the `IANonSkin…` family, such as `IANonSkinTBN`, `IANonSkinTBNL` and `IANonSkinB`.
- **Special geometry**: swaying vertices (`IASwing`, `IASwing2`), instancing (`IAInstancing`), lattice and tetrahedral deformation (`IALatticeDeform`, `IATetraDeform`), grass (`IAGrass` and its compressed forms), water, the sky and its stars, cloth (`IASoftBody…`), the GUI and the particles.

What the letters stand for is not written anywhere in DWARF: T, B, N, C, L and A read as tangent, binormal, normal, colour, light map and alpha *(inferred from the names)*.

On the PS4, `nDraw::InputLayout` keeps both the file's elements and the GPU's description of them (`mGPUElements`, typed `D3D11_INPUT_ELEMENT_DESC` even on this machine), and it can convert between formats as the GPU fetches a vertex: `FETCH_DECODER` lists conversions such as an unsigned normalized byte read as a signed one (`FD_U8N_TO_S8N`) or a packed normal unpacked (`FD_SCMP3N`) *(how the fetch uses them is not read here: `InputLayout`'s constructor is a [stub](../../../reference/glossary.md#stub), a body not recovered, and `addVertexElement` has a body that is not proven)*. `InputLayout::read` and `write` convert one element to and from floats, which the game's tools and its deformers can use *([inferred](../../../reference/glossary.md#inferred) from their parameters: both are stubs)*.

## From a model to its draws

A model unit records a model the way any unit records its draw ([Rendering](index.md#draw-commands)). For each primitive that its level of detail and its parts let through, it asks the primitive's material how many passes it needs, sets the material's states, binds the primitive's vertex and index buffers and input layout, and records a draw with the material's pass and a priority *([inferred](../../../reference/glossary.md#inferred) from the members and the material's virtual functions: `uModel::draw` only wraps the base's draw in a draw context, and the bodies of the base's `draw` and `drawModel` were not read for this page)*. The model is drawn again for each shadow map and each reflection that sees it, in the matching draw mode ([Rendering](index.md#the-modes-a-model-is-drawn-in)).

## What is still unknown

- How a model unit chooses its level of detail from `middist` and `lowdist`, and what a primitive's `shape`, `bridge` and `connect_id` change. The values themselves are read: of the PC client's 4,877 distinct models, 4,116 keep `middist` 1000 and `lowdist` 3000, and the rest set other pairs, most often 3000 and 6000 (the first pair, for example, in [`m_cm01_00_00.mod.json`](/client/02030004-v2/EM/EM010100/effect/mod/cm/m_cm01_00/m_cm01_00_00.mod.json)).
- What the letters of the layout names stand for, read from the elements of each layout in the effect file.
- How the fetch decoders are applied on the PS4.
