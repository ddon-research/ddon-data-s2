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
| DTI id | `0x6d5ae854` |
| Base chain | `rEffectList : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/XFramework/rEffectList.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 17,181 loose files; 17,181 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 17,181 of 17,181 files |
| Save | own 17,181 of 17,181 |
| Status | whole |

## Inner workings

`rEffectList::load` (0x11f3930, a recorded body) reads the whole file into a temporary buffer and checks its 48-byte `EFL_HEADER`:

1. `Magic` must be 0x4c4645 (`EFL\0`) and `Version` 0x20120306.
2. From the header: `mBaseFps`, `mListNum`, `mJointNum`, `mUnitGeneratorType`, `mUnitMoveType`, `mJointShare`, and the offsets `mUnitGeneratorParamOffset`, `mUnitMoveParamOffset`, `mUnitJointParamOffset`, `mUnitParamOffset`; `mJointIndexOffset` is `ListNum * 16`.
3. `allocMemory(ParamBuffSize)` makes `mpParamBuff`, and the data after the header is copied into it.
4. `setupResourceInfo` (0x11f3c90) creates the resources each unit names. Per `ResourceInfo`: `createTexture` (0x11f3450) fills `mpTexture[3]` ([rTexture](../texture-and-material/rTexture.md) or [rRenderTargetTexture](../texture-and-material/rRenderTargetTexture.md)); `createParticleResources` (0x11f2fa0) fills `mpAnim` and `mpModel` and creates grass-wind resources; `createGeneratorResources` (0x11f2e90) fills `mpRangeStrip`, `mpExtVibration` and `mpSoundRequest`. A unit can also name another effect list.

`rEffectList::save` (0x11f3e80, an approximate body) clears a 48-byte header, fills it from the same members, appends `mpParamBuff`, and succeeds when every byte is written.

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
