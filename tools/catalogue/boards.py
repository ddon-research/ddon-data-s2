"""Extract dated board observations and independent delivery pools for March research."""

import argparse
import gzip
import html
import json
import re
from collections import defaultdict
from datetime import date
from pathlib import Path
from urllib.parse import unquote

from adapt import base_items, names
from workshop import wiki


def pages(archive, pattern):
    with gzip.GzipFile(fileobj=archive.open("indexes/index.cdx.gz")) as index:
        for line in index:
            entry = json.loads(line.split(b" ", 2)[2])
            match = re.fullmatch(pattern, unquote(entry["url"]))
            if (
                not match
                or entry.get("status") != "200"
                or entry.get("mime") != "text/html"
            ):
                continue
            with archive.open("archive/" + entry["filename"]) as stream:
                stream.seek(int(entry["offset"]))
                raw = gzip.decompress(stream.read(int(entry["length"]))).split(
                    b"\r\n\r\n", 2
                )[2]
                if raw.startswith(b"\x1f\x8b"):
                    raw = gzip.decompress(raw)
                yield match, raw.decode("utf8")


def cells(row):
    return [
        " ".join(html.unescape(re.sub("<[^>]+>", "", s)).split())
        for s in re.findall(r"<td\b[^>]*>(.*?)(?:</td>|</tr>)", row, re.DOTALL)
    ]


def rotations(archive, indexes):
    result = {}
    pattern = r"https://h1g.jp/dd-on/\?ボードクエスト/(2017)年(\d+)月(\d+)日"
    for match, body in pages(archive, pattern):
        day = date(*map(int, match.groups())).isoformat()
        boards = defaultdict(dict)
        # Each location spans three rows. The area column can span multiple locations.
        for table in re.findall(r"<table\b[^>]*>(.*?)</table>", body, re.DOTALL):
            rows = re.findall(r"<tr\b[^>]*>(.*?)</tr>", table, re.DOTALL)
            targets = [cells(row) for row in rows if "×" in row]
            if not targets:
                continue
            if len(targets) != 63:
                raise ValueError((day, len(targets)))
            for first, second, third in zip(*[iter(targets)] * 3, strict=True):
                board = first[0].rstrip(" ?")
                for target in (first[1], second[0], third[0]):
                    m = re.fullmatch(r"(.+?)\s*(?:Lv\.?\s*(\d+))?\s*×\s*(\d*)", target)
                    if not m:
                        raise ValueError((day, board, target))
                    name, level, count = m.groups()
                    kind = "hunts" if level else "deliveries"
                    ids = indexes[kind].get(name, [])
                    row = {
                        "name": name,
                        "count": int(count) if count else None,
                        "candidates": ids,
                    }
                    if level:
                        row["min_level"] = int(level)
                    boards[board].setdefault(kind, []).append(row)
        if len(boards) != 21 or any(
            len(b.get(k, [])) != 3 for b in boards.values() for k in indexes
        ):
            raise ValueError((day, list(boards)))
        result[day] = boards
    if len(result) != 5:
        raise ValueError("Expected five dated board pages")
    return dict(sorted(result.items()))


def pools(archive, indexes):
    items, titles = indexes
    [(_, body)] = pages(archive, r"https://donutland.jp/edl/lestips/boardquests.html")
    # Manun and Ivanos are present in March. Rasnite starts the later boards.
    section = body.split('<section id="QuestList">')[1].split('<section id="Rasnite">')[
        0
    ]
    result = {}
    for location in section.split('<section id="')[1:]:
        board = re.search(r"<h1>(.*?)</h1>", location)[1].replace("　", " ")
        groups = []
        for group in location.split('<section class="questGroup">')[1:]:
            title = re.search(r"<h1>(.*?)</h1>", group)[1]
            # Some source rows omit closing tr and tbody tags.
            tables = re.findall(
                r"<table\b[^>]*>(.*?)</table>", group.split("</section>")[0], re.DOTALL
            )
            quests, rewards, materials, amounts = map(cells, tables)
            if not all((quests, rewards, materials, amounts)):
                raise ValueError((board, title, "incomplete delivery table"))
            groups.append(
                {
                    "group": title,
                    "quests": [
                        {"name": q, "candidates": titles.get(q, [])} for q in quests
                    ],
                    "rewards": [
                        {"exp": int(e), "gold": int(g), "rim": int(r)}
                        for e, g, r in zip(*[iter(rewards)] * 3, strict=True)
                    ],
                    "items": [
                        {
                            "level": int(lv),
                            "name": n,
                            "candidates": items.get(
                                "発泡水" if n == "発砲水" else n, []
                            ),
                            "ap": int(ap),
                        }
                        for lv, n, ap in zip(*[iter(materials)] * 3, strict=True)
                    ],
                    "quantities": list(map(int, amounts)),
                }
            )
        result[board] = groups
    if len(result) != 23 or sum(map(len, result.values())) != 80:
        raise ValueError("Check Lestips location boundaries")
    return result


