# Shaders

How the client finds the GPU program for a draw. Every shader the game can run is described once, in an [effect file](../../../reference/glossary.md#effect-file) that lists techniques, functions, constant buffers and states as objects. The programs themselves are compiled ahead of time, one for each combination of settings a draw can ask for, and shipped in a shader package. At draw time a material names a technique and sets its switches, the shader system hashes that request into a 64-bit id, and the package answers with the compiled program. This page explains the three files, the request and the shader stages. It belongs to the [Rendering](index.md) section.

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: `rShaderPackage::load`, the constructors of `sShader2` and `sDDOMain`, and the functions of `sShader2` that create shaders. The formats are confirmed on the [PC client](../../../reference/glossary.md#pc-client)'s files as the section *On the PC client's files* says.

## Three files

Three resource classes hold the shader data, each a file of its own:

| Extension | Class | What it holds |
| --- | --- | --- |
| `.mfx` | `rShader2` | the effect file: every technique, function, constant buffer, texture, sampler, state and input layout, as a table of objects with names |
| `.spkg` | `rShaderPackage` | the compiled programs: vertex, pixel and geometry shaders, the input layouts built from them, and a hash table from a request's id to a ready shader |
| `.sch` | `rShaderCache` | one compiled shader for one request, with the request's key, for shaders loaded on demand |

The shader system, `sShader2`, owns them. Its constructor, read in IDA's decompilation, loads the effect file first, from the path the game gives it or `system\shader\ShaderPackage` by default; the game's main object passes `usershader\DDOShaderPackage` and the root package name `root` (`sDDOMain::sDDOMain`). If the effect file does not load, the game stops with "Shader compile failed". It then keeps the effect file's `shader_version`, builds its object table, creates the null material (`nDraw::MaterialNull`), and loads the root shader package.

A package is found through the platform's profile name. `sShader2::loadShaderPackage` (IDA) builds two paths from the profile and the package name, `sa\<profile>\<name>` for an archive and `sc\<profile>\<name>` for the package inside it, loads the archive and then the package from it. `getProfile` names the profile for each feature level from a table in the ELF: `DX9_64`, `DX10_64`, `DX101_64`, `DX11_64`, `X360`, `PS3`, `VITA`, `CAFE`, `PS4` and `XB1`. So the PS4 client reads `sa\PS4\root.arc` and, from it, `sc\PS4\root.spkg`. Besides the root package, `sShader2` keeps one segment package for the current area (`mpSegmentShaderPackage`, replaced by `changeShaderSegment(cArea*)` when the area changes) and up to four extension packages (`mpExtendShaderPackage[4]`).

## The effect file

The effect file is a database of shader objects. Its header (`rShader2::HEADER`) holds the magic `MFX\0`, a major and a minor version (the class declares `MINOR_VERSION` 33), the `shader_version` that every package and material must match, the number of objects, the offset of a string pool, and one offset per object. Each object (`nDraw::OBJECT`) starts with its name, a semantic name, its kind, attribute bits, its annotations and a hash, and its kind (`nDraw::OBJECT_TYPE`) decides what follows:

- A **technique** (`nDraw::TECHNIQUE`) is a list of passes. A pass (`nDraw::PASS`) names its vertex, pixel, geometry, hull, domain and compute functions by handle and packs its render states into one word: a blend state in 10 bits, a rasterizer state in 10, a depth-stencil state in 12.
- A **function** (`nDraw::FUNCTION`) is stored as a tree of statements, not as text or bytecode: its arguments, locals and immediate values, the objects it uses and the functions it depends on, and a statement tree (`nDraw::ST_BASE`) whose switch statements (`ST_SWITCH`) choose a branch by an expression. A switch is how one function becomes many programs: each choice a material makes picks a different branch.
- A **constant buffer** (`nDraw::CBUFFER`) is a size, a list of variables (`nDraw::VARIABLE`: name, class and data type, rows and columns, element count, offset) and their initial values.
- **Textures**, **samplers**, **blend**, **depth-stencil** and **rasterizer states**, **structures** and **input layouts** complete the list.

An object is referred to by a handle (`SO_HANDLE`): the object's id in the high 20 bits and its index in the low 12. A file that stores a handle, such as a model's input layout or a material's technique, stores it as it was when the file was built, and `sShader2::remapObjectHandle` (a [recorded body](../../../reference/glossary.md#recorded-body) that is checked against the ELF's code on every check) maps it to the current table by a binary search over the object ids. In IDA, the loads of models, materials, implicit surfaces, shader packages and shader caches call it.

The tree form of the functions is the reason the effect file exists. The shader system declares a whole compiler around it: `convertToHLSL` and thirty or so `write*` methods turn a technique's pass, with a chosen set of states, into HLSL source, and `compileShader` compiles it. On the PS4 none of these methods has code in the ELF: only their declarations remain, so the console client never builds a shader and uses only what the packages hold *([inferred](../../../reference/glossary.md#inferred) from the absent code; the declarations are DWARF's)*.

