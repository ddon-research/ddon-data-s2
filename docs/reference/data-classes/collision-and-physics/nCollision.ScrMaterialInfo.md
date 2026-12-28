# `nCollision::ScrMaterialInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nCollision::ScrMaterialInfo` |
| Size | 32 bytes (0x20), a struct |
| Header | `recompilation/src/XFramework/nCollision.h` |
| Reached from | [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `attribute` | `u32` |  | The material's attribute word *(inferred: the name)*. |
| 0x4 | `attr` | `u32[4]` |  | Four more attribute words *(inferred: the name)*. |
| 0x14 | `pading` | `u32[3]` |  | Padding to 32 bytes. |

## Values

The reconstruction's own `load` ran over 3,350 files of the resource classes that hold `nCollision::ScrMaterialInfo`; no value of `nCollision::ScrMaterialInfo` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cpScrCollision::callbackAdjustPosition` (`recompilation/src/DD_ONLINE/prog/cpScrCollision.cpp`)
- `rCollisionHeightField::allocateNativeMemoryMaterial` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)
- `rCollisionHeightField::getCellGroupMaterial` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)
- `rCollisionHeightField::getGridMaterial` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)
- `rCollisionHeightField::load` (`recompilation/src/XFramework/rCollisionHeightField.cpp`)
- `rDynamicSbc::load` (`recompilation/src/XFramework/rDynamicSbc.cpp`)
- `sCollision::SbcInfo::getDynamicSbcAttribute` (`recompilation/src/XFramework/sCollisionSbcInfo.cpp`)
- `sCollision::SbcInfo::getDynamicSbcUserAttribute` (`recompilation/src/XFramework/sCollisionSbcInfo.cpp`)
- `sCollision::callbackBvhDynamicSbc` (`recompilation/src/XFramework/sCollisionFuncScrCollisionCommon.cpp`)
- `sCollision::callbackHeightFieldContactCore` (`recompilation/src/XFramework/sCollisionFuncScrCollisionCommon.cpp`)
- `sEffectExt::getEffectAttributeBit` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)

## Related

- The resource class: [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md)

<!-- data-model:generated end -->

## Sample

A file of [`rCollision`](../../resource-classes/collision-and-physics/rCollision.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json`](/client/02030004-v2/game_common/obj/om/om522540/collision/om522540_h00.sbc.json).
