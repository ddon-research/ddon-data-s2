---
status: reconstructed
---

# rAIPawnActNoSwitch

A table that maps an enemy's action number to the pawn action that answers it, with a type flag per row; one file per pawn behaviour set *(inferred from the record's members and the file names `pw_act_sw_NN`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.pas` |
| Version | 5: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 5 in 11 of 11 files |
| DTI id | `0x7c253e96` |
| Base chain | `rAIPawnActNoSwitch : rTbl2<cAIPawnActNoSwitch> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rAIPawnActNoSwitch.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 11 loose; 11 archive entries, each with a loose twin |
| Load and save code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 11 of 11 |
| Save | own 0; derived 11 of 11 |
| Status | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table. After the version, the class's own `loadCore` (0x63ec10) reads one more `u32` (named `magic` in DWARF) and then hands over to the default `rTbl2<T>::loadCore`: a record count, then the records. Each record is read by `loadData` (0x63ee70) into a `cAIPawnActNoSwitch`:

| Order | Member | Offset | Read |
| --- | --- | --- | --- |
| 1 | `mEmActNo` | 0x8 | `u32` |
| 2 | `mPwActNo` | 0xc | `u32` |
| 3 | `mTypeFlag` | 0x10 | a `u32` word count, then that many words (`cPwActSwTypeFlag`) |

The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/pawn/pw/pw_act_sw_00.pas` (252 bytes): 15 records of `cAIPawnActNoSwitch` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mEmActNo` | `mPwActNo` |
| --- | --- |
| 0 | 3028586926 |
| 3 | 821632837 |
| 6 | 2904120968 |
| 12 | 3028586926 |
| 14 | 3028586926 |

1 member the dump does not print and the extractor does not name is left out. ddon-extractor's JSON agrees on all 30 values compared.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entries, 11 loaded by the harness |
| loaded or held by | [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | DTI in files: 10 in `lng_jpn.lrc` |

## Algorithms

The rTbl2 family: `u32` version, `u32` record count, then the records field by field ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/pawn/pw/pw_act_sw_00.pas` | 252 | `pawn/pw` |
| `nativePC/rom/pawn/pw/pw_act_sw_03.pas` | 316 | `pawn/pw` |
| `pawn.arc:pw\pw_act_sw_10` | 176 packed, 284 unpacked | `.` |
