# `cNpcCustomSkill`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cNpcCustomSkill : MtObject` |
| Size | 32 bytes (0x20), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rNpcCustomSkill.h` |
| Reached from | [`rNpcCustomSkill`](../../resource-classes/game-data-tables/rNpcCustomSkill.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mThinkId` | `u32` |  | The NPC's think (AI) id; `sNpcManager::getNpcCustomSkill` finds the record whose `mThinkId` equals the think index it is asked for. *(read in the code)* |
| 0xc | `mCustomSkill1` | `u16` |  | The custom skill in the first place of the right palette (`uControlNpc::setJobParam`). |
| 0xe | `mCustomSkill2` | `u16` |  | The custom skill in the second place of the right palette; 255 none. |
| 0x10 | `mCustomSkill3` | `u16` |  | The custom skill in the first place of the left palette; 255 (none) in 21 of 48. |
| 0x12 | `mCustomSkill4` | `u16` |  | The custom skill in the second place of the left palette; 255 (none) in 28. |
| 0x14 | `mCustomSkillLv1` | `u16` |  | The level of `mCustomSkill1`, 0 to 10. |
| 0x16 | `mCustomSkillLv2` | `u16` |  | The level of `mCustomSkill2`. |
| 0x18 | `mCustomSkillLv3` | `u16` |  | The level of `mCustomSkill3`. |
| 0x1a | `mCustomSkillLv4` | `u16` |  | The level of `mCustomSkill4`. |
| 0x1c | `mNormalSkillBit` | `u16` |  | The normal skills the NPC gets at level 1, a bit mask: 2 the job's first, 4 its second, 8 its third (`uControlNpc::setJobParam`); 0, 2, 4, 6, 10 or 14. |

## Enums

### `cNpcCustomSkill::ResStatus`

| Enumerator | Value | Meaning |
| --- | --- | --- |
| `DATA_VERSION` | 5 | The format version the load expects; the file carries it first. *(the enumerator; the r* page's At a glance)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cNpcCustomSkill` records: 48 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mThinkId` | 0x8 | 48 | 48 | `0` | `1080` | `0` (1), `100` (1), `1001` (1) |
| `mCustomSkill1` | 0xc | 48 | 11 | `0` | `12` | `1` (18), `3` (7), `5` (6) |
| `mCustomSkill2` | 0xe | 48 | 11 | `0` | `255` | `2` (9), `5` (9), `6` (7) |
| `mCustomSkill3` | 0x10 | 48 | 11 | `0` | `255` | `255` (21), `5` (7), `10` (4) |
| `mCustomSkill4` | 0x12 | 48 | 13 | `0` | `255` | `255` (28), `12` (3), `10` (2) |
| `mCustomSkillLv1` | 0x14 | 48 | 7 | `0` | `10` | `3` (21), `7` (9), `10` (7) |
| `mCustomSkillLv2` | 0x16 | 48 | 9 | `0` | `10` | `3` (14), `7` (9), `10` (7) |
| `mCustomSkillLv3` | 0x18 | 48 | 9 | `0` | `10` | `1` (19), `7` (11), `8` (4) |
| `mCustomSkillLv4` | 0x1a | 48 | 6 | `0` | `10` | `1` (23), `7` (10), `8` (5) |
| `mNormalSkillBit` | 0x1c | 48 | 6 | `0` | `14` | `0` (13), `14` (13), `6` (10) |

## Where the code reads it

- `rNpcCustomSkill::loadData` (`recompilation/src/DD_ONLINE/prog/rNpcCustomSkill.cpp`)
- `sNpcManager::getNpcCustomSkill` (`recompilation/src/DD_ONLINE/prog/sNpcManager.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rNpcCustomSkill`, which the export leaves out
- `uControlNpc::setJobParam` (`recompilation/src/DD_ONLINE/prog/uControlNpc.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rNpcCustomSkill`](../../resource-classes/game-data-tables/rNpcCustomSkill.md)

<!-- data-model:generated end -->

**See also:** how the game uses this class in [NPCs and dialogue](../../../explanation/features/npcs.md).

## Sample

A file of [`rNpcCustomSkill`](../../resource-classes/game-data-tables/rNpcCustomSkill.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/npc/npc_common/obj/npc/npccustom.ncs.json`](/client/02030004-v2/npc/npc_common/obj/npc/npccustom.ncs.json).