## The request

A draw asks for a shader by what it wants, not by a file. `sShader2::requestShader(technique, tech_pass, states, layouts, encode_targets, dummy_technique)` takes a technique and one of its passes, the values the material gives to the objects the pass depends on (`nDraw::SHADER_STATE`, one per object), the input layouts of up to four vertex streams, and how the render targets encode their colour. In IDA's decompilation it then:

1. hashes the pass, the states, the layouts and the target encodings into a 64-bit shader id (`calcShaderID`);
2. looks the id up in the root package, then in the segment package, then in each extension package (`rShaderPackage::getShader`);
3. when nothing matches, tries again with the reference shaders, technique overrides the game can set (`overwriteTechnique`, `mReferenceFunction`), and then with the dummy technique the caller names, so that a draw still has a program;
4. when dynamic loading is on (`mDynamicShaderLoading`), looks for a shader cache for the key, and builds the shader from the cache's code (`createShader`).

The request's full description is a shader key (`nDraw::SHADER_KEY`): the id, the version, the technique, the four layouts, the target encodings, the pass, and one `SHADER_OBJECT_KEY` (a handle and its value) per object the pass reads. The ELF holds the format the game prints a key in, `[SHADERKEY]:%s\%s:%08x%08x-…`, with the path, the id and the values.

The flowchart follows one request from the material to the GPU program. An arrow is a step; a dashed arrow a fallback when the step before finds nothing.

```mermaid
--8<-- "diagrams/architecture-render-shader-request.mmd"
```

## The shader package

The package is a header, a core block of tables and a body of compiled code. The header (`rShaderPackage::HEADER`) holds the magic `SPK\0`, the `shader_version`, the data version (36), the numbers of shaders, of vertex, pixel and geometry programs and of input layouts, the number of hash entries, the number of resource bindings, and the size and offset of the body. In IDA's decompilation, `rShaderPackage::load` reads the header and refuses the file unless the magic and the version match, the `shader_version` equals the effect file's, and the file is exactly as long as the body's offset plus its size. It then reads the core, turns its offsets into pointers, and reads the body.

The core (`rShaderPackage::CORE`) holds the parameter and resource lists, the input layouts, the lists of vertex, pixel and geometry code, the hash table and the shaders. The hash table has 4,096 buckets (`ptable[4096]`); each entry (`SHADER_TABLE`) holds a 64-bit id, the index of the next entry in its bucket, the shader's index, and a bit that marks an id two requests share. A ready shader (`nDraw::SHADER`) names its compiled vertex, pixel and geometry programs and its input layout, and lists, per stage, how many constants, samplers, textures and constant buffers it binds (`SHADER_PARAMINFO`); a descriptor says how many colours it writes, whether it writes depth and whether it can discard a pixel.

The load builds each program once (IDA). It remaps the input layouts' handles and creates each layout from the first vertex program; it creates each vertex program, and creates it as an export shader (`asEs`) when a shader that uses it also has a geometry stage, as the PS4's GPU requires for a vertex stage that feeds a geometry stage; then it creates the pixel and the geometry programs, and points each shader at its programs.

## Shader stages

`nDraw::SHADER_TYPE` names seven stages: vertex, pixel, geometry, hull, domain, compute, and the export stage just described. On the PS4 only the vertex, pixel and geometry stages are made: `createHullShader`, `createDomainShader` and `createComputeShader` have no code in the ELF, and a package has lists for those three kinds only. The handles show the PS4 types beneath: a vertex shader is an `nPS4::VertexShaderObject`, a pixel shader an `nPS4::PixelShaderObject`, a geometry shader an `nPS4::GeometryShaderObject`.

## Constants

A shader reads its parameters from constant buffers, and the effect file names them in the game's own words: `CBViewProjection` and `CBWorld` for the camera and the object, `CBMaterial` for the material's values, `CBJointMatrix` for the skeleton, `CBFog`, `CBAmbient`, `CBLightGroup` and `CBDynamicLighting` for the scene, and some two hundred more. The C++ side writes them through `nDraw::ConstantTable`, which sets a scalar, vector, matrix or structure by a variable handle (`SV_HANDLE`, `SS_HANDLE`), and `nDraw::CBufferSystem`, which a material holds for its own values. A material's animations write the same variables over time ([Materials and textures](materials-and-textures.md)).

