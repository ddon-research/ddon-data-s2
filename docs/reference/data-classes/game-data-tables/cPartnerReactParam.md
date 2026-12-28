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
| 0x10 | `mNpcMotNo` | `s16` |  | The partner pawn's answer when `sReward::getTalkReleaseLv` is 0 or 1: an entry of the emote group, from which one emotion is drawn at random; negative for none (`cpPartnerPawn::checkReactionPl`). |
| 0x12 | `mNpcMotNo2` | `s16` |  | The answer at level 2. |
| 0x14 | `mNpcMotNo3` | `s16` |  | The answer at level 3. |
| 0x16 | `mNpcMotNo4` | `s16` |  | The answer at any higher level. |

## Enums

### `cPartnerReactParam::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 4 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cPartnerReactParam` records: 70 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mIsNmlAct` | 0x8 | 70 | 2 |  |  | `false` (69), `true` (1) |
| `mActNo` | 0xc | 70 | 70 | `0` | `222` | `0` (1), `1` (1), `10` (1) |
| `mNpcMotNo` | 0x10 | 70 | 5 | `0` | `60` | `15` (26), `59` (23), `60` (10) |
| `mNpcMotNo2` | 0x12 | 70 | 8 | `0` | `21` | `20` (19), `14` (13), `6` (12) |
| `mNpcMotNo3` | 0x14 | 70 | 10 | `0` | `18` | `18` (16), `10` (12), `7` (9) |
| `mNpcMotNo4` | 0x16 | 70 | 41 | `0` | `58` | `5` (6), `0` (4), `22` (4) |

## Where the code reads it

- `cpPartnerPawn::checkReactionPl` (`recompilation/src/DD_ONLINE/prog/cpPartnerPawn.cpp`)
- `rPartnerReactParam::loadData` (`recompilation/src/DD_ONLINE/prog/rPartnerReactParam.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rPartnerReactParam`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rPartnerReactParam`](../../resource-classes/game-data-tables/rPartnerReactParam.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Pawns](../../../explanation/features/pawns.md).

## Sample

A file of [`rPartnerReactParam`](../../resource-classes/game-data-tables/rPartnerReactParam.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/MyRoom/etc/npc/partnerReact.ppr.json`](/client/02030004-v2/MyRoom/etc/npc/partnerReact.ppr.json).
