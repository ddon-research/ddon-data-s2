"""Build the five-day March board rotation from the preserved wiki observations."""

import argparse
import json
import re
from pathlib import Path

# H1G location -> March stage number and any alternate Lestips heading.
STAGES = {
    "白竜神殿レーゼ": (200, None),
    "ローテス": (331, None),
    "テル": (330, None),
    "リンウッド": (322, None),
    "ジンゲン": (370, None),
    "キノザ": (380, None),
    "ドラワン": (381, None),
    "ゾマ": (620, None),
    "メルゴダ居住区": (625, "亡都メルゴダ"),
    "グリッテン砦": (400, None),
    "ホボリック洞穴": (510, None),
    "標の祠 ミスリウ森林深部": (552, None),
    "ポーン郷": (412, None),
    "秘弓師の住居": (520, "ディナン深層林"),
    "標の祠 ザンドラ禁域": (554, None),
    "調査隊駐屯地(南側)": (801, "調査隊駐屯地 1"),
    "調査隊駐屯地(北側)": (801, "調査隊駐屯地 2"),
    "守り人の庵": (910, None),
    "ダナ・セントラム": (930, "ダナ"),
    "モルフォール・セントラム": (920, "モルフォール"),
    "グリンデュア・セントラム": (921, "グリンデュア"),
}


def board_locations(client, stage):
    # The expedition garrison has two boards. South has the larger Z value.
    positions = {}
    folder = client / f"stage/st{stage:04}/lot"
    for path in folder.rglob("*_p*.lot.json"):
        text = path.read_text(encoding="utf8")
        if "SetInfoOmBoard" not in text:
            continue
        layout = json.loads(text)
        for obj in layout["Array"]:
            info = obj["Info"]
            if not info.get("BoardID"):
                continue
            coord = info["InfoOm"]["InfoCoord"]
            if coord["UnitIDType"] == "OM_ID_QUEST_BOARD":
                positions[info["BoardID"], layout["AreaId"]] = coord["Position"]["Z"]
    return sorted(positions, key=positions.get, reverse=True)


def title_block(client, pools):
    # The archive has ten hunt templates followed by ten delivery templates.
    # Require three independent Japanese title matches and an unambiguous block.
    from collections import Counter

    hits = Counter(
        (q - 1) // 20 * 20 + 1
        for pool in pools
        for title in pool["quests"]
        for q in title["candidates"]
    )
    first, count = hits.most_common(1)[0]
    if count < 3 or any(n >= count for q, n in hits.items() if q != first):
        raise ValueError(hits)
    for quest in range(first, first + 20):
        path = client / f"quest/q{quest}/ui/00_message/quest_info/q{quest}_00.gmd.json"
        marker = "<LQEM>" if quest < first + 10 else "<LQIM>"
        if marker not in path.read_text(encoding="utf8"):
            raise ValueError(quest)
    return first


def enemy_index(client, translation):
    names = {
        int(i): n
        for i, n in re.findall(
            r"^\d+,ENEMY_NAME_(\d+),([^,]+),",
            translation.read_text(encoding="utf-8-sig"),
            re.MULTILINE,
        )
    }
    groups = json.loads(
        (client / "game_common/param/enemy_group.emg.json").read_text(encoding="utf8")
    )
    index = {}
    for group in groups["EnemyGroupList"]:
        key = group["EnemyGroupId"]
        if key in names and group["EmList"]:
            index.setdefault(names[key], []).append((key, group["EmList"][0]))
    return index


def delivery_pool(row, pools, special, slot):
    matches = []
    for group in [pools[-1]] if special else pools[:-1]:
        for item in group["items"]:
            if item["name"].replace("変質した獣骨塊", "変異した獣骨塊") == row["name"]:
                matches.append((group, item))
    exact = [pair for pair in matches if row["count"] in pair[0]["quantities"]]
    choices = exact or matches
    if not choices and special and row["name"] == "ホワイトウッド":
        # H1G has White Wood x14 at Mysree Grove. Lestips only lists it in
        # normal pools at level 31. Use this board's level 31 area-order rate.
        choices = [(pools[-1], i) for i in pools[-1]["items"] if i["level"] == 31]
    if not choices:
        raise ValueError(row)
    return choices[slot % len(choices)]


def entries(index, pools, tasks, day, base, area, first):
    # The dated tables give targets but no title assignment. Reserve the final
    # title of each ten for the area order. Break hunt count ties in page order.
    used = set()
    for kind, key in enumerate(("hunts", "deliveries"), 1):
        rows = tasks[key]
        special = max(range(3), key=lambda i: rows[i]["count"] or 0)
        for slot, row in enumerate(rows):
            order = slot == special
            count = row["count"] or 1
            if kind == 1:
                [(group, enemy)] = index[row["name"]]
                level = row["min_level"]
                params = [enemy, level, count, 0]
                # Local hunt economy uses the nearest delivery tier at the same board.
                tiers = pools[-1:] if order else pools[:-1]
                pool, item = min(
                    ((p, i) for p in tiers for i in p["items"]),
                    key=lambda pair: abs(pair[1]["level"] - level),
                )
            else:
                [material] = row["candidates"]
                params = [material, count, 0, 0]
                pool, item = delivery_pool(row, pools, order, slot)
                level = item["level"]
            start = first + (kind - 1) * 10
            titles = [start + 9] if order else list(range(start, start + 9))
            if kind == 2 and not order:
                # Match titles within this base, including repeated regional names.
                matched = [
                    q
                    for title in pool["quests"]
                    for q in title["candidates"]
                    if q in titles
                ]
                if set(matched) - used:
                    titles = matched
            choices = [q for q in titles if q not in used]
            quest = choices[(day + slot) % len(choices)]
            used.add(quest)
            reward = pool["rewards"][0]
            schedule = 41000000 + day * 10000 + base * 100 + kind * 10 + slot
            yield f"\n[[light_quest]]\nrotation_day = {day}\nbase_id = {base}\narea_id = {area}"
            yield f"quest_id = {quest}\nschedule_id = {schedule}\nbase_level = {level}"
            yield "name_msg_id = 0\ndetail_msg_id = 1\norder_limit = 1"
            yield f"gold = {reward['gold']}\nexp = {reward['exp']}\nrim = {reward['rim']}\narea_point = {item['ap']}"
            if kind == 1:
                yield f"enemy_group = {group}"
            yield f"contents = {{ kind = {kind}, params = {params} }}"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("translation", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[2]
    client = repo / "client/02030004"
    boards = json.loads(
        (repo / "research/02030004/boards.json").read_text(encoding="utf8")
    )
    enemies = enemy_index(client, args.translation)
    lines = [
        "# Generated by ddon-data-s2/tools/catalogue/board_rotation.py. Day 0 starts 2017-01-28 at 05:00 JST."
    ]
    for location, (stage, alias) in STAGES.items():
        pools = boards["delivery_groups"][alias or location]
        first = title_block(client, pools)
        sites = board_locations(client, stage)
        if stage == 801:
            south, north = sites
            base, area = south if "南側" in location else north
        else:
            [(base, area)] = sites
        for day, (_, locations) in enumerate(sorted(boards["rotations"].items())):
            lines.extend(
                entries(enemies, pools, locations[location], day, base, area, first)
            )
    args.output.write_text("\n".join(lines) + "\n", encoding="utf8", newline="\n")


if __name__ == "__main__":
    main()
