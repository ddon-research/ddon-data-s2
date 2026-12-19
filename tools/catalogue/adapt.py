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


def base_items(root, items, grade=0):
    """March records at the specified enhancement grade with a known Japanese label."""
    data = root / "ddon-data-s2/client/02030004/base/etc/itemlist.ipa.json"
    result = defaultdict(list)
    for row in json.loads(data.read_text(encoding="utf8"))["ItemParamList"]:
        key = row["ItemId"]
        if row["Grade"] == grade and key in items and items[key][1]:
            result[items[key][1]].append(key)
    return result


def white_wings(root, items):
    source = root / "ddon-members/docs/info/detail/2/1193.mdx"
    text = source.read_text(encoding="utf8")
    if "最大強化(★4)" not in text:
        raise ValueError("White Wings enhancement grade missing")
    index = base_items(root, items, grade=4)
    sets = {}
    for row in re.findall(r"<tr[^>]*>(.*?)</tr>", text, re.S):
        name = re.search(r"白翼覚者隊(?:武器セット|正装<[^>]+>)", row)
        if not name:
            continue
        label = name[0].replace("<", "【").replace(">", "】")
        body = " ".join(re.sub("<[^>]+>", " ", row).split())
        parts = re.findall(r"(\S+?【飾】)", body)
        expected = 11 if "武器" in label else 4
        if (len(parts) != expected or len(set(parts)) != expected or not body.endswith(" 6")
                or any(len(index[p]) != 1 for p in parts)):
            raise ValueError(f"incomplete cosmetic pack {label}")
        sets[label] = {index[p][0]: 1 for p in parts}
    if len(sets) != 5:
        raise ValueError("expected five White Wings packs")
    return sets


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


def adapt(rows, items, materials, index, cosmetics):
    offers, lots, events, boxes = {}, {}, {}, {}
    excluded = []
    for row in rows:
        key, value, kind = row["id"], row["value"], row["kind"]
        if kind == "offers":
            if 218 <= value["LineupID"] <= 222:
                contents = cosmetics[value["Name"]]
                if value["GP"] != 6:
                    raise ValueError("White Wings price mismatch")
            else:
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
    if isinstance(row, list):
        return "[" + ", ".join(map(table, row)) + "]"
    if isinstance(row, dict):
        return "{ " + ", ".join(f"{k} = {table(v)}" for k, v in row.items()) + " }"
    return str(row)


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


def box_stock(text, index, info):
    body = text.split("抽選上限", 1)[1].split("</table>", 1)[0]
    stock, missing, records = {}, [], []
    span = 0
    for row in re.findall(r"<tr[^>]*>(.*?)</tr>", body, re.S):
        cells = [html.unescape(re.sub("<[^>]+>", "", cell)).strip()
                 for cell in re.findall(r"<td[^>]*>(.*?)</td>", row, re.S)]
        if not span:
            rank = "SABC".index(cells.pop(0).translate(str.maketrans("ＳＡＢＣ", "SABC"))) + 1
            size = re.search(r'rowSpan="(\d+)"', row)
            span = int(size[1]) if size else 1
        span -= 1
        label, quantity, copies = cells
        records.append(dict(name=label, rank=rank, quantity=int(quantity), stock=int(copies)))
        if min(int(quantity), int(copies)) < 1:
            raise ValueError(f"invalid box quantity for {label}")
        if len(index.get(label, [])) != 1:
            missing.append(label)
            continue
        item = index[label][0]
        if item in stock:
            raise ValueError(f"invalid box stock for {label}")
        stock[item] = dict(count=int(quantity), rank=rank, weight=int(copies))
    if span or not stock:
        raise ValueError("incomplete box table")
    info["missing_box_items"] = missing
    if missing:
        info["stock_table"] = records
    return None if missing else stock


