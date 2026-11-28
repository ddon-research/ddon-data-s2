---
status: partial
---

# rSoundSequenceSe

A sequenced ambient sound of a stage area, such as distant birds, waves or night sounds, as an XFS object that names the sound request it plays *(inferred from the member `mpRequest`, the file names `pd001_far_bird1`, `st0112_wave_s`, `st0430_night_a` and their folder `sound/se/st/.../seq`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ssqr` |
| Version | 1, the XFS minor version (`u16` at 0x6); the load passes 1 as a literal |
| DTI id | `0x271d08fe` |
| Base chain | `rSoundSequenceSe : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rSoundSequenceSe.h` |

## Status

!!! warning "Partial"
    Out of the in-scope count only because its PC files are 32-bit XFS. The host translates every file, and all 670 then load and round-trip.

| | |
| --- | --- |
| In scope | no: a whole-root line in `format-census.txt` (differs: 32-bit XFS) |
| Files | 670 loose files; 670 archive entries |
| Load and save code | load: out of line; save: absent (only `cResource::save`) |
| Load | 670 of 670 files |
| Save | derived 670 of 670 (a written derived save) |
| Status | out of scope; would be whole |

## Inner workings

`rSoundSequenceSe::load` (0x6fc300) deserializes the [XFS](../../formats/xfs.md) database into `this` with an `MtSerializer` (64 KiB), version 1, `MODE_STATE`. When the deserialized `mpRequest` is an intermediate resource, it is replaced by its native resource through `sResource::createNative` and the intermediate one is released.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundRequest](rSoundRequest.md) | member `mpRequest` at 0x70; 24 paths in 24 of 24 sampled files; 670 inner loads |
| loads | [rSoundBank](rSoundBank.md) | 19 paths in 19 of 24 sampled files (the request's bank) |
| loaded by | [rSoundAreaInfo](rSoundAreaInfo.md), `rZone`, `rStageInfo` | inner resources (670, 670 and 461 loads); 2 paths in a `.zon` file |
| held by | [rArchive](../../formats/archive.md) | entries of the stages' `.arc` |

## Layout differences

The PC files are 32-bit XFS databases; the host widens them with `xfs::to_ps4` at staging ([XFS, PS4 and PC](../../formats/xfs.md#ps4-and-pc)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/stage/pd001/pd001_ver2_29/sound/se/st/pd001/seq/pd001_far_bird1.ssqr` | 653 | `stage/pd001/pd001_ver2_29/sound/se/st/pd001/seq` |
| `nativePC/rom/stage/st0430/st0430/sound/se/st/st0430/seq/st0430_night_a.ssqr` | 655 | `stage/st0430/st0430/sound/se/st/st0430/seq` |
| `stage/pd001/pd001_ver2_29.arc:sound\se\st\pd001\seq\pd001_far_bird1` | 328 packed, 653 unpacked | `nativePC/rom/stage/pd001` |
