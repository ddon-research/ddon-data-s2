---
status: reconstructed
---

# rStageCustom

Which set of parts a customizable stage uses, and the areas it has: a reference to one parts resource ([rStageCustomParts](rStageCustomParts.md) or [rStageCustomPartsEx](rStageCustomPartsEx.md)) and a list of areas with an area number, a filter and a group *(inferred from the members `mprParts` and `rStageCustom::Area`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.sca` |
| Version | `DATA_VERSION` 9 (`u32` at 0x4, after the magic `sca\0`) |
| DTI id | `0x59f75535` |
| Base chain | `rStageCustom : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rStageCustom.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 159 loose files; 159 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 159 of 159 files |
| Save | 159 of 159 round-trip through its own save |
| Status | whole |

## Inner workings

`rStageCustom::load` (0x6f2960, a harness-verified body) reads through an `MtDataReader`:

1. `u32` magic, 0x616373 (`sca\0`), and `u32` version, 9.
2. A string of up to 64 characters: the parts resource's class name. When it is not empty, the load finds its DTI with `MtDTI::from(name, cResource::DTI)`, reads a second string, the path, and creates the parts resource at once with `sResource::create(dti, path, MODE_BLOCKING)` into `mprParts`.
3. A `u32` count, then that many `Area` records, each by `Area::load`: `mAreaNo` (`s8`), `mFilterNo` (`u8`), `mGroupNo` (`s32`).
4. `setPartsResNumber` sets `mPartsDataNo`.

`rStageCustom::save` (0x6f2c10, a harness-verified body) writes the magic, the version, the parts reference and the areas.

## Sample values

`nativePC/rom/stage/st0500/st0500/scr/st0500/etc/st0500.sca` (96 bytes): 6 records in the extractor's `ArrayArea` list, the first 5 shown. Decoded by ddon-extractor's JSON export: the harness's field dump does not cover this file, so the columns are the extractor's names, not the layout's members.

| `AreaName` | `AreaNo` | `FilterNo` | `GroupNo` |
| --- | --- | --- | --- |
| {En: "Farana Plains", Jp: "Farana Plains"} | 15 | 0 | -1 |
| {En: "Mysree Grove", Jp: "Mysree Grove"} | 6 | 0 | -1 |
| {En: "Deenan Woods", Jp: "Deenan Woods"} | 7 | 0 | -1 |
| {En: "Volden Mines", Jp: "Volden Mines"} | 4 | 0 | -1 |
| {En: "Betland Plains", Jp: "Betland Plains"} | 8 | 0 | -1 |

## References

```mermaid
--8<-- "diagrams/classes-stagecustom.mmd"
```

Green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rStageCustomPartsEx](rStageCustomPartsEx.md) | 23 paths in 23 of 24 sampled files; inner resource (154 on the harness) |
| loads | [rStageCustomParts](rStageCustomParts.md) | `rStageCustom::load` creates it; member `mprParts`; inner resource (5 on the harness) |
| named by | [rStageInfo](rStageInfo.md) | 13 paths in 12 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of the `stage/*.arc` archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0500/st0500/scr/st0500/etc/st0500.sca` | 96 | `stage/st0500/st0500/scr/st0500/etc` |
| `nativePC/rom/stage/st0810/st0810/scr/st0810/etc/st0810.sca` | 72 | `stage/st0810/st0810/scr/st0810/etc` |
| `stage/st0500/st0500.arc:scr\st0500\etc\st0500` | 80 packed, 96 unpacked | `nativePC/rom/stage/st0500` |