def seasonal_boxes(root, items):
    """Members notices list copy limits and quantities but omit UI rank."""
    index = defaultdict(list)
    for grade in (0, 4):
        for label, keys in base_items(root, items, grade).items():
            index[label].extend(keys)
    boxes = {}
    for source, key, title, size in (
        (1354, 1354, "チョコフォンデュロット", 75),
        (2018, 1354, "チョコフォンデュロット", 75),
        (2055, 2055, "ホワイトデーロット", 77),
    ):
        page = root / f"ddon-members/docs/info/detail/2/{source}.mdx"
        text = " ".join(re.sub("<[^>]+>", " ", page.read_text(encoding="utf8")).split())
        offer = text.split("1プレイ： 黄金石×1 11プレイ： 黄金石×10")[-1]
        if offer == text or f"「{title}」で入手可能なアイテム" not in offer:
            raise ValueError(f"unverified bundle on {source}")
        table_text = offer.split("抽選上限回数", 1)[1]
        prizes = {}
        for label, weapon, count, stock in re.findall(r"(\S+?)(\([^)]+\))?×(\d+) (\d+)", table_text):
            if len(index[label]) != 1:
                raise ValueError(f"ambiguous seasonal prize {label}")
            item = index[label][0]
            if item in prizes or min(int(count), int(stock)) <= 0:
                raise ValueError(f"invalid seasonal stock {label}")
            prizes[item] = dict(count=int(count), rank=1 if weapon else 2, weight=int(stock))
        if len(prizes) != 21 or sum(p["weight"] for p in prizes.values()) != size:
            raise ValueError(f"incomplete seasonal box on {source}")
        box = dict(name=title, prizes=prizes, draws={1: dict(count=1, gp=1), 2: dict(count=11, gp=10)})
        if boxes.setdefault(key, box) != box:
            raise ValueError(f"stock differs across editions of {title}")
    return boxes


def notice(root, number):
    return (root / f"ddon-members/docs/info/detail/2/{number}.mdx").read_text(encoding="utf8")


def plain(text):
    return " ".join(re.sub("<[^>]+>", " ", text).split())


def incomplete_tables(root, index, upgraded):
    """Keep known item IDs even where a safe checkout cannot be derived."""
    pending = {}
    for source in (1367, 1478, 1587):
        page = notice(root, source)
        if "3個ずつ" not in plain(page):
            raise ValueError(f"unverified crest quantity {source}")
        tables = [t for t in re.findall(r"<table[^>]*>(.*?)</table>", page, re.S)
                  if "クレストの性能" in t]
        for i, body in enumerate(tables, 1):
            ids = []
            for row in re.findall(r"<tr[^>]*>(.*?)</tr>", body, re.S)[1:]:
                label = plain(row).split()[0].removesuffix("×3").replace("クレスト4", "クレスト４")
                item, = index[label]
                ids.append(item)
            gap = "22 of 24 named" if source == 1367 else "copy limits unknown"
            pending[f"members/{source}/{i}"] = dict(items=ids, count=3, gap=gap)
    text = plain((root / "ddon-shop/docs/payment/lot/28.mdx").read_text(encoding="utf8"))
    fields = text.split("性能LV ")[1].split()
    ids = []
    for label in fields[::4]:
        item, = index.get(label) or upgraded[label]
        ids.append(item)
    if len(fields) != 236 or len(set(ids)) != 59:
        raise ValueError("incomplete anniversary list")
    pending["shop/28"] = dict(items=ids, gap="header 7 GP contradicts body 2 GP or 20 tickets")
    return pending


