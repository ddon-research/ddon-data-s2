# Season 2 catalogue adaptation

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
   a quantity means the price is missing. Never use a production fee here.
4. Two matching stream86 craft settings under `ddon-data/packets/decrypted_json`
   supply the dye exclusion list, filtered to March equipment IDs.

The current inputs yield 3,391 Season 1 rows, 2,249 Haig additions and 127 FC2
additions. Haig disagrees with 116 accepted prices or material lists and FC2
with 35. Earlier sources win. Pass `--missing PATH` to list the 2,761 unresolved
source IDs for further research. Some candidates may never have been offered.
Generated IDs, 350 base points and wiki-only XP of 6 are local policy.
Keep the generated catalogue outside Git.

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
  quantity and undiscounted price. The other 98 display IDs are listed in excluded.
  Two local offers bring the panel count to 23. The server uses local display IDs.
- The five normal pools keep 55, 65, 44, 38 and 34 rows whose IDs occur in
  02030010 equipment tables. A missing English translation falls back to Japanese.
  These matches do not prove historical availability. Display probabilities become
  relative integer weights after filtering. The server also retains its local lots.
- Box 93 is checked separately against all nine stock, quantity and rank records.
- Event 29 checks 27 material values and the 300-point Silver Ticket tier. The
  report retains missing reward IDs. The server supplies the local dates and NPCs.
  All four ranking brackets are checked against the compatible subset of the
  captured prizes. Items 13820 and 13823 each pay 5, 3, 2 or 1 coins through
  system mail after the event closes. Upper ranks include ties.

The March client exercised a purchase and both draw types. See ddon-data
specs/011-commerce-recovery/tasks.md for the test boundaries.
