"""Print the shape of a bundle's rendered.json: top-level keys, their types and sizes, one sample each (list only).

Run: python -X utf8 -I rendered_shape.py <bundle>.rendered.json
"""
import json
import sys

r = json.load(open(sys.argv[1], encoding="utf-8"))
for k, v in r.items():
    if isinstance(v, dict):
        first = next(iter(v.items()), None)
        print(k, "dict", len(v), json.dumps(first)[:300])
    elif isinstance(v, list):
        print(k, "list", len(v), json.dumps(v[:1])[:300])
    else:
        print(k, type(v).__name__, json.dumps(v)[:200])
