# `cFacialEditJointPreset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cFacialEditJointPreset : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rFacialEditJointPreset.h` |
| Reached from | [`rFacialEditJointPreset`](../../resource-classes/animation-and-motion/rFacialEditJointPreset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `s32` |  | The face joint the preset moves, a joint number from 80 to 223; 65 joints appear. |
| 0x10 | `mTrans` | `MtVector3` | 16 | The joint's translation in the preset; the editor applies its difference from the original preset's (`cpCharacterEdit::calcFacialEdit`). |
| 0x20 | `mRot` | `MtVector3` | 16 | The joint's rotation in the preset, in degrees; applied the same way. |
| 0x30 | `mScale` | `MtVector3` | 16 | The joint's scale in the preset; applied the same way. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cFacialEditJointPreset` records: 8,710 records in 625 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 8,710 | 65 | `80` | `223` | `100` (236), `206` (236), `207` (236) |

## Where the code reads it

- `cpCharacterEdit::calcFacialEdit` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rFacialEditJointPreset::loadData` (`recompilation/src/DD_ONLINE/prog/rFacialEditJointPreset.cpp`)
- `rTbl2<cFacialEditJointPreset>::allocData` (`recompilation/src/DD_ONLINE/prog/rFacialEditJointPreset.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rFacialEditJointPreset`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rFacialEditJointPreset`](../../resource-classes/animation-and-motion/rFacialEditJointPreset.md)

<!-- data-model:generated end -->

## Sample

A file of [`rFacialEditJointPreset`](../../resource-classes/animation-and-motion/rFacialEditJointPreset.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/face/eye0.fedt_jntpreset.json`](/client/02030004-v2/character_edit/obj/pl/pl000000/edit/preset/face/eye0.fedt_jntpreset.json).
