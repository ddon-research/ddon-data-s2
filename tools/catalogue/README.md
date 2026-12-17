# Season 2 catalogue adaptation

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
