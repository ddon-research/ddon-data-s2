---
status: reconstructed
---

# rSoundStreamRequest

The table for streamed sound, music and spoken lines: stream sources with their length, sample count, channels, rate and loop points, the request elements that play them from memory or disk, and speakers and directional curves *(from the load and save's `StreamInfo`, `Element`, `SoundSource` records; the uses are [inferred](../../glossary.md#inferred) from the files' folders `sound/stream/bgm` and `sound/stream/note`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.stqr` |
| Version | `NativeFileVersion = 2` (`u32` at 0x4, after the magic `STQR`); 2 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x167dbbff` |
| [Base chain](../../glossary.md#base-chain) | `rSoundStreamRequest : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/XFramework/rSoundStreamRequest.h`](/recompilation/src/XFramework/rSoundStreamRequest.h) |

## Status

!!! note "Stream sources"
    Its stream source packages have no file in the corpus, so the [harness](../../glossary.md#harness) places [placeholders](../../glossary.md#placeholder) for them.

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit sound requests, `pc32`) |
| Files | 1,323 loose files; 1,323 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 1,323 of 1,323 files |
| Save | own 1,; derived 1,323 of 1,323 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundStreamRequest::load` (0x1203730, a [recorded body](../../glossary.md#recorded-body)) frees the previous data, reads the file into `mpRawData` and checks `Magic` and `Version` as [rSoundRequest](rSoundRequest.md) does. Then:

1. `mSourceNum` and `mElementNum` come from the header, and `mpElement` points at `ElementOffset`. It allocates `mSourceNum` `SoundSource` objects.
2. Per source, the `StreamInfo` at `StreamInfoOffset` gives its path; the element whose `mSrcFileNameTableIndex` names the source is required. A disk read (`SOUND_STREAM_READ_DISK`) adds mode bits by `mDiskLocation`. When the sound system uses stream source packages and the location allows, one [rSoundStreamSourcePackage](rSoundStreamSourcePackage.md) of the request's own path is created and shared. A memory read (`SOUND_STREAM_READ_MEMORY`) creates the source now, from the package or as an [rSoundSource](rSoundSource.md) of the DTI in `StreamInfo`.
3. Each element's `mpSource` points at its source; the directional curves, their elements and the speakers are relocated from the image, an index of -1 becoming null.

`rSoundStreamRequest::loadEnd` (0x12042b0) prepares the memory sources in use for buffering and releases the others. `rSoundStreamRequest::save` (0x1204340, a recorded body) writes a header with the counts, labelled offsets to the tables, per source its path label, length, sample count, channels, sample rate, loop start and end, DTI and format, the elements with their pointers cleared, the speaker sets, speakers and curves with indices, and the sources' paths.

## Data model

A stream request table plays what is too long to hold in a bank: music, ambience and spoken lines. Its sources are the streamed waves, each with its path, length, sample count, channels, rate and loop points; its elements are the request numbers the game asks for, each tied to one source and read from memory or from disk, with the same hearing settings as an ordinary request. The load creates the memory sources at once and leaves the disk ones to be read as they play. [Sound](../../../explanation/resources/sound.md) places it beside the banks. 1,323 files.

<!-- data-model:generated begin -->
The classes `rSoundStreamRequest` holds its data in: 4 types with 72 fields; of the types, its own code names 4 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundStreamRequest.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundStreamRequest::Element` | One stream request: the number the game asks for, its source, how and where it is read, and its volume, pan, pitch, priority, timers, curves and sends. |  | 49 |
| `rSoundStreamRequest::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |
| `rSoundStreamRequest::SoundSource` | One streamed wave as the game holds it: its path, length, sample count, channels, rate, loop and how it is read. |  | 14 |
| `rSoundStreamRequest::StreamInfo` | One streamed wave as the file gives it: its path and its length, sample count, channels, rate, loop, class and format. |  | 9 |

### Fields of `rSoundStreamRequest`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpRawData` | `u8*` |  | The whole file as one block. |
| 0x78 | `mElementNum` | `u32` |  | The number of requests. |
| 0x80 | `mpElement` | `rSoundStreamRequest::Element*` |  | The requests, at the header's `ElementOffset`. |
| 0x88 | `mSourceResourceList` | `MtTypedArray<rSoundSource>` | 32 | The sound sources the requests read from memory, created on load. |
| 0xa8 | `mpWave` | `u8*` |  | The wave data held in memory. *(inferred: the name)* |
| 0xb0 | `mpSoundSource` | `rSoundStreamRequest::SoundSource*` |  | The `mSourceNum` sources, one `SoundSource` each. |
| 0xb8 | `mSourceNum` | `u32` |  | The number of sources. |
| 0xbc | `mLoadedSize` | `u32` |  | The bytes loaded so far. *(inferred: the name)* |
| 0xc0 | `mpSpeakerSets` | `void*` |  | The speaker sets. |
| 0xc8 | `mpSpeakers` | `void*` |  | Their speakers. |
| 0xd0 | `mpDirectionalCurves` | `void*` |  | The directional curves. |
| 0xd8 | `mpDirectionalCurveElements` | `void*` |  | Their points. |
| 0xe0 | `mSpeakerSetNum` | `u32` |  | The number of speaker sets. |
| 0xe4 | `mSpeakerNum` | `u32` |  | The number of speakers. |
| 0xe8 | `mDirectionalCurveNum` | `u32` |  | The number of directional curves. |
| 0xec | `mDirectionalCurveElementNum` | `u32` |  | The number of their points. |
| 0xf0 | `mpStreamSourcePackage` | `rSoundStreamSourcePackage*` |  | The [rSoundStreamSourcePackage](rSoundStreamSourcePackage.md) of the request's own path, when the sound system uses packages. |
| 0xf8 | `mpReqNoToIndexTbl` | `u16*` |  | The lookup from a request number to its element. |
| 0x100 | `mReqNoToIndexTblNum` | `u16` |  | The size of that lookup. |

### Nested types

#### `rSoundStreamRequest::Element`

A struct of 152 bytes (0x98); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mReqNo` | `u16` |  | The request's number, which the game asks for. *(inferred: the name)* |
| 0x2 | `pad_0` | `s16` |  | Padding. |
| 0x4 | `mCategory` | `u32` |  | The sound's category, such as music or voice. *(inferred: the name)* |
| 0x8 | `mCommand` | `u32` |  | The command to the sound system. *(inferred: the name)* |
| 0xc | `mReadType` | `u32` |  | Whether the wave is read from memory (`SOUND_STREAM_READ_MEMORY`) or from disk (`SOUND_STREAM_READ_DISK`). |
| 0x10 | `mGlobal` | `u8` |  | Whether the sound plays without a position. *(inferred: the name)* |
| 0x11 | `pad_01` | `u8` |  | Padding. |
| 0x12 | `mID_1` | `s16` |  | The first id that groups sounds for the limit. *(inferred: the name)* |
| 0x14 | `mID_2` | `s16` |  | The second. *(inferred: the name)* |
| 0x16 | `mID_3` | `s16` |  | The third. *(inferred: the name)* |
| 0x18 | `mPriority` | `u8` |  | The priority against other sounds. *(inferred: the name)* |
| 0x19 | `mPrioMode` | `u8` |  | How the priority is applied. *(inferred: the name)* |
| 0x1a | `pad_02` | `s16` |  | Padding. |
| 0x1c | `mLimit` | `u32` |  | The most of these that play at once. *(inferred: the name)* |
| 0x20 | `mLink` | `s16` |  | A request played with this one. *(inferred: the name)* |
| 0x22 | `mPan` | `s16` |  | The stereo position. *(inferred: the name)* |
| 0x24 | `mVol` | `f32` |  | The volume. *(inferred: the name)* |
| 0x28 | `mEffectSend` | `f32` |  | The send to the effects. *(inferred: the name)* |
| 0x2c | `mPitchShift` | `s32` |  | The pitch shift. *(inferred: the name)* |
| 0x30 | `mDelayTimer` | `u32` |  | The delay before it starts. *(inferred: the name)* |
| 0x34 | `mBookingTimer` | `u32` |  | How long a request waits to be played. *(inferred: the name)* |
| 0x38 | `mVolumeCurveID` | `s32` |  | The volume curve over distance. *(inferred: the name)* |
| 0x3c | `mEffectCurveID` | `s32` |  | The effect-send curve. *(inferred: the name)* |
| 0x40 | `mDirectionalCurveID` | `s32` |  | The directional curve. *(inferred: the name)* |
| 0x44 | `mTime` | `u32` |  | A play time. *(inferred: the name)* |
| 0x48 | `mKillTime` | `u32` |  | The time after which the sound is stopped. *(inferred: the name)* |
| 0x4c | `mFreeArea00_07` | `u32` |  | Eight free bits. *(inferred: the name)* |
| 0x50 | `mFreeArea08` | `u8` |  | A free byte. *(inferred: the name)* |
| 0x51 | `mFreeArea09` | `u8` |  | A free byte. |
| 0x52 | `mFreeArea10` | `u8` |  | A free byte. |
| 0x53 | `mFreeArea11` | `u8` |  | A free byte. |
| 0x54 | `mFreeArea12` | `s16` |  | A free value. *(inferred: the name)* |
| 0x56 | `mFreeArea13` | `s16` |  | A free value. |
| 0x58 | `mFreeArea14` | `s16` |  | A free value. |
| 0x5a | `mFreeArea15` | `s16` |  | A free value. |
| 0x5c | `mSrcFileNameTableIndex` | `s32` |  | The source the request plays, an index into the sources; `load` requires one element per source. |
| 0x60 | `mDiskLocation` | `u32` |  | Where a disk read finds the wave, which adds mode bits and decides whether a package may be used. |
| 0x64 | `mLFESend` | `f32` |  | The send to the low-frequency channel. *(inferred: the name)* |
| 0x68 | `mCenterVolume` | `u32` |  | The volume on the centre speaker. *(inferred: the name)* |
| 0x6c | `mLFECurveID` | `s32` |  | The low-frequency curve. *(inferred: the name)* |
| 0x70 | `mEqNo` | `s16` |  | The equalizer preset. *(inferred: the name)* |
| 0x72 | `mEqEffectNo` | `s16` |  | The equalizer effect. *(inferred: the name)* |
| 0x74 | `mEffectNo` | `s16` |  | The effect, such as a reverb. *(inferred: the name)* |
| 0x76 | `pad_03` | `s16` |  | Padding. |
| 0x78 | `mInteriorDistance` | `f32` |  | The distance within which the sound is all around the listener. *(inferred: the name)* |
| 0x7c | `mDopplerScaler` | `f32` |  | The strength of the Doppler effect. *(inferred: the name)* |
| 0x80 | `mSpeakerSetIndex` | `s32` |  | The speaker set, an index, or -1. |
| 0x88 | `mpSpeakerSet` | `void*` |  | That set, relocated by `load`. |
| 0x90 | `mpSource` | `rSoundStreamRequest::SoundSource*` |  | The request's source, set by `load`. |

#### `rSoundStreamRequest::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

#### `rSoundStreamRequest::SoundSource`

A class of 72 bytes (0x48); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mpResourcePath` | `MT_CTSTR` |  | The wave's path, from its `StreamInfo`. |
| 0x8 | `mSampleNum` | `u32` |  | The number of samples. |
| 0xc | `mChannelNum` | `u32` |  | The number of channels. |
| 0x10 | `mSampleRate` | `u32` |  | The sample rate, in hertz. |
| 0x14 | `mStreamLength` | `u32` |  | The wave's length, in bytes. *(inferred: the name)* |
| 0x18 | `mLoopStart` | `s32` |  | The sample the loop starts at. *(inferred: the name)* |
| 0x1c | `mLoopEnd` | `s32` |  | The sample the loop ends at. *(inferred: the name)* |
| 0x20 | `mReadType` | `u32` |  | Memory or disk, as the request's. |
| 0x24 | `mReadMode` | `u32` |  | The read's mode bits, from the disk location. *(inferred: the name and the load)* |
| 0x28 | `mDTIID` | `u32` |  | The source's class id. |
| 0x2c | `mFormat` | `u32` |  | The wave's format. *(inferred: the name)* |
| 0x30 | `mSourceIndex` | `u32` |  | The source's index. *(inferred: the name)* |
| 0x38 | `mpSource` | `rSoundSource*` |  | The [rSoundSource](rSoundSource.md) created for a memory read. |
| 0x40 | `mpStreamSourcePackage` | `rSoundStreamSourcePackage*` |  | The package the source is read from, if any. |

#### `rSoundStreamRequest::StreamInfo`

A struct of 40 bytes (0x28); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mPathOffset` | `uintptr` |  | The wave's path, an offset into the file. |
| 0x8 | `mStreamLength` | `u32` |  | The wave's length, in bytes. *(inferred: the name)* |
| 0xc | `mSampleNum` | `u32` |  | The number of samples. |
| 0x10 | `mChannelNum` | `u32` |  | The number of channels. |
| 0x14 | `mSampleRate` | `u32` |  | The sample rate, in hertz. |
| 0x18 | `mLoopStart` | `s32` |  | The sample the loop starts at. *(inferred: the name)* |
| 0x1c | `mLoopEnd` | `s32` |  | The sample the loop ends at. *(inferred: the name)* |
| 0x20 | `mDTIID` | `u32` |  | The class of the source to create. |
| 0x24 | `mFormat` | `u32` |  | The wave's format. *(inferred: the name)* |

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

- `aMenu::load` (`recompilation/src/DD_ONLINE/prog/aMenu.cpp`)
- `cTalkMsgData::getVoiceReqResource` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::setVoiceReqTblCore` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkMsgData::setVoiceReqTblFromQuest` (`recompilation/src/DD_ONLINE/prog/cTalkMsgData.cpp`)
- `cTalkStateInn::routineDisp` (`recompilation/src/DD_ONLINE/prog/cTalkStateInn.cpp`)
- `cTalkStateRecoverWeak::routineDisp` (`recompilation/src/DD_ONLINE/prog/cTalkStateRecoverWeak.cpp`)
- `cpCharacterEdit::setupVoice` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `cpMotionSe::getChatStreamRequest` (`recompilation/src/DD_ONLINE/prog/cpMotionSe.cpp`)
- `cpMotionSe::getStreamRequest` (`recompilation/src/DD_ONLINE/prog/cpMotionSe.cpp`)
- `cpMotionSe::setChatVoice` (`recompilation/src/DD_ONLINE/prog/cpMotionSe.cpp`)
- `cpTalk::setVoiceData` (`recompilation/src/DD_ONLINE/prog/cpTalk.cpp`)
- `cpTalkPartnerPawn::loadSoundData` (`recompilation/src/DD_ONLINE/prog/cpTalkPartnerPawn.cpp`)
- `cpTalkPawn::loadSoundData` (`recompilation/src/DD_ONLINE/prog/cpTalkPawn.cpp`)
- `nSoundTrigger::cStreamContents::copyAToB` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `nSoundTrigger::cStreamContents::copyBToA` (`recompilation/src/DD_ONLINE/prog/uSoundTrigger.cpp`)
- `rSoundAreaInfo::load` (`recompilation/src/DD_ONLINE/prog/rSoundAreaInfo.cpp`)
- `sAIPawnTalkMgr::updatePawnTalkMessageNode` (`recompilation/src/DD_ONLINE/prog/sAIPawnTalkMgr.cpp`)
- `sEventManager::loadResourceFSM` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sSound::NativeVoice::getSilentDetect` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::NativeVoiceStreamPS4::getSilentDetect` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::StreamEntry::getStreamRequest` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::StreamEntry::setStreamRequest` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::StreamVoice::getRequest` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::VoiceAccessor::getFreeArea` (`recompilation/src/XFramework/sSound.cpp`)
- `sSound::enumStreamVoice` (`recompilation/src/XFramework/sSound.cpp`)
- and 86 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 1,323 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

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
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `menu.arc` and the events' `.arc` |

## Layout differences

The request's offsets are pointer-sized: 4 bytes on the PC, 8 on the PS4. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/event/st0100/st0100ev055/sound/stream/bgm/bgm_lobby/bgm_lobby.stqr` | 8,278 | `event/st0100/st0100ev055/sound/stream/bgm/bgm_lobby` |
| `nativePC/rom/pw/pw_f03_04/sound/stream/note/jp/pw/pw_f03_04/pw_f03_04.stqr` | 23,080 | `pw/pw_f03_04/sound/stream/note/jp/pw/pw_f03_04` |
| `menu.arc:sound\stream\ev\se\st0101\ev070\st0101ev070` | 176 packed, 849 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Quests](../../../explanation/features/quests.md), [NPCs and dialogue](../../../explanation/features/npcs.md) and [Events, cutscenes and the scenario](../../../explanation/features/events.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/event/st0100/st0100ev055/sound/stream/bgm/bgm_lobby/bgm_lobby.stqr.json`](/client/02030004-v2/event/st0100/st0100ev055/sound/stream/bgm/bgm_lobby/bgm_lobby.stqr.json).