def kingal(archive, _):
    [(_, body)] = pages(archive, r"https://h1g.jp/dd-on/\?ボードクエスト/キンガル峡谷")
    tables = re.findall(r"<table\b[^>]*>(.*?)</table>", body, re.DOTALL)
    targets = cells(tables[1])
    result = {}
    for location, table in zip(
        ("グリンデュア", "イヴァノスの塔"), tables[2:4], strict=True
    ):
        rows = cells(table)
        if rows[:5] != ["内容", "XP", "G", "R", "AP"] or len(rows) != 35:
            raise ValueError(location)
        start = targets.index(location) + 1
        result[location] = {
            "hunts": targets[start : start + 8 : 2],
            "legacy_rewards": [
                {"kind": k, "exp": int(e), "gold": int(g), "rim": int(r), "ap": int(ap)}
                for k, e, g, r, ap in zip(*[iter(rows[5:])] * 5, strict=True)
            ],
        }
    return result


def early_hunts(archive, _):
    result = []
    for match, body in pages(
        archive, r"https://dogmaonlineyyy.wiki.fc2.com/wiki/ボードクエスト / (.*)"
    ):
        tables = re.findall(r"<table\b[^>]*>(.*?)</table>", body, re.DOTALL)
        for table in tables[::2]:
            for title, level, target, e, g, r, ap, _ in zip(
                *[iter(cells(table))] * 8, strict=True
            ):
                m = re.fullmatch(r"(.+?)×(\d+)[をの]討伐", target)
                if m and all(s.isdigit() for s in (level, e, g, r, ap)):
                    result.append(
                        {
                            "region": match[1],
                            "title": title,
                            "name": m[1],
                            "min_level": int(level),
                            "count": int(m[2]),
                            "exp": int(e),
                            "gold": int(g),
                            "rim": int(r),
                            "ap": int(ap),
                        }
                    )
    return sorted(result, key=lambda r: (r["region"], r["title"], r["name"]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archives", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--seven", default="7z")
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[2]
    ref = repo / "docs/reference/names"
    items = base_items(repo.parent, names(ref / "items")[0])
    enemies, titles = defaultdict(list), defaultdict(list)
    for filename, index, prefix in [
        ("enemies", enemies, "0x"),
        ("quests", titles, "4"),
    ]:
        for line in (ref / (filename + ".md")).read_text(encoding="utf8").splitlines():
            if line.startswith("| " + prefix):
                fields = line.split("|")
                if fields[-2].strip():
                    index[" ".join(fields[-2].split())].append(int(fields[1], 0))
    daily = wiki(
        args.archives,
        "h1g-dd-on",
        rotations,
        args.seven,
        {"hunts": enemies, "deliveries": items},
    )
    groups = wiki(
        args.archives, "donutland-lestips", pools, args.seven, (items, titles)
    )
    # Preserve ambiguity. A match identifies a pool, never the chosen title or multiplier.
    for day in daily.values():
        for board, tasks in day.items():
            for delivery in tasks["deliveries"]:
                if board in groups:
                    delivery["matching_groups"] = [
                        pool["group"]
                        for pool in groups[board]
                        if delivery["count"] in pool["quantities"]
                        and any(
                            item["name"] == delivery["name"] for item in pool["items"]
                        )
                    ]
    args.output.write_text(
        json.dumps(
            {
                "rotations": daily,
                "delivery_groups": groups,
                "kingal": wiki(args.archives, "h1g-dd-on", kingal, args.seven, None),
                "early_hunts": wiki(
                    args.archives, "fc2-dogmaonlineyyy", early_hunts, args.seven, None
                ),
            },
            ensure_ascii=False,
            indent=2,
        )
        + "\n",
        encoding="utf8",
    )
    for kind in ("hunts", "deliveries", "quests", "items"):
        rows = (
            [r for day in daily.values() for b in day.values() for r in b[kind]]
            if kind in ("hunts", "deliveries")
            else [r for board in groups.values() for g in board for r in g[kind]]
        )
        print(
            kind,
            len(rows),
            "unique ID matches",
            sum(len(r["candidates"]) == 1 for r in rows),
        )


if __name__ == "__main__":
    main()
