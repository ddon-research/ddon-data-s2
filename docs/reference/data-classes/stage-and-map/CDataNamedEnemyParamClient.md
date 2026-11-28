# `CDataNamedEnemyParamClient`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `CDataNamedEnemyParamClient : CPacketDataBase : MtObject` |
| Size | 64 bytes (0x40), a class |
| Header | `recompilation/src/DD_ONLINE/prog/Protocol/PacketData/Enemy.h` |
| Held by | `cGroupParam::mNameEnemyParams` |
| Reached from | [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `m_unId` | `u32` |  |  |
| 0xc | `m_usRateHp` | `u16` |  |  |
| 0xe | `m_usRateHpPart` | `u16` |  |  |
| 0x10 | `m_usRatePhyAttackBase` | `u16` |  |  |
| 0x12 | `m_usRatePhyAttackEq` | `u16` |  |  |
| 0x14 | `m_usRatePhyDefenceBase` | `u16` |  |  |
| 0x16 | `m_usRatePhyDefenceEq` | `u16` |  |  |
| 0x18 | `m_usRateMagAttackBase` | `u16` |  |  |
| 0x1a | `m_usRateMagAttackEq` | `u16` |  |  |
| 0x1c | `m_usRateMagDefenceBase` | `u16` |  |  |
| 0x1e | `m_usRateMagDefenceEq` | `u16` |  |  |
| 0x20 | `m_usRateStr` | `u16` |  |  |
| 0x22 | `m_usRateGuardAtk` | `u16` |  |  |
| 0x24 | `m_usRateGuardDefBase` | `u16` |  |  |
| 0x26 | `m_usRateGuardDefEq` | `u16` |  |  |
| 0x28 | `m_usRateShrinkDef` | `u16` |  |  |
| 0x2a | `m_usRateBlowDef` | `u16` |  |  |
| 0x2c | `m_usRateDownDef` | `u16` |  |  |
| 0x2e | `m_usRateShakeDef` | `u16` |  |  |
| 0x30 | `m_usRateShrinkDefPart` | `u16` |  |  |
| 0x32 | `m_usRateBlowDefPart` | `u16` |  |  |
| 0x34 | `m_usRateOcdDef` | `u16` |  |  |
| 0x36 | `m_usRateOcdAtk` | `u16` |  |  |
| 0x38 | `m_ucNameTypeId` | `u8` |  |  |

## Where the code reads it

- `CDataNamedEnemyParamClient::MyDTI::newInstance` (`shared/Enemy.cpp`)
- `~MtTypedArray` (`shared/MtCollection.instances.cpp`)

## Related

- Base: [`CPacketDataBase`](CPacketDataBase.md)
- The resource: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->
