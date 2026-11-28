# Stage names

!!! note "Where the text comes from"
    *Name (JP)* is the game's own Japanese text, read from the message files of an unpatched client (build 02030010 for the stage, area, spot, land, job and item names, build 01010004, [season](../glossary.md#season) 1, for the enemy, NPC and [quest](../glossary.md#quest) names; a name that a table row points at comes through that build's own copy of the table, so it is the same id's). *Name (EN)* is the text the documented client, build 02030004, carries in the same message file under the same key: a translation patch wrote it there (the community's riftcrystal DDON-Translation data, which has no licence file), so it is that client's text as it stands, not the game's. How the names resolve: [Names](index.md).

Every [stage](../glossary.md#stage) of the stage list (`base/scr/stage_list.slt`, rStageList) with its name. `mStageNo` is the number of the stage's files (`st%04d`); `mMessageId` is the index of its name in `ui/gui_cmn/ui/00_message/common/stage_list.gmd`, whose key `STAGE_NAME_<n>` carries the stage id the server uses. The area is the area stage list's (`game_common/scr/area_stage_list.ars`: stage number, area id), named by `area_list.gmd`'s `AREA_NAME_<id>`. The type is `mType`, with [ddon-extractor](../glossary.md#ddon-extractor)'s names ([DWARF](../glossary.md#dwarf) has no enum for it). 371 ids; 371 with a name, 371 with the Japanese.

| Stage number | Key | Type | Name (EN) | Name (JP) | Area | Area name (EN) | Area name (JP) |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | STAGE_NAME_1 | FIELD | Lestania | レスタニア | 1 | Hidell Plains | ハイデル平原 |
| 200 | STAGE_NAME_2 | LOBBY | The White Dragon Temple | 白竜神殿レーゼ | 1 | Hidell Plains | ハイデル平原 |
| 201 | STAGE_NAME_3 | LOBBY | Audience Chamber | 謁見の間 | 1 | Hidell Plains | ハイデル平原 |
| 202 | STAGE_NAME_4 | LOBBY | Craft Room | クラフトルーム | 1 | Hidell Plains | ハイデル平原 |
| 203 | STAGE_NAME_5 | LOBBY | Cave Harbor | 港洞 | 1 | Hidell Plains | ハイデル平原 |
| 300 | STAGE_NAME_8 | SAFE_AREA | House | 民家 | 2 | Breya Coast | ブリア海岸 |
| 301 | STAGE_NAME_9 | SAFE_AREA | House | 民家 | 1 | Hidell Plains | ハイデル平原 |
| 302 | STAGE_NAME_10 | SAFE_AREA | House | 民家 | 1 | Hidell Plains | ハイデル平原 |
| 303 | STAGE_NAME_11 | SAFE_AREA | House | 民家 | 1 | Hidell Plains | ハイデル平原 |
| 304 | STAGE_NAME_12 | SAFE_AREA | House | 民家 | 3 | Mysree Forest | ミスリウ森林 |
| 305 | STAGE_NAME_13 | SAFE_AREA | House | 民家 | 3 | Mysree Forest | ミスリウ森林 |
| 306 | STAGE_NAME_14 | SAFE_AREA | House | 民家 | 5 | Dowe Valley | ダウ渓谷 |
| 307 | STAGE_NAME_15 | SAFE_AREA | Flavell's Shop | フラベルの店 | 5 | Dowe Valley | ダウ渓谷 |
| 308 | STAGE_NAME_16 | SAFE_AREA | Lone House in the Forest | 森の一軒家 | 3 | Mysree Forest | ミスリウ森林 |
| 310 | STAGE_NAME_17 | SAFE_AREA | House | 民家 | 2 | Breya Coast | ブリア海岸 |
| 311 | STAGE_NAME_18 | SAFE_AREA | House | 民家 | 2 | Breya Coast | ブリア海岸 |
| 312 | STAGE_NAME_19 | SAFE_AREA | Pedro's General Store | ペドロ雑貨店 | 1 | Hidell Plains | ハイデル平原 |
| 313 | STAGE_NAME_20 | SAFE_AREA | Yanks' Weapon Shop | ヤンクスの武器屋 | 3 | Mysree Forest | ミスリウ森林 |
| 314 | STAGE_NAME_21 | SAFE_AREA | House | 民家 | 5 | Dowe Valley | ダウ渓谷 |
| 315 | STAGE_NAME_22 | SAFE_AREA | Ivan's Lodge | イヴァンの山小屋 | 6 | Mysree Grove | ミスリウ森林深部 |
| 321 | STAGE_NAME_23 | SAFE_AREA | Eterna's Outfitter | エテルナ装具屋 | 1 | Hidell Plains | ハイデル平原 |
| 322 | STAGE_NAME_24 | SAFE_AREA | White Deer Inn | リンウッド組合宿　白鹿亭 | 3 | Mysree Forest | ミスリウ森林 |
| 330 | STAGE_NAME_25 | SAFE_AREA | Black Grape Inn | テル組合宿　黒ブドウ亭 | 1 | Hidell Plains | ハイデル平原 |
| 331 | STAGE_NAME_26 | SAFE_AREA | Sea Dragon Inn | ローテス組合宿　海竜亭 | 2 | Breya Coast | ブリア海岸 |
| 340 | STAGE_NAME_27 | DUNGEON | Supply Store | 食糧庫 | 5 | Dowe Valley | ダウ渓谷 |
| 341 | STAGE_NAME_28 | DUNGEON | Forest Ruins Cellar | 森の廃墟地下 | 6 | Mysree Grove | ミスリウ森林深部 |
| 342 | STAGE_NAME_29 | DUNGEON | Abandoned House Cellar | 廃屋の地下室 | 1 | Hidell Plains | ハイデル平原 |
| 343 | STAGE_NAME_30 | DUNGEON | Supply Store Ruins | 廃墟の食糧庫 | 5 | Dowe Valley | ダウ渓谷 |
| 344 | STAGE_NAME_31 | DUNGEON | Wine Cellar Ruins | 崩れかけたワイン庫 | 5 | Dowe Valley | ダウ渓谷 |
| 345 | STAGE_NAME_32 | DUNGEON | Lighthouse Underground Stores | 灯台の地下倉庫 | 11 | Eastern Zandora | ザンドラ東部 |
| 350 | STAGE_NAME_33 | DUNGEON | Seaside Cellar | 海辺の地下室 | 2 | Breya Coast | ブリア海岸 |
| 351 | STAGE_NAME_34 | DUNGEON | Beach Underground Stores | 浜辺の地下保管庫 | 2 | Breya Coast | ブリア海岸 |
| 352 | STAGE_NAME_35 | DUNGEON | Underground Stores | 地下倉庫 | 5 | Dowe Valley | ダウ渓谷 |
| 353 | STAGE_NAME_36 | DUNGEON | Cell | 根の独房 | 5 | Dowe Valley | ダウ渓谷 |
| 354 | STAGE_NAME_37 | DUNGEON | Ruins Site Cellar | 遺跡の地下室 | 11 | Eastern Zandora | ザンドラ東部 |
| 355 | STAGE_NAME_38 | DUNGEON | Plains Abandoned House Cellar | 平原の廃墟地下室 | 1 | Hidell Plains | ハイデル平原 |
| 356 | STAGE_NAME_39 | DUNGEON | Ruins Cellar | 廃墟の地下室 | 8 | Betland Plains | バートランド平原 |
| 357 | STAGE_NAME_40 | DUNGEON | Dry Underground Stores | 乾いた地下倉庫 | 8 | Betland Plains | バートランド平原 |
| 358 | STAGE_NAME_41 | DUNGEON | Ruins Site Cellar | 遺跡の地下室 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 360 | STAGE_NAME_42 | SAFE_AREA | House | 民家 | 5 | Dowe Valley | ダウ渓谷 |
| 361 | STAGE_NAME_43 | SAFE_AREA | House | 民家 | 4 | Volden Mines | ボルド鉱山 |
| 362 | STAGE_NAME_44 | SAFE_AREA | House | 民家 | 4 | Volden Mines | ボルド鉱山 |
| 363 | STAGE_NAME_45 | SAFE_AREA | House | 民家 | 4 | Volden Mines | ボルド鉱山 |
| 364 | STAGE_NAME_46 | SAFE_AREA | House | 民家 | 9 | Northern Betland Plains | バートランド平原北部 |
| 365 | STAGE_NAME_47 | SAFE_AREA | Lighthouse Keeper's House | 灯台守の家 | 2 | Breya Coast | ブリア海岸 |
| 370 | STAGE_NAME_48 | SAFE_AREA | Singing Winds Inn | ジンゲン組合宿　風啼き亭 | 5 | Dowe Valley | ダウ渓谷 |
| 371 | STAGE_NAME_49 | SAFE_AREA | Raul's Arms and Armor Workshop | ラウル武具工房 | 4 | Volden Mines | ボルド鉱山 |
| 372 | STAGE_NAME_50 | SAFE_AREA | Brandon's Armor Shop | ブランドン武具店 | 9 | Northern Betland Plains | バートランド平原北部 |
| 373 | STAGE_NAME_51 | SAFE_AREA | Lone House in the Valley | 渓谷の一軒家 | 5 | Dowe Valley | ダウ渓谷 |
| 380 | STAGE_NAME_52 | SAFE_AREA | Red Crystal Inn | キノザ組合宿　紅水晶亭 | 4 | Volden Mines | ボルド鉱山 |
| 381 | STAGE_NAME_53 | SAFE_AREA | Sleeping Wolf Inn | ドラワン組合宿　眠り狼亭 | 9 | Northern Betland Plains | バートランド平原北部 |
| 600 | STAGE_NAME_54 | SAFE_AREA | Casey's General Store | ケイシーの雑貨店 | 11 | Eastern Zandora | ザンドラ東部 |
| 601 | STAGE_NAME_55 | SAFE_AREA | Hermit's House | 隠者の家 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 602 | STAGE_NAME_56 | SAFE_AREA | Specialist Trading Post | 術師の取引所 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 610 | STAGE_NAME_57 | SAFE_AREA | Oswald's Armor Shop | オズワルドの武具店 | 11 | Eastern Zandora | ザンドラ東部 |
| 611 | STAGE_NAME_58 | DUNGEON | Mergodan Residence | メルゴダ民の住居 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 612 | STAGE_NAME_59 | DUNGEON | Mergodan Residence | メルゴダ民の住居 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 613 | STAGE_NAME_60 | DUNGEON | Old Capital Ruins | 廃都の住居跡 | 11 | Eastern Zandora | ザンドラ東部 |
| 620 | STAGE_NAME_61 | SAFE_AREA | Golden Tankard Inn | ゾマ組合宿　金の杯亭 | 11 | Eastern Zandora | ザンドラ東部 |
| 621 | STAGE_NAME_62 | DUNGEON | An Alchemist's Home | さる錬金術師の家 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 622 | STAGE_NAME_63 | SAFE_AREA | Theodor's Alchemy Workshop | テオドール錬金工房 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 623 | STAGE_NAME_64 | DUNGEON | Elixir Refining Chamber | エリクシル精製室 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 624 | STAGE_NAME_65 | DUNGEON | Old Capital Ruins | 廃都の住居跡 | 11 | Eastern Zandora | ザンドラ東部 |
| 400 | STAGE_NAME_66 | SAFE_AREA | Gritten Fort | グリッテン砦 | 8 | Betland Plains | バートランド平原 |
| 401 | STAGE_NAME_67 | DUNGEON | Glowworm Cave | 燐光虫の洞窟 | 3 | Mysree Forest | ミスリウ森林 |
| 402 | STAGE_NAME_68 | DUNGEON | Gardnox Fortress | ガルドノック砦 | 9 | Northern Betland Plains | バートランド平原北部 |
| 403 | STAGE_NAME_69 | DUNGEON | Dreed Castle | ドリード城 | 5 | Dowe Valley | ダウ渓谷 |
| 404 | STAGE_NAME_70 | DUNGEON | Erte Deenan | エルテ・ディナン | 7 | Deenan Woods | ディナン深層林 |
| 405 | STAGE_NAME_71 | DUNGEON | Gritten Fort | グリッテン砦 | 8 | Betland Plains | バートランド平原 |
| 406 | STAGE_NAME_72 | DUNGEON | Volden Large Tunnels | ボルド大坑道 | 4 | Volden Mines | ボルド鉱山 |
| 407 | STAGE_NAME_73 | DUNGEON | Dragon's Nest | 竜の巣 | 1 | Hidell Plains | ハイデル平原 |
| 408 | STAGE_NAME_74 | DUNGEON | Temple of Purification | 禊の神殿 | 8 | Betland Plains | バートランド平原 |
| 409 | STAGE_NAME_75 | DUNGEON | The Golden Palace | 黄金宮 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 410 | STAGE_NAME_76 | DUNGEON | Mergoda Ruins: Lower Level | 亡都メルゴダ　下層 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 411 | STAGE_NAME_77 | DUNGEON | Mergoda Security District | メルゴダ護政区 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 412 | STAGE_NAME_78 | SAFE_AREA | Pawn Cathedral | ポーン郷 | 3 | Mysree Forest | ミスリウ森林 |
| 413 | STAGE_NAME_79 | DUNGEON | Ancient Place of Rituals | 古の祭祀場 | 3 | Mysree Forest | ミスリウ森林 |
| 414 | STAGE_NAME_80 | SAFE_AREA | Kinoza Mineral Springs | キノザ鉱泉 | 4 | Volden Mines | ボルド鉱山 |
| 415 | STAGE_NAME_81 | DUNGEON | Temple of Purification South Chamber | 禊の神殿　離殿 | 11 | Eastern Zandora | ザンドラ東部 |
| 416 | STAGE_NAME_82 | DUNGEON | Ancient Place of Rituals | 古の祭祀場 | 3 | Mysree Forest | ミスリウ森林 |
| 417 | STAGE_NAME_83 | DUNGEON | Gritten Fort | グリッテン砦 | 8 | Betland Plains | バートランド平原 |
| 418 | STAGE_NAME_84 | DUNGEON | Mergoda Ruins: Royal Palace Level | 亡都メルゴダ　王宮層 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 500 | STAGE_NAME_85 | DUNGEON | Hidell Catacombs | ハイデル地下霊廟 | 1 | Hidell Plains | ハイデル平原 |
| 501 | STAGE_NAME_86 | DUNGEON | Abandoned Boneyard | 廃骨場 | 5 | Dowe Valley | ダウ渓谷 |
| 502 | STAGE_NAME_87 | DUNGEON | Blocked Passage | 開かずの路 | 1 | Hidell Plains | ハイデル平原 |
| 503 | STAGE_NAME_88 | DUNGEON | Small Cave Tombs | 死者の小窟 | 1 | Hidell Plains | ハイデル平原 |
| 504 | STAGE_NAME_89 | DUNGEON | Abandoned Underground Passage | 棄てられた地下道 | 5 | Dowe Valley | ダウ渓谷 |
| 505 | STAGE_NAME_90 | DUNGEON | Catacombs | カタコンベ | 5 | Dowe Valley | ダウ渓谷 |
| 506 | STAGE_NAME_91 | DUNGEON | Betland Cemetery | バートランド墓地 | 8 | Betland Plains | バートランド平原 |
| 507 | STAGE_NAME_92 | DUNGEON | Dead Lord's Labyrinth | 死王の迷宮 | 11 | Eastern Zandora | ザンドラ東部 |
| 508 | STAGE_NAME_93 | DUNGEON | Shrine of Resentment | 怨嗟の祠 | 11 | Eastern Zandora | ザンドラ東部 |
| 509 | STAGE_NAME_94 | DUNGEON | Empty Chapel | 虚ろの小堂 | 11 | Eastern Zandora | ザンドラ東部 |
| 510 | STAGE_NAME_95 | SAFE_AREA | Hobolic Cave | ホボリック洞穴 | 4 | Volden Mines | ボルド鉱山 |
| 511 | STAGE_NAME_96 | DUNGEON | Miners' Secret Route | 採掘師の隠れ道 | 5 | Dowe Valley | ダウ渓谷 |
| 512 | STAGE_NAME_97 | DUNGEON | Forest People's Tunnel | 森民の地下道 | 7 | Deenan Woods | ディナン深層林 |
| 513 | STAGE_NAME_98 | DUNGEON | Roaring Tide Cave | 潮騒洞窟 | 2 | Breya Coast | ブリア海岸 |
| 514 | STAGE_NAME_99 | DUNGEON | Howling Wind Cave | 風鳴り洞窟 | 5 | Dowe Valley | ダウ渓谷 |
| 515 | STAGE_NAME_100 | DUNGEON | Cliff Tunnels | 断崖の坑道 | 5 | Dowe Valley | ダウ渓谷 |
| 516 | STAGE_NAME_101 | DUNGEON | Volden Narrow Tunnels | ボルド小坑道 | 4 | Volden Mines | ボルド鉱山 |
| 517 | STAGE_NAME_102 | DUNGEON | Bandit Hideout | 盗賊の隠れ家 | 4 | Volden Mines | ボルド鉱山 |
| 518 | STAGE_NAME_103 | DUNGEON | Fiend's Cavern | 悪鬼の岩窟 | 4 | Volden Mines | ボルド鉱山 |
| 519 | STAGE_NAME_104 | DUNGEON | Southern Wall Fissure | 南壁のひび | 4 | Volden Mines | ボルド鉱山 |
| 520 | STAGE_NAME_105 | SAFE_AREA | Secret Bowmaker's Home | 秘弓師の住居 | 7 | Deenan Woods | ディナン深層林 |
| 521 | STAGE_NAME_106 | DUNGEON | Le Karvas Patiro | レ・カルバス・パティーロ | 7 | Deenan Woods | ディナン深層林 |
| 522 | STAGE_NAME_107 | DUNGEON | Le Karvas Lotana | レ・カルバス・ロタナ | 7 | Deenan Woods | ディナン深層林 |
| 523 | STAGE_NAME_108 | DUNGEON | Le Karvas Salto | レ・カルバス・サルトー | 7 | Deenan Woods | ディナン深層林 |
| 524 | STAGE_NAME_109 | DUNGEON | Le Karvas Arma | レ・カルバス・アーマ | 7 | Deenan Woods | ディナン深層林 |
| 525 | STAGE_NAME_110 | DUNGEON | Dark Green Terrace | 深緑のテラス | 6 | Mysree Grove | ミスリウ森林深部 |
| 526 | STAGE_NAME_111 | DUNGEON | Sacred Spring Terrace | 霊泉のテラス | 6 | Mysree Grove | ミスリウ森林深部 |
| 527 | STAGE_NAME_112 | DUNGEON | Greenleaf Terrace | 蒼葉のテラス | 6 | Mysree Grove | ミスリウ森林深部 |
| 528 | STAGE_NAME_113 | DUNGEON | Sunset Terrace | 斜陽のテラス | 7 | Deenan Woods | ディナン深層林 |
| 529 | STAGE_NAME_114 | DUNGEON | Moonlight Terrace | 月影のテラス | 7 | Deenan Woods | ディナン深層林 |
| 530 | STAGE_NAME_115 | DUNGEON | Dreed Drainage Channels | ドリード排水路 | 5 | Dowe Valley | ダウ渓谷 |
| 531 | STAGE_NAME_116 | DUNGEON | Cesspool | 汚水溜め | 5 | Dowe Valley | ダウ渓谷 |
| 532 | STAGE_NAME_117 | DUNGEON | Underground Side Entrance | 地下通用口 | 5 | Dowe Valley | ダウ渓谷 |
| 533 | STAGE_NAME_118 | DUNGEON | Foul Water Channel | 不浄の地下水道 | 8 | Betland Plains | バートランド平原 |
| 534 | STAGE_NAME_119 | DUNGEON | North Drainage Channel | 北側排水路 | 8 | Betland Plains | バートランド平原 |
| 535 | STAGE_NAME_120 | DUNGEON | Knights' Old Route | 旧騎士団連絡路 | 8 | Betland Plains | バートランド平原 |
| 536 | STAGE_NAME_121 | DUNGEON | Balcony | 中二階 | 8 | Betland Plains | バートランド平原 |
| 537 | STAGE_NAME_122 | DUNGEON | Purified Water Section | 浄水区 | 8 | Betland Plains | バートランド平原 |
| 538 | STAGE_NAME_123 | DUNGEON | Knights' Old Storehouse | 旧騎士団資材庫 | 9 | Northern Betland Plains | バートランド平原北部 |
| 539 | STAGE_NAME_124 | DUNGEON | Lakeside Cellar | 湖岸地下室 | 8 | Betland Plains | バートランド平原 |
| 540 | STAGE_NAME_125 | DUNGEON | Fort's Old Well | 城の古井戸 | 5 | Dowe Valley | ダウ渓谷 |
| 541 | STAGE_NAME_126 | DUNGEON | Tel's Withered Well | テルの枯れ井戸 | 1 | Hidell Plains | ハイデル平原 |
| 542 | STAGE_NAME_127 | DUNGEON | Village's Abandoned Well | 村の枯れ井戸 | 5 | Dowe Valley | ダウ渓谷 |
| 543 | STAGE_NAME_128 | DUNGEON | 旧鉱泉湧き口〈128〉 | 旧鉱泉湧き口 | 4 | Volden Mines | ボルド鉱山 |
| 544 | STAGE_NAME_129 | DUNGEON | Common Waterhole | 生活用水汲み場 | 9 | Northern Betland Plains | バートランド平原北部 |
| 545 | STAGE_NAME_130 | DUNGEON | Decaying Well | 朽ちかけた井戸 | 9 | Northern Betland Plains | バートランド平原北部 |
| 546 | STAGE_NAME_131 | DUNGEON | Keening Well | 啼き井戸 | 11 | Eastern Zandora | ザンドラ東部 |
| 547 | STAGE_NAME_132 | DUNGEON | Sage's Old Well | 賢者の古井戸 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 548 | STAGE_NAME_133 | DUNGEON | Lighthouse Old Well | 灯台下の古井戸 | 2 | Breya Coast | ブリア海岸 |
| 549 | STAGE_NAME_134 | DUNGEON | Abandoned Well on Hidell Road | ハイデル街道の枯れ井戸 | 1 | Hidell Plains | ハイデル平原 |
| 550 | STAGE_NAME_135 | DUNGEON | Training Chapel | 修練の祠 | 1 | Hidell Plains | ハイデル平原 |
| 551 | STAGE_NAME_136 | DUNGEON | Valley Chapel | 渓谷の小堂 | 5 | Dowe Valley | ダウ渓谷 |
| 552 | STAGE_NAME_137 | SAFE_AREA | Mysree Grove Shrine | 標の祠　ミスリウ森林深部 | 6 | Mysree Grove | ミスリウ森林深部 |
| 553 | STAGE_NAME_138 | DUNGEON | Summit Chapel | 山頂の小堂 | 4 | Volden Mines | ボルド鉱山 |
| 554 | STAGE_NAME_139 | SAFE_AREA | Zandora Wastelands Shrine | 標の祠　ザンドラ禁域 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 560 | STAGE_NAME_140 | DUNGEON | The Rift | 異界の狭間 | 3 | Mysree Forest | ミスリウ森林 |
| 562 | STAGE_NAME_142 | DUNGEON | The Rift | 異界の狭間 | 3 | Mysree Forest | ミスリウ森林 |
| 570 | STAGE_NAME_143 | DUNGEON | The Ark | アーク |  |  |  |
| 571 | STAGE_NAME_144 | DUNGEON | The Second Ark | 第二のアーク | 8 | Betland Plains | バートランド平原 |
| 572 | STAGE_NAME_145 | DUNGEON | The Third Ark | 第三のアーク |  |  |  |
| 573 | STAGE_NAME_146 | DUNGEON | The Ark | アーク | 1 | Hidell Plains | ハイデル平原 |
| 574 | STAGE_NAME_147 | DUNGEON | The Second Ark | 第二のアーク | 8 | Betland Plains | バートランド平原 |
| 575 | STAGE_NAME_148 | DUNGEON | The Third Ark | 第三のアーク | 1 | Hidell Plains | ハイデル平原 |
| 580 | STAGE_NAME_149 | DUNGEON | Lakebottom Connecting Passage | 湖底連絡路 | 11 | Eastern Zandora | ザンドラ東部 |
| 581 | STAGE_NAME_150 | DUNGEON | War Demons' Hideout | 戦鬼の影穴 | 8 | Betland Plains | バートランド平原 |
| 582 | STAGE_NAME_151 | DUNGEON | Dreed Waterway Ruins | ドリード水路跡 | 5 | Dowe Valley | ダウ渓谷 |
| 583 | STAGE_NAME_152 | DUNGEON | Kinoza Flood Control Channel | キノザ治水路 | 4 | Volden Mines | ボルド鉱山 |
| 584 | STAGE_NAME_153 | DUNGEON | Lynwood Underground Waterway | リンウッド地下水路 | 3 | Mysree Forest | ミスリウ森林 |
| 585 | STAGE_NAME_154 | DUNGEON | Knights' Old Guardhouse | 旧騎士団詰め所 | 5 | Dowe Valley | ダウ渓谷 |
| 586 | STAGE_NAME_155 | DUNGEON | Betland Underground Passage | バートランド地下道 | 9 | Northern Betland Plains | バートランド平原北部 |
| 587 | STAGE_NAME_156 | DUNGEON | Tegor Flood Control Channel | テゴル治水路 | 9 | Northern Betland Plains | バートランド平原北部 |
| 588 | STAGE_NAME_157 | DUNGEON | Mergoda Flood Channels | メルゴダ大水網 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 589 | STAGE_NAME_158 | DUNGEON | Blue Waterway | 蒼水路 | 7 | Deenan Woods | ディナン深層林 |
| 590 | STAGE_NAME_159 | DUNGEON | Mysree Limestone Cave | ミスリウ鍾乳洞 | 3 | Mysree Forest | ミスリウ森林 |
| 591 | STAGE_NAME_160 | DUNGEON | Demon's Den | 魔獣の巣穴 | 3 | Mysree Forest | ミスリウ森林 |
| 592 | STAGE_NAME_161 | DUNGEON | Hunters' Secret Passage | 狩人の抜け穴 | 1 | Hidell Plains | ハイデル平原 |
| 700 | STAGE_NAME_162 | DUNGEON | Sacred Tree Terrace | 聖樹のテラス | 7 | Deenan Woods | ディナン深層林 |
| 701 | STAGE_NAME_163 | DUNGEON | Divine Blossom Terrace | 神花のテラス | 7 | Deenan Woods | ディナン深層林 |
| 710 | STAGE_NAME_164 | DUNGEON | Old Underground Laboratory | 旧地下実験所 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 720 | STAGE_NAME_165 | DUNGEON | Sealed Old Well | 閉ざされた古井戸 | 5 | Dowe Valley | ダウ渓谷 |
| 721 | STAGE_NAME_166 | DUNGEON | Partly-Dug Well | 掘削中の井戸 | 5 | Dowe Valley | ダウ渓谷 |
| 722 | STAGE_NAME_167 | DUNGEON | Groaning Old Well | 呻きの枯れ井戸 | 8 | Betland Plains | バートランド平原 |
| 723 | STAGE_NAME_168 | DUNGEON | Neophyte's Cellar | 術師の地下泉 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 724 | STAGE_NAME_169 | DUNGEON | Water Channel Ruins | 取水場跡 | 11 | Eastern Zandora | ザンドラ東部 |
| 725 | STAGE_NAME_170 | DUNGEON | Deep Water's Edge | 水陰の淵辺 | 7 | Deenan Woods | ディナン深層林 |
| 726 | STAGE_NAME_171 | DUNGEON | Bower Old Well | 木陰の古井戸 | 6 | Mysree Grove | ミスリウ森林深部 |
| 727 | STAGE_NAME_172 | DUNGEON | Fairy's Withered Well | 妖精の枯れ井戸 | 7 | Deenan Woods | ディナン深層林 |
| 730 | STAGE_NAME_173 | DUNGEON | Underground Crypt | 地下納骨堂 | 9 | Northern Betland Plains | バートランド平原北部 |
| 0 | STAGE_NAME_174 | DUNGEON | st0000 テストステージ〈174〉 | st0000 テストステージ |  |  |  |
| 1 | STAGE_NAME_175 | DUNGEON | st0001 裏読み検証ステージ〈175〉 | st0001 裏読み検証ステージ |  |  |  |
| 2 | STAGE_NAME_176 | DUNGEON | st0002 ランダム検証ステージ〈176〉 | st0002 ランダム検証ステージ |  |  |  |
| 3 | STAGE_NAME_177 | DUNGEON | st0003 カスタム検証ステージ〈177〉 | st0003 カスタム検証ステージ |  |  |  |
| 4 | STAGE_NAME_178 | DUNGEON | st0004 旧パーツ編集ステージ〈178〉 | st0004 旧パーツ編集ステージ |  |  |  |
| 5 | STAGE_NAME_179 | DUNGEON | st0005 旧サウンド検証部屋〈179〉 | st0005 旧サウンド検証部屋 |  |  |  |
| 6 | STAGE_NAME_180 | DUNGEON | st0006 ワールドオフセット動作確認部屋〈180〉 | st0006 ワールドオフセット動作確認部屋 |  |  |  |
| 7 | STAGE_NAME_181 | DUNGEON | st0007 効果マテリアル部屋〈181〉 | st0007 効果マテリアル部屋 |  |  |  |
| 8 | STAGE_NAME_182 | DUNGEON | st0008 ＡＩ検証部屋〈182〉 | st0008 ＡＩ検証部屋 |  |  |  |
| 9 | STAGE_NAME_183 | DUNGEON | st0009 天候検証ステージ〈183〉 | st0009 天候検証ステージ |  |  |  |
| 10 | STAGE_NAME_184 | DUNGEON | st0010 背景検証部屋〈184〉 | st0010 背景検証部屋 |  |  |  |
| 11 | STAGE_NAME_185 | DUNGEON | st0011 パーツ編集ステージ（skyあり）〈185〉 | st0011 パーツ編集ステージ（skyあり） |  |  |  |
| 12 | STAGE_NAME_186 | DUNGEON | st0012 パーツ編集ステージ（skyなし）〈186〉 | st0012 パーツ編集ステージ（skyなし） |  |  |  |
| 13 | STAGE_NAME_187 | DUNGEON | st0013 クライム検証部屋〈187〉 | st0013 クライム検証部屋 |  |  |  |
| 14 | STAGE_NAME_188 | DUNGEON | st0014 サウンド検証部屋2〈188〉 | st0014 サウンド検証部屋2 |  |  |  |
| 15 | STAGE_NAME_189 | DUNGEON | st0015 モデル基準部屋（フィールド）〈189〉 | st0015 モデル基準部屋（フィールド） |  |  |  |
| 16 | STAGE_NAME_190 | DUNGEON | st0016 モデル基準部屋（ダンジョン）〈190〉 | st0016 モデル基準部屋（ダンジョン） |  |  |  |
| 17 | STAGE_NAME_191 | DUNGEON | st0017 イベント検証部屋〈191〉 | st0017 イベント検証部屋 |  |  |  |
| 18 | STAGE_NAME_192 | DUNGEON | st0018 ＯＭ検証部屋〈192〉 | st0018 ＯＭ検証部屋 |  |  |  |
| 20 | STAGE_NAME_193 | DUNGEON | st0020 テスト部屋（松田）〈193〉 | st0020 テスト部屋（松田） |  |  |  |
| 21 | STAGE_NAME_194 | DUNGEON | st0021 テスト部屋（Ｋ２吉田）〈194〉 | st0021 テスト部屋（Ｋ２吉田） |  |  |  |
| 22 | STAGE_NAME_195 | DUNGEON | st0022 テスト部屋（Ｋ２近藤）〈195〉 | st0022 テスト部屋（Ｋ２近藤） |  |  |  |
| 23 | STAGE_NAME_196 | DUNGEON | st0023 テスト部屋（藤川）〈196〉 | st0023 テスト部屋（藤川） |  |  |  |
| 24 | STAGE_NAME_197 | DUNGEON | st0024 テスト部屋（西増）〈197〉 | st0024 テスト部屋（西増） |  |  |  |
| 25 | STAGE_NAME_198 | DUNGEON | st0025 テスト部屋（北垣内）〈198〉 | st0025 テスト部屋（北垣内） |  |  |  |
| 26 | STAGE_NAME_199 | DUNGEON | st0026 テスト部屋（向井）〈199〉 | st0026 テスト部屋（向井） |  |  |  |
| 27 | STAGE_NAME_200 | DUNGEON | st0027 テスト部屋（大宅）〈200〉 | st0027 テスト部屋（大宅） |  |  |  |
| 28 | STAGE_NAME_201 | DUNGEON | st0028 テスト部屋（浦郷）〈201〉 | st0028 テスト部屋（浦郷） |  |  |  |
| 29 | STAGE_NAME_202 | DUNGEON | st0029 テスト部屋（渡辺）〈202〉 | st0029 テスト部屋（渡辺） |  |  |  |
| 30 | STAGE_NAME_203 | DUNGEON | st0030 テスト部屋（ジュンウェイ）〈203〉 | st0030 テスト部屋（ジュンウェイ） |  |  |  |
| 31 | STAGE_NAME_204 | DUNGEON | st0031 テスト部屋（川崎）〈204〉 | st0031 テスト部屋（川崎） |  |  |  |
| 32 | STAGE_NAME_205 | DUNGEON | st0032 テスト部屋（坂本）〈205〉 | st0032 テスト部屋（坂本） |  |  |  |
| 33 | STAGE_NAME_206 | DUNGEON | st0033 テスト部屋（山本(高)）〈206〉 | st0033 テスト部屋（山本(高)） |  |  |  |
| 34 | STAGE_NAME_207 | DUNGEON | st0034 テスト部屋（坂野）〈207〉 | st0034 テスト部屋（坂野） |  |  |  |
| 35 | STAGE_NAME_208 | DUNGEON | st0035 テスト部屋（浜島）〈208〉 | st0035 テスト部屋（浜島） |  |  |  |
| 36 | STAGE_NAME_209 | DUNGEON | st0036 テスト部屋（田村）〈209〉 | st0036 テスト部屋（田村） |  |  |  |
| 37 | STAGE_NAME_210 | DUNGEON | st0037 テスト部屋（伊藤(軍曹)）〈210〉 | st0037 テスト部屋（伊藤(軍曹)） |  |  |  |
| 38 | STAGE_NAME_211 | DUNGEON | st0038 テスト部屋（品川）〈211〉 | st0038 テスト部屋（品川） |  |  |  |
| 39 | STAGE_NAME_212 | DUNGEON | st0039 テスト部屋（今野）〈212〉 | st0039 テスト部屋（今野） |  |  |  |
| 40 | STAGE_NAME_213 | DUNGEON | st0040 テスト部屋（市川）〈213〉 | st0040 テスト部屋（市川） |  |  |  |
| 41 | STAGE_NAME_214 | DUNGEON | st0041 テスト部屋（レイドボス）〈214〉 | st0041 テスト部屋（レイドボス） |  |  |  |
| 42 | STAGE_NAME_215 | DUNGEON | st0042 テスト部屋（樫本）〈215〉 | st0042 テスト部屋（樫本） |  |  |  |
| 43 | STAGE_NAME_216 | DUNGEON | st0043 テスト部屋（中谷）〈216〉 | st0043 テスト部屋（中谷） |  |  |  |
| 44 | STAGE_NAME_217 | DUNGEON | st0044 テスト部屋（馬来）〈217〉 | st0044 テスト部屋（馬来） |  |  |  |
| 45 | STAGE_NAME_218 | DUNGEON | st0045 テスト部屋（石橋）〈218〉 | st0045 テスト部屋（石橋） |  |  |  |
| 46 | STAGE_NAME_219 | DUNGEON | st0046 テスト部屋（上田）〈219〉 | st0046 テスト部屋（上田） |  |  |  |
| 50 | STAGE_NAME_220 | DUNGEON | st0050 企画検証部屋 00〈220〉 | st0050 企画検証部屋 00 |  |  |  |
| 51 | STAGE_NAME_221 | DUNGEON | st0051 企画検証部屋 01〈221〉 | st0051 企画検証部屋 01 |  |  |  |
| 52 | STAGE_NAME_222 | DUNGEON | st0052 企画検証部屋 02〈222〉 | st0052 企画検証部屋 02 |  |  |  |
| 53 | STAGE_NAME_223 | DUNGEON | st0053 企画検証部屋 03〈223〉 | st0053 企画検証部屋 03 |  |  |  |
| 54 | STAGE_NAME_224 | DUNGEON | st0054 企画検証部屋 04〈224〉 | st0054 企画検証部屋 04 |  |  |  |
| 55 | STAGE_NAME_225 | DUNGEON | st0055 企画検証部屋 05〈225〉 | st0055 企画検証部屋 05 |  |  |  |
| 56 | STAGE_NAME_226 | DUNGEON | st0056 企画検証部屋 06〈226〉 | st0056 企画検証部屋 06 |  |  |  |
| 57 | STAGE_NAME_227 | DUNGEON | st0057 企画検証部屋 07〈227〉 | st0057 企画検証部屋 07 |  |  |  |
| 58 | STAGE_NAME_228 | DUNGEON | st0058 企画検証部屋 08〈228〉 | st0058 企画検証部屋 08 |  |  |  |
| 59 | STAGE_NAME_229 | DUNGEON | st0059 企画検証部屋 09〈229〉 | st0059 企画検証部屋 09 |  |  |  |
| 101 | STAGE_NAME_230 | FIELD | Battlefield outside Gritten Fort | グリッテン砦前　戦野 | 1 | Hidell Plains | ハイデル平原 |
| 728 | STAGE_NAME_231 | DUNGEON | 旧水汲み場〈231〉 | 旧水汲み場 | 3 | Mysree Forest | ミスリウ森林 |
| 150 | STAGE_NAME_232 | NONE | ムービー再生部屋 (st0150)〈232〉 | ムービー再生部屋 (st0150) |  |  |  |
| 160 | STAGE_NAME_233 | NONE | キャラエディット部屋(st0160)〈233〉 | キャラエディット部屋(st0160) |  |  |  |
| 19 | STAGE_NAME_234 | DUNGEON | st0019 パーツダンジョン検証部屋〈234〉 | st0019 パーツダンジョン検証部屋 |  |  |  |
| 60 | STAGE_NAME_235 | DUNGEON | st0060 OM検証部屋（機能ありOM）〈235〉 | st0060 OM検証部屋（機能ありOM） |  |  |  |
| 61 | STAGE_NAME_236 | DUNGEON | st0061 OM検証部屋（機能なしOM）〈236〉 | st0061 OM検証部屋（機能なしOM） |  |  |  |
| 625 | STAGE_NAME_237 | SAFE_AREA | Mergoda Residential Area | メルゴダ居住区 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 731 | STAGE_NAME_238 | DUNGEON | Hidell Catacombs Depths | ハイデル地下霊廟　深部 | 1 | Hidell Plains | ハイデル平原 |
| 732 | STAGE_NAME_239 | DUNGEON | Hidell Catacombs Innermost Depths | ハイデル地下霊廟　最深部 | 1 | Hidell Plains | ハイデル平原 |
| 576 | STAGE_NAME_240 | DUNGEON | The Ark | アーク | 1 | Hidell Plains | ハイデル平原 |
| 62 | STAGE_NAME_241 | DUNGEON | st0062 シェーダー回収部屋１〈241〉 | st0062 シェーダー回収部屋１ |  |  |  |
| 63 | STAGE_NAME_242 | DUNGEON | st0063 シェーダー回収部屋２〈242〉 | st0063 シェーダー回収部屋２ |  |  |  |
| 64 | STAGE_NAME_243 | DUNGEON | st0064 シェーダー回収部屋３〈243〉 | st0064 シェーダー回収部屋３ |  |  |  |
| 47 | STAGE_NAME_244 | DUNGEON | st0047 テスト部屋（成田）〈244〉 | st0047 テスト部屋（成田） |  |  |  |
| 419 | STAGE_NAME_286 | DUNGEON | Ancient Place of Rituals | 古の祭祀場 | 3 | Mysree Forest | ミスリウ森林 |
| 421 | STAGE_NAME_288 | DUNGEON | Mergoda Ruins: Royal Palace Level | 亡都メルゴダ　王宮層 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 422 | STAGE_NAME_289 | DUNGEON | The Golden Palace | 黄金宮 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 702 | STAGE_NAME_290 | DUNGEON | 青静の遺跡〈290〉 | 青静の遺跡 | 7 | Deenan Woods | ディナン深層林 |
| 733 | STAGE_NAME_293 | DUNGEON | 冥き大地下墓地〈293〉 | 冥き大地下墓地 | 1 | Hidell Plains | ハイデル平原 |
| 423 | STAGE_NAME_300 | DUNGEON | Gritten Fort | グリッテン砦 | 8 | Betland Plains | バートランド平原 |
| 65 | STAGE_NAME_303 | DUNGEON | パブ用ステージ〈303〉 | パブ用ステージ |  |  |  |
| 151 | STAGE_NAME_304 | NONE | エンディング用部屋〈304〉 | エンディング用部屋 |  |  |  |
| 70 | STAGE_NAME_305 | DUNGEON | st0070 ポーンダンジョン処理計測部屋〈305〉 | st0070 ポーンダンジョン処理計測部屋 |  |  |  |
| 71 | STAGE_NAME_306 | DUNGEON | st0071 アーク処理計測部屋〈306〉 | st0071 アーク処理計測部屋 |  |  |  |
| 48 | STAGE_NAME_307 | DUNGEON | st0048 テスト部屋（矢萩）〈307〉 | st0048 テスト部屋（矢萩） |  |  |  |
| 424 | STAGE_NAME_308 | DUNGEON | Mergoda Security District | メルゴダ護政区 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 800 | STAGE_NAME_316 | DUNGEON | Infected Den | 侵食魔の巣窟 | 13 | Bloodbane Isle | 魔赤島 |
| 801 | STAGE_NAME_317 | SAFE_AREA | Expedition Garrison | 調査隊駐屯地 | 13 | Bloodbane Isle | 魔赤島 |
| 802 | STAGE_NAME_318 | DUNGEON | Cesspool of Filth | 不浄の掃き溜め | 13 | Bloodbane Isle | 魔赤島 |
| 803 | STAGE_NAME_319 | DUNGEON | Waterfall Echo Cavern | 滝鳴洞穴 | 13 | Bloodbane Isle | 魔赤島 |
| 804 | STAGE_NAME_320 | DUNGEON | Picturesque Grotto | 群像の岩屋 | 13 | Bloodbane Isle | 魔赤島 |
| 805 | STAGE_NAME_321 | DUNGEON | Infected Den Depths | 侵食魔の巣窟　奥底 | 13 | Bloodbane Isle | 魔赤島 |
| 806 | STAGE_NAME_322 | DUNGEON | Fungal Colony Caves | 菌糸の襲窟 | 13 | Bloodbane Isle | 魔赤島 |
| 820 | STAGE_NAME_329 | DUNGEON | Knights' Depot Ruins | 騎士団補給所跡 | 5 | Dowe Valley | ダウ渓谷 |
| 821 | STAGE_NAME_330 | DUNGEON | Frigid Ancient Passage | 氷気の遺路 | 13 | Bloodbane Isle | 魔赤島 |
| 822 | STAGE_NAME_331 | DUNGEON | Crypt of Murmurs | せせらぎの地下聖堂 | 13 | Bloodbane Isle | 魔赤島 |
| 823 | STAGE_NAME_332 | DUNGEON | Dreed Connecting Passage | ドリード連絡路 | 5 | Dowe Valley | ダウ渓谷 |
| 824 | STAGE_NAME_333 | DUNGEON | Moltova Ruins | モルトバ遺跡 | 2 | Breya Coast | ブリア海岸 |
| 825 | STAGE_NAME_334 | DUNGEON | Gardnox Wastewater Tunnel | ガルドノック廃水廊 | 9 | Northern Betland Plains | バートランド平原北部 |
| 110 | STAGE_NAME_335 | FIELD | Bloodbane Isle | 魔赤島 | 13 | Bloodbane Isle | 魔赤島 |
| 111 | STAGE_NAME_336 | FIELD | Bloodbane Isle Precipice | 魔赤島・絶崖 | 13 | Bloodbane Isle | 魔赤島 |
| 112 | STAGE_NAME_337 | FIELD | Bloodbane Isle Summit | 魔赤島・山頂 | 13 | Bloodbane Isle | 魔赤島 |
| 910 | STAGE_NAME_339 | SAFE_AREA | Protectors' Hut | 守り人の庵 | 14 | Elan Water Grove | エラン水林 |
| 920 | STAGE_NAME_340 | LOBBY | Morfall Centrum | モルフォール・セントラム | 16 | Morrow Forest | モロー樹林 |
| 930 | STAGE_NAME_341 | LOBBY | Dana Centrum | ダナ・セントラム | 15 | Farana Plains | ファーラナ平原 |
| 940 | STAGE_NAME_342 | DUNGEON | Leo's Hideout | レオのアジト | 5 | Dowe Valley | ダウ渓谷 |
| 210 | STAGE_NAME_347 | LOBBY | Clan Hall | クラン拠点 | 1 | Hidell Plains | ハイデル平原 |
| 211 | STAGE_NAME_348 | LOBBY | Arisen's Room | 覚者の自室 | 1 | Hidell Plains | ハイデル平原 |
| 212 | STAGE_NAME_349 | DUNGEON | Training Room | 鍛練の小部屋 | 1 | Hidell Plains | ハイデル平原 |
| 213 | STAGE_NAME_350 | LOBBY | Mayleaf's Bedroom | メイリーフの寝室 | 1 | Hidell Plains | ハイデル平原 |
| 80 | STAGE_NAME_351 | DUNGEON | st0080 40/50しがみつき段差〈351〉 | st0080 40/50しがみつき段差 |  |  |  |
| 81 | STAGE_NAME_352 | DUNGEON | st0081 40/50クライム段差〈352〉 | st0081 40/50クライム段差 |  |  |  |
| 82 | STAGE_NAME_353 | DUNGEON | st0082 40/40しがみつき円柱〈353〉 | st0082 40/40しがみつき円柱 |  |  |  |
| 83 | STAGE_NAME_354 | DUNGEON | st0083 40/40クライム円柱〈354〉 | st0083 40/40クライム円柱 |  |  |  |
| 84 | STAGE_NAME_355 | DUNGEON | st0084 50/50しがみつき中央段差〈355〉 | st0084 50/50しがみつき中央段差 |  |  |  |
| 85 | STAGE_NAME_356 | DUNGEON | st0085 60/30細長〈356〉 | st0085 60/30細長 |  |  |  |
| 86 | STAGE_NAME_357 | DUNGEON | st0086 60/30細長段差〈357〉 | st0086 60/30細長段差 |  |  |  |
| 87 | STAGE_NAME_358 | DUNGEON | st0087 10～12谷間〈358〉 | st0087 10～12谷間 |  |  |  |
| 88 | STAGE_NAME_359 | DUNGEON | st0088 二重床・スロープ〈359〉 | st0088 二重床・スロープ |  |  |  |
| 89 | STAGE_NAME_360 | DUNGEON | st0089 細長柱〈360〉 | st0089 細長柱 |  |  |  |
| 430 | STAGE_NAME_361 | DUNGEON | Vortex of Stagnation | 淀みの渦 | 8 | Betland Plains | バートランド平原 |
| 431 | STAGE_NAME_362 | DUNGEON | Vortex of Stagnation | 淀みの渦 | 8 | Betland Plains | バートランド平原 |
| 840 | STAGE_NAME_363 | DUNGEON | Pit of Screams | 叫びの竪穴 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 841 | STAGE_NAME_364 | DUNGEON | Forsaken Well | 見捨てられた井戸 | 5 | Dowe Valley | ダウ渓谷 |
| 842 | STAGE_NAME_365 | DUNGEON | Dried Well by the Tower | 小塔傍の枯れ井戸 | 13 | Bloodbane Isle | 魔赤島 |
| 860 | STAGE_NAME_366 | DUNGEON | Farana Ruins | ファーラナ遺跡 | 15 | Farana Plains | ファーラナ平原 |
| 861 | STAGE_NAME_367 | DUNGEON | 聖河の遺跡〈367〉 | 聖河の遺跡 | 15 | Farana Plains | ファーラナ平原 |
| 862 | STAGE_NAME_368 | DUNGEON | Nebula Temple | ネビュラ小神殿 | 17 | Kingal Canyon | キンガル峡谷 |
| 863 | STAGE_NAME_369 | DUNGEON | アンビュロス大遺跡 〈369〉 | アンビュロス大遺跡  | 17 | Kingal Canyon | キンガル峡谷 |
| 120 | STAGE_NAME_371 | FIELD | Farana Plains | ファーラナ平原 | 15 | Farana Plains | ファーラナ平原 |
| 121 | STAGE_NAME_372 | FIELD | Elan Water Grove | エラン水林 | 14 | Elan Water Grove | エラン水林 |
| 122 | STAGE_NAME_373 | FIELD | Kingal Canyon | キンガル峡谷 | 17 | Kingal Canyon | キンガル峡谷 |
| 123 | STAGE_NAME_374 | FIELD | Morrow Forest | モロー樹林 | 16 | Morrow Forest | モロー樹林 |
| 433 | STAGE_NAME_375 | DUNGEON | Shadolean Great Temple | シェドレアン大神殿 | 17 | Kingal Canyon | キンガル峡谷 |
| 432 | STAGE_NAME_376 | DUNGEON | Shadolean Great Temple | シェドレアン大神殿 | 17 | Kingal Canyon | キンガル峡谷 |
| 921 | STAGE_NAME_377 | LOBBY | Grindua Centrum | グリンデュア・セントラム | 17 | Kingal Canyon | キンガル峡谷 |
| 950 | STAGE_NAME_378 | DUNGEON | Sauzanel Infected Woods | サウザネル侵林 | 16 | Morrow Forest | モロー樹林 |
| 434 | STAGE_NAME_379 | DUNGEON | 聖雫の間〈379〉 | 聖雫の間 | 17 | Kingal Canyon | キンガル峡谷 |
| 435 | STAGE_NAME_380 | DUNGEON | 精霊竜のねぐら〈380〉 | 精霊竜のねぐら | 15 | Farana Plains | ファーラナ平原 |
| 436 | STAGE_NAME_381 | DUNGEON | 精霊竜のねぐら〈381〉 | 精霊竜のねぐら |  |  |  |
| 880 | STAGE_NAME_382 | DUNGEON | 始まりの洞〈382〉 | 始まりの洞 | 15 | Farana Plains | ファーラナ平原 |
| 881 | STAGE_NAME_383 | SAFE_AREA | 始まりの洞〈383〉 | 始まりの洞 | 15 | Farana Plains | ファーラナ平原 |
| 882 | STAGE_NAME_384 | SAFE_AREA | 始まりの洞　集いの間　〈384〉 | 始まりの洞　集いの間　 | 15 | Farana Plains | ファーラナ平原 |
| 883 | STAGE_NAME_385 | DUNGEON | Vegasa Corridor | ヴェイガサス回廊 | 15 | Farana Plains | ファーラナ平原 |
| 884 | STAGE_NAME_386 | DUNGEON | Valtable Hall | ヴァルテブル・ホール | 15 | Farana Plains | ファーラナ平原 |
| 885 | STAGE_NAME_387 | DUNGEON | 追憶の枝〈387〉 | 追憶の枝 | 15 | Farana Plains | ファーラナ平原 |
| 886 | STAGE_NAME_388 | DUNGEON | 懐旧の枝〈388〉 | 懐旧の枝 | 15 | Farana Plains | ファーラナ平原 |
| 887 | STAGE_NAME_389 | DUNGEON | 悔恨の枝〈389〉 | 悔恨の枝 | 15 | Farana Plains | ファーラナ平原 |
| 888 | STAGE_NAME_390 | DUNGEON | 静慮の枝〈390〉 | 静慮の枝 | 15 | Farana Plains | ファーラナ平原 |
| 901 | STAGE_NAME_397 | DUNGEON | 知恵の小塔〈397〉 | 知恵の小塔 | 15 | Farana Plains | ファーラナ平原 |
| 905 | STAGE_NAME_400 | SAFE_AREA | イヴァノスの塔〈400〉 | イヴァノスの塔 | 17 | Kingal Canyon | キンガル峡谷 |
| 911 | STAGE_NAME_401 | SAFE_AREA | Spirit Arts Hut | 武霊の庵 | 15 | Farana Plains | ファーラナ平原 |
| 912 | STAGE_NAME_402 | SAFE_AREA | 緑夜の庵〈402〉 | 緑夜の庵 | 16 | Morrow Forest | モロー樹林 |
| 951 | STAGE_NAME_403 | DUNGEON | ノーザナス侵林〈403〉 | ノーザナス侵林 | 16 | Morrow Forest | モロー樹林 |
| 952 | STAGE_NAME_404 | DUNGEON | ディプニエ大侵林〈404〉 | ディプニエ大侵林 | 16 | Morrow Forest | モロー樹林 |
| 565 | STAGE_NAME_405 | DUNGEON | The Rift's Inner Depths | 異界の狭間　深層部 | 3 | Mysree Forest | ミスリウ森林 |
| 577 | STAGE_NAME_406 | DUNGEON | The Ark's Lower Level | アーク　裏層 | 1 | Hidell Plains | ハイデル平原 |
| 807 | STAGE_NAME_408 | DUNGEON | The Tunnel across the Bridge | 橋向かいの坑道 | 13 | Bloodbane Isle | 魔赤島 |
| 808 | STAGE_NAME_409 | DUNGEON | Sunlit Underground Cave | 陽射す地下洞 | 13 | Bloodbane Isle | 魔赤島 |
| 809 | STAGE_NAME_410 | DUNGEON | Scorching Blocked Passage | 灼熱の封鎖道 | 4 | Volden Mines | ボルド鉱山 |
| 810 | STAGE_NAME_411 | SAFE_AREA | Manun Village | マヌンの集落 | 15 | Farana Plains | ファーラナ平原 |
| 812 | STAGE_NAME_413 | DUNGEON | Danandell Cave | ダナンデール洞窟 | 15 | Farana Plains | ファーラナ平原 |
| 813 | STAGE_NAME_414 | DUNGEON | Path to Morrow | モローへの小路 | 14 | Elan Water Grove | エラン水林 |
| 814 | STAGE_NAME_415 | DUNGEON | Dancing Rainbow Cave | 虹舞い洞窟 | 14 | Elan Water Grove | エラン水林 |
| 815 | STAGE_NAME_416 | DUNGEON | Jungle Limestone Caves | 密林の鍾乳洞 | 14 | Elan Water Grove | エラン水林 |
| 816 | STAGE_NAME_417 | DUNGEON | 侵鬼の洞穴〈417〉 | 侵鬼の洞穴 | 16 | Morrow Forest | モロー樹林 |
| 817 | STAGE_NAME_418 | DUNGEON | Morrow Cavern | モローケイヴァン | 16 | Morrow Forest | モロー樹林 |
| 826 | STAGE_NAME_419 | DUNGEON | ダナウィンの挑堂〈419〉 | ダナウィンの挑堂 | 15 | Farana Plains | ファーラナ平原 |
| 827 | STAGE_NAME_420 | DUNGEON | Magusas Ancient Watercourse | マグサス古水路 | 15 | Farana Plains | ファーラナ平原 |
| 829 | STAGE_NAME_422 | DUNGEON | ハディン地下古道〈422〉 | ハディン地下古道 | 17 | Kingal Canyon | キンガル峡谷 |
| 830 | STAGE_NAME_423 | DUNGEON | Ancient Underground Channels | 古き地下水網 | 10 | Zandora Wastelands | ザンドラ禁域 |
| 843 | STAGE_NAME_424 | DUNGEON | Secret Proving Ground | 秘匿の実験場 | 12 | Mergoda Ruins | 亡都メルゴダ |
| 844 | STAGE_NAME_425 | DUNGEON | Wisteria Arbor Withering Well | 藤棚の枯井戸 | 14 | Elan Water Grove | エラン水林 |
| 845 | STAGE_NAME_426 | DUNGEON | Stream Alley | 流水の小路 | 7 | Deenan Woods | ディナン深層林 |
| 850 | STAGE_NAME_427 | DUNGEON | Misty Illusion Terrace | 霧幻のテラス | 6 | Mysree Grove | ミスリウ森林深部 |
| 851 | STAGE_NAME_428 | DUNGEON | Heavenly Terrace | 飛天のテラス | 7 | Deenan Woods | ディナン深層林 |
| 865 | STAGE_NAME_429 | DUNGEON | Grinmel Ruins | グリンメル遺跡 | 17 | Kingal Canyon | キンガル峡谷 |
| 870 | STAGE_NAME_430 | DUNGEON | Ancient Burial Mound | ミスリウ古墳墓 | 3 | Mysree Forest | ミスリウ森林 |
| 871 | STAGE_NAME_431 | DUNGEON | Penitentiary | 罪人の修獄 | 8 | Betland Plains | バートランド平原 |
| 872 | STAGE_NAME_432 | DUNGEON | Mysterious Mausoleum | 幽玄の霊堂 | 11 | Eastern Zandora | ザンドラ東部 |
| 113 | STAGE_NAME_433 | FIELD | Bloodbane Isle | 魔赤島 | 13 | Bloodbane Isle | 魔赤島 |
| 913 | STAGE_NAME_434 | SAFE_AREA | ダナ族長の家〈434〉 | ダナ族長の家 | 15 | Farana Plains | ファーラナ平原 |
| 914 | STAGE_NAME_435 | SAFE_AREA | Morfall Chieftan's Home | モルフォール族長の家 | 16 | Morrow Forest | モロー樹林 |
| 66 | STAGE_NAME_437 | DUNGEON | st0066 OM検証部屋ver2.0（機能ありOM）〈437〉 | st0066 OM検証部屋ver2.0（機能ありOM） |  |  |  |
| 67 | STAGE_NAME_438 | DUNGEON | st0067 OM検証部屋ver2.0（機能なしOM）〈438〉 | st0067 OM検証部屋ver2.0（機能なしOM） |  |  |  |
| 818 | STAGE_NAME_439 | DUNGEON | Elan Quarry Cave | エラン採石洞 | 14 | Elan Water Grove | エラン水林 |
| 831 | STAGE_NAME_440 | DUNGEON | タラーテ集水路〈440〉 | タラーテ集水路 | 15 | Farana Plains | ファーラナ平原 |
| 437 | STAGE_NAME_442 | DUNGEON | Volden Large Tunnels | ボルド大坑道 | 4 | Volden Mines | ボルド鉱山 |
| 832 | STAGE_NAME_443 | DUNGEON | Gurgling Meditation Temple | 水声の瞑堂 | 13 | Bloodbane Isle | 魔赤島 |
| 114 | STAGE_NAME_444 | DUNGEON | Bloodbane Isle Summit | 魔赤島・山頂 | 13 | Bloodbane Isle | 魔赤島 |
| 960 | STAGE_NAME_446 | DUNGEON | The Foreigner's Cave | 異人の洞窟 | 1 | Hidell Plains | ハイデル平原 |
| 866 | STAGE_NAME_448 | DUNGEON | 古代地下宮〈448〉 | 古代地下宮 | 17 | Kingal Canyon | キンガル峡谷 |
| 867 | STAGE_NAME_449 | DUNGEON | The Foreigner's Remains | 異人の遺跡 | 1 | Hidell Plains | ハイデル平原 |
| 906 | STAGE_NAME_450 | DUNGEON | The Foreigner's Tower | 異人の塔 | 1 | Hidell Plains | ハイデル平原 |
| 819 | STAGE_NAME_451 | DUNGEON | 旧船頭寄合所〈451〉 | 旧船頭寄合所 | 14 | Elan Water Grove | エラン水林 |
| 438 | STAGE_NAME_452 | DUNGEON | Ancient Place of Rituals | 古の祭祀場 | 3 | Mysree Forest | ミスリウ森林 |
| 847 | STAGE_NAME_454 | DUNGEON | タラーテ集水路〈454〉 | タラーテ集水路 | 15 | Farana Plains | ファーラナ平原 |
| 439 | STAGE_NAME_455 | DUNGEON | Shadolean Great Temple | シェドレアン大神殿 | 17 | Kingal Canyon | キンガル峡谷 |
| 889 | STAGE_NAME_458 | DUNGEON | 歪みの樹冠〈458〉 | 歪みの樹冠 | 15 | Farana Plains | ファーラナ平原 |
| 124 | STAGE_NAME_459 | FIELD | Farana Plains | ファーラナ平原 | 15 | Farana Plains | ファーラナ平原 |
| 9001 | STAGE_NAME_460 | DUNGEON | クラン拠点ボードクエスト用検証部屋〈460〉 | クラン拠点ボードクエスト用検証部屋 |  |  |  |
| 907 | STAGE_NAME_469 | DUNGEON | The Foreigner's Tower | 異人の塔 | 1 | Hidell Plains | ハイデル平原 |
| 873 | STAGE_NAME_471 | DUNGEON | The Foreigner's Underground Tomb | 異人の地下墓所 | 1 | Hidell Plains | ハイデル平原 |
| 890 | STAGE_NAME_472 | DUNGEON | 始まりの洞〈472〉 | 始まりの洞 | 15 | Farana Plains | ファーラナ平原 |
