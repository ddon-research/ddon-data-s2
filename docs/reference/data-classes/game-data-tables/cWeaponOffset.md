# `cWeaponOffset`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cWeaponOffset : MtObject` |
| Size | 208 bytes (0xd0), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rWeaponOffset.h` |
| Reached from | [`rWeaponOffset`](../../resource-classes/game-data-tables/rWeaponOffset.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mConstType` | `u32` |  | How the weapon is fixed, `CONST_OFFSET` 0 or `CONST_SKIN` 1. *(names: the enum through ddon-extractor)* |
| 0xc | `mJntNo` | `s32` |  | The joint in the normal pose. *(inferred: the field name)* |
| 0x10 | `mRot` | `MtVector3` | 16 | The rotation in the normal pose, in degrees. *(inferred: the field name and values)* |
| 0x20 | `mOfs` | `MtVector3` | 16 | The offset in the normal pose. *(inferred: the field name)* |
| 0x30 | `mFat` | `f32` |  | The body-fat value the offset is for: 1 or 0.5. *(inferred: the field name)* |
| 0x34 | `mJntNoHold` | `s32` |  | The joint while held. *(inferred: the field name)* |
| 0x40 | `mRotHold` | `MtVector3` | 16 | The rotation while held. *(inferred: the field name)* |
| 0x50 | `mOfsHold` | `MtVector3` | 16 | The offset while held. *(inferred: the field name)* |
| 0x60 | `mFatHold` | `f32` |  | The fat value while held. *(inferred: the field name)* |
| 0x64 | `mJntNoDamage` | `s32` |  | The joint while damaged. *(inferred: the field name)* |
| 0x70 | `mRotDamage` | `MtVector3` | 16 | The rotation while damaged. *(inferred: the field name)* |
| 0x80 | `mOfsDamage` | `MtVector3` | 16 | The offset while damaged. *(inferred: the field name)* |
| 0x90 | `mFatDamage` | `f32` |  | The fat value while damaged. *(inferred: the field name)* |
| 0x94 | `mJntNoSpecial` | `s32` |  | The joint in the special pose. *(inferred: the field name)* |
| 0xa0 | `mRotSpecial` | `MtVector3` | 16 | The rotation in the special pose. *(inferred: the field name)* |
| 0xb0 | `mOfsSpecial` | `MtVector3` | 16 | The offset in the special pose. *(inferred: the field name)* |
| 0xc0 | `mFatSpecial` | `f32` |  | The fat value in the special pose. *(inferred: the field name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cWeaponOffset` records: 42 records in 3 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mConstType` | 0x8 | 42 | 2 | `0` | `1` | `0` (41), `1` (1) |
| `mJntNo` | 0xc | 42 | 9 | `0` | `152` | `0` (16), `2` (9), `13` (5) |
| `mFat` | 0x30 | 42 | 2 | `0.5` | `1` | `1` (37), `0.5` (5) |
| `mJntNoHold` | 0x34 | 42 | 9 | `0` | `152` | `0` (16), `150` (8), `151` (5) |
| `mFatHold` | 0x60 | 42 | 2 | `0.5` | `1` | `1` (41), `0.5` (1) |
| `mJntNoDamage` | 0x64 | 42 | 9 | `0` | `152` | `0` (16), `8` (12), `12` (5) |
| `mFatDamage` | 0x90 | 42 | 2 | `0.5` | `1` | `1` (41), `0.5` (1) |
| `mJntNoSpecial` | 0x94 | 42 | 7 | `0` | `152` | `0` (26), `150` (5), `8` (5) |
| `mFatSpecial` | 0xc0 | 42 | 2 | `0.5` | `1` | `1` (41), `0.5` (1) |

## Where the code reads it

- `rWeaponOffset::loadData` (`recompilation/src/DD_ONLINE/prog/rWeaponOffset.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rWeaponOffset`, which the export leaves out
- `uWeapon::createWeaponModelCore` (`recompilation/src/DD_ONLINE/prog/uWeapon.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rWeaponOffset`](../../resource-classes/game-data-tables/rWeaponOffset.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [Items, equipment and crafting](../../../explanation/features/items.md).

## Sample

A file of [`rWeaponOffset`](../../resource-classes/game-data-tables/rWeaponOffset.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/weapon_offset/primary.wpn_ofs.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/weapon_offset/primary.wpn_ofs.json).
