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
| 0x8 | `m_unId` | `u32` |  | The named-enemy parameter id, a packet field the server sends (`CData…` is the packet naming) *(inferred: the name)*. |
| 0xc | `m_usRateHp` | `u16` |  | The rate applied to the enemy's HP, in percent *(inferred: the name; the unit is a lead)*. |
| 0xe | `m_usRateHpPart` | `u16` |  | The rate for its parts' HP *(inferred: the name)*. |
| 0x10 | `m_usRatePhyAttackBase` | `u16` |  | The rate for base physical attack *(inferred: the name)*. |
| 0x12 | `m_usRatePhyAttackEq` | `u16` |  | The rate for equipment physical attack *(inferred: the name)*. |
| 0x14 | `m_usRatePhyDefenceBase` | `u16` |  | The rate for base physical defence *(inferred: the name)*. |
| 0x16 | `m_usRatePhyDefenceEq` | `u16` |  | The rate for equipment physical defence *(inferred: the name)*. |
| 0x18 | `m_usRateMagAttackBase` | `u16` |  | The rate for base magick attack *(inferred: the name)*. |
| 0x1a | `m_usRateMagAttackEq` | `u16` |  | The rate for equipment magick attack *(inferred: the name)*. |
| 0x1c | `m_usRateMagDefenceBase` | `u16` |  | The rate for base magick defence *(inferred: the name)*. |
| 0x1e | `m_usRateMagDefenceEq` | `u16` |  | The rate for equipment magick defence *(inferred: the name)*. |
| 0x20 | `m_usRateStr` | `u16` |  | The rate for strength *(inferred: the name)*. |
| 0x22 | `m_usRateGuardAtk` | `u16` |  | The rate for guard attack *(inferred: the name)*. |
| 0x24 | `m_usRateGuardDefBase` | `u16` |  | The rate for base guard defence *(inferred: the name)*. |
| 0x26 | `m_usRateGuardDefEq` | `u16` |  | The rate for equipment guard defence *(inferred: the name)*. |
| 0x28 | `m_usRateShrinkDef` | `u16` |  | The rate for resistance to flinching *(inferred: the name)*. |
| 0x2a | `m_usRateBlowDef` | `u16` |  | The rate for resistance to knock-back *(inferred: the name)*. |
| 0x2c | `m_usRateDownDef` | `u16` |  | The rate for resistance to knock-down *(inferred: the name)*. |
| 0x2e | `m_usRateShakeDef` | `u16` |  | The rate for resistance to being shaken off *(inferred: the name)*. |
| 0x30 | `m_usRateShrinkDefPart` | `u16` |  | The flinch resistance of its parts *(inferred: the name)*. |
| 0x32 | `m_usRateBlowDefPart` | `u16` |  | The knock-back resistance of its parts *(inferred: the name)*. |
| 0x34 | `m_usRateOcdDef` | `u16` |  | The rate for debilitation (status) resistance *(inferred: the name)*. |
| 0x36 | `m_usRateOcdAtk` | `u16` |  | The rate for debilitation (status) attack *(inferred: the name)*. |
| 0x38 | `m_ucNameTypeId` | `u8` |  | The kind of name shown with the enemy *(inferred: the name)*. |

## Values

The reconstruction's own `load` ran over 2,054 files of the resource classes that hold `CDataNamedEnemyParamClient`; no value of `CDataNamedEnemyParamClient` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `auto` (`recompilation/src/DD_ONLINE/prog/cPacket.instances.cpp`)
- `nUserSession::CPacket_S2C_GET_ENEMY_SET_LIST_RES::WritePacket` (`recompilation/src/DD_ONLINE/prog/Protocol/UserSession/S2C.cpp`)

## Related

- Base: [`CPacketDataBase`](CPacketDataBase.md)
- The resource class: [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Stages, travel and the area master](../../../explanation/features/world.md) and [Combat](../../../explanation/features/combat.md).

## Sample

A file of [`rLayoutGroupParamList`](../../resource-classes/stage-and-map/rLayoutGroupParamList.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json`](/client/02030004-v2/stage/st0100/st0100/scr/st0100/etc/st0100_e.gpl.json).
