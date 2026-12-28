# Materials and textures

How a surface gets its look. A model's mesh names a material for each draw call; the material picks a shading technique, sets the switches and constants the technique reads, and names the textures it samples. This page explains what a material holds, how it prepares a draw, the shading models the material classes stand for, the game's own controller that changes materials during play, and the texture container. It belongs to the [Rendering](index.md) section; the files' fields are on the class pages of [rMaterial](../../../reference/resource-classes/texture-and-material/rMaterial.md) and [rTexture](../../../reference/resource-classes/texture-and-material/rTexture.md), and [Models, materials and textures](../../resources/models-and-materials.md) shows how the three files nest.

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: `nDraw::MaterialStd::setDeferredLightingState` and `beginDraw`. `rTexture::load` has a body that loads the game's files and is not proven.

## From a mesh to a material

A model's draw call, a primitive, carries a material number, and the number indexes the model's list of material names. When the model has loaded, `rModel::initMaterial` creates the `.mrl` file of the same path and finds each name in it: a material entry's `name` is the hash the model looks for ([Models](models.md)). So the material is a separate file that several models can share, and the game can swap it without touching the mesh.

The `.mrl` file is a table of textures and a table of materials. Its header (`rMaterial::HEADER`, version 34) also carries a `shader_version`, which must equal the [effect file](../../../reference/glossary.md#effect-file)'s, so a material always belongs to one set of shaders ([Shaders](shaders.md)). A texture entry either names a texture by its 64-character path and its class id, which the load creates at once, or carries a Hermite curve from which the load computes a lookup texture of 512 entries (`createLUT`), a small ramp the shader can sample, for example to shape a highlight *(the use is inferred)*. A material entry (`MATERIAL_INFO`) names the material's class by its [DTI](../../../reference/glossary.md#dti) id, its name hash, three state handles (blend, depth-stencil, rasterizer), a set of bit fields, a blend factor, its shader states and its animations. `rMaterial::loadEnd` builds one `nDraw::Material` of that class from each entry.

## What a material holds

An `nDraw::Material` is the run-time form of an entry. Its members say what a material can decide for its draws:

- **The technique** (`mTechnique`), an effect-file handle that names the shading model ([Shaders](shaders.md#the-shading-models)).
- **The fixed-function states**: the blend, rasterizer and depth-stencil states, the stencil reference, the alpha test with its comparison and reference, and the blend factor.
- **Where it draws**: the draw pass (`mDrawPass`, five bits, a pass of the frame), a layer (`mLayerID`), whether it is lit in the deferred pass (`mDeferredLighting`), whether it receives the deferred shadow (`mDeferredShadowEnable`), and whether fog applies (`mFogEnable`).
- **Shading switches**: tangents (`mTangent`, for normal maps), half-Lambert lighting (`mHalfLambert`, a softer falloff that wraps the light past the edge of the lit side), and whether the albedo's alpha is used (`mAlbedoAlpha`).
- **The shader states** (`mStates`, up to 511): each `STATE` is a kind, a group, an index and a value (`nDraw::SHADER_STATE`). These values are what the material gives to the shader request: a texture, a sampler, a constant, or the choice in a switch of the technique's functions. Two materials with the same technique but different states get different compiled programs.
- **Animations** (`mpAnimation`, up to four running at once in `mAnimationState`) and **procedural textures** (`mProceduralTexture`, up to 15, each a texture drawn by its own pass and states).

The class declares what each kind of material can override, as virtual functions. A virtual function is called through the class's table of virtual functions, its vtable; "vtable slot 13" is the 14th entry of that table, counting from 0, the one a call through a base-class pointer uses ([glossary](../../../reference/glossary.md#vtable-slot)). `nDraw::Material` declares `duplicate` (vtable slot 7), `update` (slot 8, which steps the animations), the base colour and base map (slots 9 to 12), the three that prepare a draw, `setDrawState`, `beginDraw` and `endDraw` (slots 13 to 15), `updateStateBuffer` (slot 16), six setters that drive an animation by hand, one each for a sampler, an integer, a float, a vector, a texture coordinate and a texture (slots 17 to 22), and `setState` (slot 23), which writes the states into the draw.

## Preparing a draw

When a model draws a primitive, its material's `setDrawState(cDraw*, PASS_TYPE)` returns how many passes the material needs for the draw, and the material then wraps each pass in `beginDraw` and `endDraw`. The base class answers from its draw pass and the scene's targets. `nDraw::MaterialStd` (a proven body) adds the deferred lighting state to the base's answer, and one pass more when the material has tangents, the draw is the tangent mode, the render system renders tangents and the scene allows it (`sRender::mTangentRendering`, a bit of the scene's attributes). When the base needs no pass and the draw is in that tangent mode, it sets the fog state and technique state 3 and returns one pass.

A material's animations change its values over time without new files. An animation (`nDraw::Animation::ANIMATION`) has a length, a repeat flag and a list of parameters, each a variable handle with keys: integer, float, vector and texture-coordinate keys (the last with a rotation, for scrolling and turning a texture), sampler and texture keys that switch the bound object, and an older curve form (`LEGACY_ANIMATION`, a Hermite curve between a minimum and a maximum). The `.mrl` entry's `animation_list` holds them.

## The shading models

The material classes differ in their technique, and most add no members, so the shading model is the technique's ([Shaders](shaders.md#the-shading-models)). The table gives each class with what DWARF shows of it.

| Class | Base | Technique | What it adds |
| --- | --- | --- | --- |
| `nDraw::MaterialStd` | `Material` | `TMaterialStd` | the standard model; overrides `setDrawState`, `beginDraw`, `endDraw` |
| `nDraw::MaterialStdEst` | `MaterialStd` | `TMaterialStdEst` | no members |
| `nDraw::MaterialStdPN` | `MaterialStd` | `TMaterialStdPN` | no members |
| `nDraw::MaterialStdDM` | `MaterialStd` | `TMaterialStdDM` | no members |
| `nDraw::MaterialSSS` | `Material` | `TMaterialSSS` | subsurface scattering: a light mask, six diffuse textures with a blend weight each, a distortion and a temporary texture, a map size and a layer count |
| `nDraw::MaterialConstant` | `Material` | `TMaterialConstant` | no members |
| `nDraw::MaterialNull` | `Material` | `TMaterialNull` | the null material `sShader2` makes for draws without one; overrides `setState` |
| `nDraw::DDMrlStdEstObj` | `MaterialStdEst` | `TDDMaterialStdEstObj` | the game's own; overrides `update` and `setDrawState` and reads a constant table |

Subsurface scattering is the light that enters skin or wax and leaves it beside where it entered, which softens the shading. `MaterialSSS` keeps six diffuse lighting textures with six blend weights, so it blurs the lit diffuse image at six widths and weights them per colour channel *(inferred from the member names; the bodies were not read for this page)*. What `Est`, `PN` and `DM` stand for the classes do not say. The effect file also has a `TMaterialStdPH` technique with no class of that name, and a `TMaterialStdCafeTes` technique, a tessellating variant for the Wii U, which the PS4 does not use.

## The game's material controller

Dragon's Dogma Online changes materials during play: a monster burns or freezes, a [pawn](../../../reference/glossary.md#pawn) is turned to stone, a weapon glows with its enchantment. `cDDMaterialCtrl` holds these as shader modes, each a `cDDMaterialCtrl::cShaderData` kind: damage and death (burning away, blood stains), status ailments (fire, freeze, stone, gold, wet oil, [erosion](../../../reference/glossary.md#erosion), and the white dragon's stone, `HakuryuStone`), emission and glowing eyes, outlines, material colours, the colours of each element's enchantment for weapons and crafted gear (fire, ice, thunder, holy, dark), the element colours of enemies, the alchemist's [shells](../../../reference/glossary.md#shell), and water colour. Each mode can animate forward or back to the default, and the controller keeps the old values to restore. An equipment piece holds one (`cpEquip::cEquipInfo::mpDDMrlCtrl`), and the equipment parts files reach it ([cDDMaterialCtrl](../../../reference/data-classes/game-data-other/cDDMaterialCtrl.md)).

## Textures

A texture is [MT](../../../reference/glossary.md#mt) Framework's own container, not a DDS file, with 81,927 files on the [PC client](../../../reference/glossary.md#pc-client) the most common file of all ([rTexture](../../../reference/resource-classes/texture-and-material/rTexture.md)). Its 16-byte header packs the version, the type (2D, cube or volume), the size, the format, the number of mip levels (the chain of half-size copies used at a distance) and the number of array slices into bit fields; a cube map adds nine spherical-harmonics coefficients, a compact summary of the light the cube map holds, which ambient lighting can use. A table of offsets then points to each mip level of each slice.

The pixels are block-compressed as in Direct3D: BC1, BC2, BC3, BC5 and BC7, with MT's own variants for greyscale, normal maps and colour spaces. The format byte is `nDraw::FORMAT_TYPE`, and on the PS4 `nDraw::Texture::getGPUFormatType` maps it to a `sce::Gnm::DataFormat`; the device texture is a `sce::Gnm::Texture` (`mTextureObject`), and render targets and depth targets wrap `sce::Gnm::RenderTarget` and `sce::Gnm::DepthRenderTarget`, the latter with its hierarchical depth buffer (`mpHtileAddress`). The device layer knows more texture types than the files use: one-, two- and three-dimensional textures, arrays of them, cube maps and cube arrays, and multisampled textures (`nDraw::TEXTURE_TYPE`).

Detail is scaled at load. `rTexture::load` reads the scene's texture detail for the path, the resource's quality and the file's own `prebias`, and skips up to five of the largest mip levels before it uploads the rest, so a texture in memory can be smaller than on disk. A material entry names its textures by path; render targets that other passes draw into are their own class, [rRenderTargetTexture](../../../reference/resource-classes/texture-and-material/rRenderTargetTexture.md).

## What is still unknown

The code and the files read for this page leave these points open:

- What the `Est`, `PN`, `DM` and `PH` shading models compute, and how `DDMrlStdEstObj::update` uses its constants.
- Which shader states a typical `.mrl` sets, read as named switches of the effect file.
- How `cDDMaterialCtrl` writes its modes into the materials: through the animation setters or the state values.
