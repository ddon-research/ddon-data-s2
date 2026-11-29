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

No `cResPathBase` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rEditStageParam`](../../resource-classes/stage-and-map/rEditStageParam.md)
- The resource: [`rStageCustom`](../../resource-classes/stage-and-map/rStageCustom.md)
- The resource: [`rStageCustomParts`](../../resource-classes/stage-and-map/rStageCustomParts.md)
- The resource: [`rStageCustomPartsEx`](../../resource-classes/stage-and-map/rStageCustomPartsEx.md)
- The resource: [`rStageJoint`](../../resource-classes/stage-and-map/rStageJoint.md)

<!-- data-model:generated end -->
