---
status: reconstructed
---

# rGUIDogmaOrb

One page of the Dogma Orb board: per element its parameter type, id and value, the orbs it costs and its icon; one file per board and job tier (`dgmorbres_<pl|pawn>_<n>_br<m>`) *(inferred from the members and the file names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.dgm` |
| Version | 1: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 1 in 40 of 40 files |
| DTI id | `0x7cb7ef59` |
| Base chain | `rGUIDogmaOrb : rTbl2<cGUIDogmaOrbRes> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rGUIDogmaOrb.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 40 loose; 40 archive entries, each with a loose twin |
| Load and save code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 40 of 40 |
| Save | own 0; derived 40 of 40 |
| Status | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (8 in 32 of 40 files), then the records. `loadData` (0x67be60) reads each `cGUIDogmaOrbRes` with `nDDOIO::readData`: `mElementId`, `mParamType`, `mParamId`, `mParamValue`, `mRequireOrb`, `mIconNo`. The class has no `save`; the round trip uses the reconstruction's derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 40 loaded by the harness |
| loaded or held by | `rLanguageResIDConverter` ([Archive and container](../archive-and-container/index.md)) | DTI in files: 40 in `lng_jpn.lrc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pawn_1_br1.dgm` | 200 | `ui/uGUIDogmaOrb/ui/00_param/orb_devote` |
| `nativePC/rom/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pl_2_br2.dgm` | 200 | `ui/uGUIDogmaOrb/ui/00_param/orb_devote` |
| `ui/uGUIDogmaOrb.arc:ui\00_param\orb_devote\dgmorbres_pawn_2_br1` | 104 packed, 200 unpacked | `ui` |
