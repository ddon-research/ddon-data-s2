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
| [DTI](../../glossary.md#dti) id | `0x167dbbff` |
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
| [Load and save](../../glossary.md#load-and-save) code | load: out of line; save: out of line |
| Load | 1,323 of 1,323 files |
| Save | own 1, derived 1,323 of 1,323 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundStreamRequest::load` (0x1203730, a [recorded body](../../glossary.md#body)) frees the previous data, reads the file into `mpRawData` and checks `Magic` and `Version` as [rSoundRequest](rSoundRequest.md) does. Then:

1. `mSourceNum` and `mElementNum` come from the header, and `mpElement` points at `ElementOffset`. It allocates `mSourceNum` `SoundSource` objects.
2. Per source, the `StreamInfo` at `StreamInfoOffset` gives its path; the element whose `mSrcFileNameTableIndex` names the source is required. A disk read (`SOUND_STREAM_READ_DISK`) adds mode bits by `mDiskLocation`. When the sound system uses stream source packages and the location allows, one [rSoundStreamSourcePackage](rSoundStreamSourcePackage.md) of the request's own path is created and shared. A memory read (`SOUND_STREAM_READ_MEMORY`) creates the source now, from the package or as an [rSoundSource](rSoundSource.md) of the DTI in `StreamInfo`.
3. Each element's `mpSource` points at its source; the directional curves, their elements and the speakers are relocated from the image, an index of -1 becoming null.

`rSoundStreamRequest::loadEnd` (0x12042b0) prepares the memory sources in use for buffering and releases the others. `rSoundStreamRequest::save` (0x1204340, a recorded body) writes a header with the counts, labelled offsets to the tables, per source its path label, length, sample count, channels, sample rate, loop start and end, DTI and format, the elements with their pointers cleared, the speaker sets, speakers and curves with indices, and the sources' paths.

## Data model

<!-- data-model:generated begin -->
The classes `rSoundStreamRequest` holds its data in, from the DWARF layout records: 4 types with 72 fields, 4 of them created by its own code. This block is generated (`cargo xtask data-model`); the *Meaning* and *Places* cells and the text outside it are written by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundStreamRequest.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundStreamRequest::Element` |  |  | 49 |
| `rSoundStreamRequest::MyDTI` |  | `MtDTI` | 0 |
| `rSoundStreamRequest::SoundSource` |  |  | 14 |
| `rSoundStreamRequest::StreamInfo` |  |  | 9 |

### Fields of `rSoundStreamRequest`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpRawData` | `u8*` |  |  |
| 0x78 | `mElementNum` | `u32` |  |  |
| 0x80 | `mpElement` | `rSoundStreamRequest::Element*` |  |  |
| 0x88 | `mSourceResourceList` | `MtTypedArray<rSoundSource>` | 32 |  |
| 0xa8 | `mpWave` | `u8*` |  |  |
| 0xb0 | `mpSoundSource` | `rSoundStreamRequest::SoundSource*` |  |  |
| 0xb8 | `mSourceNum` | `u32` |  |  |
| 0xbc | `mLoadedSize` | `u32` |  |  |
| 0xc0 | `mpSpeakerSets` | `void*` |  |  |
| 0xc8 | `mpSpeakers` | `void*` |  |  |
| 0xd0 | `mpDirectionalCurves` | `void*` |  |  |
| 0xd8 | `mpDirectionalCurveElements` | `void*` |  |  |
| 0xe0 | `mSpeakerSetNum` | `u32` |  |  |
| 0xe4 | `mSpeakerNum` | `u32` |  |  |
| 0xe8 | `mDirectionalCurveNum` | `u32` |  |  |
| 0xec | `mDirectionalCurveElementNum` | `u32` |  |  |
| 0xf0 | `mpStreamSourcePackage` | `rSoundStreamSourcePackage*` |  |  |
| 0xf8 | `mpReqNoToIndexTbl` | `u16*` |  |  |
| 0x100 | `mReqNoToIndexTblNum` | `u16` |  |  |

### Nested types

#### `rSoundStreamRequest::Element`

A struct of 152 bytes (0x98); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mReqNo` | `u16` |  |  |
| 0x2 | `pad_0` | `s16` |  |  |
| 0x4 | `mCategory` | `u32` |  |  |
| 0x8 | `mCommand` | `u32` |  |  |
| 0xc | `mReadType` | `u32` |  |  |
| 0x10 | `mGlobal` | `u8` |  |  |
| 0x11 | `pad_01` | `u8` |  |  |
| 0x12 | `mID_1` | `s16` |  |  |
| 0x14 | `mID_2` | `s16` |  |  |
| 0x16 | `mID_3` | `s16` |  |  |
| 0x18 | `mPriority` | `u8` |  |  |
| 0x19 | `mPrioMode` | `u8` |  |  |
| 0x1a | `pad_02` | `s16` |  |  |
| 0x1c | `mLimit` | `u32` |  |  |
| 0x20 | `mLink` | `s16` |  |  |
| 0x22 | `mPan` | `s16` |  |  |
| 0x24 | `mVol` | `f32` |  |  |
| 0x28 | `mEffectSend` | `f32` |  |  |
| 0x2c | `mPitchShift` | `s32` |  |  |
| 0x30 | `mDelayTimer` | `u32` |  |  |
| 0x34 | `mBookingTimer` | `u32` |  |  |
| 0x38 | `mVolumeCurveID` | `s32` |  |  |
| 0x3c | `mEffectCurveID` | `s32` |  |  |
| 0x40 | `mDirectionalCurveID` | `s32` |  |  |
| 0x44 | `mTime` | `u32` |  |  |
| 0x48 | `mKillTime` | `u32` |  |  |
| 0x4c | `mFreeArea00_07` | `u32` |  |  |
| 0x50 | `mFreeArea08` | `u8` |  |  |
| 0x51 | `mFreeArea09` | `u8` |  |  |
| 0x52 | `mFreeArea10` | `u8` |  |  |
| 0x53 | `mFreeArea11` | `u8` |  |  |
| 0x54 | `mFreeArea12` | `s16` |  |  |
| 0x56 | `mFreeArea13` | `s16` |  |  |
| 0x58 | `mFreeArea14` | `s16` |  |  |
| 0x5a | `mFreeArea15` | `s16` |  |  |
| 0x5c | `mSrcFileNameTableIndex` | `s32` |  |  |
| 0x60 | `mDiskLocation` | `u32` |  |  |
| 0x64 | `mLFESend` | `f32` |  |  |
| 0x68 | `mCenterVolume` | `u32` |  |  |
| 0x6c | `mLFECurveID` | `s32` |  |  |
| 0x70 | `mEqNo` | `s16` |  |  |
| 0x72 | `mEqEffectNo` | `s16` |  |  |
| 0x74 | `mEffectNo` | `s16` |  |  |
| 0x76 | `pad_03` | `s16` |  |  |
| 0x78 | `mInteriorDistance` | `f32` |  |  |
| 0x7c | `mDopplerScaler` | `f32` |  |  |
| 0x80 | `mSpeakerSetIndex` | `s32` |  |  |
| 0x88 | `mpSpeakerSet` | `void*` |  |  |
| 0x90 | `mpSource` | `rSoundStreamRequest::SoundSource*` |  |  |

#### `rSoundStreamRequest::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundStreamRequest::SoundSource`

A class of 72 bytes (0x48); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpResourcePath` | `MT_CTSTR` |  |  |
| 0x8 | `mSampleNum` | `u32` |  |  |
| 0xc | `mChannelNum` | `u32` |  |  |
| 0x10 | `mSampleRate` | `u32` |  |  |
| 0x14 | `mStreamLength` | `u32` |  |  |
| 0x18 | `mLoopStart` | `s32` |  |  |
| 0x1c | `mLoopEnd` | `s32` |  |  |
| 0x20 | `mReadType` | `u32` |  |  |
| 0x24 | `mReadMode` | `u32` |  |  |
| 0x28 | `mDTIID` | `u32` |  |  |
| 0x2c | `mFormat` | `u32` |  |  |
| 0x30 | `mSourceIndex` | `u32` |  |  |
| 0x38 | `mpSource` | `rSoundSource*` |  |  |
| 0x40 | `mpStreamSourcePackage` | `rSoundStreamSourcePackage*` |  |  |

#### `rSoundStreamRequest::StreamInfo`

A struct of 40 bytes (0x28); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mPathOffset` | `uintptr` |  |  |
| 0x8 | `mStreamLength` | `u32` |  |  |
| 0xc | `mSampleNum` | `u32` |  |  |
| 0x10 | `mChannelNum` | `u32` |  |  |
| 0x14 | `mSampleRate` | `u32` |  |  |
| 0x18 | `mLoopStart` | `s32` |  |  |
| 0x1c | `mLoopEnd` | `s32` |  |  |
| 0x20 | `mDTIID` | `u32` |  |  |
| 0x24 | `mFormat` | `u32` |  |  |

### Enums

#### `rSoundStreamRequest::SOUND_STREAM_READ_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SOUND_STREAM_READ_MEMORY` | 0 |  |
| `SOUND_STREAM_READ_DISK` | 1 |  |

#### `rSoundStreamRequest::SOUND_STREAM_REQUEST_CATEGORY`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SOUND_STREAM_REQUEST_SE` | 0 |  |
| `SOUND_STREAM_REQUEST_BGM` | 1 |  |
| `SOUND_STREAM_REQUEST_ENV` | 2 |  |
| `SOUND_STREAM_REQUEST_VOICE` | 3 |  |
| `SOUND_STREAM_REQUEST_SYSTEM` | 4 |  |
| `SOUND_STREAM_REQUEST_EVENT` | 5 |  |
| `SOUND_STREAM_REQUEST_CATEGORY_NUM` | 6 |  |

#### `rSoundStreamRequest::SOUND_STREAM_REQUEST_COMMAND`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SOUND_COMMAND_BLANK` | 0 |  |
| `SOUND_COMMAND_STREAM_PLAY` | 1 |  |
| `SOUND_COMMAND_STREAM_STOP` | 2 |  |
| `SOUND_COMMAND_STREAM_PAUSE` | 3 |  |
| `SOUND_COMMAND_STREAM_BLANK` | 4 |  |
| `SOUND_COMMAND_STREAM_FADE_IN` | 5 |  |
| `SOUND_COMMAND_STREAM_FADE_OUT` | 6 |  |
| `SOUND_COMMAND_STREAM_MOVE_VOL_ABS` | 7 |  |
| `SOUND_COMMAND_STREAM_MOVE_VOL_REL` | 8 |  |
| `SOUND_COMMAND_STREAM_MOVE_VOL_RAT` | 9 |  |
| `SOUND_COMMAND_STREAM_PREPARE` | 10 |  |
| `SOUND_COMMAND_STREAM_RESUME` | 11 |  |

### Other resources it names

- [`rSoundSource`](rSoundSource.md)
- [`rSoundStreamSourcePackage`](rSoundStreamSourcePackage.md)

### Readers

- `cTalkMsgData::getVoiceReqResource` (`shared/cTalkMsgData.cpp`)
- `cpMotionSe::getChatStreamRequest` (`shared/cpMotionSe.cpp`)
- `cpMotionSe::getStreamRequest` (`shared/cpMotionSe.cpp`)
- `cpMotionSe::setChatVoice` (`shared/cpMotionSe.cpp`)
- `cpTalkPawn::loadSoundData` (`shared/cpTalkPawn.cpp`)
- `rSoundAreaInfo::load` (`shared/rSoundAreaInfo.cpp`)
- `sSound::NativeVoice::getSilentDetect` (`shared/sSound.cpp`)
- `sSound::NativeVoiceStreamPS4::getSilentDetect` (`shared/sSound.cpp`)
- `sSound::StreamVoice::getRequest` (`shared/sSound.cpp`)
- `sSound::enumStreamVoice` (`shared/sSound.cpp`)
- `sSound::extractFadeStream` (`shared/sSound.cpp`)
- `sSound::extractPlayStream` (`shared/sSound.cpp`)
- `sSound::extractResumeStream` (`shared/sSound.cpp`)
- `sSound::extractStopStream` (`shared/sSound.cpp`)
- `sSound::fadeOutStream` (`shared/sSound.cpp`)
- `sSound::getLowPriorityStreamVoice` (`shared/sSound.cpp`)
- `sSound::getStreamCurrentPlayPosition` (`shared/sSound.cpp`)
- `sSound::getStreamFreeArea` (`shared/sSound.cpp`)
- `sSound::getStreamStatus` (`shared/sSound.cpp`)
- `sSound::pauseStream` (`shared/sSound.cpp`)
- `sSound::requestStream` (`shared/sSound.cpp`)
- `sSound::resumeStream` (`shared/sSound.cpp`)
- `sSound::setStreamEffectVolumeRatio` (`shared/sSound.cpp`)
- `sSound::setStreamEntry` (`shared/sSound.cpp`)
- `sSound::setStreamFadeIn` (`shared/sSound.cpp`)
- and 49 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
<!-- data-model:statistics end -->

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
