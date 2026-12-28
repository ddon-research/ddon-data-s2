---
status: reconstructed
---

# rAIPawnSkillParamTbl

When a [pawn](../../glossary.md#pawn) may use a skill: per job and action, the normal skill id, the horizontal and vertical ranges, the input it sends and the conditions that enable it *([inferred](../../glossary.md#inferred) from the members and the file name `pw_skl_prm`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.aps` |
| Version | 6: `u32` at 0x0, compared with `getDataVersion()` by `rTbl2<T>::loadRoot`; 6 in the one file |
| [DTI](../../glossary.md#dti) id | `0x369bc4b5` |
| [Base chain](../../glossary.md#base-chain) | `rAIPawnSkillParamTbl : rTbl2<cAIPawnSkillParamNode> : rTbl2Base : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rAIPawnSkillParam.h`](/recompilation/src/DD_ONLINE/prog/rAIPawnSkillParam.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 1 loose; 1 archive entry, with a loose twin |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line (`loadCore`, `loadData`, `rTbl2<T>::load`; `loadRoot` inlined); save: absent |
| Load | 1 of 1 file |
| Save | own 0; derived 1 of 1 [round trips](../../glossary.md#round-trip) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table. After the version, `loadCore` (0x640ae0) reads one more `u32` (named `magic` in [DWARF](../../glossary.md#dwarf)) and calls the default `rTbl2<T>::loadCore`. `loadData` (0x1a73050) calls the record's own `cAIPawnSkillParamNode::load`, which fills `mJob`, `mActNo`, `mNormalSkillId` (`s32`), `mSkillRange` (`stSkillRangeXZY`: max and min range in XZ and in Y, `f32`), `mInputInfo`, `mInputInfoReady`, `mAIPawnSkillParamFlag` and `mSkillOcd` (`cAIPawnOcdArray`). The class has no `save`; the [round trip](../../glossary.md#round-trip) uses the reconstruction's derived save.

## Sample values

`nativePC/rom/game_common/pw/pw_skl_prm.aps` (24,852 bytes): 230 records of `cAIPawnSkillParamNode` (112 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mJob` | `mActNo` | `mNormalSkillId` | `mInputInfo` | `mInputInfoReady` | `mAIPawnSkillParamFlag` † | `mSkillOcd` † |
| --- | --- | --- | --- | --- | --- | --- |
| 255 | -1 | 255 | 0 | 0 | [0] | [0, 0, 0, 0, …] (16) |
| 255 | 0 | 255 | 0 | 0 | [0] | [0, 0, 0, 0, …] (16) |
| 255 | 11 | 255 | 4 | 0 | [0] | [0, 0, 0, 0, …] (16) |
| 255 | 195 | 255 | 8 | 0 | [0] | [0, 0, 0, 0, …] (16) |
| 255 | 13 | 255 | 12 | 0 | [0] | [0, 0, 0, 0, …] (16) |

† [ddon-extractor](../../glossary.md#ddon-extractor)'s value: the dump does not print this member's type. 1 member the dump does not print and the extractor does not name is left out. ddon-extractor's JSON agrees on all 1,150 values compared.

## Data model

How a pawn uses a skill: for each job and action, the core skill it is, the range box in which the pawn uses it, the button input it stands for and the conditions that call for it. The skill's name resolves through `normal_skill_name_<job>.gmd` (see [rGUIMessage](../gui-and-text/rGUIMessage.md#data-model)). *(inferred)*

<!-- data-model:generated begin -->
The classes `rAIPawnSkillParamTbl` holds its data in: 5 types with 13 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rAIPawnSkillParamTbl.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cAIPawnSkillParamNode`](../../data-classes/ai-and-fsm/cAIPawnSkillParamNode.md) | How a pawn uses one skill: job, action, range and input. *(inferred)* | `cAIResource` | 8 |
| `rAIPawnSkillParamTbl::MyDTI` | The run-time type record; no data. | `MtDTI` | 0 |

### Fields of `rAIPawnSkillParamTbl`

No data members.

### Nested types

#### `rAIPawnSkillParamTbl::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cAIPawnSkillParamNode` | 8 | 112 | [`cAIPawnSkillParamNode`](../../data-classes/ai-and-fsm/cAIPawnSkillParamNode.md) |
| `cAIResource` | 0 | 8 | [`cAIResource`](../../data-classes/ai-and-fsm/cAIResource.md) |
| `nDDOUtility::cBitSet<14>` | 1 | 4 | [`nDDOUtility::cBitSet<14>`](../../data-classes/ai-and-fsm/nDDOUtility.cBitSet-14.md) |
| `stSkillRangeXZY` | 4 | 16 | [`stSkillRangeXZY`](../../data-classes/ai-and-fsm/stSkillRangeXZY.md) |

### Readers

- `cAIFSM::Core::ClearTransitionFromAllOnceParam::MyDTI::newInstance` (`recompilation/src/XFramework/cAIFSM.cpp`)
- `cPawnAIAction::getActInterOcd` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::getEnableActInterRate` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnAIAction::isActInterGroup` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `cPawnActInterActArrow::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActChant::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActChant::isEnableActInterTarget` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActElementArrow::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActElementArrow::isEnableActInterTarget` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActElementChange::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActEnchant::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActLight::isEnableActInterTarget` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActNo::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActNo::isComboEndCheck` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterActNo::isEnableActInterPre` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterBase::getActionBtn` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterBase::isEnableSkillRange` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPawnActInterMove::initInter` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `cPrioThkCmdRetCureAct::checkCureArrow` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetCureAct::checkCureSpot` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `cPrioThkCmdRetCureAct::checkJob10AreaSupport` (`recompilation/src/DD_ONLINE/prog/rPriorityThink.cpp`)
- `getAIPawnSkillParamNode` (`recompilation/src/DD_ONLINE/prog/cPawnActInterface.cpp`)
- `getAIPawnSkillParamNode` (`recompilation/src/DD_ONLINE/prog/nPawn.cpp`)
- `getAIPawnSkillParamNode` (`recompilation/src/DD_ONLINE/prog/rPawnAI.cpp`)
- `isInSkilRange` (`recompilation/src/DD_ONLINE/prog/rAIPawnSkillParam.cpp`)
- and 5 more

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 230 records of `cAIPawnSkillParamNode` in 1 file. Generated from the client's files; do not edit by hand.

ddon-extractor's JSON agrees on all 1,150 values compared in 1 file.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 1 | 230 | 230 | 230 | 230 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/*.aps` | 1 | 230 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJob` | 0x8 | 230 | 11 | `1` (Fighter) | `255` | `2` (Seeker) (27), `9` (Alchemist) (26), `1` (Fighter) (24) |
| `mActNo` | 0xc | 230 | 86 | `-1` | `8231` | `4096` (11), `8192` (8), `8193` (8) |
| `mNormalSkillId` | 0x10 | 230 | 2 | `1` | `255` | `255` (223), `1` (7) |
| `mInputInfo` | 0x24 | 230 | 13 | `0` | `13` | `3` (133), `1` (48), `2` (18) |
| `mInputInfoReady` | 0x28 | 230 | 3 | `0` | `6` | `0` (193), `6` (32), `5` (5) |

The names come from the game's message files (`job_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/game_common/pw/pw_skl_prm.aps`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: archive entry, loaded by the harness |

## Algorithms

The [rTbl2](../../glossary.md#rtbl2) family ([rTbl2](../../formats/rtbl2.md)).

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/game_common/pw/pw_skl_prm.aps` | 24,852 | `game_common/pw` |
| `game_common.arc:pw\pw_skl_prm` | 1,864 packed, 24,852 unpacked | `.` |

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/pw/pw_skl_prm.aps.json`](/client/02030004-v2/game_common/pw/pw_skl_prm.aps.json).
