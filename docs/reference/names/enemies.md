# Enemy names

!!! note "Where the text comes from"
    *Name (JP)* is the game's own Japanese text, read from the message files of an unpatched client (build 02030010 for the common lists, build 01010004 for the NPC and [quest](../glossary.md#quest) names). *Name (EN)* is the text the documented client, build 02030004, carries in the same message file under the same key: a translation patch wrote it there (the community's riftcrystal DDON-Translation data, which has no licence file), so it is that client's text as it stands, not the game's. How the names resolve: [Names](index.md).

## Enemy names

Every enemy id that an enemy group lists, with the group's name (an enemy id has no name of its own: the name is its group's, `enemy_group.emg` `mEmList` -> `mMsgIndex` -> `enemy_name.gmd`). The id is the archive's hexadecimal number (`EM%06X`, [enemy ids](../enemies/ids.md)); *groups* lists every group that holds it, the first naming it. 367 ids; 367 with a name, 366 with the Japanese.

| Enemy id | Groups | Key | Name (EN) | Name (JP) |
| --- | --- | --- | --- | --- |
| 0x010100 | 1 | ENEMY_NAME_1 | Goblin | ゴブリン |
| 0x010101 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x010102 | 3 | ENEMY_NAME_3 | Shield Goblin | シールドゴブリン |
| 0x010103 | 4 | ENEMY_NAME_4 | Sling Goblin | スリングゴブリン |
| 0x010104 | 5 | ENEMY_NAME_5 | Goblin Leader | ゴブリンリーダー |
| 0x010105 | 4 | ENEMY_NAME_4 | Sling Goblin | スリングゴブリン |
| 0x010110 | 6 | ENEMY_NAME_6 | Hobgoblin | ホブゴブリン |
| 0x010111 | 7 | ENEMY_NAME_7 | Hobgoblin Fighter | ホブゴブリンファイター |
| 0x010112 | 8 | ENEMY_NAME_8 | Sling Hobgoblin | スリングホブゴブリン |
| 0x010113 | 9 | ENEMY_NAME_9 | Hobgoblin Leader | ホブゴブリンリーダー |
| 0x010114 | 8 | ENEMY_NAME_8 | Sling Hobgoblin | スリングホブゴブリン |
| 0x010150 | 292 | ENEMY_NAME_292 | Pixie | ピクシー |
| 0x010151 | 288 | ENEMY_NAME_288 | Pixie Biff | ピクシービフ |
| 0x010152 | 289 | ENEMY_NAME_289 | Pixie Din | ピクシーディン |
| 0x010153 | 290 | ENEMY_NAME_290 | Pixie Pow | ピクシーポウ |
| 0x010155 | 181 | ENEMY_NAME_181 | Pixie Jabber | ピクシージャバー |
| 0x010160 | 182 | ENEMY_NAME_182 | Infected Hobgoblin | 侵食ホブゴブリン |
| 0x010161 | 278 | ENEMY_NAME_278 | Infected Hobgoblin Fighter | 侵食ホブゴブリンファイター |
| 0x010162 | 279 | ENEMY_NAME_279 | Infected Sling Hobgoblin | 侵食スリングホブゴブリン |
| 0x010170 | 291 | ENEMY_NAME_291 | Severely Infected Pixie | 狂侵ピクシー |
| 0x010171 | 291 | ENEMY_NAME_291 | Severely Infected Pixie | 狂侵ピクシー |
| 0x010172 | 291 | ENEMY_NAME_291 | Severely Infected Pixie | 狂侵ピクシー |
| 0x010190 | 294 | ENEMY_NAME_294 | High Pixie Biff | ハイピクシービフ |
| 0x010191 | 295 | ENEMY_NAME_295 | High Pixie Zolda | ハイピクシーゾルダ |
| 0x010192 | 296 | ENEMY_NAME_296 | High Pixie Pow | ハイピクシーポウ |
| 0x010195 | 297 | ENEMY_NAME_297 | Pixie King | ピクシーキング |
| 0x010200 | 32 | ENEMY_NAME_32 | Wolf | オオカミ |
| 0x010201 | 31 | ENEMY_NAME_31 | Direwolf | ダイアウルフ |
| 0x010203 | 184 | ENEMY_NAME_184 | Warg | ワーグ |
| 0x010205 | 30 | ENEMY_NAME_30 | Grimwarg | グリムワーグ |
| 0x010206 | 29 | ENEMY_NAME_29 | Shadow Wolf | シャドーウルフ |
| 0x010207 | 28 | ENEMY_NAME_28 | Alchemized Wolf | ウルフアルケミー |
| 0x010208 | 180 | ENEMY_NAME_180 | Damned Wolf | ダムドウルフ |
| 0x010209 | 185 | ENEMY_NAME_185 | Infected Direwolf | 侵食ダイアウルフ |
| 0x010210 | 186 | ENEMY_NAME_186 | Green Guardian | グリーンガーディアン |
| 0x010211 | 187 | ENEMY_NAME_187 | Bolt Grimwarg | ボルトグリムワーグ |
| 0x010220 | 188 | ENEMY_NAME_188 | Severely Infected Warg | 狂侵ワーグ |
| 0x010300 | 40 | ENEMY_NAME_40 | Skeleton | スケルトン |
| 0x010301 | 39 | ENEMY_NAME_39 | Skeleton Knight | スケルトンナイト |
| 0x010302 | 38 | ENEMY_NAME_38 | Skeleton Warrior | スケルトンウォリアー |
| 0x010306 | 154 | ENEMY_NAME_154 | Living Armor | リビングアーマー |
| 0x010307 | 189 | ENEMY_NAME_189 | Skeleton Brute | スケルトンブルート |
| 0x010308 | 37 | ENEMY_NAME_37 | Skeleton Mage | スケルトンメイジ |
| 0x010309 | 36 | ENEMY_NAME_36 | Skeleton Sorcerer | スケルトンソーサラー |
| 0x010310 | 35 | ENEMY_NAME_35 | Death Knight | デスナイト |
| 0x010311 | 34 | ENEMY_NAME_34 | Ghost Mail | ゴーストメイル |
| 0x010312 | 33 | ENEMY_NAME_33 | Alchemized Skeleton | スケルトンアルケミー |
| 0x010313 | 115 | ENEMY_NAME_115 | Skull Lord | スカルロード |
| 0x010314 | 190 | ENEMY_NAME_190 | Flame Skeleton | スケルトン・フレイム |
| 0x010315 | 191 | ENEMY_NAME_191 | Frost Skeleton | スケルトン・フロスト |
| 0x010316 | 192 | ENEMY_NAME_192 | Bolt Skeleton | スケルトン・ボルト |
| 0x010317 | 193 | ENEMY_NAME_193 | Lux Skeleton | スケルトン・ルクス |
| 0x010318 | 194 | ENEMY_NAME_194 | Dark Skeleton | スケルトン・ダーク |
| 0x010320 | 195 | ENEMY_NAME_195 | Flame Skeleton Brute | スケルトンブルート・フレイム |
| 0x010321 | 196 | ENEMY_NAME_196 | Frost Skeleton Brute | スケルトンブルート・フロスト |
| 0x010322 | 197 | ENEMY_NAME_197 | Bolt Skeleton Brute | スケルトンブルート・ボルト |
| 0x010323 | 198 | ENEMY_NAME_198 | Lux Skeleton Brute | スケルトンブルート・ルクス |
| 0x010324 | 199 | ENEMY_NAME_199 | Dark Skeleton Brute | スケルトンブルート・ダーク |
| 0x010400 | 46 | ENEMY_NAME_46 | Saurian | リザードマン |
| 0x010401 | 45 | ENEMY_NAME_45 | Giant Saurian | ラージリザード |
| 0x010410 | 44 | ENEMY_NAME_44 | Sulfur Saurian | サルファーリザード |
| 0x010411 | 43 | ENEMY_NAME_43 | Giant Sulfur Saurian | ラージサルファー |
| 0x010430 | 277 | ENEMY_NAME_277 | Saurian Sage | リザードマンセージ |
| 0x010431 | 308 | ENEMY_NAME_308 | Giant Saurian Sage | ラージリザードセージ |
| 0x010450 | 42 | ENEMY_NAME_42 | Rock Saurian | ロックリザード |
| 0x010451 | 171 | ENEMY_NAME_171 | Rock Saurian Spinel | ロックリザードスピネル |
| 0x010460 | 41 | ENEMY_NAME_41 | Blue Newt | ブルーニュート |
| 0x010461 | 200 | ENEMY_NAME_200 | Large Newt | ラージニュート |
| 0x010500 | 54 | ENEMY_NAME_54 | Undead | アンデッド |
| 0x010501 | 54 | ENEMY_NAME_54 | Undead | アンデッド |
| 0x010502 | 53 | ENEMY_NAME_53 | Stout Undead | ファットアンデッド |
| 0x010503 | 52 | ENEMY_NAME_52 | Sword Undead | ソードアンデッド |
| 0x010504 | 51 | ENEMY_NAME_51 | Warrior Undead | ウォリアーアンデッド |
| 0x010508 | 202 | ENEMY_NAME_202 | Eliminator | エリミネーター |
| 0x010509 | 50 | ENEMY_NAME_50 | Mudman | マッドマン |
| 0x010510 | 49 | ENEMY_NAME_49 | Sludgeman | スラッジマン |
| 0x010511 | 48 | ENEMY_NAME_48 | Frost Corpse Punisher | コープスパニッシャー・フロスト |
| 0x010512 | 47 | ENEMY_NAME_47 | Frost Corpse Torturer | コープストーチャー・フロスト |
| 0x010513 | 203 | ENEMY_NAME_203 | Flame Corpse Punisher | コープスパニッシャー・フレイム |
| 0x010514 | 204 | ENEMY_NAME_204 | Bolt Corpse Punisher | コープスパニッシャー・ボルト |
| 0x010515 | 205 | ENEMY_NAME_205 | Lux Corpse Punisher | コープスパニッシャー・ルクス |
| 0x010516 | 206 | ENEMY_NAME_206 | Dark Corpse Punisher | コープスパニッシャー・ダーク |
| 0x010517 | 207 | ENEMY_NAME_207 | Flame Corpse Torturer | コープストーチャー・フレイム |
| 0x010518 | 208 | ENEMY_NAME_208 | Bolt Corpse Torturer | コープストーチャー・ボルト |
| 0x010519 | 209 | ENEMY_NAME_209 | Lux Corpse Torturer | コープストーチャー・ルクス |
| 0x010520 | 210 | ENEMY_NAME_210 | Dark Corpse Torturer | コープストーチャー・ダーク |
| 0x010530 | 312 | ENEMY_NAME_312 | Eliminator Slay | エリミネーター・スレイ |
| 0x010600 | 58 | ENEMY_NAME_58 | Harpy | ハーピー |
| 0x010601 | 57 | ENEMY_NAME_57 | Snow Harpy | スノーハーピー |
| 0x010603 | 211 | ENEMY_NAME_211 | Gargoyle | ガーゴイル |
| 0x010605 | 212 | ENEMY_NAME_212 | Siren | セイレーン |
| 0x010606 | 56 | ENEMY_NAME_56 | Alchemized Harpy | ハーピーアルケミー |
| 0x010607 | 55 | ENEMY_NAME_55 | Shadow Harpy | シャドーハーピー |
| 0x010610 | 214 | ENEMY_NAME_214 | Strix | ストリクス |
| 0x010611 | 213 | ENEMY_NAME_213 | Stymphalídes | スチュパリデス |
| 0x010612 | 215 | ENEMY_NAME_215 | Infected Snow Harpy | 侵食スノーハーピー |
| 0x010614 | 216 | ENEMY_NAME_216 | Severely Infected Stymphalídes | 狂侵スチュパリデス |
| 0x010800 | 69 | ENEMY_NAME_69 | Worm | ワーム |
| 0x010810 | 68 | ENEMY_NAME_68 | Leech | リーチ |
| 0x010820 | 217 | ENEMY_NAME_217 | ヨロイムシ | ヨロイムシ |
| 0x010821 | 217 | ENEMY_NAME_217 | ヨロイムシ | ヨロイムシ |
| 0x010900 | 16 | ENEMY_NAME_16 | Slime | スライム |
| 0x010901 | 17 | ENEMY_NAME_17 | Deep Slime | ディープスライム |
| 0x010902 | 20 | ENEMY_NAME_20 | Ooze | ウーズ |
| 0x010903 | 19 | ENEMY_NAME_19 | Glutton Ooze | グラトンウーズ |
| 0x010904 | 219 | ENEMY_NAME_219 | Aqua Jelly | アクアジェリー |
| 0x010905 | 220 | ENEMY_NAME_220 | Pyro Slime | パイロスライム |
| 0x010906 | 221 | ENEMY_NAME_221 | Freezing Slime | フリージングスライム |
| 0x010907 | 222 | ENEMY_NAME_222 | Electric Slime | エレキスライム |
| 0x010908 | 223 | ENEMY_NAME_223 | Photon Slime | フォトンスライム |
| 0x010909 | 224 | ENEMY_NAME_224 | Dim Slime | ディムスライム |
| 0x010910 | 18 | ENEMY_NAME_18 | Blob | ブロブ |
| 0x010911 | 299 | ENEMY_NAME_299 | Acid Blob | アシッドブロブ |
| 0x010920 | 300 | ENEMY_NAME_300 | Oil Jelly | オイルジェリー |
| 0x011000 | 67 | ENEMY_NAME_67 | Rogue Fighter | ローグファイター |
| 0x011001 | 136 | ENEMY_NAME_136 | Rogue Seeker | ローグシーカー |
| 0x011002 | 137 | ENEMY_NAME_137 | Rogue Hunter | ローグハンター |
| 0x011003 | 138 | ENEMY_NAME_138 | Rogue Healer | ローグヒーラー |
| 0x011004 | 139 | ENEMY_NAME_139 | Rogue Defender | ローグガーダー |
| 0x011005 | 140 | ENEMY_NAME_140 | Rogue Mage | ローグメイジ |
| 0x011006 | 141 | ENEMY_NAME_141 | Rogue Warrior | ローグウォリアー |
| 0x011010 | 66 | ENEMY_NAME_66 | Banded Fighter | バンデッドファイター |
| 0x011011 | 142 | ENEMY_NAME_142 | Banded Seeker | バンデッドシーカー |
| 0x011012 | 143 | ENEMY_NAME_143 | Banded Hunter | バンデッドハンター |
| 0x011013 | 144 | ENEMY_NAME_144 | Banded Healer | バンデッドヒーラー |
| 0x011014 | 145 | ENEMY_NAME_145 | Banded Defender | バンデッドガーダー |
| 0x011015 | 146 | ENEMY_NAME_146 | Banded Mage | バンデッドメイジ |
| 0x011016 | 147 | ENEMY_NAME_147 | Banded Warrior | バンデッドウォリアー |
| 0x011020 | 175 | ENEMY_NAME_175 | Mergan Fighter | メルガンファイター |
| 0x011021 | 65 | ENEMY_NAME_65 | Mergan Seeker | メルガンシーカー |
| 0x011022 | 148 | ENEMY_NAME_148 | Mergan Hunter | メルガンハンター |
| 0x011023 | 149 | ENEMY_NAME_149 | Mergan Healer | メルガンヒーラー |
| 0x011024 | 150 | ENEMY_NAME_150 | Mergan Defender | メルガンガーダー |
| 0x011025 | 151 | ENEMY_NAME_151 | Mergan Mage | メルガンメイジ |
| 0x011026 | 152 | ENEMY_NAME_152 | Mergan Warrior | メルガンウォリアー |
| 0x011027 | 153 | ENEMY_NAME_153 | Mergan Element Archer | メルガンエレメンター |
| 0x011030 | 64 | ENEMY_NAME_64 | Mist Fighter | ミストファイター |
| 0x011031 | 63 | ENEMY_NAME_63 | Mist Hunter | ミストハンター |
| 0x011032 | 62 | ENEMY_NAME_62 | Mist Priest | ミストプリースト |
| 0x011033 | 61 | ENEMY_NAME_61 | Mist Sorcerer | ミストソーサラー |
| 0x011034 | 60 | ENEMY_NAME_60 | Mist Warrior | ミストウォリアー |
| 0x011040 | 117 | ENEMY_NAME_117 | Iris | イリス |
| 0x011041 | 105 | ENEMY_NAME_105 | Diamantes | ディアマンテス |
| 0x011042 | 118 | ENEMY_NAME_118 | Leo | レオ |
| 0x011043 | 179 | ENEMY_NAME_179 | ??? |  |
| 0x011050 | 119 | ENEMY_NAME_119 | Pawn Fighter | ポーンファイター |
| 0x011051 | 120 | ENEMY_NAME_120 | Pawn Seeker | ポーンシーカー |
| 0x011052 | 121 | ENEMY_NAME_121 | Pawn Hunter | ポーンハンター |
| 0x011053 | 122 | ENEMY_NAME_122 | Pawn Healer | ポーンヒーラー |
| 0x011054 | 123 | ENEMY_NAME_123 | Pawn Defender | ポーンガーダー |
| 0x011055 | 124 | ENEMY_NAME_124 | Pawn Mage | ポーンメイジ |
| 0x011056 | 125 | ENEMY_NAME_125 | Pawn Warrior | ポーンウォリアー |
| 0x011057 | 126 | ENEMY_NAME_126 | Pawn Element Archer | ポーンエレメンター |
| 0x011060 | 225 | ENEMY_NAME_225 | Finde Fighter | フィンドファイター |
| 0x011061 | 226 | ENEMY_NAME_226 | Finde Seeker | フィンドシーカー |
| 0x011062 | 227 | ENEMY_NAME_227 | Finde Hunter | フィンドハンター |
| 0x011063 | 228 | ENEMY_NAME_228 | Finde Priest | フィンドプリースト |
| 0x011064 | 229 | ENEMY_NAME_229 | Finde Defender | フィンドガーダー |
| 0x011065 | 231 | ENEMY_NAME_231 | Finde Sorcerer | フィンドソーサラー |
| 0x011066 | 230 | ENEMY_NAME_230 | Finde Warrior | フィンドウォリアー |
| 0x011067 | 232 | ENEMY_NAME_232 | Finde Element Archer | フィンドエレメンター |
| 0x011070 | 301 | ENEMY_NAME_301 | Scarlet Fighter | スカーレットファイター |
| 0x011071 | 302 | ENEMY_NAME_302 | Scarlet Seeker | スカーレットシーカー |
| 0x011072 | 303 | ENEMY_NAME_303 | Scarlet Hunter | スカーレットハンター |
| 0x011073 | 304 | ENEMY_NAME_304 | Scarlet Healer | スカーレットヒーラー |
| 0x011074 | 305 | ENEMY_NAME_305 | Scarlet Defender | スカーレットガーダー |
| 0x011075 | 306 | ENEMY_NAME_306 | Scarlet Mage | スカーレットメイジ |
| 0x011076 | 307 | ENEMY_NAME_307 | Scarlet Warrior | スカーレットウォリアー |
| 0x011100 | 128 | ENEMY_NAME_128 | Forest Goblin | フォレストゴブリン |
| 0x011101 | 129 | ENEMY_NAME_129 | Forest Goblin Fighter | フォレストゴブリンファイター |
| 0x011102 | 130 | ENEMY_NAME_130 | Sling Forest Goblin | スリングフォレストゴブリン |
| 0x011110 | 131 | ENEMY_NAME_131 | Redcap | レッドキャップ |
| 0x011111 | 132 | ENEMY_NAME_132 | Redcap Fighter | レッドキャップファイター |
| 0x011112 | 133 | ENEMY_NAME_133 | Sling Redcap | スリングレッドキャップ |
| 0x011120 | 134 | ENEMY_NAME_134 | Alchemized Goblin | ゴブリンアルケミー |
| 0x011121 | 116 | ENEMY_NAME_116 | Alchemized Goblin Fighter | ゴブリンアルケミーファイター |
| 0x011122 | 169 | ENEMY_NAME_169 | Alchemized Sling Goblin | スリングゴブリンアルケミー |
| 0x011123 | 168 | ENEMY_NAME_168 | Damned Goblin | ダムドゴブリン |
| 0x011124 | 167 | ENEMY_NAME_167 | Damned Sling Goblin | ダムドスリングゴブリン |
| 0x011125 | 166 | ENEMY_NAME_166 | Damned Goblin Fighter | ダムドゴブリンファイター |
| 0x011130 | 165 | ENEMY_NAME_165 | Shadow Goblin | シャドーゴブリン |
| 0x011131 | 164 | ENEMY_NAME_164 | Shadow Goblin Fighter | シャドーゴブリンファイター |
| 0x011132 | 163 | ENEMY_NAME_163 | Shadow Sling Goblin | スリングシャドーゴブリン |
| 0x011140 | 162 | ENEMY_NAME_162 | Goblin King | ゴブリンキング |
| 0x011150 | 161 | ENEMY_NAME_161 | Goblin Bomber | ゴブリンボマー |
| 0x011160 | 160 | ENEMY_NAME_160 | Shadow Goblin Leader | シャドーゴブリンリーダー |
| 0x011200 | 159 | ENEMY_NAME_159 | Killer Bee | キラービー |
| 0x011210 | 235 | ENEMY_NAME_235 | Moth | モス |
| 0x011211 | 235 | ENEMY_NAME_235 | Moth | モス |
| 0x011300 | 237 | ENEMY_NAME_237 | Mandragora | マンドラゴラ |
| 0x011301 | 237 | ENEMY_NAME_237 | Mandragora | マンドラゴラ |
| 0x011400 | 249 | ENEMY_NAME_249 | Maneater | マンイーター |
| 0x011500 | 201 | ENEMY_NAME_201 | Foot-Biter | フットバイター |
| 0x015000 | 70 | ENEMY_NAME_70 | Cyclops | サイクロプス |
| 0x015001 | 70 | ENEMY_NAME_70 | Cyclops | サイクロプス |
| 0x015002 | 76 | ENEMY_NAME_76 | Armored Cyclops | アーマーサイクロプス |
| 0x015003 | 76 | ENEMY_NAME_76 | Armored Cyclops | アーマーサイクロプス |
| 0x015010 | 239 | ENEMY_NAME_239 | Gorecyclops | ゴアサイクロプス |
| 0x015012 | 240 | ENEMY_NAME_240 | Infected Gorecyclops | 侵食ゴアサイクロプス |
| 0x015017 | 241 | ENEMY_NAME_241 | Severely Infected Gorecyclops | 狂侵ゴアサイクロプス |
| 0x015020 | 75 | ENEMY_NAME_75 | Colossus | コロッサス |
| 0x015030 | 74 | ENEMY_NAME_74 | Grand Ent | グランエント |
| 0x015031 | 73 | ENEMY_NAME_73 | Ent | エント |
| 0x015032 | 280 | ENEMY_NAME_280 | Phindymian Ent | フィンダーエント |
| 0x015040 | 72 | ENEMY_NAME_72 | Troll | トロール |
| 0x015041 | 71 | ENEMY_NAME_71 | Mole Troll | モルトロール |
| 0x015100 | 83 | ENEMY_NAME_83 | Golem | ゴーレム |
| 0x015102 | 82 | ENEMY_NAME_82 | Goliath | ゴリアテ |
| 0x015103 | 81 | ENEMY_NAME_81 | Damned Golem | ダムドゴーレム |
| 0x015104 | 80 | ENEMY_NAME_80 | Geo Golem | ジオゴーレム |
| 0x015200 | 79 | ENEMY_NAME_79 | Chimera | キメラ |
| 0x015201 | 244 | ENEMY_NAME_244 | Gorechimera | ゴアキメラ |
| 0x015202 | 78 | ENEMY_NAME_78 | White Chimera | ホワイトキメラ |
| 0x015203 | 77 | ENEMY_NAME_77 | Shadow Chimera | シャドーキメラ |
| 0x015210 | 242 | ENEMY_NAME_242 | Manticore | マンティコア |
| 0x015300 | 84 | ENEMY_NAME_84 | Griffin | グリフィン |
| 0x015301 | 85 | ENEMY_NAME_85 | Cockatrice | コカトリス |
| 0x015302 | 89 | ENEMY_NAME_89 | Sphinx | スフィンクス |
| 0x015303 | 88 | ENEMY_NAME_88 | Black Griffin | ブラックグリフィン |
| 0x015304 | 87 | ENEMY_NAME_87 | Alchemized Griffin | グリフィンアルケミー |
| 0x015305 | 86 | ENEMY_NAME_86 | Nightmare | ナイトメア |
| 0x015306 | 246 | ENEMY_NAME_246 | Infected Griffin | 侵食グリフィン |
| 0x015310 | 245 | ENEMY_NAME_245 | Severely Infected Griffin | 狂侵グリフィン |
| 0x015320 | 281 | ENEMY_NAME_281 | White Griffin | ホワイトグリフィン |
| 0x015321 | 282 | ENEMY_NAME_282 | Bifrest | ビフレスト |
| 0x015410 | 94 | ENEMY_NAME_94 | Crystal Eye | クリスタルアイ |
| 0x015411 | 93 | ENEMY_NAME_93 | Ruby Eye | ルビーアイ |
| 0x015412 | 92 | ENEMY_NAME_92 | Lapis Eye | ラピスアイ |
| 0x015413 | 91 | ENEMY_NAME_91 | Emerald Eye | エメラルドアイ |
| 0x015420 | 90 | ENEMY_NAME_90 | Alchemy Eye | アルケミーアイ |
| 0x015500 | 98 | ENEMY_NAME_98 | Ogre | オーガ |
| 0x015502 | 97 | ENEMY_NAME_97 | Dread Ape | ドレッドエイプ |
| 0x015503 | 96 | ENEMY_NAME_96 | Ghoul | グール |
| 0x015504 | 95 | ENEMY_NAME_95 | Brute Ape | ブルトエイプ |
| 0x015505 | 170 | ENEMY_NAME_170 | Silver Roar | シルバーロア |
| 0x015506 | 250 | ENEMY_NAME_250 | Spineback | スパインバック |
| 0x015507 | 309 | ENEMY_NAME_309 | Little Spine | リトルスパイン |
| 0x015600 | 101 | ENEMY_NAME_101 | Wight | ワイト |
| 0x015604 | 100 | ENEMY_NAME_100 | Witch | ウィッチ |
| 0x015605 | 99 | ENEMY_NAME_99 | Empress Ghost | エンプレスゴースト |
| 0x015610 | 251 | ENEMY_NAME_251 | Medusa | メドゥーサ |
| 0x015620 | 252 | ENEMY_NAME_252 | Ghost | ゴースト |
| 0x015700 | 27 | ENEMY_NAME_27 | Drake | ドレイク |
| 0x015701 | 26 | ENEMY_NAME_26 | Wyrm | ウィルム |
| 0x015706 | 253 | ENEMY_NAME_253 | Cursed Dragon | カースドラゴン |
| 0x015707 | 25 | ENEMY_NAME_25 | Lindwurm | リンドブルム |
| 0x015708 | 24 | ENEMY_NAME_24 | Angules | アングルス |
| 0x015709 | 23 | ENEMY_NAME_23 | Behemoth | ベヘモット |
| 0x015710 | 22 | ENEMY_NAME_22 | Mist Drake | ミストドレイク |
| 0x015711 | 21 | ENEMY_NAME_21 | Mist Wyrm | ミストウィルム |
| 0x015712 | 254 | ENEMY_NAME_254 | Infected Behemoth | 侵食ベヘモット |
| 0x015717 | 255 | ENEMY_NAME_255 | Severely Infected Behemoth | 狂侵ベヘモット |
| 0x015720 | 258 | ENEMY_NAME_258 | Tarasque | タラスク |
| 0x015721 | 286 | ENEMY_NAME_286 | Wisened Tarasque | アドタラスク |
| 0x015800 | 15 | ENEMY_NAME_15 | Orc Soldier | オークソルジャー |
| 0x015801 | 155 | ENEMY_NAME_155 | Orc Aimer | オークエイマー |
| 0x015802 | 156 | ENEMY_NAME_156 | Orc Banger | オークバンガー |
| 0x015810 | 14 | ENEMY_NAME_14 | Orc Battler | オークバトラー |
| 0x015811 | 157 | ENEMY_NAME_157 | Orc Bringer | オークブリンガー |
| 0x015812 | 158 | ENEMY_NAME_158 | Orc Trooper | オークトルーパー |
| 0x015813 | 257 | ENEMY_NAME_257 | Infected Orc Soldier | 侵食オークソルジャー |
| 0x015814 | 284 | ENEMY_NAME_284 | Infected Orc Aimer | 侵食オークエイマー |
| 0x015815 | 285 | ENEMY_NAME_285 | Infected Orc Banger | 侵食オークバンガー |
| 0x015820 | 13 | ENEMY_NAME_13 | Captain Orc | キャプテンオーク |
| 0x015830 | 12 | ENEMY_NAME_12 | General Orc | ジェネラルオーク |
| 0x015840 | 11 | ENEMY_NAME_11 | Mogok | モゴック |
| 0x015850 | 10 | ENEMY_NAME_10 | Gigant Machina | ギガン・マキナ |
| 0x015851 | 259 | ENEMY_NAME_259 | Frost Machina | フロスト・マキナ |
| 0x015900 | 260 | ENEMY_NAME_260 | Grigori | グリゴリ |
| 0x015910 | 261 | ENEMY_NAME_261 | Severely Infected Demon | 狂侵デーモン |
| 0x015920 | 287 | ENEMY_NAME_287 | Bearded Grigori | グリゴリベアード |
| 0x018000 | 114 | ENEMY_NAME_114 | Rabbit | ウサギ |
| 0x018200 | 113 | ENEMY_NAME_113 | Buck | 雄ジカ |
| 0x018201 | 112 | ENEMY_NAME_112 | Doe | 雌ジカ |
| 0x018300 | 111 | ENEMY_NAME_111 | Ox | 牛 |
| 0x018401 | 110 | ENEMY_NAME_110 | Giant Rat | オオネズミ |
| 0x018600 | 109 | ENEMY_NAME_109 | Boar | 野ブタ |
| 0x018601 | 108 | ENEMY_NAME_108 | Pig | ブタ |
| 0x018602 | 172 | ENEMY_NAME_172 | Piglet | 子ブタ |
| 0x018603 | 108 | ENEMY_NAME_108 | Pig | ブタ |
| 0x018604 | 172 | ENEMY_NAME_172 | Piglet | 子ブタ |
| 0x018800 | 107 | ENEMY_NAME_107 | Spider | カブトグモ |
| 0x019000 | 264 | ENEMY_NAME_264 | Chicken | ニワトリ |
| 0x019001 | 264 | ENEMY_NAME_264 | Chicken | ニワトリ |
| 0x019100 | 266 | ENEMY_NAME_266 | Goat | ヤギ |
| 0x019200 | 267 | ENEMY_NAME_267 | Frog | カエル |
| 0x019201 | 267 | ENEMY_NAME_267 | Frog | カエル |
| 0x019300 | 269 | ENEMY_NAME_269 | Wild Boar | ワイルド・ボア |
| 0x019301 | 269 | ENEMY_NAME_269 | Wild Boar | ワイルド・ボア |
| 0x020402 | 106 | ENEMY_NAME_106 | Zuhl | ズール |
| 0x020403 | 271 | ENEMY_NAME_271 | Altered Zuhl | アルタード・ズール |
| 0x020500 | 105 | ENEMY_NAME_105 | Diamantes | ディアマンテス |
| 0x020601 | 272 | ENEMY_NAME_272 | Scourge | スカージ |
| 0x020700 | 274 | ENEMY_NAME_274 | Black Knight | 黒騎士 |
| 0x021000 | 104 | ENEMY_NAME_104 | The White Dragon | 白竜 |
| 0x021001 | 103 | ENEMY_NAME_103 | Elder Dragon | エルダードラゴン |
| 0x021002 | 102 | ENEMY_NAME_102 | Golgorran | ゴルゴラン |
| 0x021003 | 275 | ENEMY_NAME_275 | Phantasmic Great Dragon | 淀みし大竜力 |
| 0x022000 | 276 | ENEMY_NAME_276 | Spirit Dragon Willmia | 精霊竜ウィルミア |
| 0x030100 | 174 | ENEMY_NAME_174 | Unspeakable Meat | 謎の肉塊 |
| 0x030101 | 173 | ENEMY_NAME_173 | Giant Unspeakable Meat | 巨大な謎の肉塊 |
| 0x030104 | 310 | ENEMY_NAME_310 | 祈りの竜晶 | 祈りの竜晶 |
| 0x030105 | 311 | ENEMY_NAME_311 | うめきの竜晶 | うめきの竜晶 |
| 0x070041 | 75 | ENEMY_NAME_75 | Colossus | コロッサス |
| 0x070042 | 75 | ENEMY_NAME_75 | Colossus | コロッサス |
| 0x070050 | 239 | ENEMY_NAME_239 | Gorecyclops | ゴアサイクロプス |
| 0x070051 | 239 | ENEMY_NAME_239 | Gorecyclops | ゴアサイクロプス |
| 0x070200 | 96 | ENEMY_NAME_96 | Ghoul | グール |
| 0x070210 | 250 | ENEMY_NAME_250 | Spineback | スパインバック |
| 0x070211 | 250 | ENEMY_NAME_250 | Spineback | スパインバック |
| 0x070410 | 71 | ENEMY_NAME_71 | Mole Troll | モルトロール |
| 0x070510 | 74 | ENEMY_NAME_74 | Grand Ent | グランエント |
| 0x070520 | 280 | ENEMY_NAME_280 | Phindymian Ent | フィンダーエント |
| 0x070600 | 84 | ENEMY_NAME_84 | Griffin | グリフィン |
| 0x070610 | 88 | ENEMY_NAME_88 | Black Griffin | ブラックグリフィン |
| 0x070620 | 281 | ENEMY_NAME_281 | White Griffin | ホワイトグリフィン |
| 0x070640 | 282 | ENEMY_NAME_282 | Bifrest | ビフレスト |
| 0x070641 | 282 | ENEMY_NAME_282 | Bifrest | ビフレスト |
| 0x070700 | 89 | ENEMY_NAME_89 | Sphinx | スフィンクス |
| 0x070800 | 79 | ENEMY_NAME_79 | Chimera | キメラ |
| 0x070810 | 78 | ENEMY_NAME_78 | White Chimera | ホワイトキメラ |
| 0x070820 | 244 | ENEMY_NAME_244 | Gorechimera | ゴアキメラ |
| 0x070830 | 242 | ENEMY_NAME_242 | Manticore | マンティコア |
| 0x070900 | 27 | ENEMY_NAME_27 | Drake | ドレイク |
| 0x070910 | 26 | ENEMY_NAME_26 | Wyrm | ウィルム |
| 0x070920 | 24 | ENEMY_NAME_24 | Angules | アングルス |
| 0x070930 | 23 | ENEMY_NAME_23 | Behemoth | ベヘモット |
| 0x070940 | 25 | ENEMY_NAME_25 | Lindwurm | リンドブルム |
| 0x071100 | 103 | ENEMY_NAME_103 | Elder Dragon | エルダードラゴン |
| 0x071300 | 106 | ENEMY_NAME_106 | Zuhl | ズール |
| 0x071310 | 272 | ENEMY_NAME_272 | Scourge | スカージ |
| 0x075120 | 37 | ENEMY_NAME_37 | Skeleton Mage | スケルトンメイジ |
| 0x075121 | 37 | ENEMY_NAME_37 | Skeleton Mage | スケルトンメイジ |
| 0x075130 | 36 | ENEMY_NAME_36 | Skeleton Sorcerer | スケルトンソーサラー |
| 0x075131 | 36 | ENEMY_NAME_36 | Skeleton Sorcerer | スケルトンソーサラー |
| 0x080000 | 103 | ENEMY_NAME_103 | Elder Dragon | エルダードラゴン |
| 0x080100 | 102 | ENEMY_NAME_102 | Golgorran | ゴルゴラン |
| 0x080200 | 74 | ENEMY_NAME_74 | Grand Ent | グランエント |
| 0x080300 | 106 | ENEMY_NAME_106 | Zuhl | ズール |
| 0x080400 | 276 | ENEMY_NAME_276 | Spirit Dragon Willmia | 精霊竜ウィルミア |
| 0x080500 | 313 | ENEMY_NAME_313 | Black Knight Phantom | 黒騎士・幻影 |
| 0x080501 | 274 | ENEMY_NAME_274 | Black Knight | 黒騎士 |
| 0x080502 | 274 | ENEMY_NAME_274 | Black Knight | 黒騎士 |
| 0x080600 | 286 | ENEMY_NAME_286 | Wisened Tarasque | アドタラスク |
| 0x085000 | 15 | ENEMY_NAME_15 | Orc Soldier | オークソルジャー |
| 0x085001 | 15 | ENEMY_NAME_15 | Orc Soldier | オークソルジャー |
| 0x085002 | 15 | ENEMY_NAME_15 | Orc Soldier | オークソルジャー |
| 0x085003 | 15 | ENEMY_NAME_15 | Orc Soldier | オークソルジャー |
| 0x085004 | 13 | ENEMY_NAME_13 | Captain Orc | キャプテンオーク |
| 0x085009 | 298 | ENEMY_NAME_298 | Goblin Orc | オークに進化したゴブリン |
| 0x085010 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x085011 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x085012 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x085013 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x085014 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x085015 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x085016 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x085017 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x085018 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x085019 | 2 | ENEMY_NAME_2 | Goblin Fighter | ゴブリンファイター |
| 0x085110 | 70 | ENEMY_NAME_70 | Cyclops | サイクロプス |
| 0x085111 | 70 | ENEMY_NAME_70 | Cyclops | サイクロプス |
| 0x085112 | 70 | ENEMY_NAME_70 | Cyclops | サイクロプス |
| 0x085113 | 70 | ENEMY_NAME_70 | Cyclops | サイクロプス |
| 0x085114 | 70 | ENEMY_NAME_70 | Cyclops | サイクロプス |
| 0x100104 | 274 | ENEMY_NAME_274 | Black Knight | 黒騎士 |
| 0x100105 | 276 | ENEMY_NAME_276 | Spirit Dragon Willmia | 精霊竜ウィルミア |