def fixed_boxes(root, index):
    boxes = {}
    for key, title, size, stock, prices, terms in (
        (1104, "1回1黄金石！ジュエリーつかみ取り！", 9, 5, [(1, 1), (11, 10)], "1回： 1黄金石 11連続： 10黄金石"),
        (1180, "双力双魔・改クレストロット", 25, 4, [(1, 1), (10, 10), (30, 30)],
         '1プレイ： 1黄金石 10プレイ： 10黄金石 {" 30プレイ:"} 30黄金石'),
        (1544, "渾身のクレストロット", 25, 2, [(1, 1), (10, 10)],
         "1プレイ： 1黄金石 (1日1回無料でプレイ可能/毎日0時にリセット) 10プレイ： 10黄金石"),
    ):
        page = notice(root, key)
        text = plain(page)
        if title not in text or terms not in text or not re.search(
                rf"それぞれ\s*{stock}個\s*ずつ入っており、\s*全部で{stock*size}個", text):
            raise ValueError(f"unverified box terms on {key}")
        body, = (t for t in re.findall(r"<table[^>]*>(.*?)</table>", page, re.S)
                 if "アイテム概要" in t or "クレストの性能" in t)
        prizes = {}
        for row in re.findall(r"<tr[^>]*>(.*?)</tr>", body, re.S)[1:]:
            label = plain(row).split()[0].removesuffix("×1")
            item, = index[label]
            prizes[item] = dict(count=1, rank=1, weight=stock)
        if len(prizes) != size:
            raise ValueError(f"invalid prize count on {key}")
        draws = {i: dict(count=n, gp=gp) for i, (n, gp) in enumerate(prices, 1)}
        boxes[key] = dict(name=title, prizes=prizes, draws=draws)
    return boxes


def equipment_pool(root, number, text, title, upgraded):
    """The published slot table groups max-grade items by position, not rarity."""
    body = plain(text)
    sizes = [5, 5, 2, 2] if number in (47, 51) else [3, 3, 3, 2, 2]
    counts = {47: [2, 2, 1, 1], 51: [4, 4, 2, 2]}.get(number, [1] * 5)
    evidence = plain(notice(root, 1327)) if number == 47 else body
    if ("最大強化" not in evidence or not re.search(r"1(?:回|プレイ)：7黄金石", body)
            or not re.search(rf"{sum(counts)}(?:連|プレイ)：30黄金石", body)):
        raise ValueError(f"invalid equipment terms on {number}")
    rows = body.split("抽選アイテム 部位 ", 1)[1].split(" このトレジャーズ", 1)[0]
    groups = re.findall(r"(\d+)(?:～(\d+))?枠目 (.*?)(?= \d+|$)", rows)
    slots, prizes = [], {}
    start = 1
    for (first, last, group), size, count in zip(groups, sizes, counts, strict=True):
        fields = group.split()
        if len(fields) != size * 2 or int(first) != start or int(last or first) != start + count - 1:
            raise ValueError(f"invalid slot range on {number}")
        ids = []
        for label in fields[::2]:
            item, = upgraded[label]
            if item in prizes:
                raise ValueError(f"repeated prize {item}")
            prizes[item] = dict(count=1, rank=1, weight=1)
            ids.append(item)
        slots.append(dict(count=count, items=ids))
        start += count
    draws = {1: dict(count=1, gp=7), 2: dict(count=sum(counts), gp=30, slots=slots)}
    return dict(name=title, prizes=prizes, draws=draws)


def seasonal_sets(root, index, upgraded):
    """Split gender-specific rows while keeping repeated and overlapping groups."""
    pools = {}
    for source, gp, sizes, variants in (
        (1159, 18, [3, 2, 2, 2, 2, 1, 1], [(1159, "仮装パーティの招待状", "")]),
        (1296, 30, [6, 6, 6, 5, 9, 2, 2, 2, 8],
         [(12961, "おしゃれ女子の福袋", "女性用"), (12962, "おしゃれ男子の福袋", "男性用")]),
        (1386, 30, [5, 5, 2, 2, 14],
         [(13861, "紅蓮＆騎士団長セット", "男性用"), (13862, "紅蓮＆副団長セット", "女性用")]),
    ):
        page = notice(root, source)
        body, = (t for t in re.findall(r"<table[^>]*>(.*?)</table>", page, re.S) if "抽選枠" in t)
        for key, name, gender in variants:
            if name not in page or not re.search(rf"1回：? {gp}黄金石", plain(page)):
                raise ValueError(f"unverified set {name}")
            slots, prizes = [], {}
            skip = False
            start = 1
            for row in re.findall(r"<tr[^>]*>(.*?)</tr>", body, re.S)[1:]:
                cells = [plain(c) for c in re.findall(r"<td[^>]*>(.*?)</td>", row, re.S)]
                match = re.match(r"(\d+)枠目(?:～(\d+)枠目)?", cells[0])
                if match:
                    header = cells.pop(0)
                    skip = "性用" in header and gender not in header
                    if not skip:
                        if int(match[1]) != start:
                            raise ValueError(f"slot gap in {name}")
                        end = int(match[2] or match[1])
                        slots.append(dict(count=end-start+1, items=[]))
                        start = end + 1
                if skip:
                    continue
                label, count = re.fullmatch(r"([^()×]+)(?:\([^)]+\))?×(\d+)(?: .*)?", cells[0]).groups()
                label = label.replace(" ", "　")
                choices = upgraded.get(label) if source == 1386 or label.startswith("仮装") else None
                item, = choices or index[label]
                prize = dict(count=int(count), rank=1, weight=1)
                if prizes.setdefault(item, prize) != prize or item in slots[-1]["items"]:
                    raise ValueError(f"inconsistent prize {label}")
                slots[-1]["items"].append(item)
            if [len(s["items"]) for s in slots] != sizes or start != (8 if source == 1159 else 12):
                raise ValueError(f"incomplete set {name}")
            pools[key] = dict(name=name, prizes=prizes, draws={1: dict(count=start-1, gp=gp, slots=slots)})
    return pools


