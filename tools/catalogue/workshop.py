"""Build the local March workshop from the user's extracts, WACZ and capture archive."""

import argparse
import collections
import gzip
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


def names(path):
    # Season 3 groups weapon/armor variants under a single localized name.
    result = {}
    for group in read(path)["ItemParamList"]:
        name = norm(group.get("ItemName", {}).get("Jp") or "")
        if name:
            for item in group.get("WeaponGroup", group.get("ArmorGroup", [group])):
                if "ItemId" in item:
                    result[item["ItemId"]] = name
    return result


def haig(z):
    """Read only successful wiki HTML responses at their CDX offsets."""
    found = {}
    with gzip.GzipFile(fileobj=z.open("indexes/index.cdx.gz")) as index:
        for line in index:
            info = json.loads(line.split(b" ", 2)[2])
            if info.get("mime") != "text/html" or info.get("status") != "200":
                continue
            key = norm(unquote(info["url"]).partition("/dd-on/?")[2])
            if not key or "/" in key or key in found:
                continue
            with z.open("archive/" + info["filename"]) as resp:
                resp.seek(int(info["offset"]))
                raw = gzip.decompress(resp.read(int(info["length"]))).split(
                    b"\r\n\r\n", 2
                )[-1]
                if raw.startswith(b"\x1f\x8b"):
                    raw = gzip.decompress(raw)
                if "強化素材".encode() not in raw:
                    continue
                text = re.sub(r"\s+", " ", re.sub("<[^>]+>", " ", raw.decode("utf8")))
                found[key] = html.unescape(
                    text.split("強化素材", 1)[1].split("&uarr;")[0]
                )
    return found


def fc2(z):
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
                        found[key] = text.split("強化費用", 1)[1].split("クラフト")[0]
    return found


def wiki(folder, stem, parser, seven):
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
            return parser(archive)


def rows(text, materials, source):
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
        if not match or "?" in cell:
            continue
        body, price = match.groups()
        # Strip only leading numeric stat columns. Every other token must resolve.
        body = re.sub(r"^(?:(?:\d+|[-ー])\s+)+", "", body.strip())
        body = re.sub(r"[\s\[\]]+", "", body).strip("、")
        parts = re.findall(r"([^×、]+?)[×x](\d+)、?", body)
        if not parts or re.sub(r"([^×、]+?)[×x](\d+)、?", "", body):
            continue
        if len({name for name, _ in parts}) != len(parts):
            continue
        if all(
            len(materials.get(name, ())) == 1 and int(num) > 0 for name, num in parts
        ):
            result[grade] = (
                int(price),
                sorted((materials[name][0], int(num)) for name, num in parts),
            )
    return result


def build(base, seven, backups):
    data = base / "ddon-data"
    items = read(base / "ddon-data-s2/client/02030004/base/etc/itemlist.ipa.json")[
        "ItemParamList"
    ]
    jp = names(data / "client/03040008/base/etc/itemlist.ipa.json")
    index = {x["ItemId"]: x for x in items}
    mats = collections.defaultdict(list)
    for k, item in index.items():
        if item["ItemCategory"] == 2 and k in jp:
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
    grouped = collections.Counter((jp.get(k), index[k]["Grade"]) for k in pairs)
    for src, stem, parser in [
        ("haig", "h1g-dd-on", haig),
        ("fc2", "fc2-dogmaonlineyyy", fc2),
    ]:
        tables = wiki(backups, stem, parser, seven)
        for k, target in pairs.items():
            name, grade = jp.get(k), index[k]["Grade"]
            if not name or jp.get(target) != name or grouped[name, grade] != 1:
                continue
            entry = rows(tables.get(name, ""), mats, src).get(grade)
            if entry is None:
                continue
            if k in recipes:
                counts[
                    src + (" agreement" if recipes[k][:2] == entry else " conflict")
                ] += 1
            else:
                # The wiki does not give enhancement XP. Keep the local award explicit.
                recipes[k] = (*entry, 6, src)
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
        collections.Counter(r[3] for r in recipes.values()),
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
    return "\n".join(lines) + "\n", missing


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
    args = cli.parse_args()
    output = args.out or args.base / "ddon-s2-server/data/workshop.local"
    text, gaps = build(
        args.base, args.seven, args.wiki or args.base / "research/wiki-backups"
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
    if args.missing and not args.check:
        args.missing.write_text(json.dumps(gaps), encoding="utf8")
