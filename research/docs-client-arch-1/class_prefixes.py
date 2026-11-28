"""Count the export's top-level classes with a base, by name prefix and source tree (list only).

Input: bases.txt, `rg -n '^(class|struct) X : ' recompilation/src -g '*.h'` output.
Run: python -X utf8 -I class_prefixes.py bases.txt <prefix> [<prefix> ...]
Prints, per prefix, the count per tree and up to 25 names with their bases.
"""
import collections
import re
import sys

rows = []
for line in open(sys.argv[1], encoding="utf-8"):
    m = re.match(r"(.*?):\d+:(?:class|struct) ([A-Za-z_0-9:]+) : (.*)", line.strip())
    if not m:
        continue
    path = m.group(1).replace("\\", "/")
    tree = "MT" if "/MT/" in path else "XFramework" if "/XFramework/" in path else "DD_ONLINE" if "/DD_ONLINE/" in path else "other"
    rows.append((tree, m.group(2), m.group(3)))
for pre in sys.argv[2:]:
    hits = [r for r in rows if r[1].startswith(pre)]
    c = collections.Counter(r[0] for r in hits)
    print(f"== {pre}: {len(hits)} {dict(c)}")
    for t, n, b in hits[:25]:
        print(f"  {t} {n} : {b}")
