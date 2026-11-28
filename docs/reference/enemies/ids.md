# Enemy ids

Every entry of the [ELF](../glossary.md#elf)'s `nEnemy::EM_BASIC_INFO[386]`, the table indexed by `nEnemy::ENEMY_ID` ([Enemies](../../explanation/features/enemies.md#enemy-ids)). Per row: the index and its enumerator ([DWARF](../glossary.md#dwarf)'s, `nEnemyID.h`), the id the [packets](../glossary.md#packet) and presets use, the archive `EM%06X` of that id in the PC build 02030004 with its entry count, the class (`EM_CLASS_TYPE`, and *climbed* for `HANG_TYPE_CLIMBED`), the flags (`EM_FLAG`), whether `base/param/preset.lop` has a preset of the id, the `rEnemyGroup` group holding it, and the English name [ddon-extractor](../glossary.md#ddon-extractor) reads from the message files for the base information or the preset.

## Families

The ranges `nEnemy::ENEMY_ID` marks with `_START` and `_END` enumerators.

| Family | `ENEMY_ID` range | Ids | Leading byte of the id | Classes | With an archive |
| --- | --- | --- | --- | --- | --- |
| `EM_GOBLIN` | 0-55 | 56 | 01, 08 | 2LEG 55, 2LEGL 1 | 55 |
| `EM_WOLF` | 56-66 | 11 | 01 | 4LEG 11 | 11 |
| `EM_SKELTON` | 67-91 | 25 | 01, 07 | 2LEG 25 | 25 |
| `EM_SAURIAN` | 92-102 | 11 | 01 | 2LEG 10, 4LEG 1 | 11 |
| `EM_UNDEAD` | 103-121 | 19 | 01 | 2LEG 17, 2LEGL 2 | 19 |
| `EM_HARPY` | 122-131 | 10 | 01 | 2LEG_FLYS 10 | 10 |
| `EM_WORM` | 132-135 | 4 | 01 | WEAK_AGGRESSIVE 4 | 4 |
| `EM_SLIME` | 136-148 | 13 | 01 | WEAK_AGGRESSIVE 13 | 13 |
| `EM_HUMAN` | 149-205 | 57 | 01 | HUMAN 57 | 54 |
| `EM_KILLER` | 206-208 | 3 | 01 | WEAK 2, FLOAT 1 | 3 |
| `EM_MANDRAGORA` | 209-210 | 2 | 01 | PEACE 2 | 2 |
| `EM_CYCLOPS` | 211-236 | 26 | 01, 07, 08 | 2LEGL 26 | 26 |
| `EM_GOLEM` | 237-241 | 5 | 01 | 2LEGL 5 | 4 |
| `EM_CHIMERA` | 242-250 | 9 | 01, 07 | 4LEGL 9 | 9 |
| `EM_GRIFFIN` | 251-266 | 16 | 01, 07 | 4LEG_FLYL 16 | 16 |
| `EM_BILE_EYE` | 267-276 | 10 | 01 | FLOAT 7, 2LEG 3 | 6 |
| `EM_OGRE` | 277-286 | 10 | 01, 07 | 2LEGL 10 | 10 |
| `EM_WIGHT` | 287-291 | 5 | 01 | FLOAT 5 | 5 |
| `EM_DRAGON` | 292-313 | 22 | 01, 07, 08, 10 | 4LEG_FLYL 12, 4LEGL 10 | 20 |
| `EM_ORC` | 314-333 | 20 | 01, 07, 08 | 2LEGL 20 | 20 |
| `EM_DEMON` | 334-336 | 3 | 01 | 2LEG_FLYL 3 | 3 |
| `EM_RABBIT` | 337-356 | 20 | 01 | PEACE 13, WEAK_AGGRESSIVE 4, WEAK 3 | 18 |
| `EM_BOSS` | 357-381 | 25 | 02, 07, 08, 10 | 4LEG_FLYL 11, 2LEG_FLYL 8, 2LEGL 6 | 24 |
| `EM_OM` | 382-385 | 4 | 03 | OM 4 | 4 |

## Every id

| `ENEMY_ID` | Enumerator | Id | Archive | Class | Flags | Preset | Group | Name (EN) | Name (JP) |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | `EM_GOBLIN` | `0x010100` | `EM010100` (255) | `2LEG` | - | yes | 1 | Goblin | ゴブリン |
| 1 | `EM_GOBLIN_SHIELD_WEAPON` | `0x010101` | `EM010101` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 2 | `EM_GOBLIN_SHIELD_ARMOR` | `0x010102` | `EM010102` (254) | `2LEG` | - | yes | 3 | Shield Goblin | シールドゴブリン |
| 3 | `EM_GOBLIN_THROW` | `0x010103` | `EM010103` (278) | `2LEG` | - | yes | 4 | Sling Goblin | スリングゴブリン |
| 4 | `EM_GOBLIN_READER` | `0x010104` | `EM010104` (266) | `2LEG` | - | yes | 5 | Goblin Leader | ゴブリンリーダー |
| 5 | `EM_GOBLIN_TORCH` | `0x010105` | `EM010105` (282) | `2LEG` | - | yes | 4 | Sling Goblin | スリングゴブリン |
| 6 | `EM_HOB_GOBLIN` | `0x010110` | `EM010110` (253) | `2LEG` | - | yes | 6 | Hobgoblin | ホブゴブリン |
| 7 | `EM_HOB_GOBLIN_SHIELD_WEAPON` | `0x010111` | `EM010111` (254) | `2LEG` | - | yes | 7 | Hobgoblin Fighter | ホブゴブリンファイター |
| 8 | `EM_HOB_GOBLIN_THROW` | `0x010112` | `EM010112` (278) | `2LEG` | - | yes | 8 | Sling Hobgoblin | スリングホブゴブリン |
| 9 | `EM_HOB_GOBLIN_READER` | `0x010113` | `EM010113` (266) | `2LEG` | - | yes | 9 | Hobgoblin Leader | ホブゴブリンリーダー |
| 10 | `EM_HOB_GOBLIN_TORCH` | `0x010114` | `EM010114` (327) | `2LEG` | - | yes | 8 | Sling Hobgoblin | スリングホブゴブリン |
| 11 | `EM_FOREST_GOBLIN` | `0x011100` | `EM011100` (210) | `2LEG` | - | yes | 128 | Forest Goblin | フォレストゴブリン |
| 12 | `EM_FOREST_GOBLIN_SWORD` | `0x011101` | `EM011101` (211) | `2LEG` | - | yes | 129 | Forest Goblin Fighter | フォレストゴブリンファイター |
| 13 | `EM_FOREST_GOBLIN_THROW` | `0x011102` | `EM011102` (235) | `2LEG` | - | yes | 130 | Sling Forest Goblin | スリングフォレストゴブリン |
| 14 | `EM_REDCAP_GOBLIN` | `0x011110` | `EM011110` (212) | `2LEG` | - | yes | 131 | Redcap | レッドキャップ |
| 15 | `EM_REDCAP_GOBLIN_SHIELD_WEAPON` | `0x011111` | `EM011111` (213) | `2LEG` | - | yes | 132 | Redcap Fighter | レッドキャップファイター |
| 16 | `EM_REDCAP_GOBLIN_THROW` | `0x011112` | `EM011112` (236) | `2LEG` | - | yes | 133 | Sling Redcap | スリングレッドキャップ |
| 17 | `EM_ALCHEMY_GOBLIN` | `0x011120` | `EM011120` (267) | `2LEG` | - | yes | 134 | Alchemized Goblin | ゴブリンアルケミー |
| 18 | `EM_ALCHEMY_GOBLIN_SWORD` | `0x011121` | `EM011121` (267) | `2LEG` | - | yes | 116 | Alchemized Goblin Fighter | ゴブリンアルケミーファイター |
| 19 | `EM_ALCHEMY_GOBLIN_THROW` | `0x011122` | `EM011122` (296) | `2LEG` | - | yes | 169 | Alchemized Sling Goblin | スリングゴブリンアルケミー |
| 20 | `EM_ALCHEMY_DIRTY_GOBLIN` | `0x011123` | `EM011123` (276) | `2LEG` | - | yes | 168 | Damned Goblin | ダムドゴブリン |
| 21 | `EM_ALCHEMY_DIRTY_GOBLIN_THROW` | `0x011124` | `EM011124` (304) | `2LEG` | - | yes | 167 | Damned Sling Goblin | ダムドスリングゴブリン |
| 22 | `EM_ALCHEMY_DIRTY_GOBLIN_SWORD` | `0x011125` | `EM011125` (275) | `2LEG` | - | yes | 166 | Damned Goblin Fighter | ダムドゴブリンファイター |
| 23 | `EM_SHADOW_GOBLIN` | `0x011130` | `EM011130` (280) | `2LEG` | - | yes | 165 | Shadow Goblin | シャドーゴブリン |
| 24 | `EM_SHADOW_GOBLIN_SHIELD_WEAPON` | `0x011131` | `EM011131` (280) | `2LEG` | - | yes | 164 | Shadow Goblin Fighter | シャドーゴブリンファイター |
| 25 | `EM_SHADOW_GOBLIN_THROW` | `0x011132` | `EM011132` (309) | `2LEG` | - | yes | 163 | Shadow Sling Goblin | スリングシャドーゴブリン |
| 26 | `EM_KING_GOBLIN` | `0x011140` | `EM011140` (108) | `2LEG` | - | yes | 162 | Goblin King | ゴブリンキング |
| 27 | `EM_BOMBER_GOBLIN` | `0x011150` | `EM011150` (272) | `2LEG` | - | yes | 161 | Goblin Bomber | ゴブリンボマー |
| 28 | `EM_SHADOW_HOB_GOBLIN` | `0x011160` | `EM011160` (280) | `2LEG` | - | yes | 160 | Shadow Goblin Leader | シャドーゴブリンリーダー |
| 29 | `EM_GOBLIN_EXVAR_0` | `0x085010` | `EM085010` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 30 | `EM_GOBLIN_EXVAR_1` | `0x085011` | `EM085011` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 31 | `EM_GOBLIN_EXVAR_2` | `0x085012` | `EM085012` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 32 | `EM_GOBLIN_EXVAR_3` | `0x085013` | `EM085013` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 33 | `EM_GOBLIN_EXVAR_4` | `0x085014` | `EM085014` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 34 | `EM_GOBLIN_EXVAR_5` | `0x085015` | `EM085015` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 35 | `EM_GOBLIN_EXVAR_6` | `0x085016` | `EM085016` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 36 | `EM_GOBLIN_EXVAR_7` | `0x085017` | `EM085017` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 37 | `EM_GOBLIN_EXVAR_8` | `0x085018` | `EM085018` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 38 | `EM_GOBLIN_EXVAR_9` | `0x085019` | `EM085019` (254) | `2LEG` | - | yes | 2 | Goblin Fighter | ゴブリンファイター |
| 39 | `EM_CONTINENT_GOBLIN` | `0x010150` | `EM010150` (243) | `2LEG` | USE_KEYFRAME_BLEND | yes | 292 | Pixie | ピクシー |
| 40 | `EM_CONTINENT_GOBLIN_SWORD` | `0x010151` | `EM010151` (247) | `2LEG` | USE_KEYFRAME_BLEND | yes | 288 | Pixie Biff | ピクシービフ |
| 41 | `EM_CONTINENT_GOBLIN_SHIELD_ARMOR` | `0x010152` | `EM010152` (245) | `2LEG` | USE_KEYFRAME_BLEND | yes | 289 | Pixie Din | ピクシーディン |
| 42 | `EM_CONTINENT_GOBLIN_THROW` | `0x010153` | `EM010153` (262) | `2LEG` | USE_KEYFRAME_BLEND | yes | 290 | Pixie Pow | ピクシーポウ |
| 43 | `EM_CONTINENT_GOBLIN_SHAMAN` | `0x010155` | `EM010155` (279) | `2LEG` | USE_KEYFRAME_BLEND+EST_EX | yes | 181 | Pixie Jabber | ピクシージャバー |
| 44 | `EM_EROSION_HOB_GOBLIN` | `0x010160` | `EM010160` (269) | `2LEG` | EROSION_SMALL | yes | 182 | Infected Hobgoblin | 侵食ホブゴブリン |
| 45 | `EM_EROSION_HOB_GOBLIN_SWORD` | `0x010161` | `EM010161` (269) | `2LEG` | EROSION_SMALL | yes | 278 | Infected Hobgoblin Fighter | 侵食ホブゴブリンファイター |
| 46 | `EM_EROSION_HOB_GOBLIN_THROW` | `0x010162` | `EM010162` (294) | `2LEG` | EROSION_SMALL | yes | 279 | Infected Sling Hobgoblin | 侵食スリングホブゴブリン |
| 47 | `EM_CONTINENT_EROSION_GOBLIN` | `0x010170` | `EM010170` (277) | `2LEG` | EROSION_SUPER_SMALL+USE_KEYFRAME_BLEND | yes | 291 | Severely Infected Pixie | 狂侵ピクシー |
| 48 | `EM_CONTINENT_EROSION_GOBLIN_SWORD` | `0x010171` | `EM010171` (277) | `2LEG` | EROSION_SUPER_SMALL+USE_KEYFRAME_BLEND | yes | 291 | Severely Infected Pixie | 狂侵ピクシー |
| 49 | `EM_CONTINENT_EROSION_GOBLIN_THROW` | `0x010172` | `EM010172` (286) | `2LEG` | EROSION_SUPER_SMALL+USE_KEYFRAME_BLEND | yes | 291 | Severely Infected Pixie | 狂侵ピクシー |
| 50 | `EM_BIG_GOBLINE` | `0x010180` | none | `2LEG` | USE_KEYFRAME_BLEND | yes | - |  |  |
| 51 | `EM_CONTINENT_UPPER_GOBLINE_SWORD` | `0x010190` | `EM010190` (250) | `2LEG` | USE_KEYFRAME_BLEND | yes | 294 | High Pixie Biff | ハイピクシービフ |
| 52 | `EM_CONTINENT_UPPER_GOBLINE_SHIELD_WEAPON` | `0x010191` | `EM010191` (251) | `2LEG` | USE_KEYFRAME_BLEND | yes | 295 | High Pixie Zolda | ハイピクシーゾルダ |
| 53 | `EM_CONTINENT_UPPER_GOBLINE_THROW` | `0x010192` | `EM010192` (267) | `2LEG` | USE_KEYFRAME_BLEND | yes | 296 | High Pixie Pow | ハイピクシーポウ |
| 54 | `EM_CONTINENT_UPPER_GOBLINE_SHAMAN` | `0x010195` | `EM010195` (265) | `2LEG` | USE_KEYFRAME_BLEND+EST_EX | yes | 297 | Pixie King | ピクシーキング |
| 55 | `EM_KAKASHI_GOBLINE` | `0x085009` | `EM085009` (296) | `2LEGL` climbed | - | yes | 298 | Goblin Orc | オークに進化したゴブリン |
| 56 | `EM_WOLF` | `0x010200` | `EM010200` (155) | `4LEG` | - | yes | 32 | Wolf | オオカミ |
| 57 | `EM_DIREWOLF` | `0x010201` | `EM010201` (155) | `4LEG` | - | yes | 31 | Direwolf | ダイアウルフ |
| 58 | `EM_GARM_LOW` | `0x010205` | `EM010205` (195) | `4LEG` | - | yes | 30 | Grimwarg | グリムワーグ |
| 59 | `EM_SHADOW_WOLF` | `0x010206` | `EM010206` (174) | `4LEG` | - | yes | 29 | Shadow Wolf | シャドーウルフ |
| 60 | `EM_ALCHEMY_WOLF` | `0x010207` | `EM010207` (163) | `4LEG` | - | yes | 28 | Alchemized Wolf | ウルフアルケミー |
| 61 | `EM_ALCHEMY_DIRTY_WOLF` | `0x010208` | `EM010208` (169) | `4LEG` | - | yes | 180 | Damned Wolf | ダムドウルフ |
| 62 | `EM_WARG` | `0x010203` | `EM010203` (154) | `4LEG` | - | yes | 184 | Warg | ワーグ |
| 63 | `EM_EROSION_DIREWOLF` | `0x010209` | `EM010209` (177) | `4LEG` | EROSION_SMALL | yes | 185 | Infected Direwolf | 侵食ダイアウルフ |
| 64 | `EM_BIG_EAR_GRIMM_WARG` | `0x010210` | `EM010210` (223) | `4LEG` | - | yes | 186 | Green Guardian | グリーンガーディアン |
| 65 | `EM_THUNDER_GRIMM_WARG` | `0x010211` | `EM010211` (224) | `4LEG` | - | yes | 187 | Bolt Grimwarg | ボルトグリムワーグ |
| 66 | `EM_EROSION_WARG` | `0x010220` | `EM010220` (181) | `4LEG` | EROSION_SUPER_SMALL | yes | 188 | Severely Infected Warg | 狂侵ワーグ |
| 67 | `EM_SKELTON` | `0x010300` | `EM010300` (180) | `2LEG` | - | yes | 40 | Skeleton | スケルトン |
| 68 | `EM_SKELTON_KNIGHT_FIGHTER` | `0x010301` | `EM010301` (186) | `2LEG` | - | yes | 39 | Skeleton Knight | スケルトンナイト |
| 69 | `EM_SKELTON_KNIGHT_WARRIOR` | `0x010302` | `EM010302` (188) | `2LEG` | - | yes | 38 | Skeleton Warrior | スケルトンウォリアー |
| 70 | `EM_LIVING_ARMOR` | `0x010306` | `EM010306` (278) | `2LEG` climbed | - | yes | 154 | Living Armor | リビングアーマー |
| 71 | `EM_SKELTON_MAGE` | `0x010308` | `EM010308` (226) | `2LEG` | - | yes | 37 | Skeleton Mage | スケルトンメイジ |
| 72 | `EM_SKELTON_SORCERER` | `0x010309` | `EM010309` (219) | `2LEG` | - | yes | 36 | Skeleton Sorcerer | スケルトンソーサラー |
| 73 | `EM_DEATH_KNIGHT` | `0x010310` | `EM010310` (245) | `2LEG` climbed | - | yes | 35 | Death Knight | デスナイト |
| 74 | `EM_GHOST_MALE` | `0x010311` | `EM010311` (239) | `2LEG` climbed | - | yes | 34 | Ghost Mail | ゴーストメイル |
| 75 | `EM_ALCHEMY_SKELTON_KNIGHT_BRUTE` | `0x010312` | `EM010312` (234) | `2LEG` climbed | - | yes | 33 | Alchemized Skeleton | スケルトンアルケミー |
| 76 | `EM_SCULL_LORD` | `0x010313` | `EM010313` (279) | `2LEG` | - | yes | 115 | Skull Lord | スカルロード |
| 77 | `EM_SKELTON_MAGE_EXVAR_0` | `0x075120` | `EM075120` (232) | `2LEG` | - | yes | 37 | Skeleton Mage | スケルトンメイジ |
| 78 | `EM_SKELTON_MAGE_EXVAR_1` | `0x075121` | `EM075121` (221) | `2LEG` | - | yes | 37 | Skeleton Mage | スケルトンメイジ |
| 79 | `EM_SKELTON_SORCERER_EXVAR_0` | `0x075130` | `EM075130` (235) | `2LEG` | - | yes | 36 | Skeleton Sorcerer | スケルトンソーサラー |
| 80 | `EM_SKELTON_SORCERER_EXVAR_1` | `0x075131` | `EM075131` (234) | `2LEG` | - | yes | 36 | Skeleton Sorcerer | スケルトンソーサラー |
| 81 | `EM_SKELETON_PLUTO` | `0x010307` | `EM010307` (181) | `2LEG` climbed | - | yes | 189 | Skeleton Brute | スケルトンブルート |
| 82 | `EM_SKELETON_WEP_FIRE` | `0x010314` | `EM010314` (172) | `2LEG` | - | yes | 190 | Flame Skeleton | スケルトン・フレイム |
| 83 | `EM_SKELETON_WEP_ICE` | `0x010315` | `EM010315` (172) | `2LEG` | - | yes | 191 | Frost Skeleton | スケルトン・フロスト |
| 84 | `EM_SKELETON_WEP_THUNDER` | `0x010316` | `EM010316` (171) | `2LEG` | - | yes | 192 | Bolt Skeleton | スケルトン・ボルト |
| 85 | `EM_SKELETON_WEP_HOLY` | `0x010317` | `EM010317` (172) | `2LEG` | - | yes | 193 | Lux Skeleton | スケルトン・ルクス |
| 86 | `EM_SKELETON_WEP_DARK` | `0x010318` | `EM010318` (172) | `2LEG` | - | yes | 194 | Dark Skeleton | スケルトン・ダーク |
| 87 | `EM_SKELETON_PLUTO_FIRE` | `0x010320` | `EM010320` (190) | `2LEG` climbed | - | yes | 195 | Flame Skeleton Brute | スケルトンブルート・フレイム |
| 88 | `EM_SKELETON_PLUTO_ICE` | `0x010321` | `EM010321` (188) | `2LEG` climbed | - | yes | 196 | Frost Skeleton Brute | スケルトンブルート・フロスト |
| 89 | `EM_SKELETON_PLUTO_THUNDER` | `0x010322` | `EM010322` (188) | `2LEG` climbed | - | yes | 197 | Bolt Skeleton Brute | スケルトンブルート・ボルト |
| 90 | `EM_SKELETON_PLUTO_HOLY` | `0x010323` | `EM010323` (188) | `2LEG` climbed | - | yes | 198 | Lux Skeleton Brute | スケルトンブルート・ルクス |
| 91 | `EM_SKELETON_PLUTO_DARK` | `0x010324` | `EM010324` (188) | `2LEG` climbed | - | yes | 199 | Dark Skeleton Brute | スケルトンブルート・ダーク |
| 92 | `EM_SAURIAN` | `0x010400` | `EM010400` (243) | `2LEG` | - | yes | 46 | Saurian | リザードマン |
| 93 | `EM_SAURIAN_BIG` | `0x010401` | `EM010401` (242) | `2LEG` climbed | - | yes | 45 | Giant Saurian | ラージリザード |
| 94 | `EM_SULFUR_SAURIAN` | `0x010410` | `EM010410` (233) | `2LEG` | - | yes | 44 | Sulfur Saurian | サルファーリザード |
| 95 | `EM_SULFUR_SAURIAN_BIG` | `0x010411` | `EM010411` (234) | `2LEG` climbed | - | yes | 43 | Giant Sulfur Saurian | ラージサルファー |
| 96 | `EM_ROCK_SAURIAN` | `0x010450` | `EM010450` (222) | `2LEG` | - | yes | 42 | Rock Saurian | ロックリザード |
| 97 | `EM_ROCK_SAURIAN_CRYSTAL` | `0x010451` | `EM010451` (222) | `2LEG` | - | yes | 171 | Rock Saurian Spinel | ロックリザードスピネル |
| 98 | `EM_BLUE_PYRE_SAURIAN` | `0x010460` | `EM010460` (229) | `2LEG` | - | yes | 41 | Blue Newt | ブルーニュート |
| 99 | `EM_SAURIAN_SAGE` | `0x010430` | `EM010430` (268) | `2LEG` | - | yes | 277 | Saurian Sage | リザードマンセージ |
| 100 | `EM_BLUE_PYRE_SAURIAN_BIG` | `0x010461` | `EM010461` (220) | `2LEG` climbed | - | yes | 200 | Large Newt | ラージニュート |
| 101 | `EM_ALLIGATOR_SAURIAN` | `0x011500` | `EM011500` (172) | `4LEG` | - | yes | 201 | Foot-Biter | フットバイター |
| 102 | `EM_SAGE_SAURIAN_BIG` | `0x010431` | `EM010431` (271) | `2LEG` climbed | - | yes | 308 | Giant Saurian Sage | ラージリザードセージ |
| 103 | `EM_UNDEAD_MALE` | `0x010500` | `EM010500` (201) | `2LEG` | - | yes | 54 | Undead | アンデッド |
| 104 | `EM_UNDEAD_FEMALE` | `0x010501` | `EM010501` (195) | `2LEG` | - | yes | 54 | Undead | アンデッド |
| 105 | `EM_STOUT_UNDEAD` | `0x010502` | `EM010502` (186) | `2LEG` | - | yes | 53 | Stout Undead | ファットアンデッド |
| 106 | `EM_UNDEAD_WARRIOR_FIGHTER` | `0x010503` | `EM010503` (202) | `2LEG` | - | yes | 52 | Sword Undead | ソードアンデッド |
| 107 | `EM_UNDEAD_WARRIOR_WARRIOR` | `0x010504` | `EM010504` (225) | `2LEG` | - | yes | 51 | Warrior Undead | ウォリアーアンデッド |
| 108 | `EM_MAD_MAN` | `0x010509` | `EM010509` (246) | `2LEG` | - | yes | 50 | Mudman | マッドマン |
| 109 | `EM_TAR_MAN` | `0x010510` | `EM010510` (257) | `2LEG` | - | yes | 49 | Sludgeman | スラッジマン |
| 110 | `EM_HIGH_UNDEAD_WARRIOR_FIGHTER` | `0x010511` | `EM010511` (247) | `2LEG` | - | yes | 48 | Frost Corpse Punisher | コープスパニッシャー・フロスト |
| 111 | `EM_HIGH_UNDEAD_WARRIOR_WARRIOR` | `0x010512` | `EM010512` (246) | `2LEG` | - | yes | 47 | Frost Corpse Torturer | コープストーチャー・フロスト |
| 112 | `EM_UNDEAD_ELIMINATOR` | `0x010508` | `EM010508` (186) | `2LEGL` climbed | - | yes | 202 | Eliminator | エリミネーター |
| 113 | `EM_HIGH_UNDEAD_FIGHTER_FIRE` | `0x010513` | `EM010513` (194) | `2LEG` | - | yes | 203 | Flame Corpse Punisher | コープスパニッシャー・フレイム |
| 114 | `EM_HIGH_UNDEAD_FIGHTER_THUNDER` | `0x010514` | `EM010514` (194) | `2LEG` | - | yes | 204 | Bolt Corpse Punisher | コープスパニッシャー・ボルト |
| 115 | `EM_HIGH_UNDEAD_FIGHTER_HOLY` | `0x010515` | `EM010515` (194) | `2LEG` | - | yes | 205 | Lux Corpse Punisher | コープスパニッシャー・ルクス |
| 116 | `EM_HIGH_UNDEAD_FIGHTER_DARK` | `0x010516` | `EM010516` (194) | `2LEG` | - | yes | 206 | Dark Corpse Punisher | コープスパニッシャー・ダーク |
| 117 | `EM_HIGH_UNDEAD_WARRIOR_FIRE` | `0x010517` | `EM010517` (231) | `2LEG` | - | yes | 207 | Flame Corpse Torturer | コープストーチャー・フレイム |
| 118 | `EM_HIGH_UNDEAD_WARRIOR_THUNDER` | `0x010518` | `EM010518` (228) | `2LEG` | - | yes | 208 | Bolt Corpse Torturer | コープストーチャー・ボルト |
| 119 | `EM_HIGH_UNDEAD_WARRIOR_HOLY` | `0x010519` | `EM010519` (228) | `2LEG` | - | yes | 209 | Lux Corpse Torturer | コープストーチャー・ルクス |
| 120 | `EM_HIGH_UNDEAD_WARRIOR_DARK` | `0x010520` | `EM010520` (228) | `2LEG` | - | yes | 210 | Dark Corpse Torturer | コープストーチャー・ダーク |
| 121 | `EM_UNDEAD_ELIMINATOR_GOLD` | `0x010530` | `EM010530` (187) | `2LEGL` climbed | - | yes | 312 | Eliminator Slay | エリミネーター・スレイ |
| 122 | `EM_HARPY` | `0x010600` | `EM010600` (219) | `2LEG_FLYS` | USE_FLIGHT | yes | 58 | Harpy | ハーピー |
| 123 | `EM_SNOW_HARPY` | `0x010601` | `EM010601` (230) | `2LEG_FLYS` | USE_FLIGHT | yes | 57 | Snow Harpy | スノーハーピー |
| 124 | `EM_ALCHEMY_HARPY` | `0x010606` | `EM010606` (238) | `2LEG_FLYS` | USE_FLIGHT | yes | 56 | Alchemized Harpy | ハーピーアルケミー |
| 125 | `EM_SHADOW_SIREN` | `0x010607` | `EM010607` (240) | `2LEG_FLYS` | USE_FLIGHT | yes | 55 | Shadow Harpy | シャドーハーピー |
| 126 | `EM_GARGOYLE` | `0x010603` | `EM010603` (199) | `2LEG_FLYS` | USE_FLIGHT | yes | 211 | Gargoyle | ガーゴイル |
| 127 | `EM_SIREN` | `0x010605` | `EM010605` (214) | `2LEG_FLYS` | USE_FLIGHT | yes | 212 | Siren | セイレーン |
| 128 | `EM_BIRD_HEAD_HARPY` | `0x010610` | `EM010610` (178) | `2LEG_FLYS` | USE_FLIGHT | yes | 214 | Strix | ストリクス |
| 129 | `EM_BIRD_HEAD_HARPY_2` | `0x010611` | `EM010611` (177) | `2LEG_FLYS` | USE_FLIGHT | yes | 213 | Stymphalídes | スチュパリデス |
| 130 | `EM_EROSION_SNOW_HARPY` | `0x010612` | `EM010612` (246) | `2LEG_FLYS` | EROSION_SMALL+USE_FLIGHT | yes | 215 | Infected Snow Harpy | 侵食スノーハーピー |
| 131 | `EM_EROSION_BIRD_HEAD_HARPY` | `0x010614` | `EM010614` (210) | `2LEG_FLYS` | EROSION_SUPER_SMALL+USE_FLIGHT | yes | 216 | Severely Infected Stymphalídes | 狂侵スチュパリデス |
| 132 | `EM_WORM` | `0x010800` | `EM010800` (116) | `WEAK_AGGRESSIVE` | - | yes | 69 | Worm | ワーム |
| 133 | `EM_HILL` | `0x010810` | `EM010810` (117) | `WEAK_AGGRESSIVE` | - | yes | 68 | Leech | リーチ |
| 134 | `EM_DANGOMUSHI` | `0x010820` | `EM010820` (69) | `WEAK_AGGRESSIVE` | - | yes | 217 | ヨロイムシ | ヨロイムシ |
| 135 | `EM_DANGOMUSHI_2` | `0x010821` | `EM010821` (71) | `WEAK_AGGRESSIVE` | - | yes | 217 | ヨロイムシ | ヨロイムシ |
| 136 | `EM_SLIME` | `0x010900` | `EM010900` (125) | `WEAK_AGGRESSIVE` | - | yes | 16 | Slime | スライム |
| 137 | `EM_SLIME_LARGE` | `0x010901` | `EM010901` (125) | `WEAK_AGGRESSIVE` | - | yes | 17 | Deep Slime | ディープスライム |
| 138 | `EM_SLIME2` | `0x010902` | `EM010902` (127) | `WEAK_AGGRESSIVE` | - | yes | 20 | Ooze | ウーズ |
| 139 | `EM_SLIME2_LARGE` | `0x010903` | `EM010903` (127) | `WEAK_AGGRESSIVE` | - | yes | 19 | Glutton Ooze | グラトンウーズ |
| 140 | `EM_BLOB_SLIME` | `0x010910` | `EM010910` (149) | `WEAK_AGGRESSIVE` | - | yes | 18 | Blob | ブロブ |
| 141 | `EM_STATUS_AILMENT_SLIME` | `0x010904` | `EM010904` (134) | `WEAK_AGGRESSIVE` | - | yes | 219 | Aqua Jelly | アクアジェリー |
| 142 | `EM_SLIME_FIRE` | `0x010905` | `EM010905` (137) | `WEAK_AGGRESSIVE` | - | yes | 220 | Pyro Slime | パイロスライム |
| 143 | `EM_SLIME_ICE` | `0x010906` | `EM010906` (135) | `WEAK_AGGRESSIVE` | - | yes | 221 | Freezing Slime | フリージングスライム |
| 144 | `EM_SLIME_THUNDER` | `0x010907` | `EM010907` (135) | `WEAK_AGGRESSIVE` | - | yes | 222 | Electric Slime | エレキスライム |
| 145 | `EM_SLIME_HOLY` | `0x010908` | `EM010908` (135) | `WEAK_AGGRESSIVE` | - | yes | 223 | Photon Slime | フォトンスライム |
| 146 | `EM_SLIME_DARK` | `0x010909` | `EM010909` (135) | `WEAK_AGGRESSIVE` | - | yes | 224 | Dim Slime | ディムスライム |
| 147 | `EM_STATUS_AILMENT_SLIME_BLOB` | `0x010911` | `EM010911` (141) | `WEAK_AGGRESSIVE` | - | yes | 299 | Acid Blob | アシッドブロブ |
| 148 | `EM_OIL_BLOB` | `0x010920` | `EM010920` (134) | `WEAK_AGGRESSIVE` | - | yes | 300 | Oil Jelly | オイルジェリー |
| 149 | `EM_HUMAN_THIEF_FIGHTER` | `0x011000` | `EM011000` (128) | `HUMAN` | - | yes | 67 | Rogue Fighter | ローグファイター |
| 150 | `EM_HUMAN_THIEF_SEEKER` | `0x011001` | `EM011001` (128) | `HUMAN` | - | yes | 136 | Rogue Seeker | ローグシーカー |
| 151 | `EM_HUMAN_THIEF_HUNTER` | `0x011002` | `EM011002` (128) | `HUMAN` | - | yes | 137 | Rogue Hunter | ローグハンター |
| 152 | `EM_HUMAN_THIEF_PRIEST` | `0x011003` | `EM011003` (129) | `HUMAN` | - | yes | 138 | Rogue Healer | ローグヒーラー |
| 153 | `EM_HUMAN_THIEF_SHIELD_SAGE` | `0x011004` | `EM011004` (130) | `HUMAN` | - | yes | 139 | Rogue Defender | ローグガーダー |
| 154 | `EM_HUMAN_THIEF_SORCERER` | `0x011005` | `EM011005` (129) | `HUMAN` | - | yes | 140 | Rogue Mage | ローグメイジ |
| 155 | `EM_HUMAN_THIEF_WARRIOR` | `0x011006` | `EM011006` (128) | `HUMAN` | - | yes | 141 | Rogue Warrior | ローグウォリアー |
| 156 | `EM_HUMAN_VENTURER_FIGHTER` | `0x011010` | `EM011010` (128) | `HUMAN` | - | yes | 66 | Banded Fighter | バンデッドファイター |
| 157 | `EM_HUMAN_VENTURER_SEEKER` | `0x011011` | `EM011011` (128) | `HUMAN` | - | yes | 142 | Banded Seeker | バンデッドシーカー |
| 158 | `EM_HUMAN_VENTURER_HUNTER` | `0x011012` | `EM011012` (128) | `HUMAN` | - | yes | 143 | Banded Hunter | バンデッドハンター |
| 159 | `EM_HUMAN_VENTURER_PRIEST` | `0x011013` | `EM011013` (129) | `HUMAN` | - | yes | 144 | Banded Healer | バンデッドヒーラー |
| 160 | `EM_HUMAN_VENTURER_SHIELD_SAGE` | `0x011014` | `EM011014` (130) | `HUMAN` | - | yes | 145 | Banded Defender | バンデッドガーダー |
| 161 | `EM_HUMAN_VENTURER_SORCERER` | `0x011015` | `EM011015` (129) | `HUMAN` | - | yes | 146 | Banded Mage | バンデッドメイジ |
| 162 | `EM_HUMAN_VENTURER_WARRIOR` | `0x011016` | `EM011016` (128) | `HUMAN` | - | yes | 147 | Banded Warrior | バンデッドウォリアー |
| 163 | `EM_HUMAN_ANCIENT_FIGHTER` | `0x011020` | `EM011020` (68) | `HUMAN` | - | yes | 175 | Mergan Fighter | メルガンファイター |
| 164 | `EM_HUMAN_ANCIENT_SEEKER` | `0x011021` | `EM011021` (68) | `HUMAN` | - | yes | 65 | Mergan Seeker | メルガンシーカー |
| 165 | `EM_HUMAN_ANCIENT_HUNTER` | `0x011022` | `EM011022` (68) | `HUMAN` | - | yes | 148 | Mergan Hunter | メルガンハンター |
| 166 | `EM_HUMAN_ANCIENT_PRIEST` | `0x011023` | `EM011023` (69) | `HUMAN` | - | yes | 149 | Mergan Healer | メルガンヒーラー |
| 167 | `EM_HUMAN_ANCIENT_SHIELD_SAGE` | `0x011024` | `EM011024` (70) | `HUMAN` | - | yes | 150 | Mergan Defender | メルガンガーダー |
| 168 | `EM_HUMAN_ANCIENT_SORCERER` | `0x011025` | `EM011025` (69) | `HUMAN` | - | yes | 151 | Mergan Mage | メルガンメイジ |
| 169 | `EM_HUMAN_ANCIENT_WARRIOR` | `0x011026` | `EM011026` (68) | `HUMAN` | - | yes | 152 | Mergan Warrior | メルガンウォリアー |
| 170 | `EM_HUMAN_ANCIENT_ELEMENT_ARCHER` | `0x011027` | `EM011027` (68) | `HUMAN` | - | yes | 153 | Mergan Element Archer | メルガンエレメンター |
| 171 | `EM_HUMAN_ANCIENT_ALCHEMIST` | `0x011028` | none | `HUMAN` | - | yes | - |  |  |
| 172 | `EM_HUMAN_THOUGHT_ENTITY_FIGHTER` | `0x011030` | `EM011030` (105) | `HUMAN` | - | yes | 64 | Mist Fighter | ミストファイター |
| 173 | `EM_HUMAN_THOUGHT_ENTITY_ARCHER` | `0x011031` | `EM011031` (105) | `HUMAN` | - | yes | 63 | Mist Hunter | ミストハンター |
| 174 | `EM_HUMAN_THOUGHT_ENTITY_PRIEST` | `0x011032` | `EM011032` (106) | `HUMAN` | - | yes | 62 | Mist Priest | ミストプリースト |
| 175 | `EM_HUMAN_THOUGHT_ENTITY_WIZARD` | `0x011033` | `EM011033` (106) | `HUMAN` | - | yes | 61 | Mist Sorcerer | ミストソーサラー |
| 176 | `EM_HUMAN_THOUGHT_ENTITY_WARRIOR` | `0x011034` | `EM011034` (105) | `HUMAN` | - | yes | 60 | Mist Warrior | ミストウォリアー |
| 177 | `EM_HUMAN_THOUGHT_ENTITY_ALCHEMIST` | `0x011035` | none | `HUMAN` | - | yes | - |  |  |
| 178 | `EM_HUMAN_IRIS` | `0x011040` | `EM011040` (73) | `HUMAN` | - | yes | 117 | Iris | イリス |
| 179 | `EM_HUMAN_DIAMANTICE` | `0x011041` | `EM011041` (107) | `HUMAN` | - | yes | 105 | Diamantes | ディアマンテス |
| 180 | `EM_HUMAN_REO` | `0x011042` | `EM011042` (33) | `HUMAN` | - | yes | 118 | Leo | レオ |
| 181 | `EM_HUMAN_IRIS_HOOD` | `0x011043` | `EM011043` (73) | `HUMAN` | - | yes | 179 | ??? |  |
| 182 | `EM_HUMAN_DIRTY_FIGHTER` | `0x011050` | `EM011050` (115) | `HUMAN` | - | yes | 119 | Pawn Fighter | ポーンファイター |
| 183 | `EM_HUMAN_DIRTY_SEEKER` | `0x011051` | `EM011051` (115) | `HUMAN` | - | yes | 120 | Pawn Seeker | ポーンシーカー |
| 184 | `EM_HUMAN_DIRTY_HUNTER` | `0x011052` | `EM011052` (115) | `HUMAN` | - | yes | 121 | Pawn Hunter | ポーンハンター |
| 185 | `EM_HUMAN_DIRTY_PRIEST` | `0x011053` | `EM011053` (116) | `HUMAN` | - | yes | 122 | Pawn Healer | ポーンヒーラー |
| 186 | `EM_HUMAN_DIRTY_SHIELD_SAGE` | `0x011054` | `EM011054` (117) | `HUMAN` | - | yes | 123 | Pawn Defender | ポーンガーダー |
| 187 | `EM_HUMAN_DIRTY_SORCERER` | `0x011055` | `EM011055` (116) | `HUMAN` | - | yes | 124 | Pawn Mage | ポーンメイジ |
| 188 | `EM_HUMAN_DIRTY_WARRIOR` | `0x011056` | `EM011056` (115) | `HUMAN` | - | yes | 125 | Pawn Warrior | ポーンウォリアー |
| 189 | `EM_HUMAN_DIRTY_ELEMENT_ARCHER` | `0x011057` | `EM011057` (115) | `HUMAN` | - | yes | 126 | Pawn Element Archer | ポーンエレメンター |
| 190 | `EM_HUMAN_DIRTY_ALCHEMIST` | `0x011058` | none | `HUMAN` | - | yes | - |  |  |
| 191 | `EM_HUMAN_EROSION_FAIRY_FIGHTER` | `0x011060` | `EM011060` (103) | `HUMAN` | - | yes | 225 | Finde Fighter | フィンドファイター |
| 192 | `EM_HUMAN_EROSION_FAIRY_SEEKER` | `0x011061` | `EM011061` (94) | `HUMAN` | - | yes | 226 | Finde Seeker | フィンドシーカー |
| 193 | `EM_HUMAN_EROSION_FAIRY_HUNTER` | `0x011062` | `EM011062` (94) | `HUMAN` | - | yes | 227 | Finde Hunter | フィンドハンター |
| 194 | `EM_HUMAN_EROSION_FAIRY_PRIEST` | `0x011063` | `EM011063` (95) | `HUMAN` | - | yes | 228 | Finde Priest | フィンドプリースト |
| 195 | `EM_HUMAN_EROSION_FAIRY_SHIELD_SAGE` | `0x011064` | `EM011064` (96) | `HUMAN` | - | yes | 229 | Finde Defender | フィンドガーダー |
| 196 | `EM_HUMAN_EROSION_FAIRY_SORCERER` | `0x011065` | `EM011065` (95) | `HUMAN` | - | yes | 231 | Finde Sorcerer | フィンドソーサラー |
| 197 | `EM_HUMAN_EROSION_FAIRY_WARRIOR` | `0x011066` | `EM011066` (94) | `HUMAN` | - | yes | 230 | Finde Warrior | フィンドウォリアー |
| 198 | `EM_HUMAN_EROSION_FAIRY_ELEMENT_ARCHER` | `0x011067` | `EM011067` (94) | `HUMAN` | - | yes | 232 | Finde Element Archer | フィンドエレメンター |
| 199 | `EM_HUMAN_THIEF_FIGHTER_WOMAN` | `0x011070` | `EM011070` (94) | `HUMAN` | - | yes | 301 | Scarlet Fighter | スカーレットファイター |
| 200 | `EM_HUMAN_THIEF_SEEKER_WOMAN` | `0x011071` | `EM011071` (95) | `HUMAN` | - | yes | 302 | Scarlet Seeker | スカーレットシーカー |
| 201 | `EM_HUMAN_THIEF_HUNTER_WOMAN` | `0x011072` | `EM011072` (95) | `HUMAN` | - | yes | 303 | Scarlet Hunter | スカーレットハンター |
| 202 | `EM_HUMAN_THIEF_PRIEST_WOMAN` | `0x011073` | `EM011073` (96) | `HUMAN` | - | yes | 304 | Scarlet Healer | スカーレットヒーラー |
| 203 | `EM_HUMAN_THIEF_SHIELD_SAGE_WOMAN` | `0x011074` | `EM011074` (95) | `HUMAN` | - | yes | 305 | Scarlet Defender | スカーレットガーダー |
| 204 | `EM_HUMAN_THIEF_SORCERER_WOMAN` | `0x011075` | `EM011075` (96) | `HUMAN` | - | yes | 306 | Scarlet Mage | スカーレットメイジ |
| 205 | `EM_HUMAN_THIEF_WARRIOR_WOMAN` | `0x011076` | `EM011076` (95) | `HUMAN` | - | yes | 307 | Scarlet Warrior | スカーレットウォリアー |
| 206 | `EM_KILLER_BEE` | `0x011200` | `EM011200` (128) | `FLOAT` | USE_FLIGHT | yes | 159 | Killer Bee | キラービー |
| 207 | `EM_MOTH` | `0x011210` | `EM011210` (70) | `WEAK` | EST_EX+USE_FLIGHT | yes | 235 | Moth | モス |
| 208 | `EM_MOTH2` | `0x011211` | `EM011211` (74) | `WEAK` | EST_EX+USE_FLIGHT | yes | 235 | Moth | モス |
| 209 | `EM_MANDRAGORA_LEAF` | `0x011300` | `EM011300` (173) | `PEACE` | - | yes | 237 | Mandragora | マンドラゴラ |
| 210 | `EM_MANDRAGORA_FLOWER` | `0x011301` | `EM011301` (173) | `PEACE` | - | yes | 237 | Mandragora | マンドラゴラ |
| 211 | `EM_CYCLOPS` | `0x015000` | `EM015000` (271) | `2LEGL` climbed | - | yes | 70 | Cyclops | サイクロプス |
| 212 | `EM_CYCLOPS_WEAPON` | `0x015001` | `EM015001` (280) | `2LEGL` climbed | - | yes | 70 | Cyclops | サイクロプス |
| 213 | `EM_CYCLOPS_ARMOR` | `0x015002` | `EM015002` (278) | `2LEGL` climbed | - | yes | 76 | Armored Cyclops | アーマーサイクロプス |
| 214 | `EM_CYCLOPS_ARMOR_WEAPON` | `0x015003` | `EM015003` (287) | `2LEGL` climbed | - | yes | 76 | Armored Cyclops | アーマーサイクロプス |
| 215 | `EM_UNICORNOUS_CYCLOPS` | `0x015020` | `EM015020` (272) | `2LEGL` climbed | - | yes | 75 | Colossus | コロッサス |
| 216 | `EM_ENT` | `0x015030` | `EM015030` (317) | `2LEGL` climbed | - | yes | 74 | Grand Ent | グランエント |
| 217 | `EM_ENT_MINI` | `0x015031` | `EM015031` (254) | `2LEGL` climbed | - | yes | 73 | Ent | エント |
| 218 | `EM_TROLL` | `0x015040` | `EM015040` (289) | `2LEGL` climbed | - | yes | 72 | Troll | トロール |
| 219 | `EM_TROLL_COLORS` | `0x015041` | `EM015041` (301) | `2LEGL` climbed | - | yes | 71 | Mole Troll | モルトロール |
| 220 | `EM_CYCLOPS_EXVAR_0` | `0x085110` | `EM085110` (270) | `2LEGL` climbed | - | yes | 70 | Cyclops | サイクロプス |
| 221 | `EM_CYCLOPS_EXVAR_1` | `0x085111` | `EM085111` (270) | `2LEGL` climbed | - | yes | 70 | Cyclops | サイクロプス |
| 222 | `EM_CYCLOPS_EXVAR_2` | `0x085112` | `EM085112` (270) | `2LEGL` climbed | - | yes | 70 | Cyclops | サイクロプス |
| 223 | `EM_CYCLOPS_EXVAR_3` | `0x085113` | `EM085113` (270) | `2LEGL` climbed | - | yes | 70 | Cyclops | サイクロプス |
| 224 | `EM_CYCLOPS_EXVAR_4` | `0x085114` | `EM085114` (270) | `2LEGL` climbed | - | yes | 70 | Cyclops | サイクロプス |
| 225 | `EM_UNICORNOUS_EXVAR_0` | `0x070041` | `EM070041` (272) | `2LEGL` climbed | - | yes | 75 | Colossus | コロッサス |
| 226 | `EM_UNICORNOUS_EXVAR_1` | `0x070042` | `EM070042` (272) | `2LEGL` climbed | - | yes | 75 | Colossus | コロッサス |
| 227 | `EM_ENT_EXVAR_0` | `0x070510` | `EM070510` (317) | `2LEGL` climbed | - | yes | 74 | Grand Ent | グランエント |
| 228 | `EM_ENT_EXVAR_1` | `0x080200` | `EM080200` (317) | `2LEGL` climbed | - | yes | 74 | Grand Ent | グランエント |
| 229 | `EM_TROLL_EXVAR_0` | `0x070410` | `EM070410` (301) | `2LEGL` climbed | - | yes | 71 | Mole Troll | モルトロール |
| 230 | `EM_GORE_CYCLOPS` | `0x015010` | `EM015010` (267) | `2LEGL` climbed | - | yes | 239 | Gorecyclops | ゴアサイクロプス |
| 231 | `EM_EROSION_GORE_CYCLOPS` | `0x015012` | `EM015012` (318) | `2LEGL` climbed | EROSION | yes | 240 | Infected Gorecyclops | 侵食ゴアサイクロプス |
| 232 | `EM_SUPER_EROSION_GORE_CYCLOPS` | `0x015017` | `EM015017` (378) | `2LEGL` climbed | EROSION_SUPER | yes | 241 | Severely Infected Gorecyclops | 狂侵ゴアサイクロプス |
| 233 | `EM_ASYLUM_ENT` | `0x015032` | `EM015032` (274) | `2LEGL` climbed | - | yes | 280 | Phindymian Ent | フィンダーエント |
| 234 | `EM_GORE_CYCLOPS_EXVAR_0` | `0x070050` | `EM070050` (267) | `2LEGL` climbed | - | yes | 239 | Gorecyclops | ゴアサイクロプス |
| 235 | `EM_GORE_CYCLOPS_EXVAR_1` | `0x070051` | `EM070051` (267) | `2LEGL` climbed | - | yes | 239 | Gorecyclops | ゴアサイクロプス |
| 236 | `EM_ASYLUM_ENT_EXVAR_0` | `0x070520` | `EM070520` (274) | `2LEGL` climbed | - | yes | 280 | Phindymian Ent | フィンダーエント |
| 237 | `EM_GOLEM` | `0x015100` | `EM015100` (256) | `2LEGL` climbed | - | yes | 83 | Golem | ゴーレム |
| 238 | `EM_GOLIATE` | `0x015102` | `EM015102` (279) | `2LEGL` climbed | - | yes | 82 | Goliath | ゴリアテ |
| 239 | `EM_GOLIATE_DIRTY` | `0x015103` | `EM015103` (284) | `2LEGL` climbed | - | yes | 81 | Damned Golem | ダムドゴーレム |
| 240 | `EM_GEO_GOLEM` | `0x015104` | `EM015104` (296) | `2LEGL` climbed | - | yes | 80 | Geo Golem | ジオゴーレム |
| 241 | `EM_ATTRIBUTE_GOLEM` | `0x015105` | none | `2LEGL` climbed | - | yes | - |  |  |
| 242 | `EM_CHIMERA` | `0x015200` | `EM015200` (301) | `4LEGL` climbed | - | yes | 79 | Chimera | キメラ |
| 243 | `EM_CHIMERA_WHITE` | `0x015202` | `EM015202` (308) | `4LEGL` climbed | - | yes | 78 | White Chimera | ホワイトキメラ |
| 244 | `EM_CHIMERA_SHADOW` | `0x015203` | `EM015203` (329) | `4LEGL` climbed | - | yes | 77 | Shadow Chimera | シャドーキメラ |
| 245 | `EM_CHIMERA_EXVAR_0` | `0x070800` | `EM070800` (301) | `4LEGL` climbed | - | yes | 79 | Chimera | キメラ |
| 246 | `EM_CHIMERA_WHITE_EXVAR_0` | `0x070810` | `EM070810` (309) | `4LEGL` climbed | - | yes | 78 | White Chimera | ホワイトキメラ |
| 247 | `EM_GORE_CHIMERA` | `0x015201` | `EM015201` (306) | `4LEGL` climbed | EST_EX | yes | 244 | Gorechimera | ゴアキメラ |
| 248 | `EM_MANTICORE` | `0x015210` | `EM015210` (299) | `4LEGL` climbed | - | yes | 242 | Manticore | マンティコア |
| 249 | `EM_GORE_CHIMERA_EXVAR_0` | `0x070820` | `EM070820` (306) | `4LEGL` climbed | EST_EX | yes | 244 | Gorechimera | ゴアキメラ |
| 250 | `EM_MANTICORE_EXVAR_0` | `0x070830` | `EM070830` (299) | `4LEGL` climbed | - | yes | 242 | Manticore | マンティコア |
| 251 | `EM_GRIFFIN` | `0x015300` | `EM015300` (271) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 84 | Griffin | グリフィン |
| 252 | `EM_COCKATRICE` | `0x015301` | `EM015301` (268) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 85 | Cockatrice | コカトリス |
| 253 | `EM_KING_HARPY` | `0x015302` | `EM015302` (280) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 89 | Sphinx | スフィンクス |
| 254 | `EM_GRIFFIN_BLACK` | `0x015303` | `EM015303` (303) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 88 | Black Griffin | ブラックグリフィン |
| 255 | `EM_GRIFFIN_ALCHEMY` | `0x015304` | `EM015304` (293) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 87 | Alchemized Griffin | グリフィンアルケミー |
| 256 | `EM_KING_HARPY_COLORS` | `0x015305` | `EM015305` (303) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 86 | Nightmare | ナイトメア |
| 257 | `EM_GRIFFIN_EXVAR_0` | `0x070600` | `EM070600` (271) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 84 | Griffin | グリフィン |
| 258 | `EM_GRIFFIN_BLACK_EXVAR_0` | `0x070610` | `EM070610` (303) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 88 | Black Griffin | ブラックグリフィン |
| 259 | `EM_KING_HARPY_EXVAR_0` | `0x070700` | `EM070700` (280) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 89 | Sphinx | スフィンクス |
| 260 | `EM_EROSION_GRIFFIN` | `0x015306` | `EM015306` (326) | `4LEG_FLYL` climbed | EROSION+USE_FLIGHT | yes | 246 | Infected Griffin | 侵食グリフィン |
| 261 | `EM_SUPER_EROSION_GRIFFIN` | `0x015310` | `EM015310` (366) | `4LEG_FLYL` climbed | EROSION_SUPER+USE_FLIGHT | yes | 245 | Severely Infected Griffin | 狂侵グリフィン |
| 262 | `EM_WHITE_GRIFFIN` | `0x015320` | `EM015320` (250) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 281 | White Griffin | ホワイトグリフィン |
| 263 | `EM_COLOR_CHANGE_COCKATRICE` | `0x015321` | `EM015321` (266) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 282 | Bifrest | ビフレスト |
| 264 | `EM_WHITE_GRIFFIN_EXVAR_0` | `0x070620` | `EM070620` (250) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 281 | White Griffin | ホワイトグリフィン |
| 265 | `EM_COLOR_CHANGE_COCKATRICE_EXVAR_0` | `0x070640` | `EM070640` (266) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 282 | Bifrest | ビフレスト |
| 266 | `EM_COLOR_CHANGE_COCKATRICE_EXVAR_1` | `0x070641` | `EM070641` (266) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 282 | Bifrest | ビフレスト |
| 267 | `EM_BILE_EYE_DIAMOND` | `0x015410` | `EM015410` (213) | `FLOAT` | USE_FLIGHT | yes | 94 | Crystal Eye | クリスタルアイ |
| 268 | `EM_BILE_EYE_RUBY` | `0x015411` | `EM015411` (228) | `FLOAT` | USE_FLIGHT | yes | 93 | Ruby Eye | ルビーアイ |
| 269 | `EM_BILE_EYE_SAPPHIRE` | `0x015412` | `EM015412` (233) | `FLOAT` | USE_FLIGHT | yes | 92 | Lapis Eye | ラピスアイ |
| 270 | `EM_BILE_EYE_EMERALD` | `0x015413` | `EM015413` (232) | `FLOAT` | USE_FLIGHT | yes | 91 | Emerald Eye | エメラルドアイ |
| 271 | `EM_ALCHEMY_WAFTAGE_ROCK` | `0x015420` | `EM015420` (214) | `FLOAT` | USE_FLIGHT | yes | 90 | Alchemy Eye | アルケミーアイ |
| 272 | `EM_EVIL_EYE` | `0x015400` | none | `FLOAT` | USE_FLIGHT | yes | - |  |  |
| 273 | `EM_BILE_EYE` | `0x015401` | none | `FLOAT` | USE_FLIGHT | yes | - |  |  |
| 274 | `EM_MAN_EATER` | `0x011400` | `EM011400` (151) | `2LEG` | - | yes | 249 | Maneater | マンイーター |
| 275 | `EM_EVIL_EYE_TENTACLE_SHORT` | `0x011410` | none | `2LEG` | - | yes | - |  |  |
| 276 | `EM_EVIL_EYE_TENTACLE_LONG` | `0x011411` | none | `2LEG` | - | yes | - |  |  |
| 277 | `EM_OGRE` | `0x015500` | `EM015500` (215) | `2LEGL` climbed | - | yes | 98 | Ogre | オーガ |
| 278 | `EM_BIG_FOOT` | `0x015502` | `EM015502` (213) | `2LEGL` climbed | - | yes | 97 | Dread Ape | ドレッドエイプ |
| 279 | `EM_GHOUL` | `0x015503` | `EM015503` (232) | `2LEGL` climbed | - | yes | 96 | Ghoul | グール |
| 280 | `EM_BIG_FOOT_MIN` | `0x015504` | `EM015504` (194) | `2LEGL` climbed | - | yes | 95 | Brute Ape | ブルトエイプ |
| 281 | `EM_NAMED_OGRE` | `0x015505` | `EM015505` (252) | `2LEGL` climbed | - | yes | 170 | Silver Roar | シルバーロア |
| 282 | `EM_GHOUL_EXVAR_0` | `0x070200` | `EM070200` (232) | `2LEGL` climbed | - | yes | 96 | Ghoul | グール |
| 283 | `EM_HEDGEHOG_OGRE` | `0x015506` | `EM015506` (224) | `2LEGL` climbed | - | yes | 250 | Spineback | スパインバック |
| 284 | `EM_HEDGEHOG_OGRE_EXVAR_0` | `0x070210` | `EM070210` (224) | `2LEGL` climbed | - | yes | 250 | Spineback | スパインバック |
| 285 | `EM_HEDGEHOG_OGRE_EXVAR_1` | `0x070211` | `EM070211` (224) | `2LEGL` climbed | - | yes | 250 | Spineback | スパインバック |
| 286 | `EM_HEDGEHOG_OGRE_SMALL` | `0x015507` | `EM015507` (210) | `2LEGL` climbed | - | yes | 309 | Little Spine | リトルスパイン |
| 287 | `EM_WIGHT` | `0x015600` | `EM015600` (217) | `FLOAT` | USE_FLIGHT | yes | 101 | Wight | ワイト |
| 288 | `EM_WIGHT_GHOST` | `0x015604` | `EM015604` (227) | `FLOAT` | USE_FLIGHT | yes | 100 | Witch | ウィッチ |
| 289 | `EM_WIGHT_GHOST_HI` | `0x015605` | `EM015605` (224) | `FLOAT` | USE_FLIGHT | yes | 99 | Empress Ghost | エンプレスゴースト |
| 290 | `EM_MEDUSA` | `0x015610` | `EM015610` (289) | `FLOAT` | USE_FLIGHT | yes | 251 | Medusa | メドゥーサ |
| 291 | `EM_GHOST` | `0x015620` | `EM015620` (151) | `FLOAT` | USE_FLIGHT | yes | 252 | Ghost | ゴースト |
| 292 | `EM_DRAKE` | `0x015700` | `EM015700` (359) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 27 | Drake | ドレイク |
| 293 | `EM_WYRM` | `0x015701` | `EM015701` (358) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 26 | Wyrm | ウィルム |
| 294 | `EM_DRAKE_SUPER` | `0x015703` | none | `4LEG_FLYL` climbed | USE_FLIGHT | yes | - |  |  |
| 295 | `EM_WYRM_SUPER` | `0x015704` | none | `4LEG_FLYL` climbed | USE_FLIGHT | yes | - |  |  |
| 296 | `EM_SEA_DRAKE` | `0x015707` | `EM015707` (274) | `4LEGL` climbed | - | yes | 25 | Lindwurm | リンドブルム |
| 297 | `EM_UNICORNOUS_DRAKE` | `0x015708` | `EM015708` (341) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 24 | Angules | アングルス |
| 298 | `EM_NON_WING` | `0x015709` | `EM015709` (261) | `4LEGL` climbed | - | yes | 23 | Behemoth | ベヘモット |
| 299 | `EM_THOUGHT_ENTITY_DRAKE` | `0x015710` | `EM015710` (362) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 22 | Mist Drake | ミストドレイク |
| 300 | `EM_THOUGHT_ENTITY_WYRM` | `0x015711` | `EM015711` (355) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 21 | Mist Wyrm | ミストウィルム |
| 301 | `EM_DRAKE_EXVAR_0` | `0x070900` | `EM070900` (359) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 27 | Drake | ドレイク |
| 302 | `EM_WYRM_EXVAR_0` | `0x070910` | `EM070910` (358) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 26 | Wyrm | ウィルム |
| 303 | `EM_UNICORNOUS_DRAKE_EXVAR_0` | `0x070920` | `EM070920` (341) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 24 | Angules | アングルス |
| 304 | `EM_NON_WING_EXVAR_0` | `0x070930` | `EM070930` (261) | `4LEGL` climbed | - | yes | 23 | Behemoth | ベヘモット |
| 305 | `EM_SEA_DRAKE_EXVAR_0` | `0x070940` | `EM070940` (274) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 25 | Lindwurm | リンドブルム |
| 306 | `EM_NON_WING_NPC` | `0x100100` | `EM100100` (247) | `4LEGL` climbed | - | yes | - |  |  |
| 307 | `EM_CURSED_DRAGON` | `0x015706` | `EM015706` (340) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 253 | Cursed Dragon | カースドラゴン |
| 308 | `EM_EROSION_BEHEMOTTO` | `0x015712` | `EM015712` (336) | `4LEGL` climbed | EROSION | yes | 254 | Infected Behemoth | 侵食ベヘモット |
| 309 | `EM_SUPER_EROSION_BEHEMOTTO` | `0x015717` | `EM015717` (394) | `4LEGL` climbed | EROSION_SUPER | yes | 255 | Severely Infected Behemoth | 狂侵ベヘモット |
| 310 | `EM_TARASUK` | `0x015720` | `EM015720` (431) | `4LEGL` climbed | USE_ENCHANT_ADV+EST_EX+EYELIDS_MONTAGE | yes | 258 | Tarasque | タラスク |
| 311 | `EM_RARE_TARASUK` | `0x015721` | `EM015721` (476) | `4LEGL` climbed | USE_ENCHANT_ADV+EST_EX+EYELIDS_MONTAGE | yes | 286 | Wisened Tarasque | アドタラスク |
| 312 | `EM_RARE_TARASUK_2` | `0x080600` | `EM080600` (476) | `4LEGL` climbed | USE_ENCHANT_ADV+EST_EX+EYELIDS_MONTAGE | yes | 286 | Wisened Tarasque | アドタラスク |
| 313 | `EM_TARASUK_EXVAR_0` | `0x070950` | `EM070950` (290) | `4LEGL` climbed | USE_ENCHANT_ADV+EST_EX+EYELIDS_MONTAGE | yes | - |  |  |
| 314 | `EM_ORC` | `0x015800` | `EM015800` (300) | `2LEGL` climbed | - | yes | 15 | Orc Soldier | オークソルジャー |
| 315 | `EM_ORC_SWORD_AXE` | `0x015801` | `EM015801` (310) | `2LEGL` climbed | - | yes | 155 | Orc Aimer | オークエイマー |
| 316 | `EM_ORC_HAMMER_AXE` | `0x015802` | `EM015802` (313) | `2LEGL` climbed | - | yes | 156 | Orc Banger | オークバンガー |
| 317 | `EM_ORC_2_SWORD_SWORD` | `0x015810` | `EM015810` (307) | `2LEGL` climbed | - | yes | 14 | Orc Battler | オークバトラー |
| 318 | `EM_ORC_2_SWORD_AXE` | `0x015811` | `EM015811` (317) | `2LEGL` climbed | - | yes | 157 | Orc Bringer | オークブリンガー |
| 319 | `EM_ORC_2_HAMMER_SWORD` | `0x015812` | `EM015812` (320) | `2LEGL` climbed | - | yes | 158 | Orc Trooper | オークトルーパー |
| 320 | `EM_CAPTEN_ORC` | `0x015820` | `EM015820` (277) | `2LEGL` climbed | - | yes | 13 | Captain Orc | キャプテンオーク |
| 321 | `EM_GENERAL_ORC_WEAPON` | `0x015830` | `EM015830` (273) | `2LEGL` climbed | - | yes | 12 | General Orc | ジェネラルオーク |
| 322 | `EM_MOGOCK` | `0x015840` | `EM015840` (272) | `2LEGL` climbed | - | yes | 11 | Mogok | モゴック |
| 323 | `EM_GIGAN_MAKINA` | `0x015850` | `EM015850` (325) | `2LEGL` climbed | - | yes | 10 | Gigant Machina | ギガン・マキナ |
| 324 | `EM_ORC_EXVAR_0` | `0x085000` | `EM085000` (300) | `2LEGL` climbed | - | yes | 15 | Orc Soldier | オークソルジャー |
| 325 | `EM_ORC_EXVAR_1` | `0x085001` | `EM085001` (300) | `2LEGL` climbed | - | yes | 15 | Orc Soldier | オークソルジャー |
| 326 | `EM_ORC_EXVAR_2` | `0x085002` | `EM085002` (300) | `2LEGL` climbed | - | yes | 15 | Orc Soldier | オークソルジャー |
| 327 | `EM_ORC_EXVAR_3` | `0x085003` | `EM085003` (300) | `2LEGL` climbed | - | yes | 15 | Orc Soldier | オークソルジャー |
| 328 | `EM_CAPTEN_ORC_EXVAR_0` | `0x085004` | `EM085004` (277) | `2LEGL` climbed | - | yes | 13 | Captain Orc | キャプテンオーク |
| 329 | `EM_GIGAN_MAKINA_EXVAR_0` | `0x071400` | `EM071400` (324) | `2LEGL` climbed | - | yes | - |  |  |
| 330 | `EM_EROSION_ORC` | `0x015813` | `EM015813` (321) | `2LEGL` climbed | EROSION_SMALL | yes | 257 | Infected Orc Soldier | 侵食オークソルジャー |
| 331 | `EM_EROSION_ORC_SWORD_AXE` | `0x015814` | `EM015814` (333) | `2LEGL` climbed | EROSION_SMALL | yes | 284 | Infected Orc Aimer | 侵食オークエイマー |
| 332 | `EM_EROSION_ORC_HAMMER_AXE` | `0x015815` | `EM015815` (336) | `2LEGL` climbed | EROSION_SMALL | yes | 285 | Infected Orc Banger | 侵食オークバンガー |
| 333 | `EM_GIGAN_MAKINA_2` | `0x015851` | `EM015851` (355) | `2LEGL` climbed | - | yes | 259 | Frost Machina | フロスト・マキナ |
| 334 | `EM_LESSER_DEMON` | `0x015900` | `EM015900` (234) | `2LEG_FLYL` climbed | USE_FLIGHT | yes | 260 | Grigori | グリゴリ |
| 335 | `EM_EROSION_LESSER_DEMON` | `0x015910` | `EM015910` (284) | `2LEG_FLYL` climbed | EROSION_SUPER_SMALL+USE_FLIGHT | yes | 261 | Severely Infected Demon | 狂侵デーモン |
| 336 | `EM_LESSER_DEMON_COLOR_CHANGE` | `0x015920` | `EM015920` (290) | `2LEG_FLYL` climbed | USE_FLIGHT | yes | 287 | Bearded Grigori | グリゴリベアード |
| 337 | `EM_RABBIT` | `0x018000` | `EM018000` (53) | `PEACE` | NOT_COMMUNICATE | yes | 114 | Rabbit | ウサギ |
| 338 | `EM_DEER_MALE` | `0x018200` | `EM018200` (93) | `WEAK` | NOT_COMMUNICATE | yes | 113 | Buck | 雄ジカ |
| 339 | `EM_DEER_FEMALE` | `0x018201` | `EM018201` (93) | `WEAK` | NOT_COMMUNICATE | yes | 112 | Doe | 雌ジカ |
| 340 | `EM_COW` | `0x018300` | `EM018300` (98) | `WEAK` | NOT_COMMUNICATE | yes | 111 | Ox | 牛 |
| 341 | `EM_MOUSE_LARGE` | `0x018401` | `EM018401` (92) | `WEAK_AGGRESSIVE` | NOT_COMMUNICATE | yes | 110 | Giant Rat | オオネズミ |
| 342 | `EM_PIG_WILD` | `0x018600` | `EM018600` (82) | `PEACE` | NOT_COMMUNICATE | yes | 109 | Boar | 野ブタ |
| 343 | `EM_PIG_PET` | `0x018601` | `EM018601` (82) | `PEACE` | NOT_COMMUNICATE | yes | 108 | Pig | ブタ |
| 344 | `EM_PIG_CHILD` | `0x018602` | `EM018602` (82) | `PEACE` | NOT_COMMUNICATE | yes | 172 | Piglet | 子ブタ |
| 345 | `EM_SPIDER` | `0x018800` | `EM018800` (106) | `WEAK_AGGRESSIVE` | NOT_COMMUNICATE | yes | 107 | Spider | カブトグモ |
| 346 | `EM_BUTI_PIG` | `0x018603` | `EM018603` (84) | `PEACE` | NOT_COMMUNICATE | yes | 108 | Pig | ブタ |
| 347 | `EM_BUTI_PIG_CHILD` | `0x018604` | `EM018604` (84) | `PEACE` | NOT_COMMUNICATE | yes | 172 | Piglet | 子ブタ |
| 348 | `EM_BAT` | `0x018100` | none | `PEACE` | NOT_COMMUNICATE | yes | - |  |  |
| 349 | `EM_SNAKE` | `0x018700` | none | `PEACE` | NOT_COMMUNICATE | yes | - |  |  |
| 350 | `EM_CHICKEN_WHITE` | `0x019000` | `EM019000` (74) | `PEACE` | NOT_COMMUNICATE | yes | 264 | Chicken | ニワトリ |
| 351 | `EM_CHICKEN_BROWN` | `0x019001` | `EM019001` (76) | `PEACE` | NOT_COMMUNICATE | yes | 264 | Chicken | ニワトリ |
| 352 | `EM_GOAT` | `0x019100` | `EM019100` (75) | `PEACE` | NOT_COMMUNICATE | yes | 266 | Goat | ヤギ |
| 353 | `EM_FROG` | `0x019200` | `EM019200` (56) | `PEACE` | NOT_COMMUNICATE | yes | 267 | Frog | カエル |
| 354 | `EM_VIVID_FROG` | `0x019201` | `EM019201` (61) | `PEACE` | NOT_COMMUNICATE | yes | 267 | Frog | カエル |
| 355 | `EM_BOAR` | `0x019300` | `EM019300` (81) | `WEAK_AGGRESSIVE` | NOT_COMMUNICATE | yes | 269 | Wild Boar | ワイルド・ボア |
| 356 | `EM_CONTINENT_BOAR` | `0x019301` | `EM019301` (83) | `WEAK_AGGRESSIVE` | NOT_COMMUNICATE | yes | 269 | Wild Boar | ワイルド・ボア |
| 357 | `EM_BEAST` | `0x020402` | `EM020402` (386) | `2LEG_FLYL` climbed | USE_FLIGHT | yes | 106 | Zuhl | ズール |
| 358 | `EM_DIAMANTICE` | `0x020500` | `EM020500` (488) | `2LEG_FLYL` climbed | USE_FLIGHT | yes | 105 | Diamantes | ディアマンテス |
| 359 | `EM_WHITE_DRAGON` | `0x021000` | `EM021000` (113) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 104 | The White Dragon | 白竜 |
| 360 | `EM_SYMBOL_DRAGON` | `0x021001` | `EM021001` (333) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 103 | Elder Dragon | エルダードラゴン |
| 361 | `EM_GOLD_DRAGON` | `0x021002` | `EM021002` (380) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 102 | Golgorran | ゴルゴラン |
| 362 | `EM_BEAST_EXVAR_0` | `0x071300` | `EM071300` (386) | `2LEG_FLYL` climbed | USE_FLIGHT | yes | 106 | Zuhl | ズール |
| 363 | `EM_BEAST_EXVAR_1` | `0x080300` | `EM080300` (386) | `2LEG_FLYL` climbed | USE_FLIGHT | yes | 106 | Zuhl | ズール |
| 364 | `EM_SYMBOL_DRAGON_EXVAR_0` | `0x071100` | `EM071100` (333) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 103 | Elder Dragon | エルダードラゴン |
| 365 | `EM_SYMBOL_DRAGON_EXVAR_1` | `0x080000` | `EM080000` (333) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 103 | Elder Dragon | エルダードラゴン |
| 366 | `EM_GOLD_DRAGON_EXVAR_0` | `0x080100` | `EM080100` (380) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 102 | Golgorran | ゴルゴラン |
| 367 | `EM_BEAST_NPC` | `0x100101` | `EM100101` (284) | `2LEG_FLYL` climbed | USE_FLIGHT | yes | - |  |  |
| 368 | `EM_SUPER_ZULU` | `0x020403` | `EM020403` (422) | `2LEG_FLYL` climbed | USE_FLIGHT | yes | 271 | Altered Zuhl | アルタード・ズール |
| 369 | `EM_EROSION_BAPHOMET` | `0x020601` | `EM020601` (437) | `2LEG_FLYL` climbed | EROSION+USE_FLIGHT | yes | 272 | Scourge | スカージ |
| 370 | `EM_EROSION_BAPHOMET_NORA` | `0x071310` | `EM071310` (437) | `2LEG_FLYL` climbed | EROSION+USE_FLIGHT+EROSION_INIT_ZERO | yes | 272 | Scourge | スカージ |
| 371 | `EM_MEDAL_DAEMON` | `0x020607` | none | `2LEGL` climbed | - | yes | - |  |  |
| 372 | `EM_BLACK_KNIGHT` | `0x020700` | `EM020700` (494) | `2LEGL` climbed | USE_KEYFRAME_BLEND+EST_EX | yes | 274 | Black Knight | 黒騎士 |
| 373 | `EM_BLACK_KNIGHT_DEMO` | `0x100104` | `EM100104` (414) | `2LEGL` climbed | - | yes | 274 | Black Knight | 黒騎士 |
| 374 | `EM_WHITE_DRAGON_BATTLE` | `0x021003` | `EM021003` (393) | `4LEG_FLYL` climbed | USE_FLIGHT | yes | 275 | Phantasmic Great Dragon | 淀みし大竜力 |
| 375 | `EM_SPIRIT_DRAGON` | `0x022000` | `EM022000` (474) | `4LEG_FLYL` climbed | EST_EX+USE_FLIGHT | yes | 276 | Spirit Dragon Willmia | 精霊竜ウィルミア |
| 376 | `EM_BLACK_KNIGHT_EXVAR_0` | `0x080500` | `EM080500` (487) | `2LEGL` climbed | USE_KEYFRAME_BLEND+EST_EX | yes | 313 | Black Knight Phantom | 黒騎士・幻影 |
| 377 | `EM_BLACK_KNIGHT_EXVAR_1` | `0x080501` | `EM080501` (494) | `2LEGL` climbed | USE_KEYFRAME_BLEND+EST_EX | yes | 274 | Black Knight | 黒騎士 |
| 378 | `EM_BLACK_KNIGHT_EXVAR_2` | `0x080502` | `EM080502` (488) | `2LEGL` climbed | USE_KEYFRAME_BLEND+EST_EX | yes | 274 | Black Knight | 黒騎士 |
| 379 | `EM_SPIRIT_DRAGON_NPC` | `0x022001` | `EM022001` (438) | `4LEG_FLYL` climbed | EST_EX+USE_FLIGHT | yes | - |  |  |
| 380 | `EM_SPIRIT_DRAGON_EXVAR_0` | `0x080400` | `EM080400` (475) | `4LEG_FLYL` climbed | EST_EX+USE_FLIGHT | yes | 276 | Spirit Dragon Willmia | 精霊竜ウィルミア |
| 381 | `EM_SPIRIT_DRAGON_NPC_2` | `0x100105` | `EM100105` (438) | `4LEG_FLYL` climbed | EST_EX+USE_FLIGHT | yes | 276 | Spirit Dragon Willmia | 精霊竜ウィルミア |
| 382 | `EM_MEAT_BOLUS` | `0x030100` | `EM030100` (64) | `OM` | - | yes | 174 | Unspeakable Meat | 謎の肉塊 |
| 383 | `EM_MEAT_BOLUS_BIG` | `0x030101` | `EM030101` (64) | `OM` | - | yes | 173 | Giant Unspeakable Meat | 巨大な謎の肉塊 |
| 384 | `EM_DRAGON_AMPLIFIER` | `0x030104` | `EM030104` (165) | `OM` | - | yes | 310 | 祈りの竜晶 | 祈りの竜晶 |
| 385 | `EM_SPIRIT_DRAGON_ATTAKER_OM` | `0x030105` | `EM030105` (124) | `OM` | - | yes | 311 | うめきの竜晶 | うめきの竜晶 |
