# Item ids and the catalogue's contents

Every item of the [PC client](../glossary.md#pc-client)'s catalogue (build 02030004, [`client/02030004-v2/base/etc/itemlist.ipa.json`](/client/02030004-v2/base/etc/itemlist.ipa.json), whose items carry their names and descriptions beside their ids; the counts here were read through [ddon-extractor](../glossary.md#ddon-extractor)'s JSON), grouped by kind, with the id ranges, the equipment's slots, weapons and jobs, the weapon archives, and the craft and preset tables. How the catalogue is built and used: [Items, equipment and crafting](../../explanation/features/items.md).

!!! note "What is measured and what is inferred"
    The counts are measured over every record. The client reads no meaning into an id's digits: `rItemList::getItemList(no)` looks the id up in an index (`mpIndexTbl`, filled by `createIndexTable`), and the kind is the record's `mCategory`. The names in the tables are [DWARF](../glossary.md#dwarf)'s (`rItemList::ITEM_CATEGORY`, `nCharacterData::EQUIP_CATEGORY`, `nWeapon::WEAPON_CATEGORY`, `rItemList::KIND_TYPE`); a column headed *extractor* gives ddon-extractor's own name. The dump is a newer build than the [ELF](../glossary.md#elf) (02030004 against 02020005), so it holds values the ELF's enums lack.

Generated from the client's files (do not edit by hand), over 13,459 records: ids 34 to 17,154, each used once; for every record `mNameId` equals the record's index, so `item_name.gmd` is in catalogue order.

## The kinds and their ids

<!-- feature:items-kinds begin -->
| `mCategory` | DWARF `ITEM_CATEGORY` | extractor | Items | Lowest id | Highest id | Runs of consecutive ids |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | `CATEGORY_USE_ITEM` | `ITEM_CATEGORY_USE` | 330 | 34 | 17,107 | 31 |
| 2 | `CATEGORY_MATERIAL_ITEM` | `ITEM_CATEGORY_MATERIAL` | 1,224 | 1,053 | 16,834 | 69 |
| 3 | `CATEGORY_ARMS` | `ITEM_CATEGORY_EQUIP` | 11,683 | 62 | 17,154 | 163 |
| 4 | `CATEGORY_KEY_ITEM` | `ITEM_CATEGORY_KEY` | 21 | 1,026 | 7,578 | 10 |
| 5 | `CATEGORY_JOB_ITEM` | `ITEM_CATEGORY_JOB` | 19 | 9,858 | 15,672 | 4 |
| 6 | `CATEGORY_FURNITURE` | `ITEM_CATEGORY_FURNITURE` | 90 | 11,760 | 17,105 | 13 |
| 7 | `CATEGORY_CRAFT_RECIPE` | `ITEM_CATEGORY_CRAFT_RECIPE` | 58 | 13,316 | 17,108 | 5 |
| 8 | (not in this build) | `ITEM_CATEGORY_PROFILE_BG` | 20 | 13,193 | 13,212 | 1 |
| 9 | (not in this build) | `ITEM_CATEGORY_EDIT_PARTS` | 4 | 13,213 | 13,216 | 1 |
| 10 | (not in this build) | `ITEM_CATEGORY_EMOTION` | 5 | 13,257 | 13,261 | 1 |
| 12 | (not in this build) | `ITEM_CATEGORY_PAWN_TALK` | 5 | 13,254 | 16,238 | 2 |
<!-- feature:items-kinds end -->

## The id blocks

Which kinds fill each block of 1,000 ids. No block is one kind's: equipment fills most, and materials, consumables and the rest sit among it, so a range does not tell the kind *(that ids were handed out in batches of new content is [inferred](../glossary.md#inferred) from this mix)*. No id lies in 6,000 to 6,999.

<!-- feature:items-id-blocks begin -->
| Block | Items by kind |
| --- | --- |
| 0 to 999 | EQUIP 926, USE 25 |
| 1,000 | EQUIP 344, KEY 13, MATERIAL 5, USE 1 |
| 2,000 | EQUIP 930 |
| 3,000 | EQUIP 929 |
| 4,000 | EQUIP 929 |
| 5,000 | EQUIP 702, MATERIAL 1 |
| 7,000 | MATERIAL 252, USE 13, EQUIP 9, KEY 8 |
| 8,000 | EQUIP 892, MATERIAL 49 |
| 9,000 | EQUIP 704, MATERIAL 193, USE 66, JOB 5 |
| 10,000 | EQUIP 855, MATERIAL 16, JOB 10, USE 9 |
| 11,000 | EQUIP 806, MATERIAL 104, USE 7, FURNITURE 1 |
| 12,000 | EQUIP 944, MATERIAL 1 |
| 13,000 | EQUIP 347, MATERIAL 201, USE 172, FURNITURE 28, CRAFT_RECIPE 21, PROFILE_BG 20, EMOTION 5, EDIT_PARTS 4, PAWN_TALK 3 |
| 14,000 | EQUIP 967, FURNITURE 8, MATERIAL 6, USE 4 |
| 15,000 | EQUIP 867, MATERIAL 82, JOB 4 |
| 16,000 | EQUIP 472, MATERIAL 314, FURNITURE 52, CRAFT_RECIPE 36, USE 31, PAWN_TALK 2 |
| 17,000 | EQUIP 60, USE 2, FURNITURE 1, CRAFT_RECIPE 1 |
<!-- feature:items-id-blocks end -->

## The sub-categories

The record's `mCategory2` is a union whose member the kind selects.

| Kind | Sub-category (DWARF) | Items |
| --- | --- | --- |
| `USE_ITEM` | `USE_CATEGORY_NONE`, `DOOR_KEY`, `THROW`, `MINE`, `LUMBER`, `KEY` | 298, 14, 9, 3, 3, 3 |
| `MATERIAL_ITEM` | `MATERIAL_CATEGORY_ELEMENT_ARMOR`, `ELEMENT_WEP`, `OTHER`, `SPECIALTY_GOODS`, `STONE`, `JEWEL`, `APPRAISAL`, `LIQUID`, `METAL`, `GRASS`, `MEAT`, `BARK`, `FANG`, `CLOTH`, `BANDEROLE`, `WOODCHIP`, `WING`, `HORN`, `WOOL`, `THREAD`, `BONE`, `SAND`, `MUSHROOM`, `COLOR`, `SPECIAL_WEP`, `SPECIAL_ARMOR` | 453, 177, 132, 80, 28, 26, 26, 24, 24, 23, 22, 21, 21, 20, 19, 18, 17, 16, 15, 12, 12, 12, 12, 8, 3, 3 |
| `ARMS` | `EQUIP_CATEGORY_WEP_MAIN`, `ARMOR_BODY`, `ARMOR_HELM`, `ARMOR_LEG`, `ARMOR_ARM`, `WEP_SUB`, `ACCESSORY`, `WEAR_BODY`, `WEAR_LEG`, `JEWELRY`, `COSTUME`, `LANTERN` | 4,171, 1,576, 1,295, 1,174, 1,092, 672, 472, 406, 396, 219, 204, 6 |
| `ARMS`, jewelry | `EQUIP_SUB_CATEGORY_JEWELRY_COMMON` 1, `RING` 2, `BRACELET` 3, `PIERCE` 4 (extractor `EARRING`) | 135, 20, 26, 35 |

Of the 11,683 pieces, 4,843 carry a weapon's parameters (`rWeaponParam`) and 6,840 an armour's (`rProtectorParam`); none carries neither. Their level (`mIsUseLv`) runs from 1 to 80 and the rank (`mRank`) of all items from 0 to 75.

## Weapons and jobs

`rWeaponParam::mWepCategory` is a `nWeapon::WEAPON_CATEGORY`; the job column counts the pieces whose `mIsUseJob` holds the job's bit (bit `N` for job `N`, as `rItemParam::getUseJob(jobType)` tests it). Each kind belongs to one job; up to nine pieces of a kind also carry the other jobs' bits.

| `mWepCategory` | DWARF | extractor | Pieces | Its job's pieces | Pieces of each other job |
| --- | --- | --- | --- | --- | --- |
| 1 | `SWORD` | `SWORD` | 495 | job 1, 488 | 9 |
| 2 | `SHIELD` | `SHIELD` | 342 | job 1, 336 | 8 |
| 3 | `GSWORD` | `GREATSWORD` | 427 | job 7, 424 | 6 |
| 4 | `SHIELD_L` | `GREATSHIELD` | 476 | job 5, 474 | 5 |
| 5 | `MACE` | `ROD` | 330 | job 5, 329 | 5 |
| 6 | `DAGGER` | `DAGGER` | 473 | job 2, 470 | 7 |
| 7 | `BOW` | `BOW` | 470 | job 3, 466 | 7 |
| 8 | `GUN` | `MAGICK_GAUNTLET` | 345 | job 9, 344 | 1 |
| 9 | `BOW_MG` | `MAGICK_BOW` | 434 | job 8, 432 | 3 |
| 11 | `WAND` | `STAFF` | 452 | job 4, 449 | 5 |
| 12 | `WAND_DX` | `ARCHISTAFF` | 443 | job 6, 439 | 5 |
| 13 | `LANCE` | `SPIRIT_LANCE` | 156 | job 10, 154 | 0 |

The job masks over all equipment: 19 distinct values; 2,579 pieces any of the ten jobs may wear (`0x7fe`), 293 with the mask 0, and 5,134 for one job alone. Usable per job: job 1 4,414, job 2 4,070, job 3 4,066, job 4 4,051, job 5 4,400, job 6 4,041, job 7 4,025, job 8 4,036, job 9 3,950, job 10 3,660.

## Weapon archives

A weapon's model is found by its tag: `rWeaponParam::mModelTagId` is a row's `Mtag` in `wep_res_table/etc/wepResTable.wrt` (1,367 rows), whose `ArcTag` names the archive. The 453 archives `wp/wp3CCnnn.arc` hold the models. Every weapon with a row (4,835 of 4,843; 8 have none) lies in the archive prefix of its category, `CC` being `mWepCategory` minus one:

| Prefix | Category | Weapons |
| --- | --- | --- |
| `wp300` | `SWORD` | 494 |
| `wp301` | `SHIELD` | 342 |
| `wp302` | `GSWORD` | 426 |
| `wp303` | `SHIELD_L` | 475 |
| `wp304` | `MACE` | 330 |
| `wp305` | `DAGGER` | 472 |
| `wp306` | `BOW` | 469 |
| `wp307` | `GUN` | 345 |
| `wp308` | `BOW_MG` | 433 |
| `wp310` | `WAND` | 451 |
| `wp311` | `WAND_DX` | 442 |
| `wp312` | `LANCE` | 156 |

The ELF names fourteen shell tables of the same numbering, `RES_ID_WEP300_SHI` to `RES_ID_WEP313_SHI`. The table's other tags name the armour archives by slot prefix (`aa`, `ab`, `ac`, `ah`, `al`, `ao`, `wb`, `wl`, `lt`) *(the slots are inferred from the letters: `ah` helm, `ab` body, `aa` arm, `al` leg)*.

## Parameters and flags

- **Item parameters** (`rParam`): 1,120 on 937 items. By the extractor's names of `mKindType`: `ABILITY` 305, `ABILITY_LEARN` 138, `HP_RECOVER` 31, `AREA_POINT` 20, `SKILL_LEARN` 20, `ATTACK_UP_ELEMENT` 20, `MAGICATTACK_UP_ELEMENT` 20, `ST_RECOVER` 16, `CURRENCY` 12, `DEFENCE_UP_ELEMENT` 11, `MAGICDEFENSE_UP_ELEMENT` 11, `SLEEP_CLEAR` 10. The value is `rParam::PARAM_KIND` for a consumable and `ELEMENT_PARAM_KIND` for a crest; the extractor's names mix both lists.
- **Flags** (`rItemParam::FLAG_TYPE`, bits of `mFlag`): `SELL` 12,939, `BAZAAR` 615, `USE_NPC` 584, `UNUSE_LOBBY` 12; 412 items have none.

## The craft, gathering and preset tables

| File | Class | Rows |
| --- | --- | --- |
| `craft_common/craft/craf_cap.ccp` | rCraftCapPass | 8 |
| `craft_common/craft/craftskill_cost.ckc` | rCraftSkillCost | 182 |
| `craft_common/craft/craftskill_spd.cks` | rCraftSkillSpd | 121 |
| `craft_common/craft/craft_upgrade_exp.cuex` | rCraftUpGradeExp | 6 |
| `craft_common/craft/craft_exp.cee` | rCraftElementExp | 50 |
| `craft_common/craft/craft_element_exp.cee` | rCraftElementExp | 80 |
| `craft_common/craft/craft_color_exp.cee` | rCraftElementExp | 75 |
| `game_common/craft/craft_quality.cqr` | rCraftQuality | 6: the upgrade rocks 8035, 8036, 8052 (attack) and 8067, 8068, 8084 (defence), levels 1 and 2 |
| `game_common/param/gathering_item.gat` | rGatheringItem | 24: which tool works on which point type: lumber knives (types 1 to 3), pickaxes (5 to 10), lockpicks (12 to 14), each better tool on more types |
| `npc/npc_common/etc/npc/npcConstItem.nci` | rNpcConstItem | 26 |

The equipment presets: 21 files, 145 filled slots, and in every one the piece's `EQUIP_CATEGORY` equals the slot's index (slot 0, `EQUIP_CATEGORY_TOP`, stays empty).
