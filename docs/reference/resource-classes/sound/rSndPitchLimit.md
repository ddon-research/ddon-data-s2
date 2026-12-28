---
status: reconstructed
---

# rSndPitchLimit

The character editor's voice pitch limits: per voice type and sex, the upper and lower pitch bound, one file for player characters and one for [pawns](../../glossary.md#pawn) *([inferred](../../glossary.md#inferred) from the record fields `mVoiceType`, `mSex`, `mLimitUpper`, `mLimitDowner` and the file names `voice_pitch.spl`, `voice_pitch_pawn.spl`)*.

## At a glance

| | |
| --- | --- |
| Extension | `.spl` |
| Version | 1 (`u32` at 0x0, the [rTbl2](../../glossary.md#rtbl2) version) |
| [DTI](../../glossary.md#dti) id | `0x77293528` |
| [Base chain](../../glossary.md#base-chain) | `rSndPitchLimit : rTbl2Base : cResource : MtObject` |
| Category | [Sound](index.md) |
| Header | [`recompilation/src/DD_ONLINE/prog/rSndPitchLimit.h`](/recompilation/src/DD_ONLINE/prog/rSndPitchLimit.h) |

## Status

| | |
| --- | --- |
| In scope | yes: no whole-root line in the format [census](../../glossary.md#census) |
| Files | 2 loose files; 2 archive entries |
| [Load and save](../../glossary.md#load-and-save) code | load: out-of-line; save: absent (only `cResource::save`) |
| Load | 2 of 2 files |
| Save | derived 2 of 2 (an inverted derived save) |
| [Status](../../glossary.md#whole) | whole |

## Inner workings

An [rTbl2](../../formats/rtbl2.md) table of `cSndPitchLimitData` records, read by `rTbl2<cSndPitchLimitData>::load` (0x1aa6cd0) and `loadCore` (0x1aa6de0). `rSndPitchLimit::loadData` (0x6bcf20) reads per record `mVoiceType`, `mSex`, `mLimitUpper` and `mLimitDowner`. The two files hold 24 and 18 records.

## Sample values

`nativePC/rom/character_edit_select/sound/etc/voice_pitch.spl` (392 bytes): 24 records of `cSndPitchLimitData` (24 bytes), the first 5 shown. Decoded by the reconstruction's load (the [harness](../../glossary.md#harness)'s field dump).

| `mVoiceType` | `mSex` | `mLimitUpper` | `mLimitDowner` |
| --- | --- | --- | --- |
| 1 | 0 | 120 | -120 |
| 2 | 0 | 120 | -120 |
| 3 | 0 | 120 | -120 |
| 4 | 0 | 120 | -120 |
| 5 | 0 | 120 | -120 |

## Data model

The pitch limit files bound the voice pitch the character editor offers: one record per voice type (1 to 12) and sex, each with an upper and a lower limit, 120 and -120 in every record; one file for player characters (24 records) and one for pawns (18).

<!-- data-model:generated begin -->
The classes `rSndPitchLimit` holds its data in: 2 types with 4 fields; of the types, its own code names 2 directly. Generated from the reconstruction's layout records; the *Meaning* and *Places* cells and the text outside this block are written by hand, the rest is not edited by hand.

```mermaid
--8<-- "diagrams/data-model-rSndPitchLimit.mmd"
```

Green: game classes, the resource class and the classes its data is held in; blue: the MT framework; amber: the other resources a member names. A hollow arrow points from a class to its base; a filled diamond marks a member the class holds by value, a plain arrow a pointer member (the members' names on the arrow); a dashed arrow a kind the class's own code creates.

### The kinds of data

| Kind | Places | Bases | Fields |
| --- | --- | --- | --- |
| [`cSndPitchLimitData`](../../data-classes/sound/cSndPitchLimitData.md) | The pitch range the character editor allows for one voice type and sex: 12 voice types by 2 sexes for player characters, fewer for pawns. | `MtObject` | 4 |
| `rSndPitchLimit::MyDTI` | The class's run-time type record ([DTI](../../glossary.md#dti)); it holds no data. | `MtDTI` | 0 |

### Fields of `rSndPitchLimit`

No data members.

### Nested types

#### `rSndPitchLimit::MyDTI`

A class of 56 bytes (0x38); bases `MtDTI`.

No data members.

### Types reached

| Type | Fields | Size | Page |
| --- | --- | --- | --- |
| `cSndPitchLimitData` | 4 | 24 | [`cSndPitchLimitData`](../../data-classes/sound/cSndPitchLimitData.md) |

### Readers

- `sSoundExt::getSndPitchLimit` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSndPitchLimit`, which the export leaves out
- `uGUICharaEditPartsWrap::cPartsRadioSlider::callbackApplyUndoRedo` (`recompilation/src/DD_ONLINE/prog/uGUICharaEditPartsWrap.cpp`)
- `uGUICharaEditPartsWrap::cPartsRadioSlider::callbackEditDefault` (`recompilation/src/DD_ONLINE/prog/uGUICharaEditPartsWrap.cpp`)
- `uGUICharaEditPartsWrap::cPartsRadioSlider::getSelectIdx` (`recompilation/src/DD_ONLINE/prog/uGUICharaEditPartsWrap.cpp`)
- `uGUICharacterEdit::getSndPitchLimit` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)
- `uGUICharacterEdit::resetVoiceIdx` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)

<!-- data-model:generated end -->

### Statistics

<!-- data-model:statistics begin -->
From the reconstruction's own `load`, run over the client's files: 42 records of `cSndPitchLimitData` in 2 files. Generated from the client's files; do not edit by hand.

#### Records per file

| Files | Records | Fewest | Median | Most |
| --- | --- | --- | --- | --- |
| 2 | 42 | 18 | 24 | 24 |

#### Records by path

Each run of digits is `#`.

| Path | Files | Records |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/sound/etc/*.spl` | 2 | 42 |

#### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mVoiceType` | 0x8 | 42 | 12 | `1` | `12` | `1` (4), `2` (4), `3` (4) |
| `mSex` | 0xc | 42 | 2 | `0` | `1` | `0` (21), `1` (21) |
| `mLimitUpper` | 0x10 | 42 | 1 | `120` | `120` | `120` (42) |
| `mLimitDowner` | 0x14 | 42 | 1 | `-120` | `-120` | `-120` (42) |

#### Decoded sample

The hand-written [Sample values](#sample-values) section shows `nativePC/rom/character_edit_select/sound/etc/voice_pitch.spl`.

<!-- data-model:statistics end -->

## References

| Direction | Class | Kind |
| --- | --- | --- |
| held by | [rArchive](../archive-and-container/rArchive.md) | entries of `character_edit_select.arc` |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/character_edit_select/sound/etc/voice_pitch.spl` | 392 | `character_edit_select/sound/etc` |
| `nativePC/rom/character_edit_select/sound/etc/voice_pitch_pawn.spl` | 296 | `character_edit_select/sound/etc` |
| `character_edit_select.arc:sound\etc\voice_pitch_pawn` | 72 packed, 296 unpacked | `nativePC/rom` |

One file as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/sound/etc/voice_pitch.spl.json`](/client/02030004-v2/character_edit_select/sound/etc/voice_pitch.spl.json).
