# Season 2 catalogue adaptation

## Ordinary board quests

From the data repository, regenerate the research file with Python 3.11+ and
7-Zip. The archive directory may contain the unpacked WACZ files instead.

```powershell
python -B -X utf8 tools/catalogue/boards.py D:/research/wiki-backups research/02030004/boards.json --seven 'C:/Program Files/7-Zip/7z.exe'
```

The [H1G board index](https://h1g.jp/dd-on/?ボードクエスト) describes two ordinary
slots and one area order for each of hunts and deliveries. The daily pages
from 2017-01-28 through 2017-02-01 record 21 boards each. Preserve duplicates.
Three hunts lack a count in the source and carry JSON null. The 05:00 JST
reset agrees with the server's 20:00 UTC boundary. These pages predate March.

The [Lestips calculator](https://donutland.jp/edl/lestips/boardquests.html)
includes later updates. Stop at Rasnite, after Manun and Ivanos. Its
80 groups list title choices, reward tuples, materials with level and AP,
and quantity choices independently. Never zip these lists by position.
Lestips describes multipliers of 1, 1.04 and 1.12 with exceptions. Their
selection rule is unknown. Use the tabulated amounts as recorded.

The candidate arrays contain exact Japanese label matches after whitespace
normalization. Items must also exist at grade zero in the March item table.
The [names reference](../../docs/reference/names/index.md) explains the
older Japanese labels and incomplete enemy coverage. Of 315 deliveries, all
resolve to one item. Of 315 hunts, 184 resolve to one enemy, 30 to several
and 101 to none. A unique enemy name alone cannot establish the group used
by the kill counter.

For identical board labels, `matching_groups` compares item and quantity.
193 deliveries match one group, 13 match two and four match none. The field
is absent for 105 observations across seven differently named locations.
Verify those aliases, especially north versus south outposts, before linking.
For example, on January 28 the temple requests three insect venoms (7836)
and two separate single small horns (7750). The venom fits the area order.
Either horn fits A or B, whose rewards differ.

Build the server fragment from the research file and March client exports.

```powershell
python -X utf8 -I tools/catalogue/board_rotation.py D:/DDON-translation/gmd.csv D:/ddon-s2-server/data/boards.rotation
```

The generator takes board IDs and areas from quest board objects in the
stage layouts. Stage 801 has two boards, with south at the larger Z.
Japanese delivery titles identify a block of 20 templates per location.
All 460 March templates must have the expected hunt or delivery marker.
Of 229 Lestips delivery title occurrences, 223 match a Japanese message
in the corresponding March block after whitespace normalization. Six
documented spelling variants resolve the rest. A match establishes a
possible title within the group, not its selection on a particular date.
Japanese ENEMY_NAME labels joined to the March enemy groups resolve all
78 dated hunt names and the additional Ivanos targets. The first enemy
represents the group on the board.

The 690 schedule IDs distinguish day, board, kind and slot. The five-day
repeat and daily title assignments are local choices. The largest count
per kind wins the area slot, with ties in source order. Three unknown
hunt counts use one. The first reward tuple in the selected pool sets
gold, XP and rift crystals. Prefer exact delivery quantities, then match
the material alone. For White Wood x14 at Mysree Grove use the level 31
area rate. The FC2 archive provides 23 complete hunt examples. Nine temple
slots match a title in the correct block plus target, level and count.
The [Kingal tables](https://h1g.jp/dd-on/?ボードクエスト/キンガル峡谷)
label their payouts as old information. Use the hunt rates for Grindua
and Ivanos separately. Other hunts borrow the nearest delivery tier.

Keep the 60 supplemental slots out of the dated observations. Manun uses
Dana's regional hunts. Ivanos uses four H1G targets with Grindua counts.
The level 70 floor agrees with Arrowgene's LightQuests settings. Its
generated schedules are excluded. Both boards take normal deliveries
from groups A and B and one area delivery from the published area pool.
Pairing area reward tiers by item level and cycling through the pools
are local choices. The Manun spelling 発砲水 resolves to 発泡水 (15945).

Season 3 stream 51 lobby packet 10188 carries flags 2245 and 2246 on
world order 70023001 (schedule 176391). The generated server fragment
registers that holder and lists both personal flags for developer unlocks.
The sole board list in the decoded sample, stream 85 packet 11308, is
for base 28. It cannot verify March title draws or rewards.

## March equipment enhancement

Run from the data repository with Python 3.11+. The first argument is the
directory containing the sibling repositories. The default destination is
`ddon-s2-server/data/workshop.local`. Use `--out` for another server data folder.
Run again with `--check` to validate an installation without writing. Restart the
server after regeneration.

```powershell
python -X utf8 -I tools/catalogue/workshop.py D:/ --seven 'C:/Program Files/7-Zip/7z.exe'
```

The importer uses these local inputs in descending precedence.

1. `ddon-data-s2/client/02030004/base/etc/itemlist.ipa.json` defines possible
   adjacent grades. Both records must be equipment with the same category,
   consecutive NameId values and a one-star increment.
2. `ddon-data-s1/client/01010004/craft_common/craft/craftrecipe2.5810D1F1.json`
   supplies the fee, materials and XP when CreateTime matches the next item ID
   and all materials exist. This resource uses CreateTime as an ID.
3. `research/wiki-backups/h1g-dd-on.7z` then `fc2-dogmaonlineyyy.7z` supply
   additional priced rows. Use `--wiki DIR` to point to uncompressed WACZ files.
   Japanese names come from `ddon-data/client/03040008/base/etc/itemlist.ipa.json`.
   Both grades must share a name and each name/grade and material must resolve
   uniquely. FC2 can label either starting or resulting grades. A bare G after
   a quantity means the price is missing. Consumables and materials are both
   eligible. Production fees are only used for the optional price model.
4. Two matching stream86 craft settings under `ddon-data/packets/decrypted_json`
   supply the dye exclusion list, filtered to March equipment IDs.

The default import gives 5,793 rows. Season 1 supplies 3,391, Haig adds 2,267
and FC2 adds 135. Haig disagrees with 116 accepted prices or material lists
and FC2 with 36. Earlier sources win. Pass `--missing PATH` for the unresolved
source IDs. Some candidates may never have been offered. Generated IDs, 350
base points and 6 XP for entries outside Season 1 are local choices.

### Sword production

Stream 86 TCP 9 packet 3365 contains 79 category 1 recipes. The importer
keeps the 60 grade-zero main weapons that exist in March. It checks rank,
price, item class and grade against the Season 3 item table, and checks
rank, price, class and category for all 273 ingredient rows. Nineteen
later outputs are absent. Bronze Sword (221) already ships in the server,
so the generated fragment adds 59 recipes. Ingredients follow SortNo,
including sparse and zero-based orders. The server renumbers them from one.

Recipe numbers, ingredients, costs, durations, rank requirements, XP and
pawn actions are Season 3 observations. March item compatibility does
not establish that the earlier service offered those recipes unchanged.
No armor production list appeared in the three archived 54.0 responses.

### Optional recovery for the local server

The installed configuration uses three optional sources. Omit a switch to
exclude its additions. Pass the same switches to `--check`. Keep the generated
catalogue outside Git.

```powershell
python -X utf8 -I tools/catalogue/workshop.py D:/ --seven 'C:/Program Files/7-Zip/7z.exe' --community D:/GitHub/Sehkah/Arrowgene.DragonsDogmaOnline.Upstream --estimate --families --family-report .cache/workshop-confidence.json
```

| Evidence | Added | Remaining |
| --- | ---: | ---: |
| Previous import | — | 2,761 |
| Published materials and prices including event consumables and alternate multiplication marks | 26 | 2,735 |
| Stable community match to an independently sourced recipe | 30 | 2,705 |
| Published materials and an estimated price | 8 | 2,697 |
| High-confidence equipment family predictions | 30 | 2,667 |

The community check reads `CraftingRecipesGradeUp.json` with Git at
[2e4bd1b0](https://github.com/sebastian-heinz/Arrowgene.DragonsDogmaOnline/commit/2e4bd1b0375bf223dead96051bc39e4269f317cb)
and [adae0743](https://github.com/sebastian-heinz/Arrowgene.DragonsDogmaOnline/commit/adae0743da8e398d7268f7f20801c9f950a7a443).
The latter explicitly generated replacements. Of 2,345 original gaps with
matching targets and usable IDs, 2,277 previously cost 1,000 G and one item
13811. Exclude that placeholder and every changed recipe. Of the 68 other
rows, 53 retained their fee and ingredients. Require an exact match to a
published recipe at the same March category, rank, grade and item price.
The comment `peer-N` identifies the source item. Shared ancestry between
wikis and community data is possible. These are reconstructions.

### Price evidence

The input is the base item's production fee from Season 1 or a unique wiki
fee. Never substitute the resale price. Divide families by SHA-256 of their
decimal base ID, keeping all grades together. The holdout column uses first
bytes below 51. The split checks consistency within the archive. The patterns
were discovered by exploring the same archive, so this is not an independent
historical validation.

| Item rank | Proposed gold per attempt | Reference exact | Holdout exact |
| --- | --- | ---: | ---: |
| 1–8 | 20% rounded up to 10 G | 2,131/2,143 | 540/540 |
| 9–12 | Same | 678/811 | 239/287 |
| 15–50 | 10% rounded down to whole G | 269/273 | 69/69 |
| 55–75 | Same | 138/181 | 44/64 |

Before optional additions, 1,424 gaps have a production fee, 71 have a
material list without a fee, and just 25 have both. Only estimate within
ranks 15–50 when at least two published recipes sharing rank, category,
grade and production fee unanimously support the prediction. This adds
four grades of Paled Heart at 20,000 G each and four of Decayed Evil Eye
at 14,000 G each. Their comments say `estimated`. The remaining gaps cannot
be filled from a price alone.

### Equipment families

The installed March catalogue contains 5,861 of 8,528 potential grade
transitions. The family step adds 30 transitions across 21 equipment lines.
Omit `--families` to preview predictions without installing any. To regenerate
the local JSON report, supply `--family-report PATH` on a normal run. Create
the destination directory first. The report stays local because it contains
material lists. `--check` compares the catalogue without writing any files.

The importer follows four transitions from each zero-star item. A family
shares the base item's category, rank, resale price and required level.
A donor must have a published recipe for the requested grade. If the target
has other published grades, each donor must match **every** such grade in
gold, material IDs and quantities. Discard the prediction if eligible donors
disagree. A conflicting material list, incompatible published fee or malformed
ingredient row also blocks the prediction. Only Season 1, Haig and FC2 rows
can serve as donors or comparison grades. New predictions cannot feed back
into the model or replace earlier entries.

| Confidence | Evidence | Candidates | Installed |
| --- | --- | ---: | ---: |
| High, sibling | Another grade matches and at least two donors agree | 14 | 14 |
| High, armor | No sibling evidence, category 3–9, rank at least 15 and at least two donors agree | 16 | 16 |
| Medium | A single eligible donor matches the other published grades | 56 | 0 |
| Low | Other matches based on equipment metadata alone | 347 | 0 |

For the other 2,264 gaps the importer found no eligible match (1,734),
conflicting donors (483), incompatible materials (3) or incomplete or
conflicting wiki evidence (44). The JSON report keys candidates by source
item ID. Inspect `anchors` for the target's comparison grades and `donors`
for the source IDs supporting the fee and materials. The catalogue comments
also retain the rule and donor IDs. Family entries use the existing local
6 XP and 350 base points.

#### Secondary check of the 56 single-donor predictions

Keep rank, grade and every published sibling recipe fixed. Relax equipment
category, resale price and required level. The report lists additional
published donors with identical fees and materials under `support` and
the dissenting IDs under `conflicts`. The original donor never counts twice.

- 11 gained unanimous support across families. The source IDs are 11580,
  11585, 12579, 12609, 12639, 12836, 12896, 14915, 14916, 15285 and 15286.
- 11579 and 11584 gained both matches and contradictions.
- 43 had no extra donors. A separate comparison with community revision
  `2e4bd1b0` found one exact match among all 56 (4050), subsequently
  changed. Later generated rows cannot establish the original recipe.

The same filter found eight eligible published single-donor holdouts.
All eight matched. This small subset shares sources with the primary
model, so all 56 remain report-only.

#### Validation against published recipes

Each run tests all 5,793 published transitions twice. The grade test hides
the requested transition while allowing other published grades on that
item. The whole-item test hides all grades of the target. An exact prediction
requires the fee and every ingredient and quantity to match. The counts
below cover predictions made. The model abstained on 4,725 grade tests and
4,474 whole-item tests. The two tests overlap and must be read separately.

| Test and rule | Exact | Correct fee | Correct materials |
| --- | ---: | ---: | ---: |
| Grade, high sibling | 803/808 | 808/808 | 803/808 |
| Grade, high armor | 4/4 | 4/4 | 4/4 |
| Grade, medium | 210/234 | 234/234 | 210/234 |
| Grade, low | 13/22 | 22/22 | 13/22 |
| Whole item, high armor | 521/522 | 522/522 | 521/522 |
| Whole item, low | 297/797 | 753/797 | 316/797 |

The report lists each mismatch by test and item ID. The high sibling
misses were 11589, 11624, 14086, 3178 and 14969. The whole-item armor miss
was 14969. These are ingredient errors. The rules were selected after
examining this archive, and several items can share the same source. The
confidence labels describe evidence strength, not historical certainty.
The tests do not establish XP, enhancement rolls or live client behavior.

Run the synthetic tests without any extracted game data.

```powershell
python -B -X utf8 -I -m unittest discover -s tools/catalogue -p test_workshop.py
```

### Archive audit

A text scan of all 1,038 local HTML and 2,060 MDX files in `ddon-news`
found 440 HTML pages with production costs and no explicit enhancement cost
table. Those pages include manufacturing times, quantities and XP. The wiki
audit covered indexed successful HTML responses and available extracted text
in 4gamer, ddon38, donutland, FC2, Haig, mystrikingly, rilassato, seiyria,
wikidot and wikiwiki, plus the dd-on-jp Wayback directory. Only Haig and
FC2 supplied usable named grade tables in this pass. Image-only tables and
unarchived dynamic responses remain possible. The [ddon38 progress diary](https://ddon38.jp/blog-entry-308.html)
supports the 4/5/5/5 crystal counts for an Azure weapon, but gives no fee.

## March room furniture

The same command installs 42 category 27 recipes in the local fragment.
Regenerate it with the matching server version. The importer joins two
Haig pages (`クラフト/特殊/家具` and `アチーブメント/家具レシピ`) with
March `MyRoom/param/furniture_item.fni.json` and both clients’ item and
`ui/gui_cmn/ui/00_param/achievement.acv.json` tables. Later Japanese
names identify candidate IDs. The March item category, achievement
category and target must agree. Each material must resolve uniquely.

The independent check uses `ddon-data/packets/decrypted_json`, stream65
TCP 9, packet 1894. Of 136 later rewards, 51 products occur in March room
data. All 42 complete rows agree on achievement and product. Reuse the
reward and sort IDs where equal. Read the achievement index from March.
Discard player-specific receipt state. IDs 16124, 16171–16173, 16176,
16179, 16183, 16186 and 16187 lack complete matching recipes. For example,
16124 has unnamed materials. Never infer production from the reward alone.

Community comparison agreed on rank, price, duration and blueprint for
42 rows and on materials for 41. For 16182 the importer follows Haig’s
ingredient list. That disagreement remains open. Recipe IDs use 40000
plus product ID locally. One unit, action 1 and 1,500 XP are working
assumptions. A 24-hour duration is valid. No player data or extracted
recipe table belongs in the committed source.

## Historical Season 2 deliveries

[Valentine election, February 2017](valentine-2017.json) records an event from
before the March client build. Check it from this repository alone with Python
3.11+. Append `--apply` to regenerate just that JSON. This mode leaves the live
server and shop untouched.

```powershell
python -X utf8 -I tools/catalogue/adapt.py --history-only
```

[Members notice 1358](https://ddon-research.github.io/ddon-members/info/detail/2/1358)
gives the rules and dates. The restored images under ddon-members/static/img/info/u/image
supply the recipe (1358_10.jpg), result (1358_11.jpg) and individual standings
(1358_13.jpg). [GAME Watch](https://game.watch.impress.co.jp/docs/news/1044646.html)
confirms Mayleaf won and 27,828,976 was the aggregate. The two fourth places each
had 88,888 gifts. The published top five span several recipients. No rank payout
table was found, so `ranking_rewards` is null. The rules and image values are
transcribed. Regeneration checks the client joins, not the transcription.

### How the event ran

1. Shelly in the Clan Tavern offered 60200024. Defeat monsters for Handpicked
   Cacao (17106) and earn recipe 17108. Craft one Healing Potion (34) and one
   cacao into Special Chocolate (17107). Production bonuses can increase yield.
2. Quest 60200025 requires crafted chocolate in the bag. Storage alone fails.
   The quest text then directs the player to report to Shelly, give chocolate
   to one NPC and report back. The first choice binds the player for the event.
3. Each recipient shows their total, the event total, the player's count and
   the leading five. Angelo shows totals across recipients.
4. Daily at 10:00 JST, award each reached tier once by mail. At 50, 100, 150
   and 214 gifts the prizes are a carpet, cushion, table and lamp respectively.
   At final tally, 2,140,000 gifts collectively unlock the fountain for everyone
   who completed 60200025. Mail expires after 180 days. Claiming transfers the
   furniture to the player's room.
5. The client also contains Angelo's winner follow-up (60200028) and White Day
   quests 60200029–31. Their presence does not establish a second delivery event.

### Client evidence and server implications

Only [60200026](../../client/02030004/quest/q60200026) contains the literal
`大口納品` among 1,355 March quest text tables searched. Its stage 0200 QST
places seven actors. The exporter checks their positions against QMI and joins
MSS dialogue group serials by NPC. Marker IDs are local to the quest. Use the
event actors below for any replay. The ordinary story IDs differ.

| NPC | Role | Candidate March client route |
|---|---|---|
| 4711 Shelly | Quest giver | Quest dialogue |
| 4950 Gurdolin, 4951 Elliot, 4952 Klaus, 4953 Mayleaf, 4954 Lise | Gift and individual standings | Function 61 → group 60 operations 1, 2, 3. Function 62 → 1, 4 |
| 4714 Angelo | Compare recipients | Function 63 → group 60 operations 0, 5 |

Seneka (1013, group 22900) and Cameron (1030, group 23014) mention the tavern
in 60200026. Neither appears in its seven placements. These menu assignments
are an inference from the March packet shapes and the notice. The original
facility reply, event and category IDs, and exact recipient lock point remain
unknown. A replay would need a persistent choice per participant, five separate
subtotals, a shared total and room grants. Keep the Season 3 event 29 model
separate. The May item tables distinguish the recipe and gift by type even
though both display 特製チョコレート.

## Season 3 catalogue adapted for the local server

Run from ddon-data-s2 with Python 3.11+ and sibling ddon-data, ddon-shop
and ddon-s2-server checkouts. First refresh ddon-data/research/03040008/catalogue.

```powershell
python -X utf8 -I tools/catalogue/adapt.py
```

The default checks compatibility.json, server data/entry.toml and shop
tools/pc-products.json. Pass `--apply` to update them, then run `npm run build:server`
in ddon-shop. Use `--root` to specify the parent of the repositories.

- Of 122 displays, 24 match 21 unambiguous material lineups by Japanese name,
  quantity and undiscounted price. Fifteen additional descriptions list their
  contents explicitly. Lineups 184–187 supply three stacks each, 197 supplies
  four armor pieces and 570–579 supply job weapons including both offhands where
  specified. Each component must have exactly one unenhanced March match.
  The five White Wings packs (218–222) instead use the 27 cosmetic names from
  `ddon-members/docs/info/detail/2/1193.mdx`. The notice specifies four stars
  and 6 GP per pack. Each name including 【飾】 matches one grade-four March ID.
  The remaining 78 display IDs are listed in excluded for the physical offer filter.
  Two local offers bring the physical count to 43. Their lineups 10001 and
  10002 keep 1 and 2 free for courses. The server uses local display IDs for items.
- The panel generator also joins 14 selected course displays, three single-hire craft
  master tickets and 12 paid pawn
  voices to the captured display, category, lineup and price. Grand Mission
  offer 9007 is a local addition. Display 6578 grants one reset in wallet 8.
  This makes 74 panels. The physical offer report's
  exclusions only describe the material filter. A display can still supply a
  course, ticket or voice. Duplicate sale lineups fail before any file is written.
- Use `unmapped_displays` for the whole shop. Of 122 captured displays, 78 match
  71 sale lineups by ID and price. Three local products bring the total to 74.
  The remaining 44 displays represent 41 unique lineups. Each retains the
  captured terms, price and reason for exclusion. These cover 21 level-100
  offers, 10 job training unlocks, two chest drawers, two PP offers, two pawn
  voices, two preset phrase packs and two shortcut pages.
  Do not substitute generic Item Post grants for account or character rights.
- The five normal pools keep 55, 65, 44, 38 and 34 rows whose IDs occur in
  02030010 equipment tables. A missing English translation falls back to Japanese.
  These matches do not prove historical availability. Display probabilities become
  relative integer weights after filtering. The server also retains its local lots.
- Box 93 is checked separately against all nine stock, quantity and rank records.
- The archived shop index covers all 62 numbered or campaign documents in
  `ddon-shop/docs/payment/lot`. Ten pages resolve to nine distinct single draws
  with 282 rows. Pages 5 and 12 duplicate a single draw. The local ID is 1000
  plus the retained page number. Only offer a pool when prices, counts, unique
  March item IDs and a 100% tier total agree. For instance page 44 totals 105%.
  Its weapon sales can still be reconstructed from their separate GP descriptions.
  Use the published tier probabilities with equal shares per item within each tier
  as an explicit estimate. The nine 30 GP bundles each include one reserved
  award in 11 draws. Page 5 supplies the ordinary bundle for 1012. Pages 14,
  15 and 48 allow S or A equipment, while the other six reserve an S weapon.
  The normal offer excludes promotions such as page 19's three weapons and
  page 48's two S weapons. The latter promotion is offered separately as 1550.
  Exact conditional probabilities remain unknown.
  `archive` records the gaps and `archived_pools` holds the enabled rows.
- Five box pages have explicit per-item quantities and limits. Page 54 resolves
  all 25 rows to March items and supplies 132 draws in `archived_boxes` (1054).
  Pages 52, 53, 70 and 71 retain full stock tables in `archive` with 4, 12,
  12 and 12 unresolved names respectively. Never trim a finite box to fit.
- The members notices in `ddon-members/docs/info/detail/2` add two complete
  tables. Notice 1354 and the second table in 2018 agree on all 75 Chocolate
  Fondue draws. The second table in 2055 gives 77 White Day draws, including
  five units per supply win. Treat 2055 as rerun evidence. Their weapon and
  supply display ranks are inferred. No extra campaign gifts are enabled.
- Event 29 checks 27 material values and the 300-point Silver Ticket tier. The
  report retains missing reward IDs. The server supplies the local dates and NPCs.
  All four ranking brackets are checked against the compatible subset of the
  captured prizes. Items 13820 and 13823 each pay 5, 3, 2 or 1 coins through
  system mail after the event closes. Upper ranks include ties.

The March client exercised a purchase and both draw types. See ddon-data
specs/011-commerce-recovery/tasks.md for the test boundaries.

### Season 2 draw evidence

The 28 archived normal offers include 668 prize rows. The six archived
boxes contain 479 draws before resets. These counts exclude the later
packet pools. Run `python -X utf8 -I adapt.py` to check the report and the
server entry file. Add `--apply` to regenerate both. The source paths below
are relative to `ddon-shop/docs/payment/lot` and `ddon-members/docs/info/detail/2`.

| Source | Recovered terms |
|---|---|
| Shop 27, 41, 47, 51 | Four sets of grade-four weapons and armour. Slot sizes and quantities follow the purchase tables. Notice 1327 confirms the 4+2 split and records a correction to positions 5 and 6. Page 47 is a community reconstruction, so those positions still need independent confirmation. Page 51 uses the July 2017 double bundle. |
| Shop 23–24, 35–36, 45–46, 49–50 | One outfit from two alternatives plus all eleven fixed stacks. The first four pages are community reconstructions. Use their 30 GP purchase descriptions over the generic headers. Base outfit grade and equal selection odds are assumptions. |
| Notices 1156, 1550 | Variants of 1037 and 1048. Two S rolls and one A roll follow eight ordinary rolls. For 1550, double S to 20% and proportionally divide the remaining 80% among A/B/C. The notice only specifies the S increase. |
| Notices 1159, 1296, 1386 | Halloween, New Year and Crimson sets. Suffix 1 or 2 selects the outfit row in source order. The Crimson table explicitly states uniform odds within a slot and allows repeats. Display rank S for unranked groups and uniform odds elsewhere are local choices. |
| Notices 1104, 1180, 1544 | Jewellery and two crest boxes sell 45, 100 and 50 draws respectively. Every row has a published limit of five, four or two wins. Only paid draws are enabled. Daily free plays, cumulative gifts and appraisal outcomes are separate. |

`incomplete_tables` preserves IDs without making the following offers
purchasable. Notice 1367 names 22 of 24 promised crests. Notice 1478 and
both tables in 1587 give the quantity per win but lack per-item stock.
The later defence rerun cannot fill the February gap. Anniversary page 28
lists 59 prizes but conflicts on price. The IDs use base grade where
available. Shop page 25 omits the B and C rows, and 44 totals 105%.
Boxes 52 and 53 still require later items absent from the March catalogue.

### Season boundary for the last 42 GP lineups

The dated sales notices are in `ddon-members/docs/info/detail/2/<number>.mdx`.
Season 3 began on 17 August 2017 (`detail/3/1687.mdx`). A captured ID alone
cannot date a sale.

| Lineups | Product | Evidence and decision |
|---|---|---|
| 1476 | Enemy EXP ×5 | 1192 excludes PP in November 2016. Notice 1697 sells two hours for 8 GP, effective immediately, on 10–17 August 2017. Use these terms with later display 7464. |
| 457–458 | Chest drawers 2 and 3 | Introduced in 3.0 by 1687. The earlier passport corresponds to drawer 1. |
| 461–464 | Two shortcut pages and two voiced phrase sets | New in 3.0 per 1713. |
| 839–866 in steps of three | Ten job training unlocks | 2132 introduces the products in 3.2. The reference to Seasons 1 and 2 describes the training they unlock. |
| 874–875 | Pawn voices 10 | The [Season 3.2 developer interview](https://dengekionline.com/elem/000/001/708/1708769/) identifies both additions. |
| 1165–1185 | Level 100 orbs and bundles | 2505 announces the level 100 sale with 3.4 in December 2018. |
| 1477–1478 | PP ×5 II and its bundle | 2607 describes Wild Hunt support in March 2019. The earlier EXP sale does not entitle the buyer to PP. |

Keep the 41 later lineups out of the Season 2 sale list. The local server
keeps 1476 on sale year-round. The historical sale window and the service
shutdown deadline in the later capture do not run on the local calendar.
