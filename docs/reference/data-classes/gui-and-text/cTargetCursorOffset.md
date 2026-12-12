# `cTargetCursorOffset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cTargetCursorOffset : cUIResource : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rTargetCursorOffset.h` |
| Reached from | [`rTargetCursorOffset`](../../resource-classes/gui-and-text/rTargetCursorOffset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  | The enemy, its id read as hexadecimal (10100 is `em010100`, "Goblin", through the enemy table). *(inferred: the extractor's lookup)* |
| 0xc | `mJointNo` | `s32` |  | The joint the cursor follows (4 for a goblin). *(inferred: the name)* |
| 0x10 | `mOffsetFromJoint` | `MtVector3` | 16 | The cursor's offset from the joint (0, 60, 0 for a goblin). *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cTargetCursorOffset` records: 379 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mId` | 0x8 | 379 | 379 | `10100` | `100104` | `100104` (1), `10100` (1), `10101` (1) |
| `mJointNo` | 0xc | 379 | 14 | `0` | `210` | `4` (284), `145` (39), `0` (20) |

## Where the code reads it

- `rTargetCursorOffset::loadData` (`recompilation/src/DD_ONLINE/prog/rTargetCursorOffset.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rTargetCursorOffset`, which the export leaves out

## Related

- Base: [`cUIResource`](../shared/cUIResource.md)
- The resource class: [`rTargetCursorOffset`](../../resource-classes/gui-and-text/rTargetCursorOffset.md)

<!-- data-model:generated end -->

## Sample

A file of [`rTargetCursorOffset`](../../resource-classes/gui-and-text/rTargetCursorOffset.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/ui/gui_cmn/ui/01_hud/emTargetCursorOfs.tco.json`](/client/02030004-v2/ui/gui_cmn/ui/01_hud/emTargetCursorOfs.tco.json).
