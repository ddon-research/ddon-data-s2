---
status: partial
---

# rPriorityThink

The pawns' priority thinking: coded rules, each a list of commands (add targets, test conditions, return an action) with a priority and the orders that disable it *(inferred from the class and command names)*. It is out of the census's scope because its one PC file names a class the PS4 build does not have.

## At a glance

| | |
| --- | --- |
| Extension | `.ptk` |
| Version | 47: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 47 in the one file |
| DTI id | `0x1f296ec9` |
| Base chain | `rPriorityThink : rTbl2<cPrioThkCode> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPriorityThink.h` |

## Status

!!! warning "Partial"
    Out of scope, and not one the host translates: the one PC `.ptk` names DTI `0x6901500b`, a class the PS4 ELF does not have, so the PS4 load fails on it (on the reconstruction's host it stops at an undefined-behaviour report in `nDDOIO.h:247`). This is a difference between the PC data and the PS4 build, not a gap in the reconstruction's code.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: a class the PS4 build lacks) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 0 of 1 |
| Save | own 0; derived 0 of 1 |
| Status | out of scope; would be partial: load 0 of 1, round trip 0 of 1 |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table. After the version, `loadCore` (0x6d07a0) reads one `u32` (named `magic_act` in DWARF) and calls the default `rTbl2<T>::loadCore`. `loadData` (0x6d0710) reads each `cPrioThkCode`: `mCommands` (0x8) with `nDDOIO::readMtArrayEx`, which creates each command from a DTI id in the file *(inferred: the failing file names a DTI)*; the commands are the `cPrioThkCmd*` classes (`Add…`, `Is…`, `Con…`, `Fil…`, `Ret…`). Then come `mPrio` (0x28, `s32`), `mID` (0x2c), `mDisableOrder` (0x30) and `mDisableTypeFlag` (0x50) as word count and words, and `mCodeFlag` (0x54). The load presumably fails at the command whose DTI the PS4 build lacks *(inferred)*.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entry (the harness stops at the sanitizer report) |

## Layout differences

Not a layout difference the host can translate: the PC file holds an object of a class that exists only in the PC build ([PS4 and PC layouts](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/pawn/pw/priothk.ptk` | 26,603 | `pawn/pw` |
| `pawn.arc:pw\priothk` | 3,544 packed, 26,603 unpacked | `.` |
