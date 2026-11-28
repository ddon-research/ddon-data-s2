---
status: reconstructed
---

# rPushRate

How strongly one moving or fixed body pushes another: a table of rate rows, six floats each *(inferred from the member `mRate` of `cPushRate` and the file names `fix`, `move_move`, `stop_move`)*. Three files, in `collision_common/etc/collision`.

## At a glance

| | |
| --- | --- |
| Extension | `.push_rate` |
| Version | 256 (`u32` at 0x0, compared by `rTbl2<T>::loadRoot` with `getDataVersion()`) |
| DTI id | `0x56bb00b0` |
| Base chain | `rPushRate : rTbl2<cPushRate> : rTbl2Base : cResource : MtObject` |
| Category | [Collision and physics](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPushRate.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 3 loose files; 3 archive entries |
| Load and save code | load: out of line; save: absent |
| Load | 3 of 3 files |
| Save | 3 of 3 round-trip through a derived save |
| Status | whole |

## Inner workings

The [rTbl2](../../formats/rtbl2.md) table loads through `rTbl2<cPushRate>::load` (0x1aaec20, rendered) and `loadCore` (0x1aaed30), which call `rPushRate::loadData` (0x6e2060, rendered) once per record: `mRate[0]` to `mRate[5]`, each an `f32`. The game cannot write the table; the derived save inverts the load.

## Sample values

`nativePC/rom/collision_common/etc/collision/fix.push_rate` (152 bytes): 6 records of `cPushRate` (32 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mRate` † |
| --- |
| [1, 1, 1, 1, …] (6) |
| [1, 1, 1, 1, …] (6) |
| [-1, -1, 1, 1, …] (6) |
| [-1, -1, -1, 1, …] (6) |
| [1, 1, 1, 1, …] (6) |

† ddon-extractor's value: the dump does not print this member's type. ddon-extractor's JSON names none of the printed members: not compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | `collision_common.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/collision_common/etc/collision/fix.push_rate` | 152 | `collision_common/etc/collision` |
| `nativePC/rom/collision_common/etc/collision/move_move.push_rate` | 152 | `collision_common/etc/collision` |
| `collision_common.arc:etc\collision\stop_move` | 48 packed, 152 unpacked | `nativePC/rom` |