def outfit_bag(text, title, index):
    body = plain(text)
    if "1回：30黄金石" not in body:
        raise ValueError(f"unverified bag {title}")
    tables = [t for t in re.findall(r"<table[^>]*>(.*?)</table>", text, re.S) if "アイテム名" in t]
    groups = []
    if not tables:
        # Community restorations use a flat prize list, sometimes with an "or" heading.
        rows = re.findall(r"(\S+?)\s*×(\d+)", body)
        if pair := re.search(r"主なアイテム (\S+) or (\S+)", body):
            rows = [(label, "1") for label in pair.groups()] + rows
        elif body.count("全て入手") != 2:
            raise ValueError(f"incomplete guarantee {title}")
        groups = [rows[:2], rows[2:6], rows[6:]]
    else:
        if body.count("以下のものを全て") != 2:
            raise ValueError(f"unverified contents {title}")
        for i, t in enumerate(tables):
            rows = []
            for row in re.findall(r"<tr[^>]*>(.*?)</tr>", t, re.S)[1:]:
                cells = [plain(c) for c in re.findall(r"<td[^>]*>(.*?)</td>", row, re.S)]
                rows.append((cells[0], cells[-1] if i == 2 else "1"))
            groups.append(rows)
    prizes, slots = {}, []
    for group, (rows, size) in enumerate(zip(groups, (2, 4, 7), strict=True)):
        if len(rows) != size:
            raise ValueError(f"incomplete bag {title}")
        ids = []
        for label, amount in rows:
            item, = index[label]
            quantity = int(amount)
            if item in prizes or quantity < 1:
                raise ValueError(f"invalid bag item {item}")
            prizes[item] = dict(count=quantity, rank=group+1, weight=1)
            ids.append(item)
        slots.extend(dict(count=1, items=pool) for pool in ([ids] if group == 0 else [[i] for i in ids]))
    return dict(name=title, prizes=prizes, draws={1: dict(count=len(slots), gp=30, slots=slots)})


