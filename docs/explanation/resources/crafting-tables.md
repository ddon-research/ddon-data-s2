# Crafting tables

What the client knows about crafting in numbers: the level caps and when they rose, the rank curves of the [pawns](../../reference/glossary.md#pawn)' craft skill, crests and colours, the speed and cost of a craft, the upgrade experience and the upgrade rocks. For readers who know the [crafting feature](../features/items.md), which explains `sCraftManager`, the recipes and the [packets](../../reference/glossary.md#packet); this page is about the six tables under `craft_common/craft/` and what their rows hold.

!!! note "Evidence"
    The classes and fields are [DWARF](../../reference/glossary.md#dwarf)'s; the readers are the reconstructed bodies in `recompilation/` (`sCraftManager::getCraftCapDataFromStartLv`, `getCraftCapDataFromCapLv`, `getPawnCraftNextExp`, `getCraftUpGradeExpMax`, `cCraftSkill::getSpdRate`, `cCraftSkillSpdData::getRate`). The values are the [PC client](../../reference/glossary.md#pc-client) 02030004's files, decoded the way each class's load reads them; item names are `itemlist.ipa`'s, decoded as [ddon-extractor](../../reference/glossary.md#ddon-extractor) does. Each class page marks what rests on a name only as *[inferred](../../reference/glossary.md#inferred)*.

## Six tables, one manager

Every craft table is an [rTbl2](../../reference/formats/rtbl2.md): a version, a count and fixed records. `sCraftManager` loads them once and keeps a pointer to each (`mpCraftCap`, `mpCraftupGradeExp`, `mpCraftElementExp`, `mpCraftColorExp`, `mpCraftExp`); the pawns' craft skill (`cCraftSkill`) holds the speed table.

| Table | File | Rows | Keyed by | What a row says |
| --- | --- | --- | --- | --- |
| [rCraftCapPass](../../reference/resource-classes/game-data-tables/rCraftCapPass.md) | `craf_cap.ccp` | 8 | start level, cap | a raise of the craft level cap, its recipe and the version that brought it |
| [rCraftElementExp](../../reference/resource-classes/game-data-tables/rCraftElementExp.md) | `craft_exp.cee` | 50 | row = rank | the pawns' craft rank: experience to the next rank |
| | `craft_element_exp.cee` | 80 | row = rank | crest ranks: experience and price |
| | `craft_color_exp.cee` | 75 | row = rank | colour ranks: experience and price |
| [rCraftSkillSpd](../../reference/resource-classes/game-data-tables/rCraftSkillSpd.md) | `craftskill_spd.cks` | 121 | row = level | two production-speed rates, per mille |
| [rCraftSkillCost](../../reference/resource-classes/game-data-tables/rCraftSkillCost.md) | `craftskill_cost.ckc` | 182 | total skill points | four cost rates, in percent |
| [rCraftUpGradeExp](../../reference/resource-classes/game-data-tables/rCraftUpGradeExp.md) | `craft_upgrade_exp.cuex` | 6 | row = rank | the experience an upgrade rank needs |
| [rCraftQuality](../../reference/resource-classes/game-data-tables/rCraftQuality.md) | `craft_quality.cqr` | 6 | item id | an upgrade rock and its quality level |

Two ways of keying run through them. Most tables are curves read by position: the code asks for row `rank` or row `Lv` and checks it against `getDataNum()` (`getPawnCraftNextExp(res, rank)`, `getCraftUpGradeExpMax(rank)`, `getSpdRate(type, Lv)`), so the file's order is the rank order. The cap and quality tables are searched instead: `getCraftCapDataFromStartLv` walks the rows for a matching `mStartLv`, `getCraftCapDataFromCapLv` for a matching `mLvCap`, and `cCraftPlusItem::getQualityResource(itemID)` for the item.

## The level cap moved with the game's versions

The cap table is a history. Its eight rows chain: each row's cap is the next row's start (8 to 16, 16 to 21, ... 46 to 51), and `mVer` reads as the game version times 100 (100 to 230, versions 1.0 to 2.3) *(inferred: the name and the values)*. Each step names a recipe, a number of the server's recipe list: the client has no recipe file, recipes arrive in `S2C_GET_CRAFT_RECIPE_RES` ([items](../features/items.md)), and only four of the eight numbers happen to be item ids too, so they are not items.

## The curves

- **Craft rank** (`craft_exp`): experience 0, 8, 120, 240, 400, ... up to 186,457 at the last of 50 rows; the price column is 0 or 1, unused for this curve *(inferred from the values)*.
- **Crests and colours** (`craft_element_exp`, `craft_color_exp`): the same class, shorter steps (30, 50, 70, ... up to 350) and a price that rises from 100 to 30,000 gold *(the unit: inferred from the name)*.
- **Speed** (`craftskill_spd`): kind 0 falls from 1000 to 400 per mille over 121 levels and kind 1 from 995 to 40; `cCraftSkillSpdData::getRate(type)` returns `mSpdRate1` for type 0 and `mSpdRate2` for type 1, and 0 for any other.
- **Cost** (`craftskill_cost`): four rates that fall as a pawn's total skill points rise, the first from 100 to 6.2 percent *(what the four levels are: inferred from the names)*.
- **Upgrade experience** (`craft_upgrade_exp`): 0, 350, 700, 1000, 1500, 800 in file order.

## Upgrade rocks

`craft_quality.cqr` names six items: 8035 "Attack Upgrade Rock" and 8067 its defence twin at quality level 1, the "Quality" rocks 8036 and 8068 and the White Dragon rocks 8052 and 8084 at level 2. Bonus 0 and rank limit 255 in every row: in this build the table distinguishes the rocks only by level.
