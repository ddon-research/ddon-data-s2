---
status: reconstructed
---

# rWeatherEffectParam

Effect correction parameters for one weather state of a stage, in 7 lists *(inferred from the element type `cEffectCorrectParam`, the members `mpParamList[7]` and the files' folder `effect/wep`; what each list corrects is not in the evidence)*.

## At a glance

| | |
| --- | --- |
| Extension | `.wep` |
| Version | 3 (`u32` at 0x4, after the magic `wep\0`), a constant in the load |
| DTI id | `0x6186627d` |
| Base chain | `rWeatherEffectParam : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rWeatherEffectParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 412 loose files; 412 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 412 of 412 files |
| Save | own 412 of 412 |
| Status | whole |

## Inner workings

`rWeatherEffectParam::load` (0x7135d0) reads through an `MtDataReader`: `u32` magic 0x706577 (`wep\0`), `u32` version 3, then `mpParamList[0]` to `[6]`, each through `nDDOIO::readMtArray` (a `u32` count and that many `cEffectCorrectParam` objects). Any mismatch fails the load.

`rWeatherEffectParam::save` (0x7136e0, a recorded body) writes the magic and version, then per list its length and each element by `cEffectCorrectParam::save`.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rWeatherParamEfcInfo](rWeatherParamEfcInfo.md) | load-call in its `loadData`; 72 paths in 24 of 24 sampled files |
| held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mpWep` at 0x1d0; 401 inner loads; 19 paths in 19 of 24 sampled `.sti` |
| held by | [rArchive](../../formats/archive.md) | entries such as `title.arc` and the stages' `.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/edit/character_edit_000/effect/wep/w_st0201_c.wep` | 1,716 | `stage/edit/character_edit_000/effect/wep` |
| `nativePC/rom/stage/st0571/st0571/effect/wep/w_pd007_f.wep` | 236 | `stage/st0571/st0571/effect/wep` |
| `title.arc:effect\wep\w_ui004_00_f` | 800 packed, 2,596 unpacked | `nativePC/rom` |
