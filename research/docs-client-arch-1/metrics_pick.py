"""Print the bundle metrics the disclaimers cite (list only).

Run: python -X utf8 -I metrics_pick.py <bundle>.metrics.json [prefix ...]
Prints every key starting with one of the prefixes, its value cut to 160 characters.
"""
import json
import sys

m = json.load(open(sys.argv[1], encoding="utf-8"))
prefixes = sys.argv[2:] or ["body.rendered", "census", "bodies.", "body.equivalent", "body.stub"]
for k in sorted(m):
    if any(k.startswith(p) for p in prefixes):
        print(k, "=", json.dumps(m[k])[:160])
