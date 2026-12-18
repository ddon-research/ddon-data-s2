"""Check Season 2 event history or adapt Season 3 observations for the local 2.3 server."""
import argparse
import json
import re
import tomllib
from collections import defaultdict
from decimal import Decimal
from pathlib import Path


def names(folder):
    items = {}
    materials = defaultdict(list)
    for path in sorted(folder.glob("*.md")):
        for ident, en, jp in re.findall(
            r"^\| (\d+) \| [^|\n]+ \| ([^|\n]*) \| ([^|\n]*) \|", path.read_text(encoding="utf8"), re.M
        ):
            items[int(ident)] = (en or jp, jp, path.stem)
            if path.stem == "material-item":
                materials[jp].append(int(ident))
    return items, materials


def adapt(rows, items, materials):
    offers, lots, events, boxes = {}, {}, {}, {}
    excluded = []
    for row in rows:
        key, value, kind = row["id"], row["value"], row["kind"]
        if kind == "offers":
            match = re.fullmatch(r"(.+?)(?:（(\d+)個）)?", value["Name"])
            ids = materials.get(match[1], []) if match else []
            if value["Category"] != 2 or len(ids) != 1 or not value["GP"] or value["DiscountType"]:
                excluded.append(key)
                continue
            lineup = value["LineupID"]
            product = dict(item=ids[0], count=int(match[2] or 1), gp=value["GP"])
            entry = offers.setdefault(lineup, dict(**product, displays=[]))
            if any(entry[k] != v for k, v in product.items()):
                raise ValueError(f"conflicting variants for lineup {lineup}")
            entry["displays"].append(key)
        elif kind == "lots":
            groups = value["DrawGroups"]
            prizes = groups[0]["GachaDrawList"][0]["GachaItemInfo"]
            draws = {}
            for group in groups:
                draw, = group["GachaDrawList"]
                if draw["IsBonus"] or draw["GachaItemInfo"] != prizes:
                    raise ValueError(f"lot {key} has separate pools")
                for price in group["GachaSettlementList"]:
                    currency = {1: "gp", 2: "tickets"}[price["Id"]]
                    draws[price["DrawGroupId"]] = dict(count=draw["Num"], **{currency: price["Price"]})
            pool, missing = {}, []
            for p in prizes:
                item = p["ItemId"]
                if item not in items or not items[item][2].startswith("arms-"):
                    missing.append(item)
                    continue
                weight = Decimal(str(p["Probability"])) * 100
                if weight != int(weight) or item in pool or p["Effect"]:
                    raise ValueError(f"unsupported prize {item}")
                pool[item] = dict(count=p["ItemNum"], rank=p["Rank"], weight=int(weight))
            if not pool:
                raise ValueError("empty pool")
            lots[key] = dict(name=value["Name"], draws=draws, prizes=pool, excluded=missing)
        elif kind == "boxes":
            boxes[key] = {p["ItemId"]: dict(count=p["ItemNum"], rank=p["Rank"], weight=p["ItemStock"])
                          for p in value["BoxGachaSets"]}
        elif kind == "events":
            events[key] = dict(deliveries=value["DeliveryItemList"])
            for field in ("PointRewardList", "RankingRewardList"):
                events[key][field] = [dict(tier, missing=[p["ItemId"] for p in tier["ItemList"]
                                                         if p["ItemId"] not in items])
                                      for tier in value[field]]
            events[key]["missing"] = [p["ItemId"] for p in value["DeliveryItemList"] if p["ItemId"] not in items]
    return dict(offers=offers, excluded=excluded, lots=lots, boxes=boxes, events=events)


def table(row):
    return "{ " + ", ".join(f"{key} = {value}" for key, value in row.items()) + " }"


def render(report, items):
    lines = []
    for lineup, offer in sorted(report["offers"].items()):
        en, _, _ = items[offer["item"]]
        name = en.split("•")[0].strip() + f' x{offer["count"]}'
        lines.extend([f'[online_shop.offers.{1000 + lineup}]', 'category = 2',
                      f'lineup = {lineup}', 'name = ' + json.dumps(name, ensure_ascii=False),
                      'comment = "Delivered to your Item Post."',
                      *(f'{k} = {offer[k]}' for k in ("gp", "item", "count")), ""])
    for key, lot in report["lots"].items():
        lines.extend([f'[online_shop.lots.{key}]', 'name = ' + json.dumps(lot["name"], ensure_ascii=False),
                      f'description = "Season 2 selection of {len(lot["prizes"])} items"',
                      'detail = "Local selection. Odds are normalized over available equipment. Repeat wins are possible."',
                      'icon = "img/shop/payment/icon_lot.png"', 'image = "img/shop/payment/image_lot.jpg"'])
        for field in ("draws", "prizes"):
            lines.extend(f'{field}.{n} = {table(v)}' for n, v in sorted(lot[field].items()))
        lines.append("")
    return "\n".join(lines) + "\n"


