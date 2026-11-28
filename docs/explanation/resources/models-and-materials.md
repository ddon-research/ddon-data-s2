# Models, materials and textures

How a thing on screen is put together from files: a model with its parts and skeleton, the materials it names, the textures they sample, and the extra files that let it swing, deform or be assembled from pieces. For readers who know the [resource lifecycle](lifecycle.md).

!!! note "Evidence"
    The classes and members are [DWARF](../../reference/glossary.md#dwarf)'s and the order of the reads is the loads' (`rModel::load` and `initMaterial`, `rMaterial::load` and `loadEnd`, `rTexture::load`). The file counts are the [PC client](../../reference/glossary.md#pc-client)'s, build 02030004. What a setting does, where no code is examined, rests on its name and is marked *[inferred](../../reference/glossary.md#inferred)* on the pages.

## Three files make a drawn model

An [rModel](../../reference/resource-classes/model-and-mesh/rModel.md) holds geometry and nothing about its surface. Its mesh is a list of primitives, each a draw call over a range of the vertex and index buffers, and each primitive names two things by number: the part it belongs to (`parts_no`) and the material it draws with (`material_no`). The material numbers index the model's own list of material names, and when the model has loaded, `initMaterial` creates the [rMaterial](../../reference/resource-classes/texture-and-material/rMaterial.md) of the same path and finds each name in it.

The material file is a table of textures and a table of materials. A texture entry either names a texture by its path, which the load creates at once as an [rTexture](../../reference/resource-classes/texture-and-material/rTexture.md), or carries a curve from which the load computes a small lookup texture. A material entry is a shader with its blend, depth and rasterizer states, its switches (fog, alpha test, the draw pass and layer) and the textures it samples. So the three files nest: the model names materials, the materials name textures, and a piece of equipment ships all three in one archive ([Equipment parts](equipment-parts.md)).

The texture is the last link and the most numerous file, 81,927 of them. Its 16-byte header packs the kind (2D, cube, volume), the size, the format and the mip levels into bit fields; a cube map adds the spherical-harmonics coefficients of its lighting. The load can skip up to five of the largest mip levels for the scene's texture detail, so a texture the game keeps may be smaller than the one on disk.

## Parts and skeletons

The part number of a primitive is what lets the game show a body without the meshes a piece of equipment covers: the model unit draws a part only while its bit is set *(inferred)* ([Equipment parts](equipment-parts.md)). The skeleton is the model's joints, each with its parent, its mirrored joint, its local and inverse bind matrices, and the bounding volumes that follow it.

## Files beside the model

Three kinds of file add behaviour a plain model lacks:

| File | Class | What it adds |
| --- | --- | --- |
| `.dmt` | [rDDOModelMontage](../../reference/resource-classes/model-and-mesh/rDDOModelMontage.md) | assembles a character's piece from parts and colour sets, and says what it hides on the wearer (2,038 files) |
| `.dme` | [rDDOModelMontageEm](../../reference/resource-classes/model-and-mesh/rDDOModelMontageEm.md) | the same for enemies, parts and colours only (336) |
| `.dwm` | [rDeformWeightMap](../../reference/resource-classes/model-and-mesh/rDeformWeightMap.md) | a soft-body simulation of cloth and hair on the GPU: wind, collision and solver settings, and per level of detail the particles (759) |
| `.swm` | [rSwingModel](../../reference/resource-classes/model-and-mesh/rSwingModel.md) | vertices that sway in the wind, as grass and leaves do, with billboard flags (206) |

## Where this connects

- [rModel](../../reference/resource-classes/model-and-mesh/rModel.md), [rMaterial](../../reference/resource-classes/texture-and-material/rMaterial.md) and [rTexture](../../reference/resource-classes/texture-and-material/rTexture.md): each file's fields.
- [Equipment parts](equipment-parts.md): how parts and montages dress a character.
- [Archives](archives.md): how the three files arrive together.
