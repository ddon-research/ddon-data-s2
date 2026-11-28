---
status: reconstructed
---

# rOccluder

Occlusion quads for a room or field part: four corners each, with active and enable flags, which the renderer uses to skip what they hide *(the framework's class; inferred from the name and the members of `rOccluder::cQuad`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.occ` |
| Version | `DATA_VERSION` 3411 (`u16` at 0x4, after a `u32` `HEADER_MAGIC`) |
| DTI id | `0x6a5cdd23` |
| Base chain | `rOccluder : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/XFramework/rOccluder.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 46 loose files; 46 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 46 of 46 files |
| Save | 46 of 46 round-trip through its own save |
| Status | whole |

## Inner workings

`rOccluder::load` (0x11dd430, a recorded body) reads the stream directly:

1. `HEADER`, 8 bytes: `u32` `magic` (`HEADER_MAGIC`), `u16` `version` (3411), `u16` `dummy`.
2. `mOccluderCount`, a `u32`; the load allocates that many `cQuad`.
3. Per quad: its four corners (`mQuad[4]`) and its flags `mActive` and `mEnable`.

`rOccluder::save` (0x11dd350, a recorded body) writes the same.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rOccluderEx](rOccluderEx.md) | 46 paths in 17 of 17 sampled files; inner resource (46 on the harness) |
| held by | [rStageInfo](rStageInfo.md) | inner resource (46 on the harness) |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0200/st0200/scr/lb/lb000/etc/lb000_occ00_0.occ` | 12 | `stage/st0200/st0200/scr/lb/lb000/etc` |
| `nativePC/rom/stage/st0411/st0411/scr/rm/rm111/etc/rm111_occ00_3.occ` | 142 | `stage/st0411/st0411/scr/rm/rm111/etc` |
| `stage/st0200/st0200.arc:scr\lb\lb000\etc\lb000_occ00_0` | 16 packed, 12 unpacked | `nativePC/rom/stage/st0200` |