def valentine(repo, items):
    """Join the February 2017 notice to the March quest cast and May item types."""
    quests = repo / "client/02030004/quest"

    def read(quest, relative):
        path = quests / f"q{quest}" / (relative + ".json")
        return json.loads(path.read_text(encoding="utf-8-sig"))

    def dialogue(quest):
        groups = read(quest, f"ui/00_message/quest/q{quest}.mss")["NativeMsgGroupArray"]
        by_npc = defaultdict(list)
        for group in groups:
            by_npc[group["NpcId"]].append(group["GroupSerial"])
        return by_npc

    def item(jp, kind):
        matches = [ident for ident, (_, name, table) in items.items() if (name, table) == (jp, kind)]
        if len(matches) != 1:
            raise ValueError(f"{jp} in {kind} has {len(matches)} matches")
        return {"id": matches[0], "name": jp}

    event = 60200026
    titles = {}
    for quest in (60200024, 60200025, event, 60200028, 60200029, 60200030, 60200031):
        rows = read(quest, f"ui/00_param/quest_text/q{quest}_00.qtd")["QuestTextDataList"]
        titles[str(quest)] = rows[0]["Message"]["En"]
        if quest == event and not any(row["Message"]["Jp"] == "大口納品" for row in rows):
            raise ValueError("missing large delivery objective")

    stage = read(event, f"quest/{event}/q{event}_st0200.qst")["QuestStageList"]
    markers = read(event, f"quest/{event}/st0200_marker_npc.qmi")["InfoList"]
    actors = [row["SetInfo"] for group in stage[0]["QuestGrp"] for row in group["QuestSet"]]
    groups = dialogue(event)
    gifts = dialogue(60200025)
    cast = []
    for actor, marker in zip(actors, markers, strict=True):
        npc = actor["NpcId"]
        character = actor["InfoCharacter"]
        if character["Position"] != marker["Pos"] or npc not in groups:
            raise ValueError(f"unmatched marker or dialogue for {npc}")
        role = {4711: "quest", 4714: "standings"}.get(npc, "recipient")
        if role == "recipient" and npc not in gifts:
            raise ValueError(f"missing gift dialogue for {npc}")
        cast.append(dict(npc=npc, name=actor["NpcName"]["En"], role=role,
                         marker=marker["UniqueId"], position=marker["Pos"],
                         angle=character["Angle"], cloth=actor["ClothType"],
                         dialogue=groups[npc], quest_60200025=gifts.get(npc, [])))
    if {row["npc"] for row in cast} != {4711, 4714, 4950, 4951, 4952, 4953, 4954} or len(cast) != 7:
        raise ValueError("unexpected Valentine cast")

    # Notice 1358, including the recipe and results embedded in its images.
    tiers = [(50, "バレンタイン・カーペット"), (100, "バレンタイン・クッション"),
             (150, "ダイニングテーブル・ビター"), (214, "ムーディランプ・バレンタイン")]
    return dict(
        notice="https://ddon-research.github.io/ddon-members/info/detail/2/1358",
        name="バレンタイン総選挙", after_maintenance="2017-02-02", before_maintenance="2017-02-16",
        quests=titles, stage="st0200", placement_quest=event, cast=cast,
        recipe=item("特製チョコレート", "craft-recipe"),
        ingredients=[dict(**item(name, "use-item"), quantity=1) for name in ("癒しの薬", "厳選カカオ")],
        gift=item("特製チョコレート", "use-item"), recipients_per_player=1,
        daily_tally_jst="10:00", mail_lifetime_days=180,
        personal=[dict(count=count, furniture=item(name, "furniture")) for count, name in tiers],
        collective=dict(count=2140000, requires_completed=60200025,
                        furniture=item("チョコレート・ファウンテン", "furniture")),
        results=dict(total=27828976, winner_npc=4953, individual_top_five=[
            dict(rank=rank, count=count, npc=npc) for rank, count, npc in
            [(1, 222222, 4953), (2, 200000, 4950), (3, 111111, 4954),
             (4, 88888, 4953), (4, 88888, 4950)]
        ]),
        ranking_rewards=None,
    )


