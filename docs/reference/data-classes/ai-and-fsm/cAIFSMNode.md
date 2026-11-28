# `cAIFSMNode`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cAIFSMNode : cAIResource : MtObject` |
| Size | 80 bytes (0x50), a class |
| Header | `recompilation/src/XFramework/rAIFSM.h` |
| Held by | `cAIFSMCluster::mpNodeList` |
| Reached from | [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mId` | `u32` |  |  |
| 0xc | `mUniqueId` | `u32` |  |  |
| 0x10 | `mOwnerId` | `u32` |  |  |
| 0x14 | `mLinkNum` | `u32` |  |  |
| 0x18 | `mpLinkList` | `cAIFSMLink* *` |  |  |
| 0x20 | `mpSubCluster` | `cAIFSMCluster*` |  |  |
| 0x28 | `mProcessNum` | `u32` |  |  |
| 0x30 | `mpProcessList` | `cAIFSMNodeProcess* *` |  |  |
| 0x38 | `mSetting` | `u32` |  |  |
| 0x3c | `mUserAttribute` | `u32` |  |  |
| 0x40 | `(anonymous)` | `cAIFSMNode::anonymous_type` |  |  |
| 0x40 | `mUIPos` | `u32` |  |  |
| 0x40 | `(anonymous)` | `anonymous_type` |  |  |
| 0x40 | `mUIPosX` | `u32` |  |  |
| 0x40 | `mUIPosY` | `u32` |  |  |
| 0x44 | `mColorType` | `u8` |  |  |
| 0x45 | `mPad` | `u8[3]` |  |  |
| 0x48 | `mExistConditionTrainsitionFromAll` | `bool` |  |  |
| 0x4c | `mConditionTrainsitionFromAllId` | `u32` |  |  |

## Enums

### `cAIFSMNode::SETTING`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `SET_AFTER_TRANSITION_CHECK` | 1 |  |
| `SET_IMMEDIATE_NEXT_MOVE` | 2 |  |
| `SET_GO_ON_BY_TRANSITION` | 4 |  |
| `SET_TRANSITION_FROM_ALL_ONCE` | 8 |  |
| `DEFAULT_SETTING` | 1 |  |
| `NO_SETTING` | 0 |  |

## Where the code reads it

- `cAIFSM::Core::setStatus` (`rAIFSM/cAIFSM.cpp`)
- `cAIFSMCluster::createNodeList` (`shared/rAIFSM.cpp`)
- `cAIFSMCluster::getNode` (`shared/rAIFSM.cpp`)
- `cAIFSMCluster::searchNode` (`shared/rAIFSM.cpp`)
- `cAIFSMCluster::setNode` (`shared/rAIFSM.cpp`)
- `cAIFSMCluster::~cAIFSMCluster` (`shared/rAIFSM.cpp`)
- `cAIFSMNode::MyDTI::newInstance` (`shared/rAIFSM.cpp`)

## Related

- Base: [`cAIResource`](cAIResource.md)
- The resource: [`rAIFSM`](../../resource-classes/ai-and-fsm/rAIFSM.md)

<!-- data-model:generated end -->
