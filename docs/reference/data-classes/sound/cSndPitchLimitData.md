# `cSndPitchLimitData`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cSndPitchLimitData : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rSndPitchLimit.h` |
| Reached from | [`rSndPitchLimit`](../../resource-classes/sound/rSndPitchLimit.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mVoiceType` | `u32` |  | The voice type, 1 to 12: the id of a row of the character editor's voice palette (`uGUICharacterEdit::resetVoiceIdx`). |
| 0xc | `mSex` | `u32` |  | The sex, 0 or 1. *(inferred: the name)* |
| 0x10 | `mLimitUpper` | `s32` |  | The highest pitch, at one end of the editor's slider; 120 in every record (`uGUICharacterEdit::resetVoiceIdx`). |
| 0x14 | `mLimitDowner` | `s32` |  | The lowest, at the other end; -120 in every record. |

## Enums

### `cSndPitchLimitData::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 1 |  |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cSndPitchLimitData` records: 42 records in 2 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mVoiceType` | 0x8 | 42 | 12 | `1` | `12` | `1` (4), `2` (4), `3` (4) |
| `mSex` | 0xc | 42 | 2 | `0` | `1` | `0` (21), `1` (21) |
| `mLimitUpper` | 0x10 | 42 | 1 | `120` | `120` | `120` (42) |
| `mLimitDowner` | 0x14 | 42 | 1 | `-120` | `-120` | `-120` (42) |

## Where the code reads it

- `rSndPitchLimit::loadData` (`recompilation/src/DD_ONLINE/prog/rSndPitchLimit.cpp`)
- `sSoundExt::getSndPitchLimit` (`recompilation/src/DD_ONLINE/prog/sSoundExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rSndPitchLimit`, which the export leaves out
- `uGUICharaEditPartsWrap::cPartsRadioSlider::callbackApplyUndoRedo` (`recompilation/src/DD_ONLINE/prog/uGUICharaEditPartsWrap.cpp`)
- `uGUICharaEditPartsWrap::cPartsRadioSlider::callbackEditDefault` (`recompilation/src/DD_ONLINE/prog/uGUICharaEditPartsWrap.cpp`)
- `uGUICharaEditPartsWrap::cPartsRadioSlider::getSelectIdx` (`recompilation/src/DD_ONLINE/prog/uGUICharaEditPartsWrap.cpp`)
- `uGUICharacterEdit::resetVoiceIdx` (`recompilation/src/DD_ONLINE/prog/uGUICharacterEdit.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rSndPitchLimit`](../../resource-classes/sound/rSndPitchLimit.md)

<!-- data-model:generated end -->

## Sample

A file of [`rSndPitchLimit`](../../resource-classes/sound/rSndPitchLimit.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/sound/etc/voice_pitch.spl.json`](/client/02030004-v2/character_edit_select/sound/etc/voice_pitch.spl.json).
