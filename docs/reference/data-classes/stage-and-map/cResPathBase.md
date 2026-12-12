# `cResPathBase`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cResPathBase` |
| Size | 8 bytes (0x8), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cResPath.h` |
| Reached from | [`rEditStageParam`](../../resource-classes/stage-and-map/rEditStageParam.md), [`rStageCustom`](../../resource-classes/stage-and-map/rStageCustom.md), [`rStageCustomParts`](../../resource-classes/stage-and-map/rStageCustomParts.md), [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md), [`rStageJoint`](../../resource-classes/stage-and-map/rStageJoint.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `mId` | `u64` |  | The referenced resource's id *(inferred: the name; in the files a `cResPathEx` is written as a class DTI id and a path, which ddon-extractor decodes)*. |

## Values

The reconstruction's own `load` ran over 327 files of the resource classes that hold `cResPathBase`; no value of `cResPathBase` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside the class's own methods names it.

## Related

- The resource classes: [`rEditStageParam`](../../resource-classes/stage-and-map/rEditStageParam.md), [`rStageCustom`](../../resource-classes/stage-and-map/rStageCustom.md), [`rStageCustomParts`](../../resource-classes/stage-and-map/rStageCustomParts.md), [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md), [`rStageJoint`](../../resource-classes/stage-and-map/rStageJoint.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEditStageParam`](../../resource-classes/stage-and-map/rEditStageParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_select/scr/ce/edit_stage.esp.json`](/client/02030004-v2/character_edit_select/scr/ce/edit_stage.esp.json).
