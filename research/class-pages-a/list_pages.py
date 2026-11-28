"""List batch A's class pages: category, class, extension, status (counts and lists only)."""
import pathlib
import re
import sys

ROOT = pathlib.Path("D:/ddon-data-s2-wt/classes-a/docs/reference/resource-classes")
CATS = ["stage-and-map", "collision-and-physics", "model-and-mesh", "texture-and-material", "archive-and-container"]
counts = {}
for cat in (sys.argv[1:] or CATS):
    for p in sorted((ROOT / cat).glob("*.md")):
        if p.name == "index.md":
            continue
        text = p.read_text(encoding="utf8")
        status = re.search(r"^status: (\w+)", text, re.M).group(1)
        ext = re.search(r"^\| Extension \| `([^`]+)`", text, re.M)
        counts[status] = counts.get(status, 0) + 1
        print(f"{cat}\t{p.stem}\t{ext.group(1) if ext else '-'}\t{status}")
print(counts, sum(counts.values()))
