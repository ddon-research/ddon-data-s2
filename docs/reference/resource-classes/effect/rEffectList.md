---
status: reconstructed
---

# rEffectList

One visual effect: a parameter block of units with their generators, movers and joints, and the resources the effect needs, textures, models, texture animations, strips, other effect lists, vibrations and sounds *(from the load's header fields and `setupResourceInfo`'s resource types)*.

## At a glance

| | |
| --- | --- |
| Extension | `.efl` |
| Version | 0x20120306 (`u32` at 0x4, after the magic `EFL\0`), a constant in the load |
| [DTI](../../glossary.md#dti) id | `0x6d5ae854` |
| Base chain | `rEffectList : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/XFramework/rEffectList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 17,181 loose files; 17,181 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 17,181 of 17,181 files |
| Save | own 17,181 of 17,181 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rEffectList::load` (0x11f3930, a [recorded body](../../glossary.md#body)) reads the whole file into a temporary buffer and checks its 48-byte `EFL_HEADER`:

1. `Magic` must be 0x4c4645 (`EFL\0`) and `Version` 0x20120306.
2. From the header: `mBaseFps`, `mListNum`, `mJointNum`, `mUnitGeneratorType`, `mUnitMoveType`, `mJointShare`, and the offsets `mUnitGeneratorParamOffset`, `mUnitMoveParamOffset`, `mUnitJointParamOffset`, `mUnitParamOffset`; `mJointIndexOffset` is `ListNum * 16`.
3. `allocMemory(ParamBuffSize)` makes `mpParamBuff`, and the data after the header is copied into it.
4. `setupResourceInfo` (0x11f3c90) creates the resources each unit names. Per `ResourceInfo`: `createTexture` (0x11f3450) fills `mpTexture[3]` ([rTexture](../texture-and-material/rTexture.md) or [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md)); `createParticleResources` (0x11f2fa0) fills `mpAnim` and `mpModel` and creates grass-wind resources; `createGeneratorResources` (0x11f2e90) fills `mpRangeStrip`, `mpExtVibration` and `mpSoundRequest`. A unit can also name another effect list.

`rEffectList::save` (0x11f3e80, an approximate body) clears a 48-byte header, fills it from the same members, appends `mpParamBuff`, and succeeds when every byte is written.

## Data model

<!-- data-model:generated begin -->
The classes `rEffectList` holds its data in, from the DWARF layout records: 5 types with 100 fields, 4 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rEffectList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rEffectList::EFL_GENERATOR` |  |  | 50 |
| `rEffectList::EFL_MOVE_COMMON` |  |  | 6 |
| `rEffectList::EFL_PARTICLE_COMMON` |  |  | 29 |
| `rEffectList::MyDTI` |  | `MtDTI` | 0 |

### Fields of `rEffectList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mBaseFps` | `f32` |  |  |
| 0x78 | `mpParamBuff` | `u8*` |  |  |
| 0x80 | `mParamBuffSize` | `u32` |  |  |
| 0x88 | `mResourceInfo` | `rEffectList::ResourceInfo*` |  |  |
| 0x90 | `mListNum` | `u32` |  |  |
| 0x90 | `mJointNum` | `u32` |  |  |
| 0x94 | `mResourceInfoNum` | `u32` |  |  |
| 0x94 | `mJointIndexOffset` | `u32` |  |  |
| 0x98 | `mUnitGeneratorType` | `u32` |  |  |
| 0x98 | `mUnitMoveType` | `u32` |  |  |
| 0x98 | `mJointShare` | `u32` |  |  |
| 0x98 | `mEffectList0419` | `u32` |  |  |
| 0x98 | `mEffectList161a` | `u32` |  |  |
| 0xa0 | `mpSerialEffect` | `rEffectList*` |  |  |
| 0xa8 | `mUnitGeneratorParamOffset` | `u32` |  |  |
| 0xac | `mUnitMoveParamOffset` | `u32` |  |  |
| 0xb0 | `mUnitJointParamOffset` | `u32` |  |  |
| 0xb4 | `mUnitParamOffset` | `u32` |  |  |

### Nested types

#### `rEffectList::EFL_GENERATOR`

A struct of 192 bytes (0xc0); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `GroupFlag` | `u32` |  |  |
| 0x4 | `MaterialFlag` | `u32` |  |  |
| 0x8 | `GeneratorOptionFlag` | `u32` |  |  |
| 0xc | `ParticleNum` | `u32` |  |  |
| 0xc | `UnitEndType` | `u32` |  |  |
| 0xc | `RandomNoNum` | `u32` |  |  |
| 0x10 | `RandomNo` | `s32[8]` |  |  |
| 0x30 | `AxisType` | `u32` |  |  |
| 0x30 | `LODType` | `u32` |  |  |
| 0x30 | `VibReqType` | `u32` |  |  |
| 0x30 | `VibPad` | `u32` |  |  |
| 0x30 | `VibCamera` | `u32` |  |  |
| 0x34 | `VibPriority` | `u32` |  |  |
| 0x38 | `VibListNo` | `u32` |  |  |
| 0x38 | `VibOptionFlag` | `u32` |  |  |
| 0x3c | `SeReqNo` | `u32` |  |  |
| 0x3c | `SeOptionFlag` | `u32` |  |  |
| 0x40 | `ParticleScale` | `MtRangeF` | 8 |  |
| 0x48 | `SetNum` | `MtRangeU16` | 4 |  |
| 0x4c | `LoopNum` | `MtRangeU16` | 4 |  |
| 0x50 | `SetFrame` | `MtRangeU16` | 4 |  |
| 0x54 | `IntervalFrame` | `MtRangeU16` | 4 |  |
| 0x58 | `SetFrameDist` | `f32` |  |  |
| 0x5c | `IntervalFrameDist` | `f32` |  |  |
| 0x60 | `Range` | `MtRangeF[3]` | 24 |  |
| 0x78 | `RangeType` | `u32` |  |  |
| 0x78 | `RangeDirType` | `u32` |  |  |
| 0x78 | `RangeOptionFlag` | `u32` |  |  |
| 0x78 | `RangeDisperseType` | `u32` |  |  |
| 0x7c | `RangeStripType` | `u32` |  |  |
| 0x7c | `RangeStripFlag` | `u32` |  |  |
| 0x7c | `RangeStripPartsNo` | `u32` |  |  |
| 0x80 | `RangeDirBlendRate` | `MtRangeF` | 8 |  |
| 0x88 | `RangeScaleX` | `MtRangeF` | 8 |  |
| 0x90 | `RangeScaleY` | `MtRangeF` | 8 |  |
| 0x98 | `RangeScaleZ` | `MtRangeF` | 8 |  |
| 0xa0 | `RangeDivideNum` | `u32` |  |  |
| 0xa0 | `BoundaryFlag` | `u32` |  |  |
| 0xa0 | `Generator04a2` | `u32` |  |  |
| 0xa0 | `Generator08a3` | `u32` |  |  |
| 0xa4 | `RangeCollisionDist` | `f32` |  |  |
| 0xa8 | `RangeCollCorrectDist` | `f32` |  |  |
| 0xac | `RevivalFrame` | `MtRangeU16` | 4 |  |
| 0xb0 | `SetNumCorrectCoef` | `f32` |  |  |
| 0xb4 | `KeyframeSetNumParamOffset` | `u32` |  |  |
| 0xb4 | `KeyframeRangeParamOffset` | `u32` |  |  |
| 0xb8 | `RangeStripPathOffset` | `u32` |  |  |
| 0xb8 | `ExtVibrationPathOffset` | `u32` |  |  |
| 0xbc | `SoundRequestPathOffset` | `u32` |  |  |
| 0xbc | `BoundaryParamOffset` | `u32` |  |  |

#### `rEffectList::EFL_MOVE_COMMON`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `MoveOptionFlag` | `u32` |  |  |
| 0x4 | `ForceType` | `u32` |  |  |
| 0x4 | `RotAxisType` | `u32` |  |  |
| 0x4 | `RotOrder` | `u32` |  |  |
| 0x4 | `CollParamOffset` | `u32` |  |  |
| 0x8 | `ForceRate` | `MtRangeF` | 8 |  |

#### `rEffectList::EFL_PARTICLE_COMMON`

A struct of 64 bytes (0x40); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `DrawMode` | `u32` |  |  |
| 0x0 | `EntryType` | `u32` |  |  |
| 0x0 | `CullingFlag` | `u32` |  |  |
| 0x0 | `BlendState` | `u32` |  |  |
| 0x4 | `ParticleOptionFlag` | `u32` |  |  |
| 0x8 | `LightGroupFlag` | `u32` |  |  |
| 0xc | `Zofs` | `s32` |  |  |
| 0x10 | `OtDepthBias` | `f32` |  |  |
| 0x14 | `FixOtDepth` | `u32` |  |  |
| 0x14 | `VolumeBlendRate` | `u32` |  |  |
| 0x14 | `VolumeBlendRateRange` | `u32` |  |  |
| 0x18 | `ColorCorrectType` | `u32` |  |  |
| 0x18 | `GpuParticleType` | `u32` |  |  |
| 0x18 | `ShadeLightType` | `u32` |  |  |
| 0x18 | `ShaderType` | `u32` |  |  |
| 0x18 | `SynchroUnitFlag` | `u32` |  |  |
| 0x18 | `OtDepthBiasFlag` | `u32` |  |  |
| 0x18 | `SynchroUnitLimitFlag` | `u32` |  |  |
| 0x18 | `PScaleAdaptedFlag` | `u32` |  |  |
| 0x18 | `PCommon041a` | `u32` |  |  |
| 0x18 | `RotOptionFlag` | `u32` |  |  |
| 0x1c | `ScaleAddCoef` | `f32` |  |  |
| 0x20 | `Intensity` | `MtRangeF` | 8 |  |
| 0x28 | `Scale` | `MtRangeF` | 8 |  |
| 0x30 | `ScaleAdd` | `MtRangeF` | 8 |  |
| 0x38 | `KeyframeIntensityParamOffset` | `u32` |  |  |
| 0x38 | `KeyframeScaleParamOffset` | `u32` |  |  |
| 0x3c | `LevelCorrectionParamOffset` | `u32` |  |  |
| 0x3c | `CullingParamOffset` | `u32` |  |  |

#### `rEffectList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectList::ResourceInfo`

A class of 120 bytes (0x78); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mStatus` | `u32` |  |  |
| 0x4 | `mTrait` | `u32` |  |  |
| 0x8 | `mpTexture` | `rTexture* [3]` |  |  |
| 0x20 | `mpAnim` | `rEffectAnim*` |  |  |
| 0x28 | `mpModel` | `rModel*` |  |  |
| 0x30 | `mpRangeStrip` | `rEffectStrip*` |  |  |
| 0x38 | `mpPathStrip` | `rEffectStrip*` |  |  |
| 0x40 | `mpBounceEffect` | `rEffectList*` |  |  |
| 0x48 | `mpFinishEffect` | `rEffectList*` |  |  |
| 0x50 | `mpExtVibration` | `rVibration*` |  |  |
| 0x58 | `mpSoundRequest` | `rSoundRequest*` |  |  |
| 0x60 | `mpForce` | `cResource*` |  |  |
| 0x68 | `mFresnelFactor` | `f32` |  |  |
| 0x6c | `mFresnelBias` | `f32` |  |  |
| 0x70 | `mFresnelExponent` | `f32` |  |  |

### Enums

#### `rEffectList::ADHESION_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ADHESION_OPTION_FLAG_ALWAYS_UPDATE` | 1 |  |

#### `rEffectList::ADHESION_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `ADHESION_TYPE_EXTEND` | 0 |  |
| `ADHESION_TYPE_BEND` | 1 |  |
| `ADHESION_TYPE_NUM` | 2 |  |

#### `rEffectList::BOUNDARY_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `BOUNDARY_SPHERE` | 1 |  |
| `BOUNDARY_AABB` | 2 |  |
| `BOUNDARY_DIST` | 4 |  |

#### `rEffectList::CHAIN_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CHAIN_OPTION_FLAG_NO_MAT_DIR` | 1 |  |
| `CHAIN_OPTION_FLAG_NO_MAT_BDIR` | 2 |  |
| `CHAIN_OPTION_FLAG_REF_RANGE_DIR` | 4 |  |
| `CHAIN_OPTION_FLAG_REF_RANGE_BDIR` | 8 |  |
| `CHAIN_OPTION_FLAG_FORCE_BLEND` | 16 |  |
| `CHAIN_OPTION_FLAG_MUL_MAT_BDIR` | 32 |  |
| `CHAIN_OPTION_FLAG_STRETCH` | 64 |  |
| `CHAIN_OPTION_FLAG_CLOTH_EXCL_MASK` | 64 |  |

#### `rEffectList::CLOTH_CURVE_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CLOTH_CURVE_OPTION_FLAG_LENGTH_RATIO` | 1 |  |
| `CLOTH_CURVE_OPTION_FLAG_VAMP_CURVE` | 256 |  |
| `CLOTH_CURVE_OPTION_FLAG_VAMP_CORRECT` | 512 |  |
| `CLOTH_CURVE_OPTION_FLAG_VAMP_INIT` | 1024 |  |

#### `rEffectList::CLOTH_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CLOTH_OPTION_FLAG_ORD_CONST_OFF` | 1 |  |
| `CLOTH_OPTION_FLAG_REV_CONST_OFF` | 2 |  |
| `CLOTH_OPTION_FLAG_DIST_CONV` | 4 |  |
| `CLOTH_OPTION_FLAG_CURVE_RATIO_MODE` | 8 |  |
| `CLOTH_OPTION_FLAG_CONST_OFF` | 3 |  |

#### `rEffectList::CLOTH_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CLOTH_TYPE_CHAIN` | 0 |  |
| `CLOTH_TYPE_CURVE` | 1 |  |
| `CLOTH_TYPE_ZIGZAG` | 2 |  |
| `CLOTH_TYPE_STRAIGHT` | 3 |  |
| `CLOTH_TYPE_NUM` | 4 |  |

#### `rEffectList::CLOTH_WAVE_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CLOTH_WAVE_FLAG_CHAIN` | 1 |  |
| `CLOTH_WAVE_FLAG_VERTEX` | 2 |  |
| `CLOTH_WAVE_FLAG_ACTIVE` | 3 |  |

#### `rEffectList::COLL_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `COLL_FLAG_FIN_ANIM_STOP` | 1 |  |
| `COLL_FLAG_FIN_ROT_STOP` | 2 |  |
| `COLL_FLAG_FIN_KEEP_HOLD_OFF` | 4 |  |
| `COLL_FLAG_PATH_CANCEL` | 8 |  |
| `COLL_FLAG_SPHERE_CORRECT` | 16 |  |
| `COLL_FLAG_ROT_ATTENUATE` | 32 |  |
| `COLL_FLAG_LITE` | 64 |  |

#### `rEffectList::CULLING_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CULLING_FLAG_ON` | 1 |  |
| `CULLING_FLAG_OCCLUSION` | 2 |  |
| `CULLING_FLAG_PARTICLE` | 4 |  |
| `CULLING_FLAG_GENERATOR` | 64 |  |
| `CULLING_FLAG_ANGLE` | 128 |  |

#### `rEffectList::CULLING_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `CULLING_OPTION_FLAG_BOTH_DIR` | 1 |  |
| `CULLING_OPTION_FLAG_ANGLE_OVERLAP` | 4096 |  |
| `CULLING_OPTION_FLAG_DIST` | 8192 |  |
| `CULLING_OPTION_FLAG_NEAR_CLIP` | 16384 |  |
| `CULLING_OPTION_FLAG_FAR_CLIP` | 32768 |  |

#### `rEffectList::FILTER_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FILTER_OPTION_FLAG_RATE_COLOR` | 1 |  |
| `FILTER_OPTION_FLAG_RATE_ALPHA` | 2 |  |
| `FILTER_OPTION_FLAG_RATE_WIDTH` | 4 |  |

#### `rEffectList::FORCE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `FORCE_TYPE_NONE` | 0 |  |
| `FORCE_TYPE_BLEND` | 1 |  |
| `FORCE_TYPE_CUSTOM_02` | 2 |  |
| `FORCE_TYPE_CUSTOM_03` | 3 |  |
| `FORCE_TYPE_CUSTOM_04` | 4 |  |
| `FORCE_TYPE_CUSTOM_05` | 5 |  |
| `FORCE_TYPE_CUSTOM_06` | 6 |  |
| `FORCE_TYPE_CUSTOM_07` | 7 |  |
| `FORCE_TYPE_CUSTOM_08` | 8 |  |
| `FORCE_TYPE_CUSTOM_09` | 9 |  |
| `FORCE_TYPE_CUSTOM_0A` | 10 |  |
| `FORCE_TYPE_CUSTOM_0B` | 11 |  |
| `FORCE_TYPE_CUSTOM_0C` | 12 |  |
| `FORCE_TYPE_CUSTOM_0D` | 13 |  |
| `FORCE_TYPE_CUSTOM_0E` | 14 |  |
| `FORCE_TYPE_CUSTOM_0F` | 15 |  |
| `FORCE_TYPE_CUSTOM_10` | 16 |  |
| `FORCE_TYPE_CUSTOM_11` | 17 |  |
| `FORCE_TYPE_CUSTOM_12` | 18 |  |
| `FORCE_TYPE_CUSTOM_13` | 19 |  |
| `FORCE_TYPE_CUSTOM_14` | 20 |  |
| `FORCE_TYPE_CUSTOM_15` | 21 |  |
| `FORCE_TYPE_CUSTOM_16` | 22 |  |
| `FORCE_TYPE_CUSTOM_17` | 23 |  |
| `FORCE_TYPE_CUSTOM_18` | 24 |  |
| `FORCE_TYPE_CUSTOM_19` | 25 |  |
| `FORCE_TYPE_CUSTOM_1A` | 26 |  |
| `FORCE_TYPE_CUSTOM_1B` | 27 |  |
| `FORCE_TYPE_CUSTOM_1C` | 28 |  |
| `FORCE_TYPE_CUSTOM_1D` | 29 |  |
| `FORCE_TYPE_CUSTOM_1E` | 30 |  |
| `FORCE_TYPE_CUSTOM_1F` | 31 |  |
| `FORCE_TYPE_NUM` | 32 |  |

#### `rEffectList::GENERATOR_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `GENERATOR_OPTION_FLAG_SYNCHRO_VANISH` | 1 |  |
| `GENERATOR_OPTION_FLAG_REVIVAL` | 2 |  |
| `GENERATOR_OPTION_FLAG_VOLUME_FIX` | 4 |  |
| `GENERATOR_OPTION_FLAG_DIR_BLEND` | 8 |  |
| `GENERATOR_OPTION_FLAG_KF_SET_NUM_RESET` | 512 |  |
| `GENERATOR_OPTION_FLAG_LIMITED_RESTART` | 4096 |  |
| `GENERATOR_OPTION_FLAG_LIFE_CURVE` | 134217728 |  |

#### `rEffectList::GENERATOR_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `GENERATOR_TYPE_NONE` | 0 |  |
| `GENERATOR_TYPE_SINGLE` | 1 |  |
| `GENERATOR_TYPE_LOOP` | 2 |  |
| `GENERATOR_TYPE_NUM` | 3 |  |

#### `rEffectList::GRASS_WIND_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `GRASS_WIND_TYPE_POINT` | 0 |  |
| `GRASS_WIND_TYPE_DIR` | 1 |  |
| `GRASS_WIND_TYPE_LINE` | 2 |  |
| `GRASS_WIND_TYPE_NUM` | 3 |  |

#### `rEffectList::GR_FILTER_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `GR_FILTER_OPTION_FLAG_POS` | 1 |  |
| `GR_FILTER_OPTION_FLAG_CUTOFF` | 2 |  |
| `GR_FILTER_OPTION_FLAG_RATE_DECAY` | 4 |  |
| `GR_FILTER_OPTION_FLAG_AFTER_GAMMA` | 8 |  |
| `GR_FILTER_OPTION_FLAG_SHADOW` | 16 |  |
| `GR_FILTER_OPTION_FLAG_GRAY` | 32 |  |

#### `rEffectList::JOINT_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `JOINT_OPTION_FLAG_NONE` | 0 |  |
| `JOINT_OPTION_FLAG_BILLBOARD` | 1 |  |
| `JOINT_OPTION_FLAG_BILLBOARD_LOOK` | 2 |  |

#### `rEffectList::LIFE_TYPE`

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

#### `rEffectList::LIGHT_ATTR`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LIGHT_ATTR_SH` | 2 |  |
| `LIGHT_ATTR_PERPIXEL` | 8 |  |
| `LIGHT_ATTR_SIMPLE` | 16 |  |
| `LIGHT_ATTR_ALL` | 26 |  |

#### `rEffectList::LIGHT_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LIGHT_TYPE_POINT` | 0 |  |
| `LIGHT_TYPE_SPOT` | 1 |  |
| `LIGHT_TYPE_NUM` | 2 |  |

#### `rEffectList::LINE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `LINE_TYPE_FOLLOW` | 0 |  |
| `LINE_TYPE_FIX` | 1 |  |
| `LINE_TYPE_FIX_END` | 2 |  |
| `LINE_TYPE_CHAIN` | 3 |  |
| `LINE_TYPE_LENGTH` | 4 |  |
| `LINE_TYPE_CLOTH` | 5 |  |
| `LINE_TYPE_ZIGZAG` | 6 |  |
| `LINE_TYPE_COMMON_07` | 7 |  |
| `LINE_TYPE_CUSTOM_08` | 8 |  |
| `LINE_TYPE_CUSTOM_09` | 9 |  |
| `LINE_TYPE_CUSTOM_0A` | 10 |  |
| `LINE_TYPE_CUSTOM_0B` | 11 |  |
| `LINE_TYPE_CUSTOM_0C` | 12 |  |
| `LINE_TYPE_CUSTOM_0D` | 13 |  |
| `LINE_TYPE_CUSTOM_0E` | 14 |  |
| `LINE_TYPE_CUSTOM_0F` | 15 |  |
| `LINE_TYPE_NUM` | 16 |  |

#### `rEffectList::MODEL_PAT_ANIM_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MODEL_PAT_ANIM_TEX0` | 1 |  |
| `MODEL_PAT_ANIM_TEX1` | 2 |  |
| `MODEL_PAT_ANIM_TEX2` | 4 |  |
| `MODEL_PAT_ANIM_TEX3` | 8 |  |
| `MODEL_PAT_ANIM_KEYFRAME` | 16 |  |
| `MODEL_PAT_ANIM_TEX_ALL` | 15 |  |

#### `rEffectList::MOVE_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MOVE_OPTION_FLAG_COLLISION` | 1 |  |
| `MOVE_OPTION_FLAG_GRAVITY_NO_SCALE` | 2 |  |
| `MOVE_OPTION_FLAG_HIGH_ACCRACY` | 4 |  |
| `MOVE_OPTION_FLAG_ALWAYS_CORRECT` | 8 |  |
| `MOVE_OPTION_FLAG_ROT_LOCAL` | 16 |  |
| `MOVE_OPTION_FLAG_ALWAYS_CORRECT_RELEASE` | 32 |  |
| `MOVE_OPTION_FLAG_LITE_COLLISION` | 64 |  |
| `MOVE_OPTION_FLAG_FAST` | 16777216 |  |
| `MOVE_OPTION_FLAG_COLL_EXCL_MASK` | 65 |  |
| `MOVE_OPTION_FLAG_AC_EXCL_MASK` | 40 |  |
| `MOVE_OPTION_FLAG_NONE_EXCL_MASK` | 62 |  |
| `MOVE_OPTION_FLAG_PATH_EXCL_MASK` | 40 |  |
| `MOVE_OPTION_FLAG_CONST_UPDATE` | 44 |  |

#### `rEffectList::MOVE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `MOVE_TYPE_NONE` | 0 |  |
| `MOVE_TYPE_ADD` | 1 |  |
| `MOVE_TYPE_MUL` | 2 |  |
| `MOVE_TYPE_PATH_STRIP` | 3 |  |
| `MOVE_TYPE_PATH_CHAIN` | 4 |  |
| `MOVE_TYPE_PATH_KEYFRAME` | 5 |  |
| `MOVE_TYPE_PATH_LINE` | 6 |  |
| `MOVE_TYPE_CUSTOM` | 7 |  |
| `MOVE_TYPE_SPIN` | 8 |  |
| `MOVE_TYPE_NUM` | 9 |  |
| `MOVE_TYPE_ADD_FAST` | 9 |  |
| `MOVE_TYPE_MUL_FAST` | 10 |  |
| `MOVE_TYPE_SPIN_FAST` | 11 |  |

#### `rEffectList::NODE_INP_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `NODE_INP_TYPE_BEZIER` | 0 |  |
| `NODE_INP_TYPE_SPLINE` | 1 |  |
| `NODE_INP_TYPE_NUM` | 2 |  |

#### `rEffectList::NODE_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `NODE_OPTION_FLAG_LOOP_START` | 1 |  |
| `NODE_OPTION_FLAG_PAT_NO_INP` | 2 |  |

#### `rEffectList::NODE_RANGE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `NODE_RANGE_TYPE_BOX` | 0 |  |
| `NODE_RANGE_TYPE_SPHERE` | 1 |  |
| `NODE_RANGE_TYPE_NUM` | 2 |  |

#### `rEffectList::NORM_ATTENUATE_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `NORM_ATTENUATE_FLAG_ON` | 1 |  |
| `NORM_ATTENUATE_FLAG_HIDDEN` | 2 |  |
| `NORM_ATTENUATE_FLAG_REVERSE` | 4 |  |

#### `rEffectList::PARTICLE_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PARTICLE_OPTION_FLAG_OT_DEPTH` | 1 |  |
| `PARTICLE_OPTION_FLAG_OT_FIX` | 2 |  |
| `PARTICLE_OPTION_FLAG_DEPTH_BLEND` | 4 |  |
| `PARTICLE_OPTION_FLAG_INV_VOLUME` | 8 |  |
| `PARTICLE_OPTION_FLAG_ALPHA_BLUR` | 16 |  |
| `PARTICLE_OPTION_FLAG_NO_REDUCTION` | 32 |  |
| `PARTICLE_OPTION_FLAG_NO_CLIP` | 64 |  |
| `PARTICLE_OPTION_FLAG_NO_ZTEST` | 128 |  |
| `PARTICLE_OPTION_FLAG_OT_UNIT` | 256 |  |
| `PARTICLE_OPTION_FLAG_WMAT_SCALE` | 512 |  |
| `PARTICLE_OPTION_FLAG_PARALLAX` | 1024 |  |
| `PARTICLE_OPTION_FLAG_DEPTH_VOLUME` | 2048 |  |
| `PARTICLE_OPTION_FLAG_NO_FOG` | 4096 |  |
| `PARTICLE_OPTION_FLAG_NO_TONEMAP` | 8192 |  |
| `PARTICLE_OPTION_FLAG_BLUR` | 16384 |  |
| `PARTICLE_OPTION_FLAG_MODEL_ALPHATEST` | 32768 |  |
| `PARTICLE_OPTION_FLAG_PAT_CENTER` | 65536 |  |
| `PARTICLE_OPTION_FLAG_EXT_LINE_POS` | 131072 |  |
| `PARTICLE_OPTION_FLAG_MDLSCL_AFTER` | 262144 |  |
| `PARTICLE_OPTION_FLAG_EDGE_ALPHA_OFF` | 524288 |  |
| `PARTICLE_OPTION_FLAG_ROT_LOCAL` | 1048576 |  |
| `PARTICLE_OPTION_FLAG_ROT_INIT` | 2097152 |  |
| `PARTICLE_OPTION_FLAG_BACKFACE_CULLING` | 4194304 |  |
| `PARTICLE_OPTION_FLAG_BOTHFACE_DRAW` | 8388608 |  |
| `PARTICLE_OPTION_FLAG_MODEL_REFRACT` | 16777216 |  |
| `PARTICLE_OPTION_FLAG_MODEL_UV_REFRACT` | 33554432 |  |
| `PARTICLE_OPTION_FLAG_ZWRITE` | 67108864 |  |
| `PARTICLE_OPTION_FLAG_DEPTH_COMPARE` | 134217728 |  |
| `PARTICLE_OPTION_FLAG_DISTORTION` | 268435456 |  |
| `PARTICLE_OPTION_FLAG_ZBLUR` | 536870912 |  |
| `PARTICLE_OPTION_FLAG_SECTION_ZBLUR` | 1073741824 |  |
| `PARTICLE_OPTION_FLAG_POINT_FILTER` | -2147483648 |  |
| `PARTICLE_OPTION_FLAG_STANDARD_MASK` | -67076097 |  |
| `PARTICLE_OPTION_FLAG_ADDITIONAL_MASK` | 67076096 |  |
| `PARTICLE_OPTION_FLAG_ROT_MASK` | 3407872 |  |
| `PARTICLE_OPTION_FLAG_BILLBOARD_MASK` | 65536 |  |
| `PARTICLE_OPTION_FLAG_LINE_MASK` | 131072 |  |
| `PARTICLE_OPTION_FLAG_POLYGON_MASK` | 15990784 |  |
| `PARTICLE_OPTION_FLAG_MODEL_MASK` | 53772288 |  |
| `PARTICLE_OPTION_FLAG_PRIM_MODEL_MASK` | 16515072 |  |
| `PARTICLE_OPTION_FLAG_MODEL_UNIT_MASK` | 3408384 |  |
| `PARTICLE_OPTION_FLAG_MODEL_EXCL_MASK` | 1879049216 |  |
| `PARTICLE_OPTION_FLAG_NOTEX_EXCL_MASK` | 268454928 |  |
| `PARTICLE_OPTION_FLAG_GPU_EXCL_MASK` | 402672665 |  |
| `PARTICLE_OPTION_FLAG_OT_EXCL_MASK` | 259 |  |
| `PARTICLE_OPTION_FLAG_VL_EXCL_MASK` | 1929399320 |  |
| `PARTICLE_OPTION_FLAG_LITE_EXCL_MASK` | 2064403500 |  |

#### `rEffectList::PARTICLE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PARTICLE_TYPE_BILLBOARD` | 0 |  |
| `PARTICLE_TYPE_POLYLINE` | 1 |  |
| `PARTICLE_TYPE_POLYGON` | 2 |  |
| `PARTICLE_TYPE_TEXLINE` | 3 |  |
| `PARTICLE_TYPE_LINE` | 4 |  |
| `PARTICLE_TYPE_MODEL` | 5 |  |
| `PARTICLE_TYPE_PRIM_MODEL` | 6 |  |
| `PARTICLE_TYPE_LENS_FLARE` | 7 |  |
| `PARTICLE_TYPE_MASS_BILLBOARD` | 8 |  |
| `PARTICLE_TYPE_FILTER` | 9 |  |
| `PARTICLE_TYPE_LIGHT` | 10 |  |
| `PARTICLE_TYPE_HIT` | 11 |  |
| `PARTICLE_TYPE_CLOTH_POLYLINE` | 12 |  |
| `PARTICLE_TYPE_CLOTH_TEXLINE` | 13 |  |
| `PARTICLE_TYPE_CLOTH_LINE` | 14 |  |
| `PARTICLE_TYPE_POLYGON_STRIP` | 15 |  |
| `PARTICLE_TYPE_CUSTOM` | 16 |  |
| `PARTICLE_TYPE_CLOTH_POLYGON` | 17 |  |
| `PARTICLE_TYPE_ADHESION` | 18 |  |
| `PARTICLE_TYPE_BILLBOARD_STRIP` | 19 |  |
| `PARTICLE_TYPE_SIZE_BILLBOARD` | 20 |  |
| `PARTICLE_TYPE_LIGHT_SHAFT` | 21 |  |
| `PARTICLE_TYPE_POINT` | 22 |  |
| `PARTICLE_TYPE_AXIS_POLYGON` | 23 |  |
| `PARTICLE_TYPE_FORCE` | 24 |  |
| `PARTICLE_TYPE_NODE_BILLBOARD` | 25 |  |
| `PARTICLE_TYPE_TRAIL` | 26 |  |
| `PARTICLE_TYPE_NUM` | 27 |  |

#### `rEffectList::PATH_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PATH_OPTION_FLAG_RELEASE_PATH_END` | 1 |  |
| `PATH_OPTION_FLAG_KILL_PATH_END` | 2 |  |
| `PATH_OPTION_FLAG_KEEP_HOLD_OFF_PATH_END` | 4 |  |
| `PATH_OPTION_FLAG_REACH` | 8 |  |
| `PATH_OPTION_FLAG_REACH_REVERSE` | 16 |  |
| `PATH_OPTION_FLAG_REACH_CONTROL` | 24 |  |
| `PATH_OPTION_FLAG_PATH_END_EXCL_MASK` | 3 |  |
| `PATH_OPTION_FLAG_REACH_EXCL_MASK` | 24 |  |

#### `rEffectList::PATH_RELEASE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PATH_RELEASE_TYPE_NONE` | 0 |  |
| `PATH_RELEASE_TYPE_WORK_SPEED` | 1 |  |
| `PATH_RELEASE_TYPE_PATH_SPEED` | 2 |  |
| `PATH_RELEASE_TYPE_NUM` | 3 |  |

#### `rEffectList::PRIM_MODEL_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PRIM_MODEL_TYPE_RING` | 0 |  |
| `PRIM_MODEL_TYPE_TEX_RING` | 1 |  |
| `PRIM_MODEL_TYPE_SPHERE` | 2 |  |
| `PRIM_MODEL_TYPE_TEX_SPHERE` | 3 |  |
| `PRIM_MODEL_TYPE_GRID` | 4 |  |
| `PRIM_MODEL_TYPE_TEX_GRID` | 5 |  |
| `PRIM_MODEL_TYPE_NUM` | 6 |  |

#### `rEffectList::PRIM_ROT_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `PRIM_ROT_OPTION_FLAG_ADD_RANDOM_REVERSE` | 1 |  |
| `PRIM_ROT_OPTION_FLAG_TURN_SUBPOS` | 2 |  |
| `PRIM_ROT_OPTION_FLAG_ADJUST_SUBPOS_DIST` | 4 |  |
| `PRIM_ROT_OPTION_FLAG_ADD` | 128 |  |
| `PRIM_ROT_OPTION_FLAG_MODEL_EXCL_MASK` | 4 |  |

#### `rEffectList::RANGE_DIR_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RANGE_DIR_TYPE_NONE` | 0 |  |
| `RANGE_DIR_TYPE_DIFFUSE` | 1 |  |
| `RANGE_DIR_TYPE_CONVERGE` | 2 |  |
| `RANGE_DIR_TYPE_UNIT` | 3 |  |
| `RANGE_DIR_TYPE_NUM` | 4 |  |

#### `rEffectList::RANGE_DISPERSE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RANGE_DISPERSE_TYPE_NONE` | 0 |  |
| `RANGE_DISPERSE_TYPE_OLD` | 1 |  |
| `RANGE_DISPERSE_TYPE_SUB` | 2 |  |
| `RANGE_DISPERSE_TYPE_NUM` | 3 |  |

#### `rEffectList::RANGE_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RANGE_OPTION_FLAG_EACH_FRAME` | 1 |  |
| `RANGE_OPTION_FLAG_COLLISION` | 16 |  |
| `RANGE_OPTION_FLAG_COLL_NORM` | 32 |  |

#### `rEffectList::RANGE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RANGE_TYPE_NONE` | 0 |  |
| `RANGE_TYPE_X_BOX` | 1 |  |
| `RANGE_TYPE_Y_BOX` | 2 |  |
| `RANGE_TYPE_Z_BOX` | 3 |  |
| `RANGE_TYPE_X_CYLINDER` | 4 |  |
| `RANGE_TYPE_Y_CYLINDER` | 5 |  |
| `RANGE_TYPE_Z_CYLINDER` | 6 |  |
| `RANGE_TYPE_SPHERE` | 7 |  |
| `RANGE_TYPE_HEMISPHERE` | 8 |  |
| `RANGE_TYPE_NUM` | 9 |  |

#### `rEffectList::REACTION_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `REACTION_TYPE_NONE` | 0 |  |
| `REACTION_TYPE_CUSTOM_01` | 1 |  |
| `REACTION_TYPE_CUSTOM_02` | 2 |  |
| `REACTION_TYPE_CUSTOM_03` | 3 |  |
| `REACTION_TYPE_CUSTOM_04` | 4 |  |
| `REACTION_TYPE_CUSTOM_05` | 5 |  |
| `REACTION_TYPE_CUSTOM_06` | 6 |  |
| `REACTION_TYPE_CUSTOM_07` | 7 |  |
| `REACTION_TYPE_CUSTOM_08` | 8 |  |
| `REACTION_TYPE_CUSTOM_09` | 9 |  |
| `REACTION_TYPE_CUSTOM_0A` | 10 |  |
| `REACTION_TYPE_CUSTOM_0B` | 11 |  |
| `REACTION_TYPE_CUSTOM_0C` | 12 |  |
| `REACTION_TYPE_CUSTOM_0D` | 13 |  |
| `REACTION_TYPE_CUSTOM_0E` | 14 |  |
| `REACTION_TYPE_CUSTOM_0F` | 15 |  |
| `REACTION_TYPE_NUM` | 16 |  |

#### `rEffectList::RELATION_SCALE_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RELATION_SCALE_TYPE_FULL` | 0 |  |
| `RELATION_SCALE_TYPE_OFS` | 1 |  |
| `RELATION_SCALE_TYPE_NONE` | 2 |  |
| `RELATION_SCALE_TYPE_NUM` | 3 |  |

#### `rEffectList::RELATION_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `RELATION_TYPE_FULL` | 0 |  |
| `RELATION_TYPE_ROT` | 1 |  |
| `RELATION_TYPE_POS` | 2 |  |
| `RELATION_TYPE_NONE` | 3 |  |
| `RELATION_TYPE_FULL_NO_WMAT_SCALE` | 4 |  |
| `RELATION_TYPE_ROT_NO_WMAT_SCALE` | 5 |  |
| `RELATION_TYPE_POS_NO_WMAT_SCALE` | 6 |  |
| `RELATION_TYPE_INVALID` | 7 |  |
| `RELATION_TYPE_NUM` | 8 |  |

#### `rEffectList::ResourceInfo::STATUS`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `STATUS_TEX_CREATE_FAILED` | 1 |  |
| `STATUS_TEX0_CREATE_FAILED` | 1 |  |
| `STATUS_TEX1_CREATE_FAILED` | 2 |  |
| `STATUS_TEX2_CREATE_FAILED` | 4 |  |
| `STATUS_EAN_CREATE_FAILED` | 8 |  |
| `STATUS_MOD_CREATE_FAILED` | 16 |  |
| `STATUS_R_EFS_CREATE_FAILED` | 32 |  |
| `STATUS_P_EFS_CREATE_FAILED` | 64 |  |
| `STATUS_B_EFL_CREATE_FAILED` | 128 |  |
| `STATUS_F_EFL_CREATE_FAILED` | 256 |  |
| `STATUS_E_VIB_CREATE_FAILED` | 512 |  |
| `STATUS_SRQ_CREATE_FAILED` | 1024 |  |
| `STATUS_FRC_CREATE_FAILED` | 2048 |  |
| `STATUS_NO_EAN_CREATE` | 4096 |  |
| `STATUS_NO_MOD_CREATE` | 8192 |  |
| `STATUS_NO_P_EFS_CREATE` | 16384 |  |
| `STATUS_NO_FRC_CREATE` | 32768 |  |
| `STATUS_NO_TEX_CREATE` | 65536 |  |
| `STATUS_ERROR` | 1048575 |  |
| `STATUS_RTX_CREATE` | 16777216 |  |
| `STATUS_RTX0_CREATE` | 16777216 |  |
| `STATUS_RTX1_CREATE` | 33554432 |  |
| `STATUS_RTX2_CREATE` | 67108864 |  |
| `STATUS_PTX_CREATE` | 268435456 |  |
| `STATUS_PTX0_CREATE` | 268435456 |  |
| `STATUS_PTX1_CREATE` | 536870912 |  |
| `STATUS_PTX2_CREATE` | 1073741824 |  |

#### `rEffectList::SERIAL_EFC_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SERIAL_EFC_OPTION_FLAG_PARENT_CANCEL` | 1 |  |

#### `rEffectList::SERIAL_EFC_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SERIAL_EFC_TYPE_NONE` | 0 |  |
| `SERIAL_EFC_TYPE_FINISH` | 1 |  |
| `SERIAL_EFC_TYPE_KEEP_HOLD_OFF` | 2 |  |
| `SERIAL_EFC_TYPE_WAIT_FRAME` | 3 |  |
| `SERIAL_EFC_TYPE_NUM` | 4 |  |

#### `rEffectList::SE_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SE_OPTION_FLAG_FOLLOW_OFF` | 1 |  |
| `SE_OPTION_FLAG_SYNCHRO_KEY_OFF` | 2 |  |

#### `rEffectList::SPHERE_PROJ_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SPHERE_PROJ_TYPE_SPHERE` | 0 |  |
| `SPHERE_PROJ_TYPE_XZ_PLANE` | 1 |  |
| `SPHERE_PROJ_TYPE_NUM` | 2 |  |

#### `rEffectList::TEX`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TEX_BM` | 0 |  |
| `TEX_NM` | 1 |  |
| `TEX_MM` | 2 |  |
| `MAX_TEX` | 3 |  |

#### `rEffectList::UNIT_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `UNIT_OPTION_FLAG_DRAW_VIEW` | 1 |  |
| `UNIT_OPTION_FLAG_BOUNDARY_TYPE` | 2 |  |
| `UNIT_OPTION_FLAG_BOUNDARY` | 4 |  |
| `UNIT_OPTION_FLAG_JOINT_FIX` | 8 |  |
| `UNIT_OPTION_FLAG_COLOR_CONTROL` | 16 |  |
| `UNIT_OPTION_FLAG_BOUNDARY_LOCAL_SCALE` | 32 |  |
| `UNIT_OPTION_FLAG_PARAM_ENABLE` | 63 |  |

#### `rEffectList::VIB_OPTION_FLAG`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `VIB_OPTION_FLAG_SYNCHRO_STOP` | 1 |  |

#### `rEffectList::VIB_REQ_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `VIB_REQ_TYPE_NONE` | 0 |  |
| `VIB_REQ_TYPE_DEFAULT` | 1 |  |
| `VIB_REQ_TYPE_VIEWPORT_POS` | 2 |  |
| `VIB_REQ_TYPE_VIEWPORT_PARENT` | 3 |  |
| `VIB_REQ_TYPE_NUM` | 4 |  |

### Other resources it names

- [`rEffectAnim`](rEffectAnim.md)
- `rEffectList`
- [`rEffectStrip`](rEffectStrip.md)
- [`rModel`](../model-and-mesh/rModel.md)
- [`rSoundRequest`](../sound/rSoundRequest.md)
- [`rTexture`](../texture-and-material/rTexture.md)
- [`rVibration`](rVibration.md)

### Readers

- `cParticleGenerator::setCollEffect` (`shared/cParticleGenerator.cpp`)
- `rEffectProvider::EffectElement::setEffectList` (`shared/rEffectProvider.cpp`)
- `rEffectProvider::load` (`shared/rEffectProvider.cpp`)
- `rEffectProvider::save` (`shared/rEffectProvider.cpp`)
- `sEffectExt::setEffectConst` (`shared/sEffectExt.cpp`)
- `sEffectExt::setEffectStayDir` (`shared/sEffectExt.cpp`)
- `sEffectExt::setEffectStayQuat` (`shared/sEffectExt.cpp`)
- `sEffectExt::setEffectSubstance_setEffect` (`shared/sEffectExt.cpp`)
- `uBaseEffect::getName` (`shared/uBaseEffect.cpp`)
- `uBaseEffect::getPrimAttribute` (`shared/uBaseEffect.cpp`)
- `uBaseEffect::setEffectList` (`shared/uBaseEffect.cpp`)
- `uEffect::setEffectList` (`shared/uEffect.cpp`)
- `uEffect::setParam` (`shared/uEffect.cpp`)
- `uEffect::setResourceParam` (`shared/uEffect.cpp`)
- `uEffectEmitter::getEffectList` (`shared/uEffectEmitter.cpp`)
- `uEffectEmitter::setEffectList` (`shared/uEffectEmitter.cpp`)
- `uSimpleEffect::setEffectList` (`shared/uSimpleEffect.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

## References

rEffectList has 12 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rEffectAnim](rEffectAnim.md) | member `ResourceInfo::mpAnim` at 0x20; 161 paths in 23 of 24 sampled files |
| loads | [rTexture](../texture-and-material/rTexture.md), [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md) | member `ResourceInfo::mpTexture[3]` at 0x8; 162 paths |
| loads | [rModel](../model-and-mesh/rModel.md), [rMaterial](../texture-and-material/rMaterial.md) | member `ResourceInfo::mpModel` at 0x28; 52 paths in 12 of 24 |
| loads | [rEffectStrip](rEffectStrip.md) | member `ResourceInfo::mpRangeStrip` at 0x30 |
| loads | [rVibration](rVibration.md) | member `ResourceInfo::mpExtVibration` at 0x50 |
| loads | [rSoundRequest](../sound/rSoundRequest.md) | member `ResourceInfo::mpSoundRequest` at 0x58 |
| loads | [rGrassWind](rGrassWind.md) | load-call in `createParticleResources`; 186 inner loads |
| loads | rEffectList (itself) | load-call in `setupResourceInfo`; 1,163 inner loads |
| held by | [rEffectProvider](rEffectProvider.md) | member `EffectElement::mpEffectList[8]` at 0x8; 442 paths in 24 of 24 sampled files |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md), [rStageInfo](../stage-and-map/rStageInfo.md) | inner resources (715 and 765 loads); 10 DTI ids in a scheduler file |
| held by | [rArchive](../../formats/archive.md) | entries such as `Human.arc` and the enemies' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/efl/cm/cm000/l_cm001_53.efl` | 1,616 | `EM/EM010100/effect/efl/cm/cm000` |
| `nativePC/rom/SHL/SHL_job03_GR5/effect/efl/pl/pl0003/l_pl0003_06.efl` | 12,896 | `SHL/SHL_job03_GR5/effect/efl/pl/pl0003` |
| `Human.arc:effect\efl\cm\cm000\l_cm006_02` | 1,176 packed, 8,672 unpacked | `nativePC/rom` |