def product_panels(settings, items, rows):
    """Match the server's selected display variants, indexed by sale lineup."""
    displays = {str(r["id"]): r["value"] for r in rows if r["kind"] == "offers"}
    panels = {}

    def add(product, jp, **extra):
        lineup = product["lineup"]
        if lineup in panels:
            raise ValueError(f"duplicate sale lineup {lineup}")
        panels[lineup] = dict(name=product["name"], jp=jp, count=product.get("count", 1),
                              gp=product["gp"], **extra)

    for product in settings["online_shop"]["offers"].values():
        add(product, items[product["item"]][1])
    types = (("products", 1, "voucher"), ("masters", 3, "ticket"), ("voices", 7, "voice"))
    for section, category, delivery in types:
        for key, product in settings["gp"][section].items():
            if category == 1 and key == "9007" and product["lineup"] == 9007:
                jp = "グランドミッションコース（3日）"
            else:
                offer = displays[key]
                if (offer["Category"], offer["LineupID"], offer["GP"], offer["DiscountType"]) != (
                    category, product["lineup"], product["gp"], 0
                ):
                    raise ValueError(f"display {key} has incompatible category, lineup or price")
                jp = offer["Name"].removeprefix("【セット】").removeprefix("【即時発動】")
                jp = jp.translate(str.maketrans("+()", "＋（）"))
            add(product, jp, delivery="immediate" if product.get("immediate") else delivery)
    return dict(sorted(panels.items()))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[3])
    parser.add_argument("--apply", action="store_true", help="refresh the selected catalogue outputs")
    parser.add_argument("--history-only", action="store_true", help="check only the Season 2 archive")
    args = parser.parse_args()
    root = args.root
    items, materials = names(root / "ddon-data-s2/docs/reference/names/items")
    if args.history_only:
        history = valentine(root / "ddon-data-s2", items)
        path = Path(__file__).with_name("valentine-2017.json")
        content = json.dumps(history, ensure_ascii=False, indent=2) + "\n"
        if args.apply:
            path.write_text(content, encoding="utf8", newline="\n")
        elif path.read_text(encoding="utf8") != content:
            raise SystemExit(f"stale {path}")
        print(path.name, len(history["cast"]), "NPCs,", len(history["personal"]), "personal tiers")
        return
    source = root / "ddon-data/research/03040008/catalogue/catalogue.jsonl"
    rows = list(map(json.loads, source.read_text(encoding="utf8").splitlines()))
    report = adapt(rows, items, materials)
    server = root / "ddon-s2-server/data/entry.toml"
    text = server.read_text(encoding="utf8")
    start = "# Adapted PC catalogue"
    before = text.split(start if start in text else "# Season 3 category 2 leads")[0]
    after = text[text.index("[online_shop.lots.1]"):]
    updated = before + start + " (generated by ddon-data-s2/tools/catalogue).\n" + render(report, items) + after
    settings = tomllib.loads(updated)
    shop = settings["online_shop"]
    festival = settings["festival"]
    event = report["events"][festival["event"]]
    points = {str(r["ItemId"]): r["Point"] for r in event["deliveries"] if r["ItemId"] not in event["missing"]}
    tickets = {str(r["RequiredPoint"]): r["ItemList"][0]["Num"] for r in event["PointRewardList"]
               if len(r["ItemList"]) == 1 and r["ItemList"][0]["ItemId"] == 10682}
    if festival["points"] != points or festival["tickets"] != tickets:
        raise ValueError("festival materials or ticket thresholds differ from the captured event")
    ranking = {
        str(tier["Rank"]): {str(item["ItemId"]): item["Num"] for item in tier["ItemList"]
                            if item["ItemId"] not in tier["missing"]}
        for tier in event["RankingRewardList"]
    }
    if festival["ranking"] != ranking:
        raise ValueError("festival ranking tiers differ from the compatible captured prizes")
    for key, prizes in report["boxes"].items():
        actual = shop["boxes"][str(key)]["prizes"]
        if {int(k): v for k, v in actual.items()} != prizes or not prizes.keys() <= items.keys():
            raise ValueError(f"box {key} stock mismatch")
    panels = product_panels(settings, items, rows)
    outputs = {server: updated, Path(__file__).with_name("compatibility.json"): report,
               root / "ddon-shop/tools/pc-products.json": panels}
    for path, data in outputs.items():
        content = data if isinstance(data, str) else json.dumps(data, ensure_ascii=False, indent=2) + "\n"
        if args.apply:
            path.write_text(content, encoding="utf8", newline="\n")
        elif path.read_text(encoding="utf8") != content:
            raise SystemExit(f"stale {path}")
    print(len(panels), "panels", {k: len(v["prizes"]) for k,v in report["lots"].items()})


if __name__ == "__main__":
    main()
