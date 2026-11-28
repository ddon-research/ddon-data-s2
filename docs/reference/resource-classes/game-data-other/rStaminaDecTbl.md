---
status: reconstructed
---

# rStaminaDecTbl

How actions use up stamina for one job or for every job: a table of lists, each with its stamina type, how the value is given, whether it is spent once or continuously and when it is applied, and the amounts *(inferred from the members, their enum types in `nStamina` and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sdt` |
| Version | 5: `u32` at 0x4 after the magic `sdt\0` (0x746473); 5 in 11 of 11 files |
| DTI id | `0x0f985e6b` |
| Base chain | `rStaminaDecTbl : cResource : MtObject` |
| Category | [Game data (other)](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStaminaDecTbl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 11 loose; 11 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: out-of-line |
| Load | 11 of 11 |
| Save | own 11 of 11 |
| Status | whole |

## Inner workings

`rStaminaDecTbl::load` (0x707210) reads the magic and the version, then a count and that many `cStaminaDecList` by their `importBinary` into `mDecTbl` (0x70). Each `cStaminaDecList` holds `mStaminaDecList` (0x8, `cStaminaDecParam` entries, each with `mStamina` as an `f32` at 0x8), `mStaminaType` (0x28), `mValueType` (0x2c, `nStamina::VALUE_TYPE`), `mCType` (0x30, `nStamina::CONTINUATION_TYPE`) and `mExecuteType` (0x34, `nStamina::UPDATE_TYPE`). `rStaminaDecTbl::save` (0x707560) is the mirror, through each list's `exportBinary`. Both reconstructed bodies are approximate (the body oracle finds a different loop prefix), and the harness shows them exact: all 11 files load and round-trip.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 11 loaded by the harness |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 10 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/Human/obj/pl/pl000000/param/stamina/common.sdt` | 988 | `Human/obj/pl/pl000000/param/stamina` |
| `nativePC/rom/job03/obj/pl/pl000000/param/stamina/job03.sdt` | 1,004 | `job03/obj/pl/pl000000/param/stamina` |
| `job01.arc:obj\pl\pl000000\param\stamina\job01` | 152 packed, 1,216 unpacked | `.` |
