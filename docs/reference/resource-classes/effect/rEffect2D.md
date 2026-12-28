---
status: reconstructed
---

# rEffect2D

A screen-space (2D) effect drawn to render targets: a parameter block with a frame rate and a list of the resources it uses, textures, effect animations and models *(from the load and `setupResourceInfo`; the screen-space use is [inferred](../../glossary.md#inferred) from the class name and the files' folder `effect/rtt`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.e2d` |
| Version | 0x20120306 (`u32` at 0x4, after the magic `E2D\0`), a constant in the load |
| [DTI](../../glossary.md#dti) id | `0x276de8b7` |
| [Base chain](../../glossary.md#base-chain) | `rEffect2D : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/XFramework/rEffect2D.h`](/recompilation/src/XFramework/rEffect2D.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 92 loose files; 92 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 92 of 92 files |
| Save | own 92 of 92 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rEffect2D::load` (0x11f1d60, a [recorded body](../../glossary.md#recorded-body)) reads the whole file into a temporary buffer and checks its 32-byte `E2D_HEADER`:

1. `Magic` must be 0x443245 (`E2D\0`) and `Version` 0x20120306.
2. `mBaseFps` and `mListNum` come from `BaseFps` and `ListNum`; a `ParamBuffSize` of 0 fails the load.
3. It frees the previous data, allocates `mListNum` cleared `ResourceInfo` entries into `mResourceInfo` (`mResourceInfoNum`), and copies the `ParamBuffSize` bytes after the header into a new `mpParamBuff` (`mParamBuffSize`).
4. `setupResourceInfo` (0x11f1f50) then creates the resources the parameters name: render-target textures into `mpRTTexture[3]`, textures into `mpBackTexture[3]`, and through `ResourceInfo::checkCreate` (0x11f1b50) the [rEffectAnim](../effect/rEffectAnim.md) and [rModel](../model-and-mesh/rModel.md) entries.

`rEffect2D::save` (0x11f2290) writes a 32-byte header (magic, version, `ParamBuffSize`, `ListNum`, `BaseFps`, three zero words) followed by `mpParamBuff`, and succeeds when every byte is written.

## Data model

A 2D effect is drawn in screen space, into render targets, rather than placed in the world: a header with its frame rate and unit count, and one parameter block of units, each a textured primitive or a model with its colour, intensity, scale and key frames. The load creates the render targets, the textures, the texture animations and the models the units name. Effect providers show a 2D effect beside their effect lists ([rEffectProvider](rEffectProvider.md)). 92 files.

<!-- data-model:generated begin -->
The classes `rEffect2D` holds its data in: 7 types with 65 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEffect2D.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rEffect2D::E2D_PARTICLE_COMMON` | The settings every 2D particle unit shares: its draw targets, colour, intensity and scale, with their key frame curves. *(inferred: the names)* |  | 21 |
| `rEffect2D::E2D_PARTICLE_MODEL` | A 2D unit that draws a model: its path, scale, rotation, animation and parts. *(inferred: the names)* | `rEffect2D::E2D_PARTICLE_COMMON` | 24 |
| `rEffect2D::E2D_PARTICLE_PRIM_COMMON` | A 2D unit that draws textured primitives: its textures, its texture animation and its pattern centre. *(inferred: the names)* | `rEffect2D::E2D_PARTICLE_PAT_COMMON` | 5 |
| `rEffect2D::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rEffect2D`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mBaseFps` | `f32` |  | The frame rate the effect's frame counts are given in, from the header's `BaseFps`. |
| 0x78 | `mpParamBuff` | `u8*` |  | The parameter block after the header, copied whole; the unit records above live in it. |
| 0x80 | `mParamBuffSize` | `u32` |  | Its size, the header's `ParamBuffSize`; 0 fails the load. |
| 0x84 | `mListNum` | `u32` |  | The number of units, the header's `ListNum`. |
| 0x88 | `mResourceInfo` | `rEffect2D::ResourceInfo*` |  | One `ResourceInfo` per unit, the resources it uses. |
| 0x90 | `mResourceInfoNum` | `u32` |  | Their number, `mListNum`. |
| 0x98 | `mpRTTexture` | `rRenderTargetTexture* [3]` |  | Up to three render-target textures the effect draws into, created by `setupResourceInfo`. |
| 0xb0 | `mRTTextureNum` | `u32` |  | Their number. |
| 0xb8 | `mpBackTexture` | `rTexture* [3]` |  | Up to three textures drawn behind, created by `setupResourceInfo`. |

### Nested types

#### `rEffect2D::E2D_PARAM_DRAW`

A struct of 8 bytes (0x8); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `ParticleOptionFlag` | `u32` |  | Option bits of the unit's particles on this draw target. *(inferred: the name)* |
| 0x4 | `BlendState` | `u32` |  | The blend state to draw with. *(inferred: the name)* |

#### `rEffect2D::E2D_PARTICLE_COMMON`

A struct of 80 bytes (0x50); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `DrawTargetParam` | `rEffect2D::E2D_PARAM_DRAW[3]` | 24 | The draw settings for each of the three render targets. |
| 0x18, bit 0 | `ColorFlag` | `u32 : 8` | 8 bits | A bit-field of the word at 0x18: colour options. *(inferred: the name)* |
| 0x18, bit 8 | `ColorCorrectType` | `u32 : 4` | 4 bits | How the colour is corrected. *(inferred: the name)* |
| 0x18, bit 12 | `ShaderType` | `u32 : 4` | 4 bits | The shader kind. *(inferred: the name)* |
| 0x18, bit 16 | `KeyframePatSpeedParamFlag` | `u32 : 1` | 1 bits | Whether a key frame curve drives the pattern speed. *(inferred: the name)* |
| 0x18, bit 17 | `ExtractLinePosFlag` | `u32 : 1` | 1 bits | An option of line positions. *(inferred: the name)* |
| 0x18, bit 18 | `PScaleAdaptedFlag` | `u32 : 1` | 1 bits | Whether the particle scale adapts to the unit's scale. *(inferred: the name)* |
| 0x18, bit 19 | `PCommon051a` | `u32 : 5` | 5 bits | Unnamed bits of the word; the name gives their width and position. *(inferred: the name)* |
| 0x18, bit 24 | `PCommon081b` | `u32 : 8` | 8 bits | Unnamed bits of the word; the name gives their width and position. *(inferred: the name)* |
| 0x1c | `ScaleAddCoef` | `f32` |  | A coefficient of the scale's growth. *(inferred: the name)* |
| 0x20 | `Color` | `MtColor[2]` | 8 | Two colours, the start and the end or the range. *(inferred: the name)* |
| 0x28 | `Intensity` | `MtRangeF` | 8 | The brightness, a range. *(inferred: the name)* |
| 0x30 | `Scale` | `MtRangeF` | 8 | The size, a range. *(inferred: the name)* |
| 0x38 | `ScaleAdd` | `MtRangeF` | 8 | The size's growth per frame, a range. *(inferred: the name)* |
| 0x40, bit 0 | `KeyframeIntensityParamOffset` | `u32 : 16` | 16 bits | Where in the parameter block the intensity's key frames start. *(inferred: the name)* |
| 0x40, bit 16 | `KeyframeColorParamOffset` | `u32 : 16` | 16 bits | Where the colour's key frames start. *(inferred: the name)* |
| 0x44, bit 0 | `KeyframeScaleParamOffset` | `u32 : 16` | 16 bits | Where the scale's key frames start. *(inferred: the name)* |
| 0x44, bit 16 | `KeyframePatNoParamOffset` | `u32 : 16` | 16 bits | Where the pattern number's key frames start. *(inferred: the name)* |
| 0x48, bit 0 | `LevelCorrectionParamOffset` | `u32 : 16` | 16 bits | Where the level correction starts. *(inferred: the name)* |
| 0x48, bit 16 | `PCommon164a` | `u32 : 16` | 16 bits | Unnamed bits of the word; the name gives their width and position. *(inferred: the name)* |
| 0x4c | `PCommon324c` | `u32` |  | An unnamed word; the name gives its width and position. *(inferred: the name)* |

#### `rEffect2D::E2D_PARTICLE_MODEL`

A struct of 288 bytes (0x120); bases `rEffect2D::E2D_PARTICLE_COMMON`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x50 | `ModelPath` | `MT_CHAR[64]` |  | The model's path, which `ResourceInfo::checkCreate` creates as an [rModel](../model-and-mesh/rModel.md). |
| 0x90 | `ModelScale` | `MtRangeF[3]` | 24 | The model's scale per axis, a range each. *(inferred: the name)* |
| 0xa8 | `ModelScaleAdd` | `MtRangeF[3]` | 24 | The scale's growth per axis. *(inferred: the name)* |
| 0xc0 | `Rot` | `MtRangeF[3]` | 24 | The rotation per axis, a range each. *(inferred: the name)* |
| 0xd8 | `RotAdd` | `MtRangeF[3]` | 24 | The rotation per frame per axis. *(inferred: the name)* |
| 0xf0, bit 0 | `RotOrder` | `u32 : 4` | 4 bits | A bit-field of the word at 0xf0: the order the rotations apply in. *(inferred: the name)* |
| 0xf0, bit 4 | `ZClearFlag` | `u32 : 1` | 1 bits | Whether the depth is cleared before drawing. *(inferred: the name)* |
| 0xf0, bit 5 | `RotAddEnable` | `u32 : 1` | 1 bits | Whether the rotation per frame is on. *(inferred: the name)* |
| 0xf0, bit 6 | `RotAddRandomReverse` | `u32 : 1` | 1 bits | Whether that rotation's direction is random. *(inferred: the name)* |
| 0xf0, bit 7 | `PModel01f0` | `u32 : 1` | 1 bits | Unnamed bits of the word; the name gives their width and position. *(inferred: the name)* |
| 0xf0, bit 8 | `PModel08f1` | `u32 : 8` | 8 bits | Unnamed bits of the word; the name gives their width and position. *(inferred: the name)* |
| 0xf0, bit 16 | `AnimFlag` | `u32 : 16` | 16 bits | Animation options. *(inferred: the name)* |
| 0xf4 | `AnimSpeed` | `f32` |  | The model animation's speed. *(inferred: the name)* |
| 0xf8 | `PartsNoMax` | `f32` |  | The highest part number shown. *(inferred: the name)* |
| 0xfc, bit 0 | `PartsNoMin` | `u32 : 16` | 16 bits | The lowest part number. *(inferred: the name)* |
| 0xfc, bit 16 | `PartsNoRange` | `u32 : 16` | 16 bits | The range of part numbers. *(inferred: the name)* |
| 0x100 | `LightGroupFlag` | `u32` |  | The light groups that light the model. *(inferred: the name)* |
| 0x104 | `EnvMapPower` | `f32` |  | The strength of the environment map. *(inferred: the name)* |
| 0x108 | `KeyframeRotParamOffset` | `u32` |  | Where the rotation's key frames start. *(inferred: the name)* |
| 0x10c | `KeyframeModelScaleParamOffset` | `u32` |  | Where the model scale's key frames start. *(inferred: the name)* |
| 0x110 | `DrawRectSize` | `s32` |  | The size of the drawn rectangle. *(inferred: the name)* |
| 0x114 | `RotAddCoef` | `f32` |  | A coefficient of the rotation per frame. *(inferred: the name)* |
| 0x118 | `TexScrollParamOffset` | `u32` |  | Where the texture scroll's settings start. *(inferred: the name)* |
| 0x11c | `PModel3211c` | `u32` |  | An unnamed word; the name gives its width and position. *(inferred: the name)* |

#### `rEffect2D::E2D_PARTICLE_PAT_COMMON`

A struct of 96 bytes (0x60); bases `rEffect2D::E2D_PARTICLE_COMMON`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x50, bit 0 | `SeqNoMin` | `u32 : 8` | 8 bits | The lowest texture animation sequence. *(inferred: the name)* |
| 0x50, bit 8 | `SeqNoRange` | `u32 : 8` | 8 bits | The range of sequences picked from. *(inferred: the name)* |
| 0x50, bit 16 | `PatNoMin` | `u32 : 8` | 8 bits | The lowest pattern (frame of the sequence). *(inferred: the name)* |
| 0x50, bit 24 | `PatNoRange` | `u32 : 8` | 8 bits | The range of patterns. *(inferred: the name)* |
| 0x54, bit 0 | `AnimFlag` | `u32 : 16` | 16 bits | Animation options. *(inferred: the name)* |
| 0x54, bit 16 | `PPatCommon1656` | `u32 : 16` | 16 bits | Unnamed bits of the word; the name gives their width and position. *(inferred: the name)* |
| 0x58 | `PatSpeed` | `f32` |  | The pattern animation's speed. *(inferred: the name)* |
| 0x5c | `PatNoMax` | `f32` |  | The highest pattern. *(inferred: the name)* |

#### `rEffect2D::E2D_PARTICLE_PRIM_COMMON`

A struct of 368 bytes (0x170); bases `rEffect2D::E2D_PARTICLE_PAT_COMMON`.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x60 | `PatCenter` | `MtPoint` | 8 | The pattern's centre point. *(inferred: the name)* |
| 0x68 | `PPrimCommon3268` | `f32` |  | An unnamed value; the name gives its width and position. *(inferred: the name)* |
| 0x6c | `PPrimCommon326c` | `f32` |  | An unnamed value; the name gives its width and position. *(inferred: the name)* |
| 0x70 | `TexturePath` | `MT_CHAR[3][64]` |  | Up to three texture paths, which `setupResourceInfo` creates. |
| 0x130 | `AnimPath` | `MT_CHAR[64]` |  | The texture animation's path, created as an [rEffectAnim](rEffectAnim.md) by `checkCreate`. |

#### `rEffect2D::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffect2D::ResourceInfo`

A class of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mStatus` | `u32` |  | The unit's resource state. *(inferred: the name)* |
| 0x8 | `mpTexture` | `rTexture* [3]` |  | The unit's textures. |
| 0x20 | `mpChar` | `cResource*` |  | The unit's other resource, an [rEffectAnim](rEffectAnim.md) or an [rModel](../model-and-mesh/rModel.md). |
| 0x28 | `mTextureInvW` | `f32` |  | One over the texture's width. *(inferred: the name)* |
| 0x2c | `mTextureInvH` | `f32` |  | One over its height. *(inferred: the name)* |

### Enums

#### `rEffect2D::GENERATOR_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `GENERATOR_OPTION_FLAG_X_REPEAT` | 1 |  |
| `GENERATOR_OPTION_FLAG_Y_REPEAT` | 2 |  |
| `GENERATOR_OPTION_FLAG_REPEAT` | 3 |  |

#### `rEffect2D::GENERATOR_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `GENERATOR_TYPE_SINGLE` | 0 |  |
| `GENERATOR_TYPE_LOOP` | 1 |  |
| `GENERATOR_TYPE_NUM` | 2 |  |

#### `rEffect2D::LIFE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LIFE_TYPE_NONE` | 0 |  |
| `LIFE_TYPE_FRAME_ALPHA` | 1 |  |
| `LIFE_TYPE_FRAME_COLOR` | 2 |  |
| `LIFE_TYPE_KEYFRAME_ALPHA` | 3 |  |
| `LIFE_TYPE_KEYFRAME_COLOR` | 4 |  |
| `LIFE_TYPE_HIDEFRAME_ALPHA` | 5 |  |
| `LIFE_TYPE_HIDEFRAME_COLOR` | 6 |  |
| `LIFE_TYPE_CURVEFRAME_ALPHA` | 7 |  |
| `LIFE_TYPE_CURVEFRAME_COLOR` | 8 |  |
| `LIFE_TYPE_NUM` | 9 |  |

#### `rEffect2D::LINE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LINE_TYPE_FOLLOW` | 0 |  |
| `LINE_TYPE_FIX` | 1 |  |
| `LINE_TYPE_LENGTH` | 2 |  |
| `LINE_TYPE_NUM` | 3 |  |

#### `rEffect2D::MOVE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MOVE_TYPE_NONE` | 0 |  |
| `MOVE_TYPE_ADD` | 1 |  |
| `MOVE_TYPE_MUL` | 2 |  |
| `MOVE_TYPE_CUSTOM` | 3 |  |
| `MOVE_TYPE_NUM` | 4 |  |

#### `rEffect2D::PARTICLE_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PARTICLE_OPTION_FLAG_ALPHA_WRITE` | 1 |  |
| `PARTICLE_OPTION_FLAG_ALPHA_BLUR` | 2 |  |
| `PARTICLE_OPTION_FLAG_NO_REDUCTION` | 4 |  |
| `PARTICLE_OPTION_FLAG_NO_ZTEST` | 8 |  |
| `PARTICLE_OPTION_FLAG_DISTORTION` | 16 |  |
| `PARTICLE_OPTION_FLAG_LV_CORRECTION` | 32 |  |
| `PARTICLE_OPTION_FLAG_POINT_FILTER` | 64 |  |

#### `rEffect2D::PARTICLE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PARTICLE_TYPE_SPRITE` | 0 |  |
| `PARTICLE_TYPE_POLYLINE` | 1 |  |
| `PARTICLE_TYPE_TEXLINE` | 2 |  |
| `PARTICLE_TYPE_LINE` | 3 |  |
| `PARTICLE_TYPE_MODEL` | 4 |  |
| `PARTICLE_TYPE_NUM` | 5 |  |

#### `rEffect2D::RANGE_DIR_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RANGE_DIR_TYPE_NONE` | 0 |  |
| `RANGE_DIR_TYPE_DIFFUSE` | 1 |  |
| `RANGE_DIR_TYPE_CONVERGE` | 2 |  |
| `RANGE_DIR_TYPE_COMMON_03` | 3 |  |
| `RANGE_DIR_TYPE_COMMON_04` | 4 |  |
| `RANGE_DIR_TYPE_COMMON_05` | 5 |  |
| `RANGE_DIR_TYPE_COMMON_06` | 6 |  |
| `RANGE_DIR_TYPE_COMMON_07` | 7 |  |
| `RANGE_DIR_TYPE_CUSTOM_08` | 8 |  |
| `RANGE_DIR_TYPE_CUSTOM_09` | 9 |  |
| `RANGE_DIR_TYPE_CUSTOM_0A` | 10 |  |
| `RANGE_DIR_TYPE_CUSTOM_0B` | 11 |  |
| `RANGE_DIR_TYPE_CUSTOM_0C` | 12 |  |
| `RANGE_DIR_TYPE_CUSTOM_0D` | 13 |  |
| `RANGE_DIR_TYPE_CUSTOM_0E` | 14 |  |
| `RANGE_DIR_TYPE_CUSTOM_0F` | 15 |  |
| `RANGE_DIR_TYPE_NUM` | 16 |  |

#### `rEffect2D::RANGE_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RANGE_OPTION_FLAG_EACH_FRAME` | 1 |  |

#### `rEffect2D::RANGE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RANGE_TYPE_NONE` | 0 |  |
| `RANGE_TYPE_X_RECT` | 1 |  |
| `RANGE_TYPE_Y_RECT` | 2 |  |
| `RANGE_TYPE_CIRCLE` | 3 |  |
| `RANGE_TYPE_NUM` | 4 |  |

#### `rEffect2D::RT_NM_CONVERT`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RT_NM_CONVERT_NONE` | 0 |  |
| `RT_NM_CONVERT_HM_TO_NM` | 1 |  |
| `RT_NM_CONVERT_HM_TO_PM` | 2 |  |
| `RT_NM_CONVERT_RHM_TO_NM` | 3 |  |
| `RT_NM_CONVERT_RHM_TO_PM` | 4 |  |
| `RT_NM_CONVERT_BM_TO_NM` | 5 |  |

#### `rEffect2D::ResourceInfo::STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `STATUS_TEX_CREATE_FAILED` | 1 |  |
| `STATUS_TEX0_CREATE_FAILED` | 1 |  |
| `STATUS_TEX1_CREATE_FAILED` | 2 |  |
| `STATUS_TEX2_CREATE_FAILED` | 4 |  |
| `STATUS_EAN_CREATE_FAILED` | 8 |  |
| `STATUS_MOD_CREATE_FAILED` | 16 |  |
| `STATUS_NO_EAN_CREATE` | 4096 |  |
| `STATUS_NO_MOD_CREATE` | 8192 |  |
| `STATUS_NO_TEX_CREATE` | 16384 |  |
| `STATUS_ERROR` | 65535 |  |

#### `rEffect2D::TEX`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TEX_BM` | 0 |  |
| `TEX_NM` | 1 |  |
| `TEX_MM` | 2 |  |
| `MAX_TEX` | 3 |  |

#### `rEffect2D::UNIT_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `UNIT_OPTION_FLAG_CULLING` | 1 |  |
| `UNIT_OPTION_FLAG_DRAW_VIEW` | 2 |  |
| `UNIT_OPTION_FLAG_COLOR_CONTROL` | 4 |  |
| `UNIT_OPTION_FLAG_CULLING_NEAR_CLIP` | 1024 |  |
| `UNIT_OPTION_FLAG_CULLING_FAR_CLIP` | 2048 |  |

### Other resources it names

- [`rRenderTargetTexture`](../texture-and-material/rRenderTargetTexture.md)
- [`rTexture`](../texture-and-material/rTexture.md)

### Readers

- `cParticle2DGenerator::initAnim` (`recompilation/src/XFramework/cParticle2D.cpp`)
- `cParticle2DGenerator::initParticleModelTexScroll` (`recompilation/src/XFramework/cParticle2D.cpp`)
- `cParticle2DGenerator::moveAnim` (`recompilation/src/XFramework/cParticle2D.cpp`)
- `cParticle2DGenerator::moveParticleModelTexScroll` (`recompilation/src/XFramework/cParticle2D.cpp`)
- `cParticle2DGenerator::setResourceParam` (`recompilation/src/XFramework/cParticle2D.cpp`)
- `rEffectProvider::load` (`recompilation/src/DD_ONLINE/prog/rEffectProvider.cpp`)
- `rEffectProvider::save` (`recompilation/src/DD_ONLINE/prog/rEffectProvider.cpp`)
- `sEffectExt::setE2dEffectEPV` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `uEffect2D::getName` (`recompilation/src/XFramework/uEffect2D.cpp`)
- `uEffect2D::getParticlePosSize` (`recompilation/src/XFramework/uEffect2D.cpp`)
- `uEffect2D::getParticleTotalSize` (`recompilation/src/XFramework/uEffect2D.cpp`)
- `uEffect2D::setEffect2D` (`recompilation/src/XFramework/uEffect2D.cpp`)
- `uEffect2D::setResourceParam` (`recompilation/src/XFramework/uEffect2D.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 92 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-effect2d.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rEffectAnim](rEffectAnim.md) | load-call in `ResourceInfo::checkCreate`; 126 paths in 24 of 24 sampled files |
| loads | [rTexture](../texture-and-material/rTexture.md) | member `mpBackTexture[3]` at 0xb8; load-call in `setupResourceInfo`; 126 paths |
| loads | [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md) | member `mpRTTexture[3]` at 0x98; load-call in `setupResourceInfo` |
| loads | [rModel](../model-and-mesh/rModel.md), [rMaterial](../texture-and-material/rMaterial.md) | load-call in `checkCreate`; 22 paths in 11 of 24 sampled files |
| held by | [rEffectProvider](rEffectProvider.md) | member `EffectElement::mpEffect2D` at 0x48; created in its load (0x663650) |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md) | inner resource (3 loads) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `effect_common.arc` and `em_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/SHL/SHL_common_GR0/effect/rtt/cm/e_cm000_00.e2d` | 3,456 | `SHL/SHL_common_GR0/effect/rtt/cm` |
| `nativePC/rom/effect_common/effect/rtt/cm/e_cm000_11.e2d` | 5,120 | `effect_common/effect/rtt/cm` |
| `effect_common.arc:effect\rtt\cm\e_cm000_00` | 456 packed, 3,456 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/SHL/SHL_common_GR0/effect/rtt/cm/e_cm000_00.e2d.json`](/client/02030004-v2/SHL/SHL_common_GR0/effect/rtt/cm/e_cm000_00.e2d.json).
