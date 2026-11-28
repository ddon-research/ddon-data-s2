---
status: reconstructed
---

# rCharacterEditCameraParam

The camera presets of the character editor: per preset a name, its near and far settings, a default distance and the limits of rotation and zoom *(inferred from the members and the folder `character_edit_select/ui/05_edit`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.cecp` |
| Version | 4: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 4 in the one file |
| DTI id | `0x37dbf969` |
| Base chain | `rCharacterEditCameraParam : rTbl2<cCharacterEditCameraParam> : rTbl2Base : cResource : MtObject` |
| Category | [GUI and text](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditCameraParam.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 1 loose; 1 archive entry, with a loose twin |
| Load and save code | load: out-of-line (`loadData`, `rTbl2<T>::load`, `rTbl2<T>::loadCore`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 |
| Save | own 0; derived 1 of 1 |
| Status | whole |

## Inner workings

A default [rTbl2](../../formats/rtbl2.md) table: version, record count (20), then the records. `loadData` (0x6527f0, a recorded body) reads each `cCharacterEditCameraParam`: `mName`, `mUseFarParam`, `mNearFarParcent` and `mDefaultLength` with `nDDOIO::readData`; the limits `mLimitRotateX`, `mLimitRotateY` and `mLimitLength` by their own `load`; and the two camera settings `mNear` and `mFar` with `nDDOIO::readClass`. The class has no `save`; the round trip uses the reconstruction's derived save.

## Sample values

`nativePC/rom/character_edit_select/ui/05_edit/camera_param.cecp` (2,403 bytes): 20 records of `cCharacterEditCameraParam` (208 bytes), the first 5 shown. Decoded by the reconstruction's load (the harness's field dump, t663).

| `mUseFarParam` | `mNearFarParcent` | `mDefaultLength` |
| --- | --- | --- |
| false | 0.5 | 310 |
| true | 0.5 | 370 |
| true | 0.5 | 200 |
| true | 0.5 | 200 |
| true | 0.5 | 200 |

6 members the dump does not print and the extractor does not name are left out.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/ui/05_edit/camera_param.cecp` | 2,403 | `character_edit_select/ui/05_edit` |
| `character_edit_select.arc:ui\05_edit\camera_param` | 272 packed, 2,403 unpacked | `.` |
