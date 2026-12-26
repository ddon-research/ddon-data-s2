# `cCharacterEditMuscle`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditMuscle : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditMuscle.h` |
| Reached from | [`rCharacterEditMuscle`](../../resource-classes/game-data-tables/rCharacterEditMuscle.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x10 | `mFatP` | `MtVector3` | 16 | The body-shape scale per joint as the fat slider rises *(inferred: the names, P plus and M minus)*. |
| 0x20 | `mFatM` | `MtVector3` | 16 | The scale as the fat slider falls *(inferred as `mFatP`)*. |
| 0x30 | `mMuscle` | `MtVector3` | 16 | The scale as the muscle slider rises *(inferred from the name)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCharacterEditMuscle` records: 44 records in 2 files. Generated from the client's files; do not edit by hand.

### Field values

No field holds a printed value.

## Where the code reads it

- `cpCharacterEdit::getMuscle` (`recompilation/src/DD_ONLINE/prog/cpCharacterEdit.cpp`)
- `rCharacterEditMuscle::loadData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditMuscle.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditMuscle`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rCharacterEditMuscle`](../../resource-classes/game-data-tables/rCharacterEditMuscle.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

## Sample

A file of [`rCharacterEditMuscle`](../../resource-classes/game-data-tables/rCharacterEditMuscle.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/preset/body/human_f_muscle.edt_muscle.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/edit/preset/body/human_f_muscle.edt_muscle.json).
