# `cpComponent`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cpComponent : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/DD_ONLINE/prog/cpComponent.h` |
| Held by | `cpComponent::mpChildBottom`, `cpComponent::mpChildTop`, `cpComponent::mpNext`, `cpComponent::mpParent`, `cpComponent::mpPrev`, `cpComponent::mpRootComponent` |
| Reached from | [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md), [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md) |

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

No `cpComponent` record is stored by the reconstruction's own `load`, run over the client's files. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cComponentManager::find` (`shared/cComponentManager.cpp`)
- `cComponentManager::getComponent` (`shared/cComponentManager.cpp`)
- `cComponentManager::setComponent` (`shared/cComponentManager.cpp`)
- `cFSMUnit::getHp` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::isTouchActionFromPlayer` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateExitSetGoto` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateExitSetNeck` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateExitSetWaypoint` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateSetCallSeUnit` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateSetWait` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetDispMiniMap` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetDispWeapon` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetEyeClose` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetHeadCtrl` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetIK` (`rAIFSM/cFSMUnit.cpp`)
- `cFSMUnit::stateUpdateSetShadowCast` (`rAIFSM/cFSMUnit.cpp`)
- `cOmComponent::createComponent` (`shared/cOmComponent.cpp`)
- `cOmComponent::eraseObjCollision` (`shared/cOmComponent.cpp`)
- `cOmComponent::initMotionSe` (`shared/cOmComponent.cpp`)
- `cPawnActInterReload::isEnableActInterTarget` (`shared/cPawnActInterface.cpp`)
- `cpComponent::Iterator::begin` (`shared/cpComponent.cpp`)
- `cpComponent::Iterator::next` (`shared/cpComponent.cpp`)
- `cpComponent::MyDTI::newInstance` (`shared/cpComponent.cpp`)
- `sTalkManager::requestPawnTalk` (`shared/sTalkManager.cpp`)
- `uArmor::createComponent` (`shared/uArmor.cpp`)
- and 10 more

## Related

- Base: `MtObject`
- The resource: [`rEquipPartsInfo`](../../resource-classes/game-data-other/rEquipPartsInfo.md)
- The resource: [`rPlPartsInfo`](../../resource-classes/game-data-other/rPlPartsInfo.md)

<!-- data-model:generated end -->