def archived_lots(root, index, upgraded):
    """Keep local IDs separate from both website numbering and captured IDs."""
    archive, pools, boxes = {}, {}, {}
    pages = root / "ddon-shop/docs/payment/lot"
    pattern = r"([SABC])級品アイテム\s*\(全(\d+)種/入手確率:([\d.]+)%\)"
    for page in sorted(pages.glob("[0-9]*.mdx")):
        text = page.read_text(encoding="utf8")
        title = re.search(r'^title: "(.+?)"', text, re.M)[1]
        header = " ".join(re.sub("<[^>]*>", " ", text.split("*/}")[-1]).split())[:220]
        prices = re.findall(r"\(([^()]{1,60}黄金石[^()]{0,50})\)", header)
        info = archive[page.stem] = dict(name=title, prices=prices)
        if page.stem in ("23", "24", "35", "36", "45", "46", "49", "50"):
            key = info["local_id"] = 1000 + int(page.stem)
            pools[key] = outfit_bag(text, title, index)
            continue
        if page.stem in ("27", "41", "47", "51"):
            key = info["local_id"] = 1000 + int(page.stem)
            pools[key] = equipment_pool(root, int(page.stem), text, title, upgraded)
            continue
        if "抽選上限" in text:
            stock = box_stock(text, index, info)
            if not stock:
                info["gap"] = "unresolved March box items"
                continue
            if prices[:2] != ["1プレイ：1黄金石", "11プレイ：10黄金石"]:
                raise ValueError(f"check box pricing on {page}")
            key = info["local_id"] = 1000 + int(page.stem)
            boxes[key] = dict(name=title, prizes=stock, draws={1: dict(count=1, gp=1), 2: dict(count=11, gp=10)})
            continue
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
    # Page 5 supplies the ordinary bundle for the shared 5/12 pool.
    for number in (1, 2, 5, 14, 15, 19, 22, 37, 48):
        info = archive[str(number)]
        pool = pools[info["local_id"]]
        text = (pages / f"{number}.mdx").read_text(encoding="utf8")
        target = "防具" if number in (14, 15) else "Sランク武器" if number == 37 else "武器"
        if (f"必ず{target}を1種類" not in text
                or not any(re.fullmatch(r"(11連続|10連続\+1|11プレイ)：30黄金石", p) for p in info["prices"])):
            raise ValueError(f"check guarantee on page {number}")
        info["guaranteed"] = target
        cap = 2 if number in (14, 15, 48) else 1
        pool["draws"][2] = dict(count=11, gp=30, guarantee=dict(count=1, max_rank=cap))
    campaign = plain(notice(root, 1550))
    if ("メイン武器10種の中から2本、A級品アイテムのサブ武器2種の中から1本" not in campaign
            or "通常枠でも、 S級品アイテムの入手確率が2倍" not in campaign):
        raise ValueError("unverified May campaign")
    base = pools[1048]
    # Double S from 10% to 20%, sharing the remaining 80% proportionally.
    prizes = {k: dict(p, weight=p["weight"] * (9 if p["rank"] == 1 else 4))
              for k, p in base["prizes"].items()}
    slots = [dict(count=n, items=[k for k, p in prizes.items() if p["rank"] == rank])
             for rank, n in [(1, 2), (2, 1)]]
    if [len(s["items"]) for s in slots] != [10, 2] or sum(
            p["weight"] for p in prizes.values() if p["rank"] == 1) * 5 != sum(
                p["weight"] for p in prizes.values()):
        raise ValueError("unexpected campaign distribution")
    pools[1550] = dict(name=base["name"] + "【武器3本確定】", prizes=prizes,
                       draws={2: dict(count=11, gp=30, slots=slots)})
    base = pools[1037]
    if "S級品の武器を2本、A級品のサブ武器を1本" not in plain(notice(root, 1156)):
        raise ValueError("unverified October campaign")
    slots = [dict(count=n, items=[k for k, p in base["prizes"].items() if p["rank"] == rank])
             for rank, n in [(1, 2), (2, 1)]]
    pools[1156] = dict(name=base["name"] + "【武器3本確定】", prizes=base["prizes"],
                       draws={2: dict(count=11, gp=30, slots=slots)})
    pools.update(seasonal_sets(root, index, upgraded))
    return archive, pools, boxes


