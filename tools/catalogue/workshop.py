"""Build the local March workshop from the user's extracts, WACZ and capture archive."""

import argparse
import collections
import gzip
import hashlib
import html
import itertools
import json
import re
import subprocess
import tempfile
import unicodedata
import zipfile
from pathlib import Path
from urllib.parse import unquote


def read(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def norm(text):
    return unicodedata.normalize("NFKC", text).strip()


def names(groups):
    # Season 3 groups weapon/armor variants under a single localized name.
    result = {}
    for group in groups:
        name = norm(group.get("ItemName", {}).get("Jp") or "")
        if name:
            for item in group.get("WeaponGroup", group.get("ArmorGroup", [group])):
                if "ItemId" in item:
                    result[item["ItemId"]] = name
    return result


def sword_lines(packet, march, late):
    """Stream 86 category one, excluding the server's Bronze Sword."""
    rows = packet["RecipeList"]
    if (
        packet["Error"]
        or packet["Category"] != 1
        or rows["count"] != len(rows["entries"])
    ):
        raise ValueError("Invalid sword recipe response")
    seen = set()
    for row in rows["entries"]:
        key, item = row["RecipeID"], row["ItemID"]
        if item not in march:
            continue
        if key in seen or row["IsHide"]:
            raise ValueError(f"Duplicate or hidden sword recipe {key}")
        seen.add(key)
        mats = row["CraftMaterialList"]
        ordered = sorted(mats["entries"], key=lambda m: m["SortNo"])
        if (
            not ordered
            or len(ordered) != mats["count"]
            or len({m["ItemID"] for m in ordered}) != len(ordered)
            or any(m["unk_bool"] or m["Num"] <= 0 for m in ordered)
        ):
            raise ValueError(f"Unexpected ingredients for sword {item}")
        for k in [item] + [m["ItemID"] for m in ordered]:
            fields = (
                "Rank",
                "Price",
                "ItemCategory",
                "Grade" if k == item else "Category",
            )
            if (
                k not in march
                or k not in late
                or any(march[k][f] != late[k][f] for f in fields)
            ):
                raise ValueError(f"Different or absent item {k} in sword recipe {key}")
        target = march[item]
        if (target["ItemCategory"], target["Category"], target["Grade"]) != (3, 1, 0):
            raise ValueError(f"Not a base weapon {item}")
        if (key, item) == (221, 62):
            continue
        yield f"\n[craft_recipe.{key}]"
        yield f"category = 1\nitem = {item}"
        yield f"time = {row['Time']}\nnum = {row['Num']}\ncost = {row['Cost']}"
        yield f"exp = {row['Exp']}\nneed_rank = {row['NeedRank']}\nnpc_act = {row['NpcAct']}"
        yield (
            "materials = ["
            + ", ".join(
                f"{{ item = {m['ItemID']}, num = {m['Num']} }}" for m in ordered
            )
            + "]"
        )


def furniture_tables(raw):
    for row in re.findall(r"<tr\b[^>]*>(.*?)</tr>", raw, re.DOTALL):
        cells = [
            norm(html.unescape(re.sub("<[^>]+>", " ", cell))).removesuffix(" ?")
            for cell in re.findall(r"<td\b[^>]*>(.*?)</td>", row, re.DOTALL)
        ]
        if cells and len(cells[0]) < 100:
            yield cells


def furniture(pages, layouts, goals, jp, index, mats):
    """Join the two archive tables only through unique March identities."""

    def unique(records):
        grouped = collections.defaultdict(set)
        for key, value in records:
            grouped[key].add(value)
        return {k: next(iter(v)) for k, v in grouped.items() if len(v) == 1}

    products = unique(
        (jp[k], k)
        for k in layouts
        if k in jp and k in index and index[k]["ItemCategory"] == 6
    )
    scrolls = unique(
        (jp[k], k) for k in index if k in jp and index[k]["ItemCategory"] == 7
    )
    unlocks = unique(
        (row[0], row[1])
        for row in furniture_tables(pages["アチーブメント/家具レシピ"])
        if len(row) == 3
    )
    result = []
    for row in furniture_tables(pages["クラフト/特殊/家具"]):
        if len(row) != 5:
            continue
        name, rank, price, duration, ingredients = row
        if name == "ダイニングフラワーポット":
            name = "ダイニング・フラワーポット"
        goal = unlocks.get(name)
        if goal == "愛こそ全て":
            goal = "愛こそすべて"
        k = products.get(name)
        scroll = scrolls.get("レシピ:" + name)
        if not k or not scroll or not goals.get(goal):
            continue
        if not re.fullmatch(r"\d+:[0-5]\d:[0-5]\d", duration):
            continue
        h, m, s = map(int, duration.split(":"))
        if not rank.isdecimal() or not price.isdecimal():
            continue
        if not re.fullmatch(r"(?:[^×]+×[1-9]\d*)+", ingredients):
            continue
        parts = re.findall(r"([^×]+)×(\d+)", ingredients)
        if any(len(mats.get(mat.strip(), [])) != 1 for mat, _ in parts):
            continue
        materials = tuple((mats[mat.strip()][0], int(n)) for mat, n in parts)
        if k == 13245:
            # March exits while listing Light Meal Set in wiki order. The client
            # displayed and consumed all four ingredients in ascending ID order.
            materials = tuple(sorted(materials))
        layout = layouts[k]
        result.append(
            (
                k,
                (
                    int(rank),
                    int(price),
                    3600 * h + 60 * m + s,
                    materials,
                    goals[goal],
                    scroll,
                    layout["LayoutId"],
                    layout["OmId"],
                ),
            )
        )
    return unique(result)


def room_lines(base, pages, jp, index, mats):
    march = base / "ddon-data-s2/client/02030004"
    layouts = read(march / "MyRoom/param/furniture_item.fni.json")["FurnitureItemList"]
    path = "ui/gui_cmn/ui/00_param/achievement.acv.json"
    early = {a["Id"]: a for a in read(march / path)["AchievementDataList"]}
    late = read(base / "ddon-data/client/03040008" / path)["AchievementDataList"]
    goals = collections.defaultdict(set)
    for a in late:
        b = early.get(a["Id"])
        name = (a.get("AchievementName") or {}).get("Jp")
        if name and b and all(a[x] == b[x] for x in ("Category", "TargetNum")):
            goals[norm(name)].add(a["Id"])
    recipes = furniture(
        pages,
        {r["ItemId"]: r for r in layouts},
        {k: min(v) for k, v in goals.items() if len(v) == 1},
        jp,
        index,
        mats,
    )
    # S3 stream65 TCP 9. Use only static identity fields, never player state.
    folder = base / "ddon-data/packets/decrypted_json"
    paths = sorted(
        folder.glob("stream65-*tcp-stream-9/1894_*GET_FURNITURE_REWARD_LIST_RES*.json")
    )
    if len(paths) != 1:
        raise ValueError("Expected one stream65 TCP 9 furniture list at packet 1894")
    packet = read(paths[0])["packet"]
    rewards = {}
    for entry in packet["RewardList"]["entries"]:
        item = entry["FurnitureItemId"]
        if item not in recipes:
            continue
        if (
            entry["AchieveIdenfier"]["Uid"] != recipes[item][4]
            or entry["RewardId"] != entry["SortId"]
        ):
            raise ValueError(f"Inconsistent furniture identity for {item}")
        if item in rewards or entry["RewardId"] in rewards.values():
            raise ValueError(f"Duplicate furniture reward for {item}")
        rewards[item] = entry["RewardId"]
    if rewards.keys() != recipes.keys():
        raise ValueError("Missing furniture reward identity")
    print("Furniture with achievement and layout", len(recipes))
    for k, (rank, cost, seconds, materials, goal, scroll, slot, om) in sorted(
        recipes.items()
    ):
        yield f"\n[craft_recipe.{40000 + k}]"
        yield "category = 27"
        yield f"item = {k}\ntime = {seconds}\nnum = 1\ncost = {cost}"
        yield f"exp = 1500\nneed_rank = {rank}\nnpc_act = 1"
        yield (
            "materials = ["
            + ", ".join(f"{{ item = {i}, num = {n} }}" for i, n in materials)
            + "]"
        )
        yield f"furniture = {{ reward = {rewards[k]}, achievement = {goal}, blueprint = {scroll}, slot = {slot}, om = {om} }}"


def haig(z, production, pages):
    """Read only successful wiki HTML responses at their CDX offsets."""
    found = {}
    with gzip.GzipFile(fileobj=z.open("indexes/index.cdx.gz")) as index:
        for line in index:
            info = json.loads(line.split(b" ", 2)[2])
            if info.get("mime") != "text/html" or info.get("status") != "200":
                continue
            key = norm(unquote(info["url"]).partition("/dd-on/?")[2])
            room = key in ("アチーブメント/家具レシピ", "クラフト/特殊/家具")
            if not key or ("/" in key and not room) or key in found:
                continue
            with z.open("archive/" + info["filename"]) as resp:
                resp.seek(int(info["offset"]))
                raw = gzip.decompress(resp.read(int(info["length"]))).split(
                    b"\r\n\r\n", 2
                )[-1]
                if raw.startswith(b"\x1f\x8b"):
                    raw = gzip.decompress(raw)
                if room:
                    pages[key] = raw.decode("utf8")
                    continue
                if "強化素材".encode() not in raw:
                    continue
                text = re.sub(r"\s+", " ", re.sub("<[^>]+>", " ", raw.decode("utf8")))
                page = norm(html.unescape(text))
                match = re.search(
                    re.escape(key) + r"\s+\d+\s+([0-9,]+)G\s+\d+:",
                    page.partition("作業費用")[2],
                )
                if match:
                    production[key].add(int(match[1].replace(",", "")))
                found[key] = html.unescape(
                    text.split("強化素材", 1)[1].split("&uarr;")[0]
                )
    return found


def fc2(z, production):
    found = {}
    for path in z.namelist():
        if not path.startswith("archive/text-"):
            continue
        with gzip.GzipFile(fileobj=z.open(path)) as stream:
            key = None
            for line in stream:
                if line.startswith(b"WARC-Target-URI: "):
                    key = norm(unquote(line.decode().strip().split("/")[-1]))
                if line.startswith(b"Content-Length: "):
                    stream.readline()
                    text = stream.read(int(line.split()[-1])).decode("utf8")
                    if key and "強化費用" in text[:1100]:
                        match = re.search(r"作業費用\s+([0-9,]+)G", norm(text))
                        if match:
                            production[key].add(int(match[1].replace(",", "")))
                        found[key] = text.split("強化費用", 1)[1].split("クラフト")[0]
    return found


def wiki(folder, stem, parser, seven, production):
    with tempfile.TemporaryDirectory() as tmp:
        path = folder / (stem + ".wacz")
        if not path.exists():
            subprocess.run(
                [seven, "e", str(folder / (stem + ".7z")), "-o" + tmp, stem + ".wacz"],
                check=True,
                stdout=subprocess.DEVNULL,
            )
            path = Path(tmp) / (stem + ".wacz")
        with zipfile.ZipFile(path) as archive:
            return parser(archive, production)


def rows(text, materials, source, partial=None):
    # Haig labels the result. FC2 also has tables labeled by starting grade.
    # A separate 真 row describes evolution beyond the fourth star.
    text = re.split(r"\s真\s+\d", norm(text), maxsplit=1)[0]
    fields = re.split(r"★\s*([0-4])", re.sub(r"(?<=\d),(?=\d{3}\s*G)", "", text))
    if fields[1::2] != list("1234" if source == "haig" else "01234"):
        return {}
    cells = fields[2::2]
    if source == "fc2":
        first, last = (
            bool(re.search(r"[×x]\s*\d|G", re.split("入手方法|備考", s)[0]))
            for s in (cells[0], cells[-1])
        )
        if first == last:
            return {}
        cells = cells[:4] if first else cells[1:]
    result = {}
    for grade, cell in enumerate(cells):
        cell = re.split("進化|入手方法|備考", cell)[0].strip()
        # A quantity followed by a bare G is a missing price. Never split the digits.
        match = re.fullmatch(r"(.*?)[、,\s]+([1-9]\d*)\s*G", cell, re.DOTALL)
        # Even rejected rows can rule out a family prediction. A broken or
        # duplicated ingredient list must not be silently replaced by a peer.
        if partial is not None:
            price_only = re.search(r"[、,]\s*([1-9]\d*)\s*G$", cell)
            if match or price_only:
                partial[grade] = int(match[2] if match else price_only[1])
            if re.search(r"[×☓]|x\s*\d", cell):
                partial[grade] = None
        if "?" in cell:
            continue
        if match:
            body, price = match.groups()
        elif re.search(r"[×x☓]\s*\d+、\s*G$", cell):
            body, price = cell[:-1], None
        else:
            continue
        # Strip only leading numeric stat columns. Every other token must resolve.
        body = re.sub(r"^(?:(?:\d+|[-ー])\s+)+", "", body.strip())
        body = (
            re.sub(r"[\s\[\]]+", "", body)
            .replace(",", "、")
            .replace("☓", "×")
            .strip("、")
        )
        parts = re.findall(r"([^×、]+?)[×x](\d+)、?", body)
        if not parts or re.sub(r"([^×、]+?)[×x](\d+)、?", "", body):
            continue
        if len({name for name, _ in parts}) != len(parts):
            continue
        if all(
            len(materials.get(name, ())) == 1 and int(num) > 0 for name, num in parts
        ):
            if partial is not None:
                partial.pop(grade, None)
            result[grade] = (
                int(price) if price is not None else None,
                sorted((materials[name][0], int(num)) for name, num in parts),
            )
    return result


def community_rows(repo, rev, pairs):
    """Use only matches to independently obtained March templates."""
    path = "Arrowgene.Ddon.Shared/Files/Assets/CraftingRecipesGradeUp.json"
    data = json.loads(
        subprocess.check_output(["git", "-C", str(repo), "show", f"{rev}:{path}"])
    )
    found = {}
    for group in data:
        for row in group["RecipeList"]:
            k = row["ItemID"]
            if pairs.get(k) != row["GradeupItemID"]:
                continue
            ingredients = tuple(
                sorted((m["ItemId"], m["Num"]) for m in row["CraftMaterialList"])
            )
            found[k] = None if k in found else (row["Cost"], ingredients)
    return found


def corroborate(repo, pairs, items, recipes):
    # The later commit generated replacements. A change disqualifies a candidate.
    before = community_rows(repo, "2e4bd1b0375bf223dead96051bc39e4269f317cb", pairs)
    after = community_rows(repo, "adae0743da8e398d7268f7f20801c9f950a7a443", pairs)

    def key(k, cost, ingredients):
        item = items[k]
        return (
            item["Category"],
            item["Rank"],
            item["Grade"],
            item["Price"],
            cost,
            tuple(ingredients),
        )

    templates = {
        key(k, cost, ingredients): k
        for k, (cost, ingredients, _, src) in sorted(recipes.items())
        if src in {"s1", "haig", "fc2"}
    }
    for k in sorted(pairs.keys() - recipes.keys()):
        match = before.get(k)
        if not match or match == (1000, ((13811, 1),)) or match != after.get(k):
            continue
        donor = templates.get(key(k, *match))
        if donor is not None:
            cost, ingredients, _, _ = recipes[donor]
            recipes[k] = (cost, ingredients, 6, f"peer-{donor}")


def pricing(base, pairs, items, jp, production, recipes, unpriced, estimate):
    old = read(
        base
        / "ddon-data-s1/client/01010004/craft_common/craft/craftrecipe.5810D1F1.json"
    )
    fees = {r["ItemId"]: r["Gold"] for r in old["CraftRecipeList"] if r["Gold"]}
    roots = {}
    for k in pairs:
        if items[k]["Grade"] == 0:
            current = k
            while current in pairs:
                roots[current] = k
                current = pairs[current]
            values = production.get(jp.get(k), set())
            if len(values) == 1:
                fees.setdefault(k, next(iter(values)))
    observed = collections.defaultdict(list)
    scores = collections.defaultdict(collections.Counter)
    candidates = {}
    for k, root in roots.items():
        fee = fees.get(root)
        if not fee:
            continue
        item = items[k]
        rank = item["Rank"]
        tier = next((limit for limit in (8, 12, 50, 75) if rank <= limit), None)
        if tier is None:
            continue
        predicted = ((fee + 49) // 50) * 10 if tier <= 12 else fee // 10
        key = (rank, item["Category"], item["Grade"], fee)
        if k not in recipes:
            candidates[k] = (key, predicted)
            continue
        cost = recipes[k][0]
        observed[key].append(cost)
        # Keep all stars of a given equipment family in the same partition.
        partition = (
            "holdout"
            if hashlib.sha256(str(root).encode()).digest()[0] < 51
            else "reference"
        )
        scores[tier, partition][cost == predicted] += 1
    for (tier, partition), score in sorted(scores.items()):
        print(f"Rank through {tier} {partition}: {score[True]}/{score.total()} exact")
    print(
        "Gaps with production fees",
        len(candidates),
        "with unpriced materials",
        len(unpriced.keys() - recipes.keys()),
        "both",
        len(candidates.keys() & unpriced.keys()),
    )
    if estimate:
        for k, (key, predicted) in candidates.items():
            peers = observed[key]
            if (
                unpriced.get(k)
                and 15 <= key[0] <= 50
                and predicted > 0
                and len(peers) >= 2
                and set(peers) == {predicted}
            ):
                recipes[k] = (predicted, unpriced[k], 6, "estimated")


def families(pairs, items, recipes, unpriced, partial, install):
    """Leave one grade or a whole item out. Never learn from another prediction."""
    published = {
        k: (fee, tuple(sorted(materials)))
        for k, (fee, materials, _, source) in recipes.items()
        if source in {"s1", "haig", "fc2"}
    }
    groups = collections.defaultdict(list)
    for root in sorted(pairs):
        item = items[root]
        if item["Grade"] != 0:
            continue
        chain = []
        current = root
        while current in pairs:
            chain.append(current)
            current = pairs[current]
        if len(chain) == 4:
            key = tuple(
                item[field] for field in ("Category", "Rank", "Price", "IsUseLv")
            )
            groups[key].append(chain)

    # Secondary evidence only. Keep the original strict donor as a control.
    by_rank = collections.defaultdict(list)
    for (_, rank, _, _), group in groups.items():
        by_rank[rank].extend(group)

    def predict(chain, grade, peers, anchors):
        donors = [
            other[grade]
            for other in peers
            if other != chain
            and other[grade] in published
            and all(published.get(other[j]) == published[chain[j]] for j in anchors)
        ]
        if not donors:
            return None, "no_match"
        values = {published[k] for k in donors}
        if len(values) != 1:
            return None, "disagreement"
        fee, materials = values.pop()
        base = items[chain[0]]
        armor = 3 <= base["Category"] <= 9 and base["Rank"] >= 15
        if anchors:
            tier = "high" if len(donors) >= 2 else "medium"
            rule = "sibling"
        elif armor and len(donors) >= 2:
            tier, rule = "high", "armor"
        else:
            tier, rule = "low", "metadata"
        extra = {}
        if tier == "medium":
            matches = [
                other[grade]
                for other in by_rank[base["Rank"]]
                if other != chain
                and other[grade] in published
                and other[grade] not in donors
                and all(published.get(other[j]) == published[chain[j]] for j in anchors)
            ]
            extra["support"] = sorted(
                k for k in matches if published[k] == (fee, materials)
            )
            extra["conflicts"] = sorted(set(matches) - set(extra["support"]))
        return {
            **extra,
            "confidence": tier,
            "rule": rule,
            "donors": donors,
            "anchors": [chain[j] for j in anchors],
            "fee": fee,
            "materials": materials,
        }, None

    scores = collections.defaultdict(collections.Counter)
    failures = []
    candidates = {}
    refused = collections.Counter()
    for peers in groups.values():
        for chain in peers:
            for grade, k in enumerate(chain):
                anchors = [
                    j for j, i in enumerate(chain) if j != grade and i in published
                ]
                if k in published:
                    for mask, visible in (("grade", anchors), ("whole", [])):
                        guess, reason = predict(chain, grade, peers, visible)
                        if reason:
                            scores[f"{mask}/abstain"][reason] += 1
                            continue
                        label = f"{mask}/{guess['rule']}/{guess['confidence']}"
                        cost, materials = published[k]
                        correct = (
                            guess["fee"] == cost and guess["materials"] == materials
                        )
                        if guess.get("support") and not guess["conflicts"]:
                            audit = scores["grade/medium/rank_agreement"]
                            audit["tested"] += 1
                            audit["exact"] += int(correct)
                        scores[label]["tested"] += 1
                        scores[label]["exact"] += int(correct)
                        scores[label]["fee"] += int(guess["fee"] == cost)
                        scores[label]["materials"] += int(
                            guess["materials"] == materials
                        )
                        if not correct:
                            failures.append((label, k))
                    continue
                if k in recipes:
                    continue
                guess, reason = predict(chain, grade, peers, anchors)
                if reason:
                    refused[reason] += 1
                    continue
                if k in unpriced and (
                    not unpriced[k] or tuple(unpriced[k]) != guess["materials"]
                ):
                    refused["material_conflict"] += 1
                    continue
                if k in partial and partial[k] != {guess["fee"]}:
                    refused["partial_wiki_conflict"] += 1
                    continue
                guess["installed"] = install and guess["confidence"] == "high"
                candidates[k] = guess
                if guess["installed"]:
                    provenance = (
                        "family-high-"
                        + guess["rule"]
                        + "-"
                        + ",".join(map(str, guess["donors"]))
                    )
                    recipes[k] = (guess["fee"], guess["materials"], 6, provenance)
    print(
        "Family confidence",
        collections.Counter(g["confidence"] for g in candidates.values()),
    )
    for label, totals in sorted(scores.items()):
        print(label, dict(totals))
    return {
        "validation": scores,
        "mismatches": failures,
        "candidates": candidates,
        "abstentions": refused,
    }


def build(base, seven, backups, community, estimate, infer):
    data = base / "ddon-data"
    items = read(base / "ddon-data-s2/client/02030004/base/etc/itemlist.ipa.json")[
        "ItemParamList"
    ]
    groups = read(data / "client/03040008/base/etc/itemlist.ipa.json")["ItemParamList"]
    jp = names(groups)
    index = {x["ItemId"]: x for x in items}
    mats = collections.defaultdict(list)
    for k, item in index.items():
        if item["ItemCategory"] in (1, 2) and k in jp:
            mats[jp[k]].append(k)
    pairs = {
        x["ItemId"]: y["ItemId"]
        for x, y in itertools.pairwise(items)
        if x["ItemCategory"] == y["ItemCategory"] == 3
        and x["Category"] == y["Category"]
        and x["Grade"] < 4
        and y["Grade"] == x["Grade"] + 1
        and y["NameId"] == x["NameId"] + 1
    }
    old = read(
        base
        / "ddon-data-s1/client/01010004/craft_common/craft/craftrecipe2.5810D1F1.json"
    )
    recipes = {}
    for r in old["CraftRecipeList"]:
        k = r["ItemId"]
        # The second resource uses the production time field for the target ID.
        if pairs.get(k) != r["CreateTime"]:
            continue
        materials = sorted((m["ItemId"], m["Num"]) for m in r["MaterialDataList"])
        if materials and all(i in index and n > 0 for i, n in materials):
            recipes[k] = (r["Gold"], materials, r["Exp"], "s1")
    counts = collections.Counter()
    production = collections.defaultdict(set)
    unpriced = {}
    partial = collections.defaultdict(set)
    grouped = collections.Counter((jp.get(k), index[k]["Grade"]) for k in pairs)
    pages = {}
    for src, stem, parser in [
        ("haig", "h1g-dd-on", lambda z, p: haig(z, p, pages)),
        ("fc2", "fc2-dogmaonlineyyy", fc2),
    ]:
        tables = wiki(backups, stem, parser, seven, production)
        for k, target in pairs.items():
            name, grade = jp.get(k), index[k]["Grade"]
            if not name or jp.get(target) != name or grouped[name, grade] != 1:
                continue
            incomplete = {}
            entry = rows(tables.get(name, ""), mats, src, incomplete).get(grade)
            if grade in incomplete:
                partial[k].add(incomplete[grade])
            if entry is None:
                continue
            if entry[0] is None:
                if unpriced.setdefault(k, entry[1]) != entry[1]:
                    unpriced[k] = None
                continue
            if k in recipes:
                counts[
                    src + (" agreement" if recipes[k][:2] == entry else " conflict")
                ] += 1
            else:
                # The wiki does not give enhancement XP. Keep the local award explicit.
                recipes[k] = (*entry, 6, src)
    pricing(base, pairs, index, jp, production, recipes, unpriced, estimate)
    if community:
        corroborate(community, pairs, index, recipes)
    report = families(pairs, index, recipes, unpriced, partial, infer)
    packets = sorted(
        (data / "packets/decrypted_json").glob(
            "stream86*9/*_S2C_CRAFT_GET_CRAFT_SETTING_RES_*"
        )
    )
    lists = [
        {x["m_unValue"] for x in read(f)["packet"]["ColorRegulateItemList"]["entries"]}
        for f in packets
    ]
    if len(lists) != 2 or lists[0] != lists[1]:
        raise ValueError("Expected the two matching stream86 color lists")
    blocked = sorted(
        i for i in lists[0] if i in index and index[i]["ItemCategory"] == 3
    )
    print(
        "March transitions",
        len(pairs),
        "blocked",
        len(blocked),
        "sources",
        collections.Counter(r[3].split("-")[0] for r in recipes.values()),
        counts,
    )
    missing = sorted(pairs.keys() - recipes.keys())
    print("Unresolved", len(missing))
    lines = [
        "[workshop.recovered]",
        f"blocked_colors = {blocked}",
        "[workshop.recovered.rows]",
    ]
    for k, (price, ingredients, xp, src) in sorted(recipes.items()):
        costs = ", ".join(f"{{item={i},num={n}}}" for i, n in ingredients)
        lines.append(
            f"{k} = {{first={60000 + k},stages=[{k},{pairs[k]}],materials=[{costs}],"
            f"cost={price},exp={xp},points=350}} # {src}"
        )
    if len(pages) != 2:
        raise ValueError("Missing Haig furniture or achievement table")
    captures = list(
        (data / "packets/decrypted_json").glob(
            "stream86*_tcp-stream-9/3365_S2C_CRAFT_RECIPE_GET_CRAFT_RECIPE_RES*.json"
        )
    )
    if len(captures) != 1:
        raise ValueError("Expected one sword list at stream 86 TCP 9 packet 3365")
    late = {
        row["ItemId"]: row
        for group in groups
        for row in group.get("WeaponGroup", group.get("ArmorGroup", [group]))
        if "ItemId" in row
    }
    lines.append("\n# Season 3 sword production, stream 86 TCP 9 packet 3365")
    lines.extend(sword_lines(read(captures[0])["packet"], index, late))
    lines.extend(room_lines(base, pages, jp, index, mats))
    return "\n".join(lines) + "\n", missing, report


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument(
        "base", type=Path, help="Parent of ddon-data, ddon-data-s1 and ddon-data-s2"
    )
    cli.add_argument("--wiki", type=Path, help="Folder of WACZ files or 7z backups")
    cli.add_argument("--seven", default="7z", help="7-Zip executable")
    cli.add_argument(
        "--out", type=Path, help="Defaults to BASE/ddon-s2-server/data/workshop.local"
    )
    cli.add_argument(
        "--missing", type=Path, help="Optional unresolved March source IDs"
    )
    cli.add_argument(
        "--check",
        action="store_true",
        help="Compare with the installed file without writing",
    )
    cli.add_argument(
        "--community",
        type=Path,
        help="Local community Git checkout for matching independent recipe templates",
    )
    cli.add_argument(
        "--estimate",
        action="store_true",
        help="Allow corroborated 10 percent prices for otherwise complete rank 15-50 entries",
    )
    cli.add_argument(
        "--families",
        action="store_true",
        help="Include high-confidence equipment family matches",
    )
    cli.add_argument(
        "--family-report",
        type=Path,
        help="Local JSON of predictions, confidence, donors and validation",
    )
    args = cli.parse_args()
    output = args.out or args.base / "ddon-s2-server/data/workshop.local"
    text, gaps, report = build(
        args.base,
        args.seven,
        args.wiki or args.base / "research/wiki-backups",
        args.community,
        args.estimate,
        args.families,
    )
    if args.check:
        if not output.is_file() or output.read_text(encoding="utf8") != text:
            raise SystemExit(f"Missing or stale catalogue: {output}")
    else:
        with tempfile.NamedTemporaryFile(dir=output.parent, delete=False) as pending:
            path = Path(pending.name)
            pending.write(text.encode("utf8"))
        try:
            path.replace(output)
        finally:
            path.unlink(missing_ok=True)
    if args.family_report and not args.check:
        args.family_report.write_text(
            json.dumps(report, indent=2, sort_keys=True) + "\n", encoding="utf8"
        )
    if args.missing and not args.check:
        args.missing.write_text(json.dumps(gaps), encoding="utf8")
