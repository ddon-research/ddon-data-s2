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
| [Base chain](../../glossary.md#base-chain) | `rEffectList : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | [`recompilation/src/XFramework/rEffectList.h`](/recompilation/src/XFramework/rEffectList.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 17,181 loose files; 17,181 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 17,181 of 17,181 files |
| Save | own 17,181 of 17,181 |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rEffectList::load` (0x11f3930, a [recorded body](../../glossary.md#recorded-body)) reads the whole file into a temporary buffer and checks its 48-byte `EFL_HEADER`:

1. `Magic` must be 0x4c4645 (`EFL\0`) and `Version` 0x20120306.
2. From the header: `mBaseFps`, `mListNum`, `mJointNum`, `mUnitGeneratorType`, `mUnitMoveType`, `mJointShare`, and the offsets `mUnitGeneratorParamOffset`, `mUnitMoveParamOffset`, `mUnitJointParamOffset`, `mUnitParamOffset`; `mJointIndexOffset` is `ListNum * 16`.
3. `allocMemory(ParamBuffSize)` makes `mpParamBuff`, and the data after the header is copied into it.
4. `setupResourceInfo` (0x11f3c90) creates the resources each unit names. Per `ResourceInfo`: `createTexture` (0x11f3450) fills `mpTexture[3]` ([rTexture](../texture-and-material/rTexture.md) or [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md)); `createParticleResources` (0x11f2fa0) fills `mpAnim` and `mpModel` and creates grass-wind resources; `createGeneratorResources` (0x11f2e90) fills `mpRangeStrip`, `mpExtVibration` and `mpSoundRequest`. A unit can also name another effect list.

`rEffectList::save` (0x11f3e80, an [approximate body](../../glossary.md#approximate-body)) clears a 48-byte header, fills it from the same members, appends `mpParamBuff`, and succeeds when every byte is written.

### The file's header

The class keeps none of the header whole: `load` checks it and copies its values into the members the *Meaning* column names. Offsets, types and sizes are [DWARF](../../glossary.md#dwarf)'s.

#### `rEffectList::EFL_HEADER`

A struct of 48 bytes (0x30); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `Magic` | `u32` |  | 0x4c4645, `EFL\0`; the load checks it. |
| 0x4 | `Version` | `u32` |  | 0x20120306; the load checks it. |
| 0x8 | `ParamBuffSize` | `u32` |  | The size of the parameter block after the header; `allocMemory` makes `mpParamBuff` of that size and keeps it in `mParamBuffSize`. |
| 0xc | `BaseFps` | `f32` |  | Kept in `mBaseFps`. |
| 0x10, bit 0 | `ListNum` | `u32 : 16` | 16 bits | Kept in `mListNum`; `mJointIndexOffset` is `ListNum * 16`. |
| 0x10, bit 16 | `JointNum` | `u32 : 16` | 16 bits | Kept in `mJointNum`. |
| 0x14, bit 0 | `UnitGeneratorType` | `u32 : 4` | 4 bits | Kept in `mUnitGeneratorType`. |
| 0x14, bit 4 | `UnitMoveType` | `u32 : 4` | 4 bits | Kept in `mUnitMoveType`. |
| 0x14, bit 8 | `JointShare` | `u32 : 4` | 4 bits | Kept in `mJointShare`. |
| 0x14, bit 12 | `EFLHeader0415` | `u32 : 4` | 4 bits | Unnamed bits; the load does not keep them. |
| 0x14, bit 16 | `EFLHeader1616` | `u32 : 16` | 16 bits | Unnamed bits; the load does not keep them. |
| 0x18 | `EFLHeader3218` | `u32` |  | An unnamed word; the load does not keep it. |
| 0x1c | `EFLHeader321c` | `u32` |  | An unnamed word; the load does not keep it. |
| 0x20 | `UnitGeneratorParamOffset` | `u32` |  | Kept in `mUnitGeneratorParamOffset`. |
| 0x24 | `UnitMoveParamOffset` | `u32` |  | Kept in `mUnitMoveParamOffset`. |
| 0x28 | `UnitJointParamOffset` | `u32` |  | Kept in `mUnitJointParamOffset`. |
| 0x2c | `UnitParamOffset` | `u32` |  | Kept in `mUnitParamOffset`. |

## Data model

An effect list is one visual effect, such as a spark, a trail of dust or a spell's glow. Its file is a header and one parameter block, and the block holds units: each unit a generator that sets particles (how many, how often, in what shape of range), a mover that moves them, and the particle's own settings (how it is drawn, blended, lit, coloured and scaled), with key-frame curves for values that change over the particle's life. Each unit also names the resources it needs, which the load creates: textures, a texture animation ([rEffectAnim](rEffectAnim.md)), a model, a strip ([rEffectStrip](rEffectStrip.md)), a vibration ([rVibration](rVibration.md)), a sound request, a grass wind ([rGrassWind](rGrassWind.md)) and other effect lists for a bounce or an end. [Visual effects](../../../explanation/resources/effects.md) explains the layers. 17,181 files, the most numerous of the effect classes.

<!-- data-model:generated begin -->
The classes `rEffectList` holds its data in: 5 types with 100 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEffectList.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rEffectList::EFL_GENERATOR` | The settings of a unit's generator: how many particles it sets, how often and in what shape of range, and the vibration, sound and strips it plays. *(inferred: the names)* |  | 50 |
| `rEffectList::EFL_MOVE_COMMON` | The settings every particle mover shares: force, rotation and collision. *(inferred: the names)* |  | 6 |
| `rEffectList::EFL_PARTICLE_COMMON` | The settings every particle shares: how it is drawn, blended, lit, coloured and scaled. *(inferred: the names)* |  | 29 |
| `rEffectList::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rEffectList`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mBaseFps` | `f32` |  | The frame rate the effect's frame counts are given in, from the header. |
| 0x78 | `mpParamBuff` | `u8*` |  | The parameter block after the header, made by `allocMemory`; the unit records live in it. |
| 0x80 | `mParamBuffSize` | `u32` |  | Its size, the header's `ParamBuffSize`. |
| 0x88 | `mResourceInfo` | `rEffectList::ResourceInfo*` |  | *Not in the file:* one `ResourceInfo` per unit, the resources it uses, which `setupResourceInfo` builds after the load. |
| 0x90, bit 0 | `mListNum` | `u32 : 16` | 16 bits | The number of units, a bit-field of the word at 0x90. |
| 0x90, bit 16 | `mJointNum` | `u32 : 16` | 16 bits | The number of joints the effect follows, a bit-field of the same word. |
| 0x94, bit 0 | `mResourceInfoNum` | `u32 : 16` | 16 bits | *Not in the file:* the number of `ResourceInfo` entries, `mListNum` plus one when the effect has a generator, computed by `setupResourceInfo`. |
| 0x94, bit 16 | `mJointIndexOffset` | `u32 : 16` | 16 bits | *Not in the file:* where the joint indices start in the block, computed by the load as `ListNum * 16`. |
| 0x98, bit 0 | `mUnitGeneratorType` | `u32 : 4` | 4 bits | The kind of generator each unit uses, a bit-field from the header. *(inferred: the name)* |
| 0x98, bit 4 | `mUnitMoveType` | `u32 : 4` | 4 bits | The kind of mover. *(inferred: the name)* |
| 0x98, bit 8 | `mJointShare` | `u32 : 4` | 4 bits | Whether the units share joints. *(inferred: the name)* |
| 0x98, bit 12 | `mEffectList0419` | `u32 : 4` | 4 bits | *Not in the file:* unnamed bits of the word, which the load does not set from the header; the name gives their width and position. *(inferred: the name)* |
| 0x98, bit 16 | `mEffectList161a` | `u32 : 16` | 16 bits | *Not in the file:* unnamed bits of the word, which the load does not set from the header; the name gives their width and position. *(inferred: the name)* |
| 0xa0 | `mpSerialEffect` | `rEffectList*` |  | *Not in the file:* another effect list played after or with this one, created by `setupResourceInfo` from a unit's effect path. *(inferred: the name)* |
| 0xa8 | `mUnitGeneratorParamOffset` | `u32` |  | Where the generators' settings start in the block. |
| 0xac | `mUnitMoveParamOffset` | `u32` |  | Where the movers' settings start. |
| 0xb0 | `mUnitJointParamOffset` | `u32` |  | Where the joints' settings start. |
| 0xb4 | `mUnitParamOffset` | `u32` |  | Where the units' settings start. |

### Nested types

#### `rEffectList::EFL_GENERATOR`

A struct of 192 bytes (0xc0); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `GroupFlag` | `u32` |  | The groups the unit belongs to, which the provider's `mGroupFlag` selects. *(inferred: the names)* |
| 0x4 | `MaterialFlag` | `u32` |  | The materials it reacts to. *(inferred: the name)* |
| 0x8 | `GeneratorOptionFlag` | `u32` |  | Option bits of the generator. *(inferred: the name)* |
| 0xc, bit 0 | `ParticleNum` | `u32 : 16` | 16 bits | A bit-field of the word at 0xc: the most particles alive at once. *(inferred: the name)* |
| 0xc, bit 16 | `UnitEndType` | `u32 : 8` | 8 bits | How the unit ends. *(inferred: the name)* |
| 0xc, bit 24 | `RandomNoNum` | `u32 : 8` | 8 bits | The number of random seeds in `RandomNo`. *(inferred: the name)* |
| 0x10 | `RandomNo` | `s32[8]` |  | Up to eight random seeds. *(inferred: the name)* |
| 0x30, bit 0 | `AxisType` | `u32 : 4` | 4 bits | A bit-field of the word at 0x30: the axis particles are set along. *(inferred: the name)* |
| 0x30, bit 4 | `LODType` | `u32 : 4` | 4 bits | The level-of-detail kind. *(inferred: the name)* |
| 0x30, bit 8 | `VibReqType` | `u32 : 8` | 8 bits | How the vibration is requested. *(inferred: the name)* |
| 0x30, bit 16 | `VibPad` | `u32 : 8` | 8 bits | Whether the pad vibrates. *(inferred: the name)* |
| 0x30, bit 24 | `VibCamera` | `u32 : 8` | 8 bits | Whether the camera shakes. *(inferred: the name)* |
| 0x34 | `VibPriority` | `u32` |  | The vibration's priority. *(inferred: the name)* |
| 0x38, bit 0 | `VibListNo` | `u32 : 16` | 16 bits | The pattern of the vibration list ([rVibration](rVibration.md)). *(inferred: the name)* |
| 0x38, bit 16 | `VibOptionFlag` | `u32 : 16` | 16 bits | Vibration options. *(inferred: the name)* |
| 0x3c, bit 0 | `SeReqNo` | `u32 : 16` | 16 bits | The sound request number played with the unit. *(inferred: the name)* |
| 0x3c, bit 16 | `SeOptionFlag` | `u32 : 16` | 16 bits | Sound options. *(inferred: the name)* |
| 0x40 | `ParticleScale` | `MtRangeF` | 8 | The particles' scale, a range. *(inferred: the name)* |
| 0x48 | `SetNum` | `MtRangeU16` | 4 | How many particles are set at a time, a range. *(inferred: the name)* |
| 0x4c | `LoopNum` | `MtRangeU16` | 4 | How many times the setting repeats. *(inferred: the name)* |
| 0x50 | `SetFrame` | `MtRangeU16` | 4 | The frame of the first setting. *(inferred: the name)* |
| 0x54 | `IntervalFrame` | `MtRangeU16` | 4 | The frames between settings. *(inferred: the name)* |
| 0x58 | `SetFrameDist` | `f32` |  | The setting by distance moved rather than by frame. *(inferred: the name)* |
| 0x5c | `IntervalFrameDist` | `f32` |  | The interval by distance moved. *(inferred: the name)* |
| 0x60 | `Range` | `MtRangeF[3]` | 24 | The size of the range particles are set in, per axis. *(inferred: the name)* |
| 0x78, bit 0 | `RangeType` | `u32 : 8` | 8 bits | A bit-field of the word at 0x78: the range's shape, such as a box or a sphere. *(inferred: the name)* |
| 0x78, bit 8 | `RangeDirType` | `u32 : 8` | 8 bits | The particles' starting direction in the range. *(inferred: the name)* |
| 0x78, bit 16 | `RangeOptionFlag` | `u32 : 8` | 8 bits | Range options. *(inferred: the name)* |
| 0x78, bit 24 | `RangeDisperseType` | `u32 : 8` | 8 bits | How particles spread in the range. *(inferred: the name)* |
| 0x7c, bit 0 | `RangeStripType` | `u32 : 8` | 8 bits | A bit-field of the word at 0x7c: how a strip range is used. *(inferred: the name)* |
| 0x7c, bit 8 | `RangeStripFlag` | `u32 : 8` | 8 bits | Strip range options. *(inferred: the name)* |
| 0x7c, bit 16 | `RangeStripPartsNo` | `u32 : 16` | 16 bits | The part of the strip used as the range. *(inferred: the name)* |
| 0x80 | `RangeDirBlendRate` | `MtRangeF` | 8 | The blend of the range direction, a range. *(inferred: the name)* |
| 0x88 | `RangeScaleX` | `MtRangeF` | 8 | The range's scale in x. *(inferred: the name)* |
| 0x90 | `RangeScaleY` | `MtRangeF` | 8 | In y. *(inferred: the name)* |
| 0x98 | `RangeScaleZ` | `MtRangeF` | 8 | In z. *(inferred: the name)* |
| 0xa0, bit 0 | `RangeDivideNum` | `u32 : 16` | 16 bits | A bit-field of the word at 0xa0: the range's divisions. *(inferred: the name)* |
| 0xa0, bit 16 | `BoundaryFlag` | `u32 : 4` | 4 bits | Whether a boundary applies. *(inferred: the name)* |
| 0xa0, bit 20 | `Generator04a2` | `u32 : 4` | 4 bits | Unnamed bits of the word; the name gives their width and position. *(inferred: the name)* |
| 0xa0, bit 24 | `Generator08a3` | `u32 : 8` | 8 bits | Unnamed bits of the word; the name gives their width and position. *(inferred: the name)* |
| 0xa4 | `RangeCollisionDist` | `f32` |  | The collision distance of the range. *(inferred: the name)* |
| 0xa8 | `RangeCollCorrectDist` | `f32` |  | The correction distance on collision. *(inferred: the name)* |
| 0xac | `RevivalFrame` | `MtRangeU16` | 4 | The frames before a unit starts again. *(inferred: the name)* |
| 0xb0 | `SetNumCorrectCoef` | `f32` |  | A correction of the number set. *(inferred: the name)* |
| 0xb4, bit 0 | `KeyframeSetNumParamOffset` | `u32 : 16` | 16 bits | Where the number set's key frames start. *(inferred: the name)* |
| 0xb4, bit 16 | `KeyframeRangeParamOffset` | `u32 : 16` | 16 bits | Where the range's key frames start. *(inferred: the name)* |
| 0xb8, bit 0 | `RangeStripPathOffset` | `u32 : 16` | 16 bits | Where the range strip's path is; `createGeneratorResources` creates it as `ResourceInfo::mpRangeStrip`. *(the use is inferred from the names)* |
| 0xb8, bit 16 | `ExtVibrationPathOffset` | `u32 : 16` | 16 bits | Where the vibration's path is; created as `mpExtVibration`. *(the use is inferred from the names)* |
| 0xbc, bit 0 | `SoundRequestPathOffset` | `u32 : 16` | 16 bits | Where the sound request's path is; created as `mpSoundRequest`. *(the use is inferred from the names)* |
| 0xbc, bit 16 | `BoundaryParamOffset` | `u32 : 16` | 16 bits | Where the boundary's settings start. *(inferred: the name)* |

#### `rEffectList::EFL_MOVE_COMMON`

A struct of 16 bytes (0x10); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `MoveOptionFlag` | `u32` |  | Option bits of the mover. *(inferred: the name)* |
| 0x4, bit 0 | `ForceType` | `u32 : 8` | 8 bits | A bit-field of the word at 0x4: the kind of force. *(inferred: the name)* |
| 0x4, bit 8 | `RotAxisType` | `u32 : 4` | 4 bits | The axis of rotation. *(inferred: the name)* |
| 0x4, bit 12 | `RotOrder` | `u32 : 4` | 4 bits | The order rotations apply in. *(inferred: the name)* |
| 0x4, bit 16 | `CollParamOffset` | `u32 : 16` | 16 bits | Where the collision settings start. *(inferred: the name)* |
| 0x8 | `ForceRate` | `MtRangeF` | 8 | The force's strength, a range. *(inferred: the name)* |

#### `rEffectList::EFL_PARTICLE_COMMON`

A struct of 64 bytes (0x40); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0, bit 0 | `DrawMode` | `u32 : 8` | 8 bits | A bit-field of the word at 0x0: how the particle is drawn. *(inferred: the name)* |
| 0x0, bit 8 | `EntryType` | `u32 : 8` | 8 bits | The draw pass it enters. *(inferred: the name)* |
| 0x0, bit 16 | `CullingFlag` | `u32 : 8` | 8 bits | Whether it is culled. *(inferred: the name)* |
| 0x0, bit 24 | `BlendState` | `u32 : 8` | 8 bits | The blend state. *(inferred: the name)* |
| 0x4 | `ParticleOptionFlag` | `u32` |  | Option bits of the particle. *(inferred: the name)* |
| 0x8 | `LightGroupFlag` | `u32` |  | The light groups that light it. *(inferred: the name)* |
| 0xc | `Zofs` | `s32` |  | A depth offset. *(inferred: the name)* |
| 0x10 | `OtDepthBias` | `f32` |  | A bias of its sort depth. *(inferred: the name)* |
| 0x14, bit 0 | `FixOtDepth` | `u32 : 16` | 16 bits | A bit-field of the word at 0x14: a fixed sort depth. *(inferred: the name)* |
| 0x14, bit 16 | `VolumeBlendRate` | `u32 : 8` | 8 bits | The blend of a volume particle. *(inferred: the name)* |
| 0x14, bit 24 | `VolumeBlendRateRange` | `u32 : 8` | 8 bits | Its range. *(inferred: the name)* |
| 0x18, bit 0 | `ColorCorrectType` | `u32 : 4` | 4 bits | A bit-field of the word at 0x18: how the colour is corrected, as the weather's correction ([rWeatherEffectParam](rWeatherEffectParam.md)) does. *(inferred: the names)* |
| 0x18, bit 4 | `GpuParticleType` | `u32 : 4` | 4 bits | Whether, and how, the GPU draws the particles. *(inferred: the name)* |
| 0x18, bit 8 | `ShadeLightType` | `u32 : 4` | 4 bits | How it is lit. *(inferred: the name)* |
| 0x18, bit 12 | `ShaderType` | `u32 : 4` | 4 bits | The shader kind. *(inferred: the name)* |
| 0x18, bit 16 | `SynchroUnitFlag` | `u32 : 1` | 1 bits | Whether it moves with its unit. *(inferred: the name)* |
| 0x18, bit 17 | `OtDepthBiasFlag` | `u32 : 1` | 1 bits | Whether the depth bias applies. *(inferred: the name)* |
| 0x18, bit 18 | `SynchroUnitLimitFlag` | `u32 : 1` | 1 bits | A limit of that synchronization. *(inferred: the name)* |
| 0x18, bit 19 | `PScaleAdaptedFlag` | `u32 : 1` | 1 bits | Whether the particle scale adapts to the unit's scale. *(inferred: the name)* |
| 0x18, bit 20 | `PCommon041a` | `u32 : 4` | 4 bits | Unnamed bits of the word; the name gives their width and position. *(inferred: the name)* |
| 0x18, bit 24 | `RotOptionFlag` | `u32 : 8` | 8 bits | Rotation options. *(inferred: the name)* |
| 0x1c | `ScaleAddCoef` | `f32` |  | A coefficient of the scale's growth. *(inferred: the name)* |
| 0x20 | `Intensity` | `MtRangeF` | 8 | The brightness, a range. *(inferred: the name)* |
| 0x28 | `Scale` | `MtRangeF` | 8 | The size, a range. *(inferred: the name)* |
| 0x30 | `ScaleAdd` | `MtRangeF` | 8 | The size's growth per frame. *(inferred: the name)* |
| 0x38, bit 0 | `KeyframeIntensityParamOffset` | `u32 : 16` | 16 bits | Where the intensity's key frames start. *(inferred: the name)* |
| 0x38, bit 16 | `KeyframeScaleParamOffset` | `u32 : 16` | 16 bits | Where the scale's key frames start. *(inferred: the name)* |
| 0x3c, bit 0 | `LevelCorrectionParamOffset` | `u32 : 16` | 16 bits | Where the level correction starts. *(inferred: the name)* |
| 0x3c, bit 16 | `CullingParamOffset` | `u32 : 16` | 16 bits | Where the culling settings start. *(inferred: the name)* |

#### `rEffectList::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rEffectList::ResourceInfo`

A class of 120 bytes (0x78); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mStatus` | `u32` |  | The unit's resource state. *(inferred: the name)* |
| 0x4 | `mTrait` | `u32` |  | The unit's kind of resources. *(inferred: the name)* |
| 0x8 | `mpTexture` | `rTexture* [3]` |  | Up to three textures, created by `createTexture` as [rTexture](../texture-and-material/rTexture.md) or [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md). |
| 0x20 | `mpAnim` | `rEffectAnim*` |  | The texture animation, an [rEffectAnim](rEffectAnim.md), created by `createParticleResources`. |
| 0x28 | `mpModel` | `rModel*` |  | The model, an [rModel](../model-and-mesh/rModel.md), created by `createParticleResources`. |
| 0x30 | `mpRangeStrip` | `rEffectStrip*` |  | The strip the generator sets particles along, an [rEffectStrip](rEffectStrip.md), created by `createGeneratorResources`. |
| 0x38 | `mpPathStrip` | `rEffectStrip*` |  | A strip the particles move along. *(inferred: the name)* |
| 0x40 | `mpBounceEffect` | `rEffectList*` |  | An effect list played when a particle bounces. *(inferred: the name)* |
| 0x48 | `mpFinishEffect` | `rEffectList*` |  | An effect list played when a particle ends. *(inferred: the name)* |
| 0x50 | `mpExtVibration` | `rVibration*` |  | The vibration, an [rVibration](rVibration.md), created by `createGeneratorResources`. |
| 0x58 | `mpSoundRequest` | `rSoundRequest*` |  | The sound request, an [rSoundRequest](../sound/rSoundRequest.md), created by `createGeneratorResources`. |
| 0x60 | `mpForce` | `cResource*` |  | A force resource that moves the particles, such as a grass wind ([rGrassWind](rGrassWind.md)). *(inferred: the name and `createParticleResources`)* |
| 0x68 | `mFresnelFactor` | `f32` |  | The Fresnel term's factor. *(inferred: the name)* |
| 0x6c | `mFresnelBias` | `f32` |  | Its bias. *(inferred: the name)* |
| 0x70 | `mFresnelExponent` | `f32` |  | Its exponent. *(inferred: the name)* |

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

- `cEffectUnitGenerator::constructParam` (`recompilation/src/XFramework/cEffectUnitGenerator.cpp`)
- `cParticleGenerator::constructParam` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleGenerator::isSynchroBoundary` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleGenerator::setCollEffect` (`recompilation/src/XFramework/cParticleGenerator.cpp`)
- `cParticleManager::constructParam` (`recompilation/src/XFramework/cParticleManager.cpp`)
- `cParticleNode::constructParam` (`recompilation/src/XFramework/cParticleNode.cpp`)
- `rEffectProvider::EffectElement::setEffectList` (`recompilation/src/DD_ONLINE/prog/rEffectProvider.cpp`)
- `rEffectProvider::load` (`recompilation/src/DD_ONLINE/prog/rEffectProvider.cpp`)
- `rEffectProvider::save` (`recompilation/src/DD_ONLINE/prog/rEffectProvider.cpp`)
- `sEffectExt::setEffectConst` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::setEffectStayDir` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::setEffectStayQuat` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::setEffectSubstance_setEffect` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::setSubPositionAllGene` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `sEffectExt::setSubPositionTgtGene` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- `uBaseEffect::getName` (`recompilation/src/XFramework/uBaseEffect.cpp`)
- `uBaseEffect::getPrimAttribute` (`recompilation/src/XFramework/uBaseEffect.cpp`)
- `uBaseEffect::setEffectList` (`recompilation/src/XFramework/uBaseEffect.cpp`)
- `uCameraEffect::repeatParticlePos` (`recompilation/src/XFramework/uCameraEffect.cpp`)
- `uEfCam::repeatParticlePos` (`recompilation/src/DD_ONLINE/prog/uEfCam.cpp`)
- `uEffect::checkEffectList` (`recompilation/src/XFramework/uEffect.cpp`)
- `uEffect::setEffectList` (`recompilation/src/XFramework/uEffect.cpp`)
- `uEffect::setParam` (`recompilation/src/XFramework/uEffect.cpp`)
- `uEffect::setResourceParam` (`recompilation/src/XFramework/uEffect.cpp`)
- `uEffectEmitter::getEffectList` (`recompilation/src/XFramework/uEffectEmitter.cpp`)
- and 3 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 17,181 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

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
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `Human.arc` and the enemies' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/effect/efl/cm/cm000/l_cm001_53.efl` | 1,616 | `EM/EM010100/effect/efl/cm/cm000` |
| `nativePC/rom/SHL/SHL_job03_GR5/effect/efl/pl/pl0003/l_pl0003_06.efl` | 12,896 | `SHL/SHL_job03_GR5/effect/efl/pl/pl0003` |
| `Human.arc:effect\efl\cm\cm000\l_cm006_02` | 1,176 packed, 8,672 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/effect/efl/cm/cm000/l_cm001_53.efl.json`](/client/02030004-v2/EM/EM010100/effect/efl/cm/cm000/l_cm001_53.efl.json).
