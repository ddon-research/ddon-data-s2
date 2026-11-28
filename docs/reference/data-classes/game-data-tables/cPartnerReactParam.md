# `cPartnerReactParam`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cPartnerReactParam : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rPartnerReactParam.h` |
| Reached from | [`rPartnerReactParam`](../../resource-classes/game-data-tables/rPartnerReactParam.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mIsNmlAct` | `bool` |  | Whether the action is a normal one: true in one of 70. *(inferred: the field name)* |
| 0xc | `mActNo` | `u32` |  | The action number, 0 to 69 and 222. *(values)* |
| 0x10 | `mNpcMotNo` | `s16` |  | The first NPC motion played. *(inferred: the field name)* |
| 0x12 | `mNpcMotNo2` | `s16` |  | The second NPC motion. *(inferred: the field name)* |
| 0x14 | `mNpcMotNo3` | `s16` |  | The third NPC motion. *(inferred: the field name)* |
| 0x16 | `mNpcMotNo4` | `s16` |  | The fourth NPC motion. *(inferred: the field name)* |

## Enums

### `cPartnerReactParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 4 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cPartnerReactParam::MyDTI::newInstance` (`rPartnerReactParam/rPartnerReactParam.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rPartnerReactParam/rPartnerReactParam.cpp`)
- `getDataNum` (`rPartnerReactParam/rPartnerReactParam.cpp`)
- `load` (`rPartnerReactParam/rPartnerReactParam.cpp`)
- `loadCore` (`rPartnerReactParam/rPartnerReactParam.cpp`)
- `rPartnerReactParam::loadData` (`rPartnerReactParam/rPartnerReactParam.cpp`)
- `save` (`derived/rPartnerReactParam.save.cpp`)
- `~rTbl2` (`rPartnerReactParam/rPartnerReactParam.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rPartnerReactParam`](../../resource-classes/game-data-tables/rPartnerReactParam.md)

<!-- data-model:generated end -->
