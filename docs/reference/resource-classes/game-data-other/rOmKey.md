---
status: reconstructed
---

# rOmKey

The keys of set objects (doors, chests and the like) and the items that open them, as a serialized object *(inferred from the members `mOmKey` and `mItem` and the file name `omkey`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.omk` |
| Version | XFS 15, minor version 0 (`DATA_VERSION = 0`); `u16` at 0x6 is 0 in the one file |
| DTI id | `0x56a4268b` |
| Base chain | `rOmKey : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rOmKey.h` |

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

`rOmKey::load` (0x6b2f50) is an [XFS](../../formats/xfs.md) object load, `deserializeBinary(in, 0, this, MODE_STATE)`; on success it marks the two arrays it filled, `mOmKey` and `mItem`, as owning their objects (`mAutoDelete = true`). `rOmKey::save` (0x6b2ff0) is its mirror, `serializeBinary(out, 0, this, MODE_STATE, nullptr)`, which passes no DTI (as [rQuestList](rQuestList.md)'s save does).

## Sample values

`nativePC/rom/om/om_game_common/obj/om/omkey.omk` (3,591 bytes): 53 records in the extractor's `OmKeyList` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `Horizontal` | `KeyType` | `OmId` | `Pos` |
| --- | --- | --- | --- |
| false | 3 | 511000 | {X: 0, Y: 125, Z: 120} |
| false | 3 | 511001 | {X: 0, Y: 155, Z: -110} |
| false | 3 | 511002 | {X: -10, Y: 220, Z: 355} |
| false | 3 | 511050 | {X: 0, Y: 150, Z: 15} |
| false | 3 | 511051 | {X: 0, Y: 220, Z: 35} |

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Algorithms

The XFS family ([XFS](../../formats/xfs.md)).

## Layout differences

The PC file is 32-bit XFS; the host rewrites it to the PS4's 64-bit layout at staging with `xfs::to_ps4` ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/om/om_game_common/obj/om/omkey.omk` | 3,591 | `om/om_game_common/obj/om` |
| `om/om_game_common.arc:obj\om\omkey` | 920 packed, 3,591 unpacked | `om` |
