---
status: reconstructed
---

# rSoundStreamRequest

The table for streamed sound, music and spoken lines: stream sources with their length, sample count, channels, rate and loop points, the request elements that play them from memory or disk, and speakers and directional curves *(from the load and save's `StreamInfo`, `Element`, `SoundSource` records; the uses are inferred from the files' folders `sound/stream/bgm` and `sound/stream/note`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.stqr` |
| Version | `NativeFileVersion = 2` (`u32` at 0x4, after the magic `STQR`); 2 in 64 of 64 sampled files |
| DTI id | `0x167dbbff` |
| Base chain | `rSoundStreamRequest : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | `recompilation/src/XFramework/rSoundStreamRequest.h` |

## Status

!!! note "Stream sources"
    Its stream source packages have no file in the corpus, so the harness places placeholders for them.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit sound requests, `pc32`) |
| Files | 1,323 loose files; 1,323 archive entries, each with a loose twin |
| Load and save code | load: out of line; save: out of line |
| Load | 1,323 of 1,323 files |
| Save | own 1, derived 1,323 of 1,323 (a written derived save) |
| Status | whole |

## Inner workings

`rSoundStreamRequest::load` (0x1203730, a recorded body) frees the previous data, reads the file into `mpRawData` and checks `Magic` and `Version` as [rSoundRequest](rSoundRequest.md) does. Then:

1. `mSourceNum` and `mElementNum` come from the header, and `mpElement` points at `ElementOffset`. It allocates `mSourceNum` `SoundSource` objects.
2. Per source, the `StreamInfo` at `StreamInfoOffset` gives its path; the element whose `mSrcFileNameTableIndex` names the source is required. A disk read (`SOUND_STREAM_READ_DISK`) adds mode bits by `mDiskLocation`. When the sound system uses stream source packages and the location allows, one [rSoundStreamSourcePackage](rSoundStreamSourcePackage.md) of the request's own path is created and shared. A memory read (`SOUND_STREAM_READ_MEMORY`) creates the source now, from the package or as an [rSoundSource](rSoundSource.md) of the DTI in `StreamInfo`.
3. Each element's `mpSource` points at its source; the directional curves, their elements and the speakers are relocated from the image, an index of -1 becoming null.

`rSoundStreamRequest::loadEnd` (0x12042b0) prepares the memory sources in use for buffering and releases the others. `rSoundStreamRequest::save` (0x1204340, a recorded body) writes a header with the counts, labelled offsets to the tables, per source its path label, length, sample count, channels, sample rate, loop start and end, DTI and format, the elements with their pointers cleared, the speaker sets, speakers and curves with indices, and the sources' paths.

## References

```mermaid
--8<-- "diagrams/classes-soundstreamrequest.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundSource](rSoundSource.md) | member `mSourceResourceList` at 0x88; load-call by the DTI in the file |
| loads | [rSoundStreamSourcePackage](rSoundStreamSourcePackage.md) | member `mpStreamSourcePackage` at 0xf0; load-call in its load (1,322 placeholders) |
| held by | [rSoundAreaInfo](rSoundAreaInfo.md) | member `mpBgmSTQRes` at 0x1f8; created in its load; 25 paths in 12 of 24 sampled files |
| named by | [rSoundBossBgm](rSoundBossBgm.md) | 119 DTI ids in its file |
| loaded by | [rScheduler](../event-and-camera/rScheduler.md) | inner resource (147 loads); 6 paths |
| loaded by | [rStageInfo](../stage-and-map/rStageInfo.md), [rZone](../stage-and-map/rZone.md) | inner resources (601 and 15 loads); 20 paths in a `.zon` file |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 68 and 315 DTI ids |
| held by | [rArchive](../../formats/archive.md) | entries such as `menu.arc` and the events' `.arc` |

## Layout differences

The request's offsets are pointer-sized: 4 bytes on the PC, 8 on the PS4. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/event/st0100/st0100ev055/sound/stream/bgm/bgm_lobby/bgm_lobby.stqr` | 8,278 | `event/st0100/st0100ev055/sound/stream/bgm/bgm_lobby` |
| `nativePC/rom/pw/pw_f03_04/sound/stream/note/jp/pw/pw_f03_04/pw_f03_04.stqr` | 23,080 | `pw/pw_f03_04/sound/stream/note/jp/pw/pw_f03_04` |
| `menu.arc:sound\stream\ev\se\st0101\ev070\st0101ev070` | 176 packed, 849 unpacked | `nativePC/rom` |
