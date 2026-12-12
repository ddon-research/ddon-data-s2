# `cGUIDogmaOrbRes`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cGUIDogmaOrbRes : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rGUIDogmaOrb.h` |
| Reached from | [`rGUIDogmaOrb`](../../resource-classes/gui-and-text/rGUIDogmaOrb.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mElementId` | `u32` |  | The board element's id (169, 170, … in `dgmorbres_pawn_1_br1.dgm`). *(inferred: the name)* |
| 0xc | `mParamType` | `u32` |  | The kind of reward: a stat raise, an ability and so on. *(inferred: the name)* |
| 0x10 | `mParamId` | `u32` |  | The reward's id within its kind, 0 for a stat. *(inferred: the name and the values)* |
| 0x14 | `mParamValue` | `u32` |  | The reward's amount (30 for the first element). *(inferred: the name)* |
| 0x18 | `mRequireOrb` | `u32` |  | The dogma orbs the element costs. *(inferred: the name)* |
| 0x1c | `mIconNo` | `u32` |  | The icon shown. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cGUIDogmaOrbRes` records: 296 records in 40 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mElementId` | 0x8 | 296 | 296 | `1` | `296` | `1` (1), `10` (1), `100` (1) |
| `mParamType` | 0xc | 296 | 17 | `1` | `19` | `2` (61), `1` (39), `9` (32) |
| `mParamId` | 0x10 | 296 | 21 | `0` | `245` | `0` (251), `227` (3), `228` (3) |
| `mParamValue` | 0x14 | 296 | 27 | `0` | `100000` | `2` (60), `3` (34), `5` (31) |
| `mRequireOrb` | 0x18 | 296 | 66 | `0` | `5000` | `30` (14), `15` (13), `1500` (13) |
| `mIconNo` | 0x1c | 296 | 128 | `0` | `127` | `0` (4), `1` (4), `10` (4) |

## Where the code reads it

- `rGUIDogmaOrb::loadData` (`recompilation/src/DD_ONLINE/prog/rGUIDogmaOrb.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rGUIDogmaOrb`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rGUIDogmaOrb`](../../resource-classes/gui-and-text/rGUIDogmaOrb.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Jobs, skills and abilities](../../../explanation/features/jobs.md).

## Sample

A file of [`rGUIDogmaOrb`](../../resource-classes/gui-and-text/rGUIDogmaOrb.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pawn_1_br1.dgm.json`](/client/02030004-v2/ui/uGUIDogmaOrb/ui/00_param/orb_devote/dgmorbres_pawn_1_br1.dgm.json).
