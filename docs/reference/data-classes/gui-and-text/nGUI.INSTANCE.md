# `nGUI::INSTANCE`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `nGUI::INSTANCE` |
| Size | 56 bytes (0x38), a struct |
| Header | `recompilation/src/XFramework/nGUI.h` |
| Held by | `rGUI::HEADER::pInstance` |
| Reached from | [`rGUI`](../../resource-classes/gui-and-text/rGUI.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `id` | `u32` |  |  |
| 0x4 | `attr` | `u32` |  |  |
| 0x8 | `nextIndex` | `u32` |  |  |
| 0xc | `childIndex` | `u32` |  |  |
| 0x10 | `initParamNum` | `u32` |  |  |
| 0x18 | `(anonymous)` | `nGUI::INSTANCE::anonymous_type` |  |  |
| 0x18 | `nameOffset` | `u32` |  |  |
| 0x18 | `pName` | `MT_CTSTR` |  |  |
| 0x20 | `(anonymous)` | `nGUI::INSTANCE::anonymous_type` |  |  |
| 0x20 | `dtiId` | `u32` |  |  |
| 0x20 | `pDti` | `const MtDTI*` |  |  |
| 0x28 | `(anonymous)` | `nGUI::INSTANCE::anonymous_type` |  |  |
| 0x28 | `initParamIndex` | `u32` |  |  |
| 0x28 | `pInitParam` | `nGUI::INIT_PARAM*` |  |  |
| 0x30 | `(anonymous)` | `nGUI::INSTANCE::anonymous_type` |  |  |
| 0x30 | `extendDataOffset` | `u32` |  |  |
| 0x30 | `pExtendData` | `void*` |  |  |

## Where the code reads it

- `rGUI::getInstanceNeedObjectInfoPtr` (`rGUI/rGUI.cpp`)
- `rGUI::loadEnd` (`rGUI/rGUI.cpp`)
- `rGUI::setData` (`rGUI/rGUI.cpp`)
- `save` (`derived/rGUI.save.cpp`)
- `uGUI::getInstanceFromName` (`shared/uGUI.cpp`)

## Related

- The resource: [`rGUI`](../../resource-classes/gui-and-text/rGUI.md)

<!-- data-model:generated end -->
