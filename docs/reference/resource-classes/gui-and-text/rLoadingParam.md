---
status: reconstructed
---

# rLoadingParam

What the loading screens show per area: for each area number a list of screens, each a message index and an image id, as a serialized object *(the purpose is inferred from the class name, the members and the file name `LdParam`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ldp` |
| Version | XFS 15, minor version 4 (`DATA_VERSION = 4`); `u16` at 0x6 is 4 in the one file |
| DTI id | `0x41094081` |
| Base chain | `rLoadingParam : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rLoadingParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit XFS, `xfs::to_ps4`) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 1 of 1 |
| Save | own 1 of 1 |
| Status | whole |

## Inner workings

`rLoadingParam::load` (0x69e590) builds an `MtSerializer` with a 64 KiB buffer and calls `deserializeBinary(in, 4, this, MODE_STATE)`, which fills the object's properties in place ([XFS](../../formats/xfs.md)). `rLoadingParam::save` (0x69e620) is the mirror: `serializeBinary(out, 4, this, MODE_STATE, &rLoadingParam::DTI)`.

The one property, from `rLoadingParam::createProperty`, is `mArray`: the `cDataList` objects, each with `mAreaNo` (0x8, `u32`) and `mList` (0x10, `MtTypedArray<cData>`); each `cData` holds `mMsgIdx` (0x8) and `mImgId` (0xc), both `u32`. The sample file's class table names exactly these properties (`mArray`, `mAreaNo`, `mList`, `mMsgIdx`, `mImgId`, with the array's `mAutoDelete` and `mpArray`).

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Algorithms

The XFS family: an `MtSerializer` binary database ([XFS](../../formats/xfs.md)).

## Layout differences

The PC file is 32-bit XFS; the host rewrites it to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/gui_cmn/ui/00_param/LdParam.ldp` | 3,123 | `ui/gui_cmn/ui/00_param` |
| `ui/gui_cmn.arc:ui\00_param\LdParam` | 880 packed, 3,123 unpacked | `ui` |
