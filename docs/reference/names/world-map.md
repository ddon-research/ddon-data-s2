# Area, land and spot names

!!! note "Where the text comes from"
    *Name (JP)* is the game's own Japanese text, read from the message files of an unpatched client (build 02030010 for the stage, area, spot, land, job and item names, build 01010004, [season](../glossary.md#season) 1, for the enemy, NPC and [quest](../glossary.md#quest) names; a name that a table row points at comes through that build's own copy of the table, so it is the same id's). *Name (EN)* is the text the documented client, build 02030004, carries in the same message file under the same key: a translation patch wrote it there (the community's riftcrystal DDON-Translation data, which has no licence file), so it is that client's text as it stands, not the game's. A name the patch left in Japanese (often with its message index after it, `〈231〉`) has no *Name (EN)*: it is the game's Japanese, so it is *Name (JP)* where neither unpatched build gives the id one. How the names resolve: [Names](index.md).

## Area names

The 17 areas of `ui/gui_cmn/ui/00_message/common/area_list.gmd`, by the key `AREA_NAME_<area id>`, the id of the [area master](../glossary.md#area-master) and the area [stage](../glossary.md#stage) list. 17 ids; 17 with an English name, 17 with the Japanese.

| Area id | Key | Name (EN) | Name (JP) |
| --- | --- | --- | --- |
| 1 | AREA_NAME_1 | Hidell Plains | ハイデル平原 |
| 2 | AREA_NAME_2 | Breya Coast | ブリア海岸 |
| 3 | AREA_NAME_3 | Mysree Forest | ミスリウ森林 |
| 4 | AREA_NAME_4 | Volden Mines | ボルド鉱山 |
| 5 | AREA_NAME_5 | Dowe Valley | ダウ渓谷 |
| 6 | AREA_NAME_6 | Mysree Grove | ミスリウ森林深部 |
| 7 | AREA_NAME_7 | Deenan Woods | ディナン深層林 |
| 8 | AREA_NAME_8 | Betland Plains | バートランド平原 |
| 9 | AREA_NAME_9 | Northern Betland Plains | バートランド平原北部 |
| 11 | AREA_NAME_11 | Eastern Zandora | ザンドラ東部 |
| 10 | AREA_NAME_10 | Zandora Wastelands | ザンドラ禁域 |
| 12 | AREA_NAME_12 | Mergoda Ruins | 亡都メルゴダ |
| 13 | AREA_NAME_13 | Bloodbane Isle | 魔赤島 |
| 14 | AREA_NAME_14 | Elan Water Grove | エラン水林 |
| 15 | AREA_NAME_15 | Farana Plains | ファーラナ平原 |
| 16 | AREA_NAME_16 | Morrow Forest | モロー樹林 |
| 17 | AREA_NAME_17 | Kingal Canyon | キンガル峡谷 |

## Land names

The lands of `ui/gui_cmn/ui/00_message/common/land_name.gmd`: land id `n` is message `n - 1` ([ddon-extractor](../glossary.md#ddon-extractor)'s `getLandName`). 3 ids; 3 with an English name, 3 with the Japanese.

| Land id | Key | Name (EN) | Name (JP) |
| --- | --- | --- | --- |
| 1 | LAND_NAME_1 | Lestania | レスタニア |
| 2 | LAND_NAME_2 | Bloodbane Isle | 魔赤島 |
| 3 | LAND_NAME_3 | Phindym | フィンダム |

## Map spot names

The map spots of `ui/gui_cmn/ui/00_message/common/spot_name.gmd`, by the key `SPOT_NAME_<spot id>` (ddon-extractor's `getSpotName`). 497 ids; 409 with an English name, 497 with the Japanese.

| Spot id | Key | Name (EN) | Name (JP) |
| --- | --- | --- | --- |
| 450 | SPOT_NAME_450 | The White Dragon Temple | 白竜神殿レーゼ |
| 451 | SPOT_NAME_451 | Tel | テル |
| 452 | SPOT_NAME_452 | Rotes | ローテス |
| 453 | SPOT_NAME_453 | Lynwood | リンウッド |
| 454 | SPOT_NAME_454 | Jingen | ジンゲン |
| 455 | SPOT_NAME_455 | Kinoza | キノザ |
| 456 | SPOT_NAME_456 | Hobolic Cave | ホボリック洞穴 |
| 457 | SPOT_NAME_457 | Drawan | ドラワン |
| 458 | SPOT_NAME_458 | Zoma | ゾマ |
| 459 | SPOT_NAME_459 | Mergoda Residential Area | メルゴダ居住区 |
| 460 | SPOT_NAME_460 | Hidell Plains | ハイデル平原 |
| 461 | SPOT_NAME_461 | Breya Coast | ブリア海岸 |
| 462 | SPOT_NAME_462 | Betland Plains | バートランド平原 |
| 463 | SPOT_NAME_463 | Dowe Valley | ダウ渓谷 |
| 464 | SPOT_NAME_464 | Volden Mines | ボルド鉱山 |
| 465 | SPOT_NAME_465 | Mysree Forest | ミスリウ森林 |
| 466 | SPOT_NAME_466 | Mysree Grove | ミスリウ森林深部 |
| 467 | SPOT_NAME_467 | Northern Betland Plains | バートランド平原北部 |
| 468 | SPOT_NAME_468 | Eastern Zandora | ザンドラ東部 |
| 469 | SPOT_NAME_469 | Zandora Wastelands | ザンドラ禁域 |
| 470 | SPOT_NAME_470 | Deenan Woods | ディナン深層林 |
| 471 | SPOT_NAME_471 | Gritten Fort | グリッテン砦 |
| 472 | SPOT_NAME_472 | Glowworm Cave | 燐光虫の洞窟 |
| 473 | SPOT_NAME_473 | Gardnox Fortress | ガルドノック砦 |
| 474 | SPOT_NAME_474 | Dreed Castle | ドリード城 |
| 475 | SPOT_NAME_475 | Erte Deenan | エルテ・ディナン |
| 476 | SPOT_NAME_476 | Volden Large Tunnels | ボルド大坑道 |
| 477 | SPOT_NAME_477 | Dragon's Nest | 竜の巣 |
| 478 | SPOT_NAME_478 | Temple of Purification | 禊の神殿 |
| 479 | SPOT_NAME_479 | The Golden Palace | 黄金宮 |
| 480 | SPOT_NAME_480 | Mergoda Ruins | 亡都メルゴダ |
| 481 | SPOT_NAME_481 | Mergoda Security District | メルゴダ護政区 |
| 482 | SPOT_NAME_482 | Pawn Cathedral | ポーン郷 |
| 483 | SPOT_NAME_483 | Kinoza Mineral Springs | キノザ鉱泉 |
| 484 | SPOT_NAME_484 | Temple of Purification South Chamber | 禊の神殿　離殿 |
| 485 | SPOT_NAME_485 | Ancient Place of Rituals | 古の祭祀場 |
| 486 | SPOT_NAME_486 | Hidell Catacombs | ハイデル地下霊廟 |
| 487 | SPOT_NAME_487 | Hidell Catacombs Depths | ハイデル地下霊廟　深部 |
| 488 | SPOT_NAME_488 | Hidell Catacombs Innermost Depths | ハイデル地下霊廟　最深部 |
| 489 | SPOT_NAME_489 | Lynwood Underground Waterway | リンウッド地下水路 |
| 490 | SPOT_NAME_490 | Miners' Secret Route | 採掘師の隠れ道 |
| 491 | SPOT_NAME_491 | Southern Wall Fissure | 南壁のひび |
| 492 | SPOT_NAME_492 | Catacombs | カタコンベ |
| 493 | SPOT_NAME_493 | Greenleaf Terrace | 蒼葉のテラス |
| 494 | SPOT_NAME_494 | Divine Blossom Terrace | 神花のテラス |
| 495 | SPOT_NAME_495 | Le Karvas Arma | レ・カルバス・アーマ |
| 496 | SPOT_NAME_496 | War Demons' Hideout | 戦鬼の影穴 |
| 497 | SPOT_NAME_497 | Betland Underground Passage | バートランド地下道 |
| 498 | SPOT_NAME_498 | Underground Crypt | 地下納骨堂 |
| 499 | SPOT_NAME_499 | Mergoda Flood Channels | メルゴダ大水網 |
| 500 | SPOT_NAME_500 | Dead Lord's Labyrinth | 死王の迷宮 |
| 501 | SPOT_NAME_501 | An Alchemist's Home | さる錬金術師の家 |
| 502 | SPOT_NAME_502 | Elixir Refining Chamber | エリクシル精製室 |
| 503 | SPOT_NAME_503 | South Hidell Bridge | 南ハイデル大橋 |
| 504 | SPOT_NAME_504 | Southern Wall Gorge | 南壁谷の道 |
| 505 | SPOT_NAME_505 | Betland East Side | バートランド東関所 |
| 506 | SPOT_NAME_506 | Deenan Mountain Road | ディナン山道 |
| 507 | SPOT_NAME_507 | Betland Mountain Road | バートランド山道 |
| 508 | SPOT_NAME_508 | Flocwald Bridge | フロックヴァルト大橋 |
| 509 | SPOT_NAME_509 | Catacombs（カスタム）01 | カタコンベ（カスタム）01 |
| 510 | SPOT_NAME_510 | Natural Cave＋Tunnel（カスタム）00 | 自然洞窟＋坑道（カスタム）00 |
| 511 | SPOT_NAME_511 | Elven Ruins（カスタム）00 | エルフ遺跡（カスタム）00 |
| 512 | SPOT_NAME_512 | Underground Passage＋Waterway（カスタム）00 | 地下通路＋水路（カスタム）00 |
| 513 | SPOT_NAME_513 | In the Abandoned Well（カスタム）00 | 枯れ井戸の中（カスタム）00 |
| 514 | SPOT_NAME_514 | In the Shrine（カスタム）00 | 祠の中（カスタム）00 |
| 515 | SPOT_NAME_515 | Cellar (Wine Stores)00 | 地下室（ワイン倉庫）00 |
| 516 | SPOT_NAME_516 | The Rift | 異界の狭間 |
| 517 | SPOT_NAME_517 | The Ark | アーク |
| 518 | SPOT_NAME_518 | Gritten Fort Travel Office | グリッテン砦　通行許可 |
| 519 | SPOT_NAME_519 | Hidell Church | ハイデル教会 |
| 520 | SPOT_NAME_520 | Moltova Lighthouse | モルトバ灯台 |
| 521 | SPOT_NAME_521 | Knights' Old Watchtower | 旧騎士団監視塔 |
| 522 | SPOT_NAME_522 | Lighthouse Old Well | 灯台下の古井戸 |
| 523 | SPOT_NAME_523 | Le Karvas Salto | レ・カルバス・サルトー |
| 524 | SPOT_NAME_524 | Outside | 外に出る |
| 525 | SPOT_NAME_525 | Drawan Church | ドラワン教会 |
| 526 | SPOT_NAME_526 | East Zandora Ruins | 東ザンドラ廃墟群 |
| 527 | SPOT_NAME_527 | Zandora Lighthouse | ザンドラ灯台 |
| 528 | SPOT_NAME_528 | Mysterious Keystone | 謎の礎 |
| 529 | SPOT_NAME_529 | Tegor River | テゴル川 |
| 530 | SPOT_NAME_530 | Lake Cera | セラー湖 |
| 531 | SPOT_NAME_531 | Volden Great Mines | ボルド大鉱山 |
| 532 | SPOT_NAME_532 | Lake Inias | イニアス湖 |
| 533 | SPOT_NAME_533 | Scarred Earth | 大地の傷跡 |
| 534 | SPOT_NAME_534 | Central Square | 中央広場 |
| 535 | SPOT_NAME_535 | Shopping District | 商店区 |
| 536 | SPOT_NAME_536 | Relay Station District | 宿場区 |
| 537 | SPOT_NAME_537 | Craft Room | クラフトルーム |
| 538 | SPOT_NAME_538 | Cave Harbor | 港洞 |
| 539 | SPOT_NAME_539 | Front Gate | 大門前 |
| 540 | SPOT_NAME_540 | Zandora Chapel | ザンドラ礼拝堂 |
| 541 | SPOT_NAME_541 | Small Cave Tombs | 死者の小窟 |
| 542 | SPOT_NAME_542 | Abandoned Underground Passage | 棄てられた地下道 |
| 543 | SPOT_NAME_543 | Shrine of Resentment | 怨嗟の祠 |
| 544 | SPOT_NAME_544 | Empty Chapel | 虚ろの小堂 |
| 545 | SPOT_NAME_545 | Miners' Secret Route | 採掘師の隠れ道 |
| 546 | SPOT_NAME_546 | Forest People's Tunnel | 森民の地下道 |
| 547 | SPOT_NAME_547 | Roaring Tide Cave | 潮騒洞窟 |
| 548 | SPOT_NAME_548 | Howling Wind Cave | 風鳴り洞窟 |
| 549 | SPOT_NAME_549 | Cliff Tunnels | 断崖の坑道 |
| 550 | SPOT_NAME_550 | Volden Narrow Tunnels | ボルド小坑道 |
| 551 | SPOT_NAME_551 | Bandit Hideout | 盗賊の隠れ家 |
| 552 | SPOT_NAME_552 | Fiend's Cavern | 悪鬼の岩窟 |
| 553 | SPOT_NAME_553 | Mysree Limestone Cave | ミスリウ鍾乳洞 |
| 554 | SPOT_NAME_554 | Demon's Den | 魔獣の巣穴 |
| 555 | SPOT_NAME_555 | Hunters' Secret Passage | 狩人の抜け穴 |
| 556 | SPOT_NAME_556 | Secret Bowmaker's Home | 秘弓師の住居 |
| 557 | SPOT_NAME_557 | Dark Green Terrace | 深緑のテラス |
| 558 | SPOT_NAME_558 | Sacred Spring Terrace | 霊泉のテラス |
| 559 | SPOT_NAME_559 | Sunset Terrace | 斜陽のテラス |
| 560 | SPOT_NAME_560 | Moonlight Terrace | 月影のテラス |
| 561 | SPOT_NAME_561 | Sacred Tree Terrace | 聖樹のテラス |
| 562 | SPOT_NAME_562 | Knights' Old Route | 旧騎士団連絡路 |
| 563 | SPOT_NAME_563 | Knights' Old Storehouse | 旧騎士団資材庫 |
| 564 | SPOT_NAME_564 | Lakeside Cellar | 湖岸地下室 |
| 565 | SPOT_NAME_565 | Dreed Waterway Ruins | ドリード水路跡 |
| 566 | SPOT_NAME_566 | Kinoza Flood Control Channel | キノザ治水路 |
| 567 | SPOT_NAME_567 | Tegor Flood Control Channel | テゴル治水路 |
| 568 | SPOT_NAME_568 | Old Underground Laboratory | 旧地下実験所 |
| 569 | SPOT_NAME_569 | Training Chapel | 修練の祠 |
| 570 | SPOT_NAME_570 | Valley Chapel | 渓谷の小堂 |
| 571 | SPOT_NAME_571 | Mysree Grove Shrine | 標の祠　ミスリウ森林深部 |
| 572 | SPOT_NAME_572 | Summit Chapel | 山頂の小堂 |
| 573 | SPOT_NAME_573 | Zandora Wastelands Shrine | 標の祠　ザンドラ禁域 |
| 574 | SPOT_NAME_574 | Lone House in the Forest | 森の一軒家 |
| 575 | SPOT_NAME_575 | Ivan's Lodge | イヴァンの山小屋 |
| 576 | SPOT_NAME_576 | Lone House in the Valley | 渓谷の一軒家 |
| 577 | SPOT_NAME_577 | Hermit's House | 隠者の家 |
| 578 | SPOT_NAME_578 | Audience Chamber | 謁見の間 |
| 579 | SPOT_NAME_579 | Blocked Passage | 開かずの路 |
| 580 | SPOT_NAME_580 | Abandoned Well on Hidell Road | ハイデル街道の枯れ井戸 |
| 581 | SPOT_NAME_581 | Plains Abandoned House Cellar | 平原の廃墟地下室 |
| 582 | SPOT_NAME_582 | Abandoned House Cellar | 廃屋の地下室 |
| 583 | SPOT_NAME_583 | Tel's Withered Well | テルの枯れ井戸 |
| 585 | SPOT_NAME_585 | Seaside Cellar | 海辺の地下室 |
| 586 | SPOT_NAME_586 | Beach Underground Stores | 浜辺の地下保管庫 |
| 588 | SPOT_NAME_588 | Supply Store Ruins | 廃墟の食糧庫 |
| 589 | SPOT_NAME_589 | Wine Cellar Ruins | 崩れかけたワイン庫 |
| 590 | SPOT_NAME_590 | Sealed Old Well | 閉ざされた古井戸 |
| 591 | SPOT_NAME_591 | Knights' Old Guardhouse | 旧騎士団詰め所 |
| 592 | SPOT_NAME_592 | Forest Ruins Cellar | 森の廃墟地下 |
| 593 | SPOT_NAME_593 | Fairy's Withered Well | 妖精の枯れ井戸 |
| 594 | SPOT_NAME_594 | Deep Water's Edge | 水陰の淵辺 |
| 595 | SPOT_NAME_595 | Blue Waterway | 蒼水路 |
| 596 | SPOT_NAME_596 | Groaning Old Well | 呻きの枯れ井戸 |
| 598 | SPOT_NAME_598 | Betland Cemetery | バートランド墓地 |
| 599 | SPOT_NAME_599 | Ruins Cellar | 廃墟の地下室 |
| 600 | SPOT_NAME_600 | Dry Underground Stores | 乾いた地下倉庫 |
| 601 | SPOT_NAME_601 | Boulder (The Ark) | 大石塊(アーク) |
| 602 | SPOT_NAME_602 | Decaying Well | 朽ちかけた井戸 |
| 604 | SPOT_NAME_604 | Neophyte's Cellar | 術師の地下泉 |
| 605 | SPOT_NAME_605 | Lighthouse Underground Stores | 灯台の地下倉庫 |
| 606 | SPOT_NAME_606 | West Mysree Bridge | 西ミスリウ橋 |
| 607 | SPOT_NAME_607 | Foul Water Channel | 不浄の地下水道 |
| 608 | SPOT_NAME_608 | Lakebottom Connecting Passage | 湖底連絡路 |
| 609 | SPOT_NAME_609 | Sealed Sepulcher | 封じの玄室 |
| 610 | SPOT_NAME_610 | Alchemy Laboratory | 錬金研究室 |
| 611 | SPOT_NAME_611 | Palace Plaza | 宮殿前広場 |
| 612 | SPOT_NAME_612 | Mergan Alchemdia | メルガン・アルケミデア |
| 613 | SPOT_NAME_613 |  | 聖獣の間 |
| 614 | SPOT_NAME_614 | Roaring Demon Bridge | 鬼鳴き橋 |
| 615 | SPOT_NAME_615 | Bloodwater Bank | 血すすぎ河原 |
| 616 | SPOT_NAME_616 | The Black Wolves' Hideout | 黒狼団のアジト |
| 617 | SPOT_NAME_617 | Hidden Beach | 隠れ浜 |
| 618 | SPOT_NAME_618 | Birdcall Rock | 鳥寄せ岩 |
| 619 | SPOT_NAME_619 | Goblin Camp | 小鬼の野営地 |
| 620 | SPOT_NAME_620 | Deserted Village of Ruflow | 廃村ルフロー |
| 621 | SPOT_NAME_621 | Blue Claw Beach | 青爪浜 |
| 622 | SPOT_NAME_622 | Forest Goblins' Village | 森小人の集落 |
| 623 | SPOT_NAME_623 | The Roaring Ape's Territory | 唸り猿の縄張り |
| 624 | SPOT_NAME_624 | Abattoir | 肉裂き館 |
| 625 | SPOT_NAME_625 | The Pig-Eater's Den | 豚喰いのねぐら |
| 626 | SPOT_NAME_626 | Mountainside Battlefield | 山腹の野戦場 |
| 627 | SPOT_NAME_627 | The Giant Eagle's Treasure Hoard | 巨鷲の宝物溜め |
| 628 | SPOT_NAME_628 | White Sands Riverbank | 白砂河原 |
| 629 | SPOT_NAME_629 | Dreed Watchtower | ドリード監視塔 |
| 630 | SPOT_NAME_630 | The Songstress' Cliff Perch | 歌姫の崖座 |
| 631 | SPOT_NAME_631 | Poachers' Camp | 密猟者のキャンプ |
| 632 | SPOT_NAME_632 | Inias Wetlands | イニアス湿地帯 |
| 633 | SPOT_NAME_633 | Nameless Deserted Village | 名もなき廃村 |
| 634 | SPOT_NAME_634 | The Giant's Bed | 巨人の寝床 |
| 635 | SPOT_NAME_635 | Groan Nos | グローン・ノス |
| 636 | SPOT_NAME_636 | Elnea Spring | エルネア・スプリング |
| 637 | SPOT_NAME_637 | Sazu Deenan | サーズ・ディナン |
| 638 | SPOT_NAME_638 | Lakeside Ruins | 湖岸の廃墟 |
| 639 | SPOT_NAME_639 | Betland Bridge | バートランド大橋 |
| 640 | SPOT_NAME_640 | Lake Cera Ship Graveyard | セラー湖船墓場 |
| 641 | SPOT_NAME_641 | Fortress Front: Barbed Line | 砦前・千本棘の陣 |
| 642 | SPOT_NAME_642 | Demon Dog Kennel | 魔犬養育所 |
| 643 | SPOT_NAME_643 | Gardnox Patrol Area | ガルドノック哨戒地 |
| 644 | SPOT_NAME_644 | Twin Wheel Valley | 双輪の谷 |
| 645 | SPOT_NAME_645 | South Mergoda Ruins | 南メルゴダ遺跡群 |
| 646 | SPOT_NAME_646 | Banded Haunt | バンデッドホーント |
| 647 | SPOT_NAME_647 | Orc Remnants Camp | オーク残党宿営地 |
| 648 | SPOT_NAME_648 | Black Abyss Valley | 黒淵谷 |
| 649 | SPOT_NAME_649 | Odd Rock Valley | 奇岩谷 |
| 650 | SPOT_NAME_650 | East Zandora Ruins | 東ザンドラ廃墟群 |
| 651 | SPOT_NAME_651 | Garden of Curses | 呪詛の庭 |
| 652 | SPOT_NAME_652 | Ancient Place of Rituals | 古の祭祀場 |
| 653 | SPOT_NAME_653 | Kinoza Mineral Springs | キノザ鉱泉 |
| 654 | SPOT_NAME_654 | Mergoda Lower Level: Previous Foundation | メルゴダ下層　礎前 |
| 655 | SPOT_NAME_655 | Mergoda Royal Palace Level: Empty Court | メルゴダ王宮層　空庭 |
| 656 | SPOT_NAME_656 | Mergoda Lower Level: Abundant Ruins | メルゴダ下層　廃墟群 |
| 657 | SPOT_NAME_657 |  | 錬金研究棟 |
| 658 | SPOT_NAME_658 |  | 軍事演習棟 |
| 659 | SPOT_NAME_659 |  | 王の間 |
| 660 | SPOT_NAME_660 | Spring of Healing | 癒しの泉 |
| 661 | SPOT_NAME_661 | Spring of Vitality | 活力の泉 |
| 662 | SPOT_NAME_662 | Spring of Abundance | 豊穣の泉 |
| 663 | SPOT_NAME_663 | Partly-Dug Well | 掘削中の井戸 |
| 664 | SPOT_NAME_664 | Theodor's Alchemy Workshop | テオドール錬金工房 |
| 665 | SPOT_NAME_665 |  | 囚われし戦徒の間 |
| 666 | SPOT_NAME_666 | Depths of the Rift | リムの淵辺 |
| 667 | SPOT_NAME_667 | Mergoda Ruins: Lower Level | 亡都メルゴダ　下層 |
| 668 | SPOT_NAME_668 | Mergoda Ruins: Royal Palace Level | 亡都メルゴダ　王宮層 |
| 669 | SPOT_NAME_669 | Keening Well | 啼き井戸 |
| 670 | SPOT_NAME_670 | The Second Ark | 第二のアーク |
| 671 | SPOT_NAME_671 | The Third Ark | 第三のアーク |
| 672 | SPOT_NAME_672 | The White Dragon Temple (Front Gate) | 白竜神殿レーゼ（大門前） |
| 673 | SPOT_NAME_673 | The White Dragon Temple (Central Square) | 白竜神殿レーゼ（中央広場） |
| 674 | SPOT_NAME_674 | Roaring Tide Hidden Chamber | 潮騒の隠れ部屋 |
| 675 | SPOT_NAME_675 | Knights' Depot Ruins | 騎士団補給所跡 |
| 676 | SPOT_NAME_676 | Dreed Connecting Passage | ドリード連絡路 |
| 677 | SPOT_NAME_677 |  | 波打ちの門洞 |
| 678 | SPOT_NAME_678 | Waterfall Great Cavern | 瀑布の大岩窟 |
| 679 | SPOT_NAME_679 |  | 臥竜のうろ |
| 680 | SPOT_NAME_680 |  | 水流制御室 |
| 681 | SPOT_NAME_681 |  | 聖滝の間 |
| 682 | SPOT_NAME_682 |  | 中央大水廊 |
| 683 | SPOT_NAME_683 | Bloodbane Isle | 魔赤島 |
| 684 | SPOT_NAME_684 | Bloodbane Isle Precipice | 魔赤島・絶崖 |
| 685 | SPOT_NAME_685 | Bloodbane Isle Summit | 魔赤島・山頂 |
| 686 | SPOT_NAME_686 | Arisen's Room | 覚者の自室 |
| 687 | SPOT_NAME_687 | Expedition Garrison | 調査隊駐屯地 |
| 688 | SPOT_NAME_688 | Clan Hall | クラン拠点 |
| 689 | SPOT_NAME_689 | The Ark's Lower Level | アーク　裏層 |
| 690 | SPOT_NAME_690 | Moltova Ruins | モルトバ遺跡 |
| 691 | SPOT_NAME_691 | Ancient Burial Mound | ミスリウ古墳墓 |
| 692 | SPOT_NAME_692 | Misty Illusion Terrace | 霧幻のテラス |
| 693 | SPOT_NAME_693 | Scorching Blocked Passage | 灼熱の封鎖道 |
| 694 | SPOT_NAME_694 | Penitentiary | 罪人の修獄 |
| 695 | SPOT_NAME_695 | Leo's Hideout | レオのアジト |
| 696 | SPOT_NAME_696 | Dreed Connecting Passage | ドリード連絡路 |
| 697 | SPOT_NAME_697 | Heavenly Terrace | 飛天のテラス |
| 698 | SPOT_NAME_698 | Forsaken Well | 見捨てられた井戸 |
| 700 | SPOT_NAME_700 | Pit of Screams | 叫びの竪穴 |
| 701 | SPOT_NAME_701 | Mysterious Mausoleum | 幽玄の霊堂 |
| 702 | SPOT_NAME_702 | Secret Proving Ground | 秘匿の実験場 |
| 703 | SPOT_NAME_703 | Gardnox Wastewater Tunnel | ガルドノック廃水廊 |
| 704 | SPOT_NAME_704 | Infected Den | 侵食魔の巣窟 |
| 705 | SPOT_NAME_705 | Frigid Ancient Passage | 氷気の遺路 |
| 706 | SPOT_NAME_706 | Cesspool of Filth | 不浄の掃き溜め |
| 707 | SPOT_NAME_707 | Crypt of Murmurs | せせらぎの地下聖堂 |
| 708 | SPOT_NAME_708 | Picturesque Grotto | 群像の岩屋 |
| 709 | SPOT_NAME_709 | Infected Den Depths | 侵食魔の巣窟　奥底 |
| 710 | SPOT_NAME_710 | Waterfall Echo Cavern | 滝鳴洞穴 |
| 711 | SPOT_NAME_711 | Dried Well by the Tower | 小塔傍の枯れ井戸 |
| 712 | SPOT_NAME_712 | Sunlit Underground Cave | 陽射す地下洞 |
| 713 | SPOT_NAME_713 | The Tunnel across the Bridge | 橋向かいの坑道 |
| 714 | SPOT_NAME_714 | Fungal Colony Caves | 菌糸の襲窟 |
| 715 | SPOT_NAME_715 | Blade Scarred Path | 刃擦れの細道 |
| 717 | SPOT_NAME_717 |  | 腐臭の溜まり場 |
| 719 | SPOT_NAME_719 | Peddler's Peril | 行商人の難所 |
| 721 | SPOT_NAME_721 |  | 鉱山の大踊り場 |
| 723 | SPOT_NAME_723 | Foreign Cape | 異邦の岬 |
| 724 | SPOT_NAME_724 | Deep Misty Woods | 霧たなびく深森 |
| 726 | SPOT_NAME_726 | Wispy Wasteland | 薄煙の荒れ地 |
| 728 | SPOT_NAME_728 | Big Tree Dell | 大樹の広場 |
| 730 | SPOT_NAME_730 | War Demons' Encampment | 戦鬼の陣屋 |
| 732 | SPOT_NAME_732 | Fanatic's Hiding Ground | 狂信者の潜伏地 |
| 734 | SPOT_NAME_734 | Weeping Corpse Ground | 屍のすすり泣く地 |
| 735 | SPOT_NAME_735 | Corrupted Ground Facing the Waterfall | 滝を臨む蝕地 |
| 736 | SPOT_NAME_736 | Predators' Lowland | 捕食者たちの低地 |
| 759 | SPOT_NAME_759 | Spirit Arts Hut | 武霊の庵 |
| 771 | SPOT_NAME_771 |  | 眺樹の丘 |
| 803 | SPOT_NAME_803 |  | 聖遺の塔 |
| 804 | SPOT_NAME_804 | North Hidell Plains | ハイデル平原 北側 |
| 805 | SPOT_NAME_805 | South Breya Coast | ブリア海岸 南側 |
| 806 | SPOT_NAME_806 | East Mysree Forest | ミスリウ森林 東側 |
| 807 | SPOT_NAME_807 | North Volden Mines | ボルド鉱山 北側 |
| 808 | SPOT_NAME_808 | West Dowe Valley | ダウ渓谷 西側 |
| 809 | SPOT_NAME_809 | Temple of Purification Lakeside | 禊の神殿 湖畔 |
| 810 | SPOT_NAME_810 | West Zandora Wastelands | ザンドラ禁域 西側 |
| 813 | SPOT_NAME_813 | Bowered Stone Statues | 石像立つ木陰 |
| 814 | SPOT_NAME_814 | Wing Wind Plateau | 翼風高原 |
| 815 | SPOT_NAME_815 | Recrudescent Beach | 再帰の浜辺 |
| 816 | SPOT_NAME_816 | Bloodbane Isle Precipice | 魔赤島・絶崖 |
| 817 | SPOT_NAME_817 | Before the Ark | アーク前 |
| 818 | SPOT_NAME_818 | Tavern | 酒場 |
| 819 | SPOT_NAME_819 | Beauty Salon | 美容院前 |
| 820 | SPOT_NAME_820 | Misty Illusion Terrace Surface Level | 霧幻のテラス　浅層 |
| 821 | SPOT_NAME_821 | Misty Illusion Terrace Middle Level | 霧幻のテラス　中層 |
| 822 | SPOT_NAME_822 | Misty Illusion Terrace Deepest Level | 霧幻のテラス　深層 |
| 823 | SPOT_NAME_823 | Gurgling Meditation Temple | 水声の瞑堂 |
| 824 | SPOT_NAME_824 | Infected Den Byway | 侵食魔の巣窟　脇道 |
| 825 | SPOT_NAME_825 | The Rift's Inner Depths | 異界の狭間　深層部 |
| 826 | SPOT_NAME_826 | Knights' Depot Ruins | 騎士団補給所跡 |
| 828 | SPOT_NAME_828 |  | アーク　裏層　貯蔵所 |
| 829 | SPOT_NAME_829 |  | アーク　裏層　宝物庫 |
| 830 | SPOT_NAME_830 | Infected Den Byway | 侵食魔の巣窟　脇道 |
| 831 | SPOT_NAME_831 |  | 灼熱の封鎖道　脇道 |
| 832 | SPOT_NAME_832 | Frigid Ancient Passage Depths | 氷気の遺路　深部 |
| 833 | SPOT_NAME_833 |  | モルトバ遺跡　左路 |
| 834 | SPOT_NAME_834 |  | モルトバ遺跡　右路 |
| 835 | SPOT_NAME_835 | Misty Illusion Terrace Surface Level | 霧幻のテラス　浅層 |
| 836 | SPOT_NAME_836 | Misty Illusion Terrace Middle Level | 霧幻のテラス　中層 |
| 837 | SPOT_NAME_837 | Misty Illusion Terrace Deepest Level | 霧幻のテラス　深層 |
| 838 | SPOT_NAME_838 | Infected Den Depths Deepest Level | 侵食魔の巣窟　奥底　深層 |
| 839 | SPOT_NAME_839 | The Rift's Inner Depths: Left Pool | 異界の狭間・深層部　左淵 |
| 840 | SPOT_NAME_840 | The Rift's Inner Depths: Right Pool | 異界の狭間・深層部　右淵 |
| 841 | SPOT_NAME_841 | Waterfall Echo Cavern East | 滝鳴洞穴　東 |
| 842 | SPOT_NAME_842 | Waterfall Echo Cavern West | 滝鳴洞穴　西 |
| 843 | SPOT_NAME_843 | Waterfall Echo Cavern North | 滝鳴洞穴　北 |
| 844 | SPOT_NAME_844 | Waterfall Echo Cavern South | 滝鳴洞穴　南 |
| 845 | SPOT_NAME_845 | Fungal Colony Caves Byway | 菌糸の襲窟　脇道 |
| 846 | SPOT_NAME_846 | Fungal Colony Caves Limestone Passage | 菌糸の襲窟　鍾乳通路 |
| 847 | SPOT_NAME_847 | Fungal Colony Caves Middle Level | 菌糸の襲窟　中層 |
| 848 | SPOT_NAME_848 | Fungal Colony Caves Deepest Level | 菌糸の襲窟　深層 |
| 849 | SPOT_NAME_849 | The Tunnel across the Bridge: Hall | 橋向かいの坑道　広間 |
| 850 | SPOT_NAME_850 | The Tunnel across the Bridge: Ore Passage | 橋向かいの坑道　鉱石路 |
| 851 | SPOT_NAME_851 | The Tunnel across the Bridge: Limestone Cave | 橋向かいの坑道　鍾乳洞 |
| 852 | SPOT_NAME_852 | Gardnox Wastewater Tunnel Depths | ガルドノック廃水廊　深部 |
| 853 | SPOT_NAME_853 | Secret Proving Ground Middle Level | 秘匿の実験場　中層 |
| 854 | SPOT_NAME_854 | Secret Proving Ground Deepest Level | 秘匿の実験場　深層 |
| 855 | SPOT_NAME_855 | Heavenly Terrace Depths | 飛天のテラス　深層 |
| 856 | SPOT_NAME_856 | Ancient Burial Mound: Chamber of Immortality | ミスリウ古墳墓　不死の間 |
| 857 | SPOT_NAME_857 | Ancient Burial Mound: Chamber of Hunting | ミスリウ古墳墓　狩猟の間 |
| 858 | SPOT_NAME_858 | Mysterious Mausoleum Middle Level | 幽玄の霊堂　中層 |
| 859 | SPOT_NAME_859 | Mysterious Mausoleum Deepest Level | 幽玄の霊堂　深層 |
| 860 | SPOT_NAME_860 | The Ark's Lower Level: Dangerous Area | アーク　裏層　危険区域 |
| 861 | SPOT_NAME_861 | Infected Den Depths: Dangerous Area | 侵食魔の巣窟　奥底　危険区域 |
| 862 | SPOT_NAME_862 | The Tunnel across the Bridge: Dangerous Area | 橋向かいの坑道　危険区域 |
| 863 | SPOT_NAME_863 | Scorching Blocked Passage: Dangerous Area | 灼熱の封鎖道　危険区域 |
| 864 | SPOT_NAME_864 | Frigid Ancient Passage: Dangerous Area | 氷気の遺路　　危険区域 |
| 865 | SPOT_NAME_865 | Moltova Ruins: Dangerous Area | モルトバ遺跡　危険区域 |
| 866 | SPOT_NAME_866 | Gardnox Wastewater Tunnel: Dangerous Area | ガルドノック廃水廊　危険区域 |
| 867 | SPOT_NAME_867 | Pit of Screams: Dangerous Area | 叫びの竪穴　危険区域 |
| 868 | SPOT_NAME_868 | Forsaken Well: Dangerous Area | 見捨てられた井戸　危険区域 |
| 869 | SPOT_NAME_869 | Secret Proving Ground: Dangerous Area | 秘匿の実験場　危険区域 |
| 870 | SPOT_NAME_870 | Misty Illusion Terrace: Dangerous Area | 霧幻のテラス　危険区域 |
| 871 | SPOT_NAME_871 | Ancient Burial Mound: Dangerous Area | ミスリウ古墳墓　危険区域 |
| 872 | SPOT_NAME_872 | Penitentiary: Dangerous Area | 罪人の修獄　危険区域 |
| 873 | SPOT_NAME_873 | Mysterious Mausoleum: Dangerous Area | 幽玄の霊堂　危険区域 |
| 874 | SPOT_NAME_874 | Heavenly Terrace: Dangerous Area | 飛天のテラス　危険区域 |
| 875 | SPOT_NAME_875 | Mergodan Residence | メルゴダ民の住居 |
| 876 | SPOT_NAME_876 | Protectors' Hut | 守り人の庵 |
| 877 | SPOT_NAME_877 | Dana | ダナ |
| 878 | SPOT_NAME_878 | Morfall | モルフォール |
| 879 | SPOT_NAME_879 | Grindua | グリンデュア |
| 880 | SPOT_NAME_880 | Sanctuary | 聖域 |
| 881 | SPOT_NAME_881 | Elan Water Grove | エラン水林 |
| 882 | SPOT_NAME_882 | Farana Plains | ファーラナ平原 |
| 883 | SPOT_NAME_883 | Morrow Forest | モロー樹林 |
| 884 | SPOT_NAME_884 | Kingal Canyon | キンガル峡谷 |
| 885 | SPOT_NAME_885 |  | 始まりの洞　集いの間 |
| 886 | SPOT_NAME_886 | Path to Morrow | モローへの小路 |
| 887 | SPOT_NAME_887 | Dancing Rainbow Cave | 虹舞い洞窟 |
| 888 | SPOT_NAME_888 | Wisteria Arbor Withering Well | 藤棚の枯井戸 |
| 889 | SPOT_NAME_889 | Jungle Limestone Caves | 密林の鍾乳洞 |
| 890 | SPOT_NAME_890 |  | 旧船頭寄合所 |
| 891 | SPOT_NAME_891 | Elan Quarry Cave | エラン採石洞 |
| 892 | SPOT_NAME_892 |  | キンガル遺跡路 |
| 893 | SPOT_NAME_893 | Danandell Cave | ダナンデール洞窟 |
| 894 | SPOT_NAME_894 | Farana Ruins | ファーラナ遺跡 |
| 895 | SPOT_NAME_895 | Magusas Ancient Watercourse | マグサス古水路 |
| 896 | SPOT_NAME_896 | Vegasa Corridor | ヴェイガサス回廊 |
| 897 | SPOT_NAME_897 | Valtable Hall | ヴァルテブル・ホール |
| 898 | SPOT_NAME_898 |  | タラーテ集水路 |
| 899 | SPOT_NAME_899 |  | タラーテ集水路 |
| 900 | SPOT_NAME_900 |  | 知恵の小塔 |
| 901 | SPOT_NAME_901 |  | 聖河の遺跡 |
| 902 | SPOT_NAME_902 |  | 精霊竜のねぐら |
| 903 | SPOT_NAME_903 |  | ダナウィンの挑堂 |
| 904 | SPOT_NAME_904 | Manun Village | マヌンの集落 |
| 905 | SPOT_NAME_905 |  | 始まりの洞 |
| 906 | SPOT_NAME_906 | Morrow Cavern | モローケイヴァン |
| 907 | SPOT_NAME_907 |  | 侵鬼の洞穴 |
| 908 | SPOT_NAME_908 | Sauzanel Infected Woods | サウザネル侵林 |
| 909 | SPOT_NAME_909 |  | ディプニエ大侵林 |
| 910 | SPOT_NAME_910 |  | ノーザナス侵林 |
| 911 | SPOT_NAME_911 | Nebula Temple | ネビュラ小神殿 |
| 912 | SPOT_NAME_912 | Shadolean Great Temple | シェドレアン大神殿 |
| 913 | SPOT_NAME_913 | Grinmel Ruins | グリンメル遺跡 |
| 914 | SPOT_NAME_914 |  | アンビュロス大遺跡 |
| 915 | SPOT_NAME_915 |  | ハディン地下古道 |
| 916 | SPOT_NAME_916 |  | 古代地下宮 |
| 917 | SPOT_NAME_917 | Deserted Village of Nabado | 廃村ナバド |
| 918 | SPOT_NAME_918 | Old Residence Ruins | 古住居遺跡 |
| 919 | SPOT_NAME_919 | Old Arena | 旧闘技場跡地 |
| 920 | SPOT_NAME_920 | Newts' Burrow | ニュートの巣穴 |
| 921 | SPOT_NAME_921 |  | 鎧幽の巨岩 |
| 922 | SPOT_NAME_922 | Shell Dragon's Bog | 甲竜の湿原 |
| 923 | SPOT_NAME_923 |  | ファーラナ中央洲 |
| 924 | SPOT_NAME_924 |  | 大翼の谷 |
| 925 | SPOT_NAME_925 | Purple Flower Garden | 紫花の園 |
| 926 | SPOT_NAME_926 |  | 喧噪の跡地 |
| 928 | SPOT_NAME_928 | Water Beasts' Habitat | 水獣の棲み処 |
| 929 | SPOT_NAME_929 | Demon Wolf Territory | 魔狼の縄張り |
| 930 | SPOT_NAME_930 | Buzzing Plateau | 羽音の高台 |
| 931 | SPOT_NAME_931 | Forgotten Abandoned Village | 忘却の廃村 |
| 932 | SPOT_NAME_932 | Iridescent Waterfall | 彩光の滝 |
| 933 | SPOT_NAME_933 |  | 木漏れ日の川辺 |
| 934 | SPOT_NAME_934 |  | エラン大門前 |
| 935 | SPOT_NAME_935 |  | 訪いの広場 |
| 936 | SPOT_NAME_936 |  | 賢者の墓標 |
| 937 | SPOT_NAME_937 |  | 侵染の窪地 |
| 938 | SPOT_NAME_938 |  | 森精の隠れ家 |
| 939 | SPOT_NAME_939 |  | 欠緑の林 |
| 940 | SPOT_NAME_940 | Pixies' Camp | ピクシーズキャンプ |
| 941 | SPOT_NAME_941 |  | 廃村エスリグ |
| 942 | SPOT_NAME_942 |  | モロー古跡 |
| 943 | SPOT_NAME_943 |  | 立ち病みの森 |
| 944 | SPOT_NAME_944 |  | 暗樹の大淵 |
| 945 | SPOT_NAME_945 |  | キンガル西岸 |
| 946 | SPOT_NAME_946 | Crushing Rock Riverbank | 岩砕きの河岸 |
| 947 | SPOT_NAME_947 |  | 腐肉のほとり |
| 948 | SPOT_NAME_948 |  | 大神殿前広場 |
| 949 | SPOT_NAME_949 |  | 水底の古道 |
| 950 | SPOT_NAME_950 |  | 廃村クラーハ |
| 952 | SPOT_NAME_952 | Sanctuary Gate | 聖域の門 |
| 953 | SPOT_NAME_953 |  | 円形舞踊場 |
| 955 | SPOT_NAME_955 | Shadolean Great Temple Treasury | シェドレアン大神殿　宝物庫 |
| 956 | SPOT_NAME_956 |  | 殲滅指定区域　右方 |
| 957 | SPOT_NAME_957 |  | 殲滅指定区域　左方 |
| 958 | SPOT_NAME_958 |  | 滝裏の青洞 |
| 959 | SPOT_NAME_959 |  | イヴァノスの塔 |
| 960 | SPOT_NAME_960 |  | 聖雫の間 |
| 961 | SPOT_NAME_961 | Farana Plains Center | ファーラナ平原 中央 |
| 962 | SPOT_NAME_962 | Wharf | 船着き場 |
| 963 | SPOT_NAME_963 | Elan Water Grove Depths | エラン水林 深層 |
| 964 | SPOT_NAME_964 | Morrow Forest Depths | モロー樹林 深層 |
| 965 | SPOT_NAME_965 | Kingal Canyon Depths | キンガル峡谷 深層 |
| 966 | SPOT_NAME_966 | Clan Hall | クラン拠点 |
| 967 | SPOT_NAME_967 |  | 殲滅指定区域　最奥下層 |
| 968 | SPOT_NAME_968 |  | 殲滅指定区域　最奥上層右 |
| 969 | SPOT_NAME_969 |  | 殲滅指定区域　最奥上層左 |
| 970 | SPOT_NAME_970 |  | シェドレアン大神殿　最奥前 |
| 971 | SPOT_NAME_971 | Danandell Cave Passage | ダナンデール洞窟　通路 |
| 972 | SPOT_NAME_972 | Danandell Cave Depths | ダナンデール洞窟　深部 |
| 973 | SPOT_NAME_973 | Danandell Cave Innermost Depths | ダナンデール洞窟　最深部 |
| 974 | SPOT_NAME_974 | Shadolean Great Temple Center | シェドレアン大神殿　中央部 |
| 975 | SPOT_NAME_975 | Farana Ruins Depths | ファーラナ遺跡　深部 |
| 976 | SPOT_NAME_976 | Dancing Rainbow Cave Depths | 虹舞い洞窟　深部 |
| 977 | SPOT_NAME_977 |  | 侵鬼の洞穴　中央通路 |
| 978 | SPOT_NAME_978 |  | 侵鬼の洞穴　最深部 |
| 979 | SPOT_NAME_979 | Nebula Temple Center | ネビュラ小神殿　中央部 |
| 980 | SPOT_NAME_980 | Nebula Temple Corridor | ネビュラ小神殿　回廊 |
| 981 | SPOT_NAME_981 | Nebula Temple Depths | ネビュラ小神殿　深部 |
| 982 | SPOT_NAME_982 | Magusas Ancient Watercourse: Hidden Passage | マグサス古水路　隠し通路 |
| 983 | SPOT_NAME_983 | Magusas Ancient Watercourse: Wastewater Processing Site | マグサス古水路　排水処理場 |
| 984 | SPOT_NAME_984 | Wisteria Arbor Withering Well Center Passage | 藤棚の枯井戸　中央通路 |
| 985 | SPOT_NAME_985 | Wisteria Arbor Withering Well Innermost Depths | 藤棚の枯井戸　最深部 |
| 986 | SPOT_NAME_986 | Grinmel Ruins Center Passage | グリンメル遺跡　中央通路 |
| 987 | SPOT_NAME_987 |  | グリンメル遺跡　中深部 |
| 988 | SPOT_NAME_988 | Grinmel Ruins Innermost Depths | グリンメル遺跡　最深部 |
| 989 | SPOT_NAME_989 | Morrow Cavern Depths | モローケイヴァン　深部 |
| 990 | SPOT_NAME_990 | Morrow Cavern Innermost Depths | モローケイヴァン　最深部 |
| 991 | SPOT_NAME_991 | Jungle Limestone Caves Depths | 密林の鍾乳洞　深部 |
| 992 | SPOT_NAME_992 | Vegasa Corridor Left Passage | ヴェイガサス回廊　左通路 |
| 993 | SPOT_NAME_993 | Vegasa Corridor Right Passage | ヴェイガサス回廊　右通路 |
| 994 | SPOT_NAME_994 | Vegasa Corridor Center Passage | ヴェイガサス回廊　中央通路 |
| 995 | SPOT_NAME_995 | Valtable Hall Underground | ヴァルテブル・ホール　地下 |
| 996 | SPOT_NAME_996 | Valtable Hall Deep Underground | ヴァルテブル・ホール　地下深部 |
| 997 | SPOT_NAME_997 | Valtable Hall Deepest Underground | ヴァルテブル・ホール　地下最深部 |
| 998 | SPOT_NAME_998 | Valtable Hall Upper Area | ヴァルテブル・ホール　上部 |
| 999 | SPOT_NAME_999 |  | 旧船頭寄合所　中央広場 |
| 1000 | SPOT_NAME_1000 |  | 旧船頭寄合所　深部通路 |
| 1001 | SPOT_NAME_1001 |  | 旧船頭寄合所　最深部 |
| 1002 | SPOT_NAME_1002 |  | アンビュロス大遺跡　中央部 |
| 1003 | SPOT_NAME_1003 |  | アンビュロス大遺跡　深部 |
| 1004 | SPOT_NAME_1004 |  | タラーテ集水路　中央通路 |
| 1005 | SPOT_NAME_1005 |  | タラーテ集水路　最深部 |
| 1006 | SPOT_NAME_1006 |  | 聖河の遺跡　中央通路 |
| 1007 | SPOT_NAME_1007 |  | 聖河の遺跡　中心部 |
| 1008 | SPOT_NAME_1008 |  | エラン採石洞　中央部 |
| 1009 | SPOT_NAME_1009 | Elan Quarry Cave Innermost Depths | エラン採石洞　最深部 |
| 1010 | SPOT_NAME_1010 |  | ハディン地下古道　中央部 |
| 1011 | SPOT_NAME_1011 |  | ハディン地下古道　深部 |
| 1012 | SPOT_NAME_1012 |  | 古代地下宮　2階 |
| 1013 | SPOT_NAME_1013 |  | 古代地下宮　最深部 |
| 1014 | SPOT_NAME_1014 |  | 古代地下宮　隠し部屋 |
| 1015 | SPOT_NAME_1015 | Dancing Rainbow Cave: Dangerous Area | 虹舞い洞窟　危険区域 |
| 1016 | SPOT_NAME_1016 | Grinmel Ruins: Dangerous Area | グリンメル遺跡　危険区域 |
| 1017 | SPOT_NAME_1017 | Morrow Cavern: Dangerous Area | モローケイヴァン　危険区域 |
| 1018 | SPOT_NAME_1018 | Farana Ruins: Dangerous Area | ファーラナ遺跡　危険区域 |
| 1019 | SPOT_NAME_1019 |  | 旧船頭寄合所　危険区域 |
| 1020 | SPOT_NAME_1020 |  | タラーテ集水路　危険区域 |
| 1021 | SPOT_NAME_1021 |  | ハディン地下古道　危険区域 |
| 1022 | SPOT_NAME_1022 |  | ノーザナス侵林　危険区域 |
| 1023 | SPOT_NAME_1023 | Magusas Ancient Watercourse Entrance | マグサス古水路　入り口 |
| 1024 | SPOT_NAME_1024 | Magusas Ancient Watercourse Innermost | マグサス古水路　最奥 |
| 1025 | SPOT_NAME_1025 | Shopping District Alley | 商店区 裏通り |
| 1026 | SPOT_NAME_1026 | Outside the Audience Chamber | 謁見の間 手前 |
| 1027 | SPOT_NAME_1027 |  | 聖河の遺跡 船着き場 |
| 1028 | SPOT_NAME_1028 | Farana Plains Wharf | ファーラナ平原 船着き場 |
| 1029 | SPOT_NAME_1029 | Elan Water Grove Wharf | エラン水林 船着き場 |
| 1030 | SPOT_NAME_1030 | Path to Morrow Wharf | モローへの小路 船着き場 |

## Fields holding these ids

The fields whose values are these ids, each with what shows it: *Meaning* quotes the field's *Meaning* on its class page, a join is one the names above rest on, and *N of M values* counts, of the field's distinct non-zero values over the client's files, those that are ids of the space. A field that matches by its values alone is not listed, since small ids are also small counts and indices. The class pages show these fields' values with their names.

| Field | Holds | Evidence |
| --- | --- | --- |
| [`cAreaMasterSpotData`](../data-classes/gui-and-text/cAreaMasterSpotData.md)`::mSpotId` | a spot id | *Meaning* "spot's id"; 289 of 289 values |
| [`cAreaMasterSpotDetailData`](../data-classes/gui-and-text/cAreaMasterSpotDetailData.md)`::mSpotId` | a spot id | *Meaning* "by cAreaMasterSpotData::mSpotId (460 is Hidell Plains)"; 246 of 246 values |
| [`cStageToSpot`](../data-classes/stage-and-map/cStageToSpot.md)`::mSpotId` | a spot id | *Meaning* "the same ids as cWarpLocation::mSpotId", spot names; 141 of 190 values |
| [`cStartPosArea`](../data-classes/stage-and-map/cStartPosArea.md)`::mAreaId` | an area id | *Meaning* "area id" naming 1 Hidell Plains and 5 Dowe Valley; 11 of 11 values |
| [`rAreaInfo`](../resource-classes/stage-and-map/rAreaInfo.md)`::AreaId` | an area id | *Meaning* "area id" of mAreaId; 17 of 17 values |
| [`rAreaInfoStage`](../resource-classes/stage-and-map/rAreaInfoStage.md)`::AreaId` | an area id | the stage-area join of the name index (area_stage_list.ars); 17 of 17 values |
| [`rFieldAreaList`](../resource-classes/stage-and-map/rFieldAreaList.md)`::AreaId` | an area id | *Meaning* "an area id, 0 or 12 (Mergoda Ruins)" of mAreaId; 1 of 1 value |
