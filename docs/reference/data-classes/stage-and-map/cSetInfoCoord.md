# cSetInfoCoord

The placement every set-info shares: the unit's name, where it stands (position, angle, scale) and its unit id. Each kind's `load` ends by calling `cSetInfoCoord::load`, so these fields are the last bytes of every record.

## At a glance

| | |
| --- | --- |
| [Base chain](../../glossary.md#base-chain) | `cSetInfoCoord : cSetInfo : MtObject` |
| Size | 72 bytes (0x48), the size its [DTI](../../glossary.md#dti) records |
| Header | [`recompilation/src/DD_ONLINE/prog/cSetInfoCoord.h`](/recompilation/src/DD_ONLINE/prog/cSetInfoCoord.h) |
| Held by | [rLayout](../../resource-classes/stage-and-map/rLayout.md), each record's `rLayout::SetInfo::mpInfo`; [rQuestList](../../resource-classes/game-data-other/rQuestList.md), `cQuestSet::mpSetInfo` (a `cSetInfo*` of any kind) |

## Fields

Offset, type and size are [DWARF](../../glossary.md#dwarf)'s. *Read* is the field's place among this class's own reads in its `load` and the bytes it takes in the file; *Values* count every record over the 13,648 files.

| Offset | Field | Type | Size | Read | Meaning | Values |
| --- | --- | --- | --- | --- | --- | --- |
| 0x8 | `mName` | `MtString` | 8 | 1: string to a zero byte | The unit to place: an object model `om<number>`, the enemy unit `em010100`, `Npc` or `cGeneralPointLifeArea`. *([inferred](../../glossary.md#inferred): the values over all files)* | 1,282 values; common: `om507392` ×1,522, `om502251` ×1,261, `om502010` ×1,075, `om507394` ×1,071 |
| 0x10 | `mPosition` | `MtFloat3` | 12 | 3: 3 × f32 | Where the unit stands, x, y and z in the [stage](../../glossary.md#stage)'s coordinates. *(inferred: the field name and the values)* | 56,955 values; common: (0, 0, 0) ×61, (13672.4, 5464.55, -21048.3) ×6, (10370.6, 5465.06, -21151.6) ×6, (10648.9, 5451.12, -21682.5) ×6 |
| 0x1c | `mAngle` | `MtFloat3` | 12 | 4: 3 × f32 | The unit's rotation in radians, almost always about y alone (1.571 is a quarter turn). *(inferred: the values)* | 21,118 values; common: (0, 0, 0) ×15,488, (0, 1.571, 0) ×1,446, (0, -1.571, 0) ×887, (0, -3.142, 0) ×545 |
| 0x28 | `mScale` | `MtFloat3` | 12 | 5: 3 × f32 | The unit's scale on each axis; 1 for every enemy, NPC and general point. *(inferred: the values)* | 319 values; common: (1, 1, 1) ×62,263, (1.5, 1.5, 1.5) ×422, (1.2, 1.2, 1.2) ×254, (1.3, 1.3, 1.3) ×202 |
| 0x34 | `mUnitID` | `s32` | 4 | 2: s32 | The number in `mName`: decimal for `om` names (in every object record), the digits read as hexadecimal for `em` names (`em010100` is 0x10100, every enemy record); 0 for NPCs and one constant, 0x78c5fb98, for general points. *(inferred: the values over all files)* | 500000 to 610001; 1,282 values; common: 507392 ×1,522, 502251 ×1,261, 502010 ×1,075, 507394 ×1,071 |
| 0x38 | `mAreaHitNo` | `s32` | 4 | 6: s32 | An area-hit number; -1 (none) in almost every record. *(inferred: the field name and the values)* | -1 to 1; 3 values; common: -1 ×64,041, 0 ×14, 1 ×3 |
| 0x3c | `mVersion` | `u32` | 4 | not read | Not in the file: `load` does not read it. |  |
| 0x40 | `mTblIndex` | `s32` | 4 | not read | Not in the file: `load` does not read it. |  |

The *Values* column above counts plain `cSetInfoOm` records. By kind, for the four kinds with the most records:

| Field | [cSetInfoOm](cSetInfoOm.md) (64,058) | [cSetInfoEnemy](cSetInfoEnemy.md) (14,442) | [cSetInfoGeneralPoint](cSetInfoGeneralPoint.md) (8,565) | [cSetInfoOmGather](cSetInfoOmGather.md) (1,745) |
| --- | --- | --- | --- | --- |
| `mName` | 1,282 values; common: `om507392` ×1,522, `om502251` ×1,261, `om502010` ×1,075, `om507394` ×1,071 | 2 values; common: `em010100` ×14,439, `em010308` ×3 | always `cGeneralPointLifeArea` | 37 values; common: `om520090` ×128, `om520171` ×120, `om520170` ×108, `om520162` ×100 |
| `mAngle` | 21,118 values | 4,584 values | 28 values | 845 values |
| `mScale` | 319 values; common: (1, 1, 1) ×62,263, (1.5, 1.5, 1.5) ×422, (1.2, 1.2, 1.2) ×254, (1.3, 1.3, 1.3) ×202 | always (1, 1, 1) | always (1, 1, 1) | always (1, 1, 1) |
| `mUnitID` | 500000 to 610001; 1,282 values; common: 507392 ×1,522, 502251 ×1,261, 502010 ×1,075, 507394 ×1,071 | 65792 to 66312; 2 values; common: 65792 ×14,439, 66312 ×3 | always 2026240920 | 513050 to 520171; 37 values; common: 520090 ×128, 520171 ×120, 520170 ×108, 520162 ×100 |
| `mAreaHitNo` | -1 to 1; 3 values; common: -1 ×64,041, 0 ×14, 1 ×3 | -1 to 1; 3 values; common: -1 ×14,387, 0 ×51, 1 ×4 | always -1 | always -1 |

### Positions

Each axis as minimum, 1st percentile, median, 99th percentile and maximum over every record of the kind. 7 plain `cSetInfoOm` records hold the bytes 0xcdcdcdcd (-4.316e8 as `f32`) in their position and are left out; the pattern a debug build writes into memory it has not initialised, not a place *(inferred: the bytes)*.

| Kind | Records | x | y | z |
| --- | --- | --- | --- | --- |
| [cSetInfoOm](cSetInfoOm.md) | 64,058 | -282962 / -217822 / -93.3 / 85166.6 / 1.079e+08 | -24093.3 / -3280 / 68.1 / 24360.8 / 1.079e+08 | -371370 / -295983 / -11460.1 / 114039 / 1.07852e+08 |
| [cSetInfoEnemy](cSetInfoEnemy.md) | 14,442 | -282846 / -218935 / -210.9 / 79090.3 / 113685 | -7898.7 / -4000 / 44.8 / 23736.9 / 41945.6 | -355516 / -305936 / -22288.5 / 172197 / 200753 |
| [cSetInfoGeneralPoint](cSetInfoGeneralPoint.md) | 8,565 | -272435 / -218358 / -192.2 / 89572.8 / 113145 | -5750 / -3600 / 104.1 / 25057.3 / 41437.1 | -355714 / -311162 / -22304.8 / 174429 / 201314 |
| [cSetInfoOmGather](cSetInfoOmGather.md) | 1,745 | -284112 / -235755 / -2004.4 / 80802.8 / 110810 | -7599.2 / -5191.9 / 1327 / 31235 / 41099.2 | -351208 / -302428 / -19599.7 / 178721 / 204084 |
| [cSetInfoNpc](cSetInfoNpc.md) | 1,494 | -225416 / -206389 / -195.7 / 58656.7 / 88711.4 | -4530.8 / -3124.4 / 1125.2 / 19701.9 / 25441.7 | -303240 / -228388 / -1434.7 / 56497.7 / 135842 |
| [cSetInfoOmWarp](cSetInfoOmWarp.md) | 1,281 | -280083 / -211756 / -1.2 / 82685.5 / 111619 | -7708.4 / -4394.2 / 994.4 / 24256 / 41602 | -365008 / -293054 / -20400 / 151279 / 195274 |
| [cSetInfoOmTreasureBox](cSetInfoOmTreasureBox.md) | 1,257 | -282372 / -218687 / 23.8 / 74222.8 / 112772 | -7565.4 / -4050.9 / 8.6 / 24104.7 / 41175.7 | -346385 / -299700 / -21848.3 / 101192 / 202802 |
| [cSetInfoOmDoor](cSetInfoOmDoor.md) | 391 | -113645 / -8292.2 / 8.7 / 13118.2 / 14975.3 | -5590 / -4490 / 0 / 9277.6 / 15613.9 | -142628 / -111338 / -15293.1 / 34128.8 / 37053.1 |
| [cSetInfoOmCtrl](cSetInfoOmCtrl.md) | 317 | -113622 / -83234.2 / 0 / 31492.8 / 37682.3 | -5750 / -5200 / -0 / 7526.6 / 9900.5 | -110793 / -90156.6 / -20733.6 / 40424.4 / 71743.9 |
| [cSetInfoOmText](cSetInfoOmText.md) | 133 | -94491 / -87398.6 / 110.9 / 32035.8 / 37883.6 | -7613.3 / -4850 / 6.4 / 12479.9 / 12490.9 | -143148 / -112773 / -12330.9 / 40769 / 64032.6 |
| [cSetInfoOmBadStatus](cSetInfoOmBadStatus.md) | 84 | -14890.7 / -14890.7 / 749.9 / 12953.8 / 12953.8 | -4100 / -4100 / 3.7 / 4538.4 / 4538.4 | -90357.8 / -90357.8 / -18853.9 / 8408.6 / 8408.6 |
| [cSetInfoOmLadder](cSetInfoOmLadder.md) | 82 | -116693 / -116693 / 2306.4 / 32002.7 / 32002.7 | -2373.5 / -2373.5 / -1.2 / 17625.6 / 17625.6 | -65724.3 / -65724.3 / -4838.2 / 27331.2 / 27331.2 |
| [cSetInfoOmOneWay](cSetInfoOmOneWay.md) | 60 | -7997.1 / -7997.1 / -1591.7 / 7966.8 / 7966.8 | -1496.5 / -1496.5 / 6584.8 / 12000 / 12000 | -71300 / -71300 / -39431.5 / 15554.9 / 15554.9 |
| [cSetInfoOmFall](cSetInfoOmFall.md) | 44 | -5195.8 / -5195.8 / -33.1 / 5524.3 / 5524.3 | -763.6 / -763.6 / 912.4 / 1633.2 / 1633.2 | -71677.3 / -71677.3 / -14650.7 / 450.3 / 450.3 |
| [cSetInfoOmNav](cSetInfoOmNav.md) | 34 | -238835 / -238835 / -241.5 / 2774.3 / 2774.3 | -3499.4 / -3499.4 / 0 / 1080.3 / 1080.3 | -71295.6 / -71295.6 / -25578.9 / -995.5 / -995.5 |
| [cSetInfoOmLever](cSetInfoOmLever.md) | 33 | -11880.8 / -11880.8 / -1075.8 / 13967.8 / 13967.8 | -4413.9 / -4413.9 / -0 / 2531.3 / 2531.3 | -80359.4 / -80359.4 / -10168.5 / 19983 / 19983 |
| [cSetInfoOmElfSW](cSetInfoOmElfSW.md) | 32 | -13105.6 / -13105.6 / 14.3 / 5933.9 / 5933.9 | -1475 / -1475 / 0 / 3000 / 3000 | -67417.1 / -67417.1 / -19970 / -4407.8 / -4407.8 |
| [cSetInfoOmBoard](cSetInfoOmBoard.md) | 31 | -10038.1 / -10038.1 / -287.1 / 4685.9 / 4685.9 | -1011 / -1011 / 100 / 12789.9 / 12789.9 | -18483 / -18483 / -1955.7 / 34017.6 / 34017.6 |
| [cSetInfoOmEx](cSetInfoOmEx.md) | 26 | -6191.4 / -6191.4 / 0 / 4009.1 / 4009.1 | -7858.7 / -7858.7 / -1999.1 / 800 / 800 | -114537 / -114537 / -40000 / 0 / 0 |
| [cSetInfoOmBreakTarget](cSetInfoOmBreakTarget.md) | 14 | -6933.1 / -6933.1 / 14.3 / 9143.8 / 9143.8 | 2280.4 / 2280.4 / 6592.6 / 11918.3 / 11918.3 | -71269.5 / -71269.5 / -38394.4 / -17892.9 / -17892.9 |
| [cSetInfoOmOldDoor](cSetInfoOmOldDoor.md) | 9 | -740.4 / -740.4 / 1 / 2874.9 / 2874.9 | -1578.3 / -1578.3 / -800 / 0 / 0 | -69150.4 / -69150.4 / -37936 / -11967.2 / -11967.2 |
| [cSetInfoOmBlock](cSetInfoOmBlock.md) | 8 | -63927.9 / -63927.9 / 8469.9 / 22663.8 / 22663.8 | -150 / -150 / 1115 / 1547.7 / 1547.7 | -57033.5 / -57033.5 / -27558.8 / -9490 / -9490 |
| [cSetInfoOmBowlOfLife](cSetInfoOmBowlOfLife.md) | 7 | 0 / 0 / 0 / 0 / 0 | -4652.6 / -4652.6 / -3050 / -2700 / -2700 | -77940 / -77940 / -53240 / -45640 / -45640 |
| [cSetInfoOmHeal](cSetInfoOmHeal.md) | 7 | -98660.5 / -98660.5 / 47 / 1285.4 / 1285.4 | -1500 / -1500 / -4.8 / 2619.5 / 2619.5 | -18685.2 / -18685.2 / -1762.7 / 184053 / 184053 |
| [cSetInfoOmWall](cSetInfoOmWall.md) | 7 | -2768.4 / -2768.4 / 627.9 / 15789.5 / 15789.5 | -898 / -898 / -898 / 1200 / 1200 | -48976.2 / -48976.2 / -13872.8 / -909.2 / -909.2 |

## In the file

The last part of every record, except for `cSetInfoGeneralPoint`, which reads it first and its own three fields after it.

## Related

- Base: [cSetInfo](cSetInfo.md)
- Derived: [cSetInfoCharacter](cSetInfoCharacter.md), [cSetInfoGeneralPoint](cSetInfoGeneralPoint.md), [cSetInfoOm](cSetInfoOm.md)
- The resource: [rLayout](../../resource-classes/stage-and-map/rLayout.md), and its [data model](../../resource-classes/stage-and-map/rLayout.md#data-model)
- How a stage uses it: [Stage layouts](../../../explanation/resources/stage-layouts.md)
- All layout classes: [Layout data classes](layout.md)

## Sample

One [rLayout](../../resource-classes/stage-and-map/rLayout.md) file as a JSON document of the client's text dump, a stage layout file whose records include `cSetInfoOm`, which derives from it; each record's `info` names its kind (`Om`): [`client/02030004-v2/stage/st0435/lot/st0435_00m00n/scr/st0435/etc/st0435_00m00n_p01.lot.json`](/client/02030004-v2/stage/st0435/lot/st0435_00m00n/scr/st0435/etc/st0435_00m00n_p01.lot.json).
