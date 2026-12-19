"""Check Season 2 event history or adapt Season 3 observations for the local 2.3 server."""
import argparse
import html
import json
import math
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


def base_items(root, items):
    """Only unenhanced March records with a known Japanese label."""
    data = root / "ddon-data-s2/client/02030004/base/etc/itemlist.ipa.json"
    result = defaultdict(list)
    for row in json.loads(data.read_text(encoding="utf8"))["ItemParamList"]:
        key = row["ItemId"]
        if row["Grade"] == 0 and key in items and items[key][1]:
            result[items[key][1]].append(key)
    return result


def captured_set(value, index):
    """Only descriptions that enumerate the complete contents of one purchase."""
    lineup = value["LineupID"]
    text = value["Comment"].replace("\r", "").replace("\n", "")
    if lineup in (184, 185, 186, 187):
        match = re.fullmatch(r"(.+?)の3種セット。各(\d+)個ずつ。", text)
        if not match:
            raise ValueError(f"unrecognized supply pack {lineup}")
        labels, count, expected = match[1].split("、"), int(match[2]), 3
    elif lineup == 197 or 570 <= lineup <= 579:
        labels = re.findall(r"【(.+?)】(?=、|$)", text)
        count = 1
        expected = 4 if lineup == 197 else 2 if lineup in (570, 573) else 1
    else:
        return None
    if (len(set(labels)) != expected or len(labels) != expected
            or any(len(index.get(label, [])) != 1 for label in labels)):
        raise ValueError(f"ambiguous or incomplete set {lineup}: {labels}")
    return {index[label][0]: count for label in labels}


def adapt(rows, items, materials, index):
    offers, lots, events, boxes = {}, {}, {}, {}
    excluded = []
    for row in rows:
        key, value, kind = row["id"], row["value"], row["kind"]
        if kind == "offers":
            contents = captured_set(value, index)
            if contents:
                lineup = value["LineupID"]
                if value["Category"] != 2 or not value["GP"] or value["DiscountType"] or lineup in offers:
                    raise ValueError(f"unexpected display terms for {lineup}")
                offers[lineup] = dict(items=contents, gp=value["GP"], displays=[key], name=value["Name"])
                continue
            match = re.fullmatch(r"(.+?)(?:（(\d+)個）)?", value["Name"])
            ids = materials.get(match[1], []) if match else []
            if value["Category"] != 2 or len(ids) != 1 or not value["GP"] or value["DiscountType"]:
                excluded.append(key)
                continue
            lineup = value["LineupID"]
            product = dict(items={ids[0]: int(match[2] or 1)}, gp=value["GP"])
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


def group_rows(body):
    # Acquisition and fully upgraded views repeat the same equipment names.
    gear = re.findall(r'className="item_name">([^<>]+)', body)
    if gear:
        return [(html.unescape(label), 1) for label in dict.fromkeys(gear)]
    rows = []
    for row in re.findall(r"<tr[^>]*>(.*?)</tr>", body, re.S):
        cells = [html.unescape(re.sub("<[^>]+>", "", cell)).strip()
                 for cell in re.findall(r"<td[^>]*>(.*?)</td>", row, re.S)]
        if len(cells) == 3 and cells[-1].isdigit():
            rows.append((cells[0], int(cells[-1])))
    return rows


