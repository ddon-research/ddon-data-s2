---
status: reconstructed
---

# rStarCatalog

The star field of the sky: a list of stars, each with a right ascension, a declination, a temperature and an intensity *(inferred from the members of `rStarCatalog::StarData`)*. Every copy in the client is the same 145,772-byte `ddstar.stc`.

## At a glance

| | |
| --- | --- |
| Extension | `.stc` |
| Version | 0 (`u32` at 0x4, after the magic `STAR`) |
| DTI id | `0x3e356f93` |
| Base chain | `rStarCatalog : cResource : MtObject` |
| Category | [Stage and map](index.md) |
| Header | `recompilation/src/XFramework/rSky.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no layout difference recorded |
| Files | 64 loose files; 64 archive entries |
| Load and save code | load: out of line; save: out of line |
| Load | 64 of 64 files |
| Save | 64 of 64 round-trip through its own save |
| Status | whole |

## Inner workings

`rStarCatalog::load` (0x11e0fd0, a recorded body) reads a 12-byte `Header` in one block: `mMagic` (0x52415453, `STAR`), `mVersion` (0) and `mStarNum`. It then allocates `mStarNum` records of 16 bytes and reads them in one block into `mpStarCatalog`. Each `StarData` holds four `f32`: `mRightAscension`, `mDeclination`, `mTemperature`, `mIntensity`.

`rStarCatalog::save` (0x11e10d0, an approximate body) writes the header and the records the same way.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded by | [rWeatherStageInfo](rWeatherStageInfo.md) | member `rWeatherStageInfo::mpStarCatalog` @0x98, loaded in `rWeatherStageInfo::load`; 3 paths in 3 of 24 sampled files |
| held by | [rArchive](../archive-and-container/rArchive.md) | `title.arc`, `stage/edit/*.arc` and the stage archives |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/st0212/st0212/scr/sky/ddstar.stc` | 145,772 | `stage/st0212/st0212/scr/sky` |
| `nativePC/rom/stage/edit/character_edit_000/scr/sky/ddstar.stc` | 145,772 | `stage/edit/character_edit_000/scr/sky` |
| `title.arc:scr\sky\ddstar` | 95,688 packed, 145,772 unpacked | `nativePC/rom` |
