# `cLayoutPreset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cLayoutPreset : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rLayoutPreset.h` |
| Reached from | [`rLayoutPreset`](../../resource-classes/stage-and-map/rLayoutPreset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mKeyword` | `MtString` | 8 | The preset's keyword *(inferred: the name)*. |
| 0x10 | `mCtrlType` | `u32` |  | Its control type; 32 in all 386 records. |
| 0x14 | `mID` | `u32` |  | Its id, 65,792 (0x10100) to 1,048,836, each once *(inferred: packed fields, from the hex values)*. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cLayoutPreset` records: 386 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mCtrlType` | 0x10 | 386 | 1 | `32` | `32` | `32` (386) |
| `mID` | 0x14 | 386 | 386 | `65792` | `1048837` | `100096` (1), `100352` (1), `102400` (1) |

## Where the code reads it

- `cLayoutSetEnemy::createUnitEnemy` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::getEnemySetTblIndex` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `cLayoutSetEnemy::setLayoutUnitSever` (`recompilation/src/DD_ONLINE/prog/cLayoutSetEnemy.cpp`)
- `rLayoutPreset::loadData` (`recompilation/src/DD_ONLINE/prog/rLayoutPreset.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rLayoutPreset`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rLayoutPreset`](../../resource-classes/stage-and-map/rLayoutPreset.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Enemies and spawning](../../../explanation/features/enemies.md).

## Sample

A file of [`rLayoutPreset`](../../resource-classes/stage-and-map/rLayoutPreset.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/base/param/preset.lop.json`](/client/02030004-v2/base/param/preset.lop.json).