def render(report, items):
    lines = []
    for lineup, offer in sorted(report["offers"].items()):
        item, count = next(iter(offer["items"].items()))
        name = offer.get("name") or items[item][0].split("•")[0].strip() + f" x{count}"
        lines.extend([f'[online_shop.offers.{1000 + lineup}]', 'category = 2',
                      f'lineup = {lineup}', 'name = ' + json.dumps(name, ensure_ascii=False),
                      'comment = "Delivered to your Item Post."',
                      f'gp = {offer["gp"]}', f'items = {table(offer["items"])}', ""])
    for key, lot in (report["lots"] | report["archived_pools"] | report["archived_boxes"]).items():
        section = "lots"
        detail = "Local selection. Odds are normalized over available equipment. Repeat wins are possible."
        if key in report["archived_boxes"]:
            section = "boxes"
            detail = f'{sum(p["weight"] for p in lot["prizes"].values())} draws without replacement. Reset restores all stock.'
        elif key == 1550:
            detail = "8 draws at 20% S, then two S weapons and one A weapon. Other odds inferred."
        elif key == 1156:
            detail = "8 ordinary draws, then two S weapons and one A weapon."
        elif key in report["archived_pools"] and 2 not in lot["draws"]:
            detail = "One prize per published slot. Equal weights within each slot."
        elif key in (1027, 1041, 1047, 1051):
            n = lot["draws"][2]["count"]
            armor = 4 if n == 12 else 2
            detail = f"Maximum grade. Equal odds per slot inferred. {n} draws include {n-armor} weapons and {armor} armor pieces."
        elif key in (1023, 1024, 1035, 1036, 1045, 1046, 1049, 1050):
            detail = "One of two outfits, all four crests and seven supply stacks."
        elif key in report["archived_pools"]:
            ranks = "S" if lot["draws"][2]["guarantee"]["max_rank"] == 1 else "S or A"
            detail = f"11 draws include one {ranks} prize. Equal chances within each tier are inferred."
        icon = "lot_icon_170316_00.jpg" if key == 1048 else "icon_lot.png"
        lines.extend([f'[online_shop.{section}.{key}]', 'name = ' + json.dumps(lot["name"], ensure_ascii=False),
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


def check_enemy_exp_sale(root, settings):
    """The later display supplies IDs. The 2017 sale determines activation."""
    page = root / "ddon-members/docs/info/detail/2/1697.mdx"
    text = " ".join(re.sub("<[^>]+>", " ", page.read_text(encoding="utf8")).split())
    offer = settings["gp"]["products"]["7464"]
    if ("【即時発動】討伐経験値5倍コース(2時間)： 8黄金石" not in text
            or "覚者とポーンの獲得経験値が5倍" not in text
            or not offer.get("immediate") or offer["seconds"] != 7200 or offer["count"] != 1
            or offer["courses"] != [10] or offer["gp"] != 8 or offer["lineup"] != 1476):
        raise ValueError("enemy EXP sale disagrees with members notice 1697")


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
    types = (("products", 1, "voucher"), ("masters", 3, "ticket"), ("voices", 7, "voice"),
             ("resets", 9, "reset"))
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


def pending_benefit(lineup):
    """Preserve unsold offers without granting substitutes on an older client."""
    if 1165 <= lineup <= 1185:
        return "level 100 progression outside March"
    if lineup in range(839, 867, 3):
        return "job training unlock and purchase eligibility"
    if lineup in (874, 875):
        return "voice 10 outside supported March palettes"
    if lineup in (457, 458):
        return "timed access to chest drawers 2 and 3"
    if lineup in (1477, 1478):
        return "PP x5 II includes Wild Hunt, introduced after Season 2"
    if lineup in (461, 462):
        return "permanent character shortcut page"
    if lineup in (463, 464):
        return "preset voice phrase pack"
    raise ValueError(f"unclassified GP lineup {lineup}")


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
                               name=value["Name"], gp=value["GP"], reason=pending_benefit(lineup),
                               terms=value["Comment"].replace("\r", ""))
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
    report = adapt(rows, items, materials, index, white_wings(root, items))
    upgraded = base_items(root, items, 4)
    report["archive"], report["archived_pools"], report["archived_boxes"] = archived_lots(
        root, index, upgraded)
    report["incomplete_tables"] = incomplete_tables(root, index, upgraded)
    report["archived_boxes"].update(fixed_boxes(root, index))
    report["archived_boxes"].update(seasonal_boxes(root, items))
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
    check_enemy_exp_sale(root, settings)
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
          len(report["archived_boxes"]), "archived boxes,", len(report["archived_pools"]), "archived bundles,",
          sum(len(pool["prizes"]) for pool in report["archived_pools"].values()), "archived prizes")


if __name__ == "__main__":
    main()
