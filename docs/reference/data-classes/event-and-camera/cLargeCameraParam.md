# `cLargeCameraParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cLargeCameraParam : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rLargeCameraParam.h` |
| Reached from | [`rLargeCameraParam`](../../resource-classes/event-and-camera/rLargeCameraParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mEmId` | `u32` |  | The enemy id (such as 0x015000, the Cyclops; 0x015030, the Grand Ent), which the enemy names resolve for 132 of the 137 records. |
| 0xc | `mRange1` | `f32` |  | The nearer of the camera's two distances to the enemy, 800 to 8000 world units; 1000 for the Cyclops. *(inferred: the name)* |
| 0x10 | `mRange2` | `f32` |  | The farther distance, 1000 to 10000, always above `mRange1` (1400 for the Cyclops). *(inferred: the name)* |
| 0x14 | `mCamera` | `u32` |  | The camera kind used for the enemy, 0 to 5; 1 on 49 enemies. *(inferred: the name)* |
| 0x18 | `mGroup` | `bool` |  | Whether the camera frames the enemy's group; true on 18 enemies. *(inferred: the name)* |

## Enums

### `cLargeCameraParam::CAMERA_TYPE`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `TYPE_D_CAMERA` | 0 |  |
| `TYPE_E_CAMERA` | 1 |  |
| `TYPE_F_CAMERA` | 2 |  |
| `TYPE_G_CAMERA` | 3 |  |
| `TYPE_H_CAMERA` | 4 |  |
| `TYPE_I_CAMERA` | 5 |  |
| `TYPE_J_CAMERA` | 6 |  |
| `TYPE_K_CAMERA` | 7 |  |
| `TYPE_L_CAMERA` | 8 |  |
| `TYPE_M_CAMERA` | 9 |  |

### `cLargeCameraParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 3 |  |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cLargeCameraParam` records: 137 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mEmId` | 0x8 | 137 | 137 | `66310` (Living Armor) | `545044` (Cyclops) | `132098` (Zuhl) (1), `132099` (Altered Zuhl) (1), `132352` (Diamantes) (1) |
| `mRange1` | 0xc | 137 | 7 | `800` | `8000` | `800` (47), `1000` (37), `1200` (22) |
| `mRange2` | 0x10 | 137 | 8 | `1000` | `10000` | `1000` (46), `1400` (37), `1600` (22) |
| `mCamera` | 0x14 | 137 | 6 | `0` | `5` | `1` (49), `0` (44), `2` (27) |
| `mGroup` | 0x18 | 137 | 2 |  |  | `false` (119), `true` (18) |

The names come from the game's message files (`enemy_name.gmd`), joined to the ids as the [name index](../../names/index.md) describes.

## Where the code reads it

- `rLargeCameraParam::loadData` (`recompilation/src/DD_ONLINE/prog/rLargeCameraParam.cpp`)
- `sCameraExt::getLargeCameraRange` (`recompilation/src/DD_ONLINE/prog/sCameraExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rLargeCameraParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rLargeCameraParam`](../../resource-classes/event-and-camera/rLargeCameraParam.md)

<!-- data-model:generated end -->

## Sample

A file of [`rLargeCameraParam`](../../resource-classes/event-and-camera/rLargeCameraParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/camera/param/em_large_camera.lcp.json`](/client/02030004-v2/camera/param/em_large_camera.lcp.json).
