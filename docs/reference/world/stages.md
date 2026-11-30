# Stages, areas and warp points

Every [stage](../glossary.md#stage) of the client's stage list, the lands, areas and field areas above them, and the warp points, measured over the files of the [PC client](../glossary.md#pc-client), build 02030004, through [ddon-extractor](../glossary.md#ddon-extractor)'s JSON. The explanation is [Stages, travel and the area master](../../explanation/features/world.md). The tables are generated from the client's files; do not edit them by hand.

The columns, from [rStageList](../resource-classes/stage-and-map/rStageList.md) (`base/scr/stage_list.slt`): the **stage number** (`Info::mStageNo`, the number in every path, `st%04d`), the **stage id** (not a member of `rStageList::Info`, which holds `mStageNo`, `mType`, `mRecommendLevel`, `mMessageId` and `mVersion`: ddon-extractor reads it from the key of the stage's name message, `STAGE_NAME_<id>`; that it is the id [packets](../glossary.md#packet) carry, `CDataStageInfo::m_ulID`, which `cNetGameServer::convertStageNoToId` looks up in the server's stage list, is *[inferred](../glossary.md#inferred)*), the name (the list's message, English where the build has one), the **type** (`Info::mType`; its names are ddon-extractor's, since [DWARF](../glossary.md#dwarf) names no enum for it: 1 and 2 are the values `rStageList::isLobby` and `isField` test, 3 and 4 *inferred* from the extractor and `aStage::isSafeArea` and `isDungeon`), the recommended level, the [field area](../resource-classes/stage-and-map/rFieldAreaList.md) that lists the stage (*belongs* where it is in the area's `BelongStageNoList` rather than its `StageNoList`), whether the stage has its root file `scr\st%04d\etc\st%04d.sti`, and its [layout](../resource-classes/stage-and-map/rLayout.md) files under `stage/st%04d/lot/`.

## The stage numbers

- The list has 371 stages: 292 dungeons, 55 safe areas, 11 fields, 10 [lobbies](../glossary.md#lobby) and 3 of type 0 (the movie room 150, the ending room 151 and the character editor's room 160).
- The dump has 293 stage folders `stage/st%04d/`, each with its `.sti`: 292 of the listed stages and stage 102, which the list does not name; 79 listed stages have no folder, most of them rooms of the `00` group whose names mark them as test rooms (`テストステージ`, `検証部屋`).
- 289 stages have layout files under their folder, 13,074 in all; the other 574 of the 13,648 `.lot` files sit in the parts dungeons' folders (`stage/pd%03d/`).
- 22 stages are named by a field area.

By the first two of the four digits and the type (`00` is stages 0 to 99, `01` stages 100 to 199, and so on):

| First two digits | DUNGEON | FIELD | LOBBY | NONE | SAFE_AREA |
| --- | --- | --- | --- | --- | --- |
| `00` | 79 |  |  |  |  |
| `01` | 1 | 11 |  | 3 |  |
| `02` | 1 |  | 7 |  |  |
| `03` | 15 |  |  |  | 31 |
| `04` | 31 |  |  |  | 3 |
| `05` | 75 |  |  |  | 4 |
| `06` | 6 |  |  |  | 7 |
| `07` | 17 |  |  |  |  |
| `08` | 58 |  |  |  | 4 |
| `09` | 8 |  | 3 |  | 6 |
| `90` | 1 |  |  |  |  |

## Every stage

<!-- names:stages begin -->
| Stage number | Stage id | Name | Name (JP) | Type | Recommended level | Field area | `.sti` | Layout files |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 100 | 1 | [Lestania](../glossary.md#lestania) | レスタニア | `FIELD` | 0 | 1 Lestania | yes | 2153 |
| 200 | 2 | The White Dragon Temple | 白竜神殿レーゼ | `LOBBY` | 0 |  | yes | 39 |
| 201 | 3 | Audience Chamber | 謁見の間 | `LOBBY` | 0 |  | yes | 52 |
| 202 | 4 | Craft Room | クラフトルーム | `LOBBY` | 0 |  | yes | 52 |
| 203 | 5 | Cave Harbor | 港洞 | `LOBBY` | 0 |  | yes | 12 |
| 300 | 8 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 5 |
| 301 | 9 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 5 |
| 302 | 10 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 5 |
| 303 | 11 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 5 |
| 304 | 12 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 6 |
| 305 | 13 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 6 |
| 306 | 14 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 6 |
| 307 | 15 | Flavell's Shop | フラベルの店 | `SAFE_AREA` | 0 |  | yes | 8 |
| 308 | 16 | Lone House in the Forest | 森の一軒家 | `SAFE_AREA` | 0 |  | yes | 8 |
| 310 | 17 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 7 |
| 311 | 18 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 6 |
| 312 | 19 | Pedro's General Store | ペドロ雑貨店 | `SAFE_AREA` | 0 |  | yes | 7 |
| 313 | 20 | Yanks' Weapon Shop | ヤンクスの武器屋 | `SAFE_AREA` | 0 |  | yes | 7 |
| 314 | 21 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 5 |
| 315 | 22 | Ivan's Lodge | イヴァンの山小屋 | `SAFE_AREA` | 0 |  | yes | 9 |
| 321 | 23 | Eterna's Outfitter | エテルナ装具屋 | `SAFE_AREA` | 0 |  | yes | 6 |
| 322 | 24 | White Deer Inn | リンウッド組合宿　白鹿亭 | `SAFE_AREA` | 0 |  | yes | 11 |
| 330 | 25 | Black Grape Inn | テル組合宿　黒ブドウ亭 | `SAFE_AREA` | 0 |  | yes | 10 |
| 331 | 26 | Sea Dragon Inn | ローテス組合宿　海竜亭 | `SAFE_AREA` | 0 |  | yes | 10 |
| 340 | 27 | Supply Store | 食糧庫 | `DUNGEON` | 0 |  | yes | 11 |
| 341 | 28 | Forest Ruins Cellar | 森の廃墟地下 | `DUNGEON` | 35 |  | yes | 9 |
| 342 | 29 | Abandoned House Cellar | 廃屋の地下室 | `DUNGEON` | 4 |  | yes | 11 |
| 343 | 30 | Supply Store Ruins | 廃墟の食糧庫 | `DUNGEON` | 28 |  | yes | 10 |
| 344 | 31 | Wine Cellar Ruins | 崩れかけたワイン庫 | `DUNGEON` | 29 |  | yes | 10 |
| 345 | 32 | Lighthouse Underground Stores | 灯台の地下倉庫 | `DUNGEON` | 48 |  | yes | 14 |
| 350 | 33 | Seaside Cellar | 海辺の地下室 | `DUNGEON` | 14 |  | yes | 11 |
| 351 | 34 | Beach Underground Stores | 浜辺の地下保管庫 | `DUNGEON` | 19 |  | yes | 12 |
| 352 | 35 | Underground Stores | 地下倉庫 | `DUNGEON` | 0 |  | yes | 10 |
| 353 | 36 | Cell | 根の独房 | `DUNGEON` | 0 |  | yes | 9 |
| 354 | 37 | Ruins Site Cellar | 遺跡の地下室 | `DUNGEON` | 47 |  | yes | 11 |
| 355 | 38 | Plains Abandoned House Cellar | 平原の廃墟地下室 | `DUNGEON` | 14 |  | yes | 9 |
| 356 | 39 | Ruins Cellar | 廃墟の地下室 | `DUNGEON` | 37 |  | yes | 10 |
| 357 | 40 | Dry Underground Stores | 乾いた地下倉庫 | `DUNGEON` | 38 |  | yes | 13 |
| 358 | 41 | Ruins Site Cellar | 遺跡の地下室 | `DUNGEON` | 48 |  | yes | 12 |
| 360 | 42 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 6 |
| 361 | 43 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 6 |
| 362 | 44 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 7 |
| 363 | 45 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 5 |
| 364 | 46 | House | 民家 | `SAFE_AREA` | 0 |  | yes | 9 |
| 365 | 47 | Lighthouse Keeper's House | 灯台守の家 | `SAFE_AREA` | 0 |  | yes | 7 |
| 370 | 48 | Singing Winds Inn | ジンゲン組合宿　風啼き亭 | `SAFE_AREA` | 0 |  | yes | 8 |
| 371 | 49 | Raul's Arms and Armor Workshop | ラウル武具工房 | `SAFE_AREA` | 0 |  | yes | 8 |
| 372 | 50 | Brandon's Armor Shop | ブランドン武具店 | `SAFE_AREA` | 0 |  | yes | 6 |
| 373 | 51 | Lone House in the Valley | 渓谷の一軒家 | `SAFE_AREA` | 0 |  | yes | 8 |
| 380 | 52 | Red Crystal Inn | キノザ組合宿　紅水晶亭 | `SAFE_AREA` | 0 |  | yes | 10 |
| 381 | 53 | Sleeping Wolf Inn | ドラワン組合宿　眠り狼亭 | `SAFE_AREA` | 0 |  | yes | 8 |
| 600 | 54 | Casey's General Store | ケイシーの雑貨店 | `SAFE_AREA` | 0 |  | yes | 5 |
| 601 | 55 | Hermit's House | 隠者の家 | `SAFE_AREA` | 0 |  | yes | 8 |
| 602 | 56 | Specialist Trading Post | 術師の取引所 | `SAFE_AREA` | 0 | 2 Mergoda Lower Level (belongs) | yes | 6 |
| 610 | 57 | Oswald's Armor Shop | オズワルドの武具店 | `SAFE_AREA` | 0 |  | yes | 8 |
| 611 | 58 | Mergodan Residence | メルゴダ民の住居 | `DUNGEON` | 50 | 2 Mergoda Lower Level (belongs) | yes | 8 |
| 612 | 59 | Mergodan Residence | メルゴダ民の住居 | `DUNGEON` | 53 | 3 Mergoda Royal Palace Level (belongs) | yes | 8 |
| 613 | 60 | Old Capital Ruins | 廃都の住居跡 | `DUNGEON` | 47 |  | yes | 9 |
| 620 | 61 | Golden Tankard Inn | ゾマ組合宿　金の杯亭 | `SAFE_AREA` | 0 |  | yes | 8 |
| 621 | 62 | An Alchemist's Home | さる錬金術師の家 | `DUNGEON` | 51 | 2 Mergoda Lower Level (belongs) | yes | 10 |
| 622 | 63 | Theodor's Alchemy Workshop | テオドール錬金工房 | `SAFE_AREA` | 0 | 2 Mergoda Lower Level (belongs) | yes | 10 |
| 623 | 64 | Elixir Refining Chamber | エリクシル精製室 | `DUNGEON` | 53 | 3 Mergoda Royal Palace Level (belongs) | yes | 8 |
| 624 | 65 | Old Capital Ruins | 廃都の住居跡 | `DUNGEON` | 47 |  | yes | 7 |
| 400 | 66 | Gritten Fort | グリッテン砦 | `SAFE_AREA` | 0 |  | yes | 22 |
| 401 | 67 | Glowworm Cave | 燐光虫の洞窟 | `DUNGEON` | 17 |  | yes | 25 |
| 402 | 68 | Gardnox Fortress | ガルドノック砦 | `DUNGEON` | 44 |  | yes | 46 |
| 403 | 69 | Dreed Castle | ドリード城 | `DUNGEON` | 35 |  | yes | 67 |
| 404 | 70 | Erte Deenan | エルテ・ディナン | `DUNGEON` | 42 |  | yes | 56 |
| 405 | 71 | Gritten Fort | グリッテン砦 | `DUNGEON` | 0 |  | yes | 82 |
| 406 | 72 | Volden Large Tunnels | ボルド大坑道 | `DUNGEON` | 28 |  | yes | 61 |
| 407 | 73 | Dragon's Nest | 竜の巣 | `DUNGEON` | 0 |  | yes | 25 |
| 408 | 74 | Temple of Purification | 禊の神殿 | `DUNGEON` | 38 |  | yes | 61 |
| 409 | 75 | The Golden Palace | 黄金宮 | `DUNGEON` | 0 |  | yes | 11 |
| 410 | 76 | Mergoda Ruins: Lower Level | 亡都メルゴダ　下層 | `DUNGEON` | 50 | 2 Mergoda Lower Level | yes | 37 |
| 411 | 77 | Mergoda Security District | メルゴダ護政区 | `DUNGEON` | 49 |  | yes | 65 |
| 412 | 78 | Pawn Cathedral | ポーン郷 | `SAFE_AREA` | 0 |  | yes | 11 |
| 413 | 79 | Ancient Place of Rituals | 古の祭祀場 | `DUNGEON` | 18 |  | yes | 10 |
| 414 | 80 | Kinoza Mineral Springs | キノザ鉱泉 | `SAFE_AREA` | 0 |  | yes | 16 |
| 415 | 81 | Temple of Purification South Chamber | 禊の神殿　離殿 | `DUNGEON` | 46 |  | yes | 12 |
| 416 | 82 | Ancient Place of Rituals | 古の祭祀場 | `DUNGEON` | 0 |  | yes | 14 |
| 417 | 83 | Gritten Fort | グリッテン砦 | `DUNGEON` | 0 |  | yes | 20 |
| 418 | 84 | Mergoda Ruins: Royal Palace Level | 亡都メルゴダ　王宮層 | `DUNGEON` | 52 | 3 Mergoda Royal Palace Level | yes | 38 |
| 500 | 85 | Hidell Catacombs | ハイデル地下霊廟 | `DUNGEON` | 13 |  | yes | 68 |
| 501 | 86 | Abandoned Boneyard | 廃骨場 | `DUNGEON` | 0 |  | yes | 16 |
| 502 | 87 | Blocked Passage | 開かずの路 | `DUNGEON` | 18 |  | yes | 43 |
| 503 | 88 | Small Cave Tombs | 死者の小窟 | `DUNGEON` | 10 |  | yes | 42 |
| 504 | 89 | Abandoned Underground Passage | 棄てられた地下道 | `DUNGEON` | 38 |  | yes | 88 |
| 505 | 90 | Catacombs | カタコンベ | `DUNGEON` | 38 |  | yes | 48 |
| 506 | 91 | Betland Cemetery | バートランド墓地 | `DUNGEON` | 40 |  | yes | 39 |
| 507 | 92 | Dead Lord's Labyrinth | 死王の迷宮 | `DUNGEON` | 60 |  | yes | 109 |
| 508 | 93 | Shrine of Resentment | 怨嗟の祠 | `DUNGEON` | 48 |  | yes | 35 |
| 509 | 94 | Empty Chapel | 虚ろの小堂 | `DUNGEON` | 50 |  | yes | 37 |
| 510 | 95 | Hobolic Cave | ホボリック洞穴 | `SAFE_AREA` | 0 |  | yes | 36 |
| 511 | 96 | Miners' Secret Route | 採掘師の隠れ道 | `DUNGEON` | 27 |  | yes | 33 |
| 512 | 97 | Forest People's Tunnel | 森民の地下道 | `DUNGEON` | 41 |  | yes | 45 |
| 513 | 98 | Roaring Tide Cave | 潮騒洞窟 | `DUNGEON` | 33 |  | yes | 57 |
| 514 | 99 | Howling Wind Cave | 風鳴り洞窟 | `DUNGEON` | 33 |  | yes | 39 |
| 515 | 100 | Cliff Tunnels | 断崖の坑道 | `DUNGEON` | 31 |  | yes | 36 |
| 516 | 101 | Volden Narrow Tunnels | ボルド小坑道 | `DUNGEON` | 23 |  | yes | 60 |
| 517 | 102 | Bandit Hideout | 盗賊の隠れ家 | `DUNGEON` | 35 |  | yes | 54 |
| 518 | 103 | Fiend's Cavern | 悪鬼の岩窟 | `DUNGEON` | 26 |  | yes | 12 |
| 519 | 104 | Southern Wall Fissure | 南壁のひび | `DUNGEON` | 24 |  | yes | 87 |
| 520 | 105 | Secret Bowmaker's Home | 秘弓師の住居 | `SAFE_AREA` | 0 |  | yes | 9 |
| 521 | 106 | Le Karvas Patiro | レ・カルバス・パティーロ | `DUNGEON` | 0 |  | yes | 20 |
| 522 | 107 | Le Karvas Lotana | レ・カルバス・ロタナ | `DUNGEON` | 0 |  | yes | 33 |
| 523 | 108 | Le Karvas Salto | レ・カルバス・サルトー | `DUNGEON` | 44 |  | yes | 33 |
| 524 | 109 | Le Karvas Arma | レ・カルバス・アーマ | `DUNGEON` | 45 |  | yes | 68 |
| 525 | 110 | Dark Green Terrace | 深緑のテラス | `DUNGEON` | 35 |  | yes | 30 |
| 526 | 111 | Sacred Spring Terrace | 霊泉のテラス | `DUNGEON` | 38 |  | yes | 33 |
| 527 | 112 | Greenleaf Terrace | 蒼葉のテラス | `DUNGEON` | 40 |  | yes | 51 |
| 528 | 113 | Sunset Terrace | 斜陽のテラス | `DUNGEON` | 41 |  | yes | 48 |
| 529 | 114 | Moonlight Terrace | 月影のテラス | `DUNGEON` | 42 |  | yes | 29 |
| 530 | 115 | Dreed Drainage Channels | ドリード排水路 | `DUNGEON` | 0 |  | yes | 27 |
| 531 | 116 | Cesspool | 汚水溜め | `DUNGEON` | 0 |  | yes | 22 |
| 532 | 117 | Underground Side Entrance | 地下通用口 | `DUNGEON` | 0 |  | yes | 26 |
| 533 | 118 | Foul Water Channel | 不浄の地下水道 | `DUNGEON` | 42 |  | yes | 27 |
| 534 | 119 | North Drainage Channel | 北側排水路 | `DUNGEON` | 0 |  | yes | 27 |
| 535 | 120 | Knights' Old Route | 旧騎士団連絡路 | `DUNGEON` | 36 |  | yes | 30 |
| 536 | 121 | Balcony | 中二階 | `DUNGEON` | 0 |  | yes | 14 |
| 537 | 122 | Purified Water Section | 浄水区 | `DUNGEON` | 0 |  | yes | 25 |
| 538 | 123 | Knights' Old Storehouse | 旧騎士団資材庫 | `DUNGEON` | 43 |  | yes | 17 |
| 539 | 124 | Lakeside Cellar | 湖岸地下室 | `DUNGEON` | 39 |  | yes | 12 |
| 540 | 125 | Fort's Old Well | 城の古井戸 | `DUNGEON` | 0 |  | yes | 5 |
| 541 | 126 | Tel's Withered Well | テルの枯れ井戸 | `DUNGEON` | 5 |  | yes | 14 |
| 542 | 127 | Village's Abandoned Well | 村の枯れ井戸 | `DUNGEON` | 0 |  | yes | 7 |
| 543 | 128 | 旧鉱泉湧き口〈128〉 | 旧鉱泉湧き口 | `DUNGEON` | 0 |  | yes | 9 |
| 544 | 129 | Common Waterhole | 生活用水汲み場 | `DUNGEON` | 0 |  | yes | 5 |
| 545 | 130 | Decaying Well | 朽ちかけた井戸 | `DUNGEON` | 44 |  | yes | 11 |
| 546 | 131 | Keening Well | 啼き井戸 | `DUNGEON` | 46 |  | yes | 20 |
| 547 | 132 | Sage's Old Well | 賢者の古井戸 | `DUNGEON` | 48 |  | yes | 12 |
| 548 | 133 | Lighthouse Old Well | 灯台下の古井戸 | `DUNGEON` | 12 |  | yes | 26 |
| 549 | 134 | Abandoned Well on Hidell Road | ハイデル街道の枯れ井戸 | `DUNGEON` | 6 |  | yes | 12 |
| 550 | 135 | Training Chapel | 修練の祠 | `DUNGEON` | 3 |  | yes | 22 |
| 551 | 136 | Valley Chapel | 渓谷の小堂 | `DUNGEON` | 32 |  | yes | 22 |
| 552 | 137 | Mysree Grove Shrine | 標の祠　ミスリウ森林深部 | `SAFE_AREA` | 0 |  | yes | 11 |
| 553 | 138 | Summit Chapel | 山頂の小堂 | `DUNGEON` | 30 |  | yes | 32 |
| 554 | 139 | Zandora Wastelands Shrine | 標の祠　ザンドラ禁域 | `SAFE_AREA` | 0 |  | yes | 16 |
| 560 | 140 | The Rift | 異界の狭間 | `DUNGEON` | 0 |  | yes | 31 |
| 562 | 142 | The Rift | 異界の狭間 | `DUNGEON` | 0 |  | yes | 20 |
| 570 | 143 | The Ark | アーク | `DUNGEON` | 0 |  | yes | 2 |
| 571 | 144 | The Second Ark | 第二のアーク | `DUNGEON` | 45 |  | yes | 63 |
| 572 | 145 | The Third Ark | 第三のアーク | `DUNGEON` | 50 |  | yes | 72 |
| 573 | 146 | The Ark | アーク | `DUNGEON` | 16 |  | yes | 25 |
| 574 | 147 | The Second Ark | 第二のアーク | `DUNGEON` | 46 |  | yes | 38 |
| 575 | 148 | The Third Ark | 第三のアーク | `DUNGEON` | 50 |  | yes | 56 |
| 580 | 149 | Lakebottom Connecting Passage | 湖底連絡路 | `DUNGEON` | 52 |  | yes | 62 |
| 581 | 150 | War Demons' Hideout | 戦鬼の影穴 | `DUNGEON` | 45 |  | yes | 43 |
| 582 | 151 | Dreed Waterway Ruins | ドリード水路跡 | `DUNGEON` | 35 |  | yes | 30 |
| 583 | 152 | Kinoza Flood Control Channel | キノザ治水路 | `DUNGEON` | 21 |  | yes | 56 |
| 584 | 153 | Lynwood Underground Waterway | リンウッド地下水路 | `DUNGEON` | 20 |  | yes | 50 |
| 585 | 154 | Knights' Old Guardhouse | 旧騎士団詰め所 | `DUNGEON` | 30 |  | yes | 23 |
| 586 | 155 | Betland Underground Passage | バートランド地下道 | `DUNGEON` | 44 |  | yes | 29 |
| 587 | 156 | Tegor Flood Control Channel | テゴル治水路 | `DUNGEON` | 50 |  | yes | 59 |
| 588 | 157 | Mergoda Flood Channels | メルゴダ大水網 | `DUNGEON` | 53 |  | yes | 91 |
| 589 | 158 | Blue Waterway | 蒼水路 | `DUNGEON` | 43 |  | yes | 44 |
| 590 | 159 | Mysree Limestone Cave | ミスリウ鍾乳洞 | `DUNGEON` | 32 |  | yes | 58 |
| 591 | 160 | Demon's Den | 魔獣の巣穴 | `DUNGEON` | 16 |  | yes | 16 |
| 592 | 161 | Hunters' Secret Passage | 狩人の抜け穴 | `DUNGEON` | 5 |  | yes | 41 |
| 700 | 162 | Sacred Tree Terrace | 聖樹のテラス | `DUNGEON` | 41 |  | yes | 21 |
| 701 | 163 | Divine Blossom Terrace | 神花のテラス | `DUNGEON` | 43 |  | yes | 59 |
| 710 | 164 | Old Underground Laboratory | 旧地下実験所 | `DUNGEON` | 48 |  | yes | 29 |
| 720 | 165 | Sealed Old Well | 閉ざされた古井戸 | `DUNGEON` | 30 |  | yes | 13 |
| 721 | 166 | Partly-Dug Well | 掘削中の井戸 | `DUNGEON` | 28 |  | yes | 33 |
| 722 | 167 | Groaning Old Well | 呻きの枯れ井戸 | `DUNGEON` | 40 |  | yes | 15 |
| 723 | 168 | Neophyte's Cellar | 術師の地下泉 | `DUNGEON` | 48 |  | yes | 4 |
| 724 | 169 | Water Channel Ruins | 取水場跡 | `DUNGEON` | 47 |  | yes | 19 |
| 725 | 170 | Deep Water's Edge | 水陰の淵辺 | `DUNGEON` | 0 |  | yes | 17 |
| 726 | 171 | Bower Old Well | 木陰の古井戸 | `DUNGEON` | 0 |  | yes | 4 |
| 727 | 172 | Fairy's Withered Well | 妖精の枯れ井戸 | `DUNGEON` | 0 |  | yes | 18 |
| 730 | 173 | Underground Crypt | 地下納骨堂 | `DUNGEON` | 45 |  | yes | 33 |
| 0 | 174 | st0000 テストステージ〈174〉 | st0000 テストステージ | `DUNGEON` | 0 |  |  |  |
| 1 | 175 | st0001 裏読み検証ステージ〈175〉 | st0001 裏読み検証ステージ | `DUNGEON` | 0 |  |  |  |
| 2 | 176 | st0002 ランダム検証ステージ〈176〉 | st0002 ランダム検証ステージ | `DUNGEON` | 0 |  |  |  |
| 3 | 177 | st0003 カスタム検証ステージ〈177〉 | st0003 カスタム検証ステージ | `DUNGEON` | 0 |  |  |  |
| 4 | 178 | st0004 旧パーツ編集ステージ〈178〉 | st0004 旧パーツ編集ステージ | `DUNGEON` | 0 |  |  |  |
| 5 | 179 | st0005 旧サウンド検証部屋〈179〉 | st0005 旧サウンド検証部屋 | `DUNGEON` | 0 |  |  |  |
| 6 | 180 | st0006 ワールドオフセット動作確認部屋〈180〉 | st0006 ワールドオフセット動作確認部屋 | `DUNGEON` | 0 |  |  |  |
| 7 | 181 | st0007 効果マテリアル部屋〈181〉 | st0007 効果マテリアル部屋 | `DUNGEON` | 0 |  |  |  |
| 8 | 182 | st0008 ＡＩ検証部屋〈182〉 | st0008 ＡＩ検証部屋 | `DUNGEON` | 0 |  |  |  |
| 9 | 183 | st0009 天候検証ステージ〈183〉 | st0009 天候検証ステージ | `DUNGEON` | 0 |  |  |  |
| 10 | 184 | st0010 背景検証部屋〈184〉 | st0010 背景検証部屋 | `DUNGEON` | 0 |  |  |  |
| 11 | 185 | st0011 パーツ編集ステージ（skyあり）〈185〉 | st0011 パーツ編集ステージ（skyあり） | `DUNGEON` | 0 |  |  |  |
| 12 | 186 | st0012 パーツ編集ステージ（skyなし）〈186〉 | st0012 パーツ編集ステージ（skyなし） | `DUNGEON` | 0 |  |  |  |
| 13 | 187 | st0013 クライム検証部屋〈187〉 | st0013 クライム検証部屋 | `DUNGEON` | 0 |  |  |  |
| 14 | 188 | st0014 サウンド検証部屋2〈188〉 | st0014 サウンド検証部屋2 | `DUNGEON` | 0 |  |  |  |
| 15 | 189 | st0015 モデル基準部屋（フィールド）〈189〉 | st0015 モデル基準部屋（フィールド） | `DUNGEON` | 0 |  |  |  |
| 16 | 190 | st0016 モデル基準部屋（ダンジョン）〈190〉 | st0016 モデル基準部屋（ダンジョン） | `DUNGEON` | 0 |  |  |  |
| 17 | 191 | st0017 イベント検証部屋〈191〉 | st0017 イベント検証部屋 | `DUNGEON` | 0 |  |  |  |
| 18 | 192 | st0018 ＯＭ検証部屋〈192〉 | st0018 ＯＭ検証部屋 | `DUNGEON` | 0 |  |  |  |
| 20 | 193 | st0020 テスト部屋（松田）〈193〉 | st0020 テスト部屋（松田） | `DUNGEON` | 0 |  |  |  |
| 21 | 194 | st0021 テスト部屋（Ｋ２吉田）〈194〉 | st0021 テスト部屋（Ｋ２吉田） | `DUNGEON` | 0 |  |  |  |
| 22 | 195 | st0022 テスト部屋（Ｋ２近藤）〈195〉 | st0022 テスト部屋（Ｋ２近藤） | `DUNGEON` | 0 |  |  |  |
| 23 | 196 | st0023 テスト部屋（藤川）〈196〉 | st0023 テスト部屋（藤川） | `DUNGEON` | 0 |  |  |  |
| 24 | 197 | st0024 テスト部屋（西増）〈197〉 | st0024 テスト部屋（西増） | `DUNGEON` | 0 |  |  |  |
| 25 | 198 | st0025 テスト部屋（北垣内）〈198〉 | st0025 テスト部屋（北垣内） | `DUNGEON` | 0 |  |  |  |
| 26 | 199 | st0026 テスト部屋（向井）〈199〉 | st0026 テスト部屋（向井） | `DUNGEON` | 0 |  |  |  |
| 27 | 200 | st0027 テスト部屋（大宅）〈200〉 | st0027 テスト部屋（大宅） | `DUNGEON` | 0 |  |  |  |
| 28 | 201 | st0028 テスト部屋（浦郷）〈201〉 | st0028 テスト部屋（浦郷） | `DUNGEON` | 0 |  |  |  |
| 29 | 202 | st0029 テスト部屋（渡辺）〈202〉 | st0029 テスト部屋（渡辺） | `DUNGEON` | 0 |  |  |  |
| 30 | 203 | st0030 テスト部屋（ジュンウェイ）〈203〉 | st0030 テスト部屋（ジュンウェイ） | `DUNGEON` | 0 |  |  |  |
| 31 | 204 | st0031 テスト部屋（川崎）〈204〉 | st0031 テスト部屋（川崎） | `DUNGEON` | 0 |  |  |  |
| 32 | 205 | st0032 テスト部屋（坂本）〈205〉 | st0032 テスト部屋（坂本） | `DUNGEON` | 0 |  |  |  |
| 33 | 206 | st0033 テスト部屋（山本(高)）〈206〉 | st0033 テスト部屋（山本(高)） | `DUNGEON` | 0 |  |  |  |
| 34 | 207 | st0034 テスト部屋（坂野）〈207〉 | st0034 テスト部屋（坂野） | `DUNGEON` | 0 |  |  |  |
| 35 | 208 | st0035 テスト部屋（浜島）〈208〉 | st0035 テスト部屋（浜島） | `DUNGEON` | 0 |  |  |  |
| 36 | 209 | st0036 テスト部屋（田村）〈209〉 | st0036 テスト部屋（田村） | `DUNGEON` | 0 |  |  |  |
| 37 | 210 | st0037 テスト部屋（伊藤(軍曹)）〈210〉 | st0037 テスト部屋（伊藤(軍曹)） | `DUNGEON` | 0 |  |  |  |
| 38 | 211 | st0038 テスト部屋（品川）〈211〉 | st0038 テスト部屋（品川） | `DUNGEON` | 0 |  |  |  |
| 39 | 212 | st0039 テスト部屋（今野）〈212〉 | st0039 テスト部屋（今野） | `DUNGEON` | 0 |  |  |  |
| 40 | 213 | st0040 テスト部屋（市川）〈213〉 | st0040 テスト部屋（市川） | `DUNGEON` | 0 |  |  |  |
| 41 | 214 | st0041 テスト部屋（レイドボス）〈214〉 | st0041 テスト部屋（レイドボス） | `DUNGEON` | 0 |  |  |  |
| 42 | 215 | st0042 テスト部屋（樫本）〈215〉 | st0042 テスト部屋（樫本） | `DUNGEON` | 0 |  |  |  |
| 43 | 216 | st0043 テスト部屋（中谷）〈216〉 | st0043 テスト部屋（中谷） | `DUNGEON` | 0 |  |  |  |
| 44 | 217 | st0044 テスト部屋（馬来）〈217〉 | st0044 テスト部屋（馬来） | `DUNGEON` | 0 |  |  |  |
| 45 | 218 | st0045 テスト部屋（石橋）〈218〉 | st0045 テスト部屋（石橋） | `DUNGEON` | 0 |  |  |  |
| 46 | 219 | st0046 テスト部屋（上田）〈219〉 | st0046 テスト部屋（上田） | `DUNGEON` | 0 |  |  |  |
| 50 | 220 | st0050 企画検証部屋 00〈220〉 | st0050 企画検証部屋 00 | `DUNGEON` | 0 |  |  |  |
| 51 | 221 | st0051 企画検証部屋 01〈221〉 | st0051 企画検証部屋 01 | `DUNGEON` | 0 |  |  |  |
| 52 | 222 | st0052 企画検証部屋 02〈222〉 | st0052 企画検証部屋 02 | `DUNGEON` | 0 |  |  |  |
| 53 | 223 | st0053 企画検証部屋 03〈223〉 | st0053 企画検証部屋 03 | `DUNGEON` | 0 |  |  |  |
| 54 | 224 | st0054 企画検証部屋 04〈224〉 | st0054 企画検証部屋 04 | `DUNGEON` | 0 |  |  |  |
| 55 | 225 | st0055 企画検証部屋 05〈225〉 | st0055 企画検証部屋 05 | `DUNGEON` | 0 |  |  |  |
| 56 | 226 | st0056 企画検証部屋 06〈226〉 | st0056 企画検証部屋 06 | `DUNGEON` | 0 |  |  |  |
| 57 | 227 | st0057 企画検証部屋 07〈227〉 | st0057 企画検証部屋 07 | `DUNGEON` | 0 |  |  |  |
| 58 | 228 | st0058 企画検証部屋 08〈228〉 | st0058 企画検証部屋 08 | `DUNGEON` | 0 |  |  |  |
| 59 | 229 | st0059 企画検証部屋 09〈229〉 | st0059 企画検証部屋 09 | `DUNGEON` | 0 |  |  |  |
| 101 | 230 | Battlefield outside Gritten Fort | グリッテン砦前　戦野 | `FIELD` | 0 |  | yes | 37 |
| 728 | 231 | 旧水汲み場〈231〉 | 旧水汲み場 | `DUNGEON` | 0 |  | yes | 3 |
| 150 | 232 | ムービー再生部屋 (st0150)〈232〉 | ムービー再生部屋 (st0150) | `NONE` | 0 |  | yes |  |
| 160 | 233 | キャラエディット部屋(st0160)〈233〉 | キャラエディット部屋(st0160) | `NONE` | 0 |  | yes |  |
| 19 | 234 | st0019 パーツダンジョン検証部屋〈234〉 | st0019 パーツダンジョン検証部屋 | `DUNGEON` | 0 |  |  |  |
| 60 | 235 | st0060 OM検証部屋（機能ありOM）〈235〉 | st0060 OM検証部屋（機能ありOM） | `DUNGEON` | 0 |  |  |  |
| 61 | 236 | st0061 OM検証部屋（機能なしOM）〈236〉 | st0061 OM検証部屋（機能なしOM） | `DUNGEON` | 0 |  |  |  |
| 625 | 237 | Mergoda Residential Area | メルゴダ居住区 | `SAFE_AREA` | 0 | 2 Mergoda Lower Level (belongs) | yes | 6 |
| 731 | 238 | Hidell Catacombs Depths | ハイデル地下霊廟　深部 | `DUNGEON` | 28 |  | yes | 58 |
| 732 | 239 | Hidell Catacombs Innermost Depths | ハイデル地下霊廟　最深部 | `DUNGEON` | 30 |  | yes | 54 |
| 576 | 240 | The Ark | アーク | `DUNGEON` | 0 |  | yes | 35 |
| 62 | 241 | st0062 シェーダー回収部屋１〈241〉 | st0062 シェーダー回収部屋１ | `DUNGEON` | 0 |  |  |  |
| 63 | 242 | st0063 シェーダー回収部屋２〈242〉 | st0063 シェーダー回収部屋２ | `DUNGEON` | 0 |  |  |  |
| 64 | 243 | st0064 シェーダー回収部屋３〈243〉 | st0064 シェーダー回収部屋３ | `DUNGEON` | 0 |  |  |  |
| 47 | 244 | st0047 テスト部屋（成田）〈244〉 | st0047 テスト部屋（成田） | `DUNGEON` | 0 |  |  |  |
| 419 | 286 | Ancient Place of Rituals | 古の祭祀場 | `DUNGEON` | 0 |  | yes | 11 |
| 421 | 288 | Mergoda Ruins: Royal Palace Level | 亡都メルゴダ　王宮層 | `DUNGEON` | 0 | 3 Mergoda Royal Palace Level | yes | 22 |
| 422 | 289 | The Golden Palace | 黄金宮 | `DUNGEON` | 0 |  | yes | 10 |
| 702 | 290 | 青静の遺跡〈290〉 | 青静の遺跡 | `DUNGEON` | 0 |  | yes | 49 |
| 733 | 293 | 冥き大地下墓地〈293〉 | 冥き大地下墓地 | `DUNGEON` | 0 |  | yes | 65 |
| 423 | 300 | Gritten Fort | グリッテン砦 | `DUNGEON` | 0 |  | yes | 23 |
| 65 | 303 | パブ用ステージ〈303〉 | パブ用ステージ | `DUNGEON` | 0 |  |  |  |
| 151 | 304 | エンディング用部屋〈304〉 | エンディング用部屋 | `NONE` | 0 |  | yes |  |
| 70 | 305 | st0070 ポーンダンジョン処理計測部屋〈305〉 | st0070 ポーンダンジョン処理計測部屋 | `DUNGEON` | 0 |  |  |  |
| 71 | 306 | st0071 アーク処理計測部屋〈306〉 | st0071 アーク処理計測部屋 | `DUNGEON` | 0 |  |  |  |
| 48 | 307 | st0048 テスト部屋（矢萩）〈307〉 | st0048 テスト部屋（矢萩） | `DUNGEON` | 0 |  |  |  |
| 424 | 308 | Mergoda Security District | メルゴダ護政区 | `DUNGEON` | 0 |  | yes | 10 |
| 800 | 316 | Infected Den | 侵食魔の巣窟 | `DUNGEON` | 56 |  | yes | 82 |
| 801 | 317 | Expedition Garrison | 調査隊駐屯地 | `SAFE_AREA` | 0 |  | yes | 43 |
| 802 | 318 | Cesspool of Filth | 不浄の掃き溜め | `DUNGEON` | 60 |  | yes | 75 |
| 803 | 319 | Waterfall Echo Cavern | 滝鳴洞穴 | `DUNGEON` | 68 |  | yes | 74 |
| 804 | 320 | Picturesque Grotto | 群像の岩屋 | `DUNGEON` | 60 |  | yes | 59 |
| 805 | 321 | Infected Den Depths | 侵食魔の巣窟　奥底 | `DUNGEON` | 65 |  | yes | 82 |
| 806 | 322 | Fungal Colony Caves | 菌糸の襲窟 | `DUNGEON` | 68 |  | yes | 70 |
| 820 | 329 | Knights' Depot Ruins | 騎士団補給所跡 | `DUNGEON` | 62 |  | yes | 67 |
| 821 | 330 | Frigid Ancient Passage | 氷気の遺路 | `DUNGEON` | 60 |  | yes | 61 |
| 822 | 331 | Crypt of Murmurs | せせらぎの地下聖堂 | `DUNGEON` | 63 |  | yes | 62 |
| 823 | 332 | Dreed Connecting Passage | ドリード連絡路 | `DUNGEON` | 62 |  | yes | 47 |
| 824 | 333 | Moltova Ruins | モルトバ遺跡 | `DUNGEON` | 60 |  | yes | 114 |
| 825 | 334 | Gardnox Wastewater Tunnel | ガルドノック廃水廊 | `DUNGEON` | 65 |  | yes | 74 |
| 110 | 335 | Bloodbane Isle | 魔赤島 | `FIELD` | 0 | 4 Bloodbane Isle | yes | 122 |
| 111 | 336 | Bloodbane Isle Precipice | 魔赤島・絶崖 | `FIELD` | 0 | 4 Bloodbane Isle | yes | 48 |
| 112 | 337 | Bloodbane Isle Summit | 魔赤島・山頂 | `FIELD` | 0 | 4 Bloodbane Isle | yes | 28 |
| 910 | 339 | Protectors' Hut | 守り人の庵 | `SAFE_AREA` | 0 |  | yes | 6 |
| 920 | 340 | Morfall Centrum | モルフォール・セントラム | `LOBBY` | 0 |  | yes | 10 |
| 930 | 341 | Dana Centrum | ダナ・セントラム | `LOBBY` | 0 |  | yes | 10 |
| 940 | 342 | Leo's Hideout | レオのアジト | `DUNGEON` | 64 |  | yes | 10 |
| 210 | 347 | Clan Hall | クラン拠点 | `LOBBY` | 0 |  | yes | 26 |
| 211 | 348 | Arisen's Room | 覚者の自室 | `LOBBY` | 0 |  | yes | 10 |
| 212 | 349 | Training Room | 鍛練の小部屋 | `DUNGEON` | 0 |  | yes | 9 |
| 213 | 350 | Mayleaf's Bedroom | メイリーフの寝室 | `LOBBY` | 0 |  | yes | 9 |
| 80 | 351 | st0080 40/50しがみつき段差〈351〉 | st0080 40/50しがみつき段差 | `DUNGEON` | 0 |  |  |  |
| 81 | 352 | st0081 40/50クライム段差〈352〉 | st0081 40/50クライム段差 | `DUNGEON` | 0 |  |  |  |
| 82 | 353 | st0082 40/40しがみつき円柱〈353〉 | st0082 40/40しがみつき円柱 | `DUNGEON` | 0 |  |  |  |
| 83 | 354 | st0083 40/40クライム円柱〈354〉 | st0083 40/40クライム円柱 | `DUNGEON` | 0 |  |  |  |
| 84 | 355 | st0084 50/50しがみつき中央段差〈355〉 | st0084 50/50しがみつき中央段差 | `DUNGEON` | 0 |  |  |  |
| 85 | 356 | st0085 60/30細長〈356〉 | st0085 60/30細長 | `DUNGEON` | 0 |  |  |  |
| 86 | 357 | st0086 60/30細長段差〈357〉 | st0086 60/30細長段差 | `DUNGEON` | 0 |  |  |  |
| 87 | 358 | st0087 10～12谷間〈358〉 | st0087 10～12谷間 | `DUNGEON` | 0 |  |  |  |
| 88 | 359 | st0088 二重床・スロープ〈359〉 | st0088 二重床・スロープ | `DUNGEON` | 0 |  |  |  |
| 89 | 360 | st0089 細長柱〈360〉 | st0089 細長柱 | `DUNGEON` | 0 |  |  |  |
| 430 | 361 | Vortex of Stagnation | 淀みの渦 | `DUNGEON` | 0 |  | yes | 6 |
| 431 | 362 | Vortex of Stagnation | 淀みの渦 | `DUNGEON` | 0 |  | yes | 14 |
| 840 | 363 | Pit of Screams | 叫びの竪穴 | `DUNGEON` | 70 |  | yes | 26 |
| 841 | 364 | Forsaken Well | 見捨てられた井戸 | `DUNGEON` | 68 |  | yes | 50 |
| 842 | 365 | Dried Well by the Tower | 小塔傍の枯れ井戸 | `DUNGEON` | 63 |  | yes | 40 |
| 860 | 366 | Farana Ruins | ファーラナ遺跡 | `DUNGEON` | 70 |  | yes | 63 |
| 861 | 367 | 聖河の遺跡〈367〉 | 聖河の遺跡 | `DUNGEON` | 78 |  | yes | 77 |
| 862 | 368 | Nebula Temple | ネビュラ小神殿 | `DUNGEON` | 70 |  | yes | 66 |
| 863 | 369 | アンビュロス大遺跡 〈369〉 | アンビュロス大遺跡  | `DUNGEON` | 75 |  | yes | 60 |
| 120 | 371 | Farana Plains | ファーラナ平原 | `FIELD` | 0 | 5 Phindym | yes | 400 |
| 121 | 372 | Elan Water Grove | エラン水林 | `FIELD` | 0 | 5 Phindym | yes | 452 |
| 122 | 373 | Kingal Canyon | キンガル峡谷 | `FIELD` | 0 | 5 Phindym | yes | 350 |
| 123 | 374 | Morrow Forest | モロー樹林 | `FIELD` | 0 | 5 Phindym | yes | 308 |
| 433 | 375 | Shadolean Great Temple | シェドレアン大神殿 | `DUNGEON` | 0 |  | yes | 99 |
| 432 | 376 | Shadolean Great Temple | シェドレアン大神殿 | `DUNGEON` | 0 |  | yes | 38 |
| 921 | 377 | Grindua Centrum | グリンデュア・セントラム | `LOBBY` | 0 |  | yes | 10 |
| 950 | 378 | Sauzanel Infected Woods | サウザネル侵林 | `DUNGEON` | 75 |  | yes | 41 |
| 434 | 379 | 聖雫の間〈379〉 | 聖雫の間 | `DUNGEON` | 0 |  | yes | 6 |
| 435 | 380 | 精霊竜のねぐら〈380〉 | 精霊竜のねぐら | `DUNGEON` | 78 |  | yes | 10 |
| 436 | 381 | 精霊竜のねぐら〈381〉 | 精霊竜のねぐら | `DUNGEON` | 0 |  | yes | 12 |
| 880 | 382 | 始まりの洞〈382〉 | 始まりの洞 | `DUNGEON` | 0 |  | yes | 13 |
| 881 | 383 | 始まりの洞〈383〉 | 始まりの洞 | `SAFE_AREA` | 0 |  | yes | 12 |
| 882 | 384 | 始まりの洞　集いの間　〈384〉 | 始まりの洞　集いの間　 | `SAFE_AREA` | 0 |  | yes | 13 |
| 883 | 385 | Vegasa Corridor | ヴェイガサス回廊 | `DUNGEON` | 75 |  | yes | 57 |
| 884 | 386 | Valtable Hall | ヴァルテブル・ホール | `DUNGEON` | 75 |  | yes | 55 |
| 885 | 387 | 追憶の枝〈387〉 | 追憶の枝 | `DUNGEON` | 0 |  | yes | 40 |
| 886 | 388 | 懐旧の枝〈388〉 | 懐旧の枝 | `DUNGEON` | 0 |  | yes | 39 |
| 887 | 389 | 悔恨の枝〈389〉 | 悔恨の枝 | `DUNGEON` | 0 |  | yes | 37 |
| 888 | 390 | 静慮の枝〈390〉 | 静慮の枝 | `DUNGEON` | 0 |  | yes | 47 |
| 901 | 397 | 知恵の小塔〈397〉 | 知恵の小塔 | `DUNGEON` | 80 |  | yes | 37 |
| 905 | 400 | イヴァノスの塔〈400〉 | イヴァノスの塔 | `SAFE_AREA` | 75 |  | yes | 12 |
| 911 | 401 | Spirit Arts Hut | 武霊の庵 | `SAFE_AREA` | 0 |  | yes | 6 |
| 912 | 402 | 緑夜の庵〈402〉 | 緑夜の庵 | `SAFE_AREA` | 0 |  | yes | 7 |
| 951 | 403 | ノーザナス侵林〈403〉 | ノーザナス侵林 | `DUNGEON` | 78 |  | yes | 47 |
| 952 | 404 | ディプニエ大侵林〈404〉 | ディプニエ大侵林 | `DUNGEON` | 75 |  | yes | 41 |
| 565 | 405 | The Rift's Inner Depths | 異界の狭間　深層部 | `DUNGEON` | 65 |  | yes | 42 |
| 577 | 406 | The Ark's Lower Level | アーク　裏層 | `DUNGEON` | 57 |  | yes | 51 |
| 807 | 408 | The Tunnel across the Bridge | 橋向かいの坑道 | `DUNGEON` | 65 |  | yes | 83 |
| 808 | 409 | Sunlit Underground Cave | 陽射す地下洞 | `DUNGEON` | 63 |  | yes | 50 |
| 809 | 410 | Scorching Blocked Passage | 灼熱の封鎖道 | `DUNGEON` | 63 |  | yes | 54 |
| 810 | 411 | Manun Village | マヌンの集落 | `SAFE_AREA` | 0 |  | yes | 18 |
| 812 | 413 | Danandell Cave | ダナンデール洞窟 | `DUNGEON` | 68 |  | yes | 61 |
| 813 | 414 | Path to Morrow | モローへの小路 | `DUNGEON` | 68 |  | yes | 34 |
| 814 | 415 | Dancing Rainbow Cave | 虹舞い洞窟 | `DUNGEON` | 70 |  | yes | 58 |
| 815 | 416 | Jungle Limestone Caves | 密林の鍾乳洞 | `DUNGEON` | 75 |  | yes | 44 |
| 816 | 417 | 侵鬼の洞穴〈417〉 | 侵鬼の洞穴 | `DUNGEON` | 70 |  | yes | 85 |
| 817 | 418 | Morrow Cavern | モローケイヴァン | `DUNGEON` | 73 |  | yes | 71 |
| 826 | 419 | ダナウィンの挑堂〈419〉 | ダナウィンの挑堂 | `DUNGEON` | 68 |  | yes | 31 |
| 827 | 420 | Magusas Ancient Watercourse | マグサス古水路 | `DUNGEON` | 73 |  | yes | 76 |
| 829 | 422 | ハディン地下古道〈422〉 | ハディン地下古道 | `DUNGEON` | 78 |  | yes | 89 |
| 830 | 423 | Ancient Underground Channels | 古き地下水網 | `DUNGEON` | 0 |  | yes | 36 |
| 843 | 424 | Secret Proving Ground | 秘匿の実験場 | `DUNGEON` | 68 | 2 Mergoda Lower Level (belongs) | yes | 60 |
| 844 | 425 | Wisteria Arbor Withering Well | 藤棚の枯井戸 | `DUNGEON` | 73 |  | yes | 71 |
| 845 | 426 | Stream Alley | 流水の小路 | `DUNGEON` | 68 |  | yes | 30 |
| 850 | 427 | Misty Illusion Terrace | 霧幻のテラス | `DUNGEON` | 63 |  | yes | 73 |
| 851 | 428 | Heavenly Terrace | 飛天のテラス | `DUNGEON` | 68 |  | yes | 52 |
| 865 | 429 | Grinmel Ruins | グリンメル遺跡 | `DUNGEON` | 73 |  | yes | 78 |
| 870 | 430 | Ancient Burial Mound | ミスリウ古墳墓 | `DUNGEON` | 70 |  | yes | 130 |
| 871 | 431 | Penitentiary | 罪人の修獄 | `DUNGEON` | 63 |  | yes | 60 |
| 872 | 432 | Mysterious Mausoleum | 幽玄の霊堂 | `DUNGEON` | 65 |  | yes | 82 |
| 113 | 433 | Bloodbane Isle | 魔赤島 | `FIELD` | 0 | 4 Bloodbane Isle | yes | 77 |
| 913 | 434 | ダナ族長の家〈434〉 | ダナ族長の家 | `SAFE_AREA` | 0 |  | yes | 7 |
| 914 | 435 | Morfall Chieftan's Home | モルフォール族長の家 | `SAFE_AREA` | 0 |  | yes | 10 |
| 66 | 437 | st0066 OM検証部屋ver2.0（機能ありOM）〈437〉 | st0066 OM検証部屋ver2.0（機能ありOM） | `DUNGEON` | 0 |  |  |  |
| 67 | 438 | st0067 OM検証部屋ver2.0（機能なしOM）〈438〉 | st0067 OM検証部屋ver2.0（機能なしOM） | `DUNGEON` | 0 |  |  |  |
| 818 | 439 | Elan Quarry Cave | エラン採石洞 | `DUNGEON` | 78 |  | yes | 64 |
| 831 | 440 | タラーテ集水路〈440〉 | タラーテ集水路 | `DUNGEON` | 75 |  | yes | 56 |
| 437 | 442 | Volden Large Tunnels | ボルド大坑道 | `DUNGEON` | 0 |  | yes | 47 |
| 832 | 443 | Gurgling Meditation Temple | 水声の瞑堂 | `DUNGEON` | 0 |  | yes | 5 |
| 114 | 444 | Bloodbane Isle Summit | 魔赤島・山頂 | `DUNGEON` | 0 | 4 Bloodbane Isle | yes | 46 |
| 960 | 446 | The Foreigner's Cave | 異人の洞窟 | `DUNGEON` | 0 |  | yes | 78 |
| 866 | 448 | 古代地下宮〈448〉 | 古代地下宮 | `DUNGEON` | 80 |  | yes | 89 |
| 867 | 449 | The Foreigner's Remains | 異人の遺跡 | `DUNGEON` | 0 |  | yes | 71 |
| 906 | 450 | The Foreigner's Tower | 異人の塔 | `DUNGEON` | 0 |  | yes | 39 |
| 819 | 451 | 旧船頭寄合所〈451〉 | 旧船頭寄合所 | `DUNGEON` | 75 |  | yes | 84 |
| 438 | 452 | Ancient Place of Rituals | 古の祭祀場 | `DUNGEON` | 0 |  | yes | 20 |
| 847 | 454 | タラーテ集水路〈454〉 | タラーテ集水路 | `DUNGEON` | 75 |  | yes | 15 |
| 439 | 455 | Shadolean Great Temple | シェドレアン大神殿 | `DUNGEON` | 75 |  | yes | 31 |
| 889 | 458 | 歪みの樹冠〈458〉 | 歪みの樹冠 | `DUNGEON` | 0 |  | yes | 16 |
| 124 | 459 | Farana Plains | ファーラナ平原 | `FIELD` | 0 | 5 Phindym | yes | 44 |
| 9001 | 460 | クラン拠点ボードクエスト用検証部屋〈460〉 | クラン拠点ボードクエスト用検証部屋 | `DUNGEON` | 0 |  | yes |  |
| 907 | 469 | The Foreigner's Tower | 異人の塔 | `DUNGEON` | 0 |  | yes | 29 |
| 873 | 471 | The Foreigner's Underground Tomb | 異人の地下墓所 | `DUNGEON` | 0 |  | yes | 90 |
| 890 | 472 | 始まりの洞〈472〉 | 始まりの洞 | `DUNGEON` | 0 |  | yes | 9 |
<!-- names:stages end -->

## Lands, areas and field areas

[rLandInfo](../resource-classes/stage-and-map/rLandInfo.md) (`game_common/scr/land_list.lai`) puts the 17 areas in 3 lands; [rAreaInfo](../resource-classes/stage-and-map/rAreaInfo.md) (`area_list.ari`) gives each area its place on the world map; [rFieldAreaList](../resource-classes/stage-and-map/rFieldAreaList.md) (`field_area_list.fal`) lists the field areas, each with its land, its area and its stages. The warp locations are those of `ui/gui_cmn/ui/03_warp/warpLocationList.wal` ([rWarpLocation](../resource-classes/stage-and-map/rWarpLocation.md)).

| Land | Areas |
| --- | --- |
| 1 Lestania | 1 Hidell Plains, 2 Breya Coast, 3 Mysree Forest, 4 Volden Mines, 5 Dowe Valley, 6 Mysree Grove, 7 Deenan Woods, 8 Betland Plains, 9 Northern Betland Plains, 10 Zandora Wastelands, 11 Eastern Zandora, 12 Mergoda Ruins |
| 2 Bloodbane Isle | 13 Bloodbane Isle |
| 3 Phindym | 14 Elan Water Grove, 15 Farana Plains, 16 Morrow Forest, 17 Kingal Canyon |

| Area | Name | Map position | Field areas (stages) | Warp locations |
| --- | --- | --- | --- | --- |
| 1 | Hidell Plains | -55, -15 |  | 7 |
| 2 | Breya Coast | -85, 10 |  | 3 |
| 3 | Mysree Forest | -30, 72 |  | 4 |
| 4 | Volden Mines | 80, 80 |  | 4 |
| 5 | Dowe Valley | 51, 25 |  | 4 |
| 6 | Mysree Grove | -2, 120 |  | 3 |
| 7 | Deenan Woods | -4, 150 |  | 3 |
| 8 | Betland Plains | -10, -32 |  | 3 |
| 9 | Northern Betland Plains | -70, -64 |  | 3 |
| 11 | Eastern Zandora | 69, -76 |  | 3 |
| 10 | Zandora Wastelands | 25, -120 |  | 4 |
| 12 | Mergoda Ruins | 66, -190 | 2 Mergoda Lower Level (410); 3 Mergoda Royal Palace Level (418, 421) | 2 |
| 13 | Bloodbane Isle | 44, -26 |  | 4 |
| 14 | Elan Water Grove | -55, 86 |  | 3 |
| 15 | Farana Plains | -36, -12 |  | 6 |
| 16 | Morrow Forest | -61, -46 |  | 2 |
| 17 | Kingal Canyon | 56, -82 |  | 3 |

## Warp points

Each warp point of the warp menu: its id, its area, the stage and start position it lands on, and the map spot it is shown as.

| Warp id | Area | Stage | Start position | Spot | Spot name |
| --- | --- | --- | --- | --- | --- |
| 1 | 1 | 200 | 7 | 450 | The White Dragon Temple |
| 2 | 1 | 100 | 52 | 451 | Tel |
| 3 | 2 | 100 | 53 | 452 | Rotes |
| 4 | 3 | 412 | 3 | 482 | Pawn Cathedral |
| 5 | 3 | 100 | 54 | 453 | Lynwood |
| 6 | 5 | 100 | 140 | 454 | Jingen |
| 7 | 4 | 100 | 141 | 455 | Kinoza |
| 8 | 4 | 510 | 1 | 456 | Hobolic Cave |
| 9 | 6 | 552 | 1 | 571 | Mysree Grove Shrine |
| 10 | 9 | 100 | 142 | 457 | Drawan |
| 11 | 10 | 554 | 1 | 573 | Zandora Wastelands Shrine |
| 12 | 11 | 100 | 143 | 458 | Zoma |
| 13 | 12 | 410 | 7 | 480 | Mergoda Ruins |
| 14 | 7 | 100 | 152 | 470 | Deenan Woods |
| 15 | 8 | 100 | 153 | 471 | Gritten Fort |
| 16 | 13 | 110 | 12 | 687 | Expedition Garrison |
| 17 | 14 | 121 | 4 | 876 | Protectors' Hut |
| 18 | 15 | 120 | 4 | 877 | Dana |
| 19 | 16 | 123 | 4 | 878 | Morfall |
| 20 | 17 | 122 | 4 | 879 | Grindua |
| 21 | 15 | 882 | 1 | 885 | 始まりの洞　集いの間〈885〉 |
| 22 | 15 | 810 | 1 | 904 | Manun Village |
| 23 | 17 | 905 | 1 | 959 | イヴァノスの塔〈959〉 |
| 24 | 1 | 100 | 173 | 517 | The Ark |
| 25 | 1 | 100 | 174 | 804 | North Hidell Plains |
| 26 | 1 | 100 | 190 | 486 | Hidell Catacombs |
| 27 | 2 | 100 | 175 | 805 | South Breya Coast |
| 28 | 2 | 100 | 188 | 520 | Moltova Lighthouse |
| 29 | 3 | 100 | 176 | 806 | East Mysree Forest |
| 30 | 3 | 100 | 177 | 719 | Peddler's Peril |
| 31 | 4 | 100 | 178 | 807 | North Volden Mines |
| 32 | 4 | 809 | 0 | 693 | Scorching Blocked Passage |
| 33 | 5 | 100 | 191 | 576 | Lone House in the Valley |
| 34 | 5 | 100 | 179 | 808 | West Dowe Valley |
| 35 | 5 | 100 | 186 | 813 | Bowered Stone Statues |
| 36 | 8 | 100 | 180 | 809 | Temple of Purification Lakeside |
| 37 | 8 | 100 | 163 | 694 | Penitentiary |
| 38 | 7 | 100 | 187 | 635 | Groan Nos |
| 39 | 7 | 100 | 193 | 475 | Erte Deenan |
| 41 | 9 | 100 | 194 | 473 | Gardnox Fortress |
| 40 | 9 | 100 | 181 | 567 | Tegor Flood Control Channel |
| 42 | 11 | 100 | 182 | 540 | Zandora Chapel |
| 43 | 11 | 100 | 197 | 701 | Mysterious Mausoleum |
| 44 | 10 | 100 | 195 | 481 | Mergoda Security District |
| 45 | 10 | 100 | 183 | 810 | West Zandora Wastelands |
| 46 | 10 | 100 | 196 | 732 | Fanatic's Hiding Ground |
| 47 | 12 | 418 | 5 | 668 | Mergoda Ruins: Royal Palace Level |
| 48 | 13 | 110 | 11 | 815 | Recrudescent Beach |
| 49 | 13 | 110 | 0 | 723 | Foreign Cape |
| 50 | 13 | 111 | 5 | 816 | Bloodbane Isle Precipice |
| 51 | 6 | 100 | 185 | 692 | Misty Illusion Terrace |
| 52 | 6 | 100 | 192 | 575 | Ivan's Lodge |
| 53 | 1 | 211 | 0 | 686 | Arisen's Room |
| 60 | 14 | 121 | 26 | 962 | Wharf |
| 61 | 14 | 121 | 27 | 963 | Elan Water Grove Depths |
| 62 | 15 | 120 | 43 | 917 | Deserted Village of Nabado |
| 63 | 15 | 120 | 44 | 961 | Farana Plains Center |
| 64 | 16 | 123 | 28 | 964 | Morrow Forest Depths |
| 65 | 17 | 122 | 33 | 965 | Kingal Canyon Depths |
| 66 | 1 | 210 | 1 | 966 | Clan Hall |
| 67 | 15 | 120 | 5 | 759 | Spirit Arts Hut |
