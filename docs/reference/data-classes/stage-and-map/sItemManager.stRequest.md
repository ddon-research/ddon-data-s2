# `sItemManager::stRequest`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `sItemManager::stRequest : MtObject` |
| Size | 152 bytes (0x98), a class |
| Header | `recompilation/src/DD_ONLINE/prog/sItemManager.h` |
| Held by | `aStage::mpReq` |
| Reached from | [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mpParent` | `void*` |  |  |
| 0x10 | `mpFunc` | `sItemManager::EXEC_METHOD` |  |  |
| 0x20 | `mpRecvFunc` | `sItemManager::RECV_FUNC` |  |  |
| 0x30 | `mpParam` | `MtObject* [4]` |  |  |
| 0x50 | `mStatus` | `u32` |  |  |
| 0x58 | `mpBagParent` | `void*` |  |  |
| 0x60 | `mpBagFunc` | `sItemManager::RECV_FUNC2` |  |  |
| 0x70 | `mpBagResultFunc` | `sItemManager::RECV_FUNC3` |  |  |
| 0x80 | `mUID` | `MtString` | 8 |  |
| 0x88 | `mErrCode` | `s32` |  |  |
| 0x8c | `mRno` | `u32` |  |  |
| 0x90 | `mRno2` | `u32` |  |  |
| 0x94 | `mResult` | `bool` |  |  |
| 0x95 | `mIsResultCancel` | `bool` |  |  |
| 0x96 | `mType` | `u8` |  |  |
| 0x97 | `mIsWaitNotice` | `bool` |  |  |

## Values

The reconstruction's own `load` ran over 46 files of the resource classes that hold `sItemManager::stRequest`; no value of `sItemManager::stRequest` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `cMenuGetItemBaggageListToServer::itemListGetCallBack` (`recompilation/src/DD_ONLINE/prog/cMenuBase.cpp`)
- `cMenuGetItemListToServer::itemListGetCallBack` (`recompilation/src/DD_ONLINE/prog/cMenuBase.cpp`)
- `sCraftManager::cCraftPawnCtrl::getCraftItemCallBack` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::cCraftPawnCtrl::startColorChangeCallBack` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::cCraftPawnCtrl::startCraftCallBack` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::cCraftPawnCtrl::startElementAttachCallBack` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sCraftManager::cCraftPawnCtrl::startElementDetachCallBack` (`recompilation/src/DD_ONLINE/prog/sCraftManager.cpp`)
- `sGUIExt::callbackDeleteItemReq` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::callbackExchangeItemReq` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::callbackGetItemFromOmReq` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::callbackMoveItemReq` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::callbackRewardReceive` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::callbackSellItemReq` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::callbackSuppliesReceive` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::reqDeleteItemsFromUI` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::reqExchangeItemFromUI` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::reqGetItemFromPickUI` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::reqMoveItemFromUI` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::reqMoveItemsFromUI` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sGUIExt::reqSellItemsFromUI` (`recompilation/src/DD_ONLINE/prog/sGUIExt.cpp`)
- `sItemManager::addDropItemsFunc` (`recompilation/src/DD_ONLINE/prog/sItemManager.cpp`)
- `sItemManager::addGatheringItemsFunc` (`recompilation/src/DD_ONLINE/prog/sItemManager.cpp`)
- `sItemManager::addPawnExpeditionRewardDropsFunc` (`recompilation/src/DD_ONLINE/prog/sItemManager.cpp`)
- `sItemManager::buyGoodsFunc` (`recompilation/src/DD_ONLINE/prog/sItemManager.cpp`)
- `sItemManager::cItemBag::addDropItems` (`recompilation/src/DD_ONLINE/prog/sItemManager.cpp`)
- and 45 more

## Related

- Base: `MtObject`
- The resource class: [`rStageConnect`](../../resource-classes/stage-and-map/rStageConnect.md)

<!-- data-model:generated end -->