def archived_lots(root, index):
    """Keep local IDs separate from both website numbering and captured IDs."""
    archive, pools = {}, {}
    pages = root / "ddon-shop/docs/payment/lot"
    pattern = r"([SABC])級品アイテム\s*\(全(\d+)種/入手確率:([\d.]+)%\)"
    for page in sorted(pages.glob("[0-9]*.mdx")):
        text = page.read_text(encoding="utf8")
        title = re.search(r'^title: "(.+?)"', text, re.M)[1]
        header = " ".join(re.sub("<[^>]*>", " ", text.split("*/}")[-1]).split())[:220]
        prices = re.findall(r"\(([^()]{1,60}黄金石[^()]{0,50})\)", header)
        info = archive[page.stem] = dict(name=title, prices=prices)
        groups = []
        for match in re.finditer(pattern, text):
            rank, size, percent = match.groups()
            body = text[match.end():].split("<h3", 1)[0]
            groups.append((rank, int(size), Decimal(percent), group_rows(body)))
        info["tiers"] = [dict(rank=r, expected=n, percent=str(p), found=len(rows))
                         for r, n, p, rows in groups]
        single = re.search(r"\(1(?:回|プレイ)：(\d+)黄金石(?: または シルバーチケット(\d+)枚)?\)", header)
        if not page.stem.isdecimal():
            info["gap"] = "campaign supplement"
        elif not prices:
            info["gap"] = "page missing or unpriced"
        elif not groups:
            info["gap"] = "no complete ranked table"
        elif not single:
            info["gap"] = "no single draw price"
        elif sum(p for _, _, p, _ in groups) != 100:
            info["gap"] = "tier probabilities do not sum to 100"
        elif any(n != len(rows) for _, n, _, rows in groups):
            info["gap"] = "tier size mismatch"
        elif any(len(index.get(label, [])) != 1 for *_, rows in groups for label, _ in rows):
            info["gap"] = "unresolved March item"
        else:
            # Use exact integer ratios. The site gives tier odds only.
            scale = math.lcm(*(n for _, n, _, _ in groups))
            prizes = {}
            for rank, size, percent, rows in groups:
                weight = percent * scale / size
                if weight != int(weight) or not 1 <= weight <= 65535:
                    raise ValueError(f"unrepresentable weight on {page}")
                for label, count in rows:
                    item = index[label][0]
                    if item in prizes or count <= 0:
                        raise ValueError(f"invalid or repeated prize on {page}: {label}")
                    prizes[item] = dict(count=count, rank="SABC".index(rank)+1, weight=int(weight))
            price = dict(count=1, gp=int(single[1]))
            if single[2]:
                price["tickets"] = int(single[2])
            pool = dict(name=title, prizes=prizes, draws={1: price})
            previous = next((k for k, v in pools.items() if v == pool), None)
            info["local_id"] = previous or 1000 + int(page.stem)
            if not previous:
                pools[info["local_id"]] = pool
    if not pools:
        raise ValueError("no compatible archived pools")
    return archive, pools


def render(report, items):
    lines = []
    for lineup, offer in sorted(report["offers"].items()):
        item, count = next(iter(offer["items"].items()))
        name = offer.get("name") or items[item][0].split("•")[0].strip() + f" x{count}"
        lines.extend([f'[online_shop.offers.{1000 + lineup}]', 'category = 2',
                      f'lineup = {lineup}', 'name = ' + json.dumps(name, ensure_ascii=False),
                      'comment = "Delivered to your Item Post."',
                      f'gp = {offer["gp"]}', f'items = {table(offer["items"])}', ""])
    for key, lot in (report["lots"] | report["archived_pools"]).items():
        archived = key in report["archived_pools"]
        detail = ("Single draw. Published tier odds, equal chances within each tier are inferred."
                  if archived else "Local selection. Odds are normalized over available equipment. Repeat wins are possible.")
        icon = "lot_icon_170316_00.jpg" if key == 1048 else "icon_lot.png"
        lines.extend([f'[online_shop.lots.{key}]', 'name = ' + json.dumps(lot["name"], ensure_ascii=False),
                      f'description = "Season 2 selection of {len(lot["prizes"])} items"',
                      f'detail = "{detail}"',
                      f'icon = "img/shop/payment/{icon}"', 'image = "img/shop/payment/image_lot.jpg"'])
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
        contents = product["items"]
        first = next(iter(contents))
        if len(contents) == 1:
            add(dict(product, count=contents[first]), items[int(first)][1])
        else:
            add(product, product["name"], contents=[
                dict(id=int(k), jp=items[int(k)][1], count=n) for k, n in contents.items()
            ])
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


def remaining_displays(rows, panels):
    """Measure display coverage separately from the material-only filter."""
    gaps = {}
    for row in rows:
        if row["kind"] != "offers":
            continue
        value = row["value"]
        lineup = value["LineupID"]
        if lineup in panels:
            if value["GP"] != panels[lineup]["gp"] or value["DiscountType"]:
                raise ValueError(f"unmatched price variant for lineup {lineup}")
            continue
        gaps[row["id"]] = dict(lineup=lineup, category=value["Category"],
                               name=value["Name"], gp=value["GP"])
    return gaps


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
    index = base_items(root, items)
    report = adapt(rows, items, materials, index)
    report["archive"], report["archived_pools"] = archived_lots(root, index)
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
    report["unmapped_displays"] = remaining_displays(rows, panels)
    outputs = {server: updated, Path(__file__).with_name("compatibility.json"): report,
               root / "ddon-shop/tools/pc-products.json": panels}
    for path, data in outputs.items():
        content = data if isinstance(data, str) else json.dumps(data, ensure_ascii=False, indent=2) + "\n"
        if args.apply:
            path.write_text(content, encoding="utf8", newline="\n")
        elif path.read_text(encoding="utf8") != content:
            raise SystemExit(f"stale {path}")
    print(len(panels), "panels,", len(report["unmapped_displays"]), "unmapped displays,",
          len(report["archived_pools"]), "archived single draws,",
          sum(len(pool["prizes"]) for pool in report["archived_pools"].values()), "archived prizes")


if __name__ == "__main__":
    main()
