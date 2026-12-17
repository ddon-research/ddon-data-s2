"""Adapt the 03040008 observations to the 02030010 name tables and local 2.3 server."""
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[3])
    parser.add_argument("--apply", action="store_true", help="refresh server and shop outputs")
    args = parser.parse_args()
    root = args.root
    items, materials = names(root / "ddon-data-s2/docs/reference/names/items")
    source = root / "ddon-data/research/03040008/catalogue/catalogue.jsonl"
    report = adapt(map(json.loads, source.read_text(encoding="utf8").splitlines()), items, materials)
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
    panels = {v["lineup"]: dict(name=v["name"], jp=items[v["item"]][1], count=v["count"], gp=v["gp"])
              for v in shop["offers"].values()}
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
