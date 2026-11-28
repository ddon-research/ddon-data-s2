---
status: partial
---

# rPawnAIAction

The pawns' action catalogue: per action, its group, life and stand-off frames, the action interfaces it runs, the jobs that may use it, the use rate and range, and the stamina window it needs *(inferred from the members and the file name `pwact_tbl`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.paa` |
| Version | 68 (`DATA_VERSION`): `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 68 in the one file |
| DTI id | `0x42307d4f` |
| Base chain | `rPawnAIAction : rTbl2<cPawnAIAction> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rPawnAI.h` |

## Status

!!! warning "Partial"
    Its one file does not load on the reconstruction's host: the load reaches the record constructor `cPawnAIAction::cPawnAIAction()`, which the reconstruction has no body for yet (a trap). With no load, there is no round trip either.

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 0 of 1 (trap in load: `cPawnAIAction::cPawnAIAction()`) |
| Save | own 0; derived 0 of 1 |
| Status | partial: load 0 of 1; round trip 0 of 1 (no own or derived save) |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table with its own `loadCore` (0x6caec0): after the version it reads two `u32` words (DWARF names them `magic_act` and `magic_other`), the record count with `readDataValue`, allocates the records with `allocData` (which constructs each `cPawnAIAction`), and reads each by `loadData` (0x6caeb0), which calls the record's own `cPawnAIAction::load`. A record holds, among 30 members, `mPawnActID` (0x8), `mGroup` (0xc), `mLifeFrame` and `mStandOffFrame` (0x1c, 0x20), `mpActInters` (0x28, `MtTypedArray<cPawnAIActInter>`: a name id and an owned command interface each), the command control, cancel and check flags, `mEnableJobFlag` (0x54), `mUseRate` and `mUseRangeMin`/`Max` (0x60 to 0x68), and the stamina limits (0x74 onwards).

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entry (the harness stops at the constructor placeholder) |

[rPriorityThink](rPriorityThink.md)'s commands point to these actions (`cPrioThkCmd::mpPawnAct`, `cPawnAIAction*`).

## Algorithms

The rTbl2 family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/pawn/pw/pwact_tbl.paa` | 79,044 | `pawn/pw` |
| `pawn.arc:pw\pwact_tbl` | 8,488 packed, 79,044 unpacked | `.` |