## The shading models

Each material class draws with a technique of the same name, and the effect file lists them: `TMaterialStd`, `TMaterialStdEst`, `TMaterialStdPN`, `TMaterialStdPH`, `TMaterialStdDM`, `TMaterialSSS`, `TMaterialConstant`, `TMaterialNull`, and the game's own `TDDMaterialStdEstObj`, `TDDMaterialStdEstScr`, `TDDMaterialStdEstVfx` and `TDDMaterialWaterDepth`, among 70 techniques. Other techniques draw the shadows (`TShadowCast`, `TShadowReceive`, `TVarianceFilter`), the deferred lighting (`TDeferredLighting`), the filters (`TBloomFilter`, `TRadialBlurFilter`, `TGSDOFFilter`, `TLogAverage`), the sky, water, grass, the GUI and the GPU particles. [Materials and textures](materials-and-textures.md) explains what the material classes change.

The functions show which lighting features the shaders have. Up to eight dynamic lights reach one draw (`FDynamicLight0` to `FDynamicLight7`, and `FDynamicLightDL0` to `7` for the deferred path), ambient light comes from spherical harmonics (`FSHDiffuse`), surfaces sample environment, Fresnel, specular and light maps (`tEnvMap`, `tFresnelMap`, `tSpecularMap`, `tLightMap`), and the fog functions cover distance fog (linear, exponential, squared exponential and by table) and height fog. [Lighting and shadows](lighting-and-shadows.md) explains the lights.

## On the PC client's files

The PC client ships the same three kinds of file, and their headers match the PS4's records with 32-bit offsets in place of 64-bit pointers.

- **The effect file** `nativePC/usershader/DDOShaderPackage.mfx` (1,315,517 bytes), the path `sDDOMain` names: magic `MFX\0`, major version 0x4035, minor 33, `shader_version` 0x4363cdf4, and 2,905 objects, the first a null entry. Its objects, counted by their kind: 1,815 functions, 247 structures, 202 constant buffers, 196 textures, 138 blend states, 118 input layouts, 70 techniques, 56 samplers, 40 depth-stencil states, 21 rasterizer states and one comparison sampler. The names quoted on this page are read from its string pool.
- **The root package** is `nativePC/sa/DX9/root.arc`, an archive whose one file is `sc\DX9\root.spkg` (8,323,384 bytes, the profile `DX9` without the 64-bit suffix): magic `SPK\0`, the same `shader_version` 0x4363cdf4, data version 36, 6,738 shaders, 1,692 vertex and 1,412 pixel programs, no geometry programs, 75 input layouts and 7,860 hash entries. Its body begins at 624,740 and is 7,698,644 bytes long, which add up to the file's size, as the PS4's load requires. The programs are Direct3D 9 shader model 3 bytecode: the body holds the version tokens of `vs_3_0` and `ps_3_0` programs, twice per program (in the code and in its constant table), and no Direct3D 11 bytecode.
- **The launcher** has its own package, `nativePC/sa/DX9/launcher.arc`.

These files were read in place, without changing them. The PS4's packages are not among the files at hand, so the PS4's program format is known only from the code that loads it.

## What is still unknown

- The words the hash reads for each shader, so that a request could be matched to a package entry by hand. The hash itself is now read (IDA, PS4, `sShader2::calcShaderID`): it lists 32-bit words, the upper 20 bits of each vertex layout's handle with its slot number (0 to 3) in the low bits, then the encode targets, then for each shader stage of the pass (vertex, hull, domain, geometry, pixel, compute) the upper bits of its handle and of the shader states it uses (`addShaderCRC`). The ID is a 32-bit Fowler–Noll–Vo hash of those words (the variant that multiplies before it mixes each byte in), each first XORed with 0x14DA14DA; a second, high ID is a CRC-32 of the same words. What the handles' upper bits hold is not read here.
- When the PS4 client turns dynamic loading on, and where its `.sch` files would come from. Checked again in IDA (PS4): the shader cache resource (`rShaderCache`) has a loader but no direct caller, as a resource is made by its type, and the shader segment is changed only from the shader system's own move (`sShader2::changeShaderSegment`, called by `sShader2::move`); the PC client's text dump holds no `.sch` file.
- The meaning of the effect file's major version, 0x4035.
- Which areas have a segment package of their own; the PC client has only the root and the launcher's.

The PC client's text dump confirms the last point for that build: its shader packages are the root's and the launcher's alone (`sa/DX9/root` and `sa/DX9/launcher`).
