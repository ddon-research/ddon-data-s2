---
status: reconstructed
---

# rFreeF32Tbl

A free-form table of tagged float values, kept as one block in memory: pawn information and the weather's settings use it *(inferred from the layout and the file names `pw_info` and `weather_info`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.f2p` |
| Version | 2 (`DATA_VERSION`): `u32` at 0x0 (`stHeader::Version`); 2 in 2 of 2 files |
| DTI id | `0x239a4d3f` |
| Base chain | `rFreeF32Tbl : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | `recompilation/src/DD_ONLINE/prog/rFreeF32Tbl.h` |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in `format-census.txt` |
| Files | 2 loose; 2 archive entries, each with a loose twin |
| Load and save code | load: out-of-line; save: absent |
| Load | 2 of 2 |
| Save | own 0; derived 2 of 2 |
| Status | whole |

## Inner workings

`rFreeF32Tbl::load` (0x679780) allocates one block of the stream's length and points `mpHeader` (0x70) at it. It reads the 8-byte `stHeader` (`HEADER_SIZE`): `Version` (must be 2, or the block is freed) and `TagNum`. It then reads the rest of the file straight after it as `TagNum` `stTag` records (`Tag`, `Type`, and `pVal`, an offset in the file) followed by the values, and turns each `pVal` into a pointer by adding the block's base address. The class has no `save`; the round trip uses the reconstruction's derived save.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | `rArchive` ([Archive and container](../archive-and-container/index.md)) | inner: archive entries, 2 loaded by the harness |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/pw_info.f2p` | 1,592 | `game_common/pw` |
| `nativePC/rom/weather/scr/sky/weather_info.f2p` | 56 | `weather/scr/sky` |
| `weather.arc:scr\sky\weather_info` | 56 packed, 56 unpacked | `.` |
