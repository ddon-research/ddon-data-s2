---
status: reconstructed
---

# rLayoutPreset

A table of layout presets: a keyword, a control type and an id per entry *(inferred from the members of `cLayoutPreset`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.lop` |
| Version | 5 (`u32` at 0x0, `getDataVersion()`) |
| DTI id | `0x61300877` |
| Base chain | `rLayoutPreset : rTbl2<cLayoutPreset> : rTbl2Base : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutPreset.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 1 loose file; 1 archive entry |
| Load and save code | load: out of line (`loadData`; the rTbl2 template's `load` and `loadCore`); save: absent |
| Load | 1 of 1 files |
| Save | 1 of 1 round-trips through a derived save (the load inverted) |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with the default `loadCore`: the version 5, a `u32` count, then the records. `rLayoutPreset::loadData` (0x69ca60, a recorded body) reads each `cLayoutPreset` through `nDDOIO::readData`: `mKeyword`, `mCtrlType`, `mID`. The template's `rTbl2<cLayoutPreset>::load` is at 0x1a9ac20 and its `loadCore` at 0x1a9ad30.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `base.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/param/preset.lop` | 6,570 | `base/param` |
| `base.arc:param\preset` | 1,400 packed, 6,570 unpacked | `nativePC/rom` |
