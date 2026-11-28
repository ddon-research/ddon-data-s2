---
status: reconstructed
---

# rBakeJoint

The player model's joint baking sets for cut scenes and in-game, at high and low detail: per entry a bake setting and a reference joint *(inferred from the record fields `mBake`, `mRefJnt` and the file names `bake_event_high`, `bake_ingame_low`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.bjt` |
| Version | 3 (`u32` at 0x0, the rTbl2 version) |
| DTI id | `0x49726b60` |
| Base chain | `rBakeJoint : rTbl2Base : cResource : MtObject` |
| Category | [Animation and motion](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rBakeJoint.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 4 loose files; 4 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 4 of 4 files |
| Save | derived 4 of 4 (an inverted derived save) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cBakeJoint` records. `rBakeJoint::loadCore` (0x6481f0, a recorded body) reads the record count, replaces `mpData` with a new array of that many records and reads each with `rBakeJoint::loadData` (0x648180): `mBake`, then `mRefJnt` (`u8`).

## Sample values

`nativePC/rom/Human/obj/pl/pl000000/param/etc/bake_event_high.bjt` (520 bytes): 256 records of `cBakeJoint` (16 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mBake` | `mRefJnt` |
| --- | --- |
| false | 255 |
| false | 255 |
| false | 255 |
| false | 255 |
| false | 255 |

ddon-extractor's JSON agrees on all 512 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| named by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 4 DTI ids in `lng_jpn.lrc` |
| held by | [rArchive](../../formats/archive.md) | entries of `Human.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/etc/bake_event_high.bjt` | 520 | `Human/obj/pl/pl000000/param/etc` |
| `nativePC/rom/Human/obj/pl/pl000000/param/etc/bake_ingame_low.bjt` | 520 | `Human/obj/pl/pl000000/param/etc` |
| `Human.arc:obj\pl\pl000000\param\etc\bake_ingame_npc` | 64 packed, 520 unpacked | `nativePC/rom` |
