# `cCharacterEditCameraParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cCharacterEditCameraParam : MtObject` |
| Size | 208 bytes (0xd0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rCharacterEditCameraParam.h` |
| Reached from | [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mName` | `MtString` | 8 | The camera's name. *(inferred: the name)* |
| 0x10 | `mUseFarParam` | `bool` |  | Whether the far placement is used. *(inferred: the name)* |
| 0x14 | `mNearFarParcent` | `f32` |  | Where the camera sits between near and far, as a ratio (the spelling `Parcent` is the game's). *(inferred: the name)* |
| 0x18 | `mDefaultLength` | `f32` |  | The default distance to the character. *(inferred: the name)* |
| 0x20 | `mLimitRotateX` | `uCharacterEditCameraBase::cLimit` | 16 | How far the camera may turn about x. *(inferred: the name)* |
| 0x30 | `mLimitRotateY` | `uCharacterEditCameraBase::cLimit` | 16 | How far it may turn about y. *(inferred: the name)* |
| 0x40 | `mLimitLength` | `uCharacterEditCameraBase::cLimit` | 16 | How far it may zoom. *(inferred: the name)* |
| 0x50 | `mNear` | `cCharacterEditCameraParam::cCameraParam` | 64 | The placement when near. *(inferred: the name)* |
| 0x90 | `mFar` | `cCharacterEditCameraParam::cCameraParam` | 64 | The placement when far. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cCharacterEditCameraParam` records: 20 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mUseFarParam` | 0x10 | 20 | 2 |  |  | `true` (19), `false` (1) |
| `mNearFarParcent` | 0x14 | 20 | 1 | `0.5` | `0.5` | `0.5` (20) |
| `mDefaultLength` | 0x18 | 20 | 4 | `70` | `370` | `70` (9), `200` (6), `370` (4) |

## Where the code reads it

- `rCharacterEditCameraParam::loadData` (`recompilation/src/DD_ONLINE/prog/rCharacterEditCameraParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rCharacterEditCameraParam`, which the export leaves out
- `uCharacterEditCameraBase::getCameraParam` (`recompilation/src/DD_ONLINE/prog/uCharacterEdit.cpp`)
- `uCharacterSelectCamera::updateCameraParam` (`recompilation/src/DD_ONLINE/prog/uCharacterSelect.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Character creation](../../../explanation/features/character-creation.md).

## Sample

A file of [`rCharacterEditCameraParam`](../../resource-classes/gui-and-text/rCharacterEditCameraParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/ui/05_edit/camera_param.cecp.json`](/client/02030004-v2/character_edit_select/ui/05_edit/camera_param.cecp.json).
