# `cpComponent`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cpComponent : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cpComponent.h` |
| Held by | `cpComponent::mpChildBottom`, `cpComponent::mpChildTop`, `cpComponent::mpNext`, `cpComponent::mpParent`, `cpComponent::mpPrev`, `cpComponent::mpRootComponent` |
| Reached from | [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpOwner` | `MtObject*` |  | The object the component belongs to. *(inferred: the name)* |
| 0x10 | `mName` | `MtString` | 8 | The component's name. *(inferred: the name)* |
| 0x18 | `mActive` | `bool` |  | The component runs. *(inferred: the name)* |
| 0x20 | `mpParent` | `cpComponent*` |  | The parent component. *(inferred: the name)* |
| 0x28 | `mpChildTop` | `cpComponent*` |  | The first child. *(inferred: the name)* |
| 0x30 | `mpChildBottom` | `cpComponent*` |  | The last child. *(inferred: the name)* |
| 0x38 | `mpPrev` | `cpComponent*` |  | The previous sibling. *(inferred: the name)* |
| 0x40 | `mpNext` | `cpComponent*` |  | The next sibling. *(inferred: the name)* |
| 0x48 | `mpRootComponent` | `cpComponent*` |  | The root of the tree. *(inferred: the name)* |

## Values

The reconstruction's own `load` ran over 2,041 files of the resource classes that hold `cpComponent`; no value of `cpComponent` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cComponentManager::applyWorldOffset` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::find` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::getComponent` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::kill` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::move` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::setComponent` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::setup` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::setupComponentPtr` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::updateEfcHandle` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cComponentManager::updatePtr` (`recompilation/src/DD_ONLINE/prog/cComponentManager.cpp`)
- `cEmActDamageBase::setRotInterFrameZero` (`recompilation/src/DD_ONLINE/prog/cEnemyAction.cpp`)
- `cEmActFsmWait::init` (`recompilation/src/DD_ONLINE/prog/cEmActFsm.cpp`)
- `cEmActFsmWait::move` (`recompilation/src/DD_ONLINE/prog/cEmActFsm.cpp`)
- `cEnemyThinkName::cEnemyThink::actTraceInit` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cEnemyThinkName::cEnemyThink::actTraceJump` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cEnemyThinkName::cEnemyThink::checkClimb` (`recompilation/src/DD_ONLINE/prog/cEnemyThink.cpp`)
- `cFSMUnit::callbackUpdate` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::getDistanceToPlayer` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::getHp` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::isLand` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::isTouchActionFromPlayer` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateExitSetGoto` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateExitSetNeck` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateExitSetWaypoint` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- `cFSMUnit::stateSetCallSeUnit` (`recompilation/src/DD_ONLINE/prog/cFSMUnit.cpp`)
- and 93 more

## Related

- Base: `MtObject`
- The resource classes: [`rDDOModelMontage`](../../resource-classes/model-and-mesh/rDDOModelMontage.md), [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json`](/client/02030004-v2/character_edit_common/obj/pl/pl000000/param/etc/equip_parts.epi.json).