## Enemy group names

The enemy groups of `game_common/param/enemy_group.emg` (rEnemyGroup): `mMsgIndex` is the index of the group's name in `ui/gui_cmn/ui/00_message/enemy/enemy_name.gmd`; *members* counts the enemy ids in `mEmList`. A name belongs to a group, so every enemy id of a group shares it ([enemy names](enemies.md)). 292 ids; 292 with a name, 291 with the Japanese.

| Group id | Key | Members | Name (EN) | Name (JP) |
| --- | --- | --- | --- | --- |
| 1 | ENEMY_NAME_1 | 1 | Goblin | ゴブリン |
| 2 | ENEMY_NAME_2 | 11 | Goblin Fighter | ゴブリンファイター |
| 3 | ENEMY_NAME_3 | 1 | Shield Goblin | シールドゴブリン |
| 4 | ENEMY_NAME_4 | 2 | Sling Goblin | スリングゴブリン |
| 5 | ENEMY_NAME_5 | 1 | Goblin Leader | ゴブリンリーダー |
| 6 | ENEMY_NAME_6 | 1 | Hobgoblin | ホブゴブリン |
| 7 | ENEMY_NAME_7 | 1 | Hobgoblin Fighter | ホブゴブリンファイター |
| 8 | ENEMY_NAME_8 | 2 | Sling Hobgoblin | スリングホブゴブリン |
| 9 | ENEMY_NAME_9 | 1 | Hobgoblin Leader | ホブゴブリンリーダー |
| 10 | ENEMY_NAME_10 | 1 | Gigant Machina | ギガン・マキナ |
| 11 | ENEMY_NAME_11 | 1 | Mogok | モゴック |
| 12 | ENEMY_NAME_12 | 1 | General Orc | ジェネラルオーク |
| 13 | ENEMY_NAME_13 | 2 | Captain Orc | キャプテンオーク |
| 14 | ENEMY_NAME_14 | 1 | Orc Battler | オークバトラー |
| 15 | ENEMY_NAME_15 | 5 | Orc Soldier | オークソルジャー |
| 16 | ENEMY_NAME_16 | 1 | Slime | スライム |
| 17 | ENEMY_NAME_17 | 1 | Deep Slime | ディープスライム |
| 18 | ENEMY_NAME_18 | 1 | Blob | ブロブ |
| 19 | ENEMY_NAME_19 | 1 | Glutton Ooze | グラトンウーズ |
| 20 | ENEMY_NAME_20 | 1 | Ooze | ウーズ |
| 21 | ENEMY_NAME_21 | 1 | Mist Wyrm | ミストウィルム |
| 22 | ENEMY_NAME_22 | 1 | Mist Drake | ミストドレイク |
| 23 | ENEMY_NAME_23 | 2 | Behemoth | ベヘモット |
| 24 | ENEMY_NAME_24 | 2 | Angules | アングルス |
| 25 | ENEMY_NAME_25 | 2 | Lindwurm | リンドブルム |
| 26 | ENEMY_NAME_26 | 2 | Wyrm | ウィルム |
| 27 | ENEMY_NAME_27 | 2 | Drake | ドレイク |
| 180 | ENEMY_NAME_180 | 1 | Damned Wolf | ダムドウルフ |
| 28 | ENEMY_NAME_28 | 1 | Alchemized Wolf | ウルフアルケミー |
| 29 | ENEMY_NAME_29 | 1 | Shadow Wolf | シャドーウルフ |
| 30 | ENEMY_NAME_30 | 1 | Grimwarg | グリムワーグ |
| 31 | ENEMY_NAME_31 | 1 | Direwolf | ダイアウルフ |
| 32 | ENEMY_NAME_32 | 1 | Wolf | オオカミ |
| 33 | ENEMY_NAME_33 | 1 | Alchemized Skeleton | スケルトンアルケミー |
| 34 | ENEMY_NAME_34 | 1 | Ghost Mail | ゴーストメイル |
| 35 | ENEMY_NAME_35 | 1 | Death Knight | デスナイト |
| 36 | ENEMY_NAME_36 | 3 | Skeleton Sorcerer | スケルトンソーサラー |
| 37 | ENEMY_NAME_37 | 3 | Skeleton Mage | スケルトンメイジ |
| 38 | ENEMY_NAME_38 | 1 | Skeleton Warrior | スケルトンウォリアー |
| 39 | ENEMY_NAME_39 | 1 | Skeleton Knight | スケルトンナイト |
| 40 | ENEMY_NAME_40 | 1 | Skeleton | スケルトン |
| 41 | ENEMY_NAME_41 | 1 | Blue Newt | ブルーニュート |
| 42 | ENEMY_NAME_42 | 1 | Rock Saurian | ロックリザード |
| 43 | ENEMY_NAME_43 | 1 | Giant Sulfur Saurian | ラージサルファー |
| 44 | ENEMY_NAME_44 | 1 | Sulfur Saurian | サルファーリザード |
| 45 | ENEMY_NAME_45 | 1 | Giant Saurian | ラージリザード |
| 46 | ENEMY_NAME_46 | 1 | Saurian | リザードマン |
| 47 | ENEMY_NAME_47 | 1 | Frost Corpse Torturer | コープストーチャー・フロスト |
| 48 | ENEMY_NAME_48 | 1 | Frost Corpse Punisher | コープスパニッシャー・フロスト |
| 49 | ENEMY_NAME_49 | 1 | Sludgeman | スラッジマン |
| 50 | ENEMY_NAME_50 | 1 | Mudman | マッドマン |
| 51 | ENEMY_NAME_51 | 1 | Warrior Undead | ウォリアーアンデッド |
| 52 | ENEMY_NAME_52 | 1 | Sword Undead | ソードアンデッド |
| 53 | ENEMY_NAME_53 | 1 | Stout Undead | ファットアンデッド |
| 54 | ENEMY_NAME_54 | 2 | Undead | アンデッド |
| 55 | ENEMY_NAME_55 | 1 | Shadow Harpy | シャドーハーピー |
| 56 | ENEMY_NAME_56 | 1 | Alchemized Harpy | ハーピーアルケミー |
| 57 | ENEMY_NAME_57 | 1 | Snow Harpy | スノーハーピー |
| 58 | ENEMY_NAME_58 | 1 | Harpy | ハーピー |
| 59 | ENEMY_NAME_59 | 0 | Mist Alchemist | ミストアルケミスト |
| 60 | ENEMY_NAME_60 | 1 | Mist Warrior | ミストウォリアー |
| 61 | ENEMY_NAME_61 | 1 | Mist Sorcerer | ミストソーサラー |
| 62 | ENEMY_NAME_62 | 1 | Mist Priest | ミストプリースト |
| 63 | ENEMY_NAME_63 | 1 | Mist Hunter | ミストハンター |
| 64 | ENEMY_NAME_64 | 1 | Mist Fighter | ミストファイター |
| 65 | ENEMY_NAME_65 | 1 | Mergan Seeker | メルガンシーカー |
| 66 | ENEMY_NAME_66 | 1 | Banded Fighter | バンデッドファイター |
| 67 | ENEMY_NAME_67 | 1 | Rogue Fighter | ローグファイター |
| 68 | ENEMY_NAME_68 | 1 | Leech | リーチ |
| 69 | ENEMY_NAME_69 | 1 | Worm | ワーム |
| 70 | ENEMY_NAME_70 | 7 | Cyclops | サイクロプス |
| 71 | ENEMY_NAME_71 | 2 | Mole Troll | モルトロール |
| 72 | ENEMY_NAME_72 | 1 | Troll | トロール |
| 73 | ENEMY_NAME_73 | 1 | Ent | エント |
| 74 | ENEMY_NAME_74 | 3 | Grand Ent | グランエント |
| 75 | ENEMY_NAME_75 | 3 | Colossus | コロッサス |
| 76 | ENEMY_NAME_76 | 2 | Armored Cyclops | アーマーサイクロプス |
| 77 | ENEMY_NAME_77 | 1 | Shadow Chimera | シャドーキメラ |
| 78 | ENEMY_NAME_78 | 2 | White Chimera | ホワイトキメラ |
| 79 | ENEMY_NAME_79 | 2 | Chimera | キメラ |
| 80 | ENEMY_NAME_80 | 1 | Geo Golem | ジオゴーレム |
| 81 | ENEMY_NAME_81 | 1 | Damned Golem | ダムドゴーレム |
| 82 | ENEMY_NAME_82 | 1 | Goliath | ゴリアテ |
| 83 | ENEMY_NAME_83 | 1 | Golem | ゴーレム |
| 84 | ENEMY_NAME_84 | 2 | Griffin | グリフィン |
| 85 | ENEMY_NAME_85 | 1 | Cockatrice | コカトリス |
| 86 | ENEMY_NAME_86 | 1 | Nightmare | ナイトメア |
| 87 | ENEMY_NAME_87 | 1 | Alchemized Griffin | グリフィンアルケミー |
| 88 | ENEMY_NAME_88 | 2 | Black Griffin | ブラックグリフィン |
| 89 | ENEMY_NAME_89 | 2 | Sphinx | スフィンクス |
| 90 | ENEMY_NAME_90 | 1 | Alchemy Eye | アルケミーアイ |
| 91 | ENEMY_NAME_91 | 1 | Emerald Eye | エメラルドアイ |
| 92 | ENEMY_NAME_92 | 1 | Lapis Eye | ラピスアイ |
| 93 | ENEMY_NAME_93 | 1 | Ruby Eye | ルビーアイ |
| 94 | ENEMY_NAME_94 | 1 | Crystal Eye | クリスタルアイ |
| 95 | ENEMY_NAME_95 | 1 | Brute Ape | ブルトエイプ |
| 96 | ENEMY_NAME_96 | 2 | Ghoul | グール |
| 97 | ENEMY_NAME_97 | 1 | Dread Ape | ドレッドエイプ |
| 98 | ENEMY_NAME_98 | 1 | Ogre | オーガ |
| 99 | ENEMY_NAME_99 | 1 | Empress Ghost | エンプレスゴースト |
| 100 | ENEMY_NAME_100 | 1 | Witch | ウィッチ |
| 101 | ENEMY_NAME_101 | 1 | Wight | ワイト |
| 102 | ENEMY_NAME_102 | 2 | Golgorran | ゴルゴラン |
| 103 | ENEMY_NAME_103 | 3 | Elder Dragon | エルダードラゴン |
| 104 | ENEMY_NAME_104 | 1 | The White Dragon | 白竜 |
| 105 | ENEMY_NAME_105 | 2 | Diamantes | ディアマンテス |
| 106 | ENEMY_NAME_106 | 3 | Zuhl | ズール |
| 107 | ENEMY_NAME_107 | 1 | Spider | カブトグモ |
| 108 | ENEMY_NAME_108 | 2 | Pig | ブタ |
| 109 | ENEMY_NAME_109 | 1 | Boar | 野ブタ |
| 110 | ENEMY_NAME_110 | 1 | Giant Rat | オオネズミ |
| 111 | ENEMY_NAME_111 | 1 | Ox | 牛 |
| 112 | ENEMY_NAME_112 | 1 | Doe | 雌ジカ |
| 113 | ENEMY_NAME_113 | 1 | Buck | 雄ジカ |
| 114 | ENEMY_NAME_114 | 1 | Rabbit | ウサギ |
| 115 | ENEMY_NAME_115 | 1 | Skull Lord | スカルロード |
| 116 | ENEMY_NAME_116 | 1 | Alchemized Goblin Fighter | ゴブリンアルケミーファイター |
| 117 | ENEMY_NAME_117 | 1 | Iris | イリス |
| 118 | ENEMY_NAME_118 | 1 | Leo | レオ |
| 119 | ENEMY_NAME_119 | 1 | Pawn Fighter | ポーンファイター |
| 120 | ENEMY_NAME_120 | 1 | Pawn Seeker | ポーンシーカー |
| 121 | ENEMY_NAME_121 | 1 | Pawn Hunter | ポーンハンター |
| 122 | ENEMY_NAME_122 | 1 | Pawn Healer | ポーンヒーラー |
| 123 | ENEMY_NAME_123 | 1 | Pawn Defender | ポーンガーダー |
| 124 | ENEMY_NAME_124 | 1 | Pawn Mage | ポーンメイジ |
| 125 | ENEMY_NAME_125 | 1 | Pawn Warrior | ポーンウォリアー |
| 126 | ENEMY_NAME_126 | 1 | Pawn Element Archer | ポーンエレメンター |
| 127 | ENEMY_NAME_127 | 0 | Pawn Alchemist | ポーンアルケミスト |
| 128 | ENEMY_NAME_128 | 1 | Forest Goblin | フォレストゴブリン |
| 129 | ENEMY_NAME_129 | 1 | Forest Goblin Fighter | フォレストゴブリンファイター |
| 130 | ENEMY_NAME_130 | 1 | Sling Forest Goblin | スリングフォレストゴブリン |
| 131 | ENEMY_NAME_131 | 1 | Redcap | レッドキャップ |
| 132 | ENEMY_NAME_132 | 1 | Redcap Fighter | レッドキャップファイター |
| 133 | ENEMY_NAME_133 | 1 | Sling Redcap | スリングレッドキャップ |
| 134 | ENEMY_NAME_134 | 1 | Alchemized Goblin | ゴブリンアルケミー |
| 135 | ENEMY_NAME_135 | 0 | Mergan Alchemist | メルガンアルケミスト |
| 136 | ENEMY_NAME_136 | 1 | Rogue Seeker | ローグシーカー |
| 137 | ENEMY_NAME_137 | 1 | Rogue Hunter | ローグハンター |
| 138 | ENEMY_NAME_138 | 1 | Rogue Healer | ローグヒーラー |
| 139 | ENEMY_NAME_139 | 1 | Rogue Defender | ローグガーダー |
| 140 | ENEMY_NAME_140 | 1 | Rogue Mage | ローグメイジ |
| 141 | ENEMY_NAME_141 | 1 | Rogue Warrior | ローグウォリアー |
| 142 | ENEMY_NAME_142 | 1 | Banded Seeker | バンデッドシーカー |
| 143 | ENEMY_NAME_143 | 1 | Banded Hunter | バンデッドハンター |
| 144 | ENEMY_NAME_144 | 1 | Banded Healer | バンデッドヒーラー |
| 145 | ENEMY_NAME_145 | 1 | Banded Defender | バンデッドガーダー |
| 146 | ENEMY_NAME_146 | 1 | Banded Mage | バンデッドメイジ |
| 147 | ENEMY_NAME_147 | 1 | Banded Warrior | バンデッドウォリアー |
| 148 | ENEMY_NAME_148 | 1 | Mergan Hunter | メルガンハンター |
| 149 | ENEMY_NAME_149 | 1 | Mergan Healer | メルガンヒーラー |
| 150 | ENEMY_NAME_150 | 1 | Mergan Defender | メルガンガーダー |
| 151 | ENEMY_NAME_151 | 1 | Mergan Mage | メルガンメイジ |
| 152 | ENEMY_NAME_152 | 1 | Mergan Warrior | メルガンウォリアー |
| 153 | ENEMY_NAME_153 | 1 | Mergan Element Archer | メルガンエレメンター |
| 154 | ENEMY_NAME_154 | 1 | Living Armor | リビングアーマー |
| 155 | ENEMY_NAME_155 | 1 | Orc Aimer | オークエイマー |
| 156 | ENEMY_NAME_156 | 1 | Orc Banger | オークバンガー |
| 157 | ENEMY_NAME_157 | 1 | Orc Bringer | オークブリンガー |
| 158 | ENEMY_NAME_158 | 1 | Orc Trooper | オークトルーパー |
| 159 | ENEMY_NAME_159 | 1 | Killer Bee | キラービー |
| 160 | ENEMY_NAME_160 | 1 | Shadow Goblin Leader | シャドーゴブリンリーダー |
| 161 | ENEMY_NAME_161 | 1 | Goblin Bomber | ゴブリンボマー |
| 162 | ENEMY_NAME_162 | 1 | Goblin King | ゴブリンキング |
| 163 | ENEMY_NAME_163 | 1 | Shadow Sling Goblin | スリングシャドーゴブリン |
| 164 | ENEMY_NAME_164 | 1 | Shadow Goblin Fighter | シャドーゴブリンファイター |
| 165 | ENEMY_NAME_165 | 1 | Shadow Goblin | シャドーゴブリン |
| 166 | ENEMY_NAME_166 | 1 | Damned Goblin Fighter | ダムドゴブリンファイター |
| 167 | ENEMY_NAME_167 | 1 | Damned Sling Goblin | ダムドスリングゴブリン |
| 168 | ENEMY_NAME_168 | 1 | Damned Goblin | ダムドゴブリン |
| 169 | ENEMY_NAME_169 | 1 | Alchemized Sling Goblin | スリングゴブリンアルケミー |
| 170 | ENEMY_NAME_170 | 1 | Silver Roar | シルバーロア |
| 171 | ENEMY_NAME_171 | 1 | Rock Saurian Spinel | ロックリザードスピネル |
| 172 | ENEMY_NAME_172 | 2 | Piglet | 子ブタ |
| 173 | ENEMY_NAME_173 | 1 | Giant Unspeakable Meat | 巨大な謎の肉塊 |
| 174 | ENEMY_NAME_174 | 1 | Unspeakable Meat | 謎の肉塊 |
| 175 | ENEMY_NAME_175 | 1 | Mergan Fighter | メルガンファイター |
| 179 | ENEMY_NAME_179 | 1 | ??? |  |
| 292 | ENEMY_NAME_292 | 1 | Pixie | ピクシー |
| 181 | ENEMY_NAME_181 | 1 | Pixie Jabber | ピクシージャバー |
| 182 | ENEMY_NAME_182 | 1 | Infected Hobgoblin | 侵食ホブゴブリン |
| 184 | ENEMY_NAME_184 | 1 | Warg | ワーグ |
| 185 | ENEMY_NAME_185 | 1 | Infected Direwolf | 侵食ダイアウルフ |
| 186 | ENEMY_NAME_186 | 1 | Green Guardian | グリーンガーディアン |
| 187 | ENEMY_NAME_187 | 1 | Bolt Grimwarg | ボルトグリムワーグ |
| 188 | ENEMY_NAME_188 | 1 | Severely Infected Warg | 狂侵ワーグ |
| 189 | ENEMY_NAME_189 | 1 | Skeleton Brute | スケルトンブルート |
| 190 | ENEMY_NAME_190 | 1 | Flame Skeleton | スケルトン・フレイム |
| 191 | ENEMY_NAME_191 | 1 | Frost Skeleton | スケルトン・フロスト |
| 192 | ENEMY_NAME_192 | 1 | Bolt Skeleton | スケルトン・ボルト |
| 193 | ENEMY_NAME_193 | 1 | Lux Skeleton | スケルトン・ルクス |
| 194 | ENEMY_NAME_194 | 1 | Dark Skeleton | スケルトン・ダーク |
| 195 | ENEMY_NAME_195 | 1 | Flame Skeleton Brute | スケルトンブルート・フレイム |
| 196 | ENEMY_NAME_196 | 1 | Frost Skeleton Brute | スケルトンブルート・フロスト |
| 197 | ENEMY_NAME_197 | 1 | Bolt Skeleton Brute | スケルトンブルート・ボルト |
| 198 | ENEMY_NAME_198 | 1 | Lux Skeleton Brute | スケルトンブルート・ルクス |
| 199 | ENEMY_NAME_199 | 1 | Dark Skeleton Brute | スケルトンブルート・ダーク |
| 200 | ENEMY_NAME_200 | 1 | Large Newt | ラージニュート |
| 201 | ENEMY_NAME_201 | 1 | Foot-Biter | フットバイター |
| 202 | ENEMY_NAME_202 | 1 | Eliminator | エリミネーター |
| 203 | ENEMY_NAME_203 | 1 | Flame Corpse Punisher | コープスパニッシャー・フレイム |
| 204 | ENEMY_NAME_204 | 1 | Bolt Corpse Punisher | コープスパニッシャー・ボルト |
| 205 | ENEMY_NAME_205 | 1 | Lux Corpse Punisher | コープスパニッシャー・ルクス |
| 206 | ENEMY_NAME_206 | 1 | Dark Corpse Punisher | コープスパニッシャー・ダーク |
| 207 | ENEMY_NAME_207 | 1 | Flame Corpse Torturer | コープストーチャー・フレイム |
| 208 | ENEMY_NAME_208 | 1 | Bolt Corpse Torturer | コープストーチャー・ボルト |
| 209 | ENEMY_NAME_209 | 1 | Lux Corpse Torturer | コープストーチャー・ルクス |
| 210 | ENEMY_NAME_210 | 1 | Dark Corpse Torturer | コープストーチャー・ダーク |
| 211 | ENEMY_NAME_211 | 1 | Gargoyle | ガーゴイル |
| 212 | ENEMY_NAME_212 | 1 | Siren | セイレーン |
| 213 | ENEMY_NAME_213 | 1 | Stymphalídes | スチュパリデス |
| 214 | ENEMY_NAME_214 | 1 | Strix | ストリクス |
| 215 | ENEMY_NAME_215 | 1 | Infected Snow Harpy | 侵食スノーハーピー |
| 216 | ENEMY_NAME_216 | 1 | Severely Infected Stymphalídes | 狂侵スチュパリデス |
| 217 | ENEMY_NAME_217 | 2 | ヨロイムシ | ヨロイムシ |
| 219 | ENEMY_NAME_219 | 1 | Aqua Jelly | アクアジェリー |
| 220 | ENEMY_NAME_220 | 1 | Pyro Slime | パイロスライム |
| 221 | ENEMY_NAME_221 | 1 | Freezing Slime | フリージングスライム |
| 222 | ENEMY_NAME_222 | 1 | Electric Slime | エレキスライム |
| 223 | ENEMY_NAME_223 | 1 | Photon Slime | フォトンスライム |
| 224 | ENEMY_NAME_224 | 1 | Dim Slime | ディムスライム |
| 225 | ENEMY_NAME_225 | 1 | Finde Fighter | フィンドファイター |
| 226 | ENEMY_NAME_226 | 1 | Finde Seeker | フィンドシーカー |
| 227 | ENEMY_NAME_227 | 1 | Finde Hunter | フィンドハンター |
| 228 | ENEMY_NAME_228 | 1 | Finde Priest | フィンドプリースト |
| 229 | ENEMY_NAME_229 | 1 | Finde Defender | フィンドガーダー |
| 230 | ENEMY_NAME_230 | 1 | Finde Warrior | フィンドウォリアー |
| 231 | ENEMY_NAME_231 | 1 | Finde Sorcerer | フィンドソーサラー |
| 232 | ENEMY_NAME_232 | 1 | Finde Element Archer | フィンドエレメンター |
| 235 | ENEMY_NAME_235 | 2 | Moth | モス |
| 237 | ENEMY_NAME_237 | 2 | Mandragora | マンドラゴラ |
| 239 | ENEMY_NAME_239 | 3 | Gorecyclops | ゴアサイクロプス |
| 240 | ENEMY_NAME_240 | 1 | Infected Gorecyclops | 侵食ゴアサイクロプス |
| 241 | ENEMY_NAME_241 | 1 | Severely Infected Gorecyclops | 狂侵ゴアサイクロプス |
| 242 | ENEMY_NAME_242 | 2 | Manticore | マンティコア |
| 244 | ENEMY_NAME_244 | 2 | Gorechimera | ゴアキメラ |
| 245 | ENEMY_NAME_245 | 1 | Severely Infected Griffin | 狂侵グリフィン |
| 246 | ENEMY_NAME_246 | 1 | Infected Griffin | 侵食グリフィン |
| 249 | ENEMY_NAME_249 | 1 | Maneater | マンイーター |
| 250 | ENEMY_NAME_250 | 3 | Spineback | スパインバック |
| 251 | ENEMY_NAME_251 | 1 | Medusa | メドゥーサ |
| 252 | ENEMY_NAME_252 | 1 | Ghost | ゴースト |
| 253 | ENEMY_NAME_253 | 1 | Cursed Dragon | カースドラゴン |
| 254 | ENEMY_NAME_254 | 1 | Infected Behemoth | 侵食ベヘモット |
| 255 | ENEMY_NAME_255 | 1 | Severely Infected Behemoth | 狂侵ベヘモット |
| 257 | ENEMY_NAME_257 | 1 | Infected Orc Soldier | 侵食オークソルジャー |
| 258 | ENEMY_NAME_258 | 1 | Tarasque | タラスク |
| 259 | ENEMY_NAME_259 | 1 | Frost Machina | フロスト・マキナ |
| 260 | ENEMY_NAME_260 | 1 | Grigori | グリゴリ |
| 261 | ENEMY_NAME_261 | 1 | Severely Infected Demon | 狂侵デーモン |
| 264 | ENEMY_NAME_264 | 2 | Chicken | ニワトリ |
| 266 | ENEMY_NAME_266 | 1 | Goat | ヤギ |
| 267 | ENEMY_NAME_267 | 2 | Frog | カエル |
| 269 | ENEMY_NAME_269 | 2 | Wild Boar | ワイルド・ボア |
| 271 | ENEMY_NAME_271 | 1 | Altered Zuhl | アルタード・ズール |
| 272 | ENEMY_NAME_272 | 2 | Scourge | スカージ |
| 274 | ENEMY_NAME_274 | 4 | Black Knight | 黒騎士 |
| 275 | ENEMY_NAME_275 | 1 | Phantasmic Great Dragon | 淀みし大竜力 |
| 276 | ENEMY_NAME_276 | 3 | Spirit Dragon Willmia | 精霊竜ウィルミア |
| 277 | ENEMY_NAME_277 | 1 | Saurian Sage | リザードマンセージ |
| 278 | ENEMY_NAME_278 | 1 | Infected Hobgoblin Fighter | 侵食ホブゴブリンファイター |
| 279 | ENEMY_NAME_279 | 1 | Infected Sling Hobgoblin | 侵食スリングホブゴブリン |
| 280 | ENEMY_NAME_280 | 2 | Phindymian Ent | フィンダーエント |
| 281 | ENEMY_NAME_281 | 2 | White Griffin | ホワイトグリフィン |
| 282 | ENEMY_NAME_282 | 3 | Bifrest | ビフレスト |
| 284 | ENEMY_NAME_284 | 1 | Infected Orc Aimer | 侵食オークエイマー |
| 285 | ENEMY_NAME_285 | 1 | Infected Orc Banger | 侵食オークバンガー |
| 286 | ENEMY_NAME_286 | 2 | Wisened Tarasque | アドタラスク |
| 287 | ENEMY_NAME_287 | 1 | Bearded Grigori | グリゴリベアード |
| 288 | ENEMY_NAME_288 | 1 | Pixie Biff | ピクシービフ |
| 289 | ENEMY_NAME_289 | 1 | Pixie Din | ピクシーディン |
| 290 | ENEMY_NAME_290 | 1 | Pixie Pow | ピクシーポウ |
| 291 | ENEMY_NAME_291 | 3 | Severely Infected Pixie | 狂侵ピクシー |
| 294 | ENEMY_NAME_294 | 1 | High Pixie Biff | ハイピクシービフ |
| 295 | ENEMY_NAME_295 | 1 | High Pixie Zolda | ハイピクシーゾルダ |
| 296 | ENEMY_NAME_296 | 1 | High Pixie Pow | ハイピクシーポウ |
| 297 | ENEMY_NAME_297 | 1 | Pixie King | ピクシーキング |
| 298 | ENEMY_NAME_298 | 1 | Goblin Orc | オークに進化したゴブリン |
| 299 | ENEMY_NAME_299 | 1 | Acid Blob | アシッドブロブ |
| 300 | ENEMY_NAME_300 | 1 | Oil Jelly | オイルジェリー |
| 301 | ENEMY_NAME_301 | 1 | Scarlet Fighter | スカーレットファイター |
| 302 | ENEMY_NAME_302 | 1 | Scarlet Seeker | スカーレットシーカー |
| 303 | ENEMY_NAME_303 | 1 | Scarlet Hunter | スカーレットハンター |
| 304 | ENEMY_NAME_304 | 1 | Scarlet Healer | スカーレットヒーラー |
| 305 | ENEMY_NAME_305 | 1 | Scarlet Defender | スカーレットガーダー |
| 306 | ENEMY_NAME_306 | 1 | Scarlet Mage | スカーレットメイジ |
| 307 | ENEMY_NAME_307 | 1 | Scarlet Warrior | スカーレットウォリアー |
| 308 | ENEMY_NAME_308 | 1 | Giant Saurian Sage | ラージリザードセージ |
| 309 | ENEMY_NAME_309 | 1 | Little Spine | リトルスパイン |
| 310 | ENEMY_NAME_310 | 1 | 祈りの竜晶 | 祈りの竜晶 |
| 311 | ENEMY_NAME_311 | 1 | うめきの竜晶 | うめきの竜晶 |
| 312 | ENEMY_NAME_312 | 1 | Eliminator Slay | エリミネーター・スレイ |
| 313 | ENEMY_NAME_313 | 1 | Black Knight Phantom | 黒騎士・幻影 |
