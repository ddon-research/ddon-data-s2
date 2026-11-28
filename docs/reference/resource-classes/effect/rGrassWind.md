---
status: reconstructed
---

# rGrassWind

A wind effect on grass, played by effect lists: a target class, a frame count, priority, loop and auto-death flags, and named parameter sets with a range and a list of parameters *(inferred from the members `mMaxFrame`, `mLoop`, `mAutoDeath`, `mParamSetArray`, the class name and the files' folder `effect/grw`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.grw` |
| Version | `DATA_VERSION` 3396 (`u16` at 0x4, after the magic `GRW\0`) |
| DTI id | `0x0437bcf2` |
| Base chain | `rGrassWind : cResource : MtObject` |
| Category | [Effect](index.md) |
| Header | `recompilation/src/XFramework/rGrassWind.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 179 loose files; 179 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 179 of 179 files |
| Save | own 179 of 179 |
| Status | whole |

## Inner workings

`rGrassWind::load` (0x11d15e0, a recorded body) reads raw from the stream:

1. A `HEADER`; `magic` must be `HEADER_MAGIC` and `version` `DATA_VERSION`.
2. `mDTI`, `mMaxFrame`, `mPriority` (`u32` each), `mLoop` and `mAutoDeath` (one byte each).
3. A `u32` count, then that many `cParamSet`, each read by `cParamSet::load` (0x11d2060) and added to `mParamSetArray`: a `u32` name length and the name with its terminator (into a 256-byte buffer, then `mName`), `mMax` and `mMin` (`f32`), `mParamNum` (`u32`), and `mParamNum` `cParams` records as raw bytes into `mpParams`.

`rGrassWind::save` (0x11d1860, a recorded body) writes the header with a zero `dummy`, the same fields, and only the enabled parameter sets, each by `cParamSet::save` (0x11d1f70).

## References

```mermaid
--8<-- "diagrams/classes-grasswind.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rEffectList](rEffectList.md) | load-call in `ResourceInfo::createParticleResources` (0x11f2fa0); 186 inner loads |
| loaded by | [rEffectProvider](rEffectProvider.md), [rScheduler](../event-and-camera/rScheduler.md) | inner resources (176 and 7 loads) |
| held by | [rArchive](../../formats/archive.md) | entries such as `Human.arc` and `game_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM020601/effect/grw/g_cm00_02.grw` | 223 | `EM/EM020601/effect/grw` |
| `nativePC/rom/event/st0112/st0112ev010/effect/grw/g_cm00_00.grw` | 223 | `event/st0112/st0112ev010/effect/grw` |
| `game_common.arc:effect\grw\g_cm00_00` | 192 packed, 223 unpacked | `nativePC/rom` |
