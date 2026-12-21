---
status: reconstructed
---

# rSoundRequest

The table a game object plays its sound effects through: request elements that point into sound banks, with speaker sets, speakers and directional curves for positioning *(from the load and save: `Element`, `mBankList`, `rSoundSpeakerSetXml::SpeakerSet`, `Speaker`, `DirectionalCurve`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.srqr` |
| Version | `NativeFileVersion = 3` (`u32` at 0x4, after the magic `SRQR`); 3 in 64 of 64 sampled files |
| [DTI](../../glossary.md#dti) id | `0x1bcc4966` |
| [Base chain](../../glossary.md#base-chain) | `rSoundRequest : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/XFramework/rSoundRequest.h`](/recompilation/src/XFramework/rSoundRequest.h) |

## Status

| | |
| --- | --- |
| In scope | yes: the host translates the PC layout at staging (32-bit sound requests, `pc32`) |
| Files | 5,811 loose files; 5,811 archive entries, each with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: out-of-line |
| Load | 5,811 of 5,811 files |
| Save | own 63,; derived 5,811 of 5,811 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

`rSoundRequest::load` (0x1200810, a [recorded body](../../glossary.md#recorded-body)) frees the previous data, reads the whole file into `mpRawData` and checks its `ReadHeader`: `Magic` must be `NativeFileMagic` and `Version` `NativeFileVersion`, otherwise the data is freed and the load fails. `setup` (0x1200910) then fixes up the image and creates each bank the elements name into `mBankList`, and `createReqNoToIndexTbl` builds the lookup from request number to element.

`rSoundRequest::save` (0x1200f20, a recorded body) writes, when there are elements: a `WriteHeader` with the element, speaker-set, speaker, directional-curve and curve-element counts; labelled offsets to each table (-1 for an absent one); the elements with their bank, speaker-set and package pointers cleared; a label per bank and the banks' paths; then, 16-byte aligned, the speaker sets, the speakers, the directional curves and their elements, each cross-reference written as an index or -1.

## Data model

A sound request table is how a game object plays its sound effects: each `Element` is a request number the game asks for, the bank and program it plays, and how it is heard, with its category, volume, pan, pitch, priority and limits, the distance curves for volume and effect send, a directional curve, the equalizer and effect it goes through, and a speaker set. The load fixes up the file in place, creates every bank the requests name and builds the lookup from request number to element. [Sound](../../../explanation/resources/sound.md) follows a request from the game to the wave. 5,811 files.

<!-- data-model:generated begin -->
The classes `rSoundRequest` holds its data in: 2 types with 49 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSoundRequest.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| `rSoundRequest::Element` | One sound request: the number the game asks for, the bank program it plays, and its volume, pan, pitch, priority, limits, curves, sends and speaker set. |  | 49 |
| `rSoundRequest::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSoundRequest`

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x70 | `mpRawData` | `u8*` |  | The whole file as one block, fixed up in place by `setup`. |
| 0x78 | `mElementNum` | `u32` |  | The number of requests. |
| 0x80 | `mpElement` | `rSoundRequest::Element*` |  | The requests. |
| 0x88 | `mpSpeakerSets` | `void*` |  | The speaker sets, which place a sound on several speakers. *(inferred: the name)* |
| 0x90 | `mpSpeakers` | `void*` |  | The speakers of the sets. |
| 0x98 | `mpDirectionalCurves` | `void*` |  | The directional curves of the file. |
| 0xa0 | `mpDirectionalCurveElements` | `void*` |  | Their points. |
| 0xa8 | `mSpeakerSetNum` | `u32` |  | The number of speaker sets. |
| 0xac | `mSpeakerNum` | `u32` |  | The number of speakers. |
| 0xb0 | `mDirectionalCurveNum` | `u32` |  | The number of directional curves. |
| 0xb4 | `mDirectionalCurveElementNum` | `u32` |  | The number of their points. |
| 0xb8 | `mBankList` | `MtTypedArray<rSoundBank>` | 32 | The sound banks ([rSoundBank](rSoundBank.md)) the requests play from, created by `setup`. |
| 0xd8 | `mpReqNoToIndexTbl` | `u16*` |  | The lookup from a request number to its element, built by `createReqNoToIndexTbl`. |
| 0xe0 | `mReqNoToIndexTblNum` | `u16` |  | The size of that lookup. |

### Nested types

#### `rSoundRequest::Element`

A struct of 144 bytes (0x90); no base.

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mReqNo` | `u16` |  | The request's number, which the game asks for (as `cEmSoundTable::mSoundNo`); `createReqNoToIndexTbl` keys it. *(the join is inferred from the names)* |
| 0x2 | `mKey` | `u8` |  | The key (note) to play. *(inferred: the name)* |
| 0x3 | `mVelocity` | `u8` |  | The velocity to play with. *(inferred: the name)* |
| 0x4 | `mCategory` | `u32` |  | The sound's category, such as effect, voice or ambience. *(inferred: the name)* |
| 0x8 | `mCommand` | `u32` |  | The command to the sound system. *(inferred: the name)* |
| 0xc | `mGlobal` | `u8` |  | Whether the sound plays without a position. *(inferred: the name)* |
| 0xd | `pad_01` | `u8` |  | Padding. |
| 0xe | `mID_1` | `s16` |  | The first id that groups sounds for the limit. *(inferred: the name)* |
| 0x10 | `mID_2` | `s16` |  | The second. *(inferred: the name)* |
| 0x12 | `mID_3` | `s16` |  | The third. *(inferred: the name)* |
| 0x14 | `mPriority` | `u8` |  | The priority against other sounds. *(inferred: the name)* |
| 0x15 | `mPrioMode` | `u8` |  | How the priority is applied. *(inferred: the name)* |
| 0x16 | `pad_02` | `s16` |  | Padding. |
| 0x18 | `mLimit` | `u32` |  | The most of these sounds that play at once. *(inferred: the name)* |
| 0x1c | `mLink` | `s16` |  | A request played with this one. *(inferred: the name)* |
| 0x1e | `mProgramNo` | `s16` |  | The bank program to play. *(inferred: the name, as `rSoundBank::Program::mProgramNumber`)* |
| 0x20 | `mPan` | `s16` |  | The stereo position. *(inferred: the name)* |
| 0x22 | `pad_04` | `s16` |  | Padding. |
| 0x24 | `mVol` | `f32` |  | The volume. *(inferred: the name)* |
| 0x28 | `mEffectSend` | `f32` |  | The send to the effects (reverb). *(inferred: the name)* |
| 0x2c | `mPitchShift` | `s32` |  | The pitch shift. *(inferred: the name)* |
| 0x30 | `mDelayTimer` | `u32` |  | The delay before the sound starts. *(inferred: the name)* |
| 0x34 | `mBookingTimer` | `u32` |  | How long a request waits to be played. *(inferred: the name)* |
| 0x38 | `mVolumeCurveID` | `s32` |  | The volume curve over distance, a list of [rSoundCurveSet](rSoundCurveSet.md). *(inferred: the name)* |
| 0x3c | `mEffectCurveID` | `s32` |  | The effect-send curve over distance. *(inferred: the name)* |
| 0x40 | `mDirectionalCurveID` | `s32` |  | The directional curve, by its id. *(inferred: the name)* |
| 0x44 | `mFreeArea00_07` | `u32` |  | Eight free bits. *(inferred: the name)* |
| 0x48 | `mFreeArea08` | `u8` |  | A free byte. *(inferred: the name)* |
| 0x49 | `mFreeArea09` | `u8` |  | A free byte. |
| 0x4a | `mFreeArea10` | `u8` |  | A free byte. |
| 0x4b | `mFreeArea11` | `u8` |  | A free byte. |
| 0x4c | `mFreeArea12` | `s16` |  | A free value. *(inferred: the name)* |
| 0x4e | `mFreeArea13` | `s16` |  | A free value. |
| 0x50 | `mFreeArea14` | `s16` |  | A free value. |
| 0x52 | `mFreeArea15` | `s16` |  | A free value. |
| 0x54 | `mBankFileNameTableIndex` | `s32` |  | The bank the request plays from, an index into the file's bank paths. |
| 0x58 | `mpBank` | `rSoundBank*` |  | That bank, set by `setup`. |
| 0x60 | `mpPackage` | `cResource*` |  | A package resource the bank comes from. *(inferred: the name)* |
| 0x68 | `mLFESend` | `f32` |  | The send to the low-frequency channel. *(inferred: the name)* |
| 0x6c | `mLFECurveID` | `s32` |  | The low-frequency curve over distance. *(inferred: the name)* |
| 0x70 | `mCenterVolume` | `u32` |  | The volume on the centre speaker. *(inferred: the name)* |
| 0x74 | `mEqNo` | `s16` |  | The equalizer preset ([rSoundEQ](rSoundEQ.md)). *(inferred: the name)* |
| 0x76 | `mEqEffectNo` | `s16` |  | The equalizer effect. *(inferred: the name)* |
| 0x78 | `mEffectNo` | `s16` |  | The effect, such as a reverb ([rSoundReverb](rSoundReverb.md)). *(inferred: the name)* |
| 0x7a | `pad_03` | `s16` |  | Padding. |
| 0x7c | `mInteriorDistance` | `f32` |  | The distance within which the sound is heard as all around the listener. *(inferred: the name)* |
| 0x80 | `mDopplerScaler` | `f32` |  | The strength of the Doppler effect. *(inferred: the name)* |
| 0x84 | `mSpeakerSetIndex` | `s32` |  | The speaker set, an index into the file's sets, or -1. |
| 0x88 | `mpSpeakerSet` | `void*` |  | That set, set by `setup`. |

#### `rSoundRequest::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Enums

#### `rSoundRequest::SOUND_REQUEST_CATEGORY`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SOUND_REQUEST_SE` | 0 |  |
| `SOUND_REQUEST_ENV` | 1 |  |
| `SOUND_REQUEST_VOICE` | 2 |  |
| `SOUND_REQUEST_SYSTEM` | 3 |  |
| `SOUND_REQUEST_CATEGORY_NUM` | 4 |  |

### Other resources it names

- [`rSoundBank`](rSoundBank.md)

### Readers

- `aStage::getSoundAttributeRequest` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `cMenuBreakupParty::moveBreakupParty` (`recompilation/src/DD_ONLINE/prog/cMenuBase.cpp`)
- `cMenuDialogFlow::setDialogSE` (`recompilation/src/DD_ONLINE/prog/cMenuSupport.cpp`)
- `cOmComponent::initMotionSe` (`recompilation/src/DD_ONLINE/prog/cOmComponent.cpp`)
- `cParticleManager::getSoundRequest` (`recompilation/src/XFramework/cParticleManager.cpp`)
- `cPlActWpnBow::initChargeEfct` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cPlActWpnBow::requestScopeSeBgn` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cPlActWpnBow::requestScopeSeEnd` (`recompilation/src/DD_ONLINE/prog/cHumanActBow.cpp`)
- `cPlayerLoadManager::setWeaponMotSe` (`recompilation/src/DD_ONLINE/prog/cPlayerLoadManager.cpp`)
- `cSoundPhysicsRigidBody::getSeRequestParam` (`recompilation/src/XFramework/cSoundPhysicsRigidBody.cpp`)
- `cWSCSound::updateCmd` (`recompilation/src/DD_ONLINE/prog/rWeatherScript.cpp`)
- `cpErosionEnemyBase::setErosionSoundRes` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemyBase.cpp`)
- `cpErosionSuperEnemy::setErosionSuperSoundRes` (`recompilation/src/DD_ONLINE/prog/cpErosionEnemy.cpp`)
- `cpJob03::changeArrowType` (`recompilation/src/DD_ONLINE/prog/cpJob03.cpp`)
- `cpJob03::setupCustomData` (`recompilation/src/DD_ONLINE/prog/cpJob03.cpp`)
- `cpJob07::callbackCaughtTest` (`recompilation/src/DD_ONLINE/prog/cpJob07.cpp`)
- `cpJob07::callbackDamageTest` (`recompilation/src/DD_ONLINE/prog/cpJob07.cpp`)
- `cpJob08::setupCustomData` (`recompilation/src/DD_ONLINE/prog/cpJob08.cpp`)
- `cpJob09::endGoldBody` (`recompilation/src/DD_ONLINE/prog/cpJob09.cpp`)
- `cpJob09::finishAlchemyCoreEffec` (`recompilation/src/DD_ONLINE/prog/cpJob09.cpp`)
- `cpJob10::reqDispNoSpirit` (`recompilation/src/DD_ONLINE/prog/cpjob10.cpp`)
- `cpJobBase::setJobSe` (`recompilation/src/DD_ONLINE/prog/cpJobBase.cpp`)
- `cpMotionSe::getRequest` (`recompilation/src/DD_ONLINE/prog/cpMotionSe.cpp`)
- `cpMotionSe::setMotionSeVoice` (`recompilation/src/DD_ONLINE/prog/cpMotionSe.cpp`)
- `cpMotionSe::setMotionSeVoicePawn` (`recompilation/src/DD_ONLINE/prog/cpMotionSe.cpp`)
- and 126 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
No value source: the reconstruction's own `load` ran over 5,811 files of this class, and no value of them is recorded; ddon-extractor's JSON has none of them. Generated from the client's files; do not edit by hand.

<!-- data-model:statistics end -->

## References

rSoundRequest has 14 resource neighbours, too many for one diagram; the category graph on [About how the resources connect](../../../explanation/resources/connectedness.md) shows the links between [the categories](../index.md#the-categories) instead.

| Direction | Class | Kind |
| --- | --- | --- |
| loads | [rSoundBank](rSoundBank.md) | member `mBankList` at 0xb8; load-call in `setup`; 37 paths in 24 of 24 sampled files |
| loads | rSoundRequest (itself) | 22 paths in 22 of 24 sampled files |
| loads | [rSoundSourceMSADPCM](rSoundSourceMSADPCM.md) | inner resources through its banks ([placeholders](../../glossary.md#placeholder)) |
| held by | [rSoundAreaInfo](rSoundAreaInfo.md) | member `mpAttributeSTQRes[32]` at 0xf0; created in its load (0x6eb650); 98 paths |
| held by | [rSoundSequenceSe](rSoundSequenceSe.md) | member `mpRequest` at 0x70; 24 paths in 24 of 24 sampled files |
| held by | [rEffectList](../effect/rEffectList.md) | member `ResourceInfo::mpSoundRequest` at 0x58 |
| loaded by | [rWeatherParamInfoTbl](../stage-and-map/rWeatherParamInfoTbl.md) | created in its `loadData` (0x714970) |
| loaded by | [rStageInfo](../stage-and-map/rStageInfo.md), [rZone](../stage-and-map/rZone.md), [rGUI](../gui-and-text/rGUI.md) | inner resources (2,042, 796 and 1 loads); 21 paths in `.zon` files |
| named by | [rShlParamList](../game-data-other/rShlParamList.md) | 163 paths in 23 of 24 sampled `.shl` |
| named by | [rOmParam](../game-data-tables/rOmParam.md), [rWeatherInfoTbl](../stage-and-map/rWeatherInfoTbl.md), [rWeaponResTable](../game-data-tables/rWeaponResTable.md), [rWepCateResTbl](../game-data-tables/rWepCateResTbl.md) | 160, 32, 12 and 6 DTI ids |
| named by | [rArchiveListArray](../archive-and-container/rArchiveListArray.md), [rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md) | 215 and 1,017 DTI ids |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries such as `Human.arc` and `MyRoom.arc` |

## Layout differences

The request tables hold pointer-sized offsets and pointers: 4 bytes on the PC, 8 on the PS4. The host's `pc32` translation widens them at staging ([PS4 and PC](../../../explanation/resources/ps4-and-pc.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/EM/EM010100/sound/se/em/em010100/se/em010100.srqr` | 3,264 | `EM/EM010100/sound/se/em/em010100/se` |
| `nativePC/rom/stage/st0200/st0200/sound/se/mt/mt_grass/mt_grass.srqr` | 1,984 | `stage/st0200/st0200/sound/se/mt/mt_grass` |
| `Human.arc:sound\se\hm\hm_com\hm_com` | 1,456 packed, 15,504 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/sound/se/em/em010100/se/em010100.srqr.json`](/client/02030004-v2/EM/EM010100/sound/se/em/em010100/se/em010100.srqr.json).
