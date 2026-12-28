---
status: reconstructed
---

# rEventParam

The list of the game's cut-scene events: per event its [stage](../../glossary.md#stage) and number, the script file, the [quest](../../glossary.md#quest), the fades and the sub-mixer around it, and the objects it places *([inferred](../../glossary.md#inferred) from the record fields `mStage`, `mEvNo`, `mFname`, `mQuestId`, `mStartFadeType` and from the paths in `event_list.evp`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.evp` |
| Version | 18 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x3934a1ba` |
| [Base chain](../../glossary.md#base-chain) | `rEventParam : rTbl2Base : cResource : MtObject` |
| Category | [Event and camera](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rEventParam.h`](/recompilation/src/DD_ONLINE/prog/rEventParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose file; 1 archive entry |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 1 of 1 file |
| Save | derived 1 of 1 (a written derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cEventParam` records. `rEventParam::load` (0x673f80, a [recorded body](../../glossary.md#recorded-body)) reads the `u32` version and compares it with `getDataVersion()`, reads the `u32` record count, allocates the records and calls `loadData` for each.

`rEventParam::loadData` (0x673bb0, a [harness-verified](../../glossary.md#harness-verified) [approximate body](../../glossary.md#approximate-body)) reads per record, in order: `mType`, `mStage`, `mEvNo`, `mFlag`, `mFname`, `mQuestId`, `mLightCtrl`, `mStartFadeType`, `mEndFadeType`, `mSubMixerBefore`, `mSubMixerAfter`, `mOmAQCScale`; then a `u32` count and that many `cEventParam::cOmList` entries, each read by `cOmList::load` and added with `addOmList`.

## Sample values

`nativePC/rom/base/event/event_list.evp` (15,479 bytes): 235 records of `cEventParam` (80 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| Field | Record 0 | Record 1 | Record 2 | Record 3 | Record 4 |
| --- | --- | --- | --- | --- | --- |
| `mType` | 2 | 2 | 2 | 2 | 2 |
| `mStage` | 100 | 100 | 100 | 100 | 100 |
| `mEvNo` | 10 | 15 | 20 | 25 | 30 |
| `mFlag` | 0 | 0 | 0 | 0 | 0 |
| `mQuestId` | 0 | 0 | 0 | 0 | 0 |
| `mLightCtrl` | 0 | 0 | 0 | 0 | 0 |
| `mStartFadeType` | 0 | 0 | 0 | 0 | 0 |
| `mEndFadeType` | 0 | 0 | 0 | 0 | 0 |

The first 8 of 13 members. 1 member the dump does not print and the extractor does not name is left out. [ddon-extractor](../../glossary.md#ddon-extractor)'s JSON agrees on all 2,585 values compared.

## Data model

`event_list.evp` is the game's register of cut scenes: one `cEventParam` record per event, 235 in all, which the event manager looks up by stage and event number. A record says what kind of event it is (a cut-in, a pre-rendered movie or a scripted event run by a state machine, the last 188 of them), which stage it belongs to, which [rScheduler](rScheduler.md) timeline plays it, and how it treats the world around it: the lights, the fades in and out, the sound sub-mixer while it plays and after, and whether the party waits for every member. Each record ends with a list of `cEventParam::cOmList` entries, the stage objects the event hides, updates or loads for the cut scene, each named by its object id and its place in the stage's layout. The stage numbers resolve through the stage list: the Audience Chamber (stage 201) holds 48 events, [Lestania](../../glossary.md#lestania) (100) 25. [Events, cutscenes and the scenario](../../../explanation/features/events.md) follows an event from its request to its end.

<!-- data-model:generated begin -->
The classes `rEventParam` holds its data in: 3 types with 19 fields; of the types, its own code names 3 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rEventParam.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cEventParam`](../../data-classes/event-and-camera/cEventParam.md) | One cut-scene event: its kind (cut-in, movie or script), its stage and number, its scheduler file, its light, fade and sound settings and the stage objects it controls; 235 events over 62 stages. | `MtObject` | 14 |
| [`cEventParam::cOmList`](../../data-classes/event-and-camera/cEventParam.cOmList.md) | One stage object an event controls: its object id, what the event does with it (hide, leave unset, update or load) and where its layout puts it. | `MtObject` | 5 |
| `rEventParam::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rEventParam`

No data members.

### Nested types

#### `rEventParam::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cEventParam` | 14 | 80 | [`cEventParam`](../../data-classes/event-and-camera/cEventParam.md) |
| `cEventParam::cOmList` | 5 | 24 | [`cEventParam::cOmList`](../../data-classes/event-and-camera/cEventParam.cOmList.md) |

### Readers

- `aStage::isPartyLoadFinish` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::stopMoveUnitLight` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `aStage::stopMoveUnitOm` (`recompilation/src/DD_ONLINE/prog/aStage.cpp`)
- `cQuestTask::cQuestProcess::resultEventExec` (`recompilation/src/DD_ONLINE/prog/cQuestProcess.cpp`)
- `rTbl2<cEventParam>::allocData` (`recompilation/src/DD_ONLINE/prog/rEventParam.cpp`)
- `sEventManager::clear` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::getEventID` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::getEventParam` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::getEventStage` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::isSyncEventAll` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::loadCmnResource` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::reqPlay` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::requestEvent` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::requestEventJumpStage` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::reserveEvent` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sEventManager::reserveEventExec` (`recompilation/src/DD_ONLINE/prog/sEventManager.cpp`)
- `sOmManager::startCutscene` (`recompilation/src/DD_ONLINE/prog/sOmManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rEventParam`, which the export leaves out
- `uDDOActorModelEm::initEnemy` (`recompilation/src/DD_ONLINE/prog/uDDOActorModelEm.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 235 records of `cEventParam` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 2,585 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 235 | 235 | 235 | 235 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/base/event/*.evp` | 1 | 235 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mType` | 0x8 | 235 | 3 | `0` | `2` | `2` (188), `0` (35), `1` (12) |
| `mStage` | 0xa | 235 | 62 | `100` (Lestania) | `940` (Leo's Hideout) | `201` (Audience Chamber) (48), `100` (Lestania) (25), `120` (Farana Plains) (11) |
| `mEvNo` | 0xc | 235 | 53 | `0` | `300` | `0` (55), `5` (43), `10` (22) |
| `mFlag` | 0xe | 235 | 7 | `0` | `80` | `0` (155), `8` (42), `16` (29) |
| `mQuestId` | 0x18 | 235 | 1 | `0` | `0` | `0` (235) |
| `mLightCtrl` | 0x1c | 235 | 3 | `0` | `3` | `0` (217), `1` (13), `3` (5) |
| `mStartFadeType` | 0x20 | 235 | 2 | `0` | `1` | `0` (233), `1` (2) |
| `mEndFadeType` | 0x21 | 235 | 2 | `0` | `1` | `0` (232), `1` (3) |
| `mSubMixerBefore` | 0x22 | 235 | 3 | `-1` | `85` | `-1` (198), `81` (36), `85` (1) |
| `mSubMixerAfter` | 0x24 | 235 | 3 | `-1` | `86` | `-1` (198), `82` (36), `86` (1) |
| `mOmAQCScale` | 0x48 | 235 | 12 | `0.1` | `1` | `1` (166), `0.4` (14), `0.5` (14) |
| `mVersion` | 0x4c | 235 | 1 | `0` | `0` | `0` (235) |

The names come from the game's message files (`stage_list.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/base/event/event_list.evp`.

<!-- data-model:statistics end -->

## References

```mermaid
--8<-- "diagrams/classes-eventparam.mmd"
```

Blue: framework classes (`XFramework` headers); green: game classes (`DD_ONLINE` headers); amber: the file. An arrow points from a holder to what it holds or reads, labelled with its edge kinds (member, inner, load-call, file path, DTI in files). The archive and index classes are left out.

| Direction | Class | Kind |
| --- | --- | --- |
| names | [rAIFSM](../ai-and-fsm/rAIFSM.md) | 187 paths (71 naming only this class) |
| names | [rCameraParamList](rCameraParamList.md) | 116 paths |
| names | [rScheduler](rScheduler.md) | 47 paths |
| held by | [rArchive](../archive-and-container/rArchive.md) | an entry of `base.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/base/event/event_list.evp` | 15,479 | `base/event` |
| `base.arc:event\event_list` | 2,792 packed, 15,479 unpacked | `nativePC/rom` |

**See also:** how the game uses this class in [Events, cutscenes and the scenario](../../../explanation/features/events.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/event/event_list.evp.json`](/client/02030004-v2/base/event/event_list.evp.json).
