---
status: reconstructed
---

# rVfxLightInfluence

The one table of how much the scene's light influences visual effects: per entry a light intensity, custom values and two environment values *(inferred from the record fields `mLightIntensity`, `mCustom1` to `mCustom6`, `mEnv1`, `mEnv2` and the file name `vfxlightinf`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.eli` |
| Version | 3 (`u32` at 0x0, the rTbl2 version; `getDataVersion` returns 3) |
| DTI id | `0x1da085fe` |
| Base chain | `rVfxLightInfluence : rTbl2Base : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/sEffectExt.h` (declared beside `sEffectExt`) |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 1 of 1 files |
| Save | derived 1 of 1 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cVfxLightInfluence` records, read by `rTbl2<cVfxLightInfluence>::load` (0x1ac38d0) and `loadCore` (0x1ac39e0). `rVfxLightInfluence::loadData` (0x778b00) reads per record `mLightIntensity`, `mCustom1`, `mCustom2`, `mCustom3`, `mCustom4`, `mCustom6`, `mEnv1` and `mEnv2`, all `f32`, which is every field DWARF gives `cVfxLightInfluence` (it has no `mCustom5`). The file holds 16 records (`u32` at 0x4).

## Sample values

`nativePC/rom/effect_common/effect/vfxlightinf.eli` (520 bytes): 16 records of `cVfxLightInfluence` (40 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mLightIntensity` | `mCustom1` | `mCustom2` | `mCustom3` | `mCustom4` | `mCustom6` | `mEnv1` | `mEnv2` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 5 | 0.07 | 0.1 | 1 | 0.04 | 0.05 | 0.85 | 0.4 |
| 5 | 0.08 | 0.12 | 1 | 0.06 | 0.06 | 0.9 | 0.4 |
| 4 | 0.08 | 0.12 | 0.95 | 0.07 | 0.06 | 0.8 | 0.4 |
| 3 | 0.09 | 0.15 | 0.93 | 0.08 | 0.07 | 0.7 | 0.37 |
| 2 | 0.13 | 0.2 | 0.93 | 0.1 | 0.1 | 0.6 | 0.3 |

ddon-extractor's JSON agrees on all 128 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../../formats/archive.md) | an entry of `effect_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/effect_common/effect/vfxlightinf.eli` | 520 | `effect_common/effect` |
| `effect_common.arc:effect\vfxlightinf` | 312 packed, 520 unpacked | `nativePC/rom` |
